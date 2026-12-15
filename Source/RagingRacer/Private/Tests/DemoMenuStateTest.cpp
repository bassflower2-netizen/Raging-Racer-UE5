#include "DemoMenuState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDemoMenuStateTest,"RagingRacer.UI.DemoMenuState",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDemoMenuStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FDemoMenuState M;
    const auto Release=[&](){M.Update(false,false,false,false);};
    M.Open();
    TestTrue(TEXT("Held start ignored"),M.Update(false,false,true,false)==EDemoMenuCommand::None);
    Release();
    TestTrue(TEXT("Start"),M.Update(false,false,true,false)==EDemoMenuCommand::StartRace);
    M.Open();Release();
    M.Update(true,false,false,false);
    TestEqual(TEXT("Wrap up to quit"),M.Selected,3);
    Release();
    TestTrue(TEXT("Quit"),M.Update(false,false,true,false)==EDemoMenuCommand::Quit);
    Release();M.Update(false,true,false,false);
    TestEqual(TEXT("Wrap down to start"),M.Selected,0);
    Release();M.Update(false,true,false,false);
    M.Update(false,true,false,false);
    TestEqual(TEXT("Held navigation moves once"),M.Selected,1);
    Release();M.Update(false,false,true,false);
    TestTrue(TEXT("Controls page"),M.Page==EDemoMenuPage::Controls);
    M.Update(false,false,true,false);
    TestTrue(TEXT("Held confirm stays on controls"),M.Page==EDemoMenuPage::Controls);
    Release();M.Update(false,false,false,true);
    TestTrue(TEXT("Back to main"),M.Page==EDemoMenuPage::Main);
    TestEqual(TEXT("Controls selection restored"),M.Selected,1);
    Release();M.Update(false,true,false,false);
    Release();M.Update(false,false,true,false);
    TestTrue(TEXT("Settings page"),M.Page==EDemoMenuPage::Settings);
    Release();M.Update(false,false,true,false);
    TestFalse(TEXT("Mute"),M.bAudio);
    M.Update(false,false,true,false);
    TestFalse(TEXT("Held confirm does not unmute"),M.bAudio);
    M.Open();
    TestFalse(TEXT("Mute preserved on menu return"),M.bAudio);
    Release();
    TestTrue(TEXT("Conflicting input rejected"),M.Update(true,true,false,false)==EDemoMenuCommand::None);
    TestEqual(TEXT("Selection unchanged"),M.Selected,0);
    return true;
}
#endif
