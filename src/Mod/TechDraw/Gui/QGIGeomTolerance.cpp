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
#include <cmath>

#include <QByteArray>
#include <QFile>
#include <QFontMetricsF>
#include <QGraphicsSceneHoverEvent>
#include <QIODevice>
#include <QPainter>
#include <QPainterPathStroker>
#include <QPen>
#include <QPolygonF>
#include <QStyleOptionGraphicsItem>

#include <Base/Console.h>
#include <Base/Tools.h>
#include <Mod/TechDraw/App/ArrowPropEnum.h>
#include <Mod/TechDraw/App/DrawGeomTolerance.h>
#include <Mod/TechDraw/App/LineGroup.h>
#include <Mod/TechDraw/App/Preferences.h>

#include "QGIGeomTolerance.h"
#include "DrawGuiUtil.h"
#include "PreferencesGui.h"
#include "QGIArrow.h"
#include "Rez.h"
#include "ViewProviderGeomTolerance.h"
#include "ZVALUE.h"

using namespace TechDraw;
using namespace TechDrawGui;

QGIGeomTolerance::QGIGeomTolerance()
{
    setCacheMode(QGraphicsItem::NoCache);
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemSendsScenePositionChanges, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);

    m_arrow = new QGIArrow();
    addToGroup(m_arrow);
    m_arrow->setZValue(ZVALUE::DIMENSION);
    m_arrow->hide();

    setZValue(ZVALUE::DIMENSION);
    hideFrame();
}

TechDraw::DrawGeomTolerance* QGIGeomTolerance::getGeomToleranceFeature() const
{
    return getViewObject<TechDraw::DrawGeomTolerance>();
}

void QGIGeomTolerance::updateView(bool update)
{
    QGIView::updateView(update);
    draw();
}

void QGIGeomTolerance::draw()
{
    QGIView::draw();
    if (!isVisible()) {
        return;
    }

    buildFrameLayout();
    updateLeader();
    update();
}

void QGIGeomTolerance::drawBorder()
{
    // Geometric tolerance frames never use a dashed view border
}

void QGIGeomTolerance::updateFrameVisibility()
{
    hideFrame();
}

QVariant QGIGeomTolerance::itemChange(GraphicsItemChange change, const QVariant& value)
{
    const QVariant result = QGIView::itemChange(change, value);
    if (change == ItemSelectedHasChanged && scene()) {
        updateActiveColor();
    }
    else if ((change == ItemPositionHasChanged || change == ItemParentHasChanged) && scene()) {
        updateLeader();
    }
    return result;
}

void QGIGeomTolerance::hoverEnterEvent(QGraphicsSceneHoverEvent* event)
{
    m_isHoveredState = true;
    QGIView::hoverEnterEvent(event);
    updateActiveColor();
}

void QGIGeomTolerance::hoverLeaveEvent(QGraphicsSceneHoverEvent* event)
{
    m_isHoveredState = false;
    QGIView::hoverLeaveEvent(event);
    updateActiveColor();
}

QColor QGIGeomTolerance::resolveNormalColor() const
{
    if (auto* vp = getViewProvider<ViewProviderGeomTolerance>(getViewObject())) {
        const Base::Color accessible = Preferences::getAccessibleColor(vp->Color.getValue());
        return accessible.asValue<QColor>();
    }
    return PreferencesGui::getAccessibleQColor(PreferencesGui::dimQColor());
}

QColor QGIGeomTolerance::resolveActiveColor() const
{
    if (isSelected()) {
        return const_cast<QGIGeomTolerance*>(this)->getSelectColor();
    }
    if (m_isHoveredState) {
        return const_cast<QGIGeomTolerance*>(this)->getPreColor();
    }
    return resolveNormalColor();
}

void QGIGeomTolerance::syncArrowColor()
{
    if (!m_arrow) {
        return;
    }

    m_arrow->setNormalColor(m_drawColor);
    m_arrow->setFillColor(m_drawColor);
    m_arrow->setPrettyNormal();
    m_arrow->update();
}

