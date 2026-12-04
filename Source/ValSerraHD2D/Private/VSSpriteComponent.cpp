#include "VSSpriteComponent.h"

#include "VSCoreLogic.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

#if WITH_EDITOR
#include "Editor.h"
#include "LevelEditorViewport.h"
#endif

namespace VSSpriteParams
{
	static const FName SpriteSheet(TEXT("SpriteSheet"));
	static const FName Frame(TEXT("Frame"));
	static const FName ColumnsP(TEXT("Columns"));
	static const FName RowsP(TEXT("Rows"));
	static const FName FlipX(TEXT("FlipX"));
	static const FName Flash(TEXT("FlashAmount"));
	static const FName FlashColor(TEXT("FlashColor"));
	static const FName Opacity(TEXT("Opacity"));
	static const FName Ambient(TEXT("AmbientFloor"));
	static const FName TintP(TEXT("Tint"));
	static const FName Emissive(TEXT("EmissiveBoost"));

	/** Gain de luminosité commun à tous les sprites (essai : -VSSpriteGain=0.8). Sous le soleil, les tons clairs
	 *  des planches (peau, cheveux blancs) montent dans l'épaule du tonemapper et blanchissent. */
	float SpriteGain()
	{
		static const float Gain = []()
		{
			float G = 1.f;
			FParse::Value(FCommandLine::Get(), TEXT("VSSpriteGain="), G);
			return FMath::Clamp(G, 0.1f, 2.f);
		}();
		return Gain;
	}

	FLinearColor Gained(const FLinearColor& C)
	{
		const float G = SpriteGain();
		return FLinearColor(C.R * G, C.G * G, C.B * G, C.A);
	}
}

UVSSpriteComponent::UVSSpriteComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork;
	bTickInEditor = true;

	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetGenerateOverlapEvents(false);
	CanCharacterStepUpOn = ECB_No;
	bUseAsyncCooking = false;
	CastShadow = true;
	bCastShadowAsTwoSided = true;
	// La rotation est pilotée chaque image : on ne veut pas hériter de celle de l'acteur.
	SetUsingAbsoluteRotation(true);

	SpriteMaterial = TSoftObjectPtr<UMaterialInterface>(FSoftObjectPath(TEXT("/Game/ValSerra/Materials/M_VSSprite.M_VSSprite")));
}

void UVSSpriteComponent::OnRegister()
{
	Super::OnRegister();
	RebuildQuad();
	EnsureMaterial();
	if (CurrentAnim.IsNone())
	{
		PlayAnimation(DefaultAnimation, true);
	}
	UpdateOrientation();
}

void UVSSpriteComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UWorld* World = GetWorld())
	{
		for (TActorIterator<ADirectionalLight> It(World); It; ++It)
		{
			LightYaw = It->GetActorRotation().Yaw;
			break;
		}
	}
	RebuildQuad();
	EnsureMaterial();
	PlayAnimation(DefaultAnimation, true);
}

float UVSSpriteComponent::ComputePitchScale() const
{
	if (!bCompensateCameraPitch || FacingMode != EVSSpriteFacingMode::FaceCamera)
	{
		return 1.f;
	}

	float Pitch = 0.f;
	const UWorld* World = GetWorld();
	if (World && World->IsGameWorld())
	{
		if (const APlayerController* PC = World->GetFirstPlayerController())
		{
			if (PC->PlayerCameraManager)
			{
				Pitch = PC->PlayerCameraManager->GetCameraRotation().Pitch;
			}
		}
	}
	// Limite : au-delà de 60° la compensation déformerait trop le personnage.
	const float Clamped = FMath::Clamp(FMath::Abs(Pitch), 0.f, 60.f);
	return 1.f / FMath::Cos(FMath::DegreesToRadians(Clamped));
}

FVector2D UVSSpriteComponent::GetWorldSize() const
{
	const float Scale = BuiltPitchScale > 0.f ? BuiltPitchScale : 1.f;
	return FVector2D(FramePixels.X * PixelSizeCm, FramePixels.Y * PixelSizeCm * Scale);
}

