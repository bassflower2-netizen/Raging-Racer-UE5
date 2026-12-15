#pragma once
#include "RaceGateGeometry.h"

namespace RagingRacer
{
    // Provisional rectangular fixtures, not final planetary tracks.
    struct FGreyboxCourse
    {
        double Width = 5000;
        double Height = 5000;
        bool bVolcanic = false;
        static bool Resolve(const FString& World, FGreyboxCourse& Out)
        {
            if (World == TEXT("P01")) { Out = {5000,5000}; return true; }
            if (World == TEXT("P02")) { Out = {7000,4000}; return true; }
            if (World == TEXT("P03")) { Out = {6000,8000}; return true; }
            if (World == TEXT("P04")) { Out = {8500,5500,true}; return true; }
            return false;
        }
        // Full-width heat strips on two straights, away from grid and corners.
        TArray<FBox> HeatZones() const
        {
            if (!bVolcanic) return {};
            return {
                FBox(FVector(Width-600,Height*0.52,0),FVector(Width+600,Height*0.70,300)),
                FBox(FVector(Width*0.25,Height-600,0),FVector(Width*0.42,Height+600,300))
            };
        }
        TArray<FRaceGateGeometry> Gates() const
        {
            return {
                {FVector(2000,0,120),FVector::ForwardVector,600,300},
                {FVector(Width,Height*0.4,120),FVector::RightVector,600,300},
                {FVector(Width*0.6,Height,120),-FVector::ForwardVector,600,300},
                {FVector(0,Height*0.6,120),-FVector::RightVector,600,300}
            };
        }
        FVector Corner(int32 Index, double Lane) const
        {
            const FVector Corners[] = {FVector(Width+Lane,-Lane,120),
                FVector(Width+Lane,Height+Lane,120),FVector(-Lane,Height+Lane,120),
                FVector(-Lane,-Lane,120)};
            return Corners[Index%4];
        }
    };
}
