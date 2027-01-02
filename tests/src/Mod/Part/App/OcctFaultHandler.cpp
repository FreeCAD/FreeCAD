// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <FCConfig.h>

#if defined(FC_OS_LINUX) || defined(FC_OS_MACOSX)
# include <array>
# include <atomic>
# include <csignal>
# include <cstdlib>
# include <cstring>
# include <string>

# include <dlfcn.h>
# include <execinfo.h>

# include <BRep_Builder.hxx>
# include <BRep_Tool.hxx>
# include <BRepPrimAPI_MakeBox.hxx>
# include <ElCLib.hxx>
# include <Geom_Line.hxx>
# include <Precision.hxx>
# include <Standard_ErrorHandler.hxx>
# include <OSD_SIGBUS.hxx>
# include <OSD_SIGSEGV.hxx>
# include <Standard_Failure.hxx>
# include <Standard_Version.hxx>
# include <TopExp_Explorer.hxx>
# include <TopoDS.hxx>

# include <App/DocumentObject.h>
# include <Base/Console.h>
# include <Base/Interpreter.h>
# include <Mod/Part/App/FeatureFillet.h>
# include <Mod/Part/App/OcctFaultHandler.h>
# include <Mod/Part/App/PartFeature.h>
# include <Mod/Part/App/TopoShape.h>
# include <src/App/InitApplication.h>

# include "PartTestHelpers.h"

namespace
{

void dereferenceNull()
{
    // Volatile so the compiler cannot prove the dereference is null and emit a trap instead
    int* volatile nullPointer = nullptr;
    *nullPointer = 1;
}

class FaultingFeature: public Part::Feature
{
public:
    int signal = SIGSEGV;

    App::DocumentObjectExecReturn* execute() override
    {
        if (signal == SIGSEGV) {
            dereferenceNull();
        }
        else {
            raise(signal);
        }
        return StdReturn;
    }
};

// FaultingLine overrides the OCCT 8 evaluation API (EvalD0); OCCT 7 declares D0 instead
# if OCC_VERSION_HEX >= 0x080000
// A line that segfaults when evaluated inside an OCCT try block; elsewhere it evaluates normally
class FaultingLine: public Geom_Curve
{
public:
    static inline std::atomic<int> faults {0};
    // false: fault inside OCCT's own try block; true: fault inside a FreeCAD catchOcctFaults call
    static inline std::atomic<bool> faultInFreeCadGuard {false};

    explicit FaultingLine(const gp_Lin& line)
        : line(line)
    {}
    void Reverse() override
    {
        line.Reverse();
    }
    double ReversedParameter(const double u) const override
    {
        return -u;
    }
    double FirstParameter() const override
    {
        return -Precision::Infinite();
    }
    double LastParameter() const override
    {
        return Precision::Infinite();
    }
    bool IsClosed() const override
    {
        return false;
    }
    bool IsPeriodic() const override
    {
        return false;
    }
    GeomAbs_Shape Continuity() const override
    {
        return GeomAbs_CN;
    }
    bool IsCN(const int /*n*/) const override
    {
        return true;
    }
    gp_Pnt EvalD0(const double u) const override
    {
        faultInsideOcctTryBlock();
        return ElCLib::LineValue(u, line.Position());
    }
    ResD1 EvalD1(const double u) const override
    {
        return {EvalD0(u), gp_Vec(line.Direction())};
    }
    ResD2 EvalD2(const double u) const override
    {
        return {EvalD0(u), gp_Vec(line.Direction()), gp_Vec()};
    }
    ResD3 EvalD3(const double u) const override
    {
        return {EvalD0(u), gp_Vec(line.Direction()), gp_Vec(), gp_Vec()};
    }
    gp_Vec EvalDN(const double /*u*/, const int n) const override
    {
        faultInsideOcctTryBlock();
        return n == 1 ? gp_Vec(line.Direction()) : gp_Vec();
    }
    void Transform(const gp_Trsf& trsf) override
    {
        line.Transform(trsf);
    }
    Handle(Geom_Geometry) Copy() const override
    {
        return new FaultingLine(line);
    }
    DEFINE_STANDARD_RTTI_INLINE(FaultingLine, Geom_Curve)

private:
    static void faultInsideOcctTryBlock()
    {
        if (!Standard_ErrorHandler::IsInTryBlock()) {
            return;
        }
        const bool inOcctTryBlock = onStack("ChFi3d_Builder16PerformSetOfSurf");
        if (faultInFreeCadGuard ? onStack("4Part15catchOcctFaults") && !inOcctTryBlock
                                : inOcctTryBlock) {
            ++faults;
            dereferenceNull();
        }
    }

    // ChFi3d_Builder::Compute() runs PerformSetOfSurf in its own OCC_CATCH_SIGNALS block; other
    // evaluations, e.g. in Add() or ExtentAnalyse(), reach FreeCAD's guards instead
    static bool onStack(const char* symbol)
    {
        std::array<void*, 64> frames {};
        const int count = backtrace(frames.data(), static_cast<int>(frames.size()));
        for (int i = 0; i < count; ++i) {
            Dl_info info {};
            if (dladdr(frames[i], &info) != 0 && info.dli_sname != nullptr
                && std::strstr(info.dli_sname, symbol) != nullptr) {
                return true;
            }
        }
        return false;
    }

