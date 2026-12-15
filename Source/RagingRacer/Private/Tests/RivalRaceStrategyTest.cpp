#include "RivalRaceStrategy.h"
#include "GreyboxRivalBrain.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRivalRaceStrategyTest,"RagingRacer.AI.RaceStrategy",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRivalRaceStrategyTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Lead=ResolveRaceStrategy(1,4,0,3,1), Chase=ResolveRaceStrategy(4,4,2,3,1);
    TestTrue(TEXT("Chaser requests higher pace"),Chase.Pace>Lead.Pace);
    TestTrue(TEXT("Leader brakes conservatively"),Lead.BrakeMargin>Chase.BrakeMargin);
    TestTrue(TEXT("Final lap reduces diversion"),Chase.PickupWeight<1);
    const auto Critical=ResolveRaceStrategy(4,4,2,3,.2);
    TestTrue(TEXT("Critical health takes priority"),Critical.PickupWeight>1 && Critical.Pace<1);
    TestTrue(TEXT("Critical pass disallowed"),Critical.PassHealth>.2);
    TestEqual(TEXT("Invalid rank neutral"),ResolveRaceStrategy(0,4,0,3,1).Pace,1.0);
    FGreyboxRivalBrain A,B;
    A.Initialize(0,.7);B.Initialize(0,.7);
    auto X=A.Update(FVector(1000,0,120),0,0,.01,3000,3000,3000,3000,{},0,nullptr,nullptr,Lead);
    auto Y=B.Update(FVector(1000,0,120),0,0,.01,3000,3000,3000,3000,{},0,nullptr,nullptr,Chase);
    TestTrue(TEXT("Strategy affects throttle not physical limits"),Y.Throttle>X.Throttle && Y.Throttle<=1);
    return true;
}
#endif
