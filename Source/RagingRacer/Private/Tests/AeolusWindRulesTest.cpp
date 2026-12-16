#include "AeolusWindRules.h"
#include "ArcadeDriveState.h"
#include "DefinedWorldCatalog.h"
#include "WorldDriveTuning.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAeolusWindRulesTest,"RagingRacer.Drive.AeolusWind",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FAeolusWindRulesTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FGreyboxCourse Course;
    if (!FGreyboxCourse::Resolve(TEXT("P06"),Course)) return false;
    const auto Zones=Course.WindZones();
    if (Zones.Num()!=2) return false;
    const FVector P=Zones[0].GetCenter();
    const auto W=WindAcceleration(Course,P,0,1);
    TestTrue(TEXT("Side gust"),W.Y>0 && W.X==0 && W.Z==0);
    TestTrue(TEXT("Gust changes"),WindAcceleration(Course,P,0.5,1).Y>W.Y);
    TestTrue(TEXT("Gale quarter exposure"),WindAcceleration(Course,P,0,0.25).Equals(W*0.25));
    TestTrue(TEXT("No wind on grid"),WindAcceleration(Course,FVector(1600,0,120),0,1).IsNearlyZero());
    TestTrue(TEXT("No wind on other world"),WindAcceleration({},P,0,1).IsNearlyZero());
    FArcadeDriveState A,B;
    FArcadeDriveTuning T;
    for (int32 I=0; I<100; ++I)
    {
        A.Step({1,0,0},T,0.01,W);
        B.Step({1,0,0},T,0.01,W*0.25);
    }
    TestTrue(TEXT("Wind causes lateral drift"),A.GetVelocity().Y>B.GetVelocity().Y && B.GetVelocity().Y>0);
    TestTrue(TEXT("No vertical movement"),A.GetVelocity().Z==0);
    const auto D=MakeAeolusPrototype();
    const auto DefinedZones=DefinedWorldZones(TEXT("P06"));
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Aeolus road"),BuildTrackRoadPlan(D,Road)))return false;
    TestTrue(TEXT("Wind zone intervals valid"),ValidateDefinedZones(D,DefinedZones));
    TestFalse(TEXT("Reject invalid direction"),ValidateDefinedZones(D,{{EDefinedZoneKind::Wind,4000,5000,0}}));
    TestEqual(TEXT("Four wind zones"),DefinedZones.Num(),4);
    FWorldDriveProfile Ordinary,Gale;
    if(!ResolveWorldDrive(TEXT("P06"),TEXT("V01"),Ordinary)||!ResolveWorldDrive(TEXT("P06"),TEXT("V06"),Gale))return false;
    for(const auto& Zone:DefinedZones)
    {
        FVector Point,Forward;double Width;
        if(!D.Sample((Zone.Start+Zone.End)*.5,Point,Forward,Width))return false;
        const auto Gust=DefinedWindAcceleration(D,Road,DefinedZones,Point,0,Ordinary.WindExposure);
        const auto Later=DefinedWindAcceleration(D,Road,DefinedZones,Point,.5,Ordinary.WindExposure);
        const auto Native=DefinedWindAcceleration(D,Road,DefinedZones,Point,0,Gale.WindExposure);
        TestTrue(TEXT("Wind is planar and transverse"),!Gust.IsNearlyZero() && Gust.Z==0 && FMath::Abs(FVector::DotProduct(Gust,Forward))<1.e-6);
        TestTrue(TEXT("Wind side"),FVector::DotProduct(Gust,FVector::CrossProduct(FVector::UpVector,Forward))*Zone.WindSide>0);
        TestTrue(TEXT("Defined gust changes"),Later.Size2D()>Gust.Size2D());
        TestTrue(TEXT("Gale wind resistance"),Native.Equals(Gust*.25,1.e-6));
        TestTrue(TEXT("Invalid time no force"),DefinedWindAcceleration(D,Road,DefinedZones,Point,-1,1).IsNearlyZero());
        TArray<FVector> V;TArray<int32> I;
        TestTrue(TEXT("Wind overlay"),BuildDefinedZoneOverlay(D,Road,Zone,V,I));
        for(const auto& Vertex:V)TestTrue(TEXT("Wind overlay clearance"),IsInsideRoad(Road,Vertex,50));
    }
    TestTrue(TEXT("No wind on defined grid"),DefinedWindAcceleration(D,Road,DefinedZones,FVector(1600,0,120),0,1).IsNearlyZero());
    TestTrue(TEXT("No wind off road"),DefinedWindAcceleration(D,Road,DefinedZones,FVector(500000,500000,120),0,1).IsNearlyZero());
    return true;
}
#endif
