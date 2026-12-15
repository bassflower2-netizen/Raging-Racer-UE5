#include "DriverCatalog.h"
#include "WorldDriveTuning.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDriverCatalogTest,"RagingRacer.Driver.Catalog",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDriverCatalogTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FArcadeDriveTuning Base;
    for(int32 I=1;I<=12;++I)
    {
        const auto* P=FindDriver(FString::Printf(TEXT("D%02d"),I));
        if(!TestNotNull(TEXT("Canonical driver"),P)) return false;
        TestEqual(TEXT("Acceleration"),ApplyDriverDrive(Base,P).Acceleration,Base.Acceleration*DriverMultiplier(P->Acceleration));
        for(int32 W=1;W<=12;++W)
            for(int32 V=1;V<=12;++V)
            {
                FWorldDriveProfile Surface;
                if(!ResolveWorldDrive(FString::Printf(TEXT("P%02d"),W),FString::Printf(TEXT("V%02d"),V),Surface)) return false;
                const auto T=ApplyDriverDrive(ComposeDriveTuning(Base,Surface,{}),P);
                TestTrue(TEXT("Valid independent combination"),T.MaxSpeed>0 && T.Grip>0 && T.Acceleration>0);
            }
    }
    TestNull(TEXT("Unknown driver"),FindDriver(TEXT("D13")));
    TestEqual(TEXT("Neutral default"),ApplyDriverDrive(Base,nullptr).Grip,Base.Grip);
    TestTrue(TEXT("Bram defense"),DriverDefenseMultiplier(FindDriver(TEXT("D08")))>1);
    TestTrue(TEXT("Finan penalty"),DriverDefenseMultiplier(FindDriver(TEXT("D01")))<1);
    return true;
}
#endif
