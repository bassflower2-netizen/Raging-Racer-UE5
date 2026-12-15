#include "AeolusWindRules.h"
#include "ArcadeDriveState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAeolusWindRulesTest,"RagingRacer.Drive.AeolusWind",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FAeolusWindRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P06"),Course)) return false;
    const auto Zones=Course.WindZones();
    if (Zones.Num()!=2) return false;
    const FVector P=Zones[0].GetCenter();
    const auto W=WindAcceleration(Course,P,0,1);
    TestTrue(TEXT("Side gust"),W.Y>0 && W.X==0 && W.Z==0);
    TestTrue(TEXT("Gust changes"),WindAcceleration(Course,P,0.5,1).Y>W.Y);
    TestTrue(TEXT("Gale quarter exposure"),WindAcceleration(Course,P,0,0.25).Equals(W*0.25));
    TestTrue(TEXT("No wind on grid"),WindAcceleration(Course,FVector(1600,0,120),0,1).IsNearlyZero());
    TestTrue(TEXT("No wind on other world"),WindAcceleration({},P,0,1).IsNearlyZero());
    FArcadeDriveState A,B;
    FArcadeDriveTuning T;
    for (int32 I=0; I<100; ++I)
    {
        A.Step({1,0,0},T,0.01,W);
        B.Step({1,0,0},T,0.01,W*0.25);
    }
    TestTrue(TEXT("Wind causes lateral drift"),A.GetVelocity().Y>B.GetVelocity().Y && B.GetVelocity().Y>0);
    TestTrue(TEXT("No vertical movement"),A.GetVelocity().Z==0);
    return true;
}
#endif
