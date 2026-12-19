// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 Mo-1Kh
// SPDX-FileNotice: Part of the FreeCAD project.
/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#include <algorithm>
#include <QtGlobal>

#include <Base/Parameter.h>
#include <App/FeaturePythonPyImp.h>

#include "ArrowPropEnum.h"
#include "DrawGeomTolerance.h"
#include <Mod/TechDraw/App/DrawGeomTolerancePy.h>
#include "Preferences.h"

using namespace TechDraw;

PROPERTY_SOURCE(TechDraw::DrawGeomTolerance, TechDraw::DrawView)

const char* DrawGeomTolerance::ToleranceTypeEnums[] = {
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Straightness"),          // 0
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Flatness"),              // 1
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Circularity"),           // 2
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Cylindricity"),          // 3
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Profile of a Line"),     // 4
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Profile of a Surface"),  // 5
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Parallelism"),           // 6
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Perpendicularity"),      // 7
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Angularity"),            // 8
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Circular Runout"),       // 9
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Total Runout"),          // 10
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Position"),              // 11
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Concentricity"),         // 12
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Symmetry"),              // 13
    nullptr
};

const char* DrawGeomTolerance::LeaderShapeEnums[] = {
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Straight"),
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Bent"),
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Perpendicular"),
    nullptr
};

const char* DrawGeomTolerance::LeaderSideEnums[] = {
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Left"),
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Right"),
    QT_TRANSLATE_NOOP("DrawGeomTolerance", "Nearest"),
    nullptr
};

DrawGeomTolerance::DrawGeomTolerance()
{
    static const char* group = "Geometric Tolerance";

    ADD_PROPERTY_TYPE(SourceView, (nullptr), group, App::Prop_None, "Parent view for geometric tolerance");

    SourceView.setScope(App::LinkScope::Global);

    ADD_PROPERTY_TYPE(OriginX, (0.0), group, App::Prop_None, "Leader attachment X in source view");
    ADD_PROPERTY_TYPE(OriginY, (0.0), group, App::Prop_None, "Leader attachment Y in source view");

    const long rawArrowPref = Preferences::getPreferenceGroup("Dimensions")
                                  ->GetInt("ArrowStyle", static_cast<long>(ArrowType::FILLED_ARROW));
    const long defaultArrow = std::clamp<long>(
        rawArrowPref,
        0L, // Minimum valid enum index (FILLED_ARROW)
        static_cast<long>(ArrowPropEnum::ArrowCount - 1) // Maximum valid enum index (NONE)
    );

    EndType.setEnums(ArrowPropEnum::ArrowTypeEnums);
    ADD_PROPERTY_TYPE(
        EndType,
        (defaultArrow),
        group,
        App::Prop_None,
        "End symbol for the leader line"
    );

    LeaderShape.setEnums(LeaderShapeEnums);
    ADD_PROPERTY_TYPE(
        LeaderShape,
        (static_cast<long>(TechDraw::LeaderShape::Straight)),
        group,
        App::Prop_None,
        "Geometric routing shape of the leader line"
    );

    LeaderSide.setEnums(LeaderSideEnums);
    ADD_PROPERTY_TYPE(
        LeaderSide,
        (static_cast<long>(TechDraw::LeaderSide::Nearest)),
        group,
        App::Prop_None,
        "Side of the feature control frame where the leader attaches"
    );

    ToleranceType.setEnums(ToleranceTypeEnums);
    ADD_PROPERTY_TYPE(
        ToleranceType,
        (static_cast<long>(ToleranceSymbol::Position)),
        group,
        App::Prop_None,
        "Geometric characteristic symbol"
    );

    ADD_PROPERTY_TYPE(ToleranceValue, ("0.01"), group, App::Prop_None, "Tolerance value text");
    ADD_PROPERTY_TYPE(DatumA, (""), group, App::Prop_None, "Primary datum reference");
    ADD_PROPERTY_TYPE(DatumB, (""), group, App::Prop_None, "Secondary datum reference");
    ADD_PROPERTY_TYPE(DatumC, (""), group, App::Prop_None, "Tertiary datum reference");
    ADD_PROPERTY_TYPE(FrameAngle, (0.0), group, App::Prop_None, "Counterclockwise rotation angle of the feature control frame");

    ScaleType.setStatus(App::Property::ReadOnly, true);
    ScaleType.setStatus(App::Property::Hidden, true);

    Scale.setStatus(App::Property::ReadOnly, true);
    Scale.setStatus(App::Property::Hidden, true);

    Rotation.setStatus(App::Property::ReadOnly, true);
    Rotation.setStatus(App::Property::Hidden, true);

    Caption.setStatus(App::Property::Hidden, true);
}

