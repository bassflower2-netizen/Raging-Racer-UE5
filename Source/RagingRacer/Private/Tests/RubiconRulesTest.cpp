#include "RubiconRules.h"
#include "GreyboxCourse.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRubiconRulesTest,"RagingRacer.Drive.Rubicon",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRubiconRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P10"),Course)) return false;
    TestFalse(TEXT("Grid clear"),Course.IsGravel(FVector(1600,0,120)));
    for (const auto& Zone:Course.GravelZones()) TestTrue(TEXT("Gravel"),Course.IsGravel(Zone.GetCenter()));
    FWorldDriveProfile Standard,Titan;
    ResolveWorldDrive(TEXT("P10"),TEXT("V01"),Standard);
    ResolveWorldDrive(TEXT("P10"),TEXT("V10"),Titan);
    TestTrue(TEXT("Canyon specialist"),ApplyGravelSurface(Titan,true).Grip>ApplyGravelSurface(Standard,true).Grip);
    TestEqual(TEXT("Neutral outside gravel"),ApplyGravelSurface(Standard,false).Grip,Standard.Grip);
    FArcadeJump Jump;
    TestTrue(TEXT("Jump start"),Jump.Start());
    TestFalse(TEXT("No double jump"),Jump.Start());
    double Landing=0,Peak=0,Total=0;
    for (int32 I=0; I<200 && Jump.IsAirborne(); ++I)
    {
        Total+=Jump.Advance(.01,Landing);
        Peak=FMath::Max(Peak,Jump.GetHeight());
    }
    TestTrue(TEXT("Bounded peak"),Peak>100 && Peak<=250);
    TestFalse(TEXT("Landed"),Jump.IsAirborne());
    TestTrue(TEXT("Deck restored"),FMath::IsNearlyZero(Total));
    TestTrue(TEXT("Landing damage"),LandingDamage(Landing,1)>0);
    TestTrue(TEXT("Suspension protection"),LandingDamage(Landing,.2)<LandingDamage(Landing,1));
    Jump.RestoreAtHeight(180);
    TestTrue(TEXT("Elevated respawn resumes flight"),Jump.IsAirborne());
    TestEqual(TEXT("Restored height"),Jump.GetHeight(),180.0);
    for (int32 I=0; I<200 && Jump.IsAirborne(); ++I) Jump.Advance(.01,Landing);
    TestFalse(TEXT("Respawn descends to deck"),Jump.IsAirborne());
    Jump.RestoreAtHeight(0);
    TestFalse(TEXT("Ground respawn not airborne"),Jump.IsAirborne());
    return true;
}
#endif
