// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <map>
#include <string>

namespace App
{
class Expression;
class ObjectIdentifier;
}  // namespace App

namespace Gui
{
struct VertexCoordinateAlias
{
    long objectId {};
    std::string mappedName;
};

// An empty mapped name preserves an existing indexed reference when editing.
using VertexCoordinateAliases = std::map<std::string, VertexCoordinateAlias>;

std::string displayVertexCoordinates(
    const App::Expression& expression,
    const App::ObjectIdentifier& target,
    VertexCoordinateAliases* aliases = nullptr
);

void bindVertexCoordinates(
    App::Expression& expression,
    const App::ObjectIdentifier& target,
    const VertexCoordinateAliases& aliases
);
}  // namespace Gui
