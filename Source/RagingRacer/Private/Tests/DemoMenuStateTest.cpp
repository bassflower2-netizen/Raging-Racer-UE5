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
    M.Open(true);
    TestTrue(TEXT("Pause context"),M.bPause);
    TestTrue(TEXT("Opening button ignored"),M.Update(false,false,false,true)==EDemoMenuCommand::None);
    Release();
    TestTrue(TEXT("Resume by back"),M.Update(false,false,false,true)==EDemoMenuCommand::Resume);
    M.Open(true);Release();
    TestTrue(TEXT("Resume by confirm"),M.Update(false,false,true,false)==EDemoMenuCommand::Resume);
    M.Open(true);Release();M.Update(false,true,false,false);
    Release();
    TestTrue(TEXT("Restart command"),M.Update(false,false,true,false)==EDemoMenuCommand::Restart);
    M.Open(true);Release();M.Update(false,true,false,false);
    Release();M.Update(false,true,false,false);
    Release();M.Update(false,false,true,false);
    TestTrue(TEXT("Paused settings page"),M.Page==EDemoMenuPage::Settings && M.bPause);
    Release();M.Update(false,false,true,false);
    TestTrue(TEXT("Audio toggled in pause"),M.bAudio);
    Release();M.Update(false,false,false,true);
    TestTrue(TEXT("Back to pause menu"),M.Page==EDemoMenuPage::Main && M.bPause);
    Release();M.Update(false,true,false,false);
    Release();
    TestTrue(TEXT("Return to main command"),M.Update(false,false,true,false)==EDemoMenuCommand::MainMenu);
    M.Open();
    TestFalse(TEXT("New main menu not paused"),M.bPause);
    FDemoMenuState Settings;
    Settings.bAudio=false;Settings.Volume=40;Settings.bHeading=true;Settings.Resolution=2;Settings.bBorderless=true;
    FDemoMenuState Restored;
    TestTrue(TEXT("Settings round trip"),Restored.DecodeSettings(Settings.EncodeSettings()));
    TestEqual(TEXT("All values retained"),Restored.EncodeSettings(),Settings.EncodeSettings());
    TestFalse(TEXT("Unknown settings version"),Restored.DecodeSettings(TEXT("2,0,40,1,2,1")));
    TestFalse(TEXT("Invalid volume rejected"),Restored.DecodeSettings(TEXT("1,1,101,0,0,0")));
    TestFalse(TEXT("Invalid resolution rejected"),Restored.DecodeSettings(TEXT("1,1,50,0,3,0")));
    TestFalse(TEXT("Invalid token rejected"),Restored.DecodeSettings(TEXT("1,1,x,0,0,0")));
    TestEqual(TEXT("Invalid data preserves settings"),Restored.EncodeSettings(),Settings.EncodeSettings());
    TestTrue(TEXT("Resolution preset"),Settings.ResolutionSize(2)==FIntPoint(1920,1080));
    Restored.Page=EDemoMenuPage::Settings;
    Restored.Update(false,false,false,false);
    Restored.Update(false,true,false,false);
    TestEqual(TEXT("Select volume"),Restored.SettingsRow,1);
    Restored.Update(false,false,false,false);
    Restored.Update(false,false,true,false);
    TestEqual(TEXT("Change volume"),Restored.Volume,60);
    return true;
}
#endif