    gp_Lin line;
};

TopoDS_Shape faultingBox()
{
    TopoDS_Shape box = BRepPrimAPI_MakeBox(10, 10, 10).Shape();
    BRep_Builder builder;
    for (TopExp_Explorer it(box, TopAbs_EDGE); it.More(); it.Next()) {
        const TopoDS_Edge& edge = TopoDS::Edge(it.Current());
        TopLoc_Location location;
        double first {};
        double last {};
        auto line = Handle(Geom_Line)::DownCast(BRep_Tool::Curve(edge, location, first, last));
        // A shared edge is visited twice and already has its FaultingLine the second time
        if (line.IsNull()) {
            continue;
        }
        Handle(Geom_Curve) curve = new FaultingLine(line->Lin());
        builder.UpdateEdge(edge, curve, location, BRep_Tool::Tolerance(edge));
    }
    return box;
}
# endif

class WarningCollector: public Base::ILogger
{
public:
    std::string warnings;

    WarningCollector()
    {
        Base::Console().attachObserver(this);
    }
    ~WarningCollector() override
    {
        Base::Console().detachObserver(this);
    }
    WarningCollector(const WarningCollector&) = delete;
    WarningCollector& operator=(const WarningCollector&) = delete;

    const char* name() override
    {
        return "OcctFaultWarningCollector";
    }
    void sendLog(
        const std::string& /*notifier*/,
        const std::string& message,
        Base::LogStyle level,
        Base::IntendedRecipient /*recipient*/,
        Base::ContentType /*content*/
    ) override
    {
        if (level == Base::LogStyle::Warning) {
            warnings += message;
        }
    }
};

class OcctFaultHandlerTest: public ::testing::Test, public PartTestHelpers::PartTestHelperClass
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
        Part::installOcctFaultHandlers();
    }

    void SetUp() override
    {
        createTestDoc();
# if OCC_VERSION_HEX >= 0x080000
        FaultingLine::faults = 0;
        FaultingLine::faultInFreeCadGuard = false;
# endif
    }
};

TEST_F(OcctFaultHandlerTest, faultOutsideOcctTryBlockFailsRecompute)
{
    auto feature = new FaultingFeature();
    _doc->addObject(feature, "Faulting");
    WarningCollector collector;

    EXPECT_FALSE(feature->recomputeFeature());

    const std::string warning = "Save the document under a new name";
    const auto first = collector.warnings.find(warning);
    EXPECT_NE(first, std::string::npos) << collector.warnings;
    EXPECT_EQ(collector.warnings.find(warning, first + 1), std::string::npos) << collector.warnings;

    EXPECT_TRUE(feature->isError());
    EXPECT_NE(std::string(feature->getStatusString()).find("SIG"), std::string::npos)
        << feature->getStatusString();
    EXPECT_FALSE(feature->testStatus(App::Recompute));
}

TEST_F(OcctFaultHandlerTest, busErrorFailsRecomputeAndResetsStatus)
{
    auto feature = new FaultingFeature();
    feature->signal = SIGBUS;
    _doc->addObject(feature, "Faulting");

    EXPECT_FALSE(feature->recomputeFeature());

    EXPECT_TRUE(feature->isError());
    EXPECT_NE(std::string(feature->getStatusString()).find("SIGBUS"), std::string::npos)
        << feature->getStatusString();
    EXPECT_FALSE(feature->testStatus(App::Recompute));
}

# if OCC_VERSION_HEX >= 0x080000
TEST_F(OcctFaultHandlerTest, faultInFilletWrapperOutsideRecomputeThrows)
{
    // Python's Shape.makeFillet reaches this wrapper with no recompute guard around it
    FaultingLine::faultInFreeCadGuard = true;
    const Part::TopoShape box(faultingBox());
    const std::vector<Part::TopoShape> edges {box.getSubTopoShape(TopAbs_EDGE, 1)};
    WarningCollector collector;

    EXPECT_THROW(Part::TopoShape().makeElementFillet(box, edges, 1, 1), OSD_SIGSEGV);

    EXPECT_GT(FaultingLine::faults, 0) << "no fault was injected; the test proves nothing";
    EXPECT_NE(collector.warnings.find("Save the document"), std::string::npos) << collector.warnings;
}

TEST_F(OcctFaultHandlerTest, faultInChamferWrapperOutsideRecomputeThrows)
{
    FaultingLine::faultInFreeCadGuard = true;
    const Part::TopoShape box(faultingBox());
    const std::vector<Part::TopoShape> edges {box.getSubTopoShape(TopAbs_EDGE, 1)};

    EXPECT_THROW(
        Part::TopoShape().makeElementChamfer(box, edges, Part::ChamferType::equalDistance, 1, 1),
        OSD_SIGSEGV
    );

    EXPECT_GT(FaultingLine::faults, 0) << "no fault was injected; the test proves nothing";
}

