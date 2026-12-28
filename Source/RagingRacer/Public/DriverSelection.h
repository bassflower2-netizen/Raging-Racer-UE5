#pragma once
#include "DriverCatalog.h"
namespace RagingRacer
{
    struct FDriverDisplay
    {
        const TCHAR* Name;
        const TCHAR* Strength;
        const TCHAR* Weakness;
    };
    inline constexpr FDriverDisplay DriverDisplay[]={
        {TEXT("Pippo „Sandfuchs“ Vance"),TEXT("Liest Dünenkämme und Seitenwinde wie kein Zweiter, hält hohe Kurvengeschwindigkeiten auf losem Untergrund und trifft mit Raketensalven auch bei Vollgas."),TEXT("Geringe Masse macht ihn anfällig für harte Rammstöße schwerer Panzer; auf glattem oder nassem Untergrund fehlt ihm der nötige Biss.")},
        {TEXT("Conky „Frostbiss“ Kael"),TEXT("Extrem präzise Schusskontrolle mit Laserwaffen unter widrigen Sichtbedingungen und souveränes Bremsen sowie Driften auf Eis."),TEXT("Reagiert träge auf plötzliche Richtungswechsel in tiefem, zähem Schlamm; bei Überhitzung sinkt die Nachladerate.")},
        {TEXT("Frank „Sumpf-Bulle“ Hagen"),TEXT("Pflügt mühelos durch tiefen Schlamm und Treibsand, steckt Treffer weg und verwandelt Streckenabschnitte mit Öl und Teer in tödliche Fallen."),TEXT("Langsame Spitzengeschwindigkeit auf langen Geraden und mäßige Wendigkeit in engen, schnellen Schikanen.")},
        {TEXT("GameBlamer „Schlacke“ Roth"),TEXT("Extrem hitzeresistent, durchbricht dichte Hindernisse und liefert verheerende Flächenschäden mit Raketen und Annäherungsminen."),TEXT("Hohes Gewicht führt zu längerem Bremsweg; bei nassen oder glatten Oberflächen fehlt ihm die Feinfühligkeit.")},
        {TEXT("Dennis „Flutwelle“ Voss"),TEXT("Rasante Beschleunigung, messerscharfe Linie bei Nässe und hohe Treffsicherheit mit Impuls-Lasern bei hohem Tempo."),TEXT("Empfindlich gegen direkte Volltreffer schwerer Geschütze; auf trockenem, staubigem Gelände verliert er an Grip.")},
        {TEXT("Soren „Windläufer“ Vance"),TEXT("Enorme Höchstgeschwindigkeit, schnelle Reaktion auf Seitenwinde und hohe Kadenz mit seiner Rotations-Plasmakanone."),TEXT("Geringe physische Panzerung bei direkten Kollisionen; Bodenunebenheiten mit starker Reibung bremsen ihn spürbar aus.")},
        {TEXT("Viktor „Ätzgas“ Kranz"),TEXT("Zersetzt gegnerische Panzerung nachhaltig, blockiert Verfolger effektiv mit Ätzspuren und kommt mit toxischem Terrain problemlos zurecht."),TEXT("Unberechenbares Fahrverhalten in engen Kurven bei Höchstgeschwindigkeit; geringe direkte Ramm-Stabilität.")},
        {TEXT("Bram „Amboss“ Lind"),TEXT("Kaum aus der Spur zu bringen, brutale Defensivwerte und durchschlagskräftige Lenkraketen gegen gepanzerte Gegner."),TEXT("Träge Beschleunigung und begrenzte Höchstgeschwindigkeit auf flachen, schnellen Kursen.")},
        {TEXT("Rhea „Ranke“ Sol"),TEXT("Hervorragende Agilität in verwinkeltem Gelände, präzise Schnittlaser-Treffer und starke Störeffekte gegen Verfolger."),TEXT("Weniger Durchschlagskraft auf offenen, geraden Hochgeschwindigkeitsstrecken; anfällig für anhaltenden Flächenbeschuss.")},
        {TEXT("Cole „Staubteufel“ Mercer"),TEXT("Souveräne Landungen nach hohen Sprüngen, starker Drift- und Schotter-Grip sowie schnelle Raketensalven im Frontalangriff."),TEXT("Hebt bei extremen Bodenwellen manchmal zu weit ab; bei glattem Eis fehlt ihm der Halt.")},
        {TEXT("Nolan „Vakuum“ Sterling"),TEXT("Hervorragende Flug- und Lagekontrolle bei geringer Schwerkraft, präziser Plasma-Beschuss und clevere Magnetminen-Taktik."),TEXT("In dichter Atmosphäre mit starkem Luftwiderstand oder tiefem Schlamm wirkt sein leichter Aufbau weniger dominant.")},
        {TEXT("Kira „Chromklinge“ Sato"),TEXT("Starkes Handling auf nassem Asphalt, aggressive Ramm- und Abdrängmanöver sowie schnelle Impuls-Laser in engen Passagen."),TEXT("Auf weichem, tiefem Untergrund wie Sand oder Moor verliert ihr tiefes Straßenfahrwerk an Bodenfreiheit.")}
    };
    // Only drivers with shipped portrait art may request a texture.
    inline const TCHAR* DriverPortraitPath(const FString& DriverId)
    {
        return DriverId==TEXT("D01") ? TEXT("DriverPortraits/D01.jpg") : nullptr;
    }
    struct FDriverSelectionInput
    {
        int32 Direction=0;
        bool Confirm=false;
    };
    class FDriverSelection
    {
        int32 Index=0;
        bool bArmed=false;
        bool bPrevious=false,bNext=false,bConfirm=false;
    public:
        void Initialize(const FString& Id)
        {
            Index=0;
            for(int32 I=0;I<12;++I) if(Id==DriverProfiles[I].Id) Index=I;
            bArmed=bPrevious=bNext=bConfirm=false;
        }
        const FDriverProfile& GetProfile() const { return DriverProfiles[Index]; }
        const FDriverDisplay& GetDisplay() const { return DriverDisplay[Index]; }
        int32 GetIndex() const { return Index; }
        bool Update(bool Previous,bool Next,bool Confirm)
        {
            if(!bArmed)
            {
                bArmed=!Previous&&!Next&&!Confirm;
                return false;
            }
            const bool P=Previous&&!bPrevious,N=Next&&!bNext,C=Confirm&&!bConfirm;
            bPrevious=Previous; bNext=Next; bConfirm=Confirm;
            if(P!=N) Index=(Index+(P?11:1))%12;
            // Do not accidentally confirm while changing selection.
            return C&&!Previous&&!Next;
        }
    };
}
