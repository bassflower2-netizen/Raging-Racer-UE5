#include "RubiconRules.h"
#include "PrototypeCombatGeometry.h"
#include "GaleCombatRules.h"
#include "GreyboxCourse.h"
#include "DefinedWorldCatalog.h"
#include "DefinedTrackObstacles.h"
#include "DefinedPickupLayout.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRubiconRulesTest,"RagingRacer.Drive.Rubicon",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRubiconRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P10"),Course)) return false;
    TestFalse(TEXT("Grid clear"),Course.IsGravel(FVector(1600,0,120)));
    for (const auto& Zone:Course.GravelZones()) TestTrue(TEXT("Gravel"),Course.IsGravel(Zone.GetCenter()));
    FWorldDriveProfile Standard,Titan;
    ResolveWorldDrive(TEXT("P10"),TEXT("V01"),Standard);
    ResolveWorldDrive(TEXT("P10"),TEXT("V10"),Titan);
    TestTrue(TEXT("Canyon specialist"),ApplyGravelSurface(Titan,true).Grip>ApplyGravelSurface(Standard,true).Grip);
    TestEqual(TEXT("Neutral outside gravel"),ApplyGravelSurface(Standard,false).Grip,Standard.Grip);
    FArcadeJump Jump;
    TestTrue(TEXT("Jump start"),Jump.Start());
    TestFalse(TEXT("No double jump"),Jump.Start());
    double Landing=0,Peak=0,Total=0;
    for (int32 I=0; I<200 && Jump.IsAirborne(); ++I)
    {
        Total+=Jump.Advance(.01,Landing);
        Peak=FMath::Max(Peak,Jump.GetHeight());
    }
    TestTrue(TEXT("Bounded peak"),Peak>100 && Peak<=250);
    TestFalse(TEXT("Landed"),Jump.IsAirborne());
    TestTrue(TEXT("Deck restored"),FMath::IsNearlyZero(Total));
    TestTrue(TEXT("Landing damage"),LandingDamage(Landing,1)>0);
    TestTrue(TEXT("Suspension protection"),LandingDamage(Landing,.2)<LandingDamage(Landing,1));
    Jump.RestoreAtHeight(180);
    TestTrue(TEXT("Elevated respawn resumes flight"),Jump.IsAirborne());
    TestEqual(TEXT("Restored height"),Jump.GetHeight(),180.0);
    for (int32 I=0; I<200 && Jump.IsAirborne(); ++I) Jump.Advance(.01,Landing);
    TestFalse(TEXT("Respawn descends to deck"),Jump.IsAirborne());
    Jump.RestoreAtHeight(0);
    TestFalse(TEXT("Ground respawn not airborne"),Jump.IsAirborne());
    // Stationary emergency return: a trap can arm during vertical descent.
    Jump.RestoreAtHeight(250.);
    FRivalJumpPlan ReturnPlan;
    if(!TestTrue(TEXT("Stationary RCS plan"),PlanRivalRCSReturn(Jump,0.,.16,ReturnPlan)))return false;
    const FVector ReturnStart(0.,0.,GaleDeckZ+250.);
    const auto ClearWithAge=[&](double Age)
    {
        return ClearRivalRCSRoute(ReturnStart,FVector::ZeroVector,GaleDeckZ,ReturnPlan,
            [&](const FVector& A,const FVector& B,double Delay,double Duration)
            {return !FHazardRouteLeg(A,B,Delay,Duration).BlockedBy(FVector(0.,0.,GaleDeckZ),170.,Age);});
    };
    TestFalse(TEXT("Trap arms during return"),ClearWithAge(0.));
    TestFalse(TEXT("Armed trap blocks return"),ClearWithAge(1.));
    TestTrue(TEXT("Expired before contact"),ClearWithAge(11.95));
    TestTrue(TEXT("Prediction preserves airborne state"),Jump.IsAirborne()&&Jump.GetHeight()==250.);
    const auto D=MakeRubiconPrototype();
    const auto DefinedZones=DefinedWorldZones(TEXT("P10"));
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Rubicon road"),BuildTrackRoadPlan(D,Road)))return false;
    TestTrue(TEXT("Valid gravel zones"),ValidateDefinedZones(D,DefinedZones));
    TestEqual(TEXT("Three gravel zones"),DefinedZones.Num(),3);
    for(const auto& Zone:DefinedZones)
    {
        FVector Point,Forward;double Width;
        if(!D.Sample((Zone.Start+Zone.End)*.5,Point,Forward,Width))return false;
        TestTrue(TEXT("Defined gravel"),IsDefinedGravel(D,Road,DefinedZones,Point));
        TestFalse(TEXT("Airborne above gravel"),IsDefinedGravel(D,Road,DefinedZones,FVector(Point.X,Point.Y,320)));
        TArray<FVector> V;TArray<int32> I;
        TestTrue(TEXT("Gravel overlay"),BuildDefinedZoneOverlay(D,Road,Zone,V,I));
        for(const auto& Vertex:V)TestTrue(TEXT("Overlay clearance"),IsInsideRoad(Road,Vertex,50));
    }
    TestFalse(TEXT("Clear grid"),IsDefinedGravel(D,Road,DefinedZones,FVector(1600,0,120)));
    TArray<FDefinedTrackObstacle> Obstacles;
    if(!TestTrue(TEXT("Rock obstacle plan"),BuildDefinedTrackObstacles(D,Road,DefinedZones,Obstacles)))return false;
    TestEqual(TEXT("Three rocks"),Obstacles.Num(),3);
    for(const auto& Rock:Obstacles)
    {
        TestTrue(TEXT("Rock type"),Rock.Kind==EDefinedObstacleKind::CanyonRock);
        TestFalse(TEXT("Blocked pickup location"),ClearsDefinedObstacles(Obstacles,Rock.Center));
    }
    for(int32 Seed=0;Seed<64;++Seed)
    {
        const auto Slots=MakeDefinedPickupLayout(D,Seed,DefinedZones);
        TestEqual(TEXT("Twelve pickups"),Slots.Num(),12);
        for(const auto& Slot:Slots)TestTrue(TEXT("Pickup clear of rocks"),ClearsDefinedObstacles(Obstacles,Slot.Position));
    }
    return true;
}
#endif
