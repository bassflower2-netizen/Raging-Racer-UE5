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
    const FArcadeDriveInput Request{.22,0.,0.};
    TestTrue(TEXT("Clear shallow water and speed deficit"),ShouldUseRivalHydroJet(Request,1,420.,3000.,2100.,true));
    TestTrue(TEXT("Deep water with same target"),ShouldUseRivalHydroJet({.44,0.,0.},2,420.,1500.,2100.,true));
    TestFalse(TEXT("Dry road"),ShouldUseRivalHydroJet(Request,0,420.,3000.,2100.,true));
    TestFalse(TEXT("At target speed"),ShouldUseRivalHydroJet(Request,1,660.,3000.,2100.,true));
    TestFalse(TEXT("No straight available"),ShouldUseRivalHydroJet(Request,1,420.,3000.,2100.,false));
    TestFalse(TEXT("Obstruction"),ShouldUseRivalHydroJet(Request,1,420.,3000.,1800.,true));
    TestFalse(TEXT("Braking"),ShouldUseRivalHydroJet({.22,0.,.1},1,420.,3000.,2100.,true));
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
