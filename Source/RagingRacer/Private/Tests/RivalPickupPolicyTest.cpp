#include "RivalPickupPolicy.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRivalPickupPolicyTest,"RagingRacer.AI.PickupPolicy",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRivalPickupPolicyTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse C;
    const FVector P(2600,0,120),Corner(5000,0,120);
    TestEqual(TEXT("Full health ignores repair"),PickupNeed(EPickupKind::Repair,1,.1),0.0);
    TestEqual(TEXT("Full ammo ignores recharge"),PickupNeed(EPickupKind::Recharge,.1,1),0.0);
    TestTrue(TEXT("Urgent repair"),PickupNeed(EPickupKind::Repair,.2,.1)>PickupNeed(EPickupKind::Recharge,.2,.1));
    TestTrue(TEXT("Empty forward magazine despite full rear"),RivalResourceNeed(EPickupKind::Recharge,1,0,1)>.8);
    TestTrue(TEXT("Empty rear magazine despite full forward"),RivalResourceNeed(EPickupKind::Recharge,1,1,0)>.5);
    TestEqual(TEXT("Full magazines"),RivalResourceNeed(EPickupKind::Recharge,1,1,1),0.);
    TestTrue(TEXT("Critical repair outranks ammo"),RivalResourceNeed(EPickupKind::Repair,.2,0,0)>RivalResourceNeed(EPickupKind::Recharge,.2,0,0));
    TestEqual(TEXT("Value items not targeted"),RivalResourceNeed(EPickupKind::Value,.2,0,0),0.);
    TestEqual(TEXT("Unsafe low score stays rejected"),PickupCommitmentScore(.21,true),0.);
    TestTrue(TEXT("Small commitment preference"),PickupCommitmentScore(.5,true)>PickupCommitmentScore(.5,false));
    TestTrue(TEXT("Ahead on straight"),PickupRouteScore(C,P,Corner,FVector(3300,250,120),1)>0);
    TestEqual(TEXT("Behind ignored"),PickupRouteScore(C,P,Corner,FVector(2300,0,120),1),0.0);
    TestEqual(TEXT("Outside road ignored"),PickupRouteScore(C,P,Corner,FVector(3300,900,120),1),0.0);
    TestEqual(TEXT("Near corner ignored"),PickupRouteScore(C,FVector(4200,0,120),Corner,FVector(4600,0,120),1),0.0);
    TestEqual(TEXT("Gate crossing diversion ignored"),PickupRouteScore(C,FVector(1000,0,120),Corner,FVector(2200,0,120),1),0.0);
    TestTrue(TEXT("Critical repair may interrupt passing"),PrioritizeRivalRepair(.4,true,.5));
    TestFalse(TEXT("Healthy racer keeps passing option"),PrioritizeRivalRepair(.8,true,.5));
    TestFalse(TEXT("Recharge not urgent repair"),PrioritizeRivalRepair(.2,false,.5));
    TestFalse(TEXT("Rejected pickup no priority"),PrioritizeRivalRepair(.2,true,.21));
    TestEqual(TEXT("Straight pickup no cap"),PickupApproachSpeedLimit(FVector(2000,0,0),FVector(800,0,0),6.),0.);
    const double Cap=PickupApproachSpeedLimit(FVector(2000,0,0),FVector(400,350,0),6.);
    TestTrue(TEXT("Lateral cap"),Cap>0&&Cap<1800.);
    TestTrue(TEXT("Low grip reduces cap"),PickupApproachSpeedLimit(FVector(2000,0,0),FVector(400,350,0),3.)<Cap);
    return true;
}
#endif
