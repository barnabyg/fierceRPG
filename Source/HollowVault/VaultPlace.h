#pragma once
#include "CoreMinimal.h"

// Says where a point is in the world, so that nothing else has to know which way a dungeon runs.
namespace VaultPlace
{
// How far a point is inside the nearest dungeon, in cm in from its mouth. Zero or less is outdoors. Give a
// new dungeon its mouth here.
double DepthUnderground(const FVector& Point);
// Whether a point is behind the doors of the mine.
bool IsInMine(const FVector& Point);
// Whether a point is inside Orm's House. Its rooms are built under the hill, so they count as underground.
bool IsInHouse(const FVector& Point);
inline bool IsUnderground(const FVector& Point)
{
	return DepthUnderground(Point) > 0;
}
} // namespace VaultPlace
