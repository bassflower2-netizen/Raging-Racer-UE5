#include "RivalCombatPolicy.h"
#include "RivalStraightPace.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRivalBoostPolicyTest,"RagingRacer.AI.BoostPolicy",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRivalBoostPolicyTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    using B=ERivalStraightBoost;
    TestTrue(TEXT("DuneBoost after activation"),RivalStraightBoost(TEXT("V01"),true,true,0)==B::DuneBoost);
    TestTrue(TEXT("ThermalOverdrive after activation"),RivalStraightBoost(TEXT("V04"),true,true,0)==B::ThermalOverdrive);
    TestTrue(TEXT("No increase without a charge in use"),RivalStraightBoost(TEXT("V01"),true,false,0)==B::None);
    TestTrue(TEXT("No increase near a bend"),RivalStraightBoost(TEXT("V04"),false,true,0)==B::None);
    TestTrue(TEXT("UrbanDash keeps normal target"),RivalStraightBoost(TEXT("V12"),true,true,0)==B::None);
    TestTrue(TEXT("HydroJet requires water"),RivalStraightBoost(TEXT("V05"),true,true,0)==B::None);
    TestTrue(TEXT("Deep water"),RivalStraightBoost(TEXT("V05"),true,true,2)==B::HydroJet);
    int32 Scans=0;
    const auto MineAhead=[&](double Range){++Scans;return Range>2000.;};
    TestFalse(TEXT("Far mine within boost distance"),ClearRivalAccelerationRoute(2100.,3000.,3000.,false,false,MineAhead));
    TestTrue(TEXT("No need to recheck a short straight"),ClearRivalAccelerationRoute(800.,3000.,3000.,false,false,MineAhead));
    TestFalse(TEXT("Near trap still wins"),ClearRivalAccelerationRoute(800.,3000.,3000.,false,true,MineAhead));
    TestEqual(TEXT("One extended scan"),Scans,1);
    TestEqual(TEXT("Sport checks the far end of the lane"),RivalSportHorizon(true,true,2800.,3000.,0.,MineAhead),0.);
    TestEqual(TEXT("Limited by the actual clear road"),RivalSportHorizon(true,true,2000.,3000.,0.,MineAhead),2000.);
    TestEqual(TEXT("Slide suppresses sport"),RivalSportHorizon(true,true,2000.,3000.,101.,MineAhead),0.);
    TestEqual(TEXT("Standard skips extra probes"),RivalSportHorizon(false,true,2000.,3000.,0.,MineAhead),0.);
    TestEqual(TEXT("Only two sport probes"),Scans,3);
    TestEqual(TEXT("Never exceed requested cruise"),RivalSportPace(800.,900.,3000.,0.),900.);
    TestEqual(TEXT("Stay at normal pace when turning"),RivalSportPace(800.,1100.,3000.,5.),800.);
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
