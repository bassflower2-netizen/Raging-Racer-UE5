#include "MyceliaRules.h"
#include "GreyboxCourse.h"
#include "DefinedWorldCatalog.h"
#include "DefinedRootObstacles.h"
#include "DefinedPickupLayout.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMyceliaRulesTest,"RagingRacer.World.Mycelia",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FMyceliaRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P09"),Course)) return false;
    const auto Zones=Course.OrganicZones();
    if (Zones.Num()!=2) return false;
    TestEqual(TEXT("Organic floor"),Course.OrganicZoneAt(Zones[0].GetCenter()),1);
    TestEqual(TEXT("Spore cloud"),Course.OrganicZoneAt(Zones[1].GetCenter()),2);
    TestEqual(TEXT("Grid clear"),Course.OrganicZoneAt(FVector(1600,0,120)),0);
    FWorldDriveProfile Normal,Spore;
    ResolveWorldDrive(TEXT("P09"),TEXT("V01"),Normal);
    ResolveWorldDrive(TEXT("P09"),TEXT("V09"),Spore);
    TestTrue(TEXT("Specialist grip"),ApplyOrganicSurface(Spore,1).Grip>ApplyOrganicSurface(Normal,1).Grip);
    TestEqual(TEXT("No floor effect outside zone"),ApplyOrganicSurface(Normal,0).Grip,Normal.Grip);
    FSporeStatus A,B;
    A.Apply(1.5,1); B.Apply(1.5,.2);
    TestTrue(TEXT("Resistance"),B.GripMultiplier()>A.GripMultiplier());
    A.Apply(1.5,1);
    TestEqual(TEXT("No stacking"),A.GripMultiplier(),0.65);
    A.Advance(1.6);
    TestEqual(TEXT("Recovery"),A.GripMultiplier(),1.0);
    B.Clear();
    TestFalse(TEXT("Purge"),B.IsActive());
    const auto D=MakeMyceliaPrototype();
    const auto DefinedZones=DefinedWorldZones(TEXT("P09"));
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Mycelia road"),BuildTrackRoadPlan(D,Road)))return false;
    TestTrue(TEXT("Valid organic zones"),ValidateDefinedZones(D,DefinedZones));
    TestEqual(TEXT("Four organic zones"),DefinedZones.Num(),4);
    for(const auto& Zone:DefinedZones)
    {
        FVector Point,Forward;double Width;
        if(!D.Sample((Zone.Start+Zone.End)*.5,Point,Forward,Width))return false;
        TestEqual(TEXT("Defined organic zone"),DefinedOrganicZoneAt(D,Road,DefinedZones,Point),
            Zone.Kind==EDefinedZoneKind::OrganicFloor?1:2);
        TestEqual(TEXT("Above zone"),DefinedOrganicZoneAt(D,Road,DefinedZones,FVector(Point.X,Point.Y,500)),0);
        TArray<FVector> V;TArray<int32> I;
        TestTrue(TEXT("Organic overlay"),BuildDefinedZoneOverlay(D,Road,Zone,V,I));
        for(const auto& Vertex:V)TestTrue(TEXT("Overlay clearance"),IsInsideRoad(Road,Vertex,50));
    }
    TArray<FDefinedRootObstacle> Roots;
    if(!TestTrue(TEXT("Root obstacle plan"),BuildDefinedRootObstacles(D,Road,DefinedZones,Roots)))return false;
    TestEqual(TEXT("Two roots"),Roots.Num(),2);
    for(const auto& Root:Roots)TestFalse(TEXT("Blocked pickup location"),ClearsDefinedRoots(Roots,Root.Center));
    for(int32 Seed=0;Seed<64;++Seed)
    {
        const auto Slots=MakeDefinedPickupLayout(D,Seed,DefinedZones);
        TestEqual(TEXT("Twelve pickups"),Slots.Num(),12);
        for(const auto& Slot:Slots)TestTrue(TEXT("Pickup clear of roots"),ClearsDefinedRoots(Roots,Slot.Position));
    }
    return true;
}
#endif
