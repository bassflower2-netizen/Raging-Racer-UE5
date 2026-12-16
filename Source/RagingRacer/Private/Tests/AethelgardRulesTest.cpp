#include "AethelgardRules.h"
#include "GreyboxCourse.h"
#include "DefinedWorldCatalog.h"
#include "DefinedTrackObstacles.h"
#include "DefinedPickupLayout.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAethelgardRulesTest,"RagingRacer.Drive.Aethelgard",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FAethelgardRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P12"),Course)) return false;
    const auto Zones=Course.UrbanZones();
    if (Zones.Num()!=2) return false;
    TestEqual(TEXT("Expressway"),Course.UrbanZoneAt(Zones[0].GetCenter()),1);
    TestEqual(TEXT("Slick pavement"),Course.UrbanZoneAt(Zones[1].GetCenter()),2);
    TestEqual(TEXT("Grid clear"),Course.UrbanZoneAt(FVector(1600,0,120)),0);
    FWorldDriveProfile Standard,Neon;
    ResolveWorldDrive(TEXT("P12"),TEXT("V01"),Standard);
    ResolveWorldDrive(TEXT("P12"),TEXT("V12"),Neon);
    TestTrue(TEXT("Urban specialist"),ApplyUrbanSurface(Neon,2).Grip>ApplyUrbanSurface(Standard,2).Grip);
    TestTrue(TEXT("Expressway grip"),ApplyUrbanSurface(Standard,1).Grip>Standard.Grip);
    TestEqual(TEXT("No zone no change"),ApplyUrbanSurface(Standard,0).Brake,Standard.Brake);
    for (const auto& Barrier:Course.UrbanBarriers())
    {
        const auto Center=Barrier.GetCenter();
        TestTrue(TEXT("Centre corridor remains clear"),FMath::Abs(Center.X)>430 || FMath::Abs(Center.Y-Course.Height)>430);
        for (const auto& Gate:Course.Gates()) TestFalse(TEXT("Gate centre clear"),Barrier.IsInsideOrOn(Gate.Center));
    }
    const auto D=MakeAethelgardPrototype();
    const auto DefinedZones=DefinedWorldZones(TEXT("P12"));
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Aethelgard road"),BuildTrackRoadPlan(D,Road)))return false;
    TestTrue(TEXT("Valid urban zones"),ValidateDefinedZones(D,DefinedZones));
    TestEqual(TEXT("Four urban zones"),DefinedZones.Num(),4);
    for(const auto& Zone:DefinedZones)
    {
        FVector Point,Forward;double Width;
        if(!D.Sample((Zone.Start+Zone.End)*.5,Point,Forward,Width))return false;
        TestEqual(TEXT("Defined urban zone"),DefinedUrbanZoneAt(D,Road,DefinedZones,Point),Zone.Kind==EDefinedZoneKind::Urban?1:2);
        TestEqual(TEXT("Above surface"),DefinedUrbanZoneAt(D,Road,DefinedZones,Point+FVector(0,0,200)),0);
        TArray<FVector> V;TArray<int32> I;
        TestTrue(TEXT("Urban overlay"),BuildDefinedZoneOverlay(D,Road,Zone,V,I));
        for(const auto& Vertex:V)TestTrue(TEXT("Overlay clearance"),IsInsideRoad(Road,Vertex,50));
    }
    TestEqual(TEXT("Grid clear"),DefinedUrbanZoneAt(D,Road,DefinedZones,FVector(1600,0,120)),0);
    TArray<FDefinedTrackObstacle> Obstacles;
    if(!TestTrue(TEXT("Barrier plan"),BuildDefinedTrackObstacles(D,Road,DefinedZones,Obstacles)))return false;
    TestEqual(TEXT("Four barriers"),Obstacles.Num(),4);
    for(const auto& Barrier:Obstacles)
    {
        TestTrue(TEXT("Barrier type"),Barrier.Kind==EDefinedObstacleKind::UrbanBarrier);
        TestFalse(TEXT("Blocked pickup location"),ClearsDefinedObstacles(Obstacles,Barrier.Center));
        double Along=0,Offset=0;
        TestTrue(TEXT("Barrier projects"),D.ProjectNearest(Barrier.Center,Along,Offset));
        TestTrue(TEXT("Centre lane remains open"),Offset>=550);
    }
    for(int32 Seed=0;Seed<64;++Seed)
    {
        const auto Slots=MakeDefinedPickupLayout(D,Seed,DefinedZones);
        TestEqual(TEXT("Twelve pickups"),Slots.Num(),12);
        for(const auto& Slot:Slots)TestTrue(TEXT("Pickup clear of barriers"),ClearsDefinedObstacles(Obstacles,Slot.Position));
    }
    return true;
}
#endif
