#include "GreyboxTrack.h"
#include "PrototypeVisualPalette.h"
#include "TrackRoadGeometry.h"
#include "ProceduralMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "UObject/ConstructorHelpers.h"

AGreyboxTrack::AGreyboxTrack()
{
    PrimaryActorTick.bCanEverTick = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    auto* Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("FixtureSun"));
    Sun->SetupAttachment(GetRootComponent());
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetRelativeRotation(FRotator(-60,-35,0));
    Sun->SetIntensity(4.0f);
    for (int32 I=0; I<4; ++I)
    {
        const FName Name(*FString::Printf(TEXT("Fill%d"),I));
        auto* Fill = CreateDefaultSubobject<UPointLightComponent>(Name);
        Fill->SetupAttachment(GetRootComponent());
        Fill->SetMobility(EComponentMobility::Movable);
        Fill->SetRelativeLocation(FVector(I<2 ? 0 : 5000,I%2 ? 5000 : 0,900));
        Fill->SetAttenuationRadius(4000);
        Fill->SetIntensity(4000);
    }
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Shape.Succeeded()) Cube = Shape.Object;
}

bool AGreyboxTrack::AddPiece(const FVector& Center, const FVector& Size, bool bBlocking,double Yaw)
{
    if (!Cube) return false;
    auto* Piece = NewObject<UStaticMeshComponent>(this);
    if (!Piece) return false;
    AddInstanceComponent(Piece);
    Piece->SetupAttachment(GetRootComponent());
    Piece->SetMobility(EComponentMobility::Movable);
    Piece->SetStaticMesh(Cube);
    Piece->SetRelativeLocation(Center);
    Piece->SetRelativeRotation(FRotator(0,Yaw,0));
    Piece->SetRelativeScale3D(Size / 100.0);
    Piece->SetCollisionProfileName(bBlocking ? TEXT("BlockAll") : TEXT("NoCollision"));
    Piece->SetGenerateOverlapEvents(false);
    Piece->RegisterComponent();
    Pieces.Add(Piece);
    return Piece->IsRegistered();
}

