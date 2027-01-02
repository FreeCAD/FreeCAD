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

#include "DexelAuto.h"
#include "DexelStock.h"
#include "EndMill.h"
#include "MillPathSegment.h"
#include "StockObject.h"

#include <App/Application.h>
#include <Base/Console.h>
#include <QCoreApplication>
#include <QDate>
#include <QOpenGLContext>
#include <QSysInfo>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#if defined(Q_OS_MACOS)
# include <sys/sysctl.h>
#elif defined(Q_OS_WIN)
# include <QSettings>
#endif

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

// Free graphics memory queries: NVIDIA's GL_NVX_gpu_memory_info and AMD's GL_ATI_meminfo.
#ifndef GL_GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX
# define GL_GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX 0x9049
#endif
#ifndef GL_TEXTURE_FREE_MEMORY_ATI
# define GL_TEXTURE_FREE_MEMORY_ATI 0x87FC
#endif

namespace CAMSimulator
{

namespace
{

constexpr const char* PrefPath = "User parameter:BaseApp/Preferences/Mod/CAM";

// Sync budget large enough that the benchmark always waits for the whole mesh, ms.
constexpr double UnlimitedSyncMs = 1e9;

// The graphics card is picked only when the stock needs less than this share of its free memory.
constexpr double CardMemoryShare = 0.8;

// Benchmark result for one side: seconds per cut step and per mm² swept.
struct Speed
{
    bool usable = false;
    double perCut = 0;
    double perArea = 0;
};

// The processor's model name, or its architecture where the name is not available.
std::string processorName()
{
#if defined(Q_OS_LINUX)
    std::ifstream info("/proc/cpuinfo");
    std::string line;
    while (std::getline(info, line)) {
        if (line.rfind("model name", 0) == 0) {
            const auto colon = line.find(':');
            const auto name = std::min(colon + 2, line.size());
            return colon == std::string::npos ? line : line.substr(name);
        }
    }
#elif defined(Q_OS_MACOS)
    char name[256] = {};
    size_t size = sizeof(name);
    if (sysctlbyname("machdep.cpu.brand_string", name, &size, nullptr, 0) == 0) {
        return name;
    }
#elif defined(Q_OS_WIN)
    QSettings cpu(
        QStringLiteral("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0"),
        QSettings::NativeFormat
    );
    return cpu.value(QStringLiteral("ProcessorNameString")).toString().toStdString();
#endif
    return QSysInfo::currentCpuArchitecture().toStdString();
}

// Identifies the processor, thread count, graphics card and driver; a change reruns the benchmark.
std::string hardwareKey()
{
    auto glString = [](GLenum name) {
        const auto* text = reinterpret_cast<const char*>(gOpenGLFunctions.glGetString(name));
        return std::string(text ? text : "");
    };
    return processorName() + " x" + std::to_string(std::thread::hardware_concurrency()) + " | "
        + glString(GL_RENDERER) + " | " + glString(GL_VERSION);
}

// A linear move to (x, y, z).
MillMotion moveTo(float x, float y, float z)
{
    MillMotion m;
    m.cmd = eMoveLiner;
    m.x = x;
    m.y = y;
    m.z = z;
    return m;
}

// Runs the moves through the stock the way the simulator does and returns the time taken,
// seconds. The time includes flushing, meshing and glFinish.
double timeMoves(DexelStock& stock, const EndMill& tool, const std::vector<MillMotion>& points)
{
    mat4x4 frame;
    mat4x4_identity(frame);
    std::vector<std::unique_ptr<MillPathSegment>> moves;
    for (size_t i = 1; i < points.size(); i++) {
        moves.push_back(std::make_unique<MillPathSegment>(tool, points[i - 1], points[i], frame));
    }
    const auto start = std::chrono::steady_clock::now();
    for (const auto& move : moves) {
        vec3 lo, hi;
        move->BoundingBox(lo, hi);
        MillPathSegment* segment = move.get();
        stock.Cut(lo, hi, [segment] { segment->render(segment->numSimSteps); });
    }
    stock.Flush();
    stock.Sync(UnlimitedSyncMs);
    gOpenGLFunctions.glFinish();
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

// Benchmarks one side. Short moves measure the cost per cut, long ones the cost per area.
Speed measureSpeed(bool cpu)
{
    Speed speed;
    // the stock: a 100 x 100 x 30 mm box, its normals facing out
    StockObject block;
    block.GenerateBoxStock(0, 0, 0, 100, 100, 30);
    DexelStock stock;
    const std::vector<unsigned int> indices(
        block.shape.cpuIndices->begin(),
        block.shape.cpuIndices->end()
    );
    if (!stock.Init(*block.shape.cpuVerts, indices, 0.5f, cpu) || stock.OnProcessor() != cpu) {
        return speed;
    }
    // a 6 mm end mill
    EndMill tool({3.f, 25.f, 3.f, 0.f, 0.f, 0.f}, -1, 6.f);
    tool.cutTolerance = 0.25f * 0.5f;  // as the simulator gives it with rays 0.5 mm apart
    tool.GenerateDisplayLists();

    // the area the tool sweeps along the moves, mm²
    const auto sweptArea = [&tool](const std::vector<MillMotion>& points) {
        double area = 0;
        for (size_t i = 1; i < points.size(); i++) {
            area += std::hypot(points[i].x - points[i - 1].x, points[i].y - points[i - 1].y) * 2.0
                * tool.radius;
        }
        return area;
    };

    // warm-up run, so shader compilation and buffer setup are not timed
    timeMoves(stock, tool, {moveTo(5, 5, 29), moveTo(8, 5, 29), moveTo(8, 8, 29)});

    // short moves: 300 zigzag moves about 0.5 mm long, 1 mm deep, in rows joined by longer moves
    std::vector<MillMotion> zigzag;
    const int shortMoves = 300;
    for (int i = 0; i <= shortMoves; i++) {
        const float x = 10.f + 0.5f * (float)(i % 150);
        const float y = 20.f + 7.f * (float)(i / 150) + ((i % 2) ? 0.2f : 0.f);
        zigzag.push_back(moveTo(x, y, 29.f));
    }
    const double shortTime = timeMoves(stock, tool, zigzag);
    const double shortArea = sweptArea(zigzag);

    // long moves: 8 passes of 90 mm, 5 mm deep
    std::vector<MillMotion> passes;
    const int longMoves = 8;
    for (int i = 0; i <= longMoves; i++) {
        const float y = 40.f + 5.f * (float)i;
        passes.push_back(moveTo((i % 2) ? 95.f : 5.f, y, 25.f));
    }
    const double longTime = timeMoves(stock, tool, passes);
    const double longArea = sweptArea(passes);

    // Solve the 2x2 system by Cramer's rule:
    //   shortTime = shortMoves * perCut + shortArea * perArea
    //   longTime  = longMoves  * perCut + longArea  * perArea
    const double det = (double)shortMoves * longArea - (double)longMoves * shortArea;
    speed.perCut = std::max(0.0, (shortTime * longArea - longTime * shortArea) / det);
    speed.perArea
        = std::max(0.0, ((double)shortMoves * longTime - (double)longMoves * shortTime) / det);
    speed.usable = true;
    return speed;
}

// The graphics card's free memory in bytes, or 0 when the driver does not report it.
double cardFreeMemory()
{
    QOpenGLContext* context = QOpenGLContext::currentContext();
    if (!context) {
        return 0;
    }
    GLint kb[4] = {0, 0, 0, 0};
    if (context->hasExtension(QByteArrayLiteral("GL_NVX_gpu_memory_info"))) {
        gOpenGLFunctions.glGetIntegerv(GL_GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX, kb);
    }
    else if (context->hasExtension(QByteArrayLiteral("GL_ATI_meminfo"))) {
        gOpenGLFunctions.glGetIntegerv(GL_TEXTURE_FREE_MEMORY_ATI, kb);
    }
    return 1024.0 * (double)kb[0];
}

}  // namespace

bool RunOnProcessor(const DexelJob& job)
{
    auto prefs = App::GetApplication().GetParameterGroupByPath(PrefPath);
    // 0 = Automatic, 1 = Processor, 2 = Graphics card
    const long choice = prefs->GetInt("SimulatorDexelCutting", 0);
    if (choice == 1) {
        return true;
    }
    if (choice == 2) {
        if (job.patches) {
            Base::Console().message(
                "CAM Simulator: {}\n",
                QCoreApplication::translate(
                    "CAMSimulator",
                    "this job's fine patches are cut on the processor, not the graphics card."
                )
                    .toStdString()
            );
        }
        return job.patches;
    }

    // Automatic: benchmark when the hardware has changed
    const std::string key = hardwareKey();
    if (prefs->GetASCII("SimulatorAutoKey", "") != key) {
        const Speed cpu = measureSpeed(true);
        const Speed card = measureSpeed(false);
        prefs->SetBool("SimulatorAutoCardUsable", card.usable);
        prefs->SetFloat("SimulatorAutoCpuCut", cpu.perCut);
        prefs->SetFloat("SimulatorAutoCpuArea", cpu.perArea);
        prefs->SetFloat("SimulatorAutoCardCut", card.perCut);
        prefs->SetFloat("SimulatorAutoCardArea", card.perArea);
        prefs->SetASCII(
            "SimulatorAutoTested",
            QDate::currentDate().toString(Qt::ISODate).toStdString().c_str()
        );
        prefs->SetASCII("SimulatorAutoKey", key.c_str());
    }

    bool processor = true;
    if (!job.patches && prefs->GetBool("SimulatorAutoCardUsable", false)) {
        const double cpuTime = job.cuts * prefs->GetFloat("SimulatorAutoCpuCut", 0)
            + job.sweptArea * prefs->GetFloat("SimulatorAutoCpuArea", 0);
        const double cardTime = job.cuts * prefs->GetFloat("SimulatorAutoCardCut", 0)
            + job.sweptArea * prefs->GetFloat("SimulatorAutoCardArea", 0);
        // a card that does not report its free memory is assumed to have room
        const double room = cardFreeMemory();
        const bool fits = room <= 0 || job.cardBytes < CardMemoryShare * room;
        processor = !(cardTime < cpuTime && fits);
    }
    return processor;
}

void NoteAutoPick(bool processor)
{
    auto prefs = App::GetApplication().GetParameterGroupByPath(PrefPath);
    // 0 = Automatic
    if (prefs->GetInt("SimulatorDexelCutting", 0) == 0) {
        prefs->SetASCII("SimulatorAutoPick", processor ? "Processor" : "Graphics card");
    }
}

}  // namespace CAMSimulator
