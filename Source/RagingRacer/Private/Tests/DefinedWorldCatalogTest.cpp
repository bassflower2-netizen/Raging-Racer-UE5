#include "DefinedWorldCatalog.h"
#include "DefinedStartGrid.h"
#include "MenuCircuitPreview.h"
#include "WorldDriveTuning.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDefinedWorldCatalogTest,"RagingRacer.Track.WorldCatalog",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDefinedWorldCatalogTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    TestEqual(TEXT("Legacy alias"),ResolveDefinedWorldOption(TEXT("?DesertPrototype=1"),false),FString(TEXT("P01")));
    TestEqual(TEXT("Glacies selection"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P02"),false),FString(TEXT("P02")));
    TestTrue(TEXT("Career isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P02"),true).IsEmpty());
    TestTrue(TEXT("Conflicting options rejected"),ResolveDefinedWorldOption(TEXT("?DesertPrototype=1?DefinedWorld=P02"),false).IsEmpty());
    const FString DemoMap=TEXT("/Game/Maps/FirstPlayableGenerated");
    TestEqual(TEXT("Default demo map starts Desert"),ResolveLaunchWorld(TEXT(""),false,DemoMap),FString(TEXT("P01")));
    TestEqual(TEXT("Explicit selection takes priority"),ResolveLaunchWorld(TEXT("?DefinedWorld=P02"),false,DemoMap),FString(TEXT("P02")));
    TestTrue(TEXT("Demo map career isolated"),ResolveLaunchWorld(TEXT("?CareerPrototype=1"),true,DemoMap).IsEmpty());
    TestTrue(TEXT("Other maps unchanged"),ResolveLaunchWorld(TEXT(""),false,TEXT("/Game/Maps/Development")).IsEmpty());
    TestTrue(TEXT("Conflict does not default"),ResolveLaunchWorld(TEXT("?DesertPrototype=1?DefinedWorld=P02"),false,DemoMap).IsEmpty());
    TestTrue(TEXT("Unknown explicit world does not default"),ResolveLaunchWorld(TEXT("?DefinedWorld=P99"),false,DemoMap).IsEmpty());
    TestEqual(TEXT("Vulcanis selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P04"),false,DemoMap),FString(TEXT("P04")));
    TestEqual(TEXT("Pelagia selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P05"),false,DemoMap),FString(TEXT("P05")));
    TestTrue(TEXT("Pelagia career remains isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P05"),true).IsEmpty());
    TestEqual(TEXT("Aeolus selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P06"),false,DemoMap),FString(TEXT("P06")));
    TestTrue(TEXT("Aeolus career remains isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P06"),true).IsEmpty());
    TestEqual(TEXT("Corrosia selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P07"),false,DemoMap),FString(TEXT("P07")));
    TestTrue(TEXT("Corrosia career remains isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P07"),true).IsEmpty());
    TestEqual(TEXT("Baryon selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P08"),false,DemoMap),FString(TEXT("P08")));
    TestTrue(TEXT("Baryon career remains isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P08"),true).IsEmpty());
    TestEqual(TEXT("Mycelia selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P09"),false,DemoMap),FString(TEXT("P09")));
    TestTrue(TEXT("Mycelia career remains isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P09"),true).IsEmpty());
    TestEqual(TEXT("Rubicon selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P10"),false,DemoMap),FString(TEXT("P10")));
    TestTrue(TEXT("Rubicon career remains isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P10"),true).IsEmpty());
    TestEqual(TEXT("Selene selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P11"),false,DemoMap),FString(TEXT("P11")));
    TestTrue(TEXT("Selene career remains isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P11"),true).IsEmpty());
    TestEqual(TEXT("Aethelgard selection"),ResolveLaunchWorld(TEXT("?DefinedWorld=P12"),false,DemoMap),FString(TEXT("P12")));
    TestTrue(TEXT("Aethelgard career remains isolated"),ResolveDefinedWorldOption(TEXT("?DefinedWorld=P12"),true).IsEmpty());
    for(const TCHAR* World:{TEXT("P01"),TEXT("P02"),TEXT("P03"),TEXT("P04"),TEXT("P05"),TEXT("P06"),TEXT("P07"),TEXT("P08"),TEXT("P09"),TEXT("P10"),TEXT("P11"),TEXT("P12")})
    {
        FTrackDefinition GridDefinition;
        FTrackRoadPlan GridRoad;
        TArray<FVector> StartGrid;
        if(!TestTrue(FString::Printf(TEXT("%s defined geometry"),World),ResolveDefinedWorld(World,GridDefinition)))return false;
        FMenuCircuitPreview Preview;
        TestTrue(TEXT("Menu circuit loads"),Preview.Select(World));
        TestEqual(TEXT("Menu matches track"),Preview.Outline.Num(),GridDefinition.GetNodes().Num());
        TestTrue(TEXT("Menu direction matches +X start"),Preview.Forward.Y<-.99);
        if(!TestTrue(TEXT("Grid road"),BuildTrackRoadPlan(GridDefinition,GridRoad)))return false;
        TArray<FDefinedTrackObstacle> Obstacles;
        if(!TestTrue(TEXT("Map blockers use collision plan"),BuildDefinedTrackObstacles(GridDefinition,GridRoad,DefinedWorldZones(World),Obstacles)))return false;
        TestEqual(TEXT("Menu blocker count"),Preview.Blockers.Num(),Obstacles.Num());
        TArray<FVector> Extents=GridDefinition.GetNodes();
        Extents.Append(GridRoad.LeftEdge);Extents.Append(GridRoad.RightEdge);
        FMinimapProjection Map;
        if(!TestTrue(TEXT("Full road projection"),FMinimapProjection::Build(Extents,{.5,.5},{.80,.80},Map)))return false;
        for(int32 I=0;I<Obstacles.Num()&&I<Preview.Blockers.Num();++I)
        {
            FVector2D Expected;
            TestTrue(TEXT("Blocker on actual map"),Map.Project(Obstacles[I].Center,Expected)&&Preview.Blockers[I].Equals(Expected,1.e-6));
        }
        if(!TestTrue(TEXT("Safe start grid"),BuildDefinedStartGrid(GridDefinition,GridRoad,StartGrid)))return false;
        TestEqual(TEXT("Four distinct grid positions"),StartGrid.Num(),4);
        TestTrue(TEXT("Player position unchanged"),StartGrid[0].Equals(FVector(1600,0,120),0.01));
        for(const auto& P:StartGrid)TestTrue(TEXT("Safe road clearance"),IsInsideRoad(GridRoad,P,200.0));
        FTrackRoadPlan MissingRoad;
        TestFalse(TEXT("Reject empty road"),BuildDefinedStartGrid(GridDefinition,MissingRoad,StartGrid));
        TestEqual(TEXT("Failed grid leaves prior output intact"),StartGrid.Num(),4);
    }
    FTrackDefinition D;
    if(!TestTrue(TEXT("Glacies geometry"),ResolveDefinedWorld(TEXT("P02"),D)))return false;
    TestEqual(TEXT("Eight legs"),D.GetNodes().Num(),8);
    TestEqual(TEXT("Seven gates"),D.GetGateCount(),7);
    TestTrue(TEXT("Unknown world rejected"),!ResolveDefinedWorld(TEXT("P99"),D));
    FTrackRoadPlan Road;
    if(!BuildTrackRoadPlan(D,Road))return false;
    for(int32 Seed=0;Seed<64;++Seed)
    {
        const auto Slots=MakeDefinedPickupLayout(D,Seed);
        if(!TestEqual(TEXT("Twelve pickups"),Slots.Num(),12))return false;
        for(const auto& Slot:Slots)TestTrue(TEXT("Safe placement"),IsInsideRoad(Road,Slot.Position,240));
    }
    FWorldDriveProfile Ice,Native;
    TestTrue(TEXT("Ice profile"),ResolveWorldDrive(TEXT("P02"),TEXT("V01"),Ice));
    TestTrue(TEXT("Native profile"),ResolveWorldDrive(TEXT("P02"),TEXT("V02"),Native));
    TestTrue(TEXT("Native grip advantage"),Native.Grip>Ice.Grip);
    return true;
}
#endif
