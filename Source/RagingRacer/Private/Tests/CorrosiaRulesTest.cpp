#include "CorrosiaRules.h"
#include "VehicleDamageRules.h"
#include "DefinedWorldCatalog.h"
#include "WorldDriveTuning.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCorrosiaRulesTest,"RagingRacer.World.Corrosion",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCorrosiaRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P07"),Course)) return false;
    const auto Zones=Course.CorrosionZones();
    if (Zones.Num()!=2) return false;
    const FVector Pool=Zones[0].GetCenter(), Mist=Zones[1].GetCenter();
    TestEqual(TEXT("Pool rate"),CorrosionRate(Course,Pool,1),16.0);
    TestEqual(TEXT("Mist rate"),CorrosionRate(Course,Mist,1),6.0);
    TestEqual(TEXT("Dry start"),CorrosionRate(Course,FVector(1600,0,120),1),0.0);
    TestEqual(TEXT("Lift above pool"),CorrosionRate(Course,FVector(Pool.X,Pool.Y,320),1),0.0);
    TestEqual(TEXT("Other world"),CorrosionRate({},Pool,1),0.0);
    TestEqual(TEXT("Invalid delta"),CorrosionDamage(Course,Pool,1,0.1),0.0);
    const double Damage=CorrosionDamage(Course,Pool,1,0.01);
    TestTrue(TEXT("Acid passive resistance"),FMath::IsNearlyEqual(CorrosionDamage(Course,Pool,0.2,0.01),Damage*0.2));
    FVehicleEffectState State;
    State.Initialize(TEXT("V07"));
    State.Start(EActionSlot::Defense,{});
    TestEqual(TEXT("Active armor halves corrosion"),ResolveVehicleDamage(State,{Damage,EDamageKind::Corrosion}),Damage*0.5);
    const auto D=MakeCorrosiaPrototype();
    const auto DefinedZones=DefinedWorldZones(TEXT("P07"));
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Corrosia road"),BuildTrackRoadPlan(D,Road)))return false;
    TestTrue(TEXT("Valid corrosion intervals"),ValidateDefinedZones(D,DefinedZones));
    TestEqual(TEXT("Four corrosion zones"),DefinedZones.Num(),4);
    FWorldDriveProfile Ordinary,AcidRunner;
    if(!ResolveWorldDrive(TEXT("P07"),TEXT("V01"),Ordinary)||!ResolveWorldDrive(TEXT("P07"),TEXT("V07"),AcidRunner))return false;
    for(const auto& Zone:DefinedZones)
    {
        FVector Point,Forward;double Width;
        if(!D.Sample((Zone.Start+Zone.End)*.5,Point,Forward,Width))return false;
        const bool bPool=Zone.Kind==EDefinedZoneKind::Corrosion;
        const double Rate=bPool?16.0:6.0;
        TestEqual(TEXT("Defined rate"),DefinedCorrosionRate(D,Road,DefinedZones,Point,Ordinary.CorrosionExposure),Rate);
        TestTrue(TEXT("Acid-Runner passive resistance"),FMath::IsNearlyEqual(
            DefinedCorrosionRate(D,Road,DefinedZones,Point,AcidRunner.CorrosionExposure),Rate*.2));
        TestTrue(TEXT("Defined active armor"),FMath::IsNearlyEqual(
            ResolveVehicleDamage(State,{DefinedCorrosionDamage(D,Road,DefinedZones,Point,1,.01),EDamageKind::Corrosion}),Rate*.005));
        TestEqual(TEXT("Defined height limit"),DefinedCorrosionRate(D,Road,DefinedZones,FVector(Point.X,Point.Y,500),1),0.0);
        TestEqual(TEXT("Lift above pool but not mist"),DefinedCorrosionRate(D,Road,DefinedZones,FVector(Point.X,Point.Y,320),1),bPool?0.0:6.0);
        TestEqual(TEXT("Invalid delta"),DefinedCorrosionDamage(D,Road,DefinedZones,Point,1,.1),0.0);
        TArray<FVector> V;TArray<int32> I;
        TestTrue(TEXT("Corrosion overlay"),BuildDefinedZoneOverlay(D,Road,Zone,V,I));
        for(const auto& Vertex:V)TestTrue(TEXT("Overlay clearance"),IsInsideRoad(Road,Vertex,50));
    }
    TestEqual(TEXT("Dry grid"),DefinedCorrosionRate(D,Road,DefinedZones,FVector(1600,0,120),1),0.0);
    TestEqual(TEXT("Offroad"),DefinedCorrosionRate(D,Road,DefinedZones,FVector(500000,500000,120),1),0.0);
    return true;
}
#endif
