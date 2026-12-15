#include "DefinedRouteRecovery.h"
#include "DesertPrototype.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDefinedRouteRecoveryTest,"RagingRacer.AI.DefinedRouteRecovery",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDefinedRouteRecoveryTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto D=MakeDesertPrototype();
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Road plan"),BuildTrackRoadPlan(D,Road)))return false;
    FVector Aim;
    bool Recovery=false;
    TestTrue(TEXT("Grid aim"),ResolveDefinedRoute(D,Road,0,0,FVector(1600,0,120),1000,false,Aim,Recovery));
    TestFalse(TEXT("Normal route"),Recovery);
    TestTrue(TEXT("Missed gate returns"),ResolveDefinedRoute(D,Road,0,0,FVector(3000,0,120),500,false,Aim,Recovery));
    TestTrue(TEXT("Recovery flag and backward target"),Recovery&&Aim.X<3000);
    TestTrue(TEXT("Target on deck"),IsInsideRoad(Road,Aim,150));
    TestFalse(TEXT("Interior rejected"),IsInsideRoad(Road,FVector(5000,5000,120),0));
    TestFalse(TEXT("Interior recovery refused"),ResolveDefinedRoute(D,Road,0,0,FVector(5000,5000,120),500,false,Aim,Recovery));
    return true;
}
#endif
