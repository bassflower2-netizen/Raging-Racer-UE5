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
            FRacerProgress Player;
            Player.Checkpoints=Progress;
            const auto Nav=ReadTrackNavigationFrame(Track,Road,&Player,P,F*1500.,true,true);
            TestTrue(TEXT("Shared distance"),Nav.HasDistance&&FMath::IsNearlyEqual(Nav.DistanceCm,Distance,.001));
            TestTrue(TEXT("Shared route"),!Nav.Recovering&&Nav.RouteLine.Num()>1);
            const auto Disabled=ReadTrackNavigationFrame(Track,Road,&Player,P,F*1500.,false,true);
            TestFalse(TEXT("Disabled navigation"),Disabled.HasDistance||Disabled.Recovering||!Disabled.RouteLine.IsEmpty());
            Progress.Cross(G,true,true);
        }
        const double End=Track.GetLength()+Gates[0],Mid=(Gates.Last()+End)*.5;
        FCheckpointRecoveryHint Hint;
        Track.Sample(Gates.Last()-50.,P,F,Width);
        TestFalse(TEXT("Grace before closing sector"),ReadCheckpointRecovery(Track,Road,Progress,P,Hint));
        TestFalse(TEXT("Outside strict distance band"),ReadCheckpointRouteDistance(Track,Road,Progress,P,Distance));
        Track.Sample(Gates.Last()-.5,P,F,Width);
        TestTrue(TEXT("Closing sector distance tolerance"),ReadCheckpointRouteDistance(Track,Road,Progress,P,Distance));
        TestTrue(TEXT("Clamped distance"),FMath::IsNearlyEqual(Distance,End-Gates.Last(),.01));
        Track.Sample(Gates.Last()-200.,P,F,Width);
        TestTrue(TEXT("Outside grace requires recovery"),ReadCheckpointRecovery(Track,Road,Progress,P,Hint));
        Track.Sample((Gates[0]+Gates[1])*.5,P,F,Width);
        if(TestTrue(TEXT("Missed wrap gate recovery"),ReadCheckpointRecovery(Track,Road,Progress,P,Hint)))
        {
            TestEqual(TEXT("Required gate unchanged"),Hint.Gate,0);
            const auto Actual=Track.Gates();
            TestTrue(TEXT("Approach side"),FVector::DotProduct(Hint.Approach-Actual[0].Center,Actual[0].Forward)<-25.);
        }
        Track.Sample(Mid,P,F,Width);
        TestTrue(TEXT("Wrap"),ReadCheckpointRouteDistance(Track,Road,Progress,P,Distance));
        TestTrue(TEXT("Wrap distance"),FMath::IsNearlyEqual(Distance,End-Mid,.001));
        TArray<FVector> Line;
        if(TestTrue(TEXT("Wrap route line"),BuildCheckpointRouteLine(Track,Road,Progress,P,Line)))
        {
            double Sum=0;
            for(int32 J=1;J<Line.Num();++J)Sum+=FVector::Dist2D(Line[J-1],Line[J]);
            TestTrue(TEXT("Route follows actual vertices"),FMath::IsNearlyEqual(Sum,Distance,.01));
            TestTrue(TEXT("Gate endpoint"),FVector::Dist2D(Line.Last(),Track.Gates()[0].Center)<.01);
        }
        TestFalse(TEXT("Valid sector needs no recovery"),ReadCheckpointRecovery(Track,Road,Progress,P,Hint));
        Progress.Cross(0,true,true);
        TestFalse(TEXT("Finished"),ReadCheckpointRouteDistance(Track,Road,Progress,P,Distance));
    }
    return true;
}
#endif
