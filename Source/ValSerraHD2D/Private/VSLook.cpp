#include "VSLook.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/Scene.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Misc/CommandLine.h"

namespace
{
	bool ParseColor(const FString& V, FColor& Out)
	{
		TArray<FString> P;
		V.ParseIntoArray(P, TEXT(":"));
		if (P.Num() != 3)
		{
			return false;
		}
		Out = FColor(FCString::Atoi(*P[0]), FCString::Atoi(*P[1]), FCString::Atoi(*P[2]));
		return true;
	}

	bool ParseGain(const FString& V, FLinearColor& Out)
	{
		TArray<FString> P;
		V.ParseIntoArray(P, TEXT(":"));
		if (P.Num() != 3)
		{
			return false;
		}
		Out = FLinearColor(FCString::Atof(*P[0]), FCString::Atof(*P[1]), FCString::Atof(*P[2]), 1.f);
		return true;
	}

	template <typename T>
	T* FirstComponent(UWorld* World)
	{
		if (!World)
		{
			return nullptr;
		}
		for (TActorIterator<AActor> It(World); It; ++It)
		{
			if (T* C = It->FindComponentByClass<T>())
			{
				return C;
			}
		}
		return nullptr;
	}

	FLinearColor FogLuminance(const FColor& C)
	{
		// Même convention que Scripts/Unreal/vs_levels.py : couleur sRGB linéarisée x 0,6.
		return FLinearColor::FromSRGBColor(C) * 0.6f;
	}
}

void VSLook::ApplyPostProcess(const FVSLook& Look, FPostProcessSettings& PP)
{
	if (!Look.bEnabled)
	{
		return;
	}
	PP.bOverride_AutoExposureMethod = true;
	PP.AutoExposureMethod = Look.bManualExposure ? AEM_Manual : AEM_Histogram;
	PP.bOverride_AutoExposureApplyPhysicalCameraExposure = true;
	PP.AutoExposureApplyPhysicalCameraExposure = 0;
	PP.bOverride_AutoExposureBias = true;
	PP.AutoExposureBias = Look.ExposureBias;
	PP.bOverride_LocalExposureHighlightContrastScale = true;
	PP.LocalExposureHighlightContrastScale = Look.LocalHighlightContrast;
	PP.bOverride_LocalExposureShadowContrastScale = true;
	PP.LocalExposureShadowContrastScale = Look.LocalShadowContrast;

	PP.bOverride_WhiteTemp = true;
	PP.WhiteTemp = Look.WhiteTemp;
	PP.bOverride_ColorSaturation = true;
	PP.ColorSaturation = FVector4(Look.Saturation, Look.Saturation, Look.Saturation, 1.f);
	PP.bOverride_ColorContrast = true;
	PP.ColorContrast = FVector4(Look.Contrast, Look.Contrast, Look.Contrast, 1.f);
	PP.bOverride_ColorGainShadows = true;
	PP.ColorGainShadows = FVector4(Look.ShadowGain.R, Look.ShadowGain.G, Look.ShadowGain.B, 1.f);
	PP.bOverride_ColorGainHighlights = true;
	PP.ColorGainHighlights = FVector4(Look.HighlightGain.R, Look.HighlightGain.G, Look.HighlightGain.B, 1.f);

	PP.bOverride_BloomIntensity = true;
	PP.BloomIntensity = Look.BloomIntensity;
	PP.bOverride_VignetteIntensity = true;
	PP.VignetteIntensity = Look.VignetteIntensity;
	PP.bOverride_FilmGrainIntensity = true;
	PP.FilmGrainIntensity = Look.FilmGrain;
	PP.bOverride_SceneFringeIntensity = true;
	PP.SceneFringeIntensity = 0.f;
	PP.bOverride_MotionBlurAmount = true;
	PP.MotionBlurAmount = 0.f;
}

bool VSLook::Parse(const FString& Spec, FVSLook& Look, FVSLightOverrides& Light)
{
	bool bOk = true;
	TArray<FString> Items;
	Spec.TrimQuotes().ParseIntoArray(Items, TEXT(","));
	for (const FString& Item : Items)
	{
		FString K, V;
		if (!Item.Split(TEXT("="), &K, &V))
		{
			bOk = false;
			continue;
		}
		K = K.TrimStartAndEnd().ToLower();
		V = V.TrimStartAndEnd();
		const float F = FCString::Atof(*V);
		FColor C;
		bool bKnown = true;
		if (K == TEXT("exp")) { Look.ExposureBias = F; }
		else if (K == TEXT("auto")) { Look.bManualExposure = F < 0.5f; }
		else if (K == TEXT("lhc")) { Look.LocalHighlightContrast = F; }
		else if (K == TEXT("lsc")) { Look.LocalShadowContrast = F; }
		else if (K == TEXT("temp")) { Look.WhiteTemp = F; }
		else if (K == TEXT("sat")) { Look.Saturation = F; }
		else if (K == TEXT("con")) { Look.Contrast = F; }
		else if (K == TEXT("sh")) { bKnown = ParseGain(V, Look.ShadowGain); }
		else if (K == TEXT("hi")) { bKnown = ParseGain(V, Look.HighlightGain); }
		else if (K == TEXT("bloom")) { Look.BloomIntensity = F; }
		else if (K == TEXT("vig")) { Look.VignetteIntensity = F; }
		else if (K == TEXT("grain")) { Look.FilmGrain = F; }
		else if (K == TEXT("sun")) { bKnown = ParseColor(V, C); if (bKnown) { Light.SunColor = C; } }
		else if (K == TEXT("suni")) { Light.SunIntensity = F; }
		else if (K == TEXT("sky")) { Light.SkyIntensity = F; }
		else if (K == TEXT("fog")) { bKnown = ParseColor(V, C); if (bKnown) { Light.FogColor = C; } }
		else if (K == TEXT("fogd")) { Light.FogDensity = F; }
		else if (K == TEXT("fogs")) { Light.FogStart = F; }
		else if (K == TEXT("fogv")) { Light.bVolumetricFog = F > 0.5f; }
		else if (K == TEXT("fogsd")) { Light.FogScattering = F; }
		else if (K == TEXT("vsi")) { Light.SunVolumetric = F; }
		else if (K == TEXT("shaft")) { Light.bShaftBloom = F > 0.5f; }
		else if (K == TEXT("shb")) { Light.ShaftScale = F; }
		else if (K == TEXT("sht")) { Light.ShaftThreshold = F; }
		else if (K == TEXT("dof")) { Look.DofFstop = F; }
		else if (K == TEXT("sensor")) { Look.DofSensorWidth = F; }
		else { bKnown = false; }
		if (!bKnown)
		{
			UE_LOG(LogTemp, Warning, TEXT("[ValSerra] -VSLook : réglage non compris « %s »"), *Item);
			bOk = false;
		}
	}
	return bOk;
}

