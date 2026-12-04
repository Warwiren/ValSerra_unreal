#include "VSAmbientMotes.h"

#include "Camera/PlayerCameraManager.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Misc/CommandLine.h"

namespace
{
	const TCHAR* MoteMaterialPath = TEXT("/Game/ValSerra/Materials/M_VSMote.M_VSMote");
	const TCHAR* PlaneMeshPath = TEXT("/Engine/BasicShapes/Plane.Plane");
}

AVSAmbientMotes::AVSAmbientMotes()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostUpdateWork;
	Motes = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Motes"));
	RootComponent = Motes;
	Motes->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Motes->SetCastShadow(false);
	Motes->SetMobility(EComponentMobility::Movable);
	Motes->bAffectDynamicIndirectLighting = false;
	Motes->bAffectDistanceFieldLighting = false;
	Motes->SetGenerateOverlapEvents(false);
}

AVSAmbientMotes* AVSAmbientMotes::SpawnFor(UWorld* World)
{
	if (!World)
	{
		return nullptr;
	}
	int32 Enabled = 1;
	FParse::Value(FCommandLine::Get(), TEXT("VSMotes="), Enabled);
	if (Enabled == 0)
	{
		return nullptr;
	}
	if (!LoadObject<UMaterialInterface>(nullptr, MoteMaterialPath))
	{
		UE_LOG(LogTemp, Warning, TEXT("[ValSerra] Poussières d'ambiance : matériau M_VSMote absent (Setup.bat le crée)"));
		return nullptr;
	}
	FActorSpawnParameters P;
	P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	return World->SpawnActor<AVSAmbientMotes>(AVSAmbientMotes::StaticClass(), FTransform::Identity, P);
}

void AVSAmbientMotes::BeginPlay()
{
	Super::BeginPlay();
	FParse::Value(FCommandLine::Get(), TEXT("VSMotesCount="), Count);
	FParse::Value(FCommandLine::Get(), TEXT("VSMotesStrength="), Strength);
	FParse::Value(FCommandLine::Get(), TEXT("VSMotesSize="), Size);
	Count = FMath::Clamp(Count, 0, 2000);

	UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, PlaneMeshPath);
	UMaterialInterface* Mat = LoadObject<UMaterialInterface>(nullptr, MoteMaterialPath);
	if (!Plane || !Mat || Count == 0)
	{
		SetActorTickEnabled(false);
		return;
	}
	Motes->SetStaticMesh(Plane);
	MID = UMaterialInstanceDynamic::Create(Mat, this);
	MID->SetVectorParameterValue(TEXT("Color"), Color);
	MID->SetScalarParameterValue(TEXT("Strength"), Strength);
	Motes->SetMaterial(0, MID);

	if (const APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		Center = Hero->GetActorLocation() - FVector(0.f, 0.f, Hero->GetSimpleCollisionHalfHeight());
	}
	FRandomStream Rng(1729); // positions reproductibles d'une capture à l'autre
	Data.SetNum(Count);
	Transforms.SetNum(Count);
	for (FMote& M : Data)
	{
		M.Offset = FVector(Rng.FRandRange(-HalfExtent.X, HalfExtent.X), Rng.FRandRange(-HalfExtent.Y, HalfExtent.Y),
			Rng.FRandRange(20.f, Height));
		M.Phase = Rng.FRandRange(0.f, 2.f * PI);
		M.Scale = Rng.FRandRange(0.6f, 1.4f);
	}
	for (int32 I = 0; I < Count; ++I)
	{
		Motes->AddInstance(FTransform::Identity, true);
	}
	Tick(0.f);
}

void AVSAmbientMotes::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (Data.Num() == 0)
	{
		return;
	}
	Time += DeltaSeconds;
	// La boîte suit le héros : un point qui en sort réapparaît de l'autre côté (enroulement).
	if (const APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		const FVector Feet = Hero->GetActorLocation() - FVector(0.f, 0.f, Hero->GetSimpleCollisionHalfHeight());
		const FVector Delta = Feet - Center;
		Center = Feet;
		for (FMote& M : Data)
		{
			M.Offset -= Delta;
		}
	}
	FQuat Facing = FQuat::Identity;
	if (const APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		Facing = FRotationMatrix::MakeFromZ(-Cam->GetCameraRotation().Vector()).ToQuat();
	}
	const float Base = Size / 100.f; // le plan de base mesure 1 m
	for (int32 I = 0; I < Data.Num(); ++I)
	{
		FMote& M = Data[I];
		const float S = M.Phase;
		const FVector Swirl(FMath::Sin(Time * 0.7f + S) * Wander, FMath::Cos(Time * 0.55f + S * 1.3f) * Wander,
			FMath::Sin(Time * 0.9f + S * 0.7f) * Wander * 0.5f);
		M.Offset += (Wind + Swirl) * DeltaSeconds;
		M.Offset.X = FMath::Wrap<double>(M.Offset.X, -HalfExtent.X, HalfExtent.X);
		M.Offset.Y = FMath::Wrap<double>(M.Offset.Y, -HalfExtent.Y, HalfExtent.Y);
		M.Offset.Z = FMath::Wrap<double>(M.Offset.Z, 20.0, Height);
		Transforms[I] = FTransform(Facing, Center + M.Offset, FVector(Base * M.Scale));
	}
	Motes->BatchUpdateInstancesTransforms(0, Transforms, true, true, true);
}
