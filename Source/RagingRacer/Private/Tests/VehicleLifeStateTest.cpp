#include "VehicleLifeState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVehicleLifeStateTest, "RagingRacer.Combat.Lifecycle", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FVehicleLifeStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FVehicleLifeState Life;
    const FTransform DestroyedAt(FRotator(0,42,0), FVector(123,456,789));
    FTransform Spawn = FTransform::Identity;
    TestFalse(TEXT("Invalid capacity"), Life.Initialize(0));
    TestTrue(TEXT("Valid capacity"), Life.Initialize(100));
    TestTrue(TEXT("Damage"), Life.ApplyDamage(25, DestroyedAt) == EHealthChange::Damaged);
    TestEqual(TEXT("Health"), Life.GetHealth(), 75.0);
    TestEqual(TEXT("Repair capped"), Life.Repair(50), 25.0);
    TestTrue(TEXT("Destroyed"), Life.ApplyDamage(1000, DestroyedAt) == EHealthChange::Destroyed);
    TestTrue(TEXT("Duplicate destruction blocked"), Life.ApplyDamage(50, FTransform::Identity) == EHealthChange::Ignored);
    TestEqual(TEXT("No repair while destroyed"), Life.Repair(10), 0.0);
    TestFalse(TEXT("Early respawn blocked"), Life.Advance(0.99, Spawn));
    TestTrue(TEXT("Respawn at one second"), Life.Advance(0.01, Spawn));
    TestTrue(TEXT("Exact stored transform"), Spawn.Equals(DestroyedAt, 0.0));
    TestEqual(TEXT("Health restored"), Life.GetHealth(), 100.0);
    TestEqual(TEXT("New life identity"), Life.GetLifeId(), uint64(2));
    TestFalse(TEXT("No duplicate respawn"), Life.Advance(10, Spawn));
    Life.ApplyDamage(100, DestroyedAt);
    Life.EndRace();
    TestFalse(TEXT("No respawn after finish"), Life.Advance(5, Spawn));
    for(int32 Steps : {10,30,60,120})
    {
        TestTrue(TEXT("Initialize fixed-step life"),Life.Initialize(100));
        TestTrue(TEXT("Destroy"),Life.ApplyDamage(100,DestroyedAt)==EHealthChange::Destroyed);
        for(int32 Step=1;Step<Steps;++Step)
            TestFalse(TEXT("No early respawn"),Life.Advance(1.0/Steps,Spawn));
        TestTrue(TEXT("Respawn on one-second boundary"),Life.Advance(1.0/Steps,Spawn));
        TestTrue(TEXT("Stored transform retained"),Spawn.Equals(DestroyedAt,0.0));
    }
    return true;
}
#endif