FVSLightState VSLook::CaptureLights(UWorld* World)
{
	FVSLightState S;
	if (UDirectionalLightComponent* Sun = FirstComponent<UDirectionalLightComponent>(World))
	{
		S.SunColor = Sun->GetLightColor();
		S.SunIntensity = Sun->Intensity;
		S.SunVolumetric = Sun->VolumetricScatteringIntensity;
		S.bShaftBloom = Sun->bEnableLightShaftBloom;
		S.ShaftScale = Sun->BloomScale;
		S.ShaftThreshold = Sun->BloomThreshold;
	}
	if (USkyLightComponent* Sky = FirstComponent<USkyLightComponent>(World))
	{
		S.SkyIntensity = Sky->Intensity;
	}
	if (UExponentialHeightFogComponent* Fog = FirstComponent<UExponentialHeightFogComponent>(World))
	{
		S.FogColor = Fog->FogInscatteringLuminance;
		S.FogDensity = Fog->FogDensity;
		S.FogStart = Fog->StartDistance;
		S.bVolumetricFog = Fog->bEnableVolumetricFog;
		S.FogScattering = Fog->VolumetricFogScatteringDistribution;
	}
	S.bValid = true;
	return S;
}

void VSLook::RestoreLights(UWorld* World, const FVSLightState& S)
{
	if (!S.bValid)
	{
		return;
	}
	if (UDirectionalLightComponent* Sun = FirstComponent<UDirectionalLightComponent>(World))
	{
		Sun->SetLightColor(S.SunColor, true);
		Sun->SetIntensity(S.SunIntensity);
		Sun->SetVolumetricScatteringIntensity(S.SunVolumetric);
		Sun->SetEnableLightShaftBloom(S.bShaftBloom);
		Sun->SetBloomScale(S.ShaftScale);
		Sun->SetBloomThreshold(S.ShaftThreshold);
	}
	if (USkyLightComponent* Sky = FirstComponent<USkyLightComponent>(World))
	{
		Sky->SetIntensity(S.SkyIntensity);
	}
	if (UExponentialHeightFogComponent* Fog = FirstComponent<UExponentialHeightFogComponent>(World))
	{
		Fog->SetFogInscatteringColor(S.FogColor);
		Fog->SetFogDensity(S.FogDensity);
		Fog->SetStartDistance(S.FogStart);
		Fog->SetVolumetricFog(S.bVolumetricFog);
		Fog->SetVolumetricFogScatteringDistribution(S.FogScattering);
	}
}

void VSLook::ApplyLights(UWorld* World, const FVSLightOverrides& L)
{
	if (UDirectionalLightComponent* Sun = FirstComponent<UDirectionalLightComponent>(World))
	{
		if (L.SunColor) { Sun->SetLightColor(FLinearColor(*L.SunColor), true); }
		if (L.SunIntensity) { Sun->SetIntensity(*L.SunIntensity); }
		if (L.SunVolumetric) { Sun->SetVolumetricScatteringIntensity(*L.SunVolumetric); }
		if (L.bShaftBloom) { Sun->SetEnableLightShaftBloom(*L.bShaftBloom); }
		if (L.ShaftScale) { Sun->SetBloomScale(*L.ShaftScale); }
		if (L.ShaftThreshold) { Sun->SetBloomThreshold(*L.ShaftThreshold); }
	}
	if (USkyLightComponent* Sky = FirstComponent<USkyLightComponent>(World))
	{
		if (L.SkyIntensity) { Sky->SetIntensity(*L.SkyIntensity); }
	}
	if (UExponentialHeightFogComponent* Fog = FirstComponent<UExponentialHeightFogComponent>(World))
	{
		if (L.FogColor) { Fog->SetFogInscatteringColor(FogLuminance(*L.FogColor)); }
		if (L.FogDensity) { Fog->SetFogDensity(*L.FogDensity); }
		if (L.FogStart) { Fog->SetStartDistance(*L.FogStart); }
		if (L.bVolumetricFog) { Fog->SetVolumetricFog(*L.bVolumetricFog); }
		if (L.FogScattering) { Fog->SetVolumetricFogScatteringDistribution(*L.FogScattering); }
	}
}

FString VSLook::CommandLineSpec()
{
	FString Spec;
	FParse::Value(FCommandLine::Get(), TEXT("VSLook="), Spec, false);
	return Spec.TrimQuotes();
}
