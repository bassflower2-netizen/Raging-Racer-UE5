#pragma once
#include "CoreMinimal.h"
#include "GreyboxCourse.h"

namespace RagingRacer
{
    enum class EPickupKind : uint8 { Value, Repair, Recharge };
    struct FPickupSlot
    {
        FVector Position;
        EPickupKind Kind;
    };
    inline TArray<FPickupSlot> MakeGreyboxPickupLayout(int32 Seed, const FGreyboxCourse& Course = {})
    {
        // Exclude corners, grid and obstacle clearance volumes.
        TArray<FVector> Slots;
        for (int32 I=0; I<4; ++I)
        {
            for (int32 J=0; J<5; ++J)
            {
                const double Length = I%2==0 ? Course.Width : Course.Height;
                const double Along = Length*(0.16+J*0.17);
                const double Lane = (J%2==0 ? -250 : 250);
                if (I==0 && Along<2500) continue;
                const FVector Candidate=I==0?FVector(Along,Lane,120):
                    I==1?FVector(Course.Width+Lane,Along,120):
                    I==2?FVector(Course.Width-Along,Course.Height+Lane,120):
                    FVector(Lane,Course.Height-Along,120);
                if (Course.IsClearRoadPosition(Candidate,170)) Slots.Add(Candidate);
                else
                {
                    const FVector Centerline=I==0||I==2?FVector(Candidate.X,I==0?0:Course.Height,120):
                        FVector(I==1?Course.Width:0,Candidate.Y,120);
                    if (Course.IsClearRoadPosition(Centerline,170)) Slots.Add(Centerline);
                }
            }
        }
        FRandomStream RNG(Seed);
        TArray<FPickupSlot> Result;
        for (int32 I=0; I<12 && !Slots.IsEmpty(); ++I)
        {
            const int32 Pick = RNG.RandRange(0,Slots.Num()-1);
            Result.Add({Slots[Pick],static_cast<EPickupKind>(I%3)});
            Slots.RemoveAtSwap(Pick);
        }
        return Result;
    }
}
