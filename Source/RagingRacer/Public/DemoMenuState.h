#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    enum class EDemoMenuPage : uint8 { Main, Controls, Settings };
    enum class EDemoMenuCommand : uint8 { None, StartRace, Quit, Resume, Restart, MainMenu };
    struct FDemoMenuState
    {
        EDemoMenuPage Page=EDemoMenuPage::Main;
        int32 Selected=0;
        bool bAudio=true;
        bool bArmed=false;
        bool bPause=false;

        void Open(bool bInPause=false)
        {
            Page=EDemoMenuPage::Main;Selected=0;bArmed=false;bPause=bInPause;
        }

        EDemoMenuCommand Update(bool Up,bool Down,bool Confirm,bool Back)
        {
            // Require release between presses, including across page changes.
            if(!Up&&!Down&&!Confirm&&!Back){bArmed=true;return EDemoMenuCommand::None;}
            if(!bArmed)return EDemoMenuCommand::None;
            bArmed=false;
            if(int32(Up)+int32(Down)+int32(Confirm)+int32(Back)!=1)return EDemoMenuCommand::None;
            if(Page==EDemoMenuPage::Controls)
            {
                if(Confirm||Back){Page=EDemoMenuPage::Main;Selected=1;}
                return EDemoMenuCommand::None;
            }
            if(Page==EDemoMenuPage::Settings)
            {
                if(Back){Page=EDemoMenuPage::Main;Selected=2;}
                else if(Confirm)bAudio=!bAudio;
                return EDemoMenuCommand::None;
            }
            if(bPause && Back)return EDemoMenuCommand::Resume;
            if(Up)Selected=(Selected+3)%4;
            if(Down)Selected=(Selected+1)%4;
            if(Confirm)
            {
                switch(Selected)
                {
                    case 0:return bPause?EDemoMenuCommand::Resume:EDemoMenuCommand::StartRace;
                    case 1:if(bPause)return EDemoMenuCommand::Restart;Page=EDemoMenuPage::Controls;break;
                    case 2:Page=EDemoMenuPage::Settings;break;
                    case 3:return bPause?EDemoMenuCommand::MainMenu:EDemoMenuCommand::Quit;
                }
            }
            return EDemoMenuCommand::None;
        }
    };
}
