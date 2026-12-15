#include "GreyboxHUDLayout.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGreyboxHUDLayoutTest,"RagingRacer.UI.Layout",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FGreyboxHUDLayoutTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FIntPoint Sizes[]={{1280,720},{1920,1080},{2560,1440},{3840,2160},{1024,768},{3440,1440},{800,600}};
    for(const auto& Size:Sizes)
        for(int32 I=0; I<GarageRowCount; ++I)
        {
            const auto L=FGreyboxHUDLayout::Resolve(Size.X,Size.Y,I);
            TestTrue(TEXT("Selected row visible"),L.Shows(I));
            TestTrue(TEXT("Window valid"),L.FirstRow>=0 && L.FirstRow+L.VisibleRows<=GarageRowCount);
            TestTrue(TEXT("Panel within viewport"),327+24*(L.VisibleRows+4)+16<=L.Height-44);
            TestTrue(TEXT("Scaled width fits"),792*L.Scale<=Size.X);
        }
    return true;
}
#endif
