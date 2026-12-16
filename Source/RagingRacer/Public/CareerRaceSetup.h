#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    enum class ECareerSetupCommand : uint8 { None, Start, Back, Garage, Overview };
    // Read-only selection; the supplied predicate is the actual access gate
    // in the game. No ownership, credits or progression can be mutated here.
    class FCareerRaceSetup
    {
        int32 World=0,Vehicle=0,Row=0;
        bool Armed=false;
        bool GarageEnabled=false;
        bool OverviewEnabled=false;
        static FString Id(bool IsWorld,int32 Index)
        {return IsWorld ? FString::Printf(TEXT("P%02d"),Index+1) : FString::Printf(TEXT("V%02d"),Index+1);}
    public:
        FString WorldId() const{return Id(true,World);}
        FString VehicleId() const{return Id(false,Vehicle);}
        int32 WorldIndex() const{return World;}
        int32 VehicleIndex() const{return Vehicle;}
        int32 GetRow() const{return Row;}
        void EnableGarage(){GarageEnabled=true;}
        void EnableOverview(){GarageEnabled=true;OverviewEnabled=true;}
        void RequireRelease(){Armed=false;}
        int32 RowCount()const{return OverviewEnabled?5:GarageEnabled?4:3;}
        template<class Gate> bool Initialize(const Gate& Allowed)
        {
            World=Vehicle=Row=0;Armed=false;
            if(!Allowed(WorldId(),VehicleId()))return false;
            // Resume at the latest accessible world; starter remains owned.
            for(int32 I=1;I<12;++I)if(Allowed(Id(true,I),VehicleId()))World=I;
            return true;
        }
        // Between races preserve the chosen pair when still authorized.
        // On invalid state fall back to the normal resume defaults.
        template<class Gate> bool Resume(const FString& W,const FString& V,const Gate& Allowed)
        {
            if(!Initialize(Allowed))return false;
            if(!Allowed(W,V))return true;
            int32 WI=INDEX_NONE,VI=INDEX_NONE;
            for(int32 I=0;I<12;++I)
            {
                if(W==Id(true,I))WI=I;
                if(V==Id(false,I))VI=I;
            }
            if(WI!=INDEX_NONE&&VI!=INDEX_NONE){World=WI;Vehicle=VI;}
            return true;
        }
        template<class Gate> ECareerSetupCommand Update(bool Up,bool Down,bool Left,bool Right,bool Confirm,bool Back,const Gate& Allowed)
        {
            if(!Up&&!Down&&!Left&&!Right&&!Confirm&&!Back){Armed=true;return ECareerSetupCommand::None;}
            if(!Armed)return ECareerSetupCommand::None;
            Armed=false;
            if(int32(Up)+int32(Down)+int32(Left)+int32(Right)+int32(Confirm)+int32(Back)!=1)return ECareerSetupCommand::None;
            if(Back)return ECareerSetupCommand::Back;
            if(Up||Down){Row=(Row+(Up?RowCount()-1:1))%RowCount();return ECareerSetupCommand::None;}
            if(Row==4)return Confirm?ECareerSetupCommand::Overview:ECareerSetupCommand::None;
            if(Row==3)return Confirm?ECareerSetupCommand::Garage:ECareerSetupCommand::None;
            if(Row==2)return Confirm&&Allowed(WorldId(),VehicleId())?ECareerSetupCommand::Start:ECareerSetupCommand::None;
            const bool IsWorld=Row==0;
            const int32 Current=IsWorld?World:Vehicle;
            for(int32 I=1;I<12;++I)
            {
                const int32 Candidate=(Current+(Left?-I:I)+12)%12;
                if(Allowed(IsWorld?Id(true,Candidate):WorldId(),IsWorld?VehicleId():Id(false,Candidate)))
                {
                    if(IsWorld)World=Candidate;else Vehicle=Candidate;
                    break;
                }
            }
            return ECareerSetupCommand::None;
        }
    };
}
