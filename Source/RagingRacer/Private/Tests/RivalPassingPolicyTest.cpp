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
    TestTrue(TEXT("Conservative third-party forecast retained"),PassingLaneThreat(600,0,0,200,600,340));
    TestFalse(TEXT("Committed lead stays outside fixed lane"),PassingCommittedLeadThreat(600,0,0,200,0,600,340));
    TestTrue(TEXT("Lead drifts into lane"),PassingCommittedLeadThreat(600,0,0,200,200,600,340));
    TestTrue(TEXT("Direct relative contact still blocks"),PassingCommittedLeadThreat(400,0,-300,0,0,600,340));
    TestTrue(TEXT("Touching safety radius blocks"),PassingCommittedLeadThreat(0,-270,0,0,0,350,70));
    TestFalse(TEXT("Safe alongside clearance"),PassingCommittedLeadThreat(0,-340,0,0,0,350,0));
    TestEqual(TEXT("Prefer more space"),PreferredPassingSide(1000,1500,200),1);
    TestEqual(TEXT("Near tie favors shorter lateral change"),PreferredPassingSide(1000,1050,200),-1);
    TestFalse(TEXT("Abort when health drops"),CanContinuePass(2500,.2,.3,1000));
    TestFalse(TEXT("Abort at emergency clearance"),CanContinuePass(2500,1,.3,349));
    FRivalPassingState S;
    const FGuid Lead=FGuid::NewGuid(),Other=FGuid::NewGuid();
    S.Start(-1,Lead); S.Start(1,Other);
    TestEqual(TEXT("Side stable"),S.GetSide(),-1);
    TestTrue(TEXT("Selected opponent retained"),S.GetLeadId()==Lead);
    TestFalse(TEXT("Do not retarget during pass"),S.AcceptsLead(Other,400.,0.,0.));
    TestTrue(TEXT("Keep tracking alongside"),S.AcceptsLead(Lead,0.,340.,0.));
    TestFalse(TEXT("Release after hull clears"),S.AcceptsLead(Lead,-350.,340.,0.));
    const FVector Own(2500.,-340.,120.),Alongside(2500.,0.,120.),Corner(5000.,-340.,120.);
    TestTrue(TEXT("Keep lane alongside"),MakePassingTarget(C,Own,Corner,Alongside,-1,Out,true));
    TestTrue(TEXT("No swerve toward lead"),Out.Y==Own.Y&&Out.X>Own.X);
    for(int32 I=0;I<41;++I) S.Advance(.05);
    TestEqual(TEXT("Expires"),S.GetSide(),0);
    TestFalse(TEXT("Expired identity cleared"),S.GetLeadId().IsValid());
    TestFalse(TEXT("Cooldown"),S.CanStart());
    for(int32 I=0;I<13;++I) S.Advance(.05);
    TestTrue(TEXT("Can retry"),S.CanStart());
    return true;
}
#endif
