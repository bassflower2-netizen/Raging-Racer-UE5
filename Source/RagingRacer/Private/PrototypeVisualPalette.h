#pragma once
#include "Components/MeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

namespace RagingRacer
{
    // Provisional visual palette only. Uses the engine's existing parameterized
    // basic-shape material; no external asset or runtime shader creation.
    // Leave the original material intact when a color parameter is unavailable.
    inline bool TintPrototypeMesh(UMeshComponent* Mesh,int32 Slot,const FLinearColor& Color,UMaterialInterface* Parent=nullptr)
    {
        if(!IsValid(Mesh))return false;
        UMaterialInterface* Base=Parent?Parent:Mesh->GetMaterial(Slot);
        if(!IsValid(Base))return false;
        TArray<FMaterialParameterInfo> Infos;
        TArray<FGuid> Ids;
        Base->GetAllVectorParameterInfo(Infos,Ids);
        FName Parameter=NAME_None;
        for(const FName Candidate:{FName(TEXT("Color")),FName(TEXT("BaseColor")),FName(TEXT("Base Color")),FName(TEXT("Tint"))})
        {
            for(const auto& Info:Infos)
                if(Info.Name==Candidate){Parameter=Candidate;break;}
            if(!Parameter.IsNone())break;
        }
        if(Parameter.IsNone())return false;
        // Reuse a component's existing dynamic instance on race restart
        // instead of creating a chain of dynamic material parents.
        auto* MID=Parent?nullptr:Cast<UMaterialInstanceDynamic>(Base);
        if(!MID)MID=Mesh->CreateDynamicMaterialInstance(Slot,Base);
        if(!IsValid(MID))return false;
        MID->SetVectorParameterValue(Parameter,Color);
        return true;
    }

    // Never assume a basic shape material contains PBR scalar parameters.
    // Reuse the MID created by TintPrototypeMesh; missing parameters are a
    // supported color-only fallback, not an instruction to create shaders.
    inline void ApplyPrototypeFinishScalars(UMeshComponent* Mesh,int32 Slot,double Roughness,double Metallic)
    {
        if(!IsValid(Mesh))return;
        auto* MID=Cast<UMaterialInstanceDynamic>(Mesh->GetMaterial(Slot));
        if(!IsValid(MID))return;
        TArray<FMaterialParameterInfo> Infos;
        TArray<FGuid> Ids;
        MID->GetAllScalarParameterInfo(Infos,Ids);
        for(const auto& Info:Infos)
        {
            if(Info.Name==FName(TEXT("Roughness")))MID->SetScalarParameterValue(Info.Name,float(Roughness));
            else if(Info.Name==FName(TEXT("Metallic")))MID->SetScalarParameterValue(Info.Name,float(Metallic));
        }
    }

    inline FLinearColor PrototypeRacerColor(int32 Slot)
    {
        const FLinearColor Colors[]={FLinearColor(.04,.65,.95),FLinearColor(.95,.12,.04),
            FLinearColor(.96,.62,.045),FLinearColor(.50,.12,.88)};
        return Colors[FMath::Clamp(Slot,0,3)];
    }
}
