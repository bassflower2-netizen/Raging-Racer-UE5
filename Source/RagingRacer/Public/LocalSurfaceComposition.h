#pragma once
#include "DefinedSurfaceTuning.h"
#include "BaryonGravityRules.h"
#include "MyceliaRules.h"
#include "RubiconRules.h"
#include "SeleneRules.h"
#include "AethelgardRules.h"
namespace RagingRacer
{
    // One composition path for runtime and portable regression. Status effects
    // and driver/upgrades remain separate consumers.
    struct FLocalSurfaceContext
    {
        bool Ice=false,Mud=false;
        int32 WaterDepth=0;
        double Gravity=1,LunarGravity=1;
        int32 UrbanZone=0,OrganicZone=0;
        bool Gravel=false,Anchor=false,MudResistance=false;
    };
    inline FWorldDriveProfile ComposeLocalSurface(FWorldDriveProfile Surface,const FString& Vehicle,
        const FLocalSurfaceContext& C)
    {
        Surface=ApplyDefinedSurface(Surface,Vehicle,C.Ice,C.Mud);
        Surface=ApplyWaterSurface(Surface,Vehicle,C.WaterDepth);
        Surface=ApplyGravitySurface(Surface,C.Gravity,C.Anchor);
        Surface=ApplyLunarSurface(Surface,C.LunarGravity);
        Surface=ApplyUrbanSurface(Surface,C.UrbanZone);
        Surface=ApplyOrganicSurface(Surface,C.OrganicZone);
        Surface=ApplyGravelSurface(Surface,C.Gravel);
        return ApplyMudResistance(Surface,C.MudResistance);
    }
    inline FLocalSurfaceContext SampleDefinedLocalSurface(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FString& World,const FVector& P)
    {
        FLocalSurfaceContext C;
        C.Ice=IsDefinedIce(D,Road,Zones,P);
        C.Mud=IsDefinedMud(D,Road,Zones,P);
        C.WaterDepth=DefinedWaterDepthAt(D,Road,Zones,P);
        C.Gravity=DefinedGravityAt(D,Road,Zones,P);
        C.LunarGravity=World==TEXT("P11")?DefinedLunarGravityAt(D,Road,Zones,P):1.0;
        C.UrbanZone=DefinedUrbanZoneAt(D,Road,Zones,P);
        C.OrganicZone=DefinedOrganicZoneAt(D,Road,Zones,P);
        C.Gravel=IsDefinedGravel(D,Road,Zones,P);
        return C;
    }
}
