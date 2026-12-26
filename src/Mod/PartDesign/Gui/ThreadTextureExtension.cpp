// SPDX-License-Identifier: LGPL-2.1-or-later

#include "ThreadTextureExtension.h"

#include <gp.hxx>
#include <gp_Ax1.hxx>
#include <gp_Ax3.hxx>
#include <gp_Dir.hxx>
#include <gp_Lin.hxx>
#include <gp_Pnt.hxx>
#include <gp_Vec.hxx>
#include <Poly_Triangle.hxx>

#include <BRep_Tool.hxx>
#include <Geom_ConicalSurface.hxx>
#include <Geom_CylindricalSurface.hxx>
#include <Geom_RectangularTrimmedSurface.hxx>
#include <Geom_Surface.hxx>
#include <Precision.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Face.hxx>

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <limits>
#include <utility>

#include <Inventor/SbPlane.h>

#include <App/Document.h>
#include <App/DocumentObject.h>
#include <App/Material.h>
#include <Base/Placement.h>
#include <Gui/Application.h>
#include <Gui/ViewProvider.h>
#include <Gui/ViewProviderTextureExtension.h>
#include <Mod/Part/App/Tools.h>
#include <Mod/PartDesign/App/Body.h>
#include <Mod/PartDesign/App/Feature.h>

#include <Inventor/nodes/SoClipPlane.h>
#include <Inventor/nodes/SoCoordinate3.h>
#include <Inventor/nodes/SoIndexedFaceSet.h>
#include <Inventor/nodes/SoMaterial.h>
#include <Inventor/nodes/SoNormal.h>
#include <Inventor/nodes/SoNormalBinding.h>
#include <Inventor/nodes/SoPickStyle.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSwitch.h>
#include <Inventor/nodes/SoTexture2.h>
#include <Inventor/nodes/SoTexture2Transform.h>
#include <Inventor/nodes/SoTextureCoordinate2.h>
#include <Inventor/nodes/SoTransparencyType.h>

using namespace PartDesignGui;

