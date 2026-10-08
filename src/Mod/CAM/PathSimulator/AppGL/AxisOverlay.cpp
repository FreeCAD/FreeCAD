// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2026 The FreeCAD project association AISBL              *
 *                                                                         *
 *   This file is part of FreeCAD.                                         *
 *                                                                         *
 *   FreeCAD is free software: you can redistribute it and/or modify it    *
 *   under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1 of the  *
 *   License, or (at your option) any later version.                       *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful, but        *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
 *   Lesser General Public License for more details.                       *
 *                                                                         *
 *   You should have received a copy of the GNU Lesser General Public     *
 *   License along with FreeCAD. If not, see                               *
 *   <https://www.gnu.org/licenses/>.                                      *
 *                                                                         *
 **************************************************************************/

#include "AxisOverlay.h"

#include <QFont>
#include <QPainter>
#include <QPen>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace CAMSimulator
{

namespace
{

// Sizes here are in screen points times mScale; the stroke helpers take pixels.

// the dark, half-transparent outline drawn under every stroke
const QColor OutlineColor = QColor::fromRgbF(0.06f, 0.07f, 0.08f, 0.55f);
// width of the outline on each side of a stroke, in points
constexpr float OutlineWidth = 0.75f;
// pixels; shorter strokes are skipped and no distance is divided by less
constexpr float MinPixels = 1e-3f;
// a clip-space w at or below this means the point is behind the eye
constexpr float MinClipW = 1e-6f;
// an arrowhead takes at most this share of its arrow's length
constexpr float MaxHeadShare = 0.6f;
// half the width of an arrowhead's base, relative to the head's length
constexpr float HeadHalfWidth = 0.42f;
// an axis letter's weight
constexpr int LabelWeight = QFont::Bold;

QColor toColor(const float color[4])
{
    return QColor::fromRgbF(color[0], color[1], color[2], color[3]);
}

// Unit direction for an axis letter past its tip; an axis shorter than minLength on screen
// (seen end-on) uses the up-right diagonal.
void labelDirection(float& dx, float& dy, float minLength)
{
    const float l = std::sqrt(dx * dx + dy * dy);
    if (l < minLength) {
        dx = 0.7f;
        dy = 0.7f;
    }
    else {
        dx /= l;
        dy /= l;
    }
}

}  // namespace

void AxisOverlay::SetColors(unsigned long x, unsigned long y, unsigned long z, unsigned long origin)
{
    const unsigned long packed[4] = {x, y, z, origin};
    for (int i = 0; i < 4; i++) {
        mColors[i][0] = ((packed[i] >> 24) & 0xff) / 255.f;
        mColors[i][1] = ((packed[i] >> 16) & 0xff) / 255.f;
        mColors[i][2] = ((packed[i] >> 8) & 0xff) / 255.f;
        mColors[i][3] = 1.f;
    }
}

void AxisOverlay::Begin(int width, int height, float scale)
{
    mWidth = std::max(width, 1);
    mHeight = std::max(height, 1);
    mScale = std::max(scale, 0.5f);
    mItems.clear();
}

bool AxisOverlay::Project(const mat4x4 clip, const vec3 p, float out[2], float* depth) const
{
    vec4 v = {p[0], p[1], p[2], 1};
    vec4 c;
    mat4x4_mul_vec4(c, clip, v);
    if (c[3] <= MinClipW) {
        return false;  // behind the eye
    }
    out[0] = (c[0] / c[3] * 0.5f + 0.5f) * mWidth;
    out[1] = (c[1] / c[3] * 0.5f + 0.5f) * mHeight;
    if (depth) {
        *depth = c[2] / c[3];
    }
    return true;
}

QPointF AxisOverlay::ToWidget(const float p[2]) const
{
    // pixels with GL's y up to the widget's points, y down
    return {p[0] / mScale, (mHeight - p[1]) / mScale};
}

void AxisOverlay::Segment(const float a[2], const float b[2], float width, const float color[4])
{
    const float dx = b[0] - a[0];
    const float dy = b[1] - a[1];
    if (std::sqrt(dx * dx + dy * dy) < MinPixels) {
        return;
    }
    QPainterPath path(ToWidget(a));
    path.lineTo(ToWidget(b));
    mItems.push_back({path, toColor(color), width / mScale, false});
}

void AxisOverlay::Triangle(const float p0[2], const float p1[2], const float p2[2], const float color[4])
{
    QPainterPath path(ToWidget(p0));
    path.lineTo(ToWidget(p1));
    path.lineTo(ToWidget(p2));
    path.closeSubpath();
    mItems.push_back({path, toColor(color), 0, true});
}

void AxisOverlay::Arrow(
    const float from[2],
    const float to[2],
    float width,
    float head,
    const float color[4]
)
{
    const float dx = to[0] - from[0];
    const float dy = to[1] - from[1];
    const float len = std::sqrt(dx * dx + dy * dy);
    if (len < MinPixels) {
        return;
    }
    // an axis seen nearly end-on looks short on screen, so its head shrinks with it
    head = std::min(head, len * MaxHeadShare);
    const float tx = dx / len;
    const float ty = dy / len;
    const float base[2] = {to[0] - tx * head, to[1] - ty * head};
    Segment(from, base, width, color);
    const float s0[2] = {base[0] - ty * head * HeadHalfWidth, base[1] + tx * head * HeadHalfWidth};
    const float s1[2] = {base[0] + ty * head * HeadHalfWidth, base[1] - tx * head * HeadHalfWidth};
    Triangle(to, s0, s1, color);
}

void AxisOverlay::Dot(const float at[2], float radius, const float color[4])
{
    QPainterPath path;
    path.addEllipse(ToWidget(at), radius / mScale, radius / mScale);
    mItems.push_back({path, toColor(color), 0, true});
}

void AxisOverlay::Label(const QString& text, const float at[2], float size, const float color[4])
{
    // the letters centered on at, size pixels high; laid out once for each text and size, as
    // laying out text every frame costs more than drawing it
    const int pixels = std::max(1, (int)std::lround(size / mScale));
    auto [found, added] = mLabels.try_emplace({text, pixels});
    if (added) {
        QFont font;
        font.setPixelSize(pixels);
        font.setWeight(QFont::Weight(LabelWeight));
        found->second.addText(0, 0, font, text);
        found->second.translate(-found->second.boundingRect().center());
    }
    QPainterPath path = found->second;
    path.translate(ToWidget(at));
    mItems.push_back({path, toColor(color), 0, true});
}

void AxisOverlay::CornerTriad(const mat4x4 rot)
{
    // upper right corner (GL y points up), clear of the controls along the bottom
    const float s = mScale;
    const float o[2] = {mWidth - 56 * s, mHeight - 56 * s};
    const float length = 36 * s;
    // rot[i] is axis i in view space; draw the farthest (lowest z) first
    int order[3] = {0, 1, 2};
    std::sort(order, order + 3, [&](int a, int b) { return rot[a][2] < rot[b][2]; });
    for (int i : order) {
        const float tip[2] = {o[0] + rot[i][0] * length, o[1] + rot[i][1] * length};
        Arrow(o, tip, 1.75f * s, 9 * s, mColors[i]);
        float lx = rot[i][0];
        float ly = rot[i][1];
        labelDirection(lx, ly, 0.25f);
        const float at[2] = {tip[0] + lx * 10 * s, tip[1] + ly * 10 * s};
        Label(QString(QChar("XYZ"[i])), at, 11 * s, mColors[i]);
    }
    const float neutral[4] = {0.85f, 0.87f, 0.9f, 1};
    Dot(o, 2.5f * s, neutral);
}

void AxisOverlay::Triad(const mat4x4 clip, const mat4x4 frame, float length, bool local)
{
    const float s = mScale;
    float o[2];
    if (!Project(clip, frame[3], o)) {
        return;
    }
    float tips[3][2];
    // a tip behind the eye keeps depth 0: it is not drawn, but the sort still compares it
    float depth[3] = {0, 0, 0};
    bool visible[3];
    for (int i = 0; i < 3; i++) {
        vec3 p;
        vec3_scale(p, frame[i], length);
        vec3_add(p, frame[3], p);
        visible[i] = Project(clip, p, tips[i], &depth[i]);
    }
    // draw the farthest tip first so nearer axes cover it
    int order[3] = {0, 1, 2};
    std::sort(order, order + 3, [&](int a, int b) { return depth[a] > depth[b]; });
    for (int i : order) {
        if (!visible[i]) {
            continue;
        }
        float color[4];
        for (int c = 0; c < 4; c++) {
            // a local frame uses lighter shades of the same colors (blended 45% toward white)
            color[c] = local && c < 3 ? mColors[i][c] + (1 - mColors[i][c]) * 0.45f : mColors[i][c];
        }
        Arrow(o, tips[i], (local ? 1.25f : 1.5f) * s, (local ? 8.f : 9.f) * s, color);
        float lx = tips[i][0] - o[0];
        float ly = tips[i][1] - o[1];
        labelDirection(lx, ly, 4 * s);
        const float at[2] = {tips[i][0] + lx * 11 * s, tips[i][1] + ly * 11 * s};
        // a work plane's letters are primed
        Label(QString(QChar("XYZ"[i])) + (local ? QStringLiteral("\u2032") : QString()), at, 11 * s, color);
    }
    Dot(o, (local ? 3.f : 4.f) * s, mColors[3]);
}

void AxisOverlay::Origin(const mat4x4 clip, const vec3 origin)
{
    float o[2];
    if (Project(clip, origin, o)) {
        Dot(o, 4.f * mScale, mColors[3]);
    }
}

void AxisOverlay::Rotary(
    const mat4x4 clip,
    const vec3 pivot,
    const vec3 dir,
    float halfLength,
    float radius,
    int colorIndex,
    char name
)
{
    const float s = mScale;
    const float* color = mColors[std::clamp(colorIndex, 0, 2)];
    vec3 d;
    vec3_norm(d, dir);
    // the axis line runs from a to b; b is its positive end
    vec3 half, a, b;
    vec3_scale(half, d, halfLength);
    vec3_sub(a, pivot, half);
    vec3_add(b, pivot, half);
    float sa[2], sb[2];
    if (Project(clip, a, sa) && Project(clip, b, sb)) {
        const float faint[4] = {color[0], color[1], color[2], 0.8f};
        Segment(sa, sb, 1.f * s, faint);
    }
    // Arc at the positive end; u and v span the plane normal to the axis, so u toward v is a
    // positive turn. seed is any vector not parallel to the axis.
    vec3 seed = {1, 0, 0};
    if (std::fabs(d[0]) > 0.6f) {
        seed[0] = 0;
        seed[1] = 1;
    }
    vec3 u, v;
    vec3_mul_cross(u, d, seed);
    vec3_norm(u, u);
    vec3_mul_cross(v, d, u);
    const int n = 28;                                      // segments in the arc
    const float sweep = 1.5f * std::numbers::pi_v<float>;  // three quarters of a turn
    float prev[2] = {0, 0};
    bool havePrev = false;
    float start[2] = {0, 0};
    bool startShown = false;  // the letter goes by the arc's start, so only when it is in view
    for (int i = 0; i <= n; i++) {
        const float t = sweep * i / n;
        vec3 p;
        for (int c = 0; c < 3; c++) {
            p[c] = b[c] + radius * (std::cos(t) * u[c] + std::sin(t) * v[c]);
        }
        float sp[2];
        if (!Project(clip, p, sp)) {
            havePrev = false;
            continue;
        }
        if (i == 0) {
            start[0] = sp[0];
            start[1] = sp[1];
            startShown = true;
        }
        if (havePrev && i < n) {
            Segment(prev, sp, 1.5f * s, color);
        }
        if (havePrev && i == n) {
            // the last segment is drawn as the arrow, pointing the way the turn goes
            float from[2] = {prev[0], prev[1]};
            const float dx = sp[0] - prev[0];
            const float dy = sp[1] - prev[1];
            const float l = std::sqrt(dx * dx + dy * dy);
            if (l > MinPixels) {
                // make the arrow at least 10 points long so its head is readable
                from[0] = sp[0] - dx / l * std::max(l, 10 * s);
                from[1] = sp[1] - dy / l * std::max(l, 10 * s);
            }
            Arrow(from, sp, 1.5f * s, 9 * s, color);
        }
        prev[0] = sp[0];
        prev[1] = sp[1];
        havePrev = true;
    }
    // the axis letter next to where the arc starts, offset away from the axis
    float c0[2];
    if (startShown && Project(clip, b, c0)) {
        float lx = start[0] - c0[0];
        float ly = start[1] - c0[1];
        const float l = std::sqrt(lx * lx + ly * ly);
        if (l > MinPixels) {
            lx /= l;
            ly /= l;
        }
        const float at[2] = {start[0] + lx * 12 * s, start[1] + ly * 12 * s};
        Label(QString(QChar(name)), at, 12 * s, color);
    }
}

void AxisOverlay::Paint(QPainter& painter) const
{
    if (mItems.empty()) {
        return;
    }
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    // all outlines first, so every stroke's fill is drawn over every outline
    const float outline = 2 * OutlineWidth;
    for (const Item& item : mItems) {
        painter.strokePath(
            item.path,
            QPen(OutlineColor, item.width + outline, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin)
        );
    }
    for (const Item& item : mItems) {
        if (item.fill) {
            painter.fillPath(item.path, item.color);
        }
        else {
            painter.strokePath(
                item.path,
                QPen(item.color, item.width, Qt::SolidLine, Qt::FlatCap, Qt::RoundJoin)
            );
        }
    }
    painter.restore();
}

}  // namespace CAMSimulator
