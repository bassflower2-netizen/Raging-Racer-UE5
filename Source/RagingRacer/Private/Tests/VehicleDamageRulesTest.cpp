#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVehicleDamageRulesTest, "RagingRacer.Combat.DamageRules", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FVehicleDamageRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FVehicleEffectState State;
    FEffectContext Context;
    auto Damage = [&](EDamageKind Kind, EHitDirection Direction = EHitDirection::Unknown)
    {
        return ResolveVehicleDamage(State, RagingRacer::FDamageEvent{20.0, Kind, Direction});
    };
    State.Initialize(TEXT("V01"));
    TestEqual(TEXT("No protection before activation"), Damage(EDamageKind::Projectile, EHitDirection::Rear), 20.0);
    State.Start(EActionSlot::Defense, Context);
    TestEqual(TEXT("Rear guard"), Damage(EDamageKind::Projectile, EHitDirection::Rear), 10.0);
    TestEqual(TEXT("No front guard"), Damage(EDamageKind::Projectile, EHitDirection::Front), 20.0);
    TestEqual(TEXT("Unknown direction not guarded"), Damage(EDamageKind::Projectile), 20.0);
    State.Advance(3.1);
    TestEqual(TEXT("Expired guard"), Damage(EDamageKind::Projectile, EHitDirection::Rear), 20.0);
    State.Initialize(TEXT("V02"));
    State.Start(EActionSlot::Defense, Context);
    TestEqual(TEXT("Invalid damage not consumed"), ResolveVehicleDamage(State, RagingRacer::FDamageEvent{-1.0, EDamageKind::Projectile}), 0.0);
    TestEqual(TEXT("Heat does not consume reactive guard"), Damage(EDamageKind::Heat), 20.0);
    TestEqual(TEXT("One weapon hit absorbed"), Damage(EDamageKind::Energy), 0.0);
    TestEqual(TEXT("Second weapon hit not absorbed"), Damage(EDamageKind::Energy), 20.0);
    State.Initialize(TEXT("V05"));
    State.Start(EActionSlot::Defense, Context);
    TestEqual(TEXT("Water curtain not damage shield"), Damage(EDamageKind::Projectile), 20.0);
    struct FCase { const TCHAR* Vehicle; EDamageKind Kind; EHitDirection Direction; };
    const FCase Cases[] = {
        {TEXT("V03"), EDamageKind::Debris, EHitDirection::Unknown},
        {TEXT("V04"), EDamageKind::Heat, EHitDirection::Unknown},
        {TEXT("V06"), EDamageKind::Projectile, EHitDirection::Side},
        {TEXT("V07"), EDamageKind::Corrosion, EHitDirection::Unknown},
        {TEXT("V08"), EDamageKind::Blast, EHitDirection::Unknown},
        {TEXT("V09"), EDamageKind::Obstacle, EHitDirection::Unknown},
        {TEXT("V10"), EDamageKind::Landing, EHitDirection::Unknown},
        {TEXT("V11"), EDamageKind::Projectile, EHitDirection::Front},
        {TEXT("V12"), EDamageKind::Collision, EHitDirection::Side}
    };
    for (const auto& C : Cases)
    {
        State.Initialize(C.Vehicle);
        TestTrue(TEXT("Defense starts"), State.Start(EActionSlot::Defense, Context));
        TestEqual(FString::Printf(TEXT("%s matching damage reduced"), C.Vehicle), Damage(C.Kind, C.Direction), 10.0);
        State.Clear();
        TestEqual(TEXT("Cleared defense"), Damage(C.Kind, C.Direction), 20.0);
    }
    return true;
}
#endif
