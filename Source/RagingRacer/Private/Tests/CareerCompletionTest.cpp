#include "CareerProgress.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerCompletionTest,"RagingRacer.Career.Completion",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerCompletionTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Career;
    for(int32 Slot=1; Slot<12; ++Slot)
    {
        const FString World=FString::Printf(TEXT("P%02d"),Slot);
        for(int32 I=0; I<5; ++I)
            if(!TestTrue(TEXT("Prior world settlement"),Career.Settle(FGuid::NewGuid(),World,{0,10}))) return false;
    }
    TestTrue(TEXT("Final world unlocked"),Career.IsUnlocked(TEXT("P12")));
    TestFalse(TEXT("Unlock is not completion"),Career.IsCareerComplete());
    for(int32 I=0; I<5; ++I) Career.Settle(FGuid::NewGuid(),TEXT("P12"),{0,9});
    TestEqual(TEXT("45 final points"),Career.GetPoints(TEXT("P12")),int64(45));
    TestFalse(TEXT("45 insufficient"),Career.IsCareerComplete());
    Career.Settle(FGuid::NewGuid(),TEXT("P12"),{0,0});
    TestFalse(TEXT("Fourth cannot qualify"),Career.IsCareerComplete());
    const FGuid Final=FGuid::NewGuid();
    TestTrue(TEXT("Third qualifies"),Career.Settle(Final,TEXT("P12"),{0,8}));
    TestTrue(TEXT("Champion"),Career.IsCareerComplete());
    TestEqual(TEXT("Final points"),Career.GetPoints(TEXT("P12")),int64(53));
    TestFalse(TEXT("Duplicate final denied"),Career.Settle(Final,TEXT("P12"),{0,8}));
    TestEqual(TEXT("No placement credits"),Career.GetCredits(),int64(0));
    FCareerProgress Restored;
    TestTrue(TEXT("Restore champion"),Restored.ImportSnapshot(Career.ExportSnapshot()));
    TestTrue(TEXT("Champion persists"),Restored.IsCareerComplete());
    TestFalse(TEXT("No phantom P13"),Restored.IsUnlocked(TEXT("P13")));
    return true;
}
#endif
