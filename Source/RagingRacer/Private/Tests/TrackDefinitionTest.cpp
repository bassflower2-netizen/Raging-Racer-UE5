#include "TrackDefinition.h"
#include "GreyboxCourse.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTrackDefinitionTest,"RagingRacer.Track.Definition",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FTrackDefinitionTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    for(int32 I=1;I<=12;++I)
    {
        FGreyboxCourse C;
        if(!FGreyboxCourse::Resolve(FString::Printf(TEXT("P%02d"),I),C))return false;
        const auto D=C.MakeTrackDefinition();
        TestEqual(TEXT("Length"),D.GetLength(),2*(C.Width+C.Height));
        const auto G=D.Gates();
        if(!TestEqual(TEXT("Four original gates"),G.Num(),4))return false;
        TestTrue(TEXT("Original finish line"),G[0].Center.Equals(FVector(2000,0,120)));
        TestTrue(TEXT("Original east checkpoint"),G[1].Center.Equals(FVector(C.Width,C.Height*.4,120)));
        TestTrue(TEXT("Original north checkpoint"),G[2].Center.Equals(FVector(C.Width*.6,C.Height,120)));
        TestTrue(TEXT("Original west checkpoint"),G[3].Center.Equals(FVector(0,C.Height*.6,120)));
        // Gate widths are computed from mitred road geometry using floating-point arithmetic.
        // Match the geometric intent, not bit-exact equality, while keeping a sub-micron tolerance.
        for(int32 GateIndex=0;GateIndex<G.Num();++GateIndex)
        {
            const auto& Gate=G[GateIndex];
            TestTrue(FString::Printf(TEXT("P%02d gate %d valid"),I,GateIndex),Gate.IsValid());
            TestTrue(FString::Printf(TEXT("P%02d gate %d original half-width 600 cm (actual %.12f)"),I,GateIndex,Gate.HalfWidth),
                FMath::IsNearlyEqual(Gate.HalfWidth,600.0,1.e-6));
        }
    }
    FTrackDefinition D;
    const TArray<FVector> Nodes={FVector(0,0,120),FVector(4000,0,120),FVector(6000,2000,120),FVector(4000,4000,120),FVector(0,4000,120)};
    TestTrue(TEXT("Nonrectangular definition"),D.Initialize(Nodes,{650,450,700,600,650},{1000,5000,9000,13000}));
    FVector P,F;double W=0;
    TestTrue(TEXT("Diagonal sample"),D.Sample(5000,P,F,W));
    TestTrue(TEXT("Diagonal tangent and width"),F.X>0&&F.Y>0&&W==450);
    double Fraction=0;
    TestTrue(TEXT("Diagonal sector projection"),D.SectorFraction(1,1,P,Fraction));
    TestFalse(TEXT("Off-road projection"),D.SectorFraction(1,1,FVector(2000,2500,120),Fraction));
    const double Original=D.GetLength();
    TestFalse(TEXT("Invalid width rejected"),D.Initialize(Nodes,{650,0,700,600,650},{1000,5000}));
    TestEqual(TEXT("Failed update preserves definition"),D.GetLength(),Original);
    return true;
}
#endif
