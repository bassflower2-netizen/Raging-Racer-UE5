#include "DefinedEnvironmentZones.h"
#include "DefinedWorldCatalog.h"
#include "WorldDriveTuning.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDefinedEnvironmentZonesTest,"RagingRacer.Track.EnvironmentZones",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDefinedEnvironmentZonesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto D=MakeGlaciesPrototype();
    const auto Zones=DefinedWorldZones(TEXT("P02"));
    FTrackRoadPlan Road;
    if(!BuildTrackRoadPlan(D,Road))return false;
    TestTrue(TEXT("Valid intervals"),ValidateDefinedZones(D,Zones));
    TestFalse(TEXT("Overlap rejected"),ValidateDefinedZones(D,{{EDefinedZoneKind::Ice,1000,2000},{EDefinedZoneKind::Mud,1500,3000}}));
    FVector P,F;double W;
    D.Sample(13000,P,F,W);
    const auto* Z=FindDefinedZone(D,Road,Zones,P);
    TestTrue(TEXT("Ice classified"),Z&&Z->Kind==EDefinedZoneKind::Ice);
    D.Sample(2000,P,F,W);
    TestTrue(TEXT("Grid has no zone"),FindDefinedZone(D,Road,Zones,P)==nullptr);
    for(const auto& Zone:Zones)
    {
        TArray<FVector> V;TArray<int32> T;
        TestTrue(TEXT("Overlay built"),BuildDefinedZoneOverlay(D,Road,Zone,V,T));
        TestTrue(TEXT("Triangles"),T.Num()>0&&T.Num()%3==0);
        for(const auto& Point:V)TestTrue(TEXT("Overlay on deck"),IsInsideRoad(Road,Point,50));
    }
    const auto Volcano=MakeVulcanisPrototype();
    const auto Heat=DefinedWorldZones(TEXT("P04"));
    FTrackRoadPlan VolcanicRoad;
    if(!TestTrue(TEXT("Vulcanis road"),BuildTrackRoadPlan(Volcano,VolcanicRoad)))return false;
    TestTrue(TEXT("Valid heat intervals"),ValidateDefinedZones(Volcano,Heat));
    TestEqual(TEXT("Three heat zones"),Heat.Num(),3);
    for(const auto& Zone:Heat)
    {
        if(!Volcano.Sample((Zone.Start+Zone.End)*.5,P,F,W))return false;
        const auto* Hit=FindDefinedZone(Volcano,VolcanicRoad,Heat,P);
        TestTrue(TEXT("Heat classified"),Hit&&Hit->Kind==EDefinedZoneKind::Heat);
        TArray<FVector> V;TArray<int32> T;
        TestTrue(TEXT("Heat overlay built"),BuildDefinedZoneOverlay(Volcano,VolcanicRoad,Zone,V,T));
        for(const auto& Point:V)TestTrue(TEXT("Heat overlay on deck"),IsInsideRoad(VolcanicRoad,Point,50));
    }
    if(!Volcano.Sample(2000,P,F,W))return false;
    TestTrue(TEXT("Vulcanis grid clear"),FindDefinedZone(Volcano,VolcanicRoad,Heat,P)==nullptr);
    const auto Lagoon=MakePelagiaPrototype();
    const auto Water=DefinedWorldZones(TEXT("P05"));
    FTrackRoadPlan WaterRoad;
    if(!TestTrue(TEXT("Pelagia road"),BuildTrackRoadPlan(Lagoon,WaterRoad)))return false;
    TestTrue(TEXT("Valid water zones"),ValidateDefinedZones(Lagoon,Water));
    TestEqual(TEXT("Four water zones"),Water.Num(),4);
    for(const auto& Zone:Water)
    {
        if(!Lagoon.Sample((Zone.Start+Zone.End)*.5,P,F,W))return false;
        TestEqual(TEXT("Water depth"),DefinedWaterDepthAt(Lagoon,WaterRoad,Water,P),
            Zone.Kind==EDefinedZoneKind::ShallowWater?1:2);
        TArray<FVector> V;TArray<int32> T;
        TestTrue(TEXT("Water overlay"),BuildDefinedZoneOverlay(Lagoon,WaterRoad,Zone,V,T));
        for(const auto& Point:V)TestTrue(TEXT("Water overlay on deck"),IsInsideRoad(WaterRoad,Point,50));
    }
    if(!Lagoon.Sample(2000,P,F,W))return false;
    TestEqual(TEXT("Dry grid"),DefinedWaterDepthAt(Lagoon,WaterRoad,Water,P),0);
    TestEqual(TEXT("Offroad not water"),DefinedWaterDepthAt(Lagoon,WaterRoad,Water,FVector(500000,500000,120)),0);
    FWorldDriveProfile Ordinary,Hydro;
    if(!ResolveWorldDrive(TEXT("P05"),TEXT("V01"),Ordinary)||!ResolveWorldDrive(TEXT("P05"),TEXT("V05"),Hydro))return false;
    const auto Shallow=ApplyWaterSurface(Ordinary,TEXT("V01"),1);
    const auto Deep=ApplyWaterSurface(Ordinary,TEXT("V01"),2);
    const auto HydroDeep=ApplyWaterSurface(Hydro,TEXT("V05"),2);
    TestTrue(TEXT("Deep water slows ordinary cars more"),Deep.MaxSpeed<Shallow.MaxSpeed);
    TestTrue(TEXT("Hydro retains proportionally more speed"),HydroDeep.MaxSpeed/Hydro.MaxSpeed>Deep.MaxSpeed/Ordinary.MaxSpeed);
    TestEqual(TEXT("Dry restores profile"),ApplyWaterSurface(Ordinary,TEXT("V01"),0).MaxSpeed,Ordinary.MaxSpeed);
    return true;
}
#endif
