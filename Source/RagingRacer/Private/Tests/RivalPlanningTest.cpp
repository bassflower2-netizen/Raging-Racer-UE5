#include "GreyboxRivalBrain.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRivalPlanningTest,"RagingRacer.AI.PlanningBudget",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRivalPlanningTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxRivalBrain B;
    B.Initialize(0,.7);
    int32 Scans=0;
    for(int32 I=0;I<120;++I) if(B.ShouldScanPickups(1.0/120.0)) ++Scans;
    TestTrue(TEXT("Bounded scanning"),Scans>=9&&Scans<=11);
    TestFalse(TEXT("No rear probes on clear straight"),B.NeedsRearProbe(1000,3000));
    TestTrue(TEXT("Rear probes when stuck"),B.NeedsRearProbe(20,100));
    B.GetPassingState().Start(-1,FGuid::NewGuid());
    B.GetDefenseState().Start(1);
    B.ResetTransientManeuvers();
    TestEqual(TEXT("Passing cleared"),B.GetPassingState().GetSide(),0);
    TestFalse(TEXT("Passing lead identity cleared"),B.GetPassingState().GetLeadId().IsValid());
    TestEqual(TEXT("Defense cleared"),B.GetDefenseState().GetSide(),0);
    TestTrue(TEXT("Immediate rescan after reset"),B.ShouldScanPickups(.01));
    return true;
}
#endif
