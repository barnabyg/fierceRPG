#pragma once
#include "VaultStonework.h"

// Shared by everything outdoors.
struct FVaultScenery : FVaultStonework
{
	UStaticMeshComponent* SetPiece(const TCHAR* Name, FVector Centre, double Yaw = 0,
	                               FVector Scale = FVector::OneVector, bool Solid = false,
	                               const TCHAR* Folder = TEXT("Village")) const;
	// Blocks movement without drawing anything.
	void Wall(FVector Centre, FVector Extent, double Yaw = 0) const;
	void Lantern(FVector Base) const;
	// Approximate diffuse sky under the eaves. A soft falloff keeps the grass directly below each fill from
	// lighting up like a second fire.
	static void SetSkyResponse(UPointLightComponent* Lamp, float Radius, float Intensity);
	void SkyFill(FVector Centre, float Radius, float Intensity) const;
	// Wind and birdsong. Two of them started apart do not repeat each other.
	void Breeze(FVector Centre, float Start = 0) const;
};

void DressHollowmere(const FVaultStonework& Stonework);
