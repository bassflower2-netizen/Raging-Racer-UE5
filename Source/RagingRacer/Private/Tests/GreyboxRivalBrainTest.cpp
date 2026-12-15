#include "GreyboxRivalBrain.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGreyboxRivalBrainTest,"RagingRacer.Drive.RivalBrain",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGreyboxRivalBrainTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxRivalBrain B;
    B.Initialize(0,0.7);
    auto Input = B.Update(FVector(1000,0,120),0,0);
    TestTrue(TEXT("Accelerate on straight"), Input.Throttle > 0 && Input.Steering == 0);
    Input = B.Update(FVector(4800,0,120),0,2000);
    TestTrue(TEXT("Steer toward next leg"), Input.Steering > 0);
    TestTrue(TEXT("Brake for turn"), Input.Brake > 0);
    B.Initialize(0,0.7);
    Input = B.Update(FVector(1000,0,120),0,1000,0.01,200,1200,100);
    TestTrue(TEXT("Avoid toward clear left"), Input.Steering < 0);
    TestTrue(TEXT("Brake near obstacle"), Input.Brake > 0);
    for (int32 I=0; I<100; ++I)
        Input = B.Update(FVector(1000,0,120),0,0,0.01,100,1200,100);
    TestTrue(TEXT("Stuck recovery reverses"), Input.Throttle < 0);
    B.Initialize(0,0.7);
    Input = B.Update(FVector(1000,0,120),0,0);
    TestTrue(TEXT("Reset clears recovery"), Input.Throttle > 0);
    B.Initialize(0,0.7);
    for (int32 I=0; I<100; ++I)
    {
        Input = B.Update(FVector(1000,0,120),0,0,0.01,100,1200,100,100);
        TestTrue(TEXT("Blocked rear prevents reverse"), Input.Throttle >= 0);
    }
    for (int32 I=0; I<100; ++I)
        Input = B.Update(FVector(1000,0,120),0,0,0.01,100,1200,100,1000);
    TestTrue(TEXT("Clear rear allows recovery"), Input.Throttle < 0);
    Input = B.Update(FVector(1000,0,120),0,100,0.01,100,1200,100,100);
    TestTrue(TEXT("Rear obstruction cancels recovery"), Input.Throttle == 0 && Input.Brake == 1);
    B.Initialize(0,0.7);
    for(int32 I=0;I<90;++I)
    {
        B.NotifyMotionResult(0,0,.01);
        TestTrue(TEXT("Side blockage requests rear probe"),B.NeedsRearProbe(0,2000));
        Input=B.Update(FVector(1000,0,120),0,0,.01,2000,1200,100,1000);
    }
    TestTrue(TEXT("Blocked motion recovers even with clear forward probe"),Input.Throttle<0);
    B.ResetTransientManeuvers();
    TestFalse(TEXT("Reset clears blocked motion"),B.NeedsRearProbe(0,2000));
    FWorldDriveProfile Ice, Cryo;
    ResolveWorldDrive(TEXT("P02"),TEXT("V01"),Ice);
    ResolveWorldDrive(TEXT("P02"),TEXT("V02"),Cryo);
    const auto IceTuning=ComposeDriveTuning({},Ice,{});
    const auto CryoTuning=ComposeDriveTuning({},Cryo,{});
    FGreyboxCourse Course;
    FGreyboxCourse::Resolve(TEXT("P02"),Course);
    B.Initialize(0,0.7,Course);
    auto IceCommand=B.Update(FVector(1000,0,120),0,1500,0.01,1000,1000,1000,1000,IceTuning);
    B.Initialize(0,0.7,Course);
    auto CryoCommand=B.Update(FVector(1000,0,120),0,1500,0.01,1000,1000,1000,1000,CryoTuning);
    TestTrue(TEXT("Ice anticipates obstacle braking"),IceCommand.Brake>CryoCommand.Brake);
    B.Initialize(0,0.7,Course);
    const auto Slip=B.Update(FVector(1000,0,120),0,1000,0.01,3000,3000,3000,3000,IceTuning,400);
    TestTrue(TEXT("Positive lateral slip correction"),Slip.Steering<0);
    B.Initialize(0,0.7,Course);
    const auto Corner=B.Update(FVector(6800,0,120),0,1500,0.01,3000,3000,3000,3000,IceTuning);
    TestTrue(TEXT("Brake and steer on Glacies corner"),Corner.Brake>0 && Corner.Steering>0);
    return true;
}
#endif
