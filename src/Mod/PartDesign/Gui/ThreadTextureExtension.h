// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <App/Material.h>

#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <gp_Trsf.hxx>

#include <Inventor/SbVec2f.h>
#include <Inventor/SbVec3f.h>

#include <memory>
#include <string>
#include <vector>

class SoClipPlane;
class SoSeparator;
class SoSwitch;
class SoTexture2Transform;
class TopoDS_Face;
class TopoDS_Shape;

namespace App
{
class DocumentObject;
}

namespace Gui
{
class ViewProviderTextureExtension;
}

namespace PartDesign
{
class Feature;
}

namespace PartDesignGui
{

/**
 * A neutral, feature-agnostic description of a single threaded bore.
 *
 * It knows nothing about the feature that created the bore, so transformation
 * features can hand transformed copies of bores to the same renderer.
 */
struct ThreadedBore
{
    gp_Pnt origin;         ///< Point on the bore axis, at the face the thread starts from.
    gp_Dir axis;           ///< Drill direction (unit vector); the thread runs along this axis.
    double radius = 0.0;   ///< Nominal bore radius.
    double pitch = 0.0;    ///< Thread pitch; a zero pitch disables texturing for this bore.
    bool tapered = false;  ///< Whether the bore wall is conical rather than cylindrical.

    /// Conical semi-angle used when matching faces to this bore (radians).
    double faceMatchSemiAngle = 0.0;
    /// Conical semi-angle used when unwrapping the UV coordinates (radians).
    double uvSemiAngle = 0.0;

    bool leftHanded = false;         ///< Left-hand thread; flips the texture along U.
    double threadDepth = 0.0;        ///< Length of the threaded portion along the axis.
    bool clipAtThreadDepth = false;  ///< Whether to clip the texture at \a threadDepth.

    /// Stable key for a deterministic phase offset so overlapping threads read as crossed.
    std::string phaseKey;

    /// Optional overlay texture resource; empty falls back to the built-in thread texture.
    std::string imageResource;
};

/**
 * Renders the cosmetic thread texture overlay for a set of threaded bores.
 *
 * It owns a single \c SoSwitch subtree attached to the body's scene-graph root, with
 * one sub-separator per bore so each can be clipped and oriented independently.
 *
 * It has no dependency on any particular feature, so transformation view providers
 * can reuse it for the copies they create.
 */
class ThreadTextureExtension
{
public:
    ThreadTextureExtension();
    ~ThreadTextureExtension();

    // Non-copyable: owns scene-graph nodes.
    ThreadTextureExtension(const ThreadTextureExtension&) = delete;
    ThreadTextureExtension& operator=(const ThreadTextureExtension&) = delete;

    /**
     * Rebuild the overlay for \a bores on the shape that is visible at or after
     * \a feature within its body.
     *
     * An empty \a bores list, a suppressed feature, or a hidden body removes the overlay.
     */
    void update(
        const PartDesign::Feature* feature,
        const std::vector<ThreadedBore>& bores,
        const App::Material& material
    );

    /// Move the end-clip plane of every bore in place, without rebuilding geometry.
    void updateClipPlanes(double threadDepth, bool clipAtThreadDepth);

    /// Update the texture handedness (the U flip) of every bore in place.
    void updateTextureDirection(bool leftHanded);

    /// Detach and destroy the overlay, releasing all scene-graph nodes.
    void clear();

private:
    /// One bore's overlay: its descriptor plus the Coin nodes needing in-place updates.
    struct BoreOverlay
    {
        ThreadedBore bore;
        SoSeparator* separator = nullptr;
        SoClipPlane* clipper = nullptr;
        SoTexture2Transform* textureTransform = nullptr;
    };

    /// Build the scene-graph subtree for a single bore, or \c nullptr if it cannot be meshed.
    SoSeparator* buildBoreSeparator(
        BoreOverlay& overlay,
        const TopoDS_Shape& shape,
        const App::Material& material
    );

    /// Collect the faces of \a shape that belong to \a bore.
    static std::vector<TopoDS_Face> collectBoreFaces(const TopoDS_Shape& shape, const ThreadedBore& bore);

    /// Mesh the faces of \a shape belonging to \a bore into vertex/normal/index/UV arrays.
    bool generateBoreMeshData(
        const ThreadedBore& bore,
        const TopoDS_Shape& shape,
        std::vector<SbVec3f>& vertices,
        std::vector<SbVec3f>& normals,
        std::vector<int>& indices,
        std::vector<SbVec2f>& uvs
    ) const;

    /// Resolve the shape to texture: the first visible PartDesign feature at or after
    /// \a feature in its body, or a null shape if there is none.
    static TopoDS_Shape getTargetShape(const PartDesign::Feature* feature);

    std::unique_ptr<Gui::ViewProviderTextureExtension> textureExtension;
    std::vector<BoreOverlay> m_bores;
    SoSwitch* m_switch = nullptr;  ///< Owned; attached to the body root while active.
    /// The feature the current bores belong to; used to re-derive the body's scene-graph
    /// root when detaching, since the root may already be gone by then.
    const PartDesign::Feature* m_feature = nullptr;
};

}  // namespace PartDesignGui
