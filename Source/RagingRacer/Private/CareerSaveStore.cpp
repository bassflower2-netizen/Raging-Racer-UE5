#include "CareerSaveStore.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

namespace RagingRacer
{
    namespace
    {
        ESaveStatus ReadValidated(const FString& Path, FCareerProgress& Out, TArray<uint8>& Bytes)
        {
            auto& FM = IFileManager::Get();
            if (!FM.FileExists(*Path)) return ESaveStatus::Missing;
            const int64 Size = FM.FileSize(*Path);
            if (Size < 0) return ESaveStatus::IOError;
            if (Size == 0 || Size > FCareerSaveCodec::MaxBytes) return ESaveStatus::Invalid;
            TArray<uint8> Candidate;
            if (!FFileHelper::LoadFileToArray(Candidate, *Path)) return ESaveStatus::IOError;
            if (!FCareerSaveCodec::Decode(Candidate, Out)) return ESaveStatus::Invalid;
            Bytes = MoveTemp(Candidate);
            return ESaveStatus::Valid;
        }
    }

    ESaveStatus FCareerSaveStore::Load(FCareerProgress& Out, TArray<uint8>& Revision) const
    {
        return ReadValidated(Path, Out, Revision);
    }

    ESaveStatus FCareerSaveStore::Save(const FCareerProgress& Career,
        const TArray<uint8>& ExpectedRevision, TArray<uint8>& NewRevision) const
    {
        auto& FM = IFileManager::Get();
        FCareerProgress Previous;
        TArray<uint8> OldBytes;
        const auto Status = ReadValidated(Path, Previous, OldBytes);
        if (Status != ESaveStatus::Missing && Status != ESaveStatus::Valid) return Status;
        if (OldBytes != ExpectedRevision || (Status == ESaveStatus::Valid &&
            Previous.GetProfileId() != Career.GetProfileId())) return ESaveStatus::Conflict;

        TArray<uint8> Candidate;
        if (!FCareerSaveCodec::Encode(Career, Candidate)) return ESaveStatus::Invalid;
        const FString Directory = FPaths::GetPath(Path);
        if (!Directory.IsEmpty() && !FM.DirectoryExists(*Directory) &&
            !FM.MakeDirectory(*Directory, true)) return ESaveStatus::IOError;
        const FString Temp = Path + TEXT(".tmp");
        const FString Backup = Path + TEXT(".bak");
        const FString BackupTemp = Backup + TEXT(".tmp");
        if (!FFileHelper::SaveArrayToFile(Candidate, *Temp)) return ESaveStatus::IOError;
        FCareerProgress Verify;
        TArray<uint8> Verified;
        if (ReadValidated(Temp, Verify, Verified) != ESaveStatus::Valid || Verified != Candidate)
            return ESaveStatus::IOError;

        // Preserve the last validated primary before attempting replacement.
        if (Status == ESaveStatus::Valid)
        {
            if (!FFileHelper::SaveArrayToFile(OldBytes, *BackupTemp)) return ESaveStatus::IOError;
            TArray<uint8> BackupBytes;
            if (ReadValidated(BackupTemp, Verify, BackupBytes) != ESaveStatus::Valid ||
                BackupBytes != OldBytes || !FM.Move(*Backup, *BackupTemp, true, false))
                return ESaveStatus::IOError;
        }
        else if (FM.FileExists(*Backup))
        {
            // Missing primary with existing backup requires explicit recovery.
            return ESaveStatus::Conflict;
        }
        if (!FM.Move(*Path, *Temp, true, false)) return ESaveStatus::IOError;
        TArray<uint8> Committed;
        if (ReadValidated(Path, Verify, Committed) != ESaveStatus::Valid || Committed != Candidate)
            return ESaveStatus::IOError;
        NewRevision = MoveTemp(Committed);
        return ESaveStatus::Valid;
    }
}
