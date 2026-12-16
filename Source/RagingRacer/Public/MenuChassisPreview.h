#pragma once
#include "PrototypeChassisVisual.h"
namespace RagingRacer
{
    // Top-down schematic projected from the existing chassis catalog.
    // Order by height so roof elements cover the hull, not vice versa.
    struct FMenuChassisPart
    {
        double X,Y,W,H,Z;
        FVector Color;
        bool Round;
    };
    inline bool BuildMenuChassisPreview(const FString& Vehicle,TArray<FMenuChassisPart>& Out)
    {
        FPrototypeChassis C;
        if(!BuildPrototypeChassis(Vehicle,C))return false;
        TArray<FMenuChassisPart> Parts;
        using K=EChassisColor;using R=EChassisRole;
        for(const auto& P:C.Parts)
        {
            if(P.Role==R::Marker||P.Role==R::WheelStripe||P.Role==R::TrackStripe)continue;
            FVector Color=C.MainColor;
            switch(P.Color)
            {
                case K::Accent:Color=C.AccentColor;break;
                case K::Dark:Color={.10,.12,.15};break;
                case K::Glass:Color={.16,.35,.47};break;
                case K::Metal:Color={.57,.62,.68};break;
                case K::Headlamp:Color={.92,.96,1.};break;
                case K::Taillamp:Color={.95,.055,.025};break;
                default:break;
            }
            double Length=P.Size.X,Width=P.Size.Y;
            if(FMath::Abs(P.Pitch)>45)Length=P.Size.Z;
            if(FMath::Abs(P.Roll)>45)Width=P.Size.Z;
            // Fit to a common 260 cm square. Nose points toward the top.
            const FMenuChassisPart V{.5+P.Location.Y/260.,.5-P.Location.X/260.,Width/260.,Length/260.,P.Location.Z,Color,
                P.Shape==EChassisShape::Sphere||(P.Shape==EChassisShape::Cylinder&&FMath::Abs(P.Roll)<45&&FMath::Abs(P.Pitch)<45)};
            if(V.X-V.W*.5<0||V.X+V.W*.5>1||V.Y-V.H*.5<0||V.Y+V.H*.5>1)return false;
            Parts.Add(V);
        }
        // Stable insertion sort: deterministic even at equal height.
        for(int32 I=1;I<Parts.Num();++I)
            for(int32 J=I;J>0&&Parts[J].Z<Parts[J-1].Z;--J)Parts.Swap(J,J-1);
        Out=MoveTemp(Parts);return !Out.IsEmpty();
    }
    inline FVector MenuWorldColor(int32 Index)
    {
        const FVector C[]={{.81,.49,.20},{.57,.83,.98},{.37,.52,.21},{.93,.23,.09},
            {.18,.68,.78},{.57,.73,.93},{.65,.83,.18},{.59,.42,.33},{.63,.32,.69},{.80,.43,.23},{.67,.70,.76},{.58,.33,.79}};
        return C[FMath::Clamp(Index,0,11)];
    }
}
