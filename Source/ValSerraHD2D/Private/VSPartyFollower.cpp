#include "VSPartyFollower.h"

#include "ValSerraHD2D.h"
#include "VSHeroCharacter.h"
#include "VSSpriteComponent.h"
#include "VSSpriteLibrary.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/CapsuleComponent.h"
#include "Engine/Texture2D.h"
#include "CollisionQueryParams.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/PackageName.h"

AVSPartyFollower::AVSPartyFollower()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics; // après le déplacement du héros
	VSSpriteLibrary::ConfigureHero(Sprite);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BlobShadowRadius = 30.f;

	OcclusionGhost = CreateDefaultSubobject<UVSSpriteComponent>(TEXT("OcclusionGhost"));
	OcclusionGhost->SetupAttachment(Root);
}

TArray<FString> AVSPartyFollower::CompanionSheets()
{
	TArray<FString> Out;
	int32 PartySize = 2;
	FParse::Value(FCommandLine::Get(), TEXT("VSParty="), PartySize);
	if (PartySize <= 1)
	{
		return Out;
	}
	// Ilya suit Aren ; si Ilya mène (essai -VSHeroSheet=.../T_Ilya_Hero_64), c'est Aren qui suit.
	FString HeroOverride;
	FParse::Value(FCommandLine::Get(), TEXT("VSHeroSheet="), HeroOverride);
	const TCHAR* Sheet = HeroOverride.Contains(TEXT("Ilya")) ? VSAssetPaths::HeroSheet : VSAssetPaths::CompanionSheet;
	if (FPackageName::DoesPackageExist(FSoftObjectPath(Sheet).GetLongPackageName()))
	{
		Out.Add(Sheet);
	}
	else
	{
		UE_LOG(LogValSerra, Log, TEXT("Groupe : planche du compagnon absente (%s), héros seul"), Sheet);
	}
	return Out;
}

int32 AVSPartyFollower::SpawnParty(ACharacter* Leader)
{
	UWorld* World = Leader ? Leader->GetWorld() : nullptr;
	if (!World)
	{
		return 0;
	}
	int32 N = 0;
	ACharacter* Ahead = Leader;
	for (const FString& Sheet : CompanionSheets())
	{
		FActorSpawnParameters P;
		P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		P.bDeferConstruction = true;
		AVSPartyFollower* F = World->SpawnActor<AVSPartyFollower>(AVSPartyFollower::StaticClass(), Leader->GetActorTransform(), P);
		if (!F)
		{
			continue;
		}
		F->SheetPath = Sheet;
		F->Leader = Leader;               // la file entière suit la piste du héros
		F->FollowDistance = 95.f * (N + 1);
		F->FinishSpawning(Leader->GetActorTransform());
		F->AddTickPrerequisiteActor(Ahead);
		UE_LOG(LogValSerra, Log, TEXT("Groupe : %s suit le héros à %.0f cm"), *Sheet, F->FollowDistance);
		++N;
	}
	return N;
}

FVector AVSPartyFollower::LeaderFeet() const
{
	if (!Leader)
	{
		return GetActorLocation();
	}
	return Leader->GetActorLocation() - FVector(0.f, 0.f, Leader->GetSimpleCollisionHalfHeight());
}

void AVSPartyFollower::ResetTrail()
{
	// Au départ, le compagnon attend à gauche du héros (droite de l'écran = +Y), à la distance de la file.
	const FVector Feet = LeaderFeet();
	const FVector Start = Feet - FVector(0.f, FollowDistance, 0.f);
	Trail.Reset(Start.X, Start.Y, Start.Z);
	Trail.Push(Feet.X, Feet.Y, Feet.Z);
	SetActorLocation(Start);
	LastLocation = Start;
}

void AVSPartyFollower::BeginPlay()
{
	// La planche se choisit avant le BeginPlay des composants (comme -VSHeroSheet pour le héros).
	if (!SheetPath.IsEmpty())
	{
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(SheetPath));
	}
	VSSpriteLibrary::ConfigureShadowProxy(ShadowProxy, Sprite);
	VSSpriteLibrary::ConfigureOcclusionGhost(OcclusionGhost, Sprite);
	Super::BeginPlay();
	ResetTrail();
}

