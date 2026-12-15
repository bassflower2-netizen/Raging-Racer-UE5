#include "ArcadeDriveState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArcadeDriveStateTest, "RagingRacer.Drive.Planar", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FArcadeDriveStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FArcadeDriveState D;
    FArcadeDriveTuning T;
    TestFalse(TEXT("Oversized step"), D.Step({1,0,0},T,1));
    for (int32 I=0; I<200; ++I) D.Step({1,0,0},T,0.01);
    TestTrue(TEXT("Forward speed cap"), FMath::IsNearlyEqual(D.GetVelocity().X,T.MaxSpeed));
    TestTrue(TEXT("No vertical movement"), D.GetVelocity().Z == 0);
    for (int32 I=0; I<100; ++I) D.Step({0,0,1},T,0.01);
    TestTrue(TEXT("Brake stops"), D.GetVelocity().IsNearlyZero());
    for (int32 I=0; I<100; ++I) D.Step({-1,0,0},T,0.01);
    TestTrue(TEXT("Reverse speed cap"), FMath::IsNearlyEqual(D.GetVelocity().X,-T.ReverseSpeed));
    D.Reset();
    for (int32 I=0; I<100; ++I) D.Step({1,0.5,0},T,0.01);
    TestTrue(TEXT("Steering changes yaw"), D.GetYaw() > 0);
    D.Reset();
    D.Step({1,0,0},T,0.01);
    D.ResolveWall(FVector(-1,0,0));
    TestTrue(TEXT("Wall removes inward velocity"), D.GetVelocity().IsNearlyZero());
    return true;
}
#endif
