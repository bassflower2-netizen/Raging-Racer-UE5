#include "PrototypeWorldLighting.h"
#include "DefinedWorldCatalog.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStartZoneLightingTest,"RagingRacer.Track.StartZoneLighting",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FStartZoneLightingTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    for(int32 I=1;I<=12;++I)
    {
        FTrackDefinition D;
        if(!TestTrue(TEXT("Track"),ResolveDefinedWorld(FString::Printf(TEXT("P%02d"),I),D)))return false;
        FTrackRoadPlan Road;
        if(!TestTrue(TEXT("Road"),BuildTrackRoadPlan(D,Road)))return false;
        TArray<FWorldFillPlacement> Plan;
        if(!TestTrue(TEXT("Two lights"),BuildStartZoneLightPlan(D,Plan)&&Plan.Num()==2))return false;
        for(const auto& L:Plan)TestTrue(TEXT("Placement and radius"),IsInsideRoad(Road,L.Center,0)&&L.Radius>=850&&L.Radius<=2400);
    }
    FRaceDirectorState Race;
    const auto Id=FGuid::NewGuid();
    TestTrue(TEXT("Idle off"),ReadStartZoneLight(Race).State==EStartZoneLight::Off);
    TestTrue(TEXT("Begin"),Race.Begin({Id},Id,2,1,3.));
    TestTrue(TEXT("Red countdown"),ReadStartZoneLight(Race).State==EStartZoneLight::Red);
    Race.Advance(3.);
    TestTrue(TEXT("Green start"),ReadStartZoneLight(Race).State==EStartZoneLight::Green);
    Race.Advance(1.25);
    TestTrue(TEXT("Neutral running"),ReadStartZoneLight(Race).State==EStartZoneLight::Neutral);
    Race.Abort();
    TestTrue(TEXT("Abort off"),ReadStartZoneLight(Race).Intensity==0.);
    return true;
}
#endif
