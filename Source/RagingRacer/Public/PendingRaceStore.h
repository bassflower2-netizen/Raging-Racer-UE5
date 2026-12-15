#pragma once
#include "PendingRaceCodec.h"
#include "CareerSaveStore.h"

namespace RagingRacer
{
    // One journal per local career. Serialized single-process access required.
    class RAGINGRACER_API FPendingRaceStore
    {
        FString Path;
    public:
        explicit FPendingRaceStore(const FString& CareerPath) : Path(CareerPath + TEXT(".pending")) {}
        ESaveStatus Load(FPendingRaceRecord& Out) const;
        ESaveStatus Stage(const FPendingRaceRecord& Record) const;
        // Caller must supply the validated persisted career, not unsaved progress.
        ESaveStatus ClearSettled(const FCareerProgress& PersistedCareer) const;
    };
}
