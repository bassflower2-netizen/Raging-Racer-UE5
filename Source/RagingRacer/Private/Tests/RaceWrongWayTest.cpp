#include "PrototypeTrackGuidance.h"
#include "DefinedWorldCatalog.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceWrongWayTest,"RagingRacer.Track.WrongWay",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRaceWrongWayTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Key=FGuid::NewGuid();
    FWrongWayCue Cue;
    for(double T:{0.,.25,.5,.75,1.})
        TestFalse(TEXT("Transient reversing suppressed"),Cue.Sample(Key,T,true,ETrackTravelDirection::Reverse));
    TestTrue(TEXT("Sustained reversing"),Cue.Sample(Key,1.25,true,ETrackTravelDirection::Reverse));
    TestFalse(TEXT("Forward clears cue"),Cue.Sample(Key,1.5,true,ETrackTravelDirection::Forward));
    TestFalse(TEXT("Ineligible clears cue"),Cue.Sample(Key,1.75,false,ETrackTravelDirection::Reverse));
    for(int32 I=1;I<=12;++I)
    {
        FTrackDefinition Track;
        if(!TestTrue(TEXT("World"),ResolveDefinedWorld(FString::Printf(TEXT("P%02d"),I),Track)))return false;
        FTrackRoadPlan Road;
        if(!TestTrue(TEXT("Road"),BuildTrackRoadPlan(Track,Road)))return false;
        const auto& Nodes=Track.GetNodes();
        const FVector Mid=(Nodes[0]+Nodes[1])*.5;
        const FVector Along=(Nodes[1]-Nodes[0]).GetSafeNormal2D();
        TestTrue(TEXT("Forward"),ReadTrackTravelDirection(Track,Road,Mid,Along*1000.)==ETrackTravelDirection::Forward);
        TestTrue(TEXT("Reverse"),ReadTrackTravelDirection(Track,Road,Mid,Along*(-1000.))==ETrackTravelDirection::Reverse);
        TestTrue(TEXT("Stationary"),ReadTrackTravelDirection(Track,Road,Mid,FVector::ZeroVector)==ETrackTravelDirection::Unknown);
    }
    return true;
}
#endif
