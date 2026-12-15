#include "CareerRaceSession.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerRaceSessionTest, "RagingRacer.Career.Session", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerRaceSessionTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Career;
    const auto Player = FGuid::NewGuid(), Enemy = FGuid::NewGuid(), Pickup = FGuid::NewGuid();
    FCareerRaceSession Session;
    TestFalse(TEXT("Locked world"), Session.Begin(Career, TEXT("P02"), TEXT("V01"), Player));
    TestFalse(TEXT("Unowned chassis"), Session.Begin(Career, TEXT("P01"), TEXT("V02"), Player));
    TestTrue(TEXT("Valid start"), Session.Begin(Career, TEXT("P01"), TEXT("V01"), Player));
    const auto Race = Session.GetRaceId();
    TestTrue(TEXT("Race ID assigned"), Race.IsValid());
    TestEqual(TEXT("World bound"), Session.GetWorld(), FString(TEXT("P01")));
    TestEqual(TEXT("Vehicle bound"), Session.GetVehicle(), FString(TEXT("V01")));
    TestFalse(TEXT("Cross-race pickup"), Session.RecordValuePickup(FGuid::NewGuid(), Player, Pickup, 15));
    TestTrue(TEXT("Confirmed destruction"), Session.RecordDestruction(Race, Player, Enemy, 1, 20));
    TestFalse(TEXT("Duplicate destruction"), Session.RecordDestruction(Race, Player, Enemy, 1, 20));
    TestTrue(TEXT("Pickup"), Session.RecordValuePickup(Race, Player, Pickup, 15));
    TestEqual(TEXT("No premature career credits"), Career.GetCredits(), int64(0));
    TestFalse(TEXT("Wrong finish ID"), Session.Finish(Career, FGuid::NewGuid(), 1));
    TestFalse(TEXT("Invalid rank"), Session.Finish(Career, Race, 0));
    FCareerProgress OtherProfile;
    TestTrue(TEXT("Unique profile"), OtherProfile.GetProfileId() != Career.GetProfileId());
    TestFalse(TEXT("Wrong profile cannot settle"), Session.Finish(OtherProfile, Race, 3));
    TestEqual(TEXT("Other profile unchanged"), OtherProfile.GetCredits(), int64(0));
    const FGuid OriginalProfile = Career.GetProfileId();
    TestTrue(TEXT("Finish"), Session.Finish(Career, Race, 3));
    TestTrue(TEXT("Profile survives copy settlement"), Career.GetProfileId() == OriginalProfile);
    TestEqual(TEXT("Credits"), Career.GetCredits(), int64(35));
    TestEqual(TEXT("Third place"), Career.GetPoints(TEXT("P01")), int64(8));
    TestFalse(TEXT("Double finish"), Session.Finish(Career, Race, 1));
    TestFalse(TEXT("No reuse"), Session.Begin(Career, TEXT("P01"), TEXT("V01"), Player));
    FCareerRaceSession Aborted;
    TestTrue(TEXT("New session"), Aborted.Begin(Career, TEXT("P01"), TEXT("V01"), Player));
    TestTrue(TEXT("Unique ID"), Aborted.GetRaceId() != Race);
    Aborted.RecordValuePickup(Aborted.GetRaceId(), Player, Pickup, 15);
    Aborted.Abort();
    TestFalse(TEXT("Abort cannot settle"), Aborted.Finish(Career, Aborted.GetRaceId(), 1));
    TestEqual(TEXT("Abort unchanged"), Career.GetCredits(), int64(35));
    return true;
}
#endif