bool AGreyboxTrack::BuildDefinedRoad(const RagingRacer::FTrackDefinition& Definition,const TArray<RagingRacer::FDefinedEnvironmentZone>& Zones)
{
    using namespace RagingRacer;
    if(!HasAuthority()||!Cube||DefinedRoad||!Pieces.IsEmpty())return false;
    FTrackRoadPlan Plan;
    if(!BuildTrackRoadPlan(Definition,Plan)||!ValidateDefinedZones(Definition,Zones))return false;
    DefinedRoad=NewObject<UProceduralMeshComponent>(this);
    if(!DefinedRoad)return false;
    AddInstanceComponent(DefinedRoad);
    DefinedRoad->SetupAttachment(GetRootComponent());
    DefinedRoad->SetCollisionProfileName(TEXT("BlockAll"));
    DefinedRoad->bUseComplexAsSimpleCollision=true;
    DefinedRoad->RegisterComponent();
    TArray<FVector> Normals;Normals.Init(FVector::UpVector,Plan.Vertices.Num());
    TArray<FVector2D> UV;
    for(const auto& P:Plan.Vertices)UV.Add(FVector2D(P.X/100,P.Y/100));
    DefinedRoad->CreateMeshSection_LinearColor(0,Plan.Vertices,Plan.Triangles,Normals,UV,
        TArray<FLinearColor>{},TArray<FProcMeshTangent>{},true);
    bool Ok=DefinedRoad->IsRegistered();
    UMaterialInterface* PaletteBase=Cube->GetMaterial(0);
    TintPrototypeMesh(DefinedRoad.Get(),0,FLinearColor(.16,.12,.08),PaletteBase);
    // Distinct nonblocking mesh sections; material styling remains provisional.
    int32 Section=1;
    for(const auto& Zone:Zones)
    {
        TArray<FVector> V;TArray<int32> T;
        if(!BuildDefinedZoneOverlay(Definition,Plan,Zone,V,T)){Ok=false;break;}
        TArray<FVector> N;N.Init(FVector::UpVector,V.Num());
        TArray<FVector2D> U;
        TArray<FLinearColor> Colors;
        for(const auto& P:V){U.Add(FVector2D(P.X/100,P.Y/100));Colors.Add(Zone.Kind==EDefinedZoneKind::Mud?FLinearColor(.26,.17,.08,1):FLinearColor(.35,.75,1,1));}
        DefinedRoad->CreateMeshSection_LinearColor(Section,V,T,N,U,Colors,TArray<FProcMeshTangent>{},false);
        TintPrototypeMesh(DefinedRoad.Get(),Section,Zone.Kind==EDefinedZoneKind::Mud?FLinearColor(.26,.17,.08):FLinearColor(.35,.75,1),PaletteBase);
        ++Section;
    }
    for(const auto* Edge:{&Plan.LeftEdge,&Plan.RightEdge})
        for(int32 I=0;I<Edge->Num();++I)
        {
            const FVector A=(*Edge)[I],B=(*Edge)[(I+1)%Edge->Num()],D=B-A;
            const bool Added=AddPiece((A+B)*.5+FVector(0,0,300),FVector(D.Size2D()+100,100,600),true,D.Rotation().Yaw);
            Ok &= Added;
            if(Added)TintPrototypeMesh(Pieces.Last().Get(),0,FLinearColor(.65,.31,.12));
        }
    int32 GateIndex=0;
    for(const auto& Gate:Definition.Gates())
    {
        const bool Added=AddPiece(Gate.Center-FVector(0,0,118),FVector(30,2*Gate.HalfWidth,4),false,Gate.Forward.Rotation().Yaw);
        Ok &= Added;
        if(Added)TintPrototypeMesh(Pieces.Last().Get(),0,GateIndex==0?FLinearColor(.90,.90,.90):FLinearColor(.95,.65,.08));
        ++GateIndex;
    }
    if(!Ok)
    {
        DefinedRoad->DestroyComponent();DefinedRoad=nullptr;
        for(auto& Piece:Pieces)if(IsValid(Piece.Get()))Piece->DestroyComponent();
        Pieces.Reset();
    }
    if(Ok)
    {
        // Visual-only surroundings and lane markings. Nothing in this layer
        // participates in sweeps, overlap events, navigation or race geometry.
        FBox Bounds(ForceInit);
        for(const auto& P:Plan.Vertices)Bounds+=P;
        const FVector Center=Bounds.GetCenter(), Extent=Bounds.GetExtent();
        if(AddPiece(FVector(Center.X,Center.Y,Center.Z-60),
            FVector(2*Extent.X+10000,2*Extent.Y+10000,60),false))
        {
            auto* Ground=Pieces.Last().Get();
            Ground->SetCastShadow(false);
            Ground->SetCanEverAffectNavigation(false);
            TintPrototypeMesh(Ground,0,FLinearColor(.57,.34,.15));
        }
        auto* Markings=NewObject<UInstancedStaticMeshComponent>(this);
        if(IsValid(Markings))
        {
            AddInstanceComponent(Markings);
            Markings->SetupAttachment(GetRootComponent());
            Markings->SetMobility(EComponentMobility::Movable);
            Markings->SetStaticMesh(Cube.Get());
            Markings->SetCollisionProfileName(TEXT("NoCollision"));
            Markings->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Markings->SetGenerateOverlapEvents(false);
            Markings->SetCanEverAffectNavigation(false);
            Markings->SetCastShadow(false);
            Markings->RegisterComponent();
            TintPrototypeMesh(Markings,0,FLinearColor(.91,.73,.36));
            const double Length=Definition.GetLength();
            const double Spacing=FMath::Max(650.0,Length/256.0);
            for(double S=Spacing*.5; S<Length; S+=Spacing)
            {
                bool NearGate=false;
                for(double G:Definition.GetGateDistances())
                {
                    const double D=FMath::Abs(S-G);
                    if(FMath::Min(D,Length-D)<230){NearGate=true;break;}
                }
                FVector P,F;double W;
                if(NearGate||!Definition.Sample(S,P,F,W))continue;
                // Keep the entire dash on the road, including at a bend.
                if(!IsInsideRoad(Plan,P-F*120,40)||!IsInsideRoad(Plan,P+F*120,40))continue;
                Markings->AddInstance(FTransform(F.Rotation(),P-FVector(0,0,117),FVector(2.4,.16,.025)));
            }
        }
    }
    return Ok;
}

