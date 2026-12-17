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
    for(const FString& Vehicle:{FString(TEXT("V01")),FString(TEXT("V04")),FString(TEXT("V12"))})
    {
        TestTrue(TEXT("High speed cap does not hide acceleration demand"),ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},500.,3000.,2600.,true));
        TestTrue(TEXT("Equivalent low speed cap"),ShouldUseRivalLandBoost(Vehicle,{.48,0.,0.},500.,1500.,2600.,true));
        TestFalse(TEXT("Already near target"),ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},571.,3000.,2600.,true));
        TestFalse(TEXT("Braking"),ShouldUseRivalLandBoost(Vehicle,{.24,0.,.1},500.,3000.,2600.,true));
        TestFalse(TEXT("Turning"),ShouldUseRivalLandBoost(Vehicle,{.24,.10,0.},500.,3000.,2600.,true));
        TestFalse(TEXT("Recovery or tactical diversion"),ShouldUseRivalLandBoost(Vehicle,{.24,0.,0.},500.,3000.,2600.,false));
    }
    TestFalse(TEXT("UrbanDash retains longer clearance"),ShouldUseRivalLandBoost(TEXT("V12"),{.24,0.,0.},500.,3000.,2300.,true));
    TestFalse(TEXT("HydroJet has separate context"),ShouldUseRivalLandBoost(TEXT("V05"),{.24,0.,0.},500.,3000.,2600.,true));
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
