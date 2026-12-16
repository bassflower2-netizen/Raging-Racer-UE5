#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    enum class EGarageMenuCommand : uint8 { None, BuyVehicle, BuyUpgrade, Back };
    class FCareerGarageMenu
    {
        int32 Vehicle=0,Row=0;
        bool Armed=false;
    public:
        void Open(int32 Index){Vehicle=FMath::Clamp(Index,0,11);Row=0;Armed=false;}
        int32 GetRow()const{return Row;}
        int32 VehicleIndex()const{return Vehicle;}
        FString VehicleId()const{return FString::Printf(TEXT("V%02d"),Vehicle+1);}
        FString HomeWorldId()const{return FString::Printf(TEXT("P%02d"),Vehicle+1);}
        EGarageMenuCommand Update(bool Up,bool Down,bool Left,bool Right,bool Confirm,bool Back)
        {
            if(!Up&&!Down&&!Left&&!Right&&!Confirm&&!Back){Armed=true;return EGarageMenuCommand::None;}
            if(!Armed)return EGarageMenuCommand::None;
            Armed=false;
            if(int32(Up)+int32(Down)+int32(Left)+int32(Right)+int32(Confirm)+int32(Back)!=1)return EGarageMenuCommand::None;
            if(Back)return EGarageMenuCommand::Back;
            if(Up||Down){Row=(Row+(Up?4:1))%5;return EGarageMenuCommand::None;}
            if(Row==0&&(Left||Right)){Vehicle=(Vehicle+(Left?11:1))%12;return EGarageMenuCommand::None;}
            if(Confirm)return Row==0?EGarageMenuCommand::BuyVehicle:EGarageMenuCommand::BuyUpgrade;
            return EGarageMenuCommand::None;
        }
    };
}
