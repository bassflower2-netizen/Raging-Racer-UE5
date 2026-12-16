#include "GreyboxTrack.h"
#include "PrototypeVisualPalette.h"
#include "TrackRoadGeometry.h"
#include "PrototypeWorldScenery.h"
#include "PrototypeTrackGuidance.h"
#include "PrototypeTrackFinish.h"
#include "PrototypeWorldLighting.h"
#include "DefinedTrackObstacles.h"
#include "ProceduralMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

AGreyboxTrack::AGreyboxTrack()
{
    PrimaryActorTick.bCanEverTick = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    auto* Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("FixtureSun"));
    Sun->SetupAttachment(GetRootComponent());
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetRelativeRotation(FRotator(-60,-35,0));
    Sun->SetIntensity(4.0f);
    WorldFog=CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("WorldFog"));
    WorldFog->SetupAttachment(GetRootComponent());
    WorldFog->SetFogDensity(0.f);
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
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
    ScenerySphere=Sphere.Object;SceneryCone=Cone.Object;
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

bool AGreyboxTrack::BuildDefinedRoad(const RagingRacer::FTrackDefinition& Definition,const TArray<RagingRacer::FDefinedEnvironmentZone>& Zones,const FString& World)
{
    using namespace RagingRacer;
    if(!HasAuthority()||!Cube||DefinedRoad||!Pieces.IsEmpty())return false;
    FTrackRoadPlan Plan;
    if(!BuildTrackRoadPlan(Definition,Plan)||!ValidateDefinedZones(Definition,Zones))return false;
    TArray<FDefinedTrackObstacle> Obstacles;
    if(!BuildDefinedTrackObstacles(Definition,Plan,Zones,Obstacles))return false;
    FWorldScenery Scenery;
    const bool HasScenery=BuildPrototypeWorldScenery(World,Definition,Plan,Scenery);
    FTrackFinishProfile FinishProfile;
    const bool HasFinish=ResolveTrackFinish(World,FinishProfile);
    const auto RGB=[](const FVector& V){return FLinearColor(float(V.X),float(V.Y),float(V.Z));};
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
    if(TintPrototypeMesh(DefinedRoad.Get(),0,HasScenery?RGB(Scenery.Road):FLinearColor(.16,.12,.08),PaletteBase)&&HasFinish)
        ApplyPrototypeFinishScalars(DefinedRoad.Get(),0,FinishProfile.Roughness,FinishProfile.Metallic);
    // Distinct nonblocking mesh sections; material styling remains provisional.
    int32 Section=1;
    for(const auto& Zone:Zones)
    {
        TArray<FVector> V;TArray<int32> T;
        if(!BuildDefinedZoneOverlay(Definition,Plan,Zone,V,T)){Ok=false;break;}
        TArray<FVector> N;N.Init(FVector::UpVector,V.Num());
        TArray<FVector2D> U;
        TArray<FLinearColor> Colors;
        const FLinearColor ZoneColor=Zone.Kind==EDefinedZoneKind::Heat?FLinearColor(1,.20,.025,1):
            Zone.Kind==EDefinedZoneKind::Mud?FLinearColor(.26,.17,.08,1):
            Zone.Kind==EDefinedZoneKind::ShallowWater?FLinearColor(.05,.70,.65,1):
            Zone.Kind==EDefinedZoneKind::DeepWater?FLinearColor(.015,.16,.55,1):
            Zone.Kind==EDefinedZoneKind::Wind?(Zone.WindSide>0?FLinearColor(.72,.80,.85,1):FLinearColor(.48,.60,.78,1)):
            Zone.Kind==EDefinedZoneKind::Corrosion?FLinearColor(.35,.95,.04,1):
            Zone.Kind==EDefinedZoneKind::CorrosiveMist?FLinearColor(.65,.72,.24,1):
            Zone.Kind==EDefinedZoneKind::HighGravity?FLinearColor(.58,.13,.64,1):
            Zone.Kind==EDefinedZoneKind::LowGravity?FLinearColor(.26,.65,.95,1):
            Zone.Kind==EDefinedZoneKind::OrganicFloor?FLinearColor(.22,.38,.08,1):
            Zone.Kind==EDefinedZoneKind::Spores?FLinearColor(.80,.48,.72,1):
            Zone.Kind==EDefinedZoneKind::Gravel?FLinearColor(.58,.42,.26,1):
            Zone.Kind==EDefinedZoneKind::Lunar?FLinearColor(.48,.52,.62,1):
            Zone.Kind==EDefinedZoneKind::ZeroGravity?FLinearColor(.62,.42,.90,1):
            Zone.Kind==EDefinedZoneKind::Urban?FLinearColor(.30,.34,.40,1):
            Zone.Kind==EDefinedZoneKind::SlickPavement?FLinearColor(.12,.25,.32,1):
            FLinearColor(.35,.75,1,1);
        for(const auto& P:V){U.Add(FVector2D(P.X/100,P.Y/100));Colors.Add(ZoneColor);}
        DefinedRoad->CreateMeshSection_LinearColor(Section,V,T,N,U,Colors,TArray<FProcMeshTangent>{},false);
        TintPrototypeMesh(DefinedRoad.Get(),Section,ZoneColor,PaletteBase);
        ++Section;
    }
    for(const auto* Edge:{&Plan.LeftEdge,&Plan.RightEdge})
        for(int32 I=0;I<Edge->Num();++I)
        {
            const FVector A=(*Edge)[I],B=(*Edge)[(I+1)%Edge->Num()],D=B-A;
            const bool Added=AddPiece((A+B)*.5+FVector(0,0,300),FVector(D.Size2D()+100,100,600),true,D.Rotation().Yaw);
            Ok &= Added;
            if(Added)TintPrototypeMesh(Pieces.Last().Get(),0,HasScenery?RGB(Scenery.Wall):FLinearColor(.65,.31,.12));
        }
    for(const auto& Obstacle:Obstacles)
    {
        const bool Added=AddPiece(Obstacle.Center,Obstacle.Size,true,Obstacle.Forward.Rotation().Yaw);
        Ok &= Added;
        if(Added)
        {
            const bool bRoot=Obstacle.Kind==EDefinedObstacleKind::Root;
            const bool bMeteor=Obstacle.Kind==EDefinedObstacleKind::Meteor;
            const bool bBarrier=Obstacle.Kind==EDefinedObstacleKind::UrbanBarrier;
            Pieces.Last()->ComponentTags.Add(bRoot?TEXT("OrganicRoot"):bMeteor?TEXT("Meteor"):bBarrier?TEXT("UrbanBarrier"):TEXT("CanyonRock"));
            TintPrototypeMesh(Pieces.Last().Get(),0,bRoot?FLinearColor(.30,.19,.09):bMeteor?FLinearColor(.34,.36,.42):bBarrier?FLinearColor(.42,.43,.46):FLinearColor(.48,.28,.16));
        }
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
        FWorldLightProfile Light;
        TArray<FWorldFillPlacement> FillPlan;
        if(ResolveWorldLighting(World,Light)&&BuildWorldFillPlan(Definition,FillPlan))
        {
            TArray<UDirectionalLightComponent*> Suns;
            GetComponents(Suns);
            for(auto* Sun:Suns)
            {
                Sun->SetRelativeRotation(FRotator(Light.Pitch,Light.Yaw,0));
                Sun->SetIntensity(float(Light.SunIntensity));
                Sun->SetLightColor(RGB(Light.Sun));
            }
            TArray<UPointLightComponent*> Fills;
            GetComponents(Fills);
            FWorldLightAccent Accent;
            const bool HasAccent=ResolveWorldLightAccent(World,Accent);
            const bool Animate=HasAccent&&Accent.Amplitude>0&&GetNetMode()!=NM_DedicatedServer&&
                !FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke"))&&
                !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke"));
            ActiveWorldLight=Light;ActiveLightAccent=Accent;
            AnimatedFills.Reset();LightTime=LightAccumulator=0;
            for(int32 I=0;I<Fills.Num()&&I<FillPlan.Num();++I)
            {
                Fills[I]->SetRelativeLocation(FillPlan[I].Center);
                Fills[I]->SetAttenuationRadius(float(FillPlan[I].Radius));
                Fills[I]->SetIntensity(float(Light.FillIntensity));
                Fills[I]->SetLightColor(RGB(HasAccent?WorldFillTint(Light,Accent,I):Light.Fill));
                Fills[I]->SetCastShadows(false);
                if(Animate)AnimatedFills.Add(Fills[I]);
            }
            if(WorldFog)
            {
                WorldFog->SetFogInscatteringColor(RGB(Light.Fog));
                WorldFog->SetFogDensity(float(Light.FogDensity));
                WorldFog->SetFogMaxOpacity(float(Light.FogOpacity));
                WorldFog->SetStartDistance(1800.f);
            }
        }
        // Two optional local, shadow-free lights. Build only after collecting
        // the four world fills, so they cannot enter the ambient animation.
        if(GetNetMode()!=NM_DedicatedServer&&
            !FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke"))&&
            !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke")))
        {
            TArray<FWorldFillPlacement> StartPlan;
            if(BuildStartZoneLightPlan(Definition,StartPlan))
                for(const auto& P:StartPlan)
                {
                    auto* ZoneLight=NewObject<UPointLightComponent>(this);
                    if(!IsValid(ZoneLight))continue;
                    AddInstanceComponent(ZoneLight);
                    ZoneLight->SetupAttachment(GetRootComponent());
                    ZoneLight->SetMobility(EComponentMobility::Movable);
                    ZoneLight->SetRelativeLocation(P.Center);
                    ZoneLight->SetAttenuationRadius(float(P.Radius));
                    ZoneLight->SetCastShadows(false);
                    ZoneLight->SetIntensity(0.f);
                    ZoneLight->RegisterComponent();
                    if(ZoneLight->IsRegistered())StartZoneLights.Add(ZoneLight);
                    else ZoneLight->DestroyComponent();
                }
        }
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
            TintPrototypeMesh(Ground,0,HasScenery?RGB(Scenery.Ground):FLinearColor(.57,.34,.15));
        }
        const auto MakeMarkings=[&](const FLinearColor& Color,UStaticMesh* Shape=nullptr)->UInstancedStaticMeshComponent*
        {
            auto* Mesh=NewObject<UInstancedStaticMeshComponent>(this);
            if(!IsValid(Mesh))return nullptr;
            AddInstanceComponent(Mesh);
            Mesh->SetupAttachment(GetRootComponent());
            Mesh->SetMobility(EComponentMobility::Movable);
            Mesh->SetStaticMesh(Shape?Shape:Cube.Get());
            Mesh->SetCollisionProfileName(TEXT("NoCollision"));
            Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Mesh->SetGenerateOverlapEvents(false);
            Mesh->SetCanEverAffectNavigation(false);
            Mesh->SetCastShadow(false);
            Mesh->RegisterComponent();
            if(!Mesh->IsRegistered()){Mesh->DestroyComponent();return nullptr;}
            TintPrototypeMesh(Mesh,0,Color);
            return Mesh;
        };
        // At most nine instanced mesh groups, bounded object count. All
        // scenery uses the same noncolliding factory as lane markings.
        if(HasScenery)
        {
            UInstancedStaticMeshComponent* Groups[3][3]={};
            TArray<FSceneryMotion> MotionPlan;
            if(GetNetMode()!=NM_DedicatedServer&&
                !FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke"))&&
                !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke")))
                BuildSceneryMotionPlan(Scenery,MotionPlan);
            AnimatedSceneryMeshes.Reset();AnimatedSceneryIndices.Reset();AnimatedSceneryMotions.Reset();
            SceneryTime=SceneryAccumulator=0;
            for(int32 PartIndex=0;PartIndex<Scenery.Parts.Num();++PartIndex)
            {
                const auto& P=Scenery.Parts[PartIndex];
                const int32 S=static_cast<int32>(P.Shape);
                auto*& Mesh=Groups[S][P.Tint];
                if(!Mesh)
                {
                    UStaticMesh* Shape=S==1?ScenerySphere.Get():S==2?SceneryCone.Get():Cube.Get();
                    Mesh=MakeMarkings(RGB(Scenery.Colors[P.Tint]),Shape);
                }
                if(IsValid(Mesh))
                {
                    const int32 Instance=Mesh->AddInstance(FTransform(FRotator(0,P.Yaw,0),P.Center,P.Size/100.0));
                    if(Instance!=INDEX_NONE)
                        for(const auto& Motion:MotionPlan)
                            if(Motion.PartIndex==PartIndex)
                            {
                                AnimatedSceneryMeshes.Add(Mesh);
                                AnimatedSceneryIndices.Add(Instance);
                                AnimatedSceneryMotions.Add(Motion);
                                break;
                            }
                }
            }
        }
        // Visual guidance uses the same noncolliding instance factory.
        TArray<FTrackGuideMark> Guides;
        if(BuildPrototypeTrackGuidance(Definition,Plan,Guides))
        {
            UInstancedStaticMeshComponent* GuideGroups[3]={};
            const FLinearColor GuideColors[]={HasFinish?RGB(FinishProfile.EdgeTint):FLinearColor(.90f,.94f,1.f),
                FLinearColor(1.f,.40f,.045f),FLinearColor(.76f,.89f,1.f)};
            for(const auto& Guide:Guides)
            {
                const int32 I=static_cast<int32>(Guide.Kind);
                auto*& Mesh=GuideGroups[I];
                if(!Mesh)Mesh=MakeMarkings(GuideColors[I]);
                if(IsValid(Mesh))Mesh->AddInstance(FTransform(Guide.Forward.Rotation(),Guide.Center,Guide.Size/100.0));
            }
        }
        // One nonblocking mesh group for local ambient particles. No work
        // in headless smoke runs; allocation occurs only once per track.
        if(GetNetMode()!=NM_DedicatedServer &&
            !FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke")) &&
            !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke")) &&
            ResolvePrototypeWeather(World,WeatherProfile)&&WeatherProfile.Count>0)
        {
            WeatherMesh=MakeMarkings(RGB(WeatherProfile.Color),
                WeatherProfile.Kind==EWeatherKind::Snow||WeatherProfile.Kind==EWeatherKind::Spores?ScenerySphere.Get():Cube.Get());
            if(IsValid(WeatherMesh.Get()))
            {
                const auto& Nodes=Definition.GetNodes();
                for(int32 I=0;I<WeatherProfile.Count;++I)
                {
                    FWeatherParticlePose Pose;
                    if(SampleWeatherPose(WeatherProfile,I,0,Nodes[0],Pose))
                        WeatherMesh->AddInstance(FTransform(Pose.Direction.Rotation(),Pose.Position,Pose.Size/100.0));
                }
                WeatherMesh->SetVisibility(false);
            }
        }
        // Low-profile surface details share one instanced, nonblocking mesh.
        // Leave gates and environment overlays visually distinct.
        TArray<FSurfaceAccent> SurfaceAccents;
        if(HasFinish&&BuildSurfaceAccents(Definition,Plan,Zones,FinishProfile,SurfaceAccents)&&!SurfaceAccents.IsEmpty())
        {
            auto* SurfaceMesh=MakeMarkings(RGB(FinishProfile.SurfaceAccent));
            if(IsValid(SurfaceMesh))
                for(const auto& Accent:SurfaceAccents)
                    SurfaceMesh->AddInstance(FTransform(Accent.Forward.Rotation(),Accent.Center,Accent.Size/100.0));
        }
        auto* Markings=MakeMarkings(HasFinish?RGB(FinishProfile.CenterTint):FLinearColor(.91,.73,.36));
        if(IsValid(Markings))
        {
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

        // Two-row checkerboard above the original start marker. Use the
        // physical gate width rather than nominal segment width.
        const auto Gates=Definition.Gates();
        if(!Gates.IsEmpty())
        {
            const auto& Start=Gates[0];
            const FVector Side=FVector::CrossProduct(FVector::UpVector,Start.Forward);
            auto* White=MakeMarkings(FLinearColor(.95,.95,.95));
            auto* Dark=MakeMarkings(FLinearColor(.025,.025,.025));
            if(IsValid(White)&&IsValid(Dark))
            {
                const int32 Columns=FMath::Clamp(FMath::CeilToInt(Start.HalfWidth*2/85.0),4,64);
                const double CellWidth=Start.HalfWidth*2/Columns;
                for(int32 Row=0;Row<2;++Row)
                    for(int32 Col=0;Col<Columns;++Col)
                    {
                        const FVector P=Start.Center+Side*(-Start.HalfWidth+(Col+.5)*CellWidth)
                            +Start.Forward*((Row-.5)*60.0)-FVector(0,0,114);
                        if(!IsInsideRoad(Plan,P,25))continue;
                        auto* Mesh=(Row+Col)%2?Dark:White;
                        Mesh->AddInstance(FTransform(Start.Forward.Rotation(),P,FVector(.60,CellWidth/100.0,.02)));
                    }
            }
        }
        // Gate-specific contrasting brackets remain above the surface and
        // use the shared noncolliding instanced factory. No gate-state changes.
        TArray<FGateAccent> GateAccents;
        if(BuildGateAccents(Definition,Plan,GateAccents))
        {
            // A single optional overlay reuses validated footprints, with
            // a small Z offset. No new material per checkpoint or per frame.
            if(GetNetMode()!=NM_DedicatedServer&&
                !FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke"))&&
                !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke")))
            {
                CheckpointHighlight=MakeMarkings(FLinearColor(.20f,1.f,.32f));
                if(IsValid(CheckpointHighlight.Get()))
                {
                    HighlightAccents=GateAccents;
                    HighlightGateCount=Definition.GetGateCount();
                    CheckpointHighlight->SetVisibility(false);
                }
            }
            UInstancedStaticMeshComponent* AccentGroups[2]={};
            for(const auto& Accent:GateAccents)
            {
                const int32 Group=Accent.GateIndex==0?0:1;
                auto*& Mesh=AccentGroups[Group];
                if(!Mesh)Mesh=MakeMarkings(Group==0?FLinearColor(.18f,.85f,.95f):FLinearColor(1.f,.48f,.075f));
                if(IsValid(Mesh))
                    Mesh->AddInstance(FTransform(Accent.Forward.Rotation(),Accent.Center,Accent.Size/100.0));
            }
        }
        // Forward-facing chevrons before each non-start checkpoint, offset
        // from the center dashes. Validate all four corners of each arm.
        auto* Arrows=MakeMarkings(FLinearColor(.95,.83,.47));
        if(IsValid(Arrows))
        {
            const auto& Distances=Definition.GetGateDistances();
            for(int32 G=1;G<Distances.Num();++G)
            {
                FVector P,F;double Width;
                if(!Definition.Sample(Distances[G]-550.0,P,F,Width))continue;
                const FVector R=FVector::CrossProduct(FVector::UpVector,F);
                for(double Lane:{-1.0,1.0})
                {
                    const FVector Tip=P+R*(Lane*FMath::Min(Width*.45,280.0));
                    for(double Side:{-1.0,1.0})
                    {
                        const FVector Tail=Tip-F*140+R*(Side*100);
                        const FVector Along=(Tip-Tail).GetSafeNormal2D();
                        const FVector Across=FVector::CrossProduct(FVector::UpVector,Along);
                        bool Fits=true;
                        for(const auto& End:{Tip,Tail})
                            for(double Edge:{-1.0,1.0})
                                Fits &= IsInsideRoad(Plan,End+Across*(Edge*12),50);
                        if(Fits)
                            Arrows->AddInstance(FTransform(Along.Rotation(),(Tip+Tail)*.5-FVector(0,0,115),
                                FVector(FVector::Dist2D(Tip,Tail)/100.0,.24,.02)));
                    }
                }
            }
        }
    }
    return Ok;
}

void AGreyboxTrack::UpdateCheckpointHighlight(const RagingRacer::FRaceDirectorState& Race,const FGuid& Player)
{
    using namespace RagingRacer;
    if(!IsValid(CheckpointHighlight.Get()))return;
    const int32 Gate=ReadHighlightedGate(Race,Player,HighlightGateCount);
    if(Gate==LastHighlightedGate)return;
    LastHighlightedGate=Gate;
    CheckpointHighlight->ClearInstances();
    if(Gate!=INDEX_NONE)
        for(const auto& Accent:HighlightAccents)
            if(Accent.GateIndex==Gate)
                CheckpointHighlight->AddInstance(FTransform(Accent.Forward.Rotation(),Accent.Center+FVector(0,0,3),Accent.Size/100.));
    CheckpointHighlight->SetVisibility(CheckpointHighlight->GetInstanceCount()>0);
}

void AGreyboxTrack::UpdateStartZoneLighting(const RagingRacer::FRaceDirectorState& Race)
{
    using namespace RagingRacer;
    const auto Light=ReadStartZoneLight(Race);
    if(Light.State==LastStartZoneLight)return;
    LastStartZoneLight=Light.State;
    for(const auto& Entry:StartZoneLights)
        if(IsValid(Entry.Get()))
        {
            Entry->SetLightColor(FLinearColor(float(Light.Tint.X),float(Light.Tint.Y),float(Light.Tint.Z)));
            Entry->SetIntensity(float(Light.Intensity));
        }
}

void AGreyboxTrack::UpdatePrototypeWeather(double Seconds,const FVector& Focus)
{
    using namespace RagingRacer;
    if(!FMath::IsFinite(Seconds)||Seconds<=0||Focus.ContainsNaN())return;
    if(!AnimatedFills.IsEmpty())
    {
        LightTime+=FMath::Min(Seconds,.25);
        LightAccumulator+=FMath::Min(Seconds,.25);
        if(LightAccumulator>=.10)
        {
            LightAccumulator=0;
            for(int32 I=0;I<AnimatedFills.Num();++I)
                if(IsValid(AnimatedFills[I].Get()))
                    AnimatedFills[I]->SetIntensity(float(WorldFillIntensity(ActiveWorldLight,ActiveLightAccent,I,LightTime)));
        }
    }
    if(!AnimatedSceneryMotions.IsEmpty())
    {
        SceneryTime+=FMath::Min(Seconds,.25);
        SceneryAccumulator+=FMath::Min(Seconds,.25);
        if(SceneryAccumulator>=.10)
        {
            SceneryAccumulator=0;
            for(int32 I=0;I<AnimatedSceneryMotions.Num();++I)
            {
                auto* Mesh=AnimatedSceneryMeshes[I].Get();
                FSceneryPart Pose;
                if(IsValid(Mesh)&&SampleSceneryMotion(AnimatedSceneryMotions[I],SceneryTime,Pose))
                {
                    bool LastForMesh=true;
                    for(int32 J=I+1;J<AnimatedSceneryMeshes.Num();++J)
                        if(AnimatedSceneryMeshes[J].Get()==Mesh){LastForMesh=false;break;}
                    Mesh->UpdateInstanceTransform(AnimatedSceneryIndices[I],
                        FTransform(FRotator(0,Pose.Yaw,0),Pose.Center,Pose.Size/100.),false,LastForMesh,true);
                }
            }
        }
    }
    if(!IsValid(WeatherMesh.Get()))return;
    WeatherTime+=FMath::Min(Seconds,.25);
    WeatherAccumulator+=FMath::Min(Seconds,.25);
    if(WeatherAccumulator<.05)return;
    WeatherAccumulator=0;
    const int32 Count=WeatherMesh->GetInstanceCount();
    if(Count!=WeatherProfile.Count)return;
    for(int32 I=0;I<Count;++I)
    {
        FWeatherParticlePose Pose;
        if(SampleWeatherPose(WeatherProfile,I,WeatherTime,Focus,Pose))
            WeatherMesh->UpdateInstanceTransform(I,FTransform(Pose.Direction.Rotation(),Pose.Position,Pose.Size/100.0),
                false,I==Count-1,true);
    }
    if(!WeatherMesh->IsVisible())WeatherMesh->SetVisibility(true);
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
