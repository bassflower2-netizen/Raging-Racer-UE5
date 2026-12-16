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
    TestTrue(TEXT("Closing traffic in proposed lane"),PassingLaneThreat(-800,340,700,0,600,340));
    TestFalse(TEXT("Distant traffic"),PassingLaneThreat(-1500,340,0,0,600,340));
    TestTrue(TEXT("Crossing traffic"),PassingLaneThreat(400,700,0,-600,600,340));
    TestFalse(TEXT("Other lane"),PassingLaneThreat(400,-340,0,0,600,340));
    TestEqual(TEXT("Prefer more space"),PreferredPassingSide(1000,1500,200),1);
    TestEqual(TEXT("Near tie favors shorter lateral change"),PreferredPassingSide(1000,1050,200),-1);
    TestFalse(TEXT("Abort when health drops"),CanContinuePass(2500,.2,.3,1000));
    TestFalse(TEXT("Abort at emergency clearance"),CanContinuePass(2500,1,.3,349));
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
