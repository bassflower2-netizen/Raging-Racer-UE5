#include "DriverSelection.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDriverSelectionTest,"RagingRacer.Driver.Selection",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDriverSelectionTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FDriverSelection S;
    S.Initialize(TEXT("D12"));
    TestFalse(TEXT("Held confirm blocked"),S.Update(false,false,true));
    TestFalse(TEXT("Release arms menu"),S.Update(false,false,false));
    TestFalse(TEXT("Next does not start"),S.Update(false,true,false));
    TestEqual(TEXT("Wrap to first"),FString(S.GetProfile().Id),FString(TEXT("D01")));
    S.Update(false,true,false);
    TestEqual(TEXT("D01 display"),FString(S.GetDisplay().Name),FString(TEXT("Pippo „Sandfuchs“ Vance")));
    const TCHAR* Portrait=DriverPortraitPath(S.GetProfile().Id);
    if(TestNotNull(TEXT("D01 portrait mapped"),Portrait))
        TestTrue(TEXT("D01 portrait available"),IFileManager::Get().FileExists(*(FPaths::ProjectContentDir()/Portrait)));
    TestEqual(TEXT("Hold does not repeat"),S.GetIndex(),0);
    S.Update(false,false,false);
    S.Update(true,false,false);
    TestNull(TEXT("No D01 portrait after switching away"),DriverPortraitPath(S.GetProfile().Id));
    TestEqual(TEXT("Previous wraps"),S.GetIndex(),11);
    S.Update(false,false,false);
    TestFalse(TEXT("Navigation plus confirm blocked"),S.Update(false,true,true));
    S.Update(false,false,false);
    TestTrue(TEXT("Explicit confirmation"),S.Update(false,false,true));
    TestFalse(TEXT("Held confirmation not repeated"),S.Update(false,false,true));
    return true;
}
#endif
