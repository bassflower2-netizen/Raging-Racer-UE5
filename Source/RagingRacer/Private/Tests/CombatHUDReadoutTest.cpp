#include "CombatHUDReadout.h"
#include "VehicleImpairments.h"
#include "VehicleActionState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatHUDReadoutTest,"RagingRacer.UI.CombatHUDReadout",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCombatHUDReadoutTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestTrue(TEXT("Half health"),FMath::IsNearlyEqual(FCombatHUDReadout::Fraction(50,100),.5));
    TestTrue(TEXT("Negative health clamped"),FCombatHUDReadout::Fraction(-1,100)==0);
    TestTrue(TEXT("Overfull clamped"),FCombatHUDReadout::Fraction(120,100)==1);
    TestTrue(TEXT("Missing maximum safe"),FCombatHUDReadout::Fraction(10,0)==0);
    TestTrue(TEXT("Inactive overrides resources"),FCombatHUDReadout::Status(false,false,12,0)==EActionHUDStatus::Inactive);
    TestTrue(TEXT("EMP overrides resources"),FCombatHUDReadout::Status(true,true,12,0)==EActionHUDStatus::Disabled);
    TestTrue(TEXT("No charges"),FCombatHUDReadout::Status(true,false,0,1)==EActionHUDStatus::Empty);
    TestTrue(TEXT("Cooling"),FCombatHUDReadout::Status(true,false,1,.1)==EActionHUDStatus::Cooling);
    TestTrue(TEXT("Available resources"),FCombatHUDReadout::Status(true,false,1,0)==EActionHUDStatus::Available);
    FVehicleActionState Actions;
    TestEqual(TEXT("Uninitialized capacity"),Actions.GetCapacity(EActionSlot::Forward),0);
    if(!TestTrue(TEXT("Initialize action state"),Actions.Initialize(TEXT("V01"))))return false;
    TestEqual(TEXT("Front capacity"),Actions.GetCapacity(EActionSlot::Forward),12);
    TestTrue(TEXT("Adjust fire rate"),Actions.SetFireRate(2));
    TestTrue(TEXT("Adjusted cooldown"),FMath::IsNearlyEqual(Actions.GetCooldownDuration(EActionSlot::Forward),.2));
    TestTrue(TEXT("Special unaffected"),FMath::IsNearlyEqual(Actions.GetCooldownDuration(EActionSlot::Special),5.0));
    Actions.SetActive(true);
    TestTrue(TEXT("Fire action"),Actions.TryActivate(EActionSlot::Forward)!=nullptr);
    TestEqual(TEXT("One charge consumed"),Actions.GetCharges(EActionSlot::Forward),11);
    TestTrue(TEXT("Full cooldown on fire"),FMath::IsNearlyEqual(FCombatHUDReadout::Fraction(Actions.GetRemaining(EActionSlot::Forward),Actions.GetCooldownDuration(EActionSlot::Forward)),1.0));
    Actions.Advance(.1);
    TestTrue(TEXT("Half cooldown remaining"),FMath::IsNearlyEqual(FCombatHUDReadout::Fraction(Actions.GetRemaining(EActionSlot::Forward),Actions.GetCooldownDuration(EActionSlot::Forward)),.5));
    Actions.Advance(.1);
    TestTrue(TEXT("Cooldown completed"),Actions.CanActivate(EActionSlot::Forward));
    FVehicleImpairments Timers;
    Timers.EMP.Apply(2.5);
    TestFalse(TEXT("EMP alone cannot be purged"),Timers.HasMovementImpairment());
    Timers.OilSlip.Apply(2.5);
    TestTrue(TEXT("Oil can be purged"),Timers.HasMovementImpairment());
    Timers.Advance(.02);
    TestEqual(TEXT("Active timer rounds up"),FCombatHUDReadout::RemainingTenths(Timers.OilSlip.GetRemaining()),25);
    Timers.ClearMovement();
    TestEqual(TEXT("Purge hides oil"),FCombatHUDReadout::RemainingTenths(Timers.OilSlip.GetRemaining()),0);
    TestTrue(TEXT("Purge preserves EMP"),Timers.EMP.IsActive());
    Timers.Clear();
    TestFalse(TEXT("Lifecycle reset clears EMP"),Timers.EMP.IsActive());
    return true;
}
#endif