void QGIGeomTolerance::updateActiveColor()
{
    const QColor nextColor = resolveActiveColor();
    if (nextColor == m_drawColor) {
        return;
    }

    m_drawColor = nextColor;
    if (const auto* feat = getGeomToleranceFeature()) {
        const auto symbol = static_cast<ToleranceSymbol>(feat->ToleranceType.getValue());
        loadRecoloredSymbolSvg(symbol, m_symbolRect.width());
    }
    syncArrowColor();
    update();
}

QString QGIGeomTolerance::symbolResourcePath(ToleranceSymbol symbol)
{
    switch (symbol) {
        case ToleranceSymbol::Straightness:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Straightness.svg");
        case ToleranceSymbol::Flatness:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Flatness.svg");
        case ToleranceSymbol::Circularity:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Circularity.svg");
        case ToleranceSymbol::Cylindricity:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Cylindricity.svg");
        case ToleranceSymbol::ProfileOfALine:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_ProfileLine.svg");
        case ToleranceSymbol::ProfileOfASurface:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_ProfileSurface.svg");
        case ToleranceSymbol::Parallelism:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Parallelism.svg");
        case ToleranceSymbol::Perpendicularity:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Perpendicularity.svg");
        case ToleranceSymbol::Angularity:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Angularity.svg");
        case ToleranceSymbol::CircularRunout:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_CircularRunout.svg");
        case ToleranceSymbol::TotalRunout:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_TotalRunout.svg");
        case ToleranceSymbol::Position:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Position.svg");
        case ToleranceSymbol::Concentricity:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Concentricity.svg");
        case ToleranceSymbol::Symmetry:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Symmetry.svg");
        default:
            return QStringLiteral(":/icons/gt/tolerance_symbols/GT_Tol_Position.svg");
    }
}

void QGIGeomTolerance::loadRecoloredSymbolSvg(ToleranceSymbol symbol, double symbolSizeScene)
{
    const QString resPath = symbolResourcePath(symbol);
    QFile svgFile(resPath);
    if (!svgFile.open(QIODevice::ReadOnly)) {
        Base::Console().warning("QGIGeomTolerance: failed to open SVG resource '{}'\n", qPrintable(resPath));
        m_hasValidSvg = false;
        return;
    }

    QString svgXml = QString::fromUtf8(svgFile.readAll());
    svgFile.close();

    constexpr double svgViewBoxSize = 64.0;
    const double safeSymbolSize = std::max(1.0, symbolSizeScene);
    const double svgStrokeWidth = m_frameLineWidthScene * (svgViewBoxSize / safeSymbolSize);

    svgXml.replace(QStringLiteral("stroke-width=\"4.5\""),
                   QStringLiteral("stroke-width=\"%1\"").arg(svgStrokeWidth, 0, 'f', 2));
    svgXml.replace(QStringLiteral("#2e3436"),
                    m_drawColor.name(QColor::HexRgb),
                    Qt::CaseInsensitive);

    const QByteArray modifiedBytes = svgXml.toUtf8();
    m_hasValidSvg = m_svgRenderer.load(modifiedBytes);
    if(!m_hasValidSvg) {
        Base::Console().warning("QGIGeomTolerance: invalid SVG content in '{}'\n", qPrintable(resPath));
    }
}

QTransform QGIGeomTolerance::frameTransform() const
{
    QTransform xf;
    if (std::abs(m_frameAngleDeg) > 1e-6) {
        xf.rotate(-m_frameAngleDeg);
    }
    return xf;
}

QPen QGIGeomTolerance::makeStylePen(int styleIndex, double widthMM, Qt::PenCapStyle solidCapStyle, Qt::PenJoinStyle joinStyle)
{
    if (styleIndex <= 0) {
        return QPen(Qt::NoPen);
    }

    const double safeWidthMM = std::max(0.01, widthMM);
    QPen pen = m_lineGenerator.getLinePen(static_cast<std::size_t>(styleIndex), safeWidthMM);
    if (pen.style() == Qt::NoPen) {
        return pen;
    }

    pen.setWidthF(Rez::guiX(safeWidthMM));
    pen.setColor(m_drawColor);
    pen.setCapStyle(pen.style() == Qt::CustomDashLine ? Qt::FlatCap : solidCapStyle); // Uses FlatCap on dashes so gaps do not close up
    pen.setJoinStyle(joinStyle);
    return pen;
}