TEST_F(OcctFaultHandlerTest, faultInsideOcctTryBlockFailsFillet)
{
    auto base = _doc->addObject<Part::Feature>();
    base->Shape.setValue(faultingBox());
    auto fillet = _doc->addObject<Part::Fillet>();
    fillet->Base.setValue(base);
    fillet->Edges.setValues(PartTestHelpers::_getFilletEdges({1}, 1, 1));

    WarningCollector collector;

    EXPECT_FALSE(fillet->recomputeFeature());

    EXPECT_TRUE(fillet->isError());
    // OCCT's own try block reported the fault, not one of FreeCAD's guards
    EXPECT_EQ(std::string(fillet->getStatusString()).find("SIG"), std::string::npos)
        << fillet->getStatusString();
    EXPECT_EQ(collector.warnings.find("Save the document"), std::string::npos) << collector.warnings;
    EXPECT_GT(FaultingLine::faults, 0) << "no fault was injected; the test proves nothing";
    EXPECT_FALSE(fillet->testStatus(App::Recompute));
}
# endif

TEST_F(OcctFaultHandlerTest, catchOcctFaultsTurnsFaultIntoFailure)
{
    ASSERT_FALSE(Standard_ErrorHandler::IsInTryBlock());

    EXPECT_THROW(Part::catchOcctFaults(dereferenceNull), Standard_Failure);
    // A second fault checks that the first jump left the signal unblocked
    EXPECT_THROW(Part::catchOcctFaults(dereferenceNull), Standard_Failure);
    EXPECT_FALSE(Standard_ErrorHandler::IsInTryBlock());
}

TEST_F(OcctFaultHandlerTest, catchOcctFaultsTurnsBusErrorIntoSigbus)
{
    EXPECT_THROW(Part::catchOcctFaults([] { raise(SIGBUS); }), OSD_SIGBUS);
}

void exitHandler(int /*signal*/, siginfo_t* /*info*/, void* /*context*/)
{
    std::_Exit(42);
}

// Not page aligned and not null, so a wrong si_addr cannot match it by chance
int* const faultAddress = reinterpret_cast<int*>(16);  // NOLINT(performance-no-int-to-ptr)

void exitIfRealFaultAddress(int /*signal*/, siginfo_t* info, void* /*context*/)
{
    std::_Exit(info->si_addr == faultAddress ? 42 : 43);
}

void installExitHandlerThenOcctHandlers(void (*previousHandler)(int, siginfo_t*, void*) = exitHandler)
{
    struct sigaction action {};
    action.sa_sigaction = previousHandler;
    action.sa_flags = SA_SIGINFO;
    sigemptyset(&action.sa_mask);
    sigaction(SIGSEGV, &action, nullptr);
    sigaction(SIGBUS, &action, nullptr);
    Part::installOcctFaultHandlers();
}

class OcctFaultHandlerDeathTest: public ::testing::Test
{
protected:
    // Re-run each test in a new process, where the once-only installer has not run yet
    void SetUp() override
    {
        previousStyle = GTEST_FLAG_GET(death_test_style);
        GTEST_FLAG_SET(death_test_style, "threadsafe");
    }
    void TearDown() override
    {
        GTEST_FLAG_SET(death_test_style, previousStyle);
    }

private:
    std::string previousStyle;
};

TEST_F(OcctFaultHandlerDeathTest, faultOutsideAnyGuardReachesPreviousHandler)
{
    EXPECT_EXIT(
        {
            installExitHandlerThenOcctHandlers();
            dereferenceNull();
        },
        ::testing::ExitedWithCode(42),
        ""
    );
}

TEST_F(OcctFaultHandlerDeathTest, previousHandlerGetsRealFaultAddress)
{
    // The crash reporter records si_addr, so the chained call must keep the original siginfo
    EXPECT_EXIT(
        {
            installExitHandlerThenOcctHandlers(exitIfRealFaultAddress);
            int* volatile address = faultAddress;
            *address = 1;
        },
        ::testing::ExitedWithCode(42),
        ""
    );
}

TEST_F(OcctFaultHandlerDeathTest, importingPartInstallsHandlers)
{
    EXPECT_EXIT(
        {
            tests::initApplication();
            Base::Interpreter().runString("import Part");
            try {
                Part::catchOcctFaults(dereferenceNull);
            }
            catch (const Standard_Failure&) {
                std::_Exit(0);
            }
            std::_Exit(1);
        },
        ::testing::ExitedWithCode(0),
        ""
    );
}

TEST_F(OcctFaultHandlerDeathTest, sentSignalOutsideAnyGuardReachesPreviousHandler)
{
    // A signal from kill() or raise() is not repeated when the handler returns
    EXPECT_EXIT(
        {
            installExitHandlerThenOcctHandlers();
            raise(SIGSEGV);
        },
        ::testing::ExitedWithCode(42),
        ""
    );
}

}  // namespace
#endif
