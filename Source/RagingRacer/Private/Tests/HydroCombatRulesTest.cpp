#include "HydroCombatRules.h"
#include "VehicleDamageRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHydroCombatRulesTest,"RagingRacer.Combat.Hydro",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FHydroCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FEMPState EMP;
    EMP.Apply(EMPDuration);
    TestTrue(TEXT("EMP active"),EMP.IsActive());
    EMP.Advance(2);
    EMP.Apply(EMPDuration);
    EMP.Advance(2.6);
    TestFalse(TEXT("Refresh no stacking"),EMP.IsActive());
    EMP.Apply(EMPDuration); EMP.Clear();
    TestFalse(TEXT("Life reset"),EMP.IsActive());
    FArcadeDriveTuning Base;
    TestEqual(TEXT("Dry no boost"),ApplyHydroJet(Base,0,true).MaxSpeed,Base.MaxSpeed);
    TestTrue(TEXT("Wet boost"),ApplyHydroJet(Base,2,true).Acceleration>Base.Acceleration);
    FVehicleEffectState State;
    State.Initialize(TEXT("V05"));
    TestFalse(TEXT("Dry activation denied"),State.Start(EActionSlot::Special,{}));
    FEffectContext Wet; Wet.bInWater=true;
    TestTrue(TEXT("Wet activation"),State.Start(EActionSlot::Special,Wet));
    TestTrue(TEXT("Initial guidance allowed"),CanMaintainGuidance(State));
    State.Start(EActionSlot::Defense,{});
    TestFalse(TEXT("WaterCurtain disrupts guidance"),CanMaintainGuidance(State));
    TestEqual(TEXT("No direct damage immunity"),ResolveVehicleDamage(State,{20,EDamageKind::Projectile}),20.0);
    State.Advance(3.1);
    TestTrue(TEXT("Guidance restored"),CanMaintainGuidance(State));
    return true;
}
#endif
