#include "MagmaCombatRules.h"
#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMagmaCombatRulesTest,"RagingRacer.Combat.Magma",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FMagmaCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestEqual(TEXT("Three projectile salvo"),int32(UE_ARRAY_COUNT(MagmaSalvoAngles)),3);
    TestTrue(TEXT("Spread symmetric"),MagmaSalvoAngles[0]==-MagmaSalvoAngles[2] && MagmaSalvoAngles[1]==0);
    FArcadeDriveTuning Base;
    const auto Boost=ApplyAccelerationAbility(Base,true);
    const auto Dune=ApplyAccelerationAbility(Base,false);
    TestTrue(TEXT("Magma acceleration advantage"),Boost.Acceleration>Dune.Acceleration);
    TestTrue(TEXT("Distinct speed boost"),Boost.MaxSpeed<Dune.MaxSpeed);
    FVehicleEffectState State;
    State.Initialize(TEXT("V04"));
    TestTrue(TEXT("ThermalOverdrive starts"),State.Start(EActionSlot::Special,{}));
    TestTrue(TEXT("CeramicBarrier starts"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Heat reduced"),ResolveVehicleDamage(State,{20,EDamageKind::Heat}),10.0);
    TestEqual(TEXT("Energy reduced"),ResolveVehicleDamage(State,{20,EDamageKind::Energy}),10.0);
    TestEqual(TEXT("Blast not reduced"),ResolveVehicleDamage(State,{20,EDamageKind::Blast}),20.0);
    State.Advance(4.1);
    TestFalse(TEXT("Boost expired"),State.HasEffect(EEffectKind::Acceleration));
    TestEqual(TEXT("Guard expired"),ResolveVehicleDamage(State,{20,EDamageKind::Heat}),20.0);
    return true;
}
#endif
