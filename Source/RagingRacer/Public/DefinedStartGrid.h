#pragma once
#include "TrackRoadGeometry.h"

namespace RagingRacer
{
    // Defined-course grid relative to the first gate, in centimetres.
    // 110 cm pawn radius + 50 cm wall half-thickness + 40 cm margin.
    inline bool BuildDefinedStartGrid(const FTrackDefinition& Definition,
        const FTrackRoadPlan& Road,TArray<FVector>& Out)
    {
        const auto Gates=Definition.Gates();
        if(Gates.IsEmpty() || !Gates[0].IsValid())return false;
        const auto& Gate=Gates[0];
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Gate.Forward);
        TArray<FVector> Grid={Gate.Center-Gate.Forward*400.0};
        for(int32 I=0;I<3;++I)
            Grid.Add(Gate.Center-Gate.Forward*(800.0+350.0*I)+Right*((I-1)*180.0));
        for(int32 I=0;I<Grid.Num();++I)
        {
            if(!IsInsideRoad(Road,Grid[I],200.0))return false;
            for(int32 J=0;J<I;++J)
                if(FVector::DistSquared2D(Grid[I],Grid[J])<FMath::Square(260.0))return false;
            // Each initial straight-line approach must cross the actual gate
            // and remain in the drivable road, with the same clearance.
            double Alpha=0;
            const FVector End=Grid[I]+Gate.Forward*2000.0;
            if(!Gate.Sweep(Grid[I],End,true,Alpha))return false;
            for(int32 Step=0;Step<=20;++Step)
                if(!IsInsideRoad(Road,FMath::Lerp(Grid[I],End,Alpha*Step/20.0),200.0))return false;
        }
        Out=MoveTemp(Grid);
        return true;
    }
}
