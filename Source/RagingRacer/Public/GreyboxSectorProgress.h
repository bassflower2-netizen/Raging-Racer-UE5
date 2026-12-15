#pragma once
#include "GreyboxCourse.h"
namespace RagingRacer
{
    inline bool TrySectorFraction(const FGreyboxCourse& C,int64 Progress,int32 NextGate,const FVector& Position,double& Out)
    {
        return C.IsClearRoadPosition(Position,0)&&C.MakeTrackDefinition().SectorFraction(Progress,NextGate,Position,Out);
    }
}
