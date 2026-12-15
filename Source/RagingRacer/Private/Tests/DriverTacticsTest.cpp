#include "DriverTactics.h"
#include "GreyboxRivalBrain.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDriverTacticsTest,"RagingRacer.AI.DriverTactics",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDriverTacticsTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Fast=ResolveDriverTactics(TEXT("D06")),Heavy=ResolveDriverTactics(TEXT("D08"));
    TestTrue(TEXT("Fast prefers pace"),Fast.Pace>Heavy.Pace);
    TestTrue(TEXT("Heavy anticipates braking"),Heavy.BrakeMargin>Fast.BrakeMargin);
    TestFalse(TEXT("Low health conservative"),ShouldAttackForward(Fast,.1,3));
    TestTrue(TEXT("Heavy still attacks"),ShouldAttackForward(Heavy,.1,3));
    TestFalse(TEXT("No ammo"),ShouldAttackForward(Heavy,1,0));
    TestFalse(TEXT("Reserve held"),ShouldDeployRear(Fast,500,1,false));
    TestTrue(TEXT("Closing pursuer overrides reserve"),ShouldDeployRear(Fast,500,1,true));
    TestFalse(TEXT("Outside range"),ShouldDeployRear(Fast,800,3,true));
    FGreyboxRivalBrain A,B;
    A.Initialize(0,.7,{},Fast); B.Initialize(0,.7,{},Heavy);
    TestTrue(TEXT("Different straight pace"),A.Update(FVector(1000,0,120),0,0).Throttle>B.Update(FVector(1000,0,120),0,0).Throttle);
    for(const auto& P:DriverProfiles)
    {
        const auto T=ResolveDriverTactics(P.Id);
        TestTrue(TEXT("Bounded personality"),T.Pace>=.9&&T.Pace<=1.2&&T.BrakeMargin>=1&&T.BrakeMargin<=1.3);
    }
    return true;
}
#endif
