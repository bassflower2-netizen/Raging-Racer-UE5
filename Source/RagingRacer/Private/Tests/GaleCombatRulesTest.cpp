#include "GaleCombatRules.h"
#include "VehicleDamageRules.h"
#include "RaceGateGeometry.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGaleCombatRulesTest,"RagingRacer.Combat.Gale",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGaleCombatRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    double Z=GaleDeckZ;
    for (int32 I=0; I<100; ++I) Z+=GaleVerticalDelta(Z,true,0.01);
    TestEqual(TEXT("Lift capped"),Z,GaleDeckZ+GaleLiftHeight);
    FRaceGateGeometry Gate{FVector(0,0,GaleDeckZ),FVector::ForwardVector,600,300};
    double Alpha=0;
    TestTrue(TEXT("Lifted racer still crosses gate"),Gate.Sweep(FVector(-10,0,Z),FVector(10,0,Z),true,Alpha));
    for (int32 I=0; I<100; ++I) Z+=GaleVerticalDelta(Z,false,0.01);
    TestEqual(TEXT("Return to deck"),Z,GaleDeckZ);
    FGaleBurst Burst;
    TestTrue(TEXT("Start burst"),Burst.Start());
    TestFalse(TEXT("No duplicate start"),Burst.Start());
    int32 Shots=1;
    for (int32 I=0; I<50; ++I) if (Burst.Advance(0.01)) ++Shots;
    TestEqual(TEXT("Exactly four shots"),Shots,GaleBurstShots);
    TestFalse(TEXT("Burst finished"),Burst.IsActive());
    Burst.Start(); Burst.Clear();
    TestFalse(TEXT("Life reset cancels followups"),Burst.Advance(0.05));
    FVehicleEffectState State;
    State.Initialize(TEXT("V06"));
    TestTrue(TEXT("HoverLift starts"),State.Start(EActionSlot::Special,{}));
    TestTrue(TEXT("WingShield starts"),State.Start(EActionSlot::Defense,{}));
    TestEqual(TEXT("Side energy halved"),ResolveVehicleDamage(State,{20,EDamageKind::Energy,EHitDirection::Side}),10.0);
    TestEqual(TEXT("Front energy unchanged"),ResolveVehicleDamage(State,{20,EDamageKind::Energy,EHitDirection::Front}),20.0);
    State.Advance(3.1);
    TestFalse(TEXT("Lift expired"),State.HasEffect(EEffectKind::VerticalLift));
    TestEqual(TEXT("Shield expired"),ResolveVehicleDamage(State,{20,EDamageKind::Energy,EHitDirection::Side}),20.0);
    return true;
}
#endif
