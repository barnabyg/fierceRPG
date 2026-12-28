#include "VaultPlace.h"
#include "VaultHouse.h"
#include "VaultWestRoad.h"

namespace
{
// The hall at the foot of the stairs from the sun arch. The Barrow runs east from it.
constexpr double BarrowMouth = -150;
// The mine runs west from the back of its doors. See VaultMine.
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

bool VaultPlace::IsInHouse(const FVector& Point)
{
	// Nothing else near Hollowmere goes this far down.
	return Point.Z < VaultHouse::Corner.Z + 800 && Point.X > VaultHouse::Corner.X - 1100 &&
	       Point.X < VaultHouse::Corner.X + 1900;
}
bool VaultPlace::IsInMine(const FVector& Point)
{
	return MineDepth(Point) > 0;
}
double VaultPlace::DepthUnderground(const FVector& Point)
{
	// The house has no way in on foot, so all of it is as deep as the deepest rooms.
	return IsInHouse(Point) ? 4000 : FMath::Max(BarrowDepth(Point), MineDepth(Point));
}
