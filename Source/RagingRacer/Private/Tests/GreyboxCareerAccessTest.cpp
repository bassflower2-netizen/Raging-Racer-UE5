#include "GreyboxCareerAccess.h"
#include "CareerRaceSession.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGreyboxCareerAccessTest,"RagingRacer.Career.GreyboxWorlds",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGreyboxCareerAccessTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Career;
    const auto Player=FGuid::NewGuid();
    TestTrue(TEXT("Starter"),CanEnterGreyboxCareer(Career,TEXT("P01"),TEXT("V01")));
    TestFalse(TEXT("Bog locked"),CanEnterGreyboxCareer(Career,TEXT("P03"),TEXT("V01")));
    TestEqual(TEXT("No alternative"),NextGreyboxSelection(Career,TEXT("P01"),TEXT("V01"),true),FString(TEXT("P01")));
    TestFalse(TEXT("Glacies locked"),CanEnterGreyboxCareer(Career,TEXT("P02"),TEXT("V01")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("P01 start"),Race.Begin(Career,TEXT("P01"),TEXT("V01"),Player))) return false;
        TestTrue(TEXT("P01 win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("No forced purchase"),CanEnterGreyboxCareer(Career,TEXT("P02"),TEXT("V01")));
    TestFalse(TEXT("Unowned V02"),CanEnterGreyboxCareer(Career,TEXT("P02"),TEXT("V02")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("P02 start"),Race.Begin(Career,TEXT("P02"),TEXT("V01"),Player))) return false;
        TestTrue(TEXT("P02 win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestEqual(TEXT("P01 unchanged"),Career.GetPoints(TEXT("P01")),int64(50));
    TestEqual(TEXT("P02 separate"),Career.GetPoints(TEXT("P02")),int64(50));
    TestTrue(TEXT("P03 qualified"),Career.IsUnlocked(TEXT("P03")));
    TestTrue(TEXT("Bog entry with starter"),CanEnterGreyboxCareer(Career,TEXT("P03"),TEXT("V01")));
    TestFalse(TEXT("Unowned Mire"),CanEnterGreyboxCareer(Career,TEXT("P03"),TEXT("V03")));
    TestFalse(TEXT("Locked fourth world"),CanEnterGreyboxCareer(Career,TEXT("P04"),TEXT("V01")));
    TestEqual(TEXT("Glacies to Bog"),NextGreyboxSelection(Career,TEXT("P02"),TEXT("V01"),true),FString(TEXT("P03")));
    TestEqual(TEXT("Bog to starter"),NextGreyboxSelection(Career,TEXT("P03"),TEXT("V01"),true),FString(TEXT("P01")));
    TestEqual(TEXT("No rank credits"),Career.GetCredits(),int64(0));
    FCareerRaceSession Bog;
    if (!TestTrue(TEXT("Bog race"),Bog.Begin(Career,TEXT("P03"),TEXT("V01"),Player))) return false;
    for (int32 I=0; I<10; ++I) Bog.RecordValuePickup(Bog.GetRaceId(),Player,FGuid::NewGuid(),15);
    TestTrue(TEXT("Bog finish"),Bog.Finish(Career,Bog.GetRaceId(),2));
    TestEqual(TEXT("Bog separate points"),Career.GetPoints(TEXT("P03")),int64(9));
    TestTrue(TEXT("Buy Mire"),Career.PurchaseVehicle(TEXT("P03"),TEXT("V03")));
    TestEqual(TEXT("Skip unowned Cryo"),NextGreyboxSelection(Career,TEXT("P03"),TEXT("V01"),false),FString(TEXT("V03")));
    TestTrue(TEXT("Mire eligible"),CanEnterGreyboxCareer(Career,TEXT("P03"),TEXT("V03")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Bog start"),Race.Begin(Career,TEXT("P03"),TEXT("V03"),Player))) return false;
        for (int32 J=0; J<4; ++J) Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15);
        TestTrue(TEXT("Bog win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Vulcanis starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P04"),TEXT("V01")));
    TestFalse(TEXT("Unowned Magma"),CanEnterGreyboxCareer(Career,TEXT("P04"),TEXT("V04")));
    TestEqual(TEXT("Bog to Vulcanis"),NextGreyboxSelection(Career,TEXT("P03"),TEXT("V01"),true),FString(TEXT("P04")));
    TestEqual(TEXT("Vulcanis to starter"),NextGreyboxSelection(Career,TEXT("P04"),TEXT("V01"),true),FString(TEXT("P01")));
    TestTrue(TEXT("Buy Magma"),Career.PurchaseVehicle(TEXT("P04"),TEXT("V04")));
    TestTrue(TEXT("Magma eligible"),CanEnterGreyboxCareer(Career,TEXT("P04"),TEXT("V04")));
    TestEqual(TEXT("Mire to Magma"),NextGreyboxSelection(Career,TEXT("P04"),TEXT("V03"),false),FString(TEXT("V04")));
    FCareerRaceSession Vulcanis;
    TestTrue(TEXT("Vulcanis start"),Vulcanis.Begin(Career,TEXT("P04"),TEXT("V04"),Player));
    TestTrue(TEXT("Vulcanis finish"),Vulcanis.Finish(Career,Vulcanis.GetRaceId(),3));
    TestEqual(TEXT("Vulcanis points"),Career.GetPoints(TEXT("P04")),int64(8));
    TestFalse(TEXT("P05 initially locked"),CanEnterGreyboxCareer(Career,TEXT("P05"),TEXT("V04")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Vulcanis start"),Race.Begin(Career,TEXT("P04"),TEXT("V04"),Player))) return false;
        for (int32 J=0; J<4; ++J) Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15);
        TestTrue(TEXT("Vulcanis win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Pelagia starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P05"),TEXT("V01")));
    TestFalse(TEXT("Unowned Hydro"),CanEnterGreyboxCareer(Career,TEXT("P05"),TEXT("V05")));
    TestEqual(TEXT("Vulcanis to Pelagia"),NextGreyboxSelection(Career,TEXT("P04"),TEXT("V01"),true),FString(TEXT("P05")));
    TestTrue(TEXT("Buy Hydro"),Career.PurchaseVehicle(TEXT("P05"),TEXT("V05")));
    TestTrue(TEXT("Hydro eligible"),CanEnterGreyboxCareer(Career,TEXT("P05"),TEXT("V05")));
    TestEqual(TEXT("Magma to Hydro"),NextGreyboxSelection(Career,TEXT("P05"),TEXT("V04"),false),FString(TEXT("V05")));
    FCareerRaceSession Pelagia;
    TestTrue(TEXT("Pelagia start"),Pelagia.Begin(Career,TEXT("P05"),TEXT("V05"),Player));
    TestTrue(TEXT("Pelagia finish"),Pelagia.Finish(Career,Pelagia.GetRaceId(),2));
    TestEqual(TEXT("Pelagia points"),Career.GetPoints(TEXT("P05")),int64(9));
    TestFalse(TEXT("P06 initially locked"),CanEnterGreyboxCareer(Career,TEXT("P06"),TEXT("V05")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Pelagia start"),Race.Begin(Career,TEXT("P05"),TEXT("V05"),Player))) return false;
        for (int32 J=0; J<5; ++J)
            TestTrue(TEXT("Value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15));
        TestTrue(TEXT("Pelagia win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Aeolus starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P06"),TEXT("V01")));
    TestFalse(TEXT("Unowned Gale"),CanEnterGreyboxCareer(Career,TEXT("P06"),TEXT("V06")));
    TestEqual(TEXT("Pelagia to Aeolus"),NextGreyboxSelection(Career,TEXT("P05"),TEXT("V01"),true),FString(TEXT("P06")));
    TestEqual(TEXT("Aeolus to starter"),NextGreyboxSelection(Career,TEXT("P06"),TEXT("V01"),true),FString(TEXT("P01")));
    TestTrue(TEXT("Buy Gale"),Career.PurchaseVehicle(TEXT("P06"),TEXT("V06")));
    TestTrue(TEXT("Gale eligible"),CanEnterGreyboxCareer(Career,TEXT("P06"),TEXT("V06")));
    TestEqual(TEXT("Hydro to Gale"),NextGreyboxSelection(Career,TEXT("P06"),TEXT("V05"),false),FString(TEXT("V06")));
    FCareerRaceSession Aeolus;
    TestTrue(TEXT("Aeolus start"),Aeolus.Begin(Career,TEXT("P06"),TEXT("V06"),Player));
    TestTrue(TEXT("Aeolus finish"),Aeolus.Finish(Career,Aeolus.GetRaceId(),1));
    TestEqual(TEXT("Aeolus points"),Career.GetPoints(TEXT("P06")),int64(10));
    TestFalse(TEXT("P07 initially locked"),CanEnterGreyboxCareer(Career,TEXT("P07"),TEXT("V06")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Aeolus start"),Race.Begin(Career,TEXT("P06"),TEXT("V06"),Player))) return false;
        for (int32 J=0; J<5; ++J)
            TestTrue(TEXT("Value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15));
        TestTrue(TEXT("Aeolus win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Corrosia starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P07"),TEXT("V01")));
    TestFalse(TEXT("Unowned Acid"),CanEnterGreyboxCareer(Career,TEXT("P07"),TEXT("V07")));
    TestEqual(TEXT("Aeolus to Corrosia"),NextGreyboxSelection(Career,TEXT("P06"),TEXT("V01"),true),FString(TEXT("P07")));
    TestEqual(TEXT("Corrosia to starter"),NextGreyboxSelection(Career,TEXT("P07"),TEXT("V01"),true),FString(TEXT("P01")));
    TestTrue(TEXT("Buy Acid"),Career.PurchaseVehicle(TEXT("P07"),TEXT("V07")));
    TestTrue(TEXT("Acid eligible"),CanEnterGreyboxCareer(Career,TEXT("P07"),TEXT("V07")));
    TestEqual(TEXT("Gale to Acid"),NextGreyboxSelection(Career,TEXT("P07"),TEXT("V06"),false),FString(TEXT("V07")));
    FCareerRaceSession Corrosia;
    TestTrue(TEXT("Corrosia start"),Corrosia.Begin(Career,TEXT("P07"),TEXT("V07"),Player));
    TestTrue(TEXT("Corrosia finish"),Corrosia.Finish(Career,Corrosia.GetRaceId(),2));
    TestEqual(TEXT("Corrosia points"),Career.GetPoints(TEXT("P07")),int64(9));
    TestFalse(TEXT("P08 initially locked"),CanEnterGreyboxCareer(Career,TEXT("P08"),TEXT("V07")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Corrosia start"),Race.Begin(Career,TEXT("P07"),TEXT("V07"),Player))) return false;
        for (int32 J=0; J<6; ++J)
            TestTrue(TEXT("Value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15));
        TestTrue(TEXT("Corrosia win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Baryon starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P08"),TEXT("V01")));
    TestFalse(TEXT("Unowned Titan"),CanEnterGreyboxCareer(Career,TEXT("P08"),TEXT("V08")));
    TestEqual(TEXT("Corrosia to Baryon"),NextGreyboxSelection(Career,TEXT("P07"),TEXT("V01"),true),FString(TEXT("P08")));
    TestEqual(TEXT("Baryon to starter"),NextGreyboxSelection(Career,TEXT("P08"),TEXT("V01"),true),FString(TEXT("P01")));
    TestTrue(TEXT("Buy Titan"),Career.PurchaseVehicle(TEXT("P08"),TEXT("V08")));
    TestTrue(TEXT("Titan eligible"),CanEnterGreyboxCareer(Career,TEXT("P08"),TEXT("V08")));
    TestEqual(TEXT("Acid to Titan"),NextGreyboxSelection(Career,TEXT("P08"),TEXT("V07"),false),FString(TEXT("V08")));
    FCareerRaceSession Baryon;
    TestTrue(TEXT("Baryon start"),Baryon.Begin(Career,TEXT("P08"),TEXT("V08"),Player));
    TestTrue(TEXT("Baryon finish"),Baryon.Finish(Career,Baryon.GetRaceId(),3));
    TestEqual(TEXT("Baryon points"),Career.GetPoints(TEXT("P08")),int64(8));
    TestFalse(TEXT("P09 initially locked"),CanEnterGreyboxCareer(Career,TEXT("P09"),TEXT("V08")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Baryon start"),Race.Begin(Career,TEXT("P08"),TEXT("V08"),Player))) return false;
        for (int32 J=0; J<6; ++J)
            TestTrue(TEXT("Value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15));
        TestTrue(TEXT("Baryon win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Mycelia starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P09"),TEXT("V01")));
    TestFalse(TEXT("Unowned Spore"),CanEnterGreyboxCareer(Career,TEXT("P09"),TEXT("V09")));
    TestEqual(TEXT("Baryon to Mycelia"),NextGreyboxSelection(Career,TEXT("P08"),TEXT("V01"),true),FString(TEXT("P09")));
    TestEqual(TEXT("Mycelia to starter"),NextGreyboxSelection(Career,TEXT("P09"),TEXT("V01"),true),FString(TEXT("P01")));
    TestTrue(TEXT("Buy Spore"),Career.PurchaseVehicle(TEXT("P09"),TEXT("V09")));
    TestTrue(TEXT("Spore eligible"),CanEnterGreyboxCareer(Career,TEXT("P09"),TEXT("V09")));
    TestEqual(TEXT("Titan to Spore"),NextGreyboxSelection(Career,TEXT("P09"),TEXT("V08"),false),FString(TEXT("V09")));
    FCareerRaceSession Mycelia;
    TestTrue(TEXT("Mycelia start"),Mycelia.Begin(Career,TEXT("P09"),TEXT("V09"),Player));
    TestTrue(TEXT("Mycelia finish"),Mycelia.Finish(Career,Mycelia.GetRaceId(),2));
    TestEqual(TEXT("Mycelia points"),Career.GetPoints(TEXT("P09")),int64(9));
    TestFalse(TEXT("P10 initially locked"),CanEnterGreyboxCareer(Career,TEXT("P10"),TEXT("V09")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Mycelia start"),Race.Begin(Career,TEXT("P09"),TEXT("V09"),Player))) return false;
        for (int32 J=0; J<7; ++J)
            TestTrue(TEXT("Value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15));
        TestTrue(TEXT("Mycelia win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Rubicon starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P10"),TEXT("V01")));
    TestFalse(TEXT("Unowned Canyon"),CanEnterGreyboxCareer(Career,TEXT("P10"),TEXT("V10")));
    TestEqual(TEXT("Mycelia to Rubicon"),NextGreyboxSelection(Career,TEXT("P09"),TEXT("V01"),true),FString(TEXT("P10")));
    TestEqual(TEXT("Rubicon to starter"),NextGreyboxSelection(Career,TEXT("P10"),TEXT("V01"),true),FString(TEXT("P01")));
    TestTrue(TEXT("Buy Canyon"),Career.PurchaseVehicle(TEXT("P10"),TEXT("V10")));
    TestTrue(TEXT("Canyon eligible"),CanEnterGreyboxCareer(Career,TEXT("P10"),TEXT("V10")));
    TestEqual(TEXT("Spore to Canyon"),NextGreyboxSelection(Career,TEXT("P10"),TEXT("V09"),false),FString(TEXT("V10")));
    FCareerRaceSession Rubicon;
    TestTrue(TEXT("Rubicon start"),Rubicon.Begin(Career,TEXT("P10"),TEXT("V10"),Player));
    TestTrue(TEXT("Rubicon finish"),Rubicon.Finish(Career,Rubicon.GetRaceId(),3));
    TestEqual(TEXT("Rubicon points"),Career.GetPoints(TEXT("P10")),int64(8));
    TestFalse(TEXT("P11 initially locked"),CanEnterGreyboxCareer(Career,TEXT("P11"),TEXT("V10")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Rubicon start"),Race.Begin(Career,TEXT("P10"),TEXT("V10"),Player))) return false;
        for (int32 J=0; J<8; ++J)
            TestTrue(TEXT("Value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15));
        TestTrue(TEXT("Rubicon win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Selene starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P11"),TEXT("V01")));
    TestFalse(TEXT("Unowned Striker"),CanEnterGreyboxCareer(Career,TEXT("P11"),TEXT("V11")));
    TestEqual(TEXT("Rubicon to Selene"),NextGreyboxSelection(Career,TEXT("P10"),TEXT("V01"),true),FString(TEXT("P11")));
    TestEqual(TEXT("Selene to starter"),NextGreyboxSelection(Career,TEXT("P11"),TEXT("V01"),true),FString(TEXT("P01")));
    TestTrue(TEXT("Buy Striker"),Career.PurchaseVehicle(TEXT("P11"),TEXT("V11")));
    TestTrue(TEXT("Striker eligible"),CanEnterGreyboxCareer(Career,TEXT("P11"),TEXT("V11")));
    TestEqual(TEXT("Canyon to Striker"),NextGreyboxSelection(Career,TEXT("P11"),TEXT("V10"),false),FString(TEXT("V11")));
    FCareerRaceSession Selene;
    TestTrue(TEXT("Selene start"),Selene.Begin(Career,TEXT("P11"),TEXT("V11"),Player));
    TestTrue(TEXT("Selene finish"),Selene.Finish(Career,Selene.GetRaceId(),2));
    TestEqual(TEXT("Selene points"),Career.GetPoints(TEXT("P11")),int64(9));
    TestFalse(TEXT("P12 initially locked"),CanEnterGreyboxCareer(Career,TEXT("P12"),TEXT("V11")));
    for (int32 I=0; I<5; ++I)
    {
        FCareerRaceSession Race;
        if (!TestTrue(TEXT("Selene start"),Race.Begin(Career,TEXT("P11"),TEXT("V11"),Player))) return false;
        for (int32 J=0; J<9; ++J)
            TestTrue(TEXT("Value pickup"),Race.RecordValuePickup(Race.GetRaceId(),Player,FGuid::NewGuid(),15));
        TestTrue(TEXT("Selene win"),Race.Finish(Career,Race.GetRaceId(),1));
    }
    TestTrue(TEXT("Aethelgard starter eligible"),CanEnterGreyboxCareer(Career,TEXT("P12"),TEXT("V01")));
    TestFalse(TEXT("Unowned Neon"),CanEnterGreyboxCareer(Career,TEXT("P12"),TEXT("V12")));
    TestEqual(TEXT("Selene to Aethelgard"),NextGreyboxSelection(Career,TEXT("P11"),TEXT("V01"),true),FString(TEXT("P12")));
    TestEqual(TEXT("Aethelgard to starter"),NextGreyboxSelection(Career,TEXT("P12"),TEXT("V01"),true),FString(TEXT("P01")));
    TestTrue(TEXT("Buy Neon"),Career.PurchaseVehicle(TEXT("P12"),TEXT("V12")));
    TestTrue(TEXT("Neon eligible"),CanEnterGreyboxCareer(Career,TEXT("P12"),TEXT("V12")));
    TestEqual(TEXT("Striker to Neon"),NextGreyboxSelection(Career,TEXT("P12"),TEXT("V11"),false),FString(TEXT("V12")));
    FCareerRaceSession Aethelgard;
    TestTrue(TEXT("Aethelgard start"),Aethelgard.Begin(Career,TEXT("P12"),TEXT("V12"),Player));
    TestTrue(TEXT("Aethelgard finish"),Aethelgard.Finish(Career,Aethelgard.GetRaceId(),1));
    TestEqual(TEXT("Aethelgard points"),Career.GetPoints(TEXT("P12")),int64(10));
    TestFalse(TEXT("P13 unsupported"),CanEnterGreyboxCareer(Career,TEXT("P13"),TEXT("V12")));
    return true;
}
#endif
