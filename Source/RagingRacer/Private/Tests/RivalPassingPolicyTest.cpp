#include "RivalPassingPolicy.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRivalPassingPolicyTest,"RagingRacer.AI.Passing",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRivalPassingPolicyTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestTrue(TEXT("Closing on straight"),CanBeginPass(800,200,3000));
    TestFalse(TEXT("Near corner"),CanBeginPass(800,200,1500));
    TestFalse(TEXT("No speed advantage"),CanBeginPass(800,50,3000));
    FGreyboxCourse C;
    FVector Out;
    TestTrue(TEXT("Clear left"),MakePassingTarget(C,FVector(1000,0,120),FVector(5000,0,120),FVector(1800,0,120),-1,Out));
    TestTrue(TEXT("Left offset"),Out.Y<0);
    TestFalse(TEXT("Wall side rejected"),MakePassingTarget(C,FVector(1000,300,120),FVector(5000,300,120),FVector(1800,300,120),1,Out));
    FRivalPassingState S;
    S.Start(-1); S.Start(1);
    TestEqual(TEXT("Side stable"),S.GetSide(),-1);
    for(int32 I=0;I<41;++I) S.Advance(.05);
    TestEqual(TEXT("Expires"),S.GetSide(),0);
    TestFalse(TEXT("Cooldown"),S.CanStart());
    for(int32 I=0;I<13;++I) S.Advance(.05);
    TestTrue(TEXT("Can retry"),S.CanStart());
    return true;
}
#endif
