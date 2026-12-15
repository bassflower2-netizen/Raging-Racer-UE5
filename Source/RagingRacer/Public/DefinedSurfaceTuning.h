#pragma once
#include "DefinedEnvironmentZones.h"
#include "WorldDriveTuning.h"
namespace RagingRacer
{
    // Provisional additional polished-ice penalty. Preserve the canonical
    // vehicle/world profile outside the marked zone and do not compound per tick.
    inline FWorldDriveProfile ApplyDefinedSurface(FWorldDriveProfile Base,const FString& Vehicle,
        bool bIce,bool bMud=false)
    {
        if(bIce)
        {
            const bool Native=Vehicle==TEXT("V02");
            Base.Grip*=Native?.90:.70;
            Base.Brake*=Native?.95:.80;
        }
        if(bMud)
        {
            const bool Native=Vehicle==TEXT("V03");
            Base.bMud=true;
            Base.Grip*=Native?.90:.75;
            Base.Acceleration*=Native?.90:.70;
            Base.MaxSpeed*=Native?.95:.80;
            Base.Coast*=Native?1.05:1.25;
        }
        return Base;
    }
    inline bool IsDefinedMud(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& P)
    {
        const auto* Z=FindDefinedZone(D,Road,Zones,P);
        return Z&&Z->Kind==EDefinedZoneKind::Mud;
    }
    inline bool IsDefinedIce(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& P)
    {
        const auto* Z=FindDefinedZone(D,Road,Zones,P);
        return Z&&Z->Kind==EDefinedZoneKind::Ice;
    }
}
