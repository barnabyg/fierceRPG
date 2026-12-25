#include "VaultPlace.h"
#include "VaultWestRoad.h"

namespace
{
// The hall at the foot of the stairs from the sun arch. The Barrow runs east from it.
constexpr double BarrowMouth = -150;
// The mine runs west from the back of its doors. Only the rough mine has anything beyond them. See
// VaultRoughMine.
constexpr double MineDoorDepth = 20;

double BarrowDepth(const FVector& Point)
{
	const double In = Point.X - BarrowMouth;
	// The southern rooms are deep in the hill, however near they come to the mouth.
	return In > 0 && Point.Y < -1800 ? FMath::Max(In, 550 - Point.Y) : In;
}
double MineDepth(const FVector& Point)
{
	const double In = VaultWestRoad::MineDoor.X - MineDoorDepth - Point.X;
	// It turns back on itself as it goes down, so the Drift takes the depth up to that of the deepest rooms.
	return In + FMath::Clamp(6 * (In - 500), 0., 3000.);
}
} // namespace

bool VaultPlace::IsInMine(const FVector& Point)
{
	return MineDepth(Point) > 0;
}
double VaultPlace::DepthUnderground(const FVector& Point)
{
	return FMath::Max(BarrowDepth(Point), MineDepth(Point));
}
