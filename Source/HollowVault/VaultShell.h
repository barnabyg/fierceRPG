#pragma once
#include "Components/AudioComponent.h"
#include "VaultVillageArt.h"

// Room pieces shared by the mine and the house.
enum class EVaultSide : uint8
{
	East,
	West,
	North,
	South
};
// An opening in one wall, measured along the wall and up it.
struct FVaultGap
{
	EVaultSide Side;
	double Start, End, Sill, Head;
};
inline constexpr double VaultThick = 30;

// The hidden walls, floors and light of a room that is drawn separately.
struct FVaultShell
{
	const FVaultScenery& Scenery;
	UMaterialInterface* Rock = FVaultStonework::Finish(TEXT("Granite"));

	// Walls round a space, all outside it. Leave one side out where another room begins.
	void Walls(const FBox& Space, TConstArrayView<FVaultGap> Gaps, TOptional<EVaultSide> Open = {}) const
	{
		const FVector Min = Space.Min, Max = Space.Max;
		for (EVaultSide Side : {EVaultSide::East, EVaultSide::West, EVaultSide::North, EVaultSide::South})
		{
			if (Open == Side)
				continue;
			const bool bAlongY = Side == EVaultSide::East || Side == EVaultSide::West;
			const double Face = Side == EVaultSide::East    ? Max.X
			                    : Side == EVaultSide::West  ? Min.X - VaultThick
			                    : Side == EVaultSide::North ? Max.Y
			                                                : Min.Y - VaultThick;
			auto Slab = [&](double From, double To, double Low, double High) {
				if (To - From < 1 || High - Low < 1)
					return;
				if (bAlongY)
					Scenery.Box({Face, From, Low}, {Face + VaultThick, To, High}, Rock);
				else
					Scenery.Box({From, Face, Low}, {To, Face + VaultThick, High}, Rock);
			};
			double From = bAlongY ? Min.Y - VaultThick : Min.X;
			// List the gaps of a wall in order along it.
			for (const FVaultGap& Gap : Gaps)
			{
				if (Gap.Side != Side)
					continue;
				Slab(From, Gap.Start, Min.Z - VaultThick, Max.Z + VaultThick);
				// Just under the floor where the gap is a doorway, so that the two do not flicker.
				Slab(Gap.Start, Gap.End, Min.Z - VaultThick, Gap.Sill > Min.Z ? Gap.Sill : Min.Z - 2);
				Slab(Gap.Start, Gap.End, Gap.Head, Max.Z + VaultThick);
				From = Gap.End;
			}
			Slab(From, bAlongY ? Max.Y + VaultThick : Max.X, Min.Z - VaultThick, Max.Z + VaultThick);
		}
	}
	// A floor or ceiling, with a square hole if one is given.
	void Slab(const FBox2D& Plan, double Low, double High, UMaterialInterface* Finish,
	          FBox2D Hole = FBox2D(ForceInit)) const
	{
		if (!Hole.bIsValid)
			Hole = {Plan.Max, Plan.Max};
		auto Piece = [&](double X0, double Y0, double X1, double Y1) {
			if (X1 - X0 > 1 && Y1 - Y0 > 1)
				Scenery.Box({X0, Y0, Low}, {X1, Y1, High}, Finish);
		};
		Piece(Plan.Min.X, Plan.Min.Y, Hole.Min.X, Plan.Max.Y);
		Piece(Hole.Max.X, Plan.Min.Y, Plan.Max.X, Plan.Max.Y);
		Piece(Hole.Min.X, Plan.Min.Y, Hole.Max.X, Hole.Min.Y);
		Piece(Hole.Min.X, Hole.Max.Y, Hole.Max.X, Plan.Max.Y);
	}
	void Hall(const FBox& Space, TConstArrayView<FVaultGap> Gaps) const
	{
		Walls(Space, Gaps);
		const FBox2D Plan(FVector2D(Space.Min) - VaultThick, FVector2D(Space.Max) + VaultThick);
		Slab(Plan, Space.Min.Z - VaultThick, Space.Min.Z, Rock);
		Slab(Plan, Space.Max.Z, Space.Max.Z + VaultThick, Rock);
	}

	UPointLightComponent* Fill(FVector Centre, float Power, float Radius) const
	{
		auto* Bounce = Scenery.Light(Centre, {.62f, .72f, .9f}, Power, Radius);
		Bounce->SetCastShadows(false);
		Bounce->SetSpecularScale(0);
		return Bounce;
	}
	// A loop that is heard in one part of a place. Start sets it apart from others of the same sound.
	void Hum(const TCHAR* Folder, const TCHAR* Name, FVector Centre, float Radius, float Falloff,
	         float Volume, float Start = 0) const
	{
		auto* Source = NewObject<UAudioComponent>(&Scenery.Room);
		Source->bAutoActivate = false;
		Source->SetSound(
		    LoadObject<USoundBase>(nullptr, *FString::Printf(TEXT("/Game/%s/%s.%s"), Folder, Name, Name)));
		Source->SetWorldLocation(Centre);
		Source->bOverrideAttenuation = true;
		Source->AttenuationOverrides.AttenuationShapeExtents = FVector(Radius, 0, 0);
		Source->AttenuationOverrides.FalloffDistance = Falloff;
		Source->SetVolumeMultiplier(Volume);
		Source->RegisterComponent();
		Source->Play(Start);
	}
	// Builds collision that nobody sees.
	void Hidden(TFunctionRef<void()> Build) const
	{
		TInlineComponentArray<UStaticMeshComponent*> Before(&Scenery.Room);
		Build();
		TInlineComponentArray<UStaticMeshComponent*> After(&Scenery.Room);
		for (auto* Mesh : After)
			if (!Before.Contains(Mesh))
				Mesh->SetVisibility(false);
	}
};
