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
 *   You should have received a copy of the GNU Lesser General Public      *
 *   License along with FreeCAD. If not, see                               *
 *   <https://www.gnu.org/licenses/>.                                      *
 *                                                                         *
 **************************************************************************/

#pragma once

namespace CAMSimulator
{

// The size of a simulation job, used to estimate how long the dexel stock takes to cut it.
struct DexelJob
{
    double cuts = 0;       // number of cut steps the job's moves make
    double sweptArea = 0;  // total area swept by the tools, mm²
    double cardBytes = 0;  // graphics card memory the dexel stock needs, bytes
    bool patches = false;  // has fine patches, which only the processor cuts
};

// True to cut the dexel stock on the processor, false for the graphics card.
// Follows the SimulatorDexelCutting preference. Automatic benchmarks both sides once per hardware
// setup, then picks the faster one for this job, using the card only when the stock fits in its
// free memory. A job with fine patches always goes to the processor. Needs the GL context current.
bool RunOnProcessor(const DexelJob& job);

// Stores where the dexel stock really runs for the preferences page, when cutting is Automatic.
void NoteAutoPick(bool processor);

}  // namespace CAMSimulator
