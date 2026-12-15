#pragma once
#include "DesertPrototype.h"
namespace RagingRacer
{
    inline FTrackDefinition MakeGlaciesPrototype()
    {
        FTrackDefinition D;
        // Longer opening straight, alternating sweeping and tighter turns.
        D.Initialize({FVector(0,0,120),FVector(8000,0,120),FVector(12000,3000,120),
            FVector(14000,8500,120),FVector(10000,13000,120),FVector(4000,14500,120),
            FVector(-2500,10500,120),FVector(-4500,4500,120)},
            {800,800,550,550,800,750,600,800},{2000,10000,15500,21500,28000,36000,42500});
        return D;
    }
    inline FString ResolveDefinedWorldOption(const FString& Options,bool Career)
    {
        if(Career)return {};
        TArray<FString> Parts;
        Options.ParseIntoArray(Parts,TEXT("?"),true);
        FString World;
        for(const auto& Part:Parts)
        {
            FString Candidate;
            if(Part==TEXT("DesertPrototype=1"))Candidate=TEXT("P01");
            else if(Part==TEXT("DefinedWorld=P01"))Candidate=TEXT("P01");
            else if(Part==TEXT("DefinedWorld=P02"))Candidate=TEXT("P02");
            if(!Candidate.IsEmpty())
            {
                if(!World.IsEmpty()&&World!=Candidate)return {};
                World=Candidate;
            }
        }
        return World;
    }
    inline bool ResolveDefinedWorld(const FString& World,FTrackDefinition& Out)
    {
        FTrackDefinition D;
        if(World==TEXT("P01"))D=MakeDesertPrototype();
        else if(World==TEXT("P02"))D=MakeGlaciesPrototype();
        else return false;
        FTrackRoadPlan Plan;
        if(!BuildTrackRoadPlan(D,Plan))return false;
        Out=MoveTemp(D);return true;
    }
}