void DrawGeomTolerance::onChanged(const App::Property* prop)
{
    if (!isRestoring()) {
        if ((prop == &ToleranceType) || (prop == &ToleranceValue) || (prop == &DatumA)
            || (prop == &DatumB) || (prop == &DatumC) || (prop == &OriginX)
            || (prop == &OriginY) || (prop == &EndType) || (prop == &LeaderShape)
            || (prop == &LeaderSide) || (prop == &FrameAngle)) {
            requestPaint();
        }
    }

    DrawView::onChanged(prop);
}

short DrawGeomTolerance::mustExecute() const
{
    if (!isRestoring()) {
        if (ToleranceType.isTouched() || ToleranceValue.isTouched() || DatumA.isTouched()
            || DatumB.isTouched() || DatumC.isTouched() || OriginX.isTouched()
            || OriginY.isTouched() || EndType.isTouched() || LeaderShape.isTouched()
            || LeaderSide.isTouched() || FrameAngle.isTouched()) {
            return 1;
        }
    }

    const DrawView* dv = getParentView();

    if (dv && dv->isTouched()) {
        return 1;
    }

    return DrawView::mustExecute();
}

App::DocumentObjectExecReturn* DrawGeomTolerance::execute()
{
    if (!keepUpdated()) {
        return App::DocumentObject::StdReturn;
    }

    requestPaint();

    return DrawView::execute();
}

void DrawGeomTolerance::handleXYLock()
{
    bool on = isLocked();

    OriginX.setStatus(App::Property::ReadOnly, on);
    OriginX.purgeTouched();

    OriginY.setStatus(App::Property::ReadOnly, on);
    OriginY.purgeTouched();

    DrawView::handleXYLock();
}

DrawView* DrawGeomTolerance::getParentView() const
{
    return freecad_cast<DrawView*>(SourceView.getValue());
}

QPointF DrawGeomTolerance::getOrigin() const
{
    return QPointF(OriginX.getValue(), OriginY.getValue());
}

void DrawGeomTolerance::setOrigin(const QPointF& pt)
{
    OriginX.setValue(pt.x());
    OriginY.setValue(pt.y());
}

void DrawGeomTolerance::setOrigin(const Base::Vector3d& pt)
{
    OriginX.setValue(pt.x);
    OriginY.setValue(pt.y);
}

PyObject* DrawGeomTolerance::getPyObject()
{
    if (PythonObject.is(Py::_None())) {
        PythonObject = Py::Object(new DrawGeomTolerancePy(this), true);
    }
    return Py::new_reference_to(PythonObject);
}

// Python Drawing feature ---------------------------------------------------------

namespace App
{
/// @cond DOXERR
PROPERTY_SOURCE_TEMPLATE(TechDraw::DrawGeomTolerancePython, TechDraw::DrawGeomTolerance)
template<>
const char* TechDraw::DrawGeomTolerancePython::getViewProviderName() const
{
    return "TechDrawGui::ViewProviderGeomTolerance";
}

template<>
PyObject* TechDraw::DrawGeomTolerancePython::getPyObject()
{
    if (PythonObject.is(Py::_None())) {
        PythonObject = Py::asObject(new FeaturePythonPyT<TechDraw::DrawGeomTolerancePy>(this));
    }
    return Py::new_reference_to(PythonObject);
}
/// @endcond

template class TechDrawExport FeaturePythonT<TechDraw::DrawGeomTolerance>;
}
