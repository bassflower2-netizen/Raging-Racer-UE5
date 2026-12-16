#pragma once
#include "PrototypeWorldScenery.h"
namespace RagingRacer
{
    inline constexpr int32 SceneryMotionLimit=12;
    struct FSceneryMotion
    {
        int32 PartIndex;
        FSceneryPart Base;
        double HeightVariation,Period,Phase;
    };
    // Animate only self-contained decorative surfaces, vegetation and caps.
    // Preserve each object's XY footprint and bottom height. No new mesh
    // instances, no collision changes, no moving geological formations.
    inline double SceneryHeightVariation(ESceneryTheme Theme,const FSceneryPart& P)
    {
        using T=ESceneryTheme;using S=ESceneryShape;
        if(Theme==T::Swamp&&P.Shape==S::Box)return .09;
        if(Theme==T::Volcano&&P.Shape==S::Sphere&&P.Tint==1)return .16;
        if(Theme==T::Ocean&&P.Shape==S::Sphere&&!P.Landmark)return .12;
        if(Theme==T::Acid&&P.Shape==S::Sphere&&P.Tint==1)return .15;
        if(Theme==T::Fungi&&P.Shape==S::Sphere&&P.Tint==1)return .08;
        return 0.;
    }
    inline bool BuildSceneryMotionPlan(const FWorldScenery& Scenery,TArray<FSceneryMotion>& Out)
    {
        if(Scenery.Parts.Num()>SceneryPartLimit)return false;
        TArray<int32> Candidates;
        for(int32 I=0;I<Scenery.Parts.Num();++I)
        {
            const auto& P=Scenery.Parts[I];
            if(SceneryHeightVariation(Scenery.Theme,P)>0&& !P.Center.ContainsNaN()&&!P.Size.ContainsNaN()&&
                P.Size.X>0&&P.Size.Y>0&&P.Size.Z>0&&FMath::IsFinite(P.Yaw))Candidates.Add(I);
        }
        TArray<FSceneryMotion> Plan;
        const int32 Count=FMath::Min(Candidates.Num(),SceneryMotionLimit);
        for(int32 J=0;J<Count;++J)
        {
            const int32 I=Candidates[(J*Candidates.Num())/Count];
            const auto& P=Scenery.Parts[I];
            Plan.Add({I,P,SceneryHeightVariation(Scenery.Theme,P),6.+double(I%5),double(I%17)/17.});
        }
        Out=MoveTemp(Plan);return true;
    }
    inline bool SampleSceneryMotion(const FSceneryMotion& Motion,double Time,FSceneryPart& Out)
    {
        if(!FMath::IsFinite(Time)||Time<0||!FMath::IsFinite(Motion.Period)||Motion.Period<6||
            !FMath::IsFinite(Motion.Phase)||!FMath::IsFinite(Motion.HeightVariation)||
            Motion.HeightVariation<0||Motion.HeightVariation>.16||
            Motion.Base.Center.ContainsNaN()||Motion.Base.Size.ContainsNaN()||Motion.Base.Size.Z<=0)return false;
        const double Wave=FMath::Sin(2*PI*(FMath::Fmod(Time,Motion.Period)/Motion.Period+Motion.Phase));
        FSceneryPart Pose=Motion.Base;
        Pose.Size.Z*=1.+Motion.HeightVariation*Wave;
        Pose.Center.Z+=(Pose.Size.Z-Motion.Base.Size.Z)*.5;
        Out=Pose;return true;
    }
}
