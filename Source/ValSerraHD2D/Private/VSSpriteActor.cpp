#include "VSSpriteActor.h"

#include "VSSpriteComponent.h"
#include "VSSpriteLibrary.h"
#include "Components/DecalComponent.h"

AVSSpriteActor::AVSSpriteActor()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Sprite = CreateDefaultSubobject<UVSSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Root);
	// Profondeur personnalisée : le fantôme du héros (M_VSSpriteXRay) ne traverse pas un autre personnage.
	Sprite->SetRenderCustomDepth(true);

	ShadowProxy = CreateDefaultSubobject<UVSSpriteComponent>(TEXT("ShadowProxy"));
	ShadowProxy->SetupAttachment(Root);

	BlobShadow = CreateDefaultSubobject<UDecalComponent>(TEXT("BlobShadow"));
	BlobShadow->SetupAttachment(Root);
	VSSpriteLibrary::ConfigureBlobShadow(BlobShadow, BlobShadowRadius);
}

void AVSSpriteActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	VSSpriteLibrary::ConfigureShadowProxy(ShadowProxy, Sprite);
	VSSpriteLibrary::SetShadowProxyEnabled(Sprite, ShadowProxy, bUseShadowProxy);
	VSSpriteLibrary::ConfigureBlobShadow(BlobShadow, BlobShadowRadius);
	VSSpriteLibrary::ApplyBlobShadowMaterial(BlobShadow);
}

void AVSSpriteActor::BeginPlay()
{
	Super::BeginPlay();
	VSSpriteLibrary::ApplyBlobShadowMaterial(BlobShadow);
	SetShadowProxyEnabled(bUseShadowProxy);
}

void AVSSpriteActor::SetShadowProxyEnabled(bool bEnabled)
{
	bUseShadowProxy = bEnabled;
	VSSpriteLibrary::SetShadowProxyEnabled(Sprite, ShadowProxy, bEnabled);
}
