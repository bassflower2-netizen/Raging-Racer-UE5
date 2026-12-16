#include "PrototypeCameraState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceFinishCameraTest,"RagingRacer.Race.FinishCamera",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRaceFinishCameraTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FFinishCameraFrame Frame;
    const FVector Start(300,0,1800);
    TestTrue(TEXT("Start pose"),ReadFinishCameraFrame(Start,94.,0.,Frame));
    TestEqual(TEXT("No start jump"),Frame.Offset.Z,1800.);
    TestTrue(TEXT("Mid pullback"),ReadFinishCameraFrame(Start,94.,1.25,Frame));
    TestEqual(TEXT("Smooth midpoint"),Frame.Offset.Z,2125.);
    TestTrue(TEXT("End pose"),ReadFinishCameraFrame(Start,94.,2.5,Frame));
    TestEqual(TEXT("Bounded lift"),Frame.Offset.Z,2450.);
    TestEqual(TEXT("End FOV"),Frame.FieldOfView,88.);
    TestTrue(TEXT("Hold pose"),ReadFinishCameraFrame(Start,94.,60.,Frame));
    TestEqual(TEXT("No endless lift"),Frame.Offset.Z,2450.);
    TestFalse(TEXT("Reject invalid time"),ReadFinishCameraFrame(Start,94.,-1.,Frame));
    TestEqual(TEXT("Reject preserves frame"),Frame.Offset.Z,2450.);
    return true;
}
#endif
