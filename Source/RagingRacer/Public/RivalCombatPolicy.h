#pragma once
#include "ArcadeDriveState.h"
#include "DriverTactics.h"
#include "CombatDispatch.h"
#include "GaleCombatRules.h"

namespace RagingRacer
{
    // Provisional resource choices, not a change to the player's weapons or
    // approved driver modifiers. Keep scarce shots for credible opportunities.
    inline bool ShouldCommitForwardShot(const FDriverTactics& T,double Health,int32 Charges,
        double Distance,double TargetHealth,double Closing,bool bFinalLapChase=false)
    {
        if(!ShouldAttackForward(T,Health,Charges)||!FMath::IsFinite(Distance)||Distance<0||Distance>1800||
            !FMath::IsFinite(TargetHealth)||TargetHealth<=0||TargetHealth>1||
            !FMath::IsFinite(Closing))return false;
        const int32 Reserve=(T.RearReserve>0 && !(bFinalLapChase&&Health>.40))?2:1;
        return Charges>Reserve||Distance<=650||TargetHealth<=.25||Closing>=180;
    }
    struct FRivalBeamContact
    {
        bool Eligible=false;
        double Distance=0.;
        double TargetHealth=0.;
        double Closing=0.;
    };
    // A fixed beam pattern is fired as one action. One credible contact
    // on any of its actual rays is sufficient; blocked or hidden contacts
    // cannot justify spending the charge.
    inline int32 FindRivalBeamOpportunity(const FDriverTactics& T,double Health,int32 Charges,
        const FRivalBeamContact* Contacts,int32 Count,bool FinalLapChase)
    {
        if(!Contacts||Count<1||Count>3)return -1;
        for(int32 I=0;I<Count;++I)
        {
            const auto& C=Contacts[I];
            if(C.Eligible&&ShouldCommitForwardShot(T,Health,Charges,C.Distance,C.TargetHealth,C.Closing,FinalLapChase))
                return I;
        }
        return -1;
    }
    // In the final lap, a healthy chasing rival may use its last rear
    // charge against a nearby pursuer even without rapid closing speed.
    // Normal range, resource, and movement checks remain mandatory.
    inline bool ShouldCommitRearShot(const FDriverTactics& T,double Health,double Distance,
        int32 Charges,bool Closing,bool FinalLapChase)
    {
        if(!FMath::IsFinite(Health)||Health<=0.||Health>1.)return false;
        const bool CloseFinalThreat=FinalLapChase&&Health>.40&&Distance<=450.;
        return ShouldDeployRear(T,Distance,Charges,Closing||CloseFinalThreat);
    }
    // Acceleration abilities are optional. A clear collision probe alone
    // does not prove that the route remains straight. Require an additional
    // bounded stretch of validated route and no competing maneuver.
    inline constexpr double RivalDetourHorizon=1600.;
    inline double RequiredRivalStraight(double Speed)
    {
        return FMath::Max(650.+Speed*.9,RivalDetourHorizon);
    }
    inline bool AllowRivalAcceleration(double Speed,double ForwardClearance,double StraightRemaining,
        bool CompetingManeuver)
    {
        if(CompetingManeuver||!FMath::IsFinite(Speed)||Speed<0||
            !FMath::IsFinite(ForwardClearance)||!FMath::IsFinite(StraightRemaining))return false;
        // At higher speeds the required clear stretch must keep growing;
        // a fixed upper cap would approve a boost with shrinking reaction time.
        const double Required=RequiredRivalStraight(Speed);
        if(!FMath::IsFinite(Required))return false;
        return ForwardClearance>=Required&&StraightRemaining>=Required;
    }
    // A far mine may be outside the immediate steering window but inside
    // the clear straight required at this speed. Withhold acceleration only.
    template<typename FBlocked>
    inline bool ClearRivalAccelerationRoute(double Speed,double ForwardClearance,double StraightRemaining,
        bool CompetingManeuver,bool NearbyHazard,FBlocked&& BlockedTo)
    {
        if(NearbyHazard||!AllowRivalAcceleration(Speed,ForwardClearance,StraightRemaining,CompetingManeuver))return false;
        const double Required=RequiredRivalStraight(Speed);
        return Required<=RivalDetourHorizon||!BlockedTo(Required);
    }
    // The throttle is a normalized target speed, not an acceleration pedal.
    // Use the actual forward speed deficit so high-cap chassis are not
    // penalized merely for requesting the same pace with a lower throttle.
    inline bool ShouldUseRivalLandBoost(const FString& Vehicle,const FArcadeDriveInput& Input,
        double ForwardSpeed,double SpeedCap,double Clearance,bool ClearStraight)
    {
        if(Vehicle!=TEXT("V01")&&Vehicle!=TEXT("V04")&&Vehicle!=TEXT("V12"))return false;
        const double MinClearance=Vehicle==TEXT("V12")?2400.:2200.;
        return ClearStraight&&FMath::IsFinite(Clearance)&&Clearance>MinClearance&&
            FMath::IsFinite(ForwardSpeed)&&ForwardSpeed>100.&&
            FMath::IsFinite(SpeedCap)&&SpeedCap>0.&&
            FMath::IsFinite(Input.Throttle)&&Input.Throttle>0.&&Input.Throttle<=1.&&
            FMath::IsFinite(Input.Steering)&&FMath::Abs(Input.Steering)<.10&&Input.Brake==0.&&
            // Tolerate floating-point rounding at the 150 cm/s decision boundary.
            Input.Throttle*SpeedCap-ForwardSpeed>=150.-1.e-6;
    }
    inline bool ShouldUseRivalGaleLift(const FArcadeDriveInput& Input,double Speed,double Clearance,bool CompetingManeuver=false)
    {
        return !CompetingManeuver&&FMath::IsFinite(Input.Throttle)&&Input.Throttle>.3&&Input.Throttle<=1.&&
            FMath::IsFinite(Input.Steering)&&FMath::Abs(Input.Steering)<.20&&Input.Brake==0.&&
            FMath::IsFinite(Speed)&&Speed>700.&&FMath::IsFinite(Clearance)&&
            Clearance>300.&&Clearance<FMath::Clamp(Speed*.8,800.,1600.)&&Clearance/Speed>.25;
    }
    // Reserve the last optional acceleration charge until the final lap.
    // Reactive and obstacle avoidance abilities do not use this policy.
    inline bool ShouldUseRivalMudAssist(const FArcadeDriveInput& Input,bool Mud,double Speed,double SpeedCap,double Clearance,bool AllowAcceleration)
    {
        return Mud&&AllowAcceleration&&FMath::IsFinite(Input.Throttle)&&Input.Throttle>.3&&Input.Throttle<=1.&&
            FMath::IsFinite(Input.Steering)&&FMath::Abs(Input.Steering)<.20&&Input.Brake==0.&&
            FMath::IsFinite(Speed)&&Speed>100.&&FMath::IsFinite(SpeedCap)&&SpeedCap>0.&&
            Input.Throttle*SpeedCap-Speed>=150.-1.e-6&&FMath::IsFinite(Clearance)&&Clearance>1500.;
    }
    inline bool ShouldUseRivalTractionAssist(double Grip,double LateralSpeed,double ForwardSpeed,double Clearance)
    {
        return FMath::IsFinite(Grip)&&Grip>0.&&Grip<1.&&
            FMath::IsFinite(LateralSpeed)&&FMath::IsFinite(ForwardSpeed)&&ForwardSpeed>100.&&
            LateralSpeed>FMath::Max(200.,ForwardSpeed*.20)&&
            FMath::IsFinite(Clearance)&&Clearance>500.;
    }
    inline bool AllowRivalAccelerationCharge(int32 Charges,int32 CompletedLaps,int32 TotalLaps,
        int32 Rank=1,int32 Participants=4,double HealthFraction=1.)
    {
        return Charges>0&&TotalLaps>0&&CompletedLaps>=0&&CompletedLaps<TotalLaps&&
            (Charges>1||CompletedLaps==TotalLaps-1||
             (CompletedLaps>0&&Participants>=2&&Rank>Participants/2&&Rank<=Participants&&
              FMath::IsFinite(HealthFraction)&&HealthFraction>=.5&&HealthFraction<=1.));
    }
    // AI only: a rear attack should not consume resources while trying
    // to regain the racing line or while moving backwards. V06 fires a
    // projectile rather than placing a hazard on the deck.
    inline bool AllowRivalRearAction(bool Recovering,double ForwardSpeed,bool Airborne,bool GroundHazard)
    {
        return !Recovering&&FMath::IsFinite(ForwardSpeed)&&ForwardSpeed>=100.&&
            (!GroundHazard||!Airborne);
    }
    inline bool ForwardThreatDamage(const FString& Vehicle,EDamageKind& Out)
    {
        return ResolveForwardDamageKind(Vehicle,Out);
    }
    inline bool IsCredibleWeaponThreat(double Distance,double Facing,int32 Charges,double Cooldown,
        bool WeaponDisabled=false,double VerticalSeparation=0.)
    {
        // This is a prediction of a new forward attack, not a sensor for
        // projectiles already in flight. Forward aim is predominantly planar.
        return !WeaponDisabled&&FMath::IsFinite(VerticalSeparation)&&FMath::Abs(VerticalSeparation)<=180.&&
            FMath::IsFinite(Distance)&&Distance>=0&&Distance<=1800&&
            FMath::IsFinite(Facing)&&Facing>=.65&&Facing<=1.00001&&Charges>0&&
            FMath::IsFinite(Cooldown)&&Cooldown>=0&&Cooldown<=.4;
    }
    inline bool CommitThreatDefense(double Distance,double Facing,double Cooldown,int32 DefenseCharges)
    {
        // Share the threat eligibility bounds with the initial prediction.
        // Keep the existing reserve policy separate from threat detection.
        if(DefenseCharges<=0||!IsCredibleWeaponThreat(Distance,Facing,1,Cooldown))return false;
        // Reserve the final defensive charge for a closer opponent or one
        // already aligned and ready to fire.
        return DefenseCharges>1||Distance<=900.||(Facing>=.9&&Cooldown<=.1);
    }
    // A committed rotary burst keeps firing even when its ammo is spent
    // or an EMP prevents starting another action. Its next queued shot
    // replaces the ordinary weapon cooldown in this defensive prediction.
    inline bool ShouldCommitRivalThreatDefense(double Distance,double Facing,int32 Charges,double Cooldown,
        bool WeaponDisabled,double VerticalSeparation,int32 DefenseCharges,const FGaleBurst* Burst=nullptr)
    {
        if(Burst&&Burst->IsActive())
        {
            Charges=1;
            Cooldown=Burst->SecondsUntilNext();
            WeaponDisabled=false;
        }
        return IsCredibleWeaponThreat(Distance,Facing,Charges,Cooldown,WeaponDisabled,VerticalSeparation)&&
            CommitThreatDefense(Distance,Facing,Cooldown,DefenseCharges);
    }
    // Direction filtering is shared by the runtime probe planner and
    // weapon compatibility policy, so a valid threat is never skipped.
    inline bool CanProbeThreatDefense(EEffectKind Guard,EHitDirection Direction)
    {
        if(Direction!=EHitDirection::Front && Direction!=EHitDirection::Rear &&
            Direction!=EHitDirection::Side)return false;
        switch(Guard)
        {
            case EEffectKind::RearGuard:return Direction==EHitDirection::Rear;
            case EEffectKind::FrontalShield:return Direction==EHitDirection::Front;
            case EEffectKind::LateralShield:return Direction==EHitDirection::Side;
            case EEffectKind::SingleHitGuard:
            case EEffectKind::ThermalGuard:
            case EEffectKind::LockDisruption:
            case EEffectKind::CorrosionGuard:
            case EEffectKind::BlastGuard:return true;
            default:return false;
        }
    }
    // Reactive environmental/ongoing damage fallback, not an instant
    // reaction to direct incoming weapons. Runtime still checks resources.
    inline bool ShouldReactToRivalDamage(EEffectKind Guard,const FDamageEvent& Event)
    {
        if(!FMath::IsFinite(Event.Amount)||Event.Amount<=0.)return false;
        switch(Guard)
        {
            case EEffectKind::ThermalGuard:return Event.Kind==EDamageKind::Heat;
            case EEffectKind::CorrosionGuard:return Event.Kind==EDamageKind::Corrosion &&
                Event.Direction==EHitDirection::Unknown;
            case EEffectKind::ObstacleGuard:return Event.Kind==EDamageKind::Obstacle;
            case EEffectKind::CollisionGuard:return Event.Kind==EDamageKind::Collision || Event.Kind==EDamageKind::Debris;
            case EEffectKind::LandingGuard:return Event.Kind==EDamageKind::Landing ||
                (Event.Kind==EDamageKind::Collision && Event.Direction==EHitDirection::Side);
            case EEffectKind::SideGuard:return Event.Kind==EDamageKind::Collision && Event.Direction==EHitDirection::Side;
            default:return false;
        }
    }
    // Cheap damage-family filter before forecasting a projectile path.
    inline bool CanCounterDamageThreat(EEffectKind Guard,EDamageKind Damage,bool Guided)
    {
        const bool Direct=Damage==EDamageKind::Projectile||Damage==EDamageKind::Energy;
        const bool Weapon=Direct||Damage==EDamageKind::Blast;
        switch(Guard)
        {
            case EEffectKind::RearGuard:return true;
            case EEffectKind::SingleHitGuard:return Weapon;
            case EEffectKind::ThermalGuard:return Damage==EDamageKind::Energy;
            case EEffectKind::LockDisruption:return Guided;
            case EEffectKind::LateralShield:return Weapon;
            case EEffectKind::CorrosionGuard:return Direct||Damage==EDamageKind::Corrosion;
            case EEffectKind::BlastGuard:return Damage==EDamageKind::Blast;
            case EEffectKind::FrontalShield:return Direct;
            default:return false;
        }
    }
    inline bool ShouldUseDamageThreatDefense(const FString& Defender,EDamageKind Damage,EHitDirection Direction,bool Guided)
    {
        const auto* Guard=FindEffect(Defender,EActionSlot::Defense);
        return Guard&&CanProbeThreatDefense(Guard->Kind,Direction)&&CanCounterDamageThreat(Guard->Kind,Damage,Guided);
    }
    // Ground hazards still apply their impairment even if direct damage
    // is reduced. Do not spend protection charges on damage-free traps.
    inline bool ShouldUseHazardDefense(const FString& Defender,const FDamageEvent& Event)
    {
        if(!FMath::IsFinite(Event.Amount)||Event.Amount<=0.)return false;
        const auto* Guard=FindEffect(Defender,EActionSlot::Defense);
        return Guard&&(ShouldReactToRivalDamage(Guard->Kind,Event)||
            ShouldUseDamageThreatDefense(Defender,Event.Kind,Event.Direction,false));
    }
    inline bool CanProbeHazardDefense(const FString& Defender)
    {
        for(const auto Kind:{EDamageKind::Obstacle,EDamageKind::Blast,EDamageKind::Heat})
            for(const auto Direction:{EHitDirection::Front,EHitDirection::Rear,EHitDirection::Side})
                if(ShouldUseHazardDefense(Defender,{1.,Kind,Direction}))return true;
        return false;
    }
    inline bool ShouldUseThreatDefense(const FString& Defender,const FString& Attacker,EHitDirection Direction)
    {
        EDamageKind Damage;
        return ForwardThreatDamage(Attacker,Damage)&&ShouldUseDamageThreatDefense(Defender,Damage,Direction,
            Attacker==TEXT("V01")||Attacker==TEXT("V08"));
    }
}
