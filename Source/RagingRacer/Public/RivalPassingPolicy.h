#pragma once
#include "GreyboxCourse.h"
#include "DriverTactics.h"
namespace RagingRacer
{
    // Provisional short straight-line passing manoeuvre. No teleportation or bonus grip.
    inline bool CanBeginPass(double Gap,double ClosingSpeed,double Remaining)
    {
        return FMath::IsFinite(Gap)&&FMath::IsFinite(ClosingSpeed)&&FMath::IsFinite(Remaining)&&
            Gap>=350&&Gap<=1400&&ClosingSpeed>=150&&Remaining>=2400;
    }
    inline bool CanBeginDriverPass(const FDriverRacePreferences& P,double Gap,double ClosingSpeed,double Remaining)
    {
        return CanBeginPass(Gap,ClosingSpeed,Remaining)&&
            FMath::IsFinite(P.PassClosing)&&FMath::IsFinite(P.PassHorizon)&&
            ClosingSpeed>=P.PassClosing&&Remaining>=P.PassHorizon;
    }
    inline bool MakePassingTarget(const FGreyboxCourse& Course,const FVector& Position,
        const FVector& Corner,const FVector& Lead,int32 Side,FVector& Out)
    {
        if(Position.ContainsNaN()||Corner.ContainsNaN()||Lead.ContainsNaN()||(Side!=-1&&Side!=1)) return false;
        const FVector Direction=(Corner-Position).GetSafeNormal2D();
        if(Direction.IsNearlyZero()) return false;
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Direction);
        const double Gap=FVector::DotProduct(Lead-Position,Direction);
        if(!FMath::IsFinite(Gap)||Gap<=0.)return false;
        const double SideOffset=FVector::DotProduct(Lead-Position,Right)+Side*340;
        const double Advance=FMath::Clamp(Gap*.65,350.0,850.0);
        const FVector Target=Position+Direction*Advance+Right*SideOffset;
        if(FMath::Abs(SideOffset)>650||!Course.IsClearRoadPosition(Target,110)) return false;
        const double Distance=FVector::Dist2D(Position,Target);
        if(!FMath::IsFinite(Distance)||Distance>3200.)return false;
        const int32 Steps=FMath::Max(1,FMath::CeilToInt(Distance/50.));
        for(int32 I=0;I<=Steps;++I)
            if(!Course.IsClearRoadPosition(FMath::Lerp(Position,Target,double(I)/Steps),110)) return false;
        Out=Target;
        return true;
    }
    // A conservative short-horizon traffic check in the proposed lane.
    // Relative positions/velocities are measured along the actual road.
    // Existing road validation and physical sweeps remain mandatory.
    inline bool PassingLaneThreat(double Along,double Across,double RelativeAlong,
        double RelativeAcross,double TargetAlong,double TargetAcross)
    {
        if(!FMath::IsFinite(Along)||!FMath::IsFinite(Across)||
            !FMath::IsFinite(RelativeAlong)||!FMath::IsFinite(RelativeAcross)||
            !FMath::IsFinite(TargetAlong)||!FMath::IsFinite(TargetAcross)||
            TargetAlong<=0)return true;
        // Intersect the time intervals during which the predicted vehicle
        // occupies each axis of the protected lane. Sampling only three
        // instants can miss a fast vehicle crossing between those instants.
        double Enter=0.,Exit=.70;
        const auto Clip=[&](double Position,double Velocity,double Low,double High)
        {
            if(Velocity==0.)return Position>=Low&&Position<=High;
            const double A=(Low-Position)/Velocity,B=(High-Position)/Velocity;
            Enter=FMath::Max(Enter,FMath::Min(A,B));
            Exit=FMath::Min(Exit,FMath::Max(A,B));
            return Enter<=Exit;
        };
        return Clip(Along,RelativeAlong,-500.,TargetAlong+350.)&&
            Clip(Across,RelativeAcross,TargetAcross-270.,TargetAcross+270.);
    }
    inline int32 PreferredPassingSide(double LeftClearance,double RightClearance,double LeadOffset)
    {
        if(!FMath::IsFinite(LeftClearance)||!FMath::IsFinite(RightClearance)||
            !FMath::IsFinite(LeadOffset))return -1;
        // Prefer visibly wider space; in a near tie use the side requiring
        // less lateral travel from the current driving line.
        if(FMath::Abs(LeftClearance-RightClearance)>150.)return LeftClearance>RightClearance?-1:1;
        return LeadOffset>0?-1:LeadOffset<0?1:LeftClearance>=RightClearance?-1:1;
    }
    inline bool CanContinuePass(double Remaining,double Health,double MinimumHealth,double ForwardClearance)
    {
        return FMath::IsFinite(Remaining)&&Remaining>1800&&FMath::IsFinite(Health)&&
            FMath::IsFinite(MinimumHealth)&&Health>MinimumHealth&&
            FMath::IsFinite(ForwardClearance)&&ForwardClearance>=350;
    }
    class FRivalPassingState
    {
        int32 Side=0;
        double Remaining=0;
        double Cooldown=0;
    public:
        void Clear(){Side=0;Remaining=Cooldown=0;}
        int32 GetSide() const{return Side;}
        bool CanStart() const{return Side==0&&Cooldown<=0;}
        void Start(int32 InSide){if(CanStart()&&(InSide==-1||InSide==1)){Side=InSide;Remaining=2.0;}}
        void Stop(){if(Side!=0){Side=0;Remaining=0;Cooldown=.6;}}
        void Advance(double Dt)
        {
            if(!FMath::IsFinite(Dt)||Dt<=0||Dt>.05) return;
            Cooldown=FMath::Max(0.0,Cooldown-Dt);
            if(Side!=0){Remaining-=Dt;if(Remaining<=0)Stop();}
        }
    };
}