bool AGreyboxTrack::Build(const RagingRacer::FGreyboxCourse& Course)
{
    if (!HasAuthority() || !Cube || DefinedRoad || !Pieces.IsEmpty()) return false;
    const double W = Course.Width, H = Course.Height;
    if (!FMath::IsFinite(W) || !FMath::IsFinite(H) || W < 4000 || H < 4000) return false;
    // Tall walls remain blocking at the maximum flight centre height (370 cm).
    constexpr double WallHeight=600;
    bool Ok = true;
    if (Course.bWindy)
    {
        // Elevated-looking floating ring, continuous collision deck retained.
        Ok &= AddPiece(FVector(W/2,0,-25),FVector(W+1500,1500,50),true);
        Ok &= AddPiece(FVector(W/2,H,-25),FVector(W+1500,1500,50),true);
        Ok &= AddPiece(FVector(0,H/2,-25),FVector(1500,H-1500,50),true);
        Ok &= AddPiece(FVector(W,H/2,-25),FVector(1500,H-1500,50),true);
    }
    else Ok &= AddPiece(FVector(W/2,H/2,-25), FVector(W+1500,H+1500,50), true);
    Ok &= AddPiece(FVector(W/2,-700,WallHeight/2), FVector(W+1500,100,WallHeight), true);
    Ok &= AddPiece(FVector(W/2,H+700,WallHeight/2), FVector(W+1500,100,WallHeight), true);
    Ok &= AddPiece(FVector(-700,H/2,WallHeight/2), FVector(100,H+1500,WallHeight), true);
    Ok &= AddPiece(FVector(W+700,H/2,WallHeight/2), FVector(100,H+1500,WallHeight), true);
    Ok &= AddPiece(FVector(W/2,H/2,WallHeight/2), FVector(W-1300,H-1300,WallHeight), true);
    TArray<UPointLightComponent*> Fills;
    GetComponents(Fills);
    for (int32 I=0; I<Fills.Num(); ++I)
    {
        Fills[I]->SetRelativeLocation(FVector(I<2?0:W,I%2?H:0,900));
        Fills[I]->SetAttenuationRadius(FMath::Max(W,H)*.8);
    }
    Ok &= AddPiece(FVector(2000,0,2), FVector(30,1200,4), false);
    Ok &= AddPiece(FVector(W,H*0.4,2), FVector(1200,30,4), false);
    Ok &= AddPiece(FVector(W*0.6,H,2), FVector(30,1200,4), false);
    Ok &= AddPiece(FVector(0,H*0.6,2), FVector(1200,30,4), false);
    for (const auto& Zone : Course.HeatZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Zone : Course.WaterZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Zone : Course.WindZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Zone : Course.CorrosionZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Zone : Course.GravityZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Zone : Course.OrganicZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Root : Course.RootObstacles())
    {
        if (AddPiece(Root.GetCenter(),Root.GetSize(),true))
            Pieces.Last()->ComponentTags.Add(TEXT("OrganicRoot"));
        else Ok=false;
    }
    for (const auto& Zone : Course.GravelZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Rock : Course.CanyonRocks())
        Ok &= AddPiece(Rock.GetCenter(),Rock.GetSize(),true);
    for (const auto& Zone : Course.LunarZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Meteor : Course.MeteorObstacles())
        Ok &= AddPiece(Meteor.GetCenter(),Meteor.GetSize(),true);
    for (const auto& Zone : Course.UrbanZones())
    {
        const FVector Center=Zone.GetCenter(), Size=Zone.GetSize();
        Ok &= AddPiece(FVector(Center.X,Center.Y,3),FVector(Size.X,Size.Y,6),false);
    }
    for (const auto& Barrier : Course.UrbanBarriers())
        Ok &= AddPiece(Barrier.GetCenter(),Barrier.GetSize(),true);
    return Ok;
}
