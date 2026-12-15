#pragma once
#include "CareerSaveCodec.h"

namespace RagingRacer
{
    enum class ESaveStatus : uint8 { Missing, Valid, Invalid, IOError, Conflict };
    // Single-process local store; caller serializes access. Expected bytes are
    // the exact previously loaded file, not a re-encoded unordered snapshot.
    class RAGINGRACER_API FCareerSaveStore
    {
        FString Path;
    public:
        explicit FCareerSaveStore(const FString& InPath) : Path(InPath) {}
        ESaveStatus Load(FCareerProgress& Out, TArray<uint8>& Revision) const;
        ESaveStatus LoadBackup(FCareerProgress& Out, TArray<uint8>& Revision) const;
        // Explicit recovery only; expected backup revision must match the inspected copy.
        ESaveStatus RecoverBackup(const TArray<uint8>& ExpectedBackup, FCareerProgress& Out, TArray<uint8>& Revision) const;
        ESaveStatus Save(const FCareerProgress& Career, const TArray<uint8>& ExpectedRevision,
                         TArray<uint8>& NewRevision) const;
    };
}