FVector AVSPartyFollower::ComputeGatherOffset(const FVector& TrailPos, const FVector& Feet) const
{
	float Yaw = 0.f;
	if (const APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		Yaw = Cam->GetCameraRotation().Yaw;
	}
	const FRotationMatrix M(FRotator(0.f, Yaw, 0.f));
	const FVector Fwd = M.GetUnitAxis(EAxis::X);
	const FVector Right = M.GetUnitAxis(EAxis::Y);
	const FVector D = TrailPos - Feet;
	// Plongée de 28° : 1 m de profondeur ne fait qu'un demi-mètre à l'écran ; dans l'axe, les sprites se recouvrent.
	if (FMath::Abs(FVector::DotProduct(D, Right)) > 0.6f * FMath::Abs(FVector::DotProduct(D, Fwd)))
	{
		return FVector::ZeroVector;
	}
	FCollisionQueryParams Q(SCENE_QUERY_STAT(VSPartyGather), false, this);
	Q.AddIgnoredActor(Leader);
	const FVector Up(0.f, 0.f, 40.f);
	for (const float Side : {-1.f, 1.f}) // à gauche du meneur d'abord
	{
		const FVector Offset = Right * Side * GatherSideStep;
		FHitResult Hit;
		if (!GetWorld()->SweepSingleByChannel(Hit, TrailPos + Up, TrailPos + Offset + Up, FQuat::Identity, ECC_Pawn,
			FCollisionShape::MakeSphere(22.f), Q))
		{
			return Offset;
		}
	}
	return FVector::ZeroVector;
}

void AVSPartyFollower::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Leader || DeltaSeconds <= 0.f)
	{
		return;
	}
	const FVector Feet = LeaderFeet();
	if (FVector::Dist2D(Feet, GetActorLocation()) > FollowDistance + GatherSideStep + 600.f)
	{
		ResetTrail(); // téléportation du héros
		GatherOffset = FVector::ZeroVector;
	}
	Trail.Push(Feet.X, Feet.Y, Feet.Z);
	float X, Y, Z;
	FVector TrailPos = GetActorLocation() - GatherOffset;
	if (Trail.Sample(Feet.X, Feet.Y, Feet.Z, FollowDistance, X, Y, Z))
	{
		TrailPos = FVector(X, Y, Z);
	}

	// Meneur arrêté depuis un instant : pas de côté si le compagnon est caché derrière lui (ou le cache).
	const bool bLeaderMoving = Leader->GetVelocity().Size2D() > WalkAnimThreshold;
	LeaderIdleTime = bLeaderMoving ? 0.f : LeaderIdleTime + DeltaSeconds;
	FVector Wanted = FVector::ZeroVector;
	if (LeaderIdleTime > 0.35f)
	{
		Wanted = GatherOffset.IsNearlyZero(1.f) ? ComputeGatherOffset(TrailPos, Feet) : GatherOffset.GetSafeNormal() * GatherSideStep;
	}
	GatherOffset = FMath::VInterpConstantTo(GatherOffset, Wanted, DeltaSeconds, 260.f);
	SetActorLocation(TrailPos + GatherOffset);

	// Orientation et animation d'après son propre déplacement, dans le repère de la caméra ; à l'arrêt, elle
	// regarde du même côté que le meneur.
	const FVector Velocity = (GetActorLocation() - LastLocation) / DeltaSeconds;
	LastLocation = GetActorLocation();
	const bool bMoving = Velocity.Size2D() > WalkAnimThreshold;
	if (bMoving)
	{
		float Yaw = 0.f;
		if (const APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
		{
			Yaw = Cam->GetCameraRotation().Yaw;
		}
		const FRotationMatrix M(FRotator(0.f, Yaw, 0.f));
		const FVector2D In(FVector::DotProduct(Velocity, M.GetUnitAxis(EAxis::Y)), FVector::DotProduct(Velocity, M.GetUnitAxis(EAxis::X)));
		const FVector2D Dir = In.GetSafeNormal();
		Facing = VSLogic::ComputeFacing(Dir.X, Dir.Y, Facing);
	}
	else if (!bLeaderMoving)
	{
		if (const AVSHeroCharacter* Hero = Cast<AVSHeroCharacter>(Leader))
		{
			Facing = Hero->GetFacing();
		}
	}
	const FName Anim = VSSpriteLibrary::FacingAnim(bMoving ? TEXT("walk") : TEXT("idle"), static_cast<uint8>(Facing.Facing));
	Sprite->PlayAnimation(Anim);
	Sprite->SetFlipX(Facing.bFlipX);
}