namespace
{

/// Unwrap a trimmed surface to its basis surface, if it is trimmed.
Handle(Geom_Surface) unwrapSurface(const TopoDS_Face& face)
{
    Handle(Geom_Surface) surf = BRep_Tool::Surface(face);
    if (!surf.IsNull() && surf->IsKind(STANDARD_TYPE(Geom_RectangularTrimmedSurface))) {
        surf = Handle(Geom_RectangularTrimmedSurface)::DownCast(surf)->BasisSurface();
    }
    return surf;
}

/// Build an orthonormal (x, y) frame in the plane perpendicular to \a axis.
std::pair<gp_Dir, gp_Dir> buildOrthonormalFrame(const gp_Dir& axis)
{
    gp_Dir ref = gp::DZ();
    if (axis.IsParallel(ref, Precision::Angular())) {
        ref = gp::DY();
    }
    gp_Vec x_vec = axis.Crossed(ref);
    if (x_vec.SquareMagnitude() < Precision::Confusion()) {
        ref = gp::DX();
        x_vec = axis.Crossed(ref);
    }
    gp_Dir x_dir(x_vec);
    gp_Dir y_dir(axis.Crossed(x_dir));
    return {x_dir, y_dir};
}

/// Append a mesh vertex (and its normal) and compute its cylindrical UV coordinate.
SbVec2f addVertex(
    std::vector<SbVec3f>& vertices,
    std::vector<SbVec3f>& normals,
    const gp_Pnt& pt,
    const gp_Pnt& origin,
    const gp_Dir& axis,
    const gp_Dir& x_dir,
    const gp_Dir& y_dir,
    double minProj,
    double initialRadius,
    double threadPitch
)
{
    gp_Vec toPoint(origin, pt);
    gp_Vec radialComp = toPoint - (toPoint.Dot(axis) * axis);
    double axialDist = toPoint.Dot(axis) - minProj;
    double currentRadius = radialComp.Magnitude();
    double radialOffset = currentRadius - initialRadius;
    double lengthAlongTaper = std::sqrt((axialDist * axialDist) + (radialOffset * radialOffset));

    float vCoord = static_cast<float>(lengthAlongTaper / threadPitch);
    double angleRad = std::atan2(radialComp.Dot(y_dir), radialComp.Dot(x_dir));
    float uCoord = static_cast<float>(angleRad / (2 * M_PI));
    uCoord -= std::floor(uCoord);

    vertices.emplace_back(pt.X(), pt.Y(), pt.Z());
    gp_Dir normalDir = (radialComp.SquareMagnitude() > std::pow(Precision::Confusion(), 2))
        ? gp_Dir(radialComp)
        : axis;
    normals.emplace_back(normalDir.X(), normalDir.Y(), normalDir.Z());

    return SbVec2f(uCoord, vCoord);
}

/// Split a triangle that straddles the U seam so the texture does not smear across it.
void handleSeamTriangle(
    std::vector<SbVec3f>& vertices,
    std::vector<SbVec3f>& normals,
    std::vector<SbVec2f>& uvs,
    std::array<int, 3>& triIndices
)
{
    constexpr float seamThreshold = 0.5F;

    bool crossesSeam = std::abs(uvs[triIndices[0]][0] - uvs[triIndices[1]][0]) > seamThreshold
        || std::abs(uvs[triIndices[1]][0] - uvs[triIndices[2]][0]) > seamThreshold
        || std::abs(uvs[triIndices[2]][0] - uvs[triIndices[0]][0]) > seamThreshold;

    if (!crossesSeam) {
        return;
    }

    int idx0 = triIndices[0];
    int idx1 = triIndices[1];
    int idx2 = triIndices[2];

    if (uvs[idx0][0] < seamThreshold) {
        SbVec2f uv = uvs[idx0];
        uv[0] += 1.0F;
        int newIdx = static_cast<int>(vertices.size());
        vertices.push_back(vertices[idx0]);
        normals.push_back(normals[idx0]);
        uvs.push_back(uv);
        triIndices[0] = newIdx;
    }

    if (uvs[idx1][0] < seamThreshold) {
        SbVec2f uv = uvs[idx1];
        uv[0] += 1.0F;
        int newIdx = static_cast<int>(vertices.size());
        vertices.push_back(vertices[idx1]);
        normals.push_back(normals[idx1]);
        uvs.push_back(uv);
        triIndices[1] = newIdx;
    }

    if (uvs[idx2][0] < seamThreshold) {
        SbVec2f uv = uvs[idx2];
        uv[0] += 1.0F;
        int newIdx = static_cast<int>(vertices.size());
        vertices.push_back(vertices[idx2]);
        normals.push_back(normals[idx2]);
        uvs.push_back(uv);
        triIndices[2] = newIdx;
    }
}

/// Apply the handedness flip to a texture transform.
void applyTextureDirection(SoTexture2Transform& transform, bool leftHanded)
{
    if (!leftHanded) {
        transform.scaleFactor.setValue(SbVec2f(-1.0F, 1.0F));
    }
    else {
        transform.scaleFactor.setValue(SbVec2f(1.0F, 1.0F));
    }
}

/// Apply a deterministic per-bore phase offset from a stable hash of \a phaseKey.
void applyPhaseOffset(SoTexture2Transform& transform, const std::string& phaseKey)
{
    const unsigned hash = std::hash<std::string> {}(phaseKey);
    constexpr float invMax = 1.0F / static_cast<float>(std::numeric_limits<unsigned>::max());
    const float phase = static_cast<float>(hash) * invMax;
    transform.translation.setValue(SbVec2f(phase, 0.0F));
}

/// Set (or disable) the end-clip plane that trims the texture at the thread depth.
void applyClipPlane(SoClipPlane& clipper, const ThreadedBore& bore)
{
    if (!bore.clipAtThreadDepth) {
        clipper.on = FALSE;
        return;
    }
    clipper.on = TRUE;

    // Compute the clipping plane origin at the end of the threaded portion.
    const gp_Pnt endPlanePnt = bore.origin.Translated(gp_Vec(bore.axis) * -bore.threadDepth);

    const SbVec3f endPlanePoint(endPlanePnt.X(), endPlanePnt.Y(), endPlanePnt.Z());
    const SbVec3f endPlaneNormal(bore.axis.X(), bore.axis.Y(), bore.axis.Z());

    clipper.plane.setValue(SbPlane(endPlaneNormal, endPlanePoint));
}

}  // namespace

