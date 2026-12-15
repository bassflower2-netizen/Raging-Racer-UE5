#include "RaceGateGeometry.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceGateGeometryTest, "RagingRacer.Race.GateGeometry", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRaceGateGeometryTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FRaceGateGeometry G;
    double Alpha = -1;
    TestTrue(TEXT("Forward crossing"), G.Sweep(FVector(-100,0,0), FVector(300,0,0), true, Alpha));
    TestEqual(TEXT("Substep crossing fraction"), Alpha, 0.25);
    TestFalse(TEXT("Reverse"), G.Sweep(FVector(100,0,0), FVector(-100,0,0), true, Alpha));
    TestFalse(TEXT("Outside width"), G.Sweep(FVector(-100,501,0), FVector(100,501,0), true, Alpha));
    TestFalse(TEXT("Outside height"), G.Sweep(FVector(-100,0,201), FVector(100,0,201), true, Alpha));
    TestFalse(TEXT("Teleport"), G.Sweep(FVector(-100,0,0), FVector(100,0,0), false, Alpha));
    TestTrue(TEXT("Endpoint on plane"), G.Sweep(FVector(-100,0,0), FVector(0,0,0), true, Alpha));
    TestFalse(TEXT("No duplicate leaving plane"), G.Sweep(FVector(0,0,0), FVector(100,0,0), true, Alpha));
    G.Center = FVector(100,200,30);
    G.Forward = FVector::RightVector;
    TestTrue(TEXT("Rotated translated gate"), G.Sweep(FVector(100,100,30), FVector(100,300,30), true, Alpha));
    G.Forward = FVector::ZeroVector;
    TestFalse(TEXT("Invalid geometry"), G.Sweep(FVector(-100,0,0), FVector(100,0,0), true, Alpha));
    return true;
}
#endif
