// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   This file is part of the FreeCAD CAx development system.              *
 *                                                                         *
 *   This library is free software; you can redistribute it and/or         *
 *   modify it under the terms of the GNU Library General Public           *
 *   License as published by the Free Software Foundation; either          *
 *   version 2 of the License, or (at your option) any later version.      *
 *                                                                         *
 *   This library  is distributed in the hope that it will be useful,      *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU Library General Public License for more details.                  *
 *                                                                         *
 *   You should have received a copy of the GNU Library General Public     *
 *   License along with this library; see the file COPYING.LIB. If not,    *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,         *
 *   Suite 330, Boston, MA  02111-1307, USA                                *
 *                                                                         *
 ***************************************************************************/

#include "StepWireframe.h"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>

namespace StepWireframe
{

namespace
{

using Id = std::uint32_t;
using View = std::string_view;
using Args = std::vector<View>;

// Caps that keep a pathological file from running away.
constexpr size_t MaxSegments = 2'000'000;
constexpr size_t MaxInstances = 200'000;
constexpr size_t MaxDepth = 64;
// Segments per full circle when stepping arcs.
constexpr int ArcSteps = 24;
constexpr double Tau = 6.283185307179586476925286766559;

bool isSpace(char c)
{
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

bool isWordChar(char c)
{
    return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_';
}

View trim(View s)
{
    while (!s.empty() && isSpace(s.front())) {
        s.remove_prefix(1);
    }
    while (!s.empty() && isSpace(s.back())) {
        s.remove_suffix(1);
    }
    return s;
}

bool contains(View s, View what)
{
    return s.find(what) != View::npos;
}

std::optional<double> parseNumber(View s)
{
    s = trim(s);
    if (!s.empty() && s.front() == '+') {
        s.remove_prefix(1);
    }
    if (s.empty()) {
        return std::nullopt;
    }
    double value = 0.0;
    auto res = std::from_chars(s.data(), s.data() + s.size(), value);
    if (res.ec != std::errc() || res.ptr != s.data() + s.size() || !std::isfinite(value)) {
        return std::nullopt;
    }
    return value;
}

// -------------------------------------------------------------- entities --

struct Entity
{
    View body;  // after "#id=": NAME(args) or a complex (A(..) B(..))
    View name;  // primary type name, empty for a complex entity
};

// Every #n in s outside of strings, in order of appearance.
std::vector<Id> scanRefs(View s)
{
    std::vector<Id> out;
    bool inStr = false;
    size_t i = 0;
    while (i < s.size()) {
        char c = s[i];
        if (inStr) {
            if (c == '\'') {
                inStr = false;
            }
        }
        else if (c == '\'') {
            inStr = true;
        }
        else if (c == '#') {
            size_t j = i + 1;
            while (j < s.size() && s[j] >= '0' && s[j] <= '9') {
                ++j;
            }
            if (j > i + 1 && j - (i + 1) <= 10) {
                unsigned long long n = 0;
                std::from_chars(s.data() + i + 1, s.data() + j, n);
                if (n <= UINT32_MAX) {
                    out.push_back(static_cast<Id>(n));
                }
            }
            i = j;
            continue;
        }
        ++i;
    }
    return out;
}

// The slice from the '(' at `open` to its matching ')', inclusive.
std::optional<View> balanced(View s, size_t open)
{
    int depth = 0;
    bool inStr = false;
    for (size_t i = open; i < s.size(); ++i) {
        char c = s[i];
        if (inStr) {
            if (c == '\'') {
                inStr = false;
            }
        }
        else if (c == '\'') {
            inStr = true;
        }
        else if (c == '(') {
            ++depth;
        }
        else if (c == ')') {
            --depth;
            if (depth == 0) {
                return s.substr(open, i - open + 1);
            }
        }
    }
    return std::nullopt;
}

// Locates `name(` as a whole type name inside a simple or complex body and
// returns its argument list including the parentheses. Exporters such as
// SolidWorks write "NAME (args)", and EXPRESS allows whitespace there, so
// spaces before the parenthesis are skipped.
std::optional<View> findType(View body, View name)
{
    size_t from = 0;
    while (from <= body.size()) {
        size_t at = body.find(name, from);
        if (at == View::npos) {
            return std::nullopt;
        }
        bool beforeOk = at == 0 || !isWordChar(body[at - 1]);
        size_t after = at + name.size();
        while (after < body.size() && isSpace(body[after])) {
            ++after;
        }
        bool afterOk = after < body.size() && body[after] == '(';
        if (beforeOk && afterOk) {
            return balanced(body, after);
        }
        from = at + 1;
    }
    return std::nullopt;
}

// Splits "(a,b,(c,d),'e,f')" into its top-level arguments.
Args topArgs(View list)
{
    if (list.size() >= 2 && list.front() == '(' && list.back() == ')') {
        list = list.substr(1, list.size() - 2);
    }
    Args out;
    int depth = 0;
    bool inStr = false;
    size_t start = 0;
    for (size_t i = 0; i < list.size(); ++i) {
        char c = list[i];
        if (inStr) {
            if (c == '\'') {
                inStr = false;
            }
        }
        else if (c == '\'') {
            inStr = true;
        }
        else if (c == '(') {
            ++depth;
        }
        else if (c == ')') {
            --depth;
        }
        else if (c == ',' && depth == 0) {
            out.push_back(trim(list.substr(start, i - start)));
            start = i + 1;
        }
    }
    View last = trim(list.substr(start));
    if (!last.empty() || !out.empty()) {
        out.push_back(last);
    }
    return out;
}

std::optional<Id> refOf(View tok)
{
    tok = trim(tok);
    if (tok.size() < 2 || tok.front() != '#') {
        return std::nullopt;
    }
    tok.remove_prefix(1);
    if (tok.size() > 10) {
        return std::nullopt;
    }
    unsigned long long n = 0;
    auto res = std::from_chars(tok.data(), tok.data() + tok.size(), n);
    if (res.ec != std::errc() || res.ptr != tok.data() + tok.size() || n > UINT32_MAX) {
        return std::nullopt;
    }
    return static_cast<Id>(n);
}

std::optional<Point3> triple(View tok)
{
    Args parts = topArgs(tok);
    if (parts.size() < 3) {
        return std::nullopt;
    }
    Point3 p {};
    for (size_t k = 0; k < 3; ++k) {
        auto v = parseNumber(parts[k]);
        if (!v) {
            return std::nullopt;
        }
        p[k] = *v;
    }
    return p;
}

bool has(const Entity& e, View name)
{
    if (e.name == name) {
        return true;
    }
    return e.name.empty() && findType(e.body, name).has_value();
}

// The primary name, or the first type name of a complex entity.
View kindOf(const Entity& e)
{
    if (!e.name.empty()) {
        return e.name;
    }
    View inner = e.body;
    while (!inner.empty() && inner.front() == '(') {
        inner.remove_prefix(1);
    }
    size_t end = inner.find('(');
    return trim(inner.substr(0, end == View::npos ? inner.size() : end));
}

std::optional<Args> argsOf(const Entity& e, View name)
{
    auto list = findType(e.body, name);
    if (!list) {
        return std::nullopt;
    }
    return topArgs(*list);
}

std::optional<Id> refAt(const Args& a, size_t i)
{
    return i < a.size() ? refOf(a[i]) : std::nullopt;
}

std::optional<Entity> parseStatement(View stmt, Id& id)
{
    if (stmt.empty() || stmt.front() != '#') {
        return std::nullopt;
    }
    stmt.remove_prefix(1);
    size_t eq = stmt.find('=');
    if (eq == View::npos) {
        return std::nullopt;
    }
    View num = trim(stmt.substr(0, eq));
    unsigned long long n = 0;
    if (num.empty() || num.size() > 10) {
        return std::nullopt;
    }
    auto res = std::from_chars(num.data(), num.data() + num.size(), n);
    if (res.ec != std::errc() || res.ptr != num.data() + num.size() || n > UINT32_MAX) {
        return std::nullopt;
    }
    View body = trim(stmt.substr(eq + 1));
    if (body.empty()) {
        return std::nullopt;
    }
    View name;
    if (body.front() != '(') {
        size_t p = body.find('(');
        if (p == View::npos) {
            return std::nullopt;
        }
        name = trim(body.substr(0, p));
    }
    id = static_cast<Id>(n);
    return Entity {body, name};
}

// Splits the DATA section into "#id = body" entities in a single pass; strings
// are respected so a ';' or '#' in a part name cannot derail it.
std::unordered_map<Id, Entity> parseEntities(View text)
{
    std::unordered_map<Id, Entity> map;
    size_t dataAt = text.find("DATA;");
    if (dataAt == View::npos) {
        return map;
    }
    size_t start = dataAt + 5;
    size_t stmtStart = start;
    bool inStr = false;
    for (size_t i = start; i < text.size(); ++i) {
        char c = text[i];
        if (inStr) {
            if (c == '\'') {
                inStr = false;
            }
        }
        else if (c == '\'') {
            inStr = true;
        }
        else if (c == ';') {
            View stmt = trim(text.substr(stmtStart, i - stmtStart));
            stmtStart = i + 1;
            if (stmt == "ENDSEC") {
                break;
            }
            Id id = 0;
            if (auto e = parseStatement(stmt, id)) {
                map.emplace(id, *e);
            }
        }
    }
    return map;
}

// -------------------------------------------------------------- geometry --

Point3 sub(const Point3& a, const Point3& b)
{
    return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

Point3 add(const Point3& a, const Point3& b)
{
    return {a[0] + b[0], a[1] + b[1], a[2] + b[2]};
}

Point3 scaled(const Point3& a, double s)
{
    return {a[0] * s, a[1] * s, a[2] * s};
}

double dot(const Point3& a, const Point3& b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

Point3 cross(const Point3& a, const Point3& b)
{
    return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}

std::optional<Point3> normalized(const Point3& a)
{
    double l = std::sqrt(dot(a, a));
    if (l > 1e-12 && std::isfinite(l)) {
        return Point3 {a[0] / l, a[1] / l, a[2] / l};
    }
    return std::nullopt;
}

// Rigid transform: 3x3 rotation rows plus a translation.
struct Mat
{
    double r[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    Point3 t = {0, 0, 0};

    Point3 apply(const Point3& p) const
    {
        Point3 out = t;
        for (int i = 0; i < 3; ++i) {
            out[i] += r[i][0] * p[0] + r[i][1] * p[1] + r[i][2] * p[2];
        }
        return out;
    }

    // this * other: apply `other` first, then this.
    Mat mul(const Mat& other) const
    {
        Mat m;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                m.r[i][j] = r[i][0] * other.r[0][j] + r[i][1] * other.r[1][j]
                    + r[i][2] * other.r[2][j];
            }
        }
        m.t = apply(other.t);
        return m;
    }

    // Inverse of a rigid transform (orthonormal rotation part).
    Mat inverse() const
    {
        Mat m;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                m.r[i][j] = r[j][i];
            }
        }
        m.t = {0, 0, 0};
        m.t = m.apply({-t[0], -t[1], -t[2]});
        return m;
    }

    static Mat fromAxes(const Point3& o, const Point3& x, const Point3& y, const Point3& z)
    {
        Mat m;
        for (int i = 0; i < 3; ++i) {
            m.r[i][0] = x[i];
            m.r[i][1] = y[i];
            m.r[i][2] = z[i];
        }
        m.t = o;
        return m;
    }
};

// ------------------------------------------------------------- the model --

class Model
{
public:
    explicit Model(std::unordered_map<Id, Entity> entities)
        : ents(std::move(entities))
    {}

