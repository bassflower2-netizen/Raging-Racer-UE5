#include "CollisionDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCollisionDamageRulesTest,"RagingRacer.Combat.Collision",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCollisionDamageRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FVector Wall(-1,0,0), Forward(1,0,0);
    TestEqual(TEXT("Slow contact"),CollisionDamage(FVector(600,0,0),Wall),0.0);
    TestEqual(TEXT("Glancing"),CollisionDamage(FVector(0,2000,0),Wall),0.0);
    TestEqual(TEXT("Separating"),CollisionDamage(FVector(-2000,0,0),Wall),0.0);
    TestEqual(TEXT("Vertical ignored"),CollisionDamage(FVector(2000,0,0),FVector::UpVector),0.0);
    TestTrue(TEXT("Impact"),CollisionDamage(FVector(2000,0,0),Wall)>0);
    TestEqual(TEXT("Cap"),CollisionDamage(FVector(10000,0,0),Wall),30.0);
    TestTrue(TEXT("Front"),CollisionDirection(Forward,Wall)==EHitDirection::Front);
    TestTrue(TEXT("Rear"),CollisionDirection(Forward,-Wall)==EHitDirection::Rear);
    TestTrue(TEXT("Side"),CollisionDirection(Forward,FVector::RightVector)==EHitDirection::Side);
    FVehicleEffectState Guard;
    Guard.Initialize(TEXT("V03"));
    Guard.Start(EActionSlot::Defense,{});
    const double Damage=CollisionDamage(FVector(2000,0,0),Wall);
    TestEqual(TEXT("SplitterGuard halves impact"),ResolveVehicleDamage(Guard,{Damage,EDamageKind::Collision,EHitDirection::Front}),Damage*0.5);
    return true;
}
#endif
