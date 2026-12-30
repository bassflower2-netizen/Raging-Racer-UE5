#include "MinimapProjection.h"
#include "DefinedWorldCatalog.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMinimapProjectionTest,"RagingRacer.UI.MinimapProjection",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FMinimapProjectionTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FMinimapProjection Map;
    FVector2D P;
    TestFalse(TEXT("Reject empty track"),FMinimapProjection::Build({},FVector2D(100,100),FVector2D(180,120),Map));
    TestFalse(TEXT("Reject projection before initialization"),Map.Project(FVector::ZeroVector,P));
    const TArray<FVector> Rectangle={FVector(0,0,0),FVector(2000,0,0),FVector(2000,1000,0),FVector(0,1000,0)};
    if(!TestTrue(TEXT("Valid rectangle"),FMinimapProjection::Build(Rectangle,FVector2D(100,100),FVector2D(180,120),Map)))return false;
    TestTrue(TEXT("Uniform scale"),FMath::IsNearlyEqual(Map.Scale,.06));
    TestTrue(TEXT("World center maps to panel center"),Map.Project(FVector(1000,500,0),P)&&P.Equals(FVector2D(100,100),.01));
    TestTrue(TEXT("Positive X points up"),Map.Project(FVector(2000,500,0),P)&&P.Equals(FVector2D(100,40),.01));
    TestTrue(TEXT("Positive Y points right"),Map.Project(FVector(1000,1000,0),P)&&P.Equals(FVector2D(130,100),.01));
    TestFalse(TEXT("Out-of-panel position rejected"),Map.Project(FVector(100000,100000,0),P));
    bool bClamped=false;
    TestTrue(TEXT("Off-map player bearing retained"),Map.ProjectPlayerMarker(FVector(100000,500,0),7.,P,bClamped)&&bClamped);
    TestTrue(TEXT("North marker inset"),P.Equals(FVector2D(100,47),.01));
    TestTrue(TEXT("East marker inset"),Map.ProjectPlayerMarker(FVector(1000,100000,0),7.,P,bClamped)&&bClamped&&P.Equals(FVector2D(183,100),.01));
    TestTrue(TEXT("South marker inset"),Map.ProjectPlayerMarker(FVector(-100000,500,0),7.,P,bClamped)&&bClamped&&P.Equals(FVector2D(100,153),.01));
    TestTrue(TEXT("West marker inset"),Map.ProjectPlayerMarker(FVector(1000,-100000,0),7.,P,bClamped)&&bClamped&&P.Equals(FVector2D(17,100),.01));
    TestTrue(TEXT("Re-entry restores exact position"),Map.ProjectPlayerMarker(FVector(1000,500,0),7.,P,bClamped)&&!bClamped&&P.Equals(FVector2D(100,100),.01));
    TestFalse(TEXT("Reject invalid inset"),Map.ProjectPlayerMarker(FVector(1000,500,0),60.,P,bClamped));
    TestTrue(TEXT("Invalid input preserves marker"),!bClamped&&P.Equals(FVector2D(100,100),.01));
    TestFalse(TEXT("Invalid size rejected"),FMinimapProjection::Build(Rectangle,FVector2D(100,100),FVector2D(0,120),Map));
    TestTrue(TEXT("Failed setup preserves prior projection"),FMath::IsNearlyEqual(Map.Scale,.06));
    for(const TCHAR* World:{TEXT("P01"),TEXT("P02"),TEXT("P03")})
    {
        FTrackDefinition D;
        FTrackRoadPlan Road;
        if(!TestTrue(TEXT("Defined world"),ResolveDefinedWorld(World,D)))return false;
        if(!TestTrue(TEXT("Road plan"),BuildTrackRoadPlan(D,Road)))return false;
        TArray<FVector> Extents=D.GetNodes();
        Extents.Append(Road.LeftEdge);Extents.Append(Road.RightEdge);
        if(!TestTrue(TEXT("Map fits road"),FMinimapProjection::Build(Extents,FVector2D(124,125),FVector2D(210,176),Map)))return false;
        for(const auto& V:Extents)TestTrue(TEXT("Every road vertex fits"),Map.Project(V,P));
        for(const auto& Gate:D.Gates())TestTrue(TEXT("Every gate fits"),Map.Project(Gate.Center,P));
    }
    return true;
}
#endif