void UVSSpriteComponent::RebuildQuad()
{
	const float PitchScale = ComputePitchScale();
	BuiltPitchScale = PitchScale;

	const float S = PixelSizeCm;
	const float W = static_cast<float>(FramePixels.X);
	const float H = static_cast<float>(FramePixels.Y);

	// Repère local : normale +X (vers la caméra), +Y = gauche de l'écran, +Z = haut.
	const float YLeft = PivotPixels.X * S;
	const float YRight = (PivotPixels.X - W) * S;
	const float ZTop = PivotPixels.Y * S * PitchScale;
	const float ZBottom = (PivotPixels.Y - H) * S * PitchScale;

	TArray<FVector> Vertices = {
		FVector(0.f, YLeft, ZTop),     // 0 haut-gauche   uv(0,0)
		FVector(0.f, YRight, ZTop),    // 1 haut-droite   uv(1,0)
		FVector(0.f, YRight, ZBottom), // 2 bas-droite    uv(1,1)
		FVector(0.f, YLeft, ZBottom)   // 3 bas-gauche    uv(0,1)
	};
	TArray<int32> Triangles = {0, 2, 1, 0, 3, 2};
	TArray<FVector> Normals = {FVector::ForwardVector, FVector::ForwardVector, FVector::ForwardVector, FVector::ForwardVector};
	TArray<FVector2D> UV0 = {FVector2D(0, 0), FVector2D(1, 0), FVector2D(1, 1), FVector2D(0, 1)};
	TArray<FLinearColor> Colors = {FLinearColor::White, FLinearColor::White, FLinearColor::White, FLinearColor::White};
	// Tangente = direction des U croissants = vers la droite de l'écran = -Y local.
	TArray<FProcMeshTangent> Tangents = {FProcMeshTangent(0, -1, 0), FProcMeshTangent(0, -1, 0), FProcMeshTangent(0, -1, 0), FProcMeshTangent(0, -1, 0)};

	CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UV0, Colors, Tangents, false);
	if (MID)
	{
		SetMaterial(0, MID);
	}
}

void UVSSpriteComponent::EnsureMaterial()
{
	UMaterialInterface* Base = SpriteMaterial.LoadSynchronous();
	if (!Base)
	{
		return;
	}
	if (!MID || LoadedBaseMaterial != Base)
	{
		MID = UMaterialInstanceDynamic::Create(Base, this);
		LoadedBaseMaterial = Base;
	}
	if (UTexture2D* Tex = SpriteSheet.LoadSynchronous())
	{
		MID->SetTextureParameterValue(VSSpriteParams::SpriteSheet, Tex);
	}
	MID->SetScalarParameterValue(VSSpriteParams::ColumnsP, static_cast<float>(Columns));
	MID->SetScalarParameterValue(VSSpriteParams::RowsP, static_cast<float>(Rows));
	MID->SetScalarParameterValue(VSSpriteParams::Ambient, AmbientFloor);
	MID->SetScalarParameterValue(VSSpriteParams::Emissive, EmissiveBoost);
	MID->SetVectorParameterValue(VSSpriteParams::TintP, VSSpriteParams::Gained(Tint));
	SetMaterial(0, MID);
	UpdateFrame();
}

void UVSSpriteComponent::PlayAnimation(FName Name, bool bRestart)
{
	if (!bRestart && Name == CurrentAnim)
	{
		return;
	}
	if (!Animations.Contains(Name))
	{
		return;
	}
	CurrentAnim = Name;
	AnimTime = 0.f;
	UpdateFrame();
}

void UVSSpriteComponent::SetFlipX(bool bInFlip)
{
	bFlipX = bInFlip;
	if (MID)
	{
		MID->SetScalarParameterValue(VSSpriteParams::FlipX, bFlipX ? 1.f : 0.f);
	}
}

