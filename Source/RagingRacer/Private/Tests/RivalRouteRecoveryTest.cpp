#include "RivalRouteRecovery.h"
#include "GreyboxRivalBrain.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRivalRouteRecoveryTest,"RagingRacer.AI.RouteRecovery",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRivalRouteRecoveryTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse C;
    const auto Normal=ResolveRivalRoute(C,0,FVector(1600,0,120),0);
    TestFalse(TEXT("Normal approach"),Normal.bRecovering);
    TestTrue(TEXT("Aim through gate"),Normal.Point.X>2000);
    const auto Miss=ResolveRivalRoute(C,0,FVector(3000,0,120),0);
    TestTrue(TEXT("Missed gate recovery"),Miss.bRecovering);
    TestTrue(TEXT("Return before gate"),Miss.Point.X<2000);
    const auto Corner=ResolveRivalRoute(C,1,FVector(4000,0,120),0);
    TestFalse(TEXT("Normal preceding leg"),Corner.bRecovering);
    TestTrue(TEXT("Corner waypoint"),Corner.Point.Equals(FVector(5000,0,120)));
    const auto Wrong=ResolveRivalRoute(C,0,FVector(5000,3000,120),0);
    TestTrue(TEXT("Wrong leg recovery"),Wrong.bRecovering);
    TestTrue(TEXT("Return via corner"),Wrong.Point.Equals(FVector(5000,0,120)));
    FGreyboxRivalBrain B;
    B.Initialize(0,.7);
    B.GetPassingState().Start(1,FGuid::NewGuid());
    B.SynchronizeRoute(0,FVector(3000,0,120));
    TestTrue(TEXT("Recovery flag"),B.IsRouteRecovering());
    TestEqual(TEXT("Passing canceled"),B.GetPassingState().GetSide(),0);
    TestFalse(TEXT("Passing lead identity cleared"),B.GetPassingState().GetLeadId().IsValid());
    B.SynchronizeRoute(0,FVector(1500,0,120));
    TestFalse(TEXT("Recovery clears on approach"),B.IsRouteRecovering());
    return true;
}
#endif
