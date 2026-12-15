#include "DriverCatalog.h"
#include "VehicleActionState.h"
#include "VehicleLifeState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDriverCombatTest,"RagingRacer.Driver.Combat",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDriverCombatTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto* P=FindDriver(TEXT("D04"));
    if (!P) return false;
    FVehicleActionState A;
    A.Initialize(TEXT("V01"));
    TestTrue(TEXT("Driver cadence configured"),A.SetFireRate(DriverMultiplier(P->Offense)));
    A.SetActive(true);
    TestNotNull(TEXT("Forward action"),A.TryActivate(EActionSlot::Forward));
    TestTrue(TEXT("Weapon interval"),FMath::IsNearlyEqual(A.GetRemaining(EActionSlot::Forward),.4/1.2));
    TestNotNull(TEXT("Rear action"),A.TryActivate(EActionSlot::Rear));
    TestTrue(TEXT("Rear interval"),FMath::IsNearlyEqual(A.GetRemaining(EActionSlot::Rear),1.0/1.2));
    TestNotNull(TEXT("Special action"),A.TryActivate(EActionSlot::Special));
    TestEqual(TEXT("Special unchanged"),A.GetRemaining(EActionSlot::Special),5.0);
    TestFalse(TEXT("Cannot change during race"),A.SetFireRate(1));
    A.Initialize(TEXT("V01")); A.SetActive(true); A.TryActivate(EActionSlot::Forward);
    TestEqual(TEXT("Reset neutral"),A.GetRemaining(EActionSlot::Forward),.4);
    FVehicleLifeState Life;
    Life.Initialize(100);
    TestTrue(TEXT("Capacity set"),Life.SetInitialCapacity(DriverHealthCapacity(100,P)));
    TestEqual(TEXT("Capacity 120"),Life.GetHealth(),120.0);
    TestTrue(TEXT("Damage applied"),Life.ApplyDamage(120,FTransform::Identity)==EHealthChange::Destroyed);
    FTransform Spawn;
    TestTrue(TEXT("Respawn"),Life.Advance(1.0,Spawn));
    TestEqual(TEXT("Respawn retains capacity"),Life.GetHealth(),120.0);
    TestEqual(TEXT("Finan penalty"),DriverHealthCapacity(100,FindDriver(TEXT("D01"))),95.0);
    TestEqual(TEXT("Wrap"),NextDriverId(TEXT("D12")),FString(TEXT("D01")));
    return true;
}
#endif
