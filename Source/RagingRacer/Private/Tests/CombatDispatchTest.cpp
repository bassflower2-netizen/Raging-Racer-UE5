#include "CombatDispatch.h"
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
        if(Found) TestTrue(TEXT("Exact hazard profile"),Profile==Expected[I-1]);
    }
    EHazardProfile Out;
    TestFalse(TEXT("Unknown chassis"),ResolveRearHazard(TEXT("V13"),Out));
    TestFalse(TEXT("Noncanonical chassis"),ResolveRearHazard(TEXT("V1"),Out));
    return true;
}
#endif
