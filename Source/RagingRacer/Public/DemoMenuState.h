#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    enum class EDemoMenuPage : uint8 { Main, Controls, Settings, RaceSetup, ConfirmAbort };
    enum class EDemoMenuCommand : uint8 { None, StartRace, Quit, Resume, Restart, MainMenu, StartCareer };
    struct FDemoMenuState
    {
        EDemoMenuPage Page=EDemoMenuPage::Main;
        int32 Selected=0;
        bool bAudio=true;
        int32 Volume=100;
        bool bHeading=false;
        int32 Resolution=1;
        bool bBorderless=false;
        int32 SettingsRow=0;
        bool bRaceSetupEnabled=false;
        bool bCareerEntryEnabled=false;
        int32 SetupRow=0;
        int32 WorldIndex=0,VehicleIndex=0,DriverIndex=0;
        bool HasRaceSetup() const { return bRaceSetupEnabled && !bPause; }
        bool HasCareerEntry() const { return HasRaceSetup() && bCareerEntryEnabled; }
        int32 MainRowCount() const { return HasRaceSetup()?(HasCareerEntry()?6:5):4; }
        FString WorldId() const { return FString::Printf(TEXT("P%02d"),WorldIndex+1); }
        FString VehicleId() const { return FString::Printf(TEXT("V%02d"),VehicleIndex+1); }
        FString DriverId() const { return FString::Printf(TEXT("D%02d"),DriverIndex+1); }
        bool IsValidRaceSetup() const
        {
            return WorldIndex>=0 && WorldIndex<12 && VehicleIndex>=0 && VehicleIndex<12 && DriverIndex>=0 && DriverIndex<12;
        }
        static FIntPoint ResolutionSize(int32 Index)
        {
            const FIntPoint Sizes[]={FIntPoint(960,540),FIntPoint(1280,720),FIntPoint(1920,1080)};
            return Sizes[FMath::Clamp(Index,0,2)];
        }
        FString EncodeSettings() const
        {
            return FString::Printf(TEXT("1,%d,%d,%d,%d,%d"),int32(bAudio),Volume,int32(bHeading),Resolution,int32(bBorderless));
        }
        bool DecodeSettings(const FString& Text)
        {
            TArray<FString> Parts;
            Text.ParseIntoArray(Parts,TEXT(","),false);
            if(Parts.Num()!=6||Parts[0]!=TEXT("1"))return false;
            int32 V[5]={};
            for(int32 I=0;I<5;++I)
            {
                if(Parts[I+1].Len()>3||Parts[I+1].IsEmpty())return false;
                for(TCHAR C:Parts[I+1])if(C<TEXT('0')||C>TEXT('9'))return false;
                V[I]=FCString::Atoi(*Parts[I+1]);
            }
            if(V[0]>1||V[1]>100||V[2]>1||V[3]>2||V[4]>1)return false;
            bAudio=V[0]!=0;Volume=V[1];bHeading=V[2]!=0;Resolution=V[3];bBorderless=V[4]!=0;
            return true;
        }
        bool bArmed=false;
        bool bPause=false;
        bool bCareerPause=false;
        EDemoMenuCommand PendingAbort=EDemoMenuCommand::None;

        void Open(bool bInPause=false,bool bInCareer=false)
        {
            Page=EDemoMenuPage::Main;Selected=0;bArmed=false;bPause=bInPause;
            bCareerPause=bInPause&&bInCareer;PendingAbort=EDemoMenuCommand::None;
        }

        EDemoMenuCommand Update(bool Up,bool Down,bool Confirm,bool Back,bool Left=false,bool Right=false)
        {
            // Require release between presses, including across page changes.
            if(!Up&&!Down&&!Confirm&&!Back&&!Left&&!Right){bArmed=true;return EDemoMenuCommand::None;}
            if(!bArmed)return EDemoMenuCommand::None;
            bArmed=false;
            if(int32(Up)+int32(Down)+int32(Confirm)+int32(Back)+int32(Left)+int32(Right)!=1)return EDemoMenuCommand::None;
            if(Page==EDemoMenuPage::ConfirmAbort)
            {
                if(Back)
                {
                    Page=EDemoMenuPage::Main;PendingAbort=EDemoMenuCommand::None;
                    return EDemoMenuCommand::None;
                }
                if(Confirm)
                {
                    const auto Command=PendingAbort;
                    PendingAbort=EDemoMenuCommand::None;
                    Page=EDemoMenuPage::Main;
                    return bPause&&bCareerPause?Command:EDemoMenuCommand::None;
                }
                return EDemoMenuCommand::None;
            }
            if(Page==EDemoMenuPage::RaceSetup)
            {
                if(!HasRaceSetup() || Back){Page=EDemoMenuPage::Main;Selected=3;return EDemoMenuCommand::None;}
                if(Up)SetupRow=(SetupRow+3)%4;
                if(Down)SetupRow=(SetupRow+1)%4;
                if(SetupRow==3 && Confirm && IsValidRaceSetup())return EDemoMenuCommand::StartRace;
                if(SetupRow<3 && (Confirm||Left||Right))
                {
                    int32* Value=SetupRow==0?&WorldIndex:SetupRow==1?&VehicleIndex:&DriverIndex;
                    *Value=(*Value+(Left?11:1))%12;
                }
                return EDemoMenuCommand::None;
            }
            if(Page==EDemoMenuPage::Controls)
            {
                if(Confirm||Back){Page=EDemoMenuPage::Main;Selected=1;}
                return EDemoMenuCommand::None;
            }
            if(Page==EDemoMenuPage::Settings)
            {
                if(Back){Page=EDemoMenuPage::Main;Selected=2;}
                else if(Up)SettingsRow=(SettingsRow+4)%5;
                else if(Down)SettingsRow=(SettingsRow+1)%5;
                else if(Confirm)
                {
                    switch(SettingsRow)
                    {
                        case 0:bAudio=!bAudio;break;
                        case 1:Volume=Volume>=100?0:FMath::Min(100,Volume+20);break;
                        case 2:bHeading=!bHeading;break;
                        case 3:Resolution=(Resolution+1)%3;break;
                        case 4:bBorderless=!bBorderless;break;
                    }
                }
                return EDemoMenuCommand::None;
            }
            if(bPause && Back)return EDemoMenuCommand::Resume;
            const int32 Count=MainRowCount();
            if(Up)Selected=(Selected+Count-1)%Count;
            if(Down)Selected=(Selected+1)%Count;
            if(Confirm)
            {
                switch(Selected)
                {
                    case 0:return bPause?EDemoMenuCommand::Resume:EDemoMenuCommand::StartRace;
                    case 1:
                        if(bCareerPause){PendingAbort=EDemoMenuCommand::Restart;Page=EDemoMenuPage::ConfirmAbort;break;}
                        if(bPause)return EDemoMenuCommand::Restart;
                        Page=EDemoMenuPage::Controls;break;
                    case 2:Page=EDemoMenuPage::Settings;SettingsRow=0;break;
                    case 3:
                        if(HasRaceSetup()){Page=EDemoMenuPage::RaceSetup;SetupRow=0;break;}
                        if(bCareerPause){PendingAbort=EDemoMenuCommand::MainMenu;Page=EDemoMenuPage::ConfirmAbort;break;}
                        return bPause?EDemoMenuCommand::MainMenu:EDemoMenuCommand::Quit;
                    case 4:if(HasRaceSetup())return HasCareerEntry()?EDemoMenuCommand::StartCareer:EDemoMenuCommand::Quit;break;
                    case 5:if(HasCareerEntry())return EDemoMenuCommand::Quit;break;
                }
            }
            return EDemoMenuCommand::None;
        }
    };
}
