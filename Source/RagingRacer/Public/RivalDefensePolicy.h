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
