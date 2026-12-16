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
    inline FTrackDefinition MakeBogPrototype()
    {
        FTrackDefinition D;
        // Broad start, winding marsh perimeter and narrow causeway.
        D.Initialize({FVector(0,0,120),FVector(7000,0,120),FVector(11500,2500,120),
            FVector(12500,8000,120),FVector(8500,11500,120),FVector(3500,10000,120),
            FVector(-2500,13500,120),FVector(-6500,8500,120),FVector(-4500,3000,120)},
            {800,700,550,550,650,650,500,700,800},{2000,9500,15000,19500,24500,31000,36500,42500});
        return D;
    }
    inline FTrackDefinition MakeVulcanisPrototype()
    {
        FTrackDefinition D;
        // Broad opening straight and an asymmetric volcanic perimeter.
        D.Initialize({FVector(0,0,120),FVector(9000,0,120),FVector(14500,3500,120),
            FVector(15500,9500,120),FVector(10000,15000,120),FVector(3000,16000,120),
            FVector(-4500,11500,120),FVector(-5500,5000,120)},
            {850,800,650,650,800,700,600,850},{2000,12000,18500,25000,32000,39000,47000,55000});
        return D;
    }
    inline FTrackDefinition MakePelagiaPrototype()
    {
        FTrackDefinition D;
        // Wide lagoon straight, island bends and a narrower return causeway.
        D.Initialize({FVector(0,0,120),FVector(10000,0,120),FVector(15500,4000,120),
            FVector(18000,10500,120),FVector(13000,16000,120),FVector(6000,19000,120),
            FVector(-2500,16000,120),FVector(-8500,8500,120),FVector(-5000,3500,120)},
            {900,850,900,700,850,950,800,600,850},{2000,13400,20300,27500,35000,43300,52600,60500,66600});
        return D;
    }
    inline FTrackDefinition MakeAeolusPrototype()
    {
        FTrackDefinition D;
        // Broad windward straights and a narrower return between island bends.
        D.Initialize({FVector(0,0,120),FVector(11500,0,120),FVector(17500,5000,120),
            FVector(20500,12500,120),FVector(16000,19500,120),FVector(9000,23000,120),
            FVector(1500,20000,120),FVector(-6000,22000,120),FVector(-12000,14000,120),
            FVector(-8000,5500,120)},
            {950,850,900,750,850,700,700,900,650,850},
            {2000,15400,23350,31550,39600,47600,55500,64400,74100,83600});
        return D;
    }
    inline FTrackDefinition MakeCorrosiaPrototype()
    {
        FTrackDefinition D;
        // Acid basin perimeter and a recessed industrial return bend.
        D.Initialize({FVector(0,0,120),FVector(10000,0,120),FVector(16000,4500,120),
            FVector(17000,12000,120),FVector(12500,17500,120),FVector(5000,15000,120),
            FVector(0,20500,120),FVector(-8500,18000,120),FVector(-13000,10000,120),
            FVector(-7000,3500,120)},
            {900,800,850,750,850,750,800,900,700,850},
            {2000,13750,21300,28600,36100,43800,51900,61000,70000,78300});
        return D;
    }
    inline FTrackDefinition MakeBaryonPrototype()
    {
        FTrackDefinition D;
        // Long heavy-gravity plateau and a recessed, narrower return through the basin.
        D.Initialize({FVector(0,0,120),FVector(12000,0,120),FVector(20000,6000,120),
            FVector(23000,15000,120),FVector(18000,23000,120),FVector(9000,26000,120),
            FVector(2000,21000,120),FVector(-7000,25000,120),FVector(-14500,17000,120),
            FVector(-11000,6500,120)},
            {950,900,1000,800,850,700,750,900,700,850},
            {2000,17000,26750,36200,45650,54700,63900,74350,85350,97300});
        return D;
    }
    inline FTrackDefinition MakeMyceliaPrototype()
    {
        FTrackDefinition D;
        // Fungal forest perimeter with a recessed inner bend.
        D.Initialize({FVector(0,0,120),FVector(10500,0,120),FVector(17000,5500,120),
            FVector(18000,13500,120),FVector(11000,20500,120),FVector(4500,17000,120),
            FVector(-2500,23500,120),FVector(-11000,20000,120),FVector(-14500,10500,120),
            FVector(-7500,3500,120)},
            {950,900,850,900,800,850,900,800,750,900},
            {2000,14750,23050,32000,40650,49150,58500,68150,78150,87250});
        return D;
    }
    inline FTrackDefinition MakeRubiconPrototype()
    {
        FTrackDefinition D;
        // Long canyon approach, recessed ravine bend and a winding return.
        D.Initialize({FVector(0,0,120),FVector(13000,0,120),FVector(22000,4000,120),
            FVector(26000,11500,120),FVector(22500,19000,120),FVector(14000,21500,120),
            FVector(7500,17000,120),FVector(0,23500,120),FVector(-10000,21000,120),
            FVector(-15000,12500,120),FVector(-9000,5000,120)},
            {950,900,850,750,850,700,750,900,800,700,850},
            {2000,17900,27100,35500,44050,52450,61350,71450,81550,91300,101250});
        return D;
    }
    inline FTrackDefinition MakeSelenePrototype()
    {
        FTrackDefinition D;
        // Broad lunar approach, crater rim and offset return through the basin.
        D.Initialize({FVector(0,0,120),FVector(14000,0,120),FVector(21000,6500,120),
            FVector(27000,14000,120),FVector(22000,24500,120),FVector(12500,28000,120),
            FVector(4500,22000,120),FVector(-6500,27500,120),FVector(-16000,22000,120),
            FVector(-19500,13000,120),FVector(-10500,4500,120)},
            {1000,950,900,850,900,800,850,950,850,800,900},
            {2000,18800,28350,39000,49850,59900,71050,82700,93000,104000,115950});
        return D;
    }
    inline FTrackDefinition MakeAethelgardPrototype()
    {
        FTrackDefinition D;
        // Expressway, clipped city corners and an orthogonal industrial detour.
        D.Initialize({FVector(0,0,120),FVector(21000,0,120),FVector(26000,5000,120),
            FVector(26000,16500,120),FVector(21000,21500,120),FVector(13000,21500,120),
            FVector(13000,30000,120),FVector(1000,30000,120),FVector(-5000,24000,120),
            FVector(-15000,24000,120),FVector(-15000,8000,120),FVector(-7000,0,120)},
            {1100,950,900,850,750,650,950,850,800,900,850,1000},
            {2000,24550,33800,43100,50650,58900,69150,79400,88600,101650,115300,124450});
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
            else if(Part==TEXT("DefinedWorld=P03"))Candidate=TEXT("P03");
            else if(Part==TEXT("DefinedWorld=P04"))Candidate=TEXT("P04");
            else if(Part==TEXT("DefinedWorld=P05"))Candidate=TEXT("P05");
            else if(Part==TEXT("DefinedWorld=P06"))Candidate=TEXT("P06");
            else if(Part==TEXT("DefinedWorld=P07"))Candidate=TEXT("P07");
            else if(Part==TEXT("DefinedWorld=P08"))Candidate=TEXT("P08");
            else if(Part==TEXT("DefinedWorld=P09"))Candidate=TEXT("P09");
            else if(Part==TEXT("DefinedWorld=P10"))Candidate=TEXT("P10");
            else if(Part==TEXT("DefinedWorld=P11"))Candidate=TEXT("P11");
            else if(Part==TEXT("DefinedWorld=P12"))Candidate=TEXT("P12");
            if(!Candidate.IsEmpty())
            {
                if(!World.IsEmpty()&&World!=Candidate)return {};
                World=Candidate;
            }
        }
        return World;
    }
    // Only the generated demo map defaults to Desert. Explicit options,
    // including conflicting selections, retain the previous resolver behavior.
    inline FString ResolveLaunchWorld(const FString& Options,bool Career,const FString& MapPackage)
    {
        if(!Career && MapPackage==TEXT("/Game/Maps/FirstPlayableGenerated")
            && !Options.Contains(TEXT("DefinedWorld="),ESearchCase::IgnoreCase)
            && !Options.Contains(TEXT("DesertPrototype="),ESearchCase::IgnoreCase))
            return TEXT("P01");
        return ResolveDefinedWorldOption(Options,Career);
    }
    inline bool ResolveDefinedWorld(const FString& World,FTrackDefinition& Out)
    {
        FTrackDefinition D;
        if(World==TEXT("P01"))D=MakeDesertPrototype();
        else if(World==TEXT("P02"))D=MakeGlaciesPrototype();
        else if(World==TEXT("P03"))D=MakeBogPrototype();
        else if(World==TEXT("P04"))D=MakeVulcanisPrototype();
        else if(World==TEXT("P05"))D=MakePelagiaPrototype();
        else if(World==TEXT("P06"))D=MakeAeolusPrototype();
        else if(World==TEXT("P07"))D=MakeCorrosiaPrototype();
        else if(World==TEXT("P08"))D=MakeBaryonPrototype();
        else if(World==TEXT("P09"))D=MakeMyceliaPrototype();
        else if(World==TEXT("P10"))D=MakeRubiconPrototype();
        else if(World==TEXT("P11"))D=MakeSelenePrototype();
        else if(World==TEXT("P12"))D=MakeAethelgardPrototype();
        else return false;
        FTrackRoadPlan Plan;
        if(!BuildTrackRoadPlan(D,Plan))return false;
        Out=MoveTemp(D);return true;
    }
}
