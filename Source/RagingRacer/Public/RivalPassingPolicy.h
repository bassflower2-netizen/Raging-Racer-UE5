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
    // Keep an already selected opponent until our hull is ahead of it.
    // Initial acquisition retains the narrow forward-lane envelope; the
    // committed pass can follow the same opponent alongside, not a new one.
    inline bool PassingLeadInRange(double Gap,double Across,double Height,bool Continuing)
    {
        return FMath::IsFinite(Gap)&&FMath::IsFinite(Across)&&FMath::IsFinite(Height)&&
            FMath::Abs(Height)<180.&&Gap<1401.&&
            (Continuing?(Gap>-350.&&FMath::Abs(Across)<=650.):(Gap>0.&&FMath::Abs(Across)<270.));
    }
    inline bool BuildPassingLaneTarget(const FVector& Position,const FVector& Direction,
        const FVector& Lead,int32 Side,bool Continuing,FVector& Out)
    {
        if(Position.ContainsNaN()||Direction.ContainsNaN()||Lead.ContainsNaN()||(Side!=-1&&Side!=1)||
            FMath::Abs(Direction.Z)>.001||FMath::Abs(Direction.SizeSquared2D()-1.)>.001)return false;
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Direction);
        const FVector Relative=Lead-Position;
        const double Gap=FVector::DotProduct(Relative,Direction);
        const double Lateral=FVector::DotProduct(Relative,Right);
        if(!PassingLeadInRange(Gap,Lateral,Relative.Z,Continuing))return false;
        const double Offset=Lateral+Side*340.;
        if(FMath::Abs(Offset)>650.)return false;
        // Once alongside, keep a short target ahead in the existing lane.
        const double Advance=FMath::Clamp(Gap*.65,350.,850.);
        Out=Position+Direction*Advance+Right*Offset;
        return !Out.ContainsNaN();
    }
    inline bool MakePassingTarget(const FGreyboxCourse& Course,const FVector& Position,
        const FVector& Corner,const FVector& Lead,int32 Side,FVector& Out,bool Continuing=false)
    {
        if(Corner.ContainsNaN())return false;
        const FVector Direction=(Corner-Position).GetSafeNormal2D();
        FVector Target;
        if(!BuildPassingLaneTarget(Position,Direction,Lead,Side,Continuing,Target)||
            !Course.IsClearRoadPosition(Target,110))return false;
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
    // The target lane is anchored to the current road-space position, not
    // to the lateral velocity of our own car. For the selected lead, forecast
    // its actual lateral motion into that lane, and separately protect against
    // imminent hull contact along the current relative trajectory. Other
    // traffic still uses the original conservative rectangular forecast.
    inline bool PassingCommittedLeadThreat(double Along,double Across,double RelativeAlong,
        double RelativeAcross,double LeadAcrossVelocity,double TargetAlong,double TargetAcross)
    {
        if(!FMath::IsFinite(Along)||!FMath::IsFinite(Across)||!FMath::IsFinite(RelativeAlong)||
            !FMath::IsFinite(RelativeAcross)||!FMath::IsFinite(LeadAcrossVelocity)||
            !FMath::IsFinite(TargetAlong)||!FMath::IsFinite(TargetAcross)||TargetAlong<=0.)return true;
        constexpr double Window=.70,Clearance=270.;
        const double SpeedSq=RelativeAlong*RelativeAlong+RelativeAcross*RelativeAcross;
        const double Dot=Along*RelativeAlong+Across*RelativeAcross;
        if(!FMath::IsFinite(SpeedSq)||!FMath::IsFinite(Dot))return true;
        const double T=SpeedSq>0.?FMath::Clamp(-Dot/SpeedSq,0.,Window):0.;
        const double X=Along+RelativeAlong*T,Y=Across+RelativeAcross*T;
        const double SeparationSq=X*X+Y*Y;
        if(!FMath::IsFinite(SeparationSq)||SeparationSq<=Clearance*Clearance)return true;
        return PassingLaneThreat(Along,Across,RelativeAlong,LeadAcrossVelocity,TargetAlong,TargetAcross);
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
        FGuid LeadId;
        double Remaining=0;
        double Cooldown=0;
    public:
        void Clear(){Side=0;LeadId=FGuid{};Remaining=Cooldown=0;}
        int32 GetSide() const{return Side;}
        const FGuid& GetLeadId() const{return LeadId;}
        bool CanStart() const{return Side==0&&Cooldown<=0;}
        bool AcceptsLead(const FGuid& Id,double Gap,double Across,double Height) const
        {
            return Id.IsValid()&&(Side==0||Id==LeadId)&&PassingLeadInRange(Gap,Across,Height,Side!=0);
        }
        void Start(int32 InSide,const FGuid& Id)
        {
            if(CanStart()&&Id.IsValid()&&(InSide==-1||InSide==1)){Side=InSide;LeadId=Id;Remaining=2.0;}
        }
        void Stop(){if(Side!=0){Side=0;LeadId=FGuid{};Remaining=0;Cooldown=.6;}}
        void Advance(double Dt)
        {
            if(!FMath::IsFinite(Dt)||Dt<=0||Dt>.05) return;
            Cooldown=FMath::Max(0.0,Cooldown-Dt);
            if(Side!=0){Remaining-=Dt;if(Remaining<=0)Stop();}
        }
    };
}
