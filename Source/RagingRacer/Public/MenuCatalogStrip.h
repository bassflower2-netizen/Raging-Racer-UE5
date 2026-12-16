#pragma once
#include "CareerOverview.h"
namespace RagingRacer
{
    enum class EMenuCatalogState:uint8 { Locked, Available, Owned, Qualified, Free };
    enum class EMenuCatalogKind:uint8 { Vehicle, World, Free };
    struct FMenuCatalogCell
    {
        int32 Index=0;
        EMenuCatalogState State=EMenuCatalogState::Locked;
        bool Selected=false;
    };
    inline bool BuildMenuCatalogStrip(const TArray<FCareerOverviewRow>& Rows,EMenuCatalogKind Kind,
        int32 Selected,TArray<FMenuCatalogCell>& Out)
    {
        if(Selected<0||Selected>=12||
            (Kind!=EMenuCatalogKind::Free&&Kind!=EMenuCatalogKind::Vehicle&&Kind!=EMenuCatalogKind::World)||
            (Kind!=EMenuCatalogKind::Free&&Rows.Num()!=12))return false;
        TArray<FMenuCatalogCell> Cells;
        for(int32 I=0;I<12;++I)
        {
            EMenuCatalogState State=EMenuCatalogState::Free;
            if(Kind==EMenuCatalogKind::Vehicle)
                State=Rows[I].Owned?EMenuCatalogState::Owned:
                    Rows[I].Status==EWorldProgressStatus::Locked?EMenuCatalogState::Locked:EMenuCatalogState::Available;
            else if(Kind==EMenuCatalogKind::World)
                State=Rows[I].Status==EWorldProgressStatus::Qualified?EMenuCatalogState::Qualified:
                    Rows[I].Status==EWorldProgressStatus::Available?EMenuCatalogState::Available:EMenuCatalogState::Locked;
            Cells.Add({I,State,I==Selected});
        }
        Out=MoveTemp(Cells);return true;
    }
    inline const TCHAR* MenuCatalogStateText(EMenuCatalogState State)
    {
        switch(State)
        {
            case EMenuCatalogState::Locked:return TEXT("LOCK");
            case EMenuCatalogState::Available:return TEXT("OPEN");
            case EMenuCatalogState::Owned:return TEXT("OWN");
            case EMenuCatalogState::Qualified:return TEXT("DONE");
            default:return TEXT("TEST");
        }
    }
}
