#include "DriverTactics.h"
#include "RivalCombatPolicy.h"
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
    TestFalse(TEXT("Scarce forward ammo held"),ShouldCommitForwardShot(Fast,1,2,1200,1,0));
    TestTrue(TEXT("Close opportunity overrides reserve"),ShouldCommitForwardShot(Fast,1,2,500,1,0));
    TestTrue(TEXT("Weak target overrides reserve"),ShouldCommitForwardShot(Fast,1,2,1200,.2,0));
    TestFalse(TEXT("Unarmed opponent not credible"),IsCredibleWeaponThreat(800,.9,0,0));
    TestTrue(TEXT("Rear protection against rear threat"),ShouldUseThreatDefense(TEXT("V01"),TEXT("V01"),EHitDirection::Rear));
    TestFalse(TEXT("Frontal shield not used against rear threat"),ShouldUseThreatDefense(TEXT("V11"),TEXT("V01"),EHitDirection::Rear));
    TestTrue(TEXT("Blast guard against heavy rockets"),ShouldUseThreatDefense(TEXT("V08"),TEXT("V08"),EHitDirection::Rear));
    TestFalse(TEXT("Blast guard not used against laser"),ShouldUseThreatDefense(TEXT("V08"),TEXT("V02"),EHitDirection::Rear));
    const auto Bold=ResolveDriverRacePreferences(TEXT("D10"));
    const auto Precise=ResolveDriverRacePreferences(TEXT("D11"));
    TestTrue(TEXT("Bold driver takes valid opportunity"),CanBeginDriverPass(Bold,800,160,2450));
    TestFalse(TEXT("Precise driver waits for larger margin"),CanBeginDriverPass(Precise,800,160,2450));
    TestFalse(TEXT("All drivers respect hard horizon"),CanBeginDriverPass(Bold,800,500,2399));
    TestTrue(TEXT("Critical repair never deprioritized"),DriverResourcePreference(Bold,true,.20)>=1.);
    TestTrue(TEXT("Distinct repair preference"),DriverResourcePreference(Precise,true,.60)>DriverResourcePreference(Bold,true,.60));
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