ThreadTextureExtension::ThreadTextureExtension()
    : textureExtension(std::make_unique<Gui::ViewProviderTextureExtension>())
{}

ThreadTextureExtension::~ThreadTextureExtension()
{
    clear();
}

void ThreadTextureExtension::clear()
{
    if (m_switch) {
        // Re-derive the attach root from the feature: a cached pointer may already be
        // destroyed here, and the feature outlives this extension.
        SoSeparator* root = nullptr;
        if (auto* body = PartDesign::Body::findBodyOf(m_feature)) {
            if (auto* bodyVp = Gui::Application::Instance->getViewProvider(body)) {
                root = bodyVp->getRoot();
            }
        }
        if (root && root->findChild(m_switch) >= 0) {
            // Detaching drops the root's reference.
            root->removeChild(m_switch);
        }
        // Release the reference we hold from construction.
        m_switch->unref();
        m_switch = nullptr;
    }
    m_feature = nullptr;
    m_bores.clear();
}

void ThreadTextureExtension::update(
    const PartDesign::Feature* feature,
    const std::vector<ThreadedBore>& bores,
    const App::Material& material
)
{
    // Always tear down the previous overlay before rebuilding.
    clear();

    if (!feature || bores.empty() || feature->Suppressed.getValue()) {
        return;
    }

    auto* body = PartDesign::Body::findBodyOf(feature);
    if (!body || !body->Visibility.getValue()) {
        return;
    }

    const TopoDS_Shape targetShape = getTargetShape(feature);
    if (targetShape.IsNull()) {
        return;
    }

    auto* bodyVp = Gui::Application::Instance->getViewProvider(body);
    SoSeparator* root = bodyVp ? bodyVp->getRoot() : nullptr;
    if (!root) {
        return;
    }

    // One sub-separator per meshable bore; the switch is only attached to the body root
    // if at least one bore succeeded.
    auto* threadSwitch = new SoSwitch();
    threadSwitch->ref();

    std::vector<BoreOverlay> overlays;
    for (const auto& bore : bores) {
        BoreOverlay overlay;
        overlay.bore = bore;
        if (SoSeparator* separator = buildBoreSeparator(overlay, targetShape, material)) {
            overlay.separator = separator;
            threadSwitch->addChild(separator);
            overlays.push_back(std::move(overlay));
        }
    }

    if (overlays.empty()) {
        threadSwitch->unref();
        return;
    }

    root->addChild(threadSwitch);
    threadSwitch->whichChild = SO_SWITCH_ALL;

    m_switch = threadSwitch;
    m_feature = feature;
    m_bores = std::move(overlays);
}

void ThreadTextureExtension::updateClipPlanes(double threadDepth, bool clipAtThreadDepth)
{
    for (auto& overlay : m_bores) {
        overlay.bore.threadDepth = threadDepth;
        overlay.bore.clipAtThreadDepth = clipAtThreadDepth;
        if (overlay.clipper) {
            applyClipPlane(*overlay.clipper, overlay.bore);
        }
    }
}

void ThreadTextureExtension::updateTextureDirection(bool leftHanded)
{
    for (auto& overlay : m_bores) {
        overlay.bore.leftHanded = leftHanded;
        if (overlay.textureTransform) {
            applyTextureDirection(*overlay.textureTransform, leftHanded);
        }
    }
}

TopoDS_Shape ThreadTextureExtension::getTargetShape(const PartDesign::Feature* feature)
{
    if (!feature) {
        return {};
    }
    auto* body = PartDesign::Body::findBodyOf(feature);
    if (!body) {
        return {};
    }
    const auto& features = body->Group.getValues();
    auto it = std::ranges::find(features, feature);
    if (it == features.end()) {
        return {};
    }
    // Texture the first visible feature at or after this one; null if there is none.
    for (; it != features.end(); ++it) {
        auto* posteriorFeature = dynamic_cast<PartDesign::Feature*>(*it);
        if (posteriorFeature && posteriorFeature->Visibility.getValue()) {
            return posteriorFeature->Shape.getValue();
        }
    }
    return {};
}

