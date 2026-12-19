#pragma once
#include "GreyboxCourse.h"
namespace RagingRacer
{
    // Provisional early defensive line choice; never steer into an alongside car.
    inline bool CanDefendLine(int32 Rank,double Health,double Gap,double Closing,double Remaining)
    {
        return Rank==1 && FMath::IsFinite(Health) && Health>=.45 && Health<=1. &&
            FMath::IsFinite(Gap)&&Gap>=650&&Gap<=1800 &&
            FMath::IsFinite(Closing)&&Closing>=100 &&
            FMath::IsFinite(Remaining)&&Remaining>=2600;
    }
    inline bool MakeDefensiveTarget(const FGreyboxCourse& Course,const FVector& Position,
        const FVector& Corner,int32 Side,FVector& Out)
    {
        if(Position.ContainsNaN()||Corner.ContainsNaN()||(Side!=-1&&Side!=1)) return false;
        const FVector Direction=(Corner-Position).GetSafeNormal2D();
        if(Direction.IsNearlyZero()) return false;
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Direction);
        const FVector Target=Position+Direction*850+Right*(Side*180);
        const double Distance=FVector::Dist2D(Position,Target);
        if(!FMath::IsFinite(Distance)||Distance>3200.)return false;
        const int32 Steps=FMath::Max(1,FMath::CeilToInt(Distance/50.));
        for(int32 I=0;I<=Steps;++I)
            if(!Course.IsClearRoadPosition(FMath::Lerp(Position,Target,double(I)/Steps),130)) return false;
        for(const auto& Gate:Course.Gates())
            if(FVector::DotProduct(Position-Gate.Center,Gate.Forward)<0 &&
               FVector::DotProduct(Target-Gate.Center,Gate.Forward)>=0) return false;
        Out=Target;
        return true;
    }
    // Two validated waypoints keep a racer on its chosen side until it
    // has passed the danger, rather than immediately returning to center.
    struct FRivalHazardDetourPlan
    {
        FVector Entry=FVector::ZeroVector,Exit=FVector::ZeroVector,Forward=FVector::ZeroVector;
    };
    template<typename ClearChord>
    inline bool FindRivalHazardDetour(const FVector& Position,const FVector& Forward,double Remaining,
        double LeftClearance,double RightClearance,ClearChord&& IsClear,FRivalHazardDetourPlan& Out)
    {
        if(Position.ContainsNaN()||Forward.ContainsNaN()||FMath::Abs(Forward.SizeSquared2D()-1.)>.001||
            !FMath::IsFinite(Remaining)||Remaining<2400.||
            !FMath::IsFinite(LeftClearance)||!FMath::IsFinite(RightClearance))return false;
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Forward);
        const int32 Preferred=LeftClearance>=RightClearance?-1:1;
        for(int32 Side:{Preferred,-Preferred})
        {
            if((Side<0?LeftClearance:RightClearance)<700.)continue;
            for(double Offset:{450.,600.})
            {
                const FVector Entry=Position+Forward*650.+Right*(Side*Offset);
                const FVector Exit=Position+Forward*1700.+Right*(Side*Offset);
                if(IsClear(Position,Entry)&&IsClear(Entry,Exit))
                {
                    Out={Entry,Exit,Forward};return true;
                }
            }
        }
        return false;
    }
    class FRivalHazardDetourState
    {
        FRivalHazardDetourPlan Plan;
        double Remaining=0.;
        bool bExit=false;
        bool Reached(const FVector& Position,const FVector& Point) const
        {
            return FVector::DistSquared2D(Position,Point)<=FMath::Square(150.)||
                FVector::DotProduct(Position-Point,Plan.Forward)>=0.;
        }
    public:
        void Clear(){Remaining=0.;bExit=false;}
        bool IsActive() const{return Remaining>0.;}
        bool IsOnExit() const{return bExit;}
        const FVector& Target() const{return bExit?Plan.Exit:Plan.Entry;}
        const FVector& Exit() const{return Plan.Exit;}
        void Start(const FRivalHazardDetourPlan& InPlan){Plan=InPlan;Remaining=2.5;bExit=false;}
        void Advance(const FVector& Position,double Dt)
        {
            if(!IsActive())return;
            if(Position.ContainsNaN()||!FMath::IsFinite(Dt)||Dt<0.||Dt>.05){Clear();return;}
            Remaining-=Dt;
            if(Remaining<=UE_SMALL_NUMBER){Clear();return;}
            if(!bExit&&Reached(Position,Plan.Entry))bExit=true;
            if(bExit&&Reached(Position,Plan.Exit))Clear();
        }
        // Keep the remaining path inside the currently validated straight.
        // Rechecking both legs prevents a newly placed trap, a moving car or
        // a missed gate from leaving an obsolete waypoint in control.
        template<typename ClearChord>
        bool Update(const FVector& Position,const FVector& Forward,double Horizon,
            double Left,double Right,double Dt,bool Eligible,bool HazardAhead,ClearChord&& IsClear)
        {
            if(!Eligible||Position.ContainsNaN()||Forward.ContainsNaN()||
                FMath::Abs(Forward.SizeSquared2D()-1.)>.001||!FMath::IsFinite(Horizon)||Horizon<=0.||
                !FMath::IsFinite(Dt)||Dt<0.||Dt>.05)
            {
                Clear();
                return false;
            }
            Advance(Position,Dt);
            if(IsActive())
            {
                const double ExitAhead=FVector::DotProduct(Plan.Exit-Position,Forward);
                if(FVector::DotProduct(Forward,Plan.Forward)<.995||ExitAhead<=0.||ExitAhead>Horizon||
                    !IsClear(Position,Target())||(!bExit&&!IsClear(Plan.Entry,Plan.Exit)))Clear();
            }
            if(!IsActive()&&HazardAhead)
            {
                FRivalHazardDetourPlan Candidate;
                if(FindRivalHazardDetour(Position,Forward,Horizon,Left,Right,IsClear,Candidate))Start(Candidate);
            }
            return IsActive();
        }
    };
    class FRivalDefenseState
    {
        int32 Side=0;
        double Time=0,Cooldown=0;
    public:
        void Clear(){Side=0;Time=Cooldown=0;}
        bool CanStart() const{return Side==0&&Cooldown<=0;}
        int32 GetSide() const{return Side;}
        void Start(int32 S){if(CanStart()&&(S==-1||S==1)){Side=S;Time=.65;}}
        void Stop(){if(Side){Side=0;Time=0;Cooldown=2.0;}}
        void Advance(double Dt)
        {
            if(!FMath::IsFinite(Dt)||Dt<=0||Dt>.05) return;
            Cooldown=FMath::Max(0.0,Cooldown-Dt);
            if(Side){Time-=Dt;if(Time<=0)Stop();}
        }
    };
}