void QGIGeomTolerance::buildFrameLayout()
{
    TechDraw::DrawGeomTolerance* feat = getGeomToleranceFeature();
    if (!feat || feat->isRestoring()) {
        return;
    }

    std::string fontFamily = Preferences::labelFont();
    double fontSizeMM = Preferences::dimFontSizeMM();
    const double defaultThinMM = TechDraw::LineGroup::getDefaultWidth("Thin");
    double frameWidthMM = defaultThinMM;
    double leaderWidthMM = defaultThinMM;
    int frameStyle = 1;
    int leaderStyle = 1;

    if (auto* vp = getViewProvider<ViewProviderGeomTolerance>(feat)) {
        fontFamily = vp->Font.getValue();
        fontSizeMM = vp->FontSize.getValue();
        frameStyle = static_cast<int>(vp->FrameLineStyle.getValue());
        frameWidthMM = vp->FrameLineWidth.getValue();
        leaderStyle = static_cast<int>(vp->LeaderLineStyle.getValue());
        leaderWidthMM = vp->LeaderLineWidth.getValue();
    }

    fontSizeMM = std::max(0.1, fontSizeMM);
    m_frameLineWidthMM = std::max(0.01, frameWidthMM);
    m_leaderLineWidthMM = std::max(0.01, leaderWidthMM);
    m_frameLineStyle = std::max(0, frameStyle);
    m_leaderLineStyle = std::max(0, leaderStyle);
    m_frameLineWidthScene = Rez::guiX(m_frameLineWidthMM);
    m_leaderLineWidthScene = Rez::guiX(m_leaderLineWidthMM);
    m_frameAngleDeg = feat->FrameAngle.getValue();

    const double textHeightScene = Rez::guiX(fontSizeMM);
    const int pixelSize = std::max(1, QGIView::exactFontSize(fontFamily, fontSizeMM));

    m_tolFont = QFont(QString::fromUtf8(fontFamily.c_str()));
    m_tolFont.setPixelSize(pixelSize);

    const QFontMetricsF fm(m_tolFont);
    const double capHeight = (fm.capHeight() > 0.0) ? fm.capHeight() : (fm.ascent() * 0.7);

    const double frameHeight = 2.0 * textHeightScene;
    const double topY = -0.5 * frameHeight;
    const double bottomY = 0.5 * frameHeight;
    const double textPaddingX = 0.5 * textHeightScene;

    m_drawColor = resolveActiveColor();

    double cursorX = 0.0; // tracks the cell divider position

    // --- Cell 0: Tolerance Symbol Square ---
    const double symbolCellWidth = frameHeight;         // _____________________
    const double symbolMargin = 0.10 * frameHeight;     // |                     |
    const QRectF nextSymbolRect(                        // |   ______________    |
        cursorX + symbolMargin,                         // |   |            |    |
        topY + symbolMargin,                            // |   |            |    |
        symbolCellWidth - 2.0 * symbolMargin,           // |  |m_svgRenderer|    |
        frameHeight - 2.0 * symbolMargin                // |   |            |    |
    );                                                  // |   |____________|    |
                                                        // |_____________________|
    cursorX += symbolCellWidth;                         // I hope this helps imagining it :)

    const auto symbol = static_cast<ToleranceSymbol>(feat->ToleranceType.getValue());
    loadRecoloredSymbolSvg(symbol, nextSymbolRect.width());

    // --- Cells 1..N: ToleranceValue + Non-Empty Datums (DatumA, DatumB, DatumC) ---
    std::vector<QLineF> nextDividers;
    std::vector<TextCell> nextTextCells;

    // lambda to measure and append one cell
    auto appendTextCell = [&](const std::string& rawStdStr, bool keepWhenEmpty) {
        const QString cellStr = QString::fromUtf8(rawStdStr.c_str());
        if (cellStr.isEmpty() && !keepWhenEmpty) {
            return;
        }

        nextDividers.emplace_back(cursorX, topY, cursorX, bottomY);

        const double advanceWidth = fm.horizontalAdvance(cellStr);
        const double cellWidth = std::max(frameHeight, advanceWidth + 2.0 * textPaddingX);
        const QRectF cellRect(cursorX, topY, cellWidth, frameHeight);
        const QPointF baselinePos(cellRect.center().x() - 0.5 * advanceWidth,
                                  cellRect.center().y() + 0.5 * capHeight);
        nextTextCells.push_back(TextCell{cellRect, baselinePos, cellStr});
        cursorX += cellWidth;
    };

    appendTextCell(feat->ToleranceValue.getValue(), true);
    appendTextCell(feat->DatumA.getValue(), false);
    appendTextCell(feat->DatumB.getValue(), false);
    appendTextCell(feat->DatumC.getValue(), false);

    const QRectF nextBoxRect(0.0, topY, cursorX, frameHeight);
    const double halfPen = 0.5 * m_frameLineWidthScene;
    const QRectF unrotatedBounds = nextBoxRect.adjusted(-halfPen, -halfPen, halfPen, halfPen);
    const QRectF rotatedBounds = frameTransform().mapRect(unrotatedBounds);


    m_symbolRect = nextSymbolRect;
    m_dividerLines = std::move(nextDividers);
    m_textCells = std::move(nextTextCells);
    m_boxRect = nextBoxRect;
    m_unrotatedFrameBounds = unrotatedBounds;
    m_frameBoundingRect = rotatedBounds;
}

