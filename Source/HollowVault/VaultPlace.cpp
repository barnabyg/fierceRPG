#include "VaultPlace.h"
#include "VaultWestRoad.h"

namespace
{
// The hall at the foot of the stairs from the sun arch. The Barrow runs east from it.
constexpr double BarrowMouth = -150;
// The mine runs west from the back of its shut doors. The hill beyond them has nothing in it yet.
constexpr double MineDoorDepth = 20;

double BarrowDepth(const FVector& Point)
{
	const double In = Point.X - BarrowMouth;
	// The southern rooms are deep in the hill, however near they come to the mouth.
	return In > 0 && Point.Y < -1800 ? FMath::Max(In, 550 - Point.Y) : In;
}
} // namespace

double VaultPlace::DepthUnderground(const FVector& Point)
{
	const double MineMouth = VaultWestRoad::MineDoor.X - MineDoorDepth;
	return FMath::Max(BarrowDepth(Point), MineMouth - Point.X);
}
