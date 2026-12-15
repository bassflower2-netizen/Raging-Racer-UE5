#include "ZeroGCombatRules.h"
#include "VehicleDamageRules.h"
#include "RubiconRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FZeroGCombatRulesTest,"RagingRacer.Combat.ZeroG",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FZeroGCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestTrue(TEXT("Lunar launch"),CanLunarLaunch(.16,800,false));
    TestFalse(TEXT("No repeated launch"),CanLunarLaunch(0,800,true));
    TestFalse(TEXT("No normal launch"),CanLunarLaunch(1,800,false));
    FAdhesionStatus Mine; Mine.Apply(2.5); Mine.Apply(2.5);
    TestEqual(TEXT("No stacking"),Mine.SpeedMultiplier(),.6);
    Mine.Advance(2.6); TestFalse(TEXT("Expires"),Mine.IsActive());
    Mine.Apply(2.5); Mine.Clear(); TestFalse(TEXT("Purge"),Mine.IsActive());
    FVehicleEffectState State; State.Initialize(TEXT("V11"));
    TestFalse(TEXT("Grounded return denied"),State.Start(EActionSlot::Special,{}));
    FEffectContext Air; Air.bGrounded=false;
    TestTrue(TEXT("Airborne return allowed"),State.Start(EActionSlot::Special,Air));
    TestTrue(TEXT("Shield starts"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Front energy half"),ResolveVehicleDamage(State,{32,EDamageKind::Energy,EHitDirection::Front}),16.0);
    TestEqual(TEXT("Rear energy unchanged"),ResolveVehicleDamage(State,{32,EDamageKind::Energy,EHitDirection::Rear}),32.0);
    return true;
}
#endif