// IMO this function got alot of calculations
// so I will explain most of what's happening
void QGIGeomTolerance::updateLeader()
{
    QPainterPath nextLeaderPath;
    TechDraw::DrawGeomTolerance* feat = getGeomToleranceFeature();
    if (feat && !feat->isRestoring() && !m_boxRect.isEmpty()) {
        if (TechDraw::DrawView* parentView = feat->getParentView()) { // has SourceView
            const Base::Vector3d originModel(
                feat->OriginX.getValue(),
                feat->OriginY.getValue(),
                0.0 // Z
            );
            const Base::Vector3d tipInParentVec = DrawGuiUtil::toGuiPoint(parentView, originModel);
            const QPointF tipLocal = mapFromParent(QPointF(tipInParentVec.x, tipInParentVec.y));

            // Get the transformation that converts the frame's unrotated coordinates into
            // the item's rotated coordinates
            const QTransform toItem = frameTransform();

            // Prepare the inverse transformation, which lets us calculate the leader's route
            // as if the frame were horizontal
            QTransform toFrame;
            if (std::abs(m_frameAngleDeg) > 1e-6) {
                toFrame.rotate(m_frameAngleDeg);
            }

            // Position of the arrow attachment point relative to the
            // unrotated frame. All routing decisions below use this point
            // rather than tipLocal so that they remain independent of
            // the frame's rotation
            const QPointF tipInFrame = toFrame.map(tipLocal);

            const auto sideMode = static_cast<LeaderSide>(feat->LeaderSide.getValue());
            bool useLeft = true;
            if (sideMode == LeaderSide::Left) {
                useLeft = true;
            }
            else if (sideMode == LeaderSide::Right) {
                useLeft = false;
            }
            else {
                useLeft = (tipInFrame.x() <= m_boxRect.center().x());
            }

            const double uAnchor = useLeft ? m_boxRect.left() : m_boxRect.right();
            const double vAnchor = m_boxRect.center().y();
            const double outwardSign = useLeft ? -1.0 : 1.0;
            const double kinkLen = m_boxRect.height();

            const auto shapeMode = static_cast<LeaderShape>(feat->LeaderShape.getValue());
            std::vector<QPointF> ptsInFrame;
            ptsInFrame.reserve(4);
            ptsInFrame.emplace_back(uAnchor, vAnchor); // Every routing style starts at the midpoint of the selected frame edge

            if (shapeMode == LeaderShape::Bent) {
                // Add a horizontal shoulder extending outward from the frame;
                // the final segment will connect this point directly to the arrow tip
                ptsInFrame.emplace_back(uAnchor + outwardSign * kinkLen, vAnchor);
            }
            else if (shapeMode == LeaderShape::Perpendicular) {
                // Calculates whether the arrow attachment point is in front of
                // or behind the selected frame edge
                const double forwardDist = (tipInFrame.x() - uAnchor) * outwardSign;

                // X coordinate of the vertical middle section
                // If the target is in front of the selected edge, place
                // this section halfway between the edge and the target
                // Otherwise, extend outward by kinkLen first so that the
                // leader routes around the frame instead of crossing it
                const double uMid = (forwardDist > 1e-6)
                    ? (0.5 * (uAnchor + tipInFrame.x()))
                    : (uAnchor + outwardSign * kinkLen);

                ptsInFrame.emplace_back(uMid, vAnchor);// First elbow: extend horizontally from the frame edge
                ptsInFrame.emplace_back(uMid, tipInFrame.y());// Second elbow: turn vertically until aligned with the target's Y coordinate
            }

            // Append the target as the final waypoint. This produces:
            // Straight       -> 2 points
            // Bent           -> 3 points
            // Perpendicular  -> 4 points
            ptsInFrame.push_back(tipInFrame);

            // The routing points were calculated in the unrotated frame
            // coordinate system. Convert them back into item coordinates
            // so that QPainterPath can draw them in the item's coordinate space
            std::vector<QPointF> ptsLocal;
            ptsLocal.reserve(ptsInFrame.size());
            for (const QPointF& ptF : ptsInFrame) {
                ptsLocal.push_back(toItem.map(ptF));
            }

            // The final leader segment connects the second-to-last waypoint
            // (the last elbow, or the starting point for Straight routing)
            // to the arrow attachment point.
            const QPointF prevPt = ptsLocal[ptsLocal.size() - 2];

            // Direction and length of the final segment, expressed in item
            // coordinates. These values are used to orient the arrowhead and
            // calculate where the visible leader line should stop
            const QPointF lastSegVec = tipLocal - prevPt;
            const double lastSegLen = std::hypot(lastSegVec.x(), lastSegVec.y());


            constexpr double minDirLen = 1e-6;
            // Fallback direction used when the final segment has effectively
            // zero length. It points outward from the selected frame edge
            const QPointF fallbackDir = toItem.map(QPointF(outwardSign, 0.0));

            // Unit direction of the final segment. Normalization gives us
            // a direction vector of length 1, allowing distances to be
            // measured along the segment without recalculating its direction
            const QPointF unitDir = (lastSegLen > minDirLen)
                ? QPointF(lastSegVec.x() / lastSegLen, lastSegVec.y() / lastSegLen)
                : fallbackDir;

            const auto endType = static_cast<ArrowType>(feat->EndType.getValue());
            const double arrowSizeMM = QGIArrow::getPrefArrowSize();
            double overlapScene = 0.0;
            if (endType == ArrowType::NONE || m_leaderLineStyle <= 0 || !m_arrow) {
                if (m_arrow) {
                    m_arrow->hide();
                }
            }
            else {
                overlapScene = Rez::guiX(QGIArrow::getOverlapAdjust(endType, arrowSizeMM));
                const double angleDeg = Base::toDegrees(std::atan2(unitDir.y(), unitDir.x()));
                m_arrow->setStyle(endType);
                m_arrow->setSize(arrowSizeMM);
                m_arrow->setWidth(m_leaderLineWidthScene);
                m_arrow->draw();
                m_arrow->setPos(tipLocal);
                m_arrow->setRotation(angleDeg);
                syncArrowColor();
                m_arrow->show();
            }

            // Straight routing needs no intermediate elbows. Bent and
            // Perpendicular routing must first draw the path through their
            // intermediate waypoints, stopping before the final arrow segment
            if (ptsLocal.size() > 2) {
                nextLeaderPath.moveTo(ptsLocal.front());

                // Connect every intermediate waypoint in order
                // The final target is intentionally excluded because the
                // last segment needs to account for arrowhead overlap
                for (std::size_t i = 1; i + 1 < ptsLocal.size(); ++i) {
                    nextLeaderPath.lineTo(ptsLocal[i]);
                }
            }

            // Draw the final segment only when enough distance remains
            // after accounting for the arrowhead's required setback
            if (lastSegLen > overlapScene && lastSegLen > minDirLen) {

                // Move backward from the arrow tip along the final segment
                // by the required overlap distance. This prevents the line
                // from protruding into the arrowhead
                const QPointF lineEnd = tipLocal - unitDir * overlapScene;

                // Straight routing has no intermediate points, so start
                // its path directly at the frame attachment point
                if (nextLeaderPath.isEmpty()) {
                    nextLeaderPath.moveTo(prevPt);
                }
                nextLeaderPath.lineTo(lineEnd);
            }
        }
        else if (m_arrow) { // no SourceView
            m_arrow->hide();
        }
    }
    else if (m_arrow) { // Feature is null or restoring
        m_arrow->hide();
    }
    QRectF nextTotalRect = m_frameBoundingRect;
    if(!nextLeaderPath.isEmpty()) {
        const double halfLeaderPen = 0.5 * m_leaderLineWidthScene;
        nextTotalRect = nextTotalRect.united(
            nextLeaderPath.boundingRect().adjusted(-halfLeaderPen, -halfLeaderPen, halfLeaderPen, halfLeaderPen)
        );
    }
    if (m_arrow && m_arrow->isVisible()) {
        nextTotalRect = nextTotalRect.united(
            m_arrow->mapRectToParent(m_arrow->boundingRect())
        );
    }
    if (m_totalBoundingRect != nextTotalRect) {
        prepareGeometryChange();
    }
    m_leaderPath = std::move(nextLeaderPath);
    m_totalBoundingRect = nextTotalRect;
    update();
}