SoSeparator* ThreadTextureExtension::buildBoreSeparator(
    BoreOverlay& overlay,
    const TopoDS_Shape& shape,
    const App::Material& material
)
{
    const ThreadedBore& bore = overlay.bore;
    if (bore.pitch == 0.0) {
        return nullptr;
    }

    std::vector<SbVec3f> vertices;
    std::vector<SbVec3f> normals;
    std::vector<int> indices;
    std::vector<SbVec2f> uvs;

    if (!generateBoreMeshData(bore, shape, vertices, normals, indices, uvs) || vertices.empty()
        || normals.empty() || indices.empty() || uvs.empty()) {
        return nullptr;
    }

    // Owned by the parent switch via addChild(); do not take an extra reference.
    auto* threadSep = new SoSeparator();

    // The face is selectable but not the texture.
    auto* pickStyle = new SoPickStyle();
    pickStyle->style = SoPickStyle::UNPICKABLE;
    threadSep->addChild(pickStyle);

    // Avoid flicker on transparent objects.
    auto* tt = new SoTransparencyType();
    tt->value = SoTransparencyType::DELAYED_BLEND;
    threadSep->addChild(tt);

    // End clipping plane.
    auto* clipper = new SoClipPlane();
    overlay.clipper = clipper;
    threadSep->addChild(clipper);

    // Material.
    auto* mat = new SoMaterial();
    textureExtension->setCoinAppearance(mat, material);
    threadSep->addChild(mat);

    // Texture; an empty imageResource falls back to the built-in thread texture.
    auto* threadTexture = new SoTexture2();
    threadTexture->filename.setValue(
        bore.imageResource.empty() ? ":/images/ThreadOverlay.png" : bore.imageResource.c_str()
    );
    threadTexture->wrapS = SoTexture2::REPEAT;
    threadTexture->wrapT = SoTexture2::REPEAT;
    threadSep->addChild(threadTexture);

    // Texture transform for flipping and phase offset.
    auto* textureTransform = new SoTexture2Transform();
    overlay.textureTransform = textureTransform;
    applyTextureDirection(*textureTransform, bore.leftHanded);
    applyPhaseOffset(*textureTransform, bore.phaseKey);
    threadSep->addChild(textureTransform);

    // Texture coordinates / normals / geometry.
    auto* tc = new SoTextureCoordinate2();
    tc->point.setValues(0, static_cast<int>(uvs.size()), uvs.data());
    threadSep->addChild(tc);

    auto* nb = new SoNormalBinding();
    nb->value = SoNormalBinding::PER_VERTEX_INDEXED;
    threadSep->addChild(nb);

    auto* ns = new SoNormal();
    ns->vector.setValues(0, static_cast<int>(normals.size()), normals.data());
    threadSep->addChild(ns);

    auto* coords = new SoCoordinate3();
    coords->point.setValues(0, static_cast<int>(vertices.size()), vertices.data());
    threadSep->addChild(coords);

    auto* faces = new SoIndexedFaceSet();
    faces->coordIndex.setValues(0, static_cast<int>(indices.size()), indices.data());
    threadSep->addChild(faces);

    applyClipPlane(*clipper, bore);

    return threadSep;
}

std::vector<TopoDS_Face> ThreadTextureExtension::collectBoreFaces(
    const TopoDS_Shape& shape,
    const ThreadedBore& bore
)
{
    std::vector<TopoDS_Face> boreFaces;
    if (shape.IsNull() || bore.pitch == 0.0) {
        return boreFaces;
    }

    const double distTolerance = 2 * Precision::Confusion();
    const bool isTapered = bore.tapered;

    for (TopExp_Explorer expl(shape, TopAbs_FACE); expl.More(); expl.Next()) {
        const TopoDS_Face& face = TopoDS::Face(expl.Current());
        Handle(Geom_Surface) surf = BRep_Tool::Surface(face);
        if (surf.IsNull()) {
            continue;
        }

        // Unwrap trimmed surfaces.
        if (surf->IsKind(STANDARD_TYPE(Geom_RectangularTrimmedSurface))) {
            surf = Handle(Geom_RectangularTrimmedSurface)::DownCast(surf)->BasisSurface();
        }

        gp_Ax1 axis;
        bool isMatch = false;

        if (!isTapered) {
            if (!surf->IsKind(STANDARD_TYPE(Geom_CylindricalSurface))) {
                continue;
            }
            auto cyl = Handle(Geom_CylindricalSurface)::DownCast(surf);
            if (std::abs(cyl->Radius() - bore.radius) >= Precision::Confusion()) {
                continue;
            }
            axis = cyl->Axis();
        }
        else {
            if (!surf->IsKind(STANDARD_TYPE(Geom_ConicalSurface))) {
                continue;
            }
            auto con = Handle(Geom_ConicalSurface)::DownCast(surf);
            double angle = std::abs(con->SemiAngle());
            if (std::abs(angle - bore.faceMatchSemiAngle) >= Precision::Angular()) {
                continue;
            }
            axis = con->Axis();
        }

        // The bore must lie on the face's axis.
        if (gp_Lin(axis).Distance(bore.origin) < distTolerance) {
            isMatch = true;
        }

        if (!isMatch) {
            continue;
        }

        if (!axis.Direction().IsParallel(bore.axis, Precision::Angular())) {
            continue;
        }

        boreFaces.push_back(face);
    }

    return boreFaces;
}

