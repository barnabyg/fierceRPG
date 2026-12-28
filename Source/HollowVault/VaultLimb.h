#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"

// Poses limbs made of stiff links.
namespace VaultLimb
{
// Turn a link that hangs along -Z so that it joins two points.
inline void Join(USceneComponent& Link, const FVector& Start, const FVector& End, double Length)
{
	const FVector Span = End - Start;
	Link.SetRelativeLocationAndRotation(
	    Start, FQuat::FindBetweenNormals(-FVector::UpVector,
	                                     Span.GetSafeNormal(UE_SMALL_NUMBER, -FVector::UpVector)));
	Link.SetRelativeScale3D({1, 1, FMath::Max(.6, Span.Size() / Length)});
}
// Bend a limb of two links towards the pole. Returns where its end came to, if the target is out of reach.
inline FVector Bend(USceneComponent& Upper, USceneComponent& Lower, const FVector& Root, FVector End,
                    const FVector& Pole, double First, double Second)
{
	const FVector Along = (End - Root).GetSafeNormal(UE_SMALL_NUMBER, -FVector::UpVector);
	const double Reach =
	    FMath::Clamp(FVector::Dist(Root, End), FMath::Abs(First - Second) + 1, First + Second - .5);
	End = Root + Along * Reach;
	const double Base = (First * First - Second * Second + Reach * Reach) / (2 * Reach);
	const double Out = FMath::Sqrt(FMath::Max(0., First * First - Base * Base));
	const FVector Side = (Pole - Along * FVector::DotProduct(Pole, Along)).GetSafeNormal();
	const FVector Joint = Root + Along * Base + Side * Out;
	Join(Upper, Root, Joint, First);
	Join(Lower, Joint, End, Second);
	return End;
}
} // namespace VaultLimb
