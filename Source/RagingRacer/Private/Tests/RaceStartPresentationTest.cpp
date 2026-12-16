#include "RaceHUDPresentation.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceStartPresentationTest,"RagingRacer.Race.StartPresentation",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRaceStartPresentationTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Player=FGuid::NewGuid();
    FRaceDirectorState Race;
    TestFalse(TEXT("Idle hidden"),ReadStartLights(Race).Visible);
    if(!TestTrue(TEXT("Begin"),Race.Begin({Player},Player,2,3,3.)))return false;
    TestEqual(TEXT("Three seconds: first lamp"),ReadStartLights(Race).Lit,1);
    Race.Advance(1.);
    TestEqual(TEXT("Two seconds: second lamp"),ReadStartLights(Race).Lit,2);
    Race.Advance(1.);
    TestEqual(TEXT("One second: third lamp"),ReadStartLights(Race).Lit,3);
    TestFalse(TEXT("No premature green"),ReadStartLights(Race).Green);
    Race.Advance(1.);
    TestTrue(TEXT("Green on authoritative start"),ReadStartLights(Race).Green);
    Race.Advance(1.25);
    TestFalse(TEXT("Cue expires"),ReadStartLights(Race).Visible);
    Race.Abort();
    TestFalse(TEXT("Abort hidden"),ReadStartLights(Race).Visible);
    return true;
}
#endif
