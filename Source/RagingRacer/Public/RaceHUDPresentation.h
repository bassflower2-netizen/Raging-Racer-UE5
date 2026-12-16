#pragma once
#include "GreyboxHUDLayout.h"
#include "CombatHUDReadout.h"
namespace RagingRacer
{
    struct FRaceHUDRect
    {
        double X,Y,W,H;
        bool Fits(double Width,double Height)const
        {return X>=0&&Y>=0&&W>0&&H>0&&X+W<=Width&&Y+H<=Height;}
        bool Overlaps(const FRaceHUDRect& B)const
        {return X<B.X+B.W&&X+W>B.X&&Y<B.Y+B.H&&Y+H>B.Y;}
    };
    struct FRaceHUDPresentation
    {
        FRaceHUDRect Race,Map,Checkpoint,Conditions,Actions[4];
        static FRaceHUDPresentation Build(const FGreyboxHUDLayout& L)
        {
            const double W=L.Width,H=L.Height,Card=(W-60)/4;
            FRaceHUDPresentation R{{12,12,320,186},{W-260,92,248,238},{W-260,12,248,68},
                {12,210,320,212},{}};
            for(int32 I=0;I<4;++I)R.Actions[I]={12+I*(Card+12),H-108,Card,88};
            return R;
        }
    };
    inline double RaceHUDSpeedKmh(double SpeedCmPerSecond)
    {return FMath::IsFinite(SpeedCmPerSecond)?FMath::Max(0.,SpeedCmPerSecond)*.036:0.;}
    enum class EHUDHealthBand:uint8 { Critical, Warning, Healthy };
    inline EHUDHealthBand HUDHealthBand(double Health,double Maximum)
    {
        const double F=FCombatHUDReadout::Fraction(Health,Maximum);
        return F<=.25?EHUDHealthBand::Critical:F<=.5?EHUDHealthBand::Warning:EHUDHealthBand::Healthy;
    }
}
