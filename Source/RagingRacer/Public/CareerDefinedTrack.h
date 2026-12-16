#pragma once
#include "GreyboxCareerAccess.h"
#include "DefinedWorldCatalog.h"
namespace RagingRacer
{
    // Geometry is resolved from the authorized career selection, never URL or
    // demo menu state. Failure leaves the previous output unchanged.
    inline bool ResolveCareerDefinedTrack(const FCareerProgress& Career,const FString& World,
        const FString& Vehicle,FTrackDefinition& Out)
    {
        if(!CanEnterGreyboxCareer(Career,World,Vehicle))return false;
        return ResolveDefinedWorld(World,Out);
    }
}
