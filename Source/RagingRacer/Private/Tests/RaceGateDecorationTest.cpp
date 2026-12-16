#include "PrototypeTrackGuidance.h"
#include "DefinedWorldCatalog.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceGateDecorationTest,"RagingRacer.Track.GateDecoration",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRaceGateDecorationTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    for(int32 I=1;I<=12;++I)
    {
        FTrackDefinition D;
        if(!TestTrue(TEXT("Track"),ResolveDefinedWorld(FString::Printf(TEXT("P%02d"),I),D)))return false;
        FTrackRoadPlan Road;
        if(!TestTrue(TEXT("Road"),BuildTrackRoadPlan(D,Road)))return false;
        TArray<FGateAccent> Marks;
        if(!TestTrue(TEXT("Gate decoration"),BuildGateAccents(D,Road,Marks)))return false;
        TestTrue(TEXT("Bounded marks"),Marks.Num()>0&&Marks.Num()<=GateAccentLimit);
        int32 Counts[64]={};
        for(const auto& Mark:Marks)
        {
            if(!TestTrue(TEXT("Gate index"),Mark.GateIndex>=0&&Mark.GateIndex<D.GetGateCount()))return false;
            ++Counts[Mark.GateIndex];
            const auto Side=FVector::CrossProduct(FVector::UpVector,Mark.Forward);
            for(double X:{-1.,1.})for(double Y:{-1.,1.})
                TestTrue(TEXT("Road clearance"),IsInsideRoad(Road,Mark.Center+Mark.Forward*(X*Mark.Size.X*.5)+Side*(Y*Mark.Size.Y*.5),30.));
        }
        for(int32 K=0;K<D.GetGateCount();++K)TestTrue(TEXT("Every gate marked"),Counts[K]>=1&&Counts[K]<=4);
    }
    return true;
}
#endif
