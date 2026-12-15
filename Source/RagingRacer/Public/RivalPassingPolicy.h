#pragma once
#include "GreyboxCourse.h"
namespace RagingRacer
{
    // Provisional short straight-line passing manoeuvre. No teleportation or bonus grip.
    inline bool CanBeginPass(double Gap,double ClosingSpeed,double Remaining)
    {
        return FMath::IsFinite(Gap)&&FMath::IsFinite(ClosingSpeed)&&FMath::IsFinite(Remaining)&&
            Gap>=350&&Gap<=1400&&ClosingSpeed>=150&&Remaining>=2400;
    }
    inline bool MakePassingTarget(const FGreyboxCourse& Course,const FVector& Position,
        const FVector& Corner,const FVector& Lead,int32 Side,FVector& Out)
    {
        if(Position.ContainsNaN()||Corner.ContainsNaN()||Lead.ContainsNaN()||(Side!=-1&&Side!=1)) return false;
        const FVector Direction=(Corner-Position).GetSafeNormal2D();
        if(Direction.IsNearlyZero()) return false;
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Direction);
        const double Gap=FVector::DotProduct(Lead-Position,Direction);
        const double SideOffset=FVector::DotProduct(Lead-Position,Right)+Side*340;
        const double Advance=FMath::Clamp(Gap*.65,350.0,850.0);
        const FVector Target=Position+Direction*Advance+Right*SideOffset;
        if(FMath::Abs(SideOffset)>650||!Course.IsClearRoadPosition(Target,110)) return false;
        for(int32 I=0;I<=8;++I)
            if(!Course.IsClearRoadPosition(FMath::Lerp(Position,Target,I/8.0),110)) return false;
        Out=Target;
        return true;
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
