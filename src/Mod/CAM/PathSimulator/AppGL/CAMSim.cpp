// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2017 Shai Seger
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


#include "CAMSim.h"

#include "DlgCAMSimulator.h"
#include <string>
#include <vector>

using namespace Base;

TYPESYSTEM_SOURCE(CAMSimulator::CAMSim, Base::BaseClass);

namespace CAMSimulator
{

void CAMSim::BeginSimulation(const Part::TopoShape& stock, float quality, float detail)
{
    DlgCAMSimulator::instance()->startSimulation(stock, quality, detail);
}

void CAMSim::resetSimulation(Gui::Document* doc)
{
    DlgCAMSimulator::instance(doc)->resetSimulation();
}

void CAMSim::addTool(
    const std::vector<float>& toolProfilePoints,
    int toolNumber,
    float diameter,
    float resolution,
    const std::string& name,
    bool spins,
    bool toothed
)
{
    DlgCAMSimulator::instance()
        ->addTool(toolProfilePoints, toolNumber, diameter, resolution, name, spins, toothed);
}

void CAMSim::SetBaseShape(const Part::TopoShape& baseShape, float resolution)
{
    if (baseShape.isNull()) {
        return;
    }

    DlgCAMSimulator::instance()->setBaseShape(baseShape, resolution);
}

void CAMSim::AddCommand(Command* cmd, bool listed, Command* program)
{
    std::string gline = cmd->toGCode();
    DlgCAMSimulator::instance()->addGcodeCommand(
        gline.c_str(),
        listed,
        program != nullptr ? program->toGCode() : std::string()
    );
}

}  // namespace CAMSimulator