bool ThreadTextureExtension::generateBoreMeshData(
    const ThreadedBore& bore,
    const TopoDS_Shape& shape,
    std::vector<SbVec3f>& vertices,
    std::vector<SbVec3f>& normals,
    std::vector<int>& indices,
    std::vector<SbVec2f>& uvs
) const
{
    const double threadPitch = bore.pitch;
    if (threadPitch == 0.0) {
        return false;
    }

    vertices.clear();
    normals.clear();
    indices.clear();
    uvs.clear();

    const auto& boreFaces = collectBoreFaces(shape, bore);
    if (boreFaces.empty()) {
        return false;
    }

    const gp_Dir& holeNormalAxis = bore.axis;
    const gp_Pnt& holeOriginPnt = bore.origin;

    double minProj = std::numeric_limits<double>::max();

    // Compute the projection bounds along the bore axis.
    for (const auto& face : boreFaces) {
        std::vector<gp_Pnt> meshPoints;
        std::vector<Poly_Triangle> meshFacets;
        if (Part::Tools::getTriangulation(face, meshPoints, meshFacets)) {
            for (const auto& p : meshPoints) {
                double proj = gp_Vec(holeOriginPnt, p).Dot(holeNormalAxis);
                minProj = std::min(minProj, proj);
            }
        }
    }

    const double coneSemiAngleRad = bore.tapered ? bore.uvSemiAngle : 0.0;
    const double initialRadius = (minProj * std::tan(coneSemiAngleRad)) + bore.radius;

    bool success = false;

    for (const auto& face : boreFaces) {
        std::vector<gp_Pnt> meshPoints;
        std::vector<Poly_Triangle> meshFacets;
        if (!Part::Tools::getTriangulation(face, meshPoints, meshFacets)) {
            continue;
        }

        Handle(Geom_Surface) surf = unwrapSurface(face);
        gp_Ax3 surfPos;
        if (auto cyl = Handle(Geom_CylindricalSurface)::DownCast(surf)) {
            surfPos = cyl->Position();
        }
        else if (auto cone = Handle(Geom_ConicalSurface)::DownCast(surf)) {
            surfPos = cone->Position();
        }
        else {
            continue;
        }

        auto [x_dir, y_dir] = buildOrthonormalFrame(surfPos.Direction());
        gp_Pnt localOrigin = surfPos.Location();

        std::vector<int> localToGlobalIndex(meshPoints.size());
        for (size_t i = 0; i < meshPoints.size(); ++i) {
            localToGlobalIndex[i] = static_cast<int>(vertices.size());
            uvs.push_back(addVertex(
                vertices,
                normals,
                meshPoints[i],
                localOrigin,
                surfPos.Direction(),
                x_dir,
                y_dir,
                minProj,
                initialRadius,
                threadPitch
            ));
        }
        // Build indices.
        for (const auto& facet : meshFacets) {
            std::array<int, 3> n = {1, 1, 1};
            facet.Get(n[0], n[1], n[2]);
            std::array<int, 3> triIndices
                = {localToGlobalIndex[n[0]], localToGlobalIndex[n[1]], localToGlobalIndex[n[2]]};
            handleSeamTriangle(vertices, normals, uvs, triIndices);

            indices.insert(indices.end(), {triIndices[0], triIndices[1], triIndices[2], -1});
        }
        success = true;
    }

    return success;
}
