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
    TestTrue(TEXT("Ahead on straight"),PickupRouteScore(C,P,Corner,FVector(3300,250,120),1)>0);
    TestEqual(TEXT("Behind ignored"),PickupRouteScore(C,P,Corner,FVector(2300,0,120),1),0.0);
    TestEqual(TEXT("Outside road ignored"),PickupRouteScore(C,P,Corner,FVector(3300,900,120),1),0.0);
    TestEqual(TEXT("Near corner ignored"),PickupRouteScore(C,FVector(4200,0,120),Corner,FVector(4600,0,120),1),0.0);
    TestEqual(TEXT("Gate crossing diversion ignored"),PickupRouteScore(C,FVector(1000,0,120),Corner,FVector(2200,0,120),1),0.0);
    return true;
}
#endif