bool UVSSpriteComponent::IsAnimationFinished() const
{
	if (const FVSSpriteAnimDef* Def = Animations.Find(CurrentAnim))
	{
		VSLogic::FSpriteAnim A{Def->Row, Def->FirstColumn, Def->NumFrames, Def->FramesPerSecond, Def->bLoop};
		return VSLogic::IsFinished(A, AnimTime);
	}
	return true;
}

void UVSSpriteComponent::SetFlash(float Amount, FLinearColor Color)
{
	if (MID)
	{
		MID->SetScalarParameterValue(VSSpriteParams::Flash, FMath::Clamp(Amount, 0.f, 1.f));
		MID->SetVectorParameterValue(VSSpriteParams::FlashColor, Color);
	}
}

void UVSSpriteComponent::SetOpacity(float InOpacity)
{
	if (MID)
	{
		MID->SetScalarParameterValue(VSSpriteParams::Opacity, FMath::Clamp(InOpacity, 0.f, 1.f));
	}
}

void UVSSpriteComponent::SetTint(FLinearColor InTint)
{
	Tint = InTint;
	if (MID)
	{
		MID->SetVectorParameterValue(VSSpriteParams::TintP, VSSpriteParams::Gained(Tint));
	}
}

void UVSSpriteComponent::UpdateFrame()
{
	if (Leader)
	{
		CurrentFrame = Leader->GetCurrentSheetFrame();
		bFlipX = Leader->GetFlipX();
	}
	else if (const FVSSpriteAnimDef* Def = Animations.Find(CurrentAnim))
	{
		VSLogic::FSpriteAnim A{Def->Row, Def->FirstColumn, Def->NumFrames, Def->FramesPerSecond, Def->bLoop};
		CurrentFrame = VSLogic::SheetFrame(A, AnimTime, Columns);
	}
	if (MID)
	{
		MID->SetScalarParameterValue(VSSpriteParams::Frame, static_cast<float>(CurrentFrame));
		MID->SetScalarParameterValue(VSSpriteParams::FlipX, bFlipX ? 1.f : 0.f);
	}
}

void UVSSpriteComponent::UpdateOrientation()
{
	float Yaw = GetComponentRotation().Yaw;
	switch (FacingMode)
	{
	case EVSSpriteFacingMode::FaceCamera:
	{
		bool bFound = false;
		const UWorld* World = GetWorld();
		if (World && World->IsGameWorld())
		{
			if (const APlayerController* PC = World->GetFirstPlayerController())
			{
				if (PC->PlayerCameraManager)
				{
					Yaw = PC->PlayerCameraManager->GetCameraRotation().Yaw + 180.f;
					bFound = true;
				}
			}
		}
#if WITH_EDITOR
		if (!bFound && GCurrentLevelEditingViewportClient)
		{
			Yaw = GCurrentLevelEditingViewportClient->GetViewRotation().Yaw + 180.f;
			bFound = true;
		}
#endif
		break;
	}
	case EVSSpriteFacingMode::FaceLight:
		// Plan perpendiculaire à la direction horizontale du soleil : silhouette complète projetée.
		Yaw = LightYaw + 180.f;
		break;
	case EVSSpriteFacingMode::Fixed:
		if (const AActor* Owner = GetOwner())
		{
			Yaw = Owner->GetActorRotation().Yaw;
		}
		break;
	}
	SetWorldRotation(FRotator(0.f, Yaw, 0.f));
}

void UVSSpriteComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AnimTime += DeltaTime;
	UpdateFrame();
	UpdateOrientation();

	// Reconstruit le quad si la plongée de la caméra a changé (rare : changement de caméra).
	const float PitchScale = ComputePitchScale();
	if (FMath::Abs(PitchScale - BuiltPitchScale) > 0.01f)
	{
		RebuildQuad();
	}
}

#if WITH_EDITOR
void UVSSpriteComponent::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	RebuildQuad();
	MID = nullptr;
	EnsureMaterial();
	PlayAnimation(DefaultAnimation, true);
}
#endif
