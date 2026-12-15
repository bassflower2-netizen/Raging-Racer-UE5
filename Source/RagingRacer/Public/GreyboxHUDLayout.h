#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    inline constexpr int32 GarageRowCount=17;
    struct FGreyboxHUDLayout
    {
        double Scale=1;
        double Width=1280;
        double Height=720;
        int32 VisibleRows=0;
        int32 FirstRow=0;
        static FGreyboxHUDLayout Resolve(double PixelWidth,double PixelHeight,int32 Selection)
        {
            FGreyboxHUDLayout L;
            if (!FMath::IsFinite(PixelWidth)||!FMath::IsFinite(PixelHeight)||PixelWidth<=0||PixelHeight<=0) return L;
            L.Scale=FMath::Min(PixelWidth/1280.0,PixelHeight/720.0);
            L.Width=PixelWidth/L.Scale;
            L.Height=PixelHeight/L.Scale;
            // Garage starts at 335; reserve headers, footer and finish message.
            L.VisibleRows=FMath::Clamp(FMath::FloorToInt((L.Height-483)/24),1,GarageRowCount);
            Selection=FMath::Clamp(Selection,0,GarageRowCount-1);
            L.FirstRow=FMath::Clamp(Selection-L.VisibleRows/2,0,GarageRowCount-L.VisibleRows);
            return L;
        }
        bool Shows(int32 Row) const {return Row>=FirstRow && Row<FirstRow+VisibleRows;}
    };
}
