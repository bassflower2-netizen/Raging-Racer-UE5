#pragma once
#include "CombatDispatch.h"
#include "PrototypeCombatGeometry.h"
#include "VehicleImpairments.h"
#include "MagmaCombatRules.h"
#include "CanyonCombatRules.h"
#include "NeonCombatRules.h"
#include "SporeCombatRules.h"

namespace RagingRacer
{
    // Resolve once at deployment. The owner may be destroyed before contact.
    // V06 launches a projectile instead of placing a ground hazard.
    struct FRearHazardImpact
    {
        double Radius=0;
        double Damage=0;
        EDamageKind Kind=EDamageKind::Obstacle;
        EHazardProfile Profile=EHazardProfile::Caltrops;
        double Duration=0;
        double AcidRate=0;

        // Only call for a surviving, eligible target after direct damage.
        // True indicates a new acid source must be attributed by the caller.
        bool ApplyImpairment(FVehicleImpairments& Target,const FString& Vehicle,double SporeExposure) const
        {
            switch(Profile)
            {
                case EHazardProfile::Freeze: Target.Freeze.Apply(Duration); break;
                case EHazardProfile::Oil:
                case EHazardProfile::Drift:
                case EHazardProfile::FireOil: Target.OilSlip.Apply(Duration); break;
                case EHazardProfile::EMP: Target.EMP.Apply(Duration); break;
                case EHazardProfile::Acid: return Target.Acid.Apply(Duration,AcidRate);
                case EHazardProfile::Gravity: Target.GravityImpairment.Apply(Duration); break;
                case EHazardProfile::Spore: Target.Spores.Apply(Duration,Vehicle==TEXT("V09")?.2:SporeExposure); break;
                case EHazardProfile::Adhesion: Target.Adhesion.Apply(Duration); break;
                case EHazardProfile::Caltrops:
                case EHazardProfile::Proximity: break;
            }
            return false;
        }
    };

    inline bool ResolveRearHazardImpact(EHazardProfile Profile,double Offense,FRearHazardImpact& Out)
    {
        if(!FMath::IsFinite(Offense)||Offense<=0)return false;
        using H=EHazardProfile;
        using K=EDamageKind;
        FRearHazardImpact Result;
        switch(Profile)
        {
            case H::Caltrops:  Result={CaltropRadius,CaltropDamage,K::Obstacle,Profile}; break;
            case H::Freeze:    Result={CaltropRadius,0,K::Obstacle,Profile,2.}; break;
            case H::Oil:       Result={220.,0,K::Obstacle,Profile,2.5}; break;
            case H::Proximity: Result={MagmaMineRadius,MagmaMineDamage,K::Blast,Profile}; break;
            case H::EMP:       Result={240.,0,K::Blast,Profile,EMPDuration}; break;
            case H::Acid:      Result={220.,0,K::Corrosion,Profile,AcidDuration,AcidTrapRate}; break;
            case H::Gravity:   Result={280.,TitanMineDamage,K::Blast,Profile,TitanMineDuration}; break;
            case H::Spore:     Result={SporeTrapRadius,0,K::Obstacle,Profile,SporeTrapDuration}; break;
            case H::Drift:     Result={DriftNailRadius,DriftNailDamage,K::Obstacle,Profile,DriftNailDuration}; break;
            case H::Adhesion:  Result={250.,MagneticAdhesionDamage,K::Blast,Profile,MagneticAdhesionDuration}; break;
            case H::FireOil:   Result={FireOilRadius,FireOilDamage,K::Heat,Profile,FireOilDuration}; break;
            default: return false;
        }
        Result.Damage*=Offense;
        Result.AcidRate*=Offense;
        if(!FMath::IsFinite(Result.Damage)||!FMath::IsFinite(Result.AcidRate)||Result.AcidRate>100.)return false;
        Out=Result;
        return true;
    }
}
