#pragma once
#include "VehicleLoadouts.h"
#include "DriverCatalog.h"
namespace RagingRacer
{
    struct FRivalRosterEntry { FString Vehicle,Driver; };
    // Provisional local roster: prefer the home chassis, then nearby
    // preceding chassis in the circular catalog. Exclude the player's
    // chassis and driver independently. AI does not grant player ownership.
    inline bool BuildRivalRoster(const FString& World,const FString& PlayerVehicle,
        const FString& PlayerDriver,TArray<FRivalRosterEntry>& Out)
    {
        if(!FindLoadout(PlayerVehicle)||!FindDriver(PlayerDriver))return false;
        int32 WorldIndex=INDEX_NONE;
        for(int32 I=0;I<12;++I)
            if(World==FString::Printf(TEXT("P%02d"),I+1))WorldIndex=I;
        if(WorldIndex==INDEX_NONE)return false;
        TArray<FString> Vehicles,Drivers;
        for(int32 I=0;I<12;++I)
        {
            const FString Vehicle=VehicleLoadouts[(WorldIndex+12-I)%12].VehicleId;
            if(Vehicle!=PlayerVehicle)Vehicles.Add(Vehicle);
            const FString Driver=FString::Printf(TEXT("D%02d"),(WorldIndex+I+1)%12+1);
            if(Driver!=PlayerDriver)Drivers.Add(Driver);
        }
        if(Vehicles.Num()<3||Drivers.Num()<3)return false;
        TArray<FRivalRosterEntry> Result;
        // Put the strongest home-world candidate at the rear of the grid.
        for(int32 I=0;I<3;++I)Result.Add({Vehicles[2-I],Drivers[I]});
        Out=MoveTemp(Result);return true;
    }
}
