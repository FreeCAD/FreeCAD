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

#pragma once

#include <vector>

#include <QColor>
#include <QFont>
#include <QLineF>
#include <QPainterPath>
#include <QPen>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QSvgRenderer>
#include <QTransform>

#include <Mod/TechDraw/App/LineGenerator.h>
#include <Mod/TechDraw/TechDrawGlobal.h>

#include "QGIUserTypes.h"
#include "QGIView.h"

namespace TechDraw
{
class DrawGeomTolerance;
enum class ToleranceSymbol : int;
} // namespace TechDraw

namespace TechDrawGui
{

class QGIArrow;

class TechDrawGuiExport QGIGeomTolerance: public QGIView
{
    Q_OBJECT

public:
    enum { Type = UserType::QGIGeomTolerance };

    explicit QGIGeomTolerance();
    ~QGIGeomTolerance() override = default;

    int type() const override
    {
        return Type;
    }

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget = nullptr) override;
    void updateView(bool update = false) override;
    void draw() override;
    void drawBorder() override;

    TechDraw::DrawGeomTolerance* getGeomToleranceFeature() const;
    static QString symbolResourcePath(TechDraw::ToleranceSymbol symbol);

protected:
    void updateFrameVisibility() override;
    QVariant itemChange(GraphicsItemChange change, const QVariant& value) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

private:
    struct TextCell
    {
        QRectF rect;
        QPointF textBaselinePos;
        QString text;
    };

    void buildFrameLayout();
    void updateLeader();
    void syncArrowColor();
    void updateActiveColor();
    void loadRecoloredSymbolSvg(TechDraw::ToleranceSymbol symbol, double symbolSizeScene);
    QTransform frameTransform() const;
    QPen makeStylePen(int styleIndex, double widthMM, Qt::PenCapStyle solidCapStyle, Qt::PenJoinStyle joinStyle);
    QColor resolveNormalColor() const;
    QColor resolveActiveColor() const;

    QGIArrow* m_arrow{nullptr};
    TechDraw::LineGenerator m_lineGenerator;
    QSvgRenderer m_svgRenderer;
    QFont m_tolFont;
    QRectF m_boxRect;
    QRectF m_symbolRect;
    QRectF m_unrotatedFrameBounds{0.0, 0.0, 1.0, 1.0}; // m_boxRect + half pen
    QRectF m_frameBoundingRect{0.0, 0.0, 1.0, 1.0}; // rotated frame
    QRectF m_totalBoundingRect{0.0, 0.0, 1.0, 1.0}; // frame + m_leaderPath + m_arrow
    QPainterPath m_leaderPath;
    std::vector<QLineF> m_dividerLines;
    std::vector<TextCell> m_textCells;
    int m_frameLineStyle{1};
    int m_leaderLineStyle{1};
    double m_frameLineWidthMM{0.18};
    double m_leaderLineWidthMM{0.18};
    double m_frameLineWidthScene{1.8};
    double m_leaderLineWidthScene{1.8};
    double m_frameAngleDeg{0.0};
    QColor m_drawColor{Qt::black};
    bool m_isHoveredState{false};
    bool m_hasValidSvg{false};
};

} // namespace TechDrawGui
