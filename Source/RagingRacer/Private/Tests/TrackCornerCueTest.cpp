#include "PrototypeTrackGuidance.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTrackCornerCueTest,"RagingRacer.Track.CornerCue",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FTrackCornerCueTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    for(double Sign:{-1.,1.})
    {
        FTrackDefinition Track;
        if(!TestTrue(TEXT("Square"),Track.Initialize({FVector(0,0,0),FVector(8000,0,0),FVector(8000,Sign*8000,0),FVector(0,Sign*8000,0)},
            {600.,600.,600.,600.},{2000.,10000.,18000.,26000.})))return false;
        FTrackRoadPlan Road;
        if(!TestTrue(TEXT("Road"),BuildTrackRoadPlan(Track,Road)))return false;
        const auto Expected=Sign>0?ECornerCueKind::SharpRight:ECornerCueKind::SharpLeft;
        const FVector Position(6000,0,0);
        const auto Cue=ReadTrackCornerCue(Track,Road,Position,FVector(1500,0,0));
        TestTrue(TEXT("Correct side and severity"),Cue.Kind==Expected);
        TestTrue(TEXT("Distance"),FMath::IsNearlyEqual(Cue.DistanceCm,2000.,.001));
        TestTrue(TEXT("Slow outside horizon"),ReadTrackCornerCue(Track,Road,Position,FVector(300,0,0)).Kind==ECornerCueKind::None);
        TestTrue(TEXT("Reversing suppressed"),ReadTrackCornerCue(Track,Road,Position,FVector(-1500,0,0)).Kind==ECornerCueKind::None);
        const auto Wrap=ReadTrackCornerCue(Track,Road,FVector(0,Sign*2000,0),FVector(0,-Sign*1500,0));
        TestTrue(TEXT("Wrap corner"),Wrap.Kind==Expected&&FMath::IsNearlyEqual(Wrap.DistanceCm,2000.,.001));
    }
    return true;
}
#endif
