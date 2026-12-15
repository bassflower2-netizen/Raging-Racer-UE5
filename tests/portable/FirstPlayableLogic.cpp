// Compile the actual production headers, not a second implementation.
#include "DemoMenuState.h"
#include "VehicleActionState.h"
#include "CombatHUDReadout.h"
#include "RaceCheckpointState.h"
#include <iostream>
#include <set>
#include <limits>
using namespace RagingRacer;
int Checks=0;
#define CHECK(Expr) do { ++Checks; if(!(Expr)) { std::cerr << __FILE__ << ':' << __LINE__ << ": " << #Expr << '\n'; std::exit(1); } } while(false)

void CheckActions()
{
    std::set<std::string> Ids;
    for(const auto& Loadout:VehicleLoadouts)
    {
        FVehicleActionState A;
        CHECK(A.Initialize(Loadout.VehicleId));
        CHECK(A.SetFireRate(2));
        CHECK(!A.CanActivate(EActionSlot::Forward));
        A.SetActive(true);
        CHECK(!A.SetFireRate(1));
        for(int32 I=0;I<4;++I)
        {
            const auto Slot=static_cast<EActionSlot>(I);
            const int32 Capacity=A.GetCapacity(Slot);
            const double Duration=A.GetCooldownDuration(Slot);
            CHECK(Capacity>0 && Duration>0);
            CHECK(Ids.insert(ActionId(Loadout,Slot)).second);
            CHECK(A.GetCharges(Slot)==Capacity);
            for(int32 N=0;N<Capacity;++N)
            {
                CHECK(A.TryActivate(Slot)!=nullptr);
                CHECK(!A.CanActivate(Slot));
                CHECK(A.GetCharges(Slot)==Capacity-N-1);
                CHECK(A.GetRemaining(Slot)==Duration);
                A.Advance(Duration);
            }
            CHECK(!A.CanActivate(Slot));
            CHECK(A.Refill(Slot,999)==Capacity);
            CHECK(A.CanActivate(Slot));
        }
        CHECK(A.GetCapacity(EActionSlot::Count)==0);
        CHECK(A.TryActivate(EActionSlot::Count)==nullptr);
        A.SetActive(false);
        CHECK(A.Refill(EActionSlot::Forward,1)==0);
    }
    CHECK(Ids.size()==48);
    FVehicleActionState Invalid;
    CHECK(!Invalid.Initialize("unknown"));
    CHECK(Invalid.GetCapacity(EActionSlot::Forward)==0);
}
void CheckCheckpoints()
{
    for(int32 Gates=2;Gates<=12;++Gates)
        for(int32 Laps=1;Laps<=5;++Laps)
        {
            FRaceCheckpointState C;
            CHECK(C.Initialize(Gates,Laps));
            CHECK(!C.Cross(1,true,true));
            CHECK(!C.Cross(0,false,true));
            CHECK(!C.Cross(0,true,false));
            CHECK(C.Cross(0,true,true));
            CHECK(C.GetCompletedLaps()==0);
            for(int32 L=1;L<=Laps;++L)
            {
                for(int32 G=1;G<Gates;++G)
                {
                    CHECK(!C.Cross((G+1)%Gates,true,true));
                    CHECK(C.Cross(G,true,true));
                }
                CHECK(C.Cross(0,true,true));
                CHECK(C.GetCompletedLaps()==L);
                CHECK(C.IsFinished()==(L==Laps));
            }
            CHECK(!C.Cross(1,true,true));
            CHECK(C.GetProgress()==int64(Laps)*Gates+1);
        }
}
void CheckMenu()
{
    FDemoMenuState M;
    const auto Press=[&](bool U,bool D,bool A,bool B) {
        M.Update(false,false,false,false);return M.Update(U,D,A,B);
    };
    M.Open();
    CHECK(M.Update(false,false,true,false)==EDemoMenuCommand::None);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::StartRace);
    M.Open(true);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::Resume);
    M.Open(true);Press(false,true,false,false);
    CHECK(Press(false,false,true,false)==EDemoMenuCommand::Restart);
    M.Open(true);Press(false,true,false,false);Press(false,true,false,false);
    Press(false,false,true,false);
    CHECK(M.Page==EDemoMenuPage::Settings);
    Press(false,false,true,false);
    CHECK(!M.bAudio);
    Press(false,true,false,false);Press(false,false,true,false);
    CHECK(M.Volume==0);
    Press(false,false,false,true);
    CHECK(M.Page==EDemoMenuPage::Main && M.bPause);
    for(int32 A=0;A<2;++A)for(int32 V=0;V<=100;V+=20)
    for(int32 H=0;H<2;++H)for(int32 R=0;R<3;++R)for(int32 B=0;B<2;++B)
    {
        M.bAudio=A;M.Volume=V;M.bHeading=H;M.Resolution=R;M.bBorderless=B;
        FDemoMenuState Other;
        CHECK(Other.DecodeSettings(M.EncodeSettings()));
        CHECK(Other.EncodeSettings()==M.EncodeSettings());
        for(const char* Bad:{"2,1,100,0,1,0","1,1,101,0,1,0","1,1,,0,1,0","1,1,-1,0,1,0","1,1,0,0,3,0","1,1,0,0,1,2"})
        {
            CHECK(!Other.DecodeSettings(Bad));
            CHECK(Other.EncodeSettings()==M.EncodeSettings());
        }
    }
}
int main()
{
    CheckActions();CheckCheckpoints();CheckMenu();
    CHECK(FCombatHUDReadout::Fraction(-1,100)==0);
    CHECK(FCombatHUDReadout::Fraction(101,100)==1);
    CHECK(FCombatHUDReadout::Fraction(50,100)==.5);
    CHECK(FCombatHUDReadout::Fraction(1,0)==0);
    CHECK(FCombatHUDReadout::Fraction(std::numeric_limits<double>::quiet_NaN(),100)==0);
    CHECK(FCombatHUDReadout::Status(true,true,1,0)==EActionHUDStatus::Disabled);
    CHECK(FCombatHUDReadout::Status(false,false,1,0)==EActionHUDStatus::Inactive);
    CHECK(FCombatHUDReadout::Status(true,false,0,0)==EActionHUDStatus::Empty);
    CHECK(FCombatHUDReadout::Status(true,false,1,.1)==EActionHUDStatus::Cooling);
    CHECK(FCombatHUDReadout::Status(true,false,1,0)==EActionHUDStatus::Available);
    std::cout << "PASS: " << Checks << " portable C++ assertions; not an Unreal build\n";
}