    std::vector<Segment> run();

private:
    std::unordered_map<Id, Entity> ents;
    // memoised local wireframe per shape representation
    std::unordered_map<Id, std::vector<Segment>> repCache;
    // transform-free SHAPE_REPRESENTATION_RELATIONSHIP links, symmetric
    std::unordered_map<Id, std::vector<Id>> linked;

    const Entity* ent(Id id) const
    {
        auto it = ents.find(id);
        return it == ents.end() ? nullptr : &it->second;
    }

    std::optional<Point3> point(Id id) const;
    std::optional<Point3> direction(Id id) const;
    std::optional<Point3> vertex(Id id) const;
    std::optional<Mat> placement(Id id) const;
    void edge(const Entity& e, std::vector<Segment>& out) const;
    bool conic(const Entity& c, const Point3& v1, const Point3& v2, bool sameSense,
               std::vector<Segment>& out) const;
    bool spline(const Entity& c, const Point3& v1, const Point3& v2,
                std::vector<Segment>& out) const;
    std::optional<std::pair<Id, Mat>> mappedItem(const Entity& e) const;
    const std::vector<Segment>& repSegments(Id sr, size_t depth);
    std::vector<Id> repsOf(const std::vector<Id>& direct) const;

    struct Walk;
    void walk(Id pd, const Mat& world, Walk& w, size_t depth);
};

std::optional<Point3> Model::point(Id id) const
{
    const Entity* e = ent(id);
    if (!e || !has(*e, "CARTESIAN_POINT")) {
        return std::nullopt;
    }
    auto a = argsOf(*e, "CARTESIAN_POINT");
    if (!a || a->size() < 2) {
        return std::nullopt;
    }
    return triple((*a)[1]);
}

std::optional<Point3> Model::direction(Id id) const
{
    const Entity* e = ent(id);
    if (!e) {
        return std::nullopt;
    }
    auto a = argsOf(*e, "DIRECTION");
    if (!a || a->size() < 2) {
        return std::nullopt;
    }
    auto t = triple((*a)[1]);
    return t ? normalized(*t) : std::nullopt;
}

std::optional<Point3> Model::vertex(Id id) const
{
    const Entity* e = ent(id);
    if (!e) {
        return std::nullopt;
    }
    if (has(*e, "VERTEX_POINT")) {
        auto a = argsOf(*e, "VERTEX_POINT");
        auto r = a ? refAt(*a, 1) : std::nullopt;
        return r ? point(*r) : std::nullopt;
    }
    return point(id);
}

// AXIS2_PLACEMENT_3D as a frame; missing axes default as the standard says.
std::optional<Mat> Model::placement(Id id) const
{
    const Entity* e = ent(id);
    if (!e) {
        return std::nullopt;
    }
    auto a = argsOf(*e, "AXIS2_PLACEMENT_3D");
    if (!a) {
        return std::nullopt;
    }
    auto originRef = refAt(*a, 1);
    auto origin = originRef ? point(*originRef) : std::nullopt;
    if (!origin) {
        return std::nullopt;
    }
    Point3 z {0, 0, 1};
    if (auto r = refAt(*a, 2)) {
        if (auto d = direction(*r)) {
            z = *d;
        }
    }
    std::optional<Point3> xr;
    if (auto r = refAt(*a, 3)) {
        xr = direction(*r);
    }
    // The reference direction is projected perpendicular to the axis; when
    // absent or parallel, any perpendicular will do.
    std::optional<Point3> x;
    if (xr) {
        x = normalized(sub(*xr, scaled(z, dot(*xr, z))));
    }
    if (!x) {
        x = normalized(cross({0, 1, 0}, z));
    }
    if (!x) {
        x = normalized(cross({1, 0, 0}, z));
    }
    if (!x) {
        return std::nullopt;
    }
    return Mat::fromAxes(*origin, *x, cross(z, *x), z);
}

// Segments of one edge in the representation's local frame.
void Model::edge(const Entity& e, std::vector<Segment>& out) const
{
    auto a = argsOf(e, "EDGE_CURVE");
    if (!a) {
        return;
    }
    auto r1 = refAt(*a, 1);
    auto r2 = refAt(*a, 2);
    auto v1 = r1 ? vertex(*r1) : std::nullopt;
    auto v2 = r2 ? vertex(*r2) : std::nullopt;
    if (!v1 || !v2) {
        return;
    }
    bool sameSense = a->size() > 4 ? trim((*a)[4]) != ".F." : true;
    auto cr = refAt(*a, 3);
    const Entity* curve = cr ? ent(*cr) : nullptr;
    if (curve) {
        View kind = kindOf(*curve);
        if (contains(kind, "CIRCLE") || contains(kind, "ELLIPSE")) {
            if (conic(*curve, *v1, *v2, sameSense, out)) {
                return;
            }
        }
        else if (has(*curve, "B_SPLINE_CURVE") || has(*curve, "B_SPLINE_CURVE_WITH_KNOTS")) {
            if (spline(*curve, *v1, *v2, out)) {
                return;
            }
        }
    }
    out.push_back({*v1, *v2});
}

// Circle or ellipse edge: stepped from the start vertex's angle to the end
// vertex's angle, reversed when the edge runs against the curve. Coincident
// vertices mean a full turn.
bool Model::conic(const Entity& c, const Point3& v1, const Point3& v2, bool sameSense,
                  std::vector<Segment>& out) const
{
    Args args;
    std::optional<double> r1, r2;
    if (auto a = argsOf(c, "CIRCLE")) {
        args = *a;
        r1 = r2 = args.size() > 2 ? parseNumber(args[2]) : std::nullopt;
    }
    else if (auto b = argsOf(c, "ELLIPSE")) {
        args = *b;
        r1 = args.size() > 2 ? parseNumber(args[2]) : std::nullopt;
        r2 = args.size() > 3 ? parseNumber(args[3]) : std::nullopt;
    }
    else {
        return false;
    }
    if (!r1 || !r2 || !(*r1 > 0.0 && *r2 > 0.0)) {
        return false;
    }
    auto fr = refAt(args, 1);
    auto frame = fr ? placement(*fr) : std::nullopt;
    if (!frame) {
        return false;
    }
    Point3 x {frame->r[0][0], frame->r[1][0], frame->r[2][0]};
    Point3 y {frame->r[0][1], frame->r[1][1], frame->r[2][1]};
    Point3 c0 = frame->t;
    double ra = *r1;
    double rb = *r2;
    auto angle = [&](const Point3& p) {
        Point3 d = sub(p, c0);
        return std::atan2(dot(d, y) / rb, dot(d, x) / ra);
    };
    const Point3& start = sameSense ? v1 : v2;
    const Point3& end = sameSense ? v2 : v1;
    double a1 = angle(start);
    double a2 = angle(end);
    Point3 gap = sub(v1, v2);
    bool full = std::sqrt(dot(gap, gap)) < 1e-9 * (1.0 + std::max(ra, rb));
    if (full) {
        a2 = a1 + Tau;
    }
    else {
        while (a2 <= a1 + 1e-9) {
            a2 += Tau;
        }
    }
    double span = a2 - a1;
    int steps = std::max(1, static_cast<int>(std::ceil(span / Tau * ArcSteps)));
    auto at = [&](double t) {
        return add(c0, add(scaled(x, ra * std::cos(t)), scaled(y, rb * std::sin(t))));
    };
    Point3 prev = at(a1);
    for (int k = 1; k <= steps; ++k) {
        Point3 p = at(a1 + span * k / steps);
        out.push_back({prev, p});
        prev = p;
    }
    return true;
}

// B-spline edge: a polyline through the control points anchored at the vertices.
bool Model::spline(const Entity& c, const Point3& v1, const Point3& v2,
                   std::vector<Segment>& out) const
{
    auto args = argsOf(c, "B_SPLINE_CURVE_WITH_KNOTS");
    if (!args) {
        args = argsOf(c, "B_SPLINE_CURVE");
    }
    if (!args) {
        return false;
    }
    View list;
    bool found = false;
    for (View a : *args) {
        if (!a.empty() && a.front() == '(') {
            list = a;
            found = true;
            break;
        }
    }
    if (!found) {
        return false;
    }
    std::vector<Point3> pts;
    for (Id r : scanRefs(list)) {
        if (auto p = point(r)) {
            pts.push_back(*p);
        }
    }
    if (pts.size() < 2) {
        return false;
    }
    Point3 prev = v1;
    for (size_t i = 1; i + 1 < pts.size(); ++i) {
        out.push_back({prev, pts[i]});
        prev = pts[i];
    }
    out.push_back({prev, v2});
    return true;
}

// MAPPED_ITEM(name, #REPRESENTATION_MAP, #target_placement) with
// REPRESENTATION_MAP(#origin_placement, #mapped_representation): the mapped
// representation moves from the origin frame to the target frame.
std::optional<std::pair<Id, Mat>> Model::mappedItem(const Entity& e) const
{
    auto a = argsOf(e, "MAPPED_ITEM");
    if (!a) {
        return std::nullopt;
    }
    auto mapRef = refAt(*a, 1);
    auto targetRef = refAt(*a, 2);
    const Entity* map = mapRef ? ent(*mapRef) : nullptr;
    auto target = targetRef ? placement(*targetRef) : std::nullopt;
    if (!map || !target) {
        return std::nullopt;
    }
    auto m = argsOf(*map, "REPRESENTATION_MAP");
    if (!m) {
        return std::nullopt;
    }
    auto originRef = refAt(*m, 0);
    auto sr = refAt(*m, 1);
    auto origin = originRef ? placement(*originRef) : std::nullopt;
    if (!origin || !sr) {
        return std::nullopt;
    }
    return std::make_pair(*sr, target->mul(origin->inverse()));
}

// Wireframe of one shape representation in its own frame, memoised. Walks the
// reference graph downward from the representation's items, stopping at
// anything that leads into another representation or into product bookkeeping.
const std::vector<Segment>& Model::repSegments(Id sr, size_t depth)
{
    auto cached = repCache.find(sr);
    if (cached != repCache.end()) {
        return cached->second;
    }
    // Mark before descending so a self-referential mapped item terminates.
    repCache[sr];
    if (depth > MaxDepth) {
        return repCache[sr];
    }
    const Entity* rep = ent(sr);
    if (!rep) {
        return repCache[sr];
    }
    auto items = argsOf(*rep, kindOf(*rep));
    if (!items || items->size() < 2) {
        return repCache[sr];
    }

    std::vector<Segment> out;
    std::vector<Id> stack = scanRefs((*items)[1]);
    std::unordered_set<Id> visited;
    while (!stack.empty()) {
        Id id = stack.back();
        stack.pop_back();
        if (!visited.insert(id).second || out.size() > MaxSegments) {
            continue;
        }
        const Entity* e = ent(id);
        if (!e) {
            continue;
        }
        if (has(*e, "EDGE_CURVE")) {
            edge(*e, out);
            continue;
        }
        if (has(*e, "MAPPED_ITEM")) {
            if (auto mi = mappedItem(*e)) {
                const std::vector<Segment>& inner = repSegments(mi->first, depth + 1);
                for (const Segment& s : inner) {
                    out.push_back({mi->second.apply(s.a), mi->second.apply(s.b)});
                }
            }
            continue;
        }
        View kind = kindOf(*e);
        if (contains(kind, "REPRESENTATION") || contains(kind, "CONTEXT")
            || contains(kind, "PRODUCT") || contains(kind, "UNIT")) {
            continue;
        }
        for (Id r : scanRefs(e->body)) {
            stack.push_back(r);
        }
    }
    std::vector<Segment>& slot = repCache[sr];
    slot = std::move(out);
    return slot;
}

// Every representation that carries a product's geometry: the ones its
// SHAPE_DEFINITION_REPRESENTATION names plus anything linked to those by a
// transform-free SHAPE_REPRESENTATION_RELATIONSHIP (how most exporters attach
// the B-rep to a product's placement-only representation).
std::vector<Id> Model::repsOf(const std::vector<Id>& direct) const
{
    std::vector<Id> seen;
    std::vector<Id> stack = direct;
    while (!stack.empty()) {
        Id sr = stack.back();
        stack.pop_back();
        if (std::find(seen.begin(), seen.end(), sr) != seen.end()) {
            continue;
        }
        seen.push_back(sr);
        auto it = linked.find(sr);
        if (it != linked.end()) {
            stack.insert(stack.end(), it->second.begin(), it->second.end());
        }
    }
    return seen;
}

struct Model::Walk
{
    std::unordered_map<Id, std::vector<Id>> shapesOf;
    std::unordered_map<Id, std::vector<std::pair<Id, Mat>>> children;
    std::vector<Segment> out;
    size_t instances = 0;
};

void Model::walk(Id pd, const Mat& world, Walk& w, size_t depth)
{
    if (depth > MaxDepth || w.instances > MaxInstances || w.out.size() > MaxSegments) {
        return;
    }
    ++w.instances;
    auto direct = w.shapesOf.find(pd);
    if (direct != w.shapesOf.end()) {
        for (Id sr : repsOf(direct->second)) {
            const std::vector<Segment>& segs = repSegments(sr, 0);
            for (const Segment& s : segs) {
                w.out.push_back({world.apply(s.a), world.apply(s.b)});
            }
        }
    }
    auto kids = w.children.find(pd);
    if (kids != w.children.end()) {
        // Copy: the map is not modified while walking, but stay safe anyway.
        auto list = kids->second;
        for (const auto& [child, t] : list) {
            if (child != pd) {
                walk(child, world.mul(t), w, depth + 1);
            }
        }
    }
}

std::vector<Segment> Model::run()
{
    // NAUO id -> (parent product definition, child product definition)
    std::unordered_map<Id, std::pair<Id, Id>> nauo;
    // product-definition-shape id -> what it defines (a PD or a NAUO)
    std::unordered_map<Id, Id> pdsDef;
    std::vector<std::pair<Id, Id>> cdsr;  // (relationship, pds)
    Walk w;

    for (const auto& [id, e] : ents) {
        if (has(e, "PRODUCT_DEFINITION_SHAPE")) {
            if (auto a = argsOf(e, "PRODUCT_DEFINITION_SHAPE")) {
                if (auto d = refAt(*a, 2)) {
                    pdsDef[id] = *d;
                }
            }
        }
        else if (has(e, "NEXT_ASSEMBLY_USAGE_OCCURRENCE")) {
            if (auto a = argsOf(e, "NEXT_ASSEMBLY_USAGE_OCCURRENCE")) {
                auto p = refAt(*a, 3);
                auto c = refAt(*a, 4);
                if (p && c) {
                    nauo[id] = {*p, *c};
                }
            }
        }
        else if (has(e, "CONTEXT_DEPENDENT_SHAPE_REPRESENTATION")) {
            if (auto a = argsOf(e, "CONTEXT_DEPENDENT_SHAPE_REPRESENTATION")) {
                auto rr = refAt(*a, 0);
                auto pds = refAt(*a, 1);
                if (rr && pds) {
                    cdsr.emplace_back(*rr, *pds);
                }
            }
        }
        else if (has(e, "SHAPE_REPRESENTATION_RELATIONSHIP")
                 && !has(e, "REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION")) {
            auto a = argsOf(e, "REPRESENTATION_RELATIONSHIP");
            if (!a) {
                a = argsOf(e, "SHAPE_REPRESENTATION_RELATIONSHIP");
            }
            if (a) {
                auto r1 = refAt(*a, 2);
                auto r2 = refAt(*a, 3);
                if (r1 && r2) {
                    linked[*r1].push_back(*r2);
                    linked[*r2].push_back(*r1);
                }
            }
        }
    }
    for (const auto& [id, e] : ents) {
        if (!has(e, "SHAPE_DEFINITION_REPRESENTATION")) {
            continue;
        }
        if (auto a = argsOf(e, "SHAPE_DEFINITION_REPRESENTATION")) {
            auto pds = refAt(*a, 0);
            auto sr = refAt(*a, 1);
            if (pds && sr) {
                auto def = pdsDef.find(*pds);
                if (def != pdsDef.end()) {
                    w.shapesOf[def->second].push_back(*sr);
                }
            }
        }
    }

    // Assembly edges: parent PD -> (child PD, transform child -> parent).
    std::unordered_set<Id> placed;
    for (const auto& [rrId, pds] : cdsr) {
        auto def = pdsDef.find(pds);
        if (def == pdsDef.end()) {
            continue;
        }
        auto n = nauo.find(def->second);
        if (n == nauo.end()) {
            continue;
        }
        Id parent = n->second.first;
        Id child = n->second.second;
        Mat t;
        if (const Entity* rr = ent(rrId)) {
            auto ra = argsOf(*rr, "REPRESENTATION_RELATIONSHIP");
            auto ta = argsOf(*rr, "REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION");
            if (ra && ta) {
                auto rep1 = refAt(*ra, 2);
                auto idtRef = refAt(*ta, 0);
                const Entity* idt = idtRef ? ent(*idtRef) : nullptr;
                auto ia = idt ? argsOf(*idt, "ITEM_DEFINED_TRANSFORMATION") : std::nullopt;
                if (ia) {
                    auto r1 = refAt(*ia, 2);
                    auto r2 = refAt(*ia, 3);
                    auto p1 = r1 ? placement(*r1) : std::nullopt;
                    auto p2 = r2 ? placement(*r2) : std::nullopt;
                    if (p1 && p2) {
                        // Which side is the child? Match rep_1 against the
                        // child's representations: exporters disagree on the
                        // order and the wrong guess mirrors the part.
                        bool childFirst = true;
                        if (rep1) {
                            auto sh = w.shapesOf.find(child);
                            std::vector<Id> childReps =
                                repsOf(sh == w.shapesOf.end() ? std::vector<Id> {} : sh->second);
                            childFirst = std::find(childReps.begin(), childReps.end(), *rep1)
                                != childReps.end();
                        }
                        const Mat& childSide = childFirst ? *p1 : *p2;
                        const Mat& parentSide = childFirst ? *p2 : *p1;
                        t = parentSide.mul(childSide.inverse());
                    }
                }
            }
        }
        w.children[parent].emplace_back(child, t);
        placed.insert(def->second);
    }
    // Occurrences without a placement record sit at the parent's origin.
    for (const auto& [n, pc] : nauo) {
        if (!placed.count(n)) {
            w.children[pc.first].emplace_back(pc.second, Mat());
        }
    }

    std::unordered_set<Id> isChild;
    for (const auto& [n, pc] : nauo) {
        isChild.insert(pc.second);
    }
    std::vector<Id> roots;
    for (const auto& [pd, reps] : w.shapesOf) {
        if (!isChild.count(pd)) {
            roots.push_back(pd);
        }
    }
    if (roots.empty()) {
        for (const auto& [pd, reps] : w.shapesOf) {
            roots.push_back(pd);
        }
    }
    std::sort(roots.begin(), roots.end());

    for (Id root : roots) {
        walk(root, Mat(), w, 0);
    }

    // A file with geometry but no product structure at all: draw every
    // representation once.
    if (w.out.empty()) {
        std::vector<Id> srs;
        for (const auto& [id, e] : ents) {
            View k = kindOf(e);
            if (contains(k, "SHAPE_REPRESENTATION") && !contains(k, "RELATIONSHIP")) {
                srs.push_back(id);
            }
        }
        std::sort(srs.begin(), srs.end());
        for (Id sr : srs) {
            const std::vector<Segment>& segs = repSegments(sr, 0);
            w.out.insert(w.out.end(), segs.begin(), segs.end());
            if (w.out.size() > MaxSegments) {
                break;
            }
        }
    }

    std::vector<Segment>& out = w.out;
    if (out.size() > MaxSegments) {
        out.resize(MaxSegments);
    }
    out.erase(std::remove_if(out.begin(),
                             out.end(),
                             [](const Segment& s) {
                                 for (int k = 0; k < 3; ++k) {
                                     if (!std::isfinite(s.a[k]) || !std::isfinite(s.b[k])) {
                                         return true;
                                     }
                                 }
                                 return false;
                             }),
              out.end());
    return std::move(out);
}

}  // namespace

std::vector<Segment> extract(std::string_view text)
{
    try {
        Model model(parseEntities(text));
        return model.run();
    }
    catch (...) {
        // std::bad_alloc on a pathological file: show nothing rather than crash Explorer.
        return {};
    }
}

bool isYUp(std::string_view text)
{
    std::string head(text.substr(0, 4096));
    for (char& c : head) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    size_t at = head.find("FILE_NAME");
    if (at == std::string::npos) {
        return false;
    }
    size_t close = head.find(");", at);
    if (close == std::string::npos) {
        return false;
    }
    std::string_view record(head.data() + at, close - at);
    return contains(record, "SOLIDWORKS") || contains(record, "SWSTEP");
}

void yUpToZUp(std::vector<Segment>& segments)
{
    for (Segment& s : segments) {
        for (Point3* p : {&s.a, &s.b}) {
            double y = (*p)[1];
            double z = (*p)[2];
            (*p)[1] = -z;
            (*p)[2] = y;
        }
    }
}

std::vector<Segment2> projectIso(const std::vector<Segment>& segments)
{
    Point3 z = *normalized({1, -1, 1});
    Point3 x = *normalized(cross({0, 0, 1}, z));
    Point3 y = cross(z, x);
    std::vector<Segment2> out;
    out.reserve(segments.size());
    for (const Segment& s : segments) {
        out.push_back({dot(s.a, x), dot(s.a, y), dot(s.b, x), dot(s.b, y)});
    }
    return out;
}

std::vector<Segment> thin(const std::vector<Segment>& segments, size_t max)
{
    if (max == 0 || segments.size() <= max) {
        return segments;
    }
    size_t stride = (segments.size() + max - 1) / max;
    std::vector<Segment> out;
    out.reserve(max);
    for (size_t i = 0; i < segments.size(); i += stride) {
        out.push_back(segments[i]);
    }
    return out;
}

}  // namespace StepWireframe
