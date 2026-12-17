#include "CombatDispatch.h"
#include "RearHazardRules.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatDispatchTest,"RagingRacer.Combat.Dispatch",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCombatDispatchTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const EHazardProfile Expected[]={EHazardProfile::Caltrops,EHazardProfile::Freeze,EHazardProfile::Oil,EHazardProfile::Proximity,EHazardProfile::EMP,EHazardProfile::Caltrops,EHazardProfile::Acid,EHazardProfile::Gravity,EHazardProfile::Spore,EHazardProfile::Drift,EHazardProfile::Adhesion,EHazardProfile::FireOil};
    for(int32 I=1; I<=12; ++I)
    {
        EHazardProfile Profile=EHazardProfile::Caltrops;
        const bool Found=ResolveRearHazard(FString::Printf(TEXT("V%02d"),I),Profile);
        TestEqual(TEXT("Rear hazard dispatch"),Found,I!=6);
        if(!Found) continue;
        TestTrue(TEXT("Exact hazard profile"),Profile==Expected[I-1]);
        FRearHazardImpact Impact;
        if(!TestTrue(TEXT("Deployment profile"),ResolveRearHazardImpact(Profile,1.25,Impact)))return false;
        TestTrue(TEXT("Valid radius"),Impact.Radius>0.);
        FVehicleImpairments State;
        const bool bNewSource=Impact.ApplyImpairment(State,TEXT("V01"),1.);
        TestTrue(TEXT("Only acid changes attribution"),bNewSource==(I==7));
        TestTrue(TEXT("EMP independent of movement"),State.EMP.IsActive()==(I==5));
        TestTrue(TEXT("Movement effects"),State.HasMovementImpairment()==(I!=1&&I!=4&&I!=5));
        if(I==7)TestTrue(TEXT("Scaled corrosion"),FMath::IsNearlyEqual(State.Acid.Advance(.02),.2));
        if(I==12)TestTrue(TEXT("Fire plus oil"),Impact.Kind==EDamageKind::Heat&&
            Impact.Damage==22.5&&State.OilSlip.GetRemaining()==2.5);
        State.Clear();
        TestFalse(TEXT("Respawn removes effects"),State.HasMovementImpairment()||State.EMP.IsActive());
    }
    FRearHazardImpact Invalid;
    TestFalse(TEXT("Unknown hazard"),ResolveRearHazardImpact(static_cast<EHazardProfile>(255),1.,Invalid));
    TestFalse(TEXT("Invalid multiplier"),ResolveRearHazardImpact(EHazardProfile::Caltrops,0.,Invalid));
    EHazardProfile Out;
    TestFalse(TEXT("Unknown chassis"),ResolveRearHazard(TEXT("V13"),Out));
    TestFalse(TEXT("Noncanonical chassis"),ResolveRearHazard(TEXT("V1"),Out));
    return true;
}
#endif
