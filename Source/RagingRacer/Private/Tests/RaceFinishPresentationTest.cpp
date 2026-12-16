#include "RaceHUDPresentation.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceFinishPresentationTest,"RagingRacer.Race.FinishPresentation",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRaceFinishPresentationTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Player=FGuid::NewGuid(),Rival=FGuid::NewGuid(),Key=FGuid::NewGuid();
    FRaceDirectorState Race;
    FRaceHUDFinishCue Cue;
    if(!TestTrue(TEXT("Begin"),Race.Begin({Player,Rival},Player,2,1,0.)))return false;
    TestTrue(TEXT("Running hidden"),Cue.Sample(Key,Race,Race.Find(Player),1.).Kind==EFinishPresentation::None);
    Race.Cross(Rival,0,true,true);Race.Advance(1.);
    Race.Cross(Rival,1,true,true);Race.Advance(1.);Race.Cross(Rival,0,true,true);
    Race.Cross(Player,0,true,true);Race.Advance(1.);
    Race.Cross(Player,1,true,true);Race.Advance(1.);Race.Cross(Player,0,true,true);
    const auto Initial=Cue.Sample(Key,Race,Race.Find(Player),5.);
    TestTrue(TEXT("Second place"),Initial.Kind==EFinishPresentation::Second);
    TestEqual(TEXT("Reveal starts at zero"),Initial.Reveal,0.);
    const auto Mid=Cue.Sample(Key,Race,Race.Find(Player),5.3);
    TestTrue(TEXT("Reveal advances despite frozen race"),Mid.Reveal>0&&Mid.Reveal<1);
    TestEqual(TEXT("Reveal completes"),Cue.Sample(Key,Race,Race.Find(Player),7.).Reveal,1.);
    TestEqual(TEXT("New key restarts reveal"),Cue.Sample(FGuid::NewGuid(),Race,Race.Find(Player),7.).Reveal,0.);
    TestEqual(TEXT("Race clock remains frozen"),Race.GetElapsed(),4.);
    return true;
}
#endif