QRectF QGIGeomTolerance::boundingRect() const
{
    return m_totalBoundingRect;
}

QPainterPath QGIGeomTolerance::shape() const
{
    QPainterPath path;
    path.setFillRule(Qt::WindingFill);
    if(!m_unrotatedFrameBounds.isEmpty()) {
        path.addPolygon(frameTransform().map(QPolygonF(m_unrotatedFrameBounds)));
        path.closeSubpath();
    }
    if (!m_leaderPath.isEmpty() && m_leaderLineStyle > 0) {
        QPainterPathStroker stroker;
        constexpr double minHitWidthScene = 6.0;
        stroker.setWidth(std::max(m_leaderLineWidthScene, minHitWidthScene));
        stroker.setCapStyle(Qt::RoundCap);
        stroker.setJoinStyle(Qt::RoundJoin);
        path.addPath(stroker.createStroke(m_leaderPath));
    }
    if (m_arrow && m_arrow->isVisible()) {
        path.addPath(mapFromItem(m_arrow, m_arrow->shape()));
    }
    return path;
}

void QGIGeomTolerance::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    if (!m_boxRect.isEmpty()) {
        painter->save(); // Outer save
        painter->setRenderHint(QPainter::Antialiasing, true);

        if (!m_leaderPath.isEmpty()) {
            const QPen leaderPen = makeStylePen(
                m_leaderLineStyle,
                m_leaderLineWidthMM,
                Qt::FlatCap,
                Qt::RoundJoin
            );
            if (leaderPen.style() != Qt::NoPen) {
                painter->setPen(leaderPen);
                painter->setBrush(Qt::NoBrush);
                painter->drawPath(m_leaderPath);
            }
        }

        painter->save();// Inner save

        if (std::abs(m_frameAngleDeg) > 1e-6) {
            painter->rotate(-m_frameAngleDeg);
        }

        QPen framePen = makeStylePen(
            m_frameLineStyle,
            m_frameLineWidthMM,
            Qt::SquareCap,
            Qt::MiterJoin
        );
        if (framePen.style() != Qt::NoPen) {
            painter->setPen(framePen);
            painter->setBrush(Qt::NoBrush);
            painter->drawRect(m_boxRect);

            framePen.setCapStyle(Qt::FlatCap);
            painter->setPen(framePen);
            for (const QLineF& divider : m_dividerLines) {
                painter->drawLine(divider);
            }
        }

        if (m_hasValidSvg && !m_symbolRect.isEmpty()) {
            m_svgRenderer.render(painter, m_symbolRect);
        }

        painter->setFont(m_tolFont);
        painter->setPen(QPen(m_drawColor));
        for (const TextCell& cell : m_textCells) {
            if (!cell.text.isEmpty()) {
                painter->drawText(cell.textBaselinePos, cell.text);
            }
        }

        painter->restore();// Pops inner save
        painter->restore();// Pops outer save
    }

    QGIView::paint(painter, option, widget);
}

#include <Mod/TechDraw/Gui/moc_QGIGeomTolerance.cpp>
