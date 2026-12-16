#include "RivalCombatPolicy.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRivalBoostPolicyTest,"RagingRacer.AI.BoostPolicy",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRivalBoostPolicyTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestTrue(TEXT("Clear straight"),AllowRivalAcceleration(1200.,2500.,2500.,false));
    TestFalse(TEXT("Bend despite clear probe"),AllowRivalAcceleration(1200.,2500.,1000.,false));
    TestFalse(TEXT("Obstacle despite straight"),AllowRivalAcceleration(1200.,1000.,2500.,false));
    TestFalse(TEXT("Competing maneuver"),AllowRivalAcceleration(1200.,2500.,2500.,true));
    TestFalse(TEXT("Faster approach needs more space"),AllowRivalAcceleration(2300.,3000.,2500.,false));
    TestTrue(TEXT("Bounded high speed horizon"),AllowRivalAcceleration(2300.,3000.,2800.,false));
    TestTrue(TEXT("Forward rear attack"),AllowRivalRearAction(false,500.,false,true));
    TestFalse(TEXT("Recovery suppresses rear attack"),AllowRivalRearAction(true,500.,false,true));
    TestFalse(TEXT("Reverse suppresses rear attack"),AllowRivalRearAction(false,-300.,false,true));
    TestFalse(TEXT("Airborne ground hazard"),AllowRivalRearAction(false,500.,true,true));
    TestTrue(TEXT("Airborne rear projectile"),AllowRivalRearAction(false,500.,true,false));
    TestFalse(TEXT("EMP disables predicted forward threat"),IsCredibleWeaponThreat(900,.8,1,.3,true,0.));
    TestFalse(TEXT("Separated heights"),IsCredibleWeaponThreat(900,.8,1,.3,false,181.));
    TestTrue(TEXT("Extra charge may be used"),CommitThreatDefense(1500,.8,.3,2));
    TestFalse(TEXT("Reserve final charge"),CommitThreatDefense(1500,.8,.3,1));
    TestTrue(TEXT("Close opponent qualifies"),CommitThreatDefense(900,.8,.3,1));
    TestTrue(TEXT("Aligned ready opponent qualifies"),CommitThreatDefense(1500,.95,.1,1));
    return true;
}
#endif
