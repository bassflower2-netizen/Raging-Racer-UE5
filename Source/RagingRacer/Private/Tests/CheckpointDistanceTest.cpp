#include "PrototypeTrackGuidance.h"
#include "DefinedWorldCatalog.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCheckpointDistanceTest,"RagingRacer.Track.CheckpointDistance",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FCheckpointDistanceTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    for(int32 I=1;I<=12;++I)
    {
        FTrackDefinition Track;
        if(!TestTrue(TEXT("World"),ResolveDefinedWorld(FString::Printf(TEXT("P%02d"),I),Track)))return false;
        FTrackRoadPlan Road;
        if(!TestTrue(TEXT("Road"),BuildTrackRoadPlan(Track,Road)))return false;
        FRaceCheckpointState Progress;
        const auto& Gates=Track.GetGateDistances();
        if(!TestTrue(TEXT("Initialize"),Progress.Initialize(Gates.Num(),1)))return false;
        double Distance=-1,Width=0;
        FVector P,F;
        for(int32 G=0;G<Gates.Num();++G)
        {
            const double Mid=(Gates[G]+(G==0?0.:Gates[G-1]))*.5;
            Track.Sample(Mid,P,F,Width);
            TestTrue(TEXT("Sector midpoint"),ReadCheckpointRouteDistance(Track,Road,Progress,P,Distance));
            TestTrue(TEXT("Distance along track"),FMath::IsNearlyEqual(Distance,Gates[G]-Mid,.001));
            Progress.Cross(G,true,true);
        }
        const double End=Track.GetLength()+Gates[0],Mid=(Gates.Last()+End)*.5;
        Track.Sample(Mid,P,F,Width);
        TestTrue(TEXT("Wrap"),ReadCheckpointRouteDistance(Track,Road,Progress,P,Distance));
        TestTrue(TEXT("Wrap distance"),FMath::IsNearlyEqual(Distance,End-Mid,.001));
        Progress.Cross(0,true,true);
        TestFalse(TEXT("Finished"),ReadCheckpointRouteDistance(Track,Road,Progress,P,Distance));
    }
    return true;
}
#endif
