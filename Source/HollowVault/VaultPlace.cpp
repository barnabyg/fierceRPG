#include "VaultPlace.h"

namespace
{
// The hall at the foot of the stairs from the sun arch. The Barrow runs east from it.
constexpr double BarrowMouth = -150;
// The back of the closed doors on the western road. The hill beyond them has nothing in it yet.
constexpr double MineMouth = -7690;

double BarrowDepth(const FVector& Point)
{
	const double In = Point.X - BarrowMouth;
	// The southern rooms are deep in the hill, however near they come to the mouth.
	return In > 0 && Point.Y < -1800 ? FMath::Max(In, 550 - Point.Y) : In;
}
} // namespace

double VaultPlace::DepthUnderground(const FVector& Point)
{
	return FMath::Max(BarrowDepth(Point), MineMouth - Point.X);
}
