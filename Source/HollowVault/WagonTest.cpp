#if WITH_DEV_AUTOMATION_TESTS
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"
#include "VaultWalkSteps.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWagonTest, "HollowVault.Wagon",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FWagonTest::RunTest(const FString&)
{
	auto* World = GEngine->GetCurrentPlayWorld();
	if (!TestNotNull(TEXT("Play world"), World))
		return false;
	const FTransform Bed(FRotator(0, 8, 0), FVector(-3930, 443, 300));
	for (bool Complex : {false, true})
	{
		auto Trace = [&](FVector From, FVector To, const TCHAR* Expected) {
			FHitResult Hit;
			World->LineTraceSingleByChannel(Hit, Bed.TransformPosition(From), Bed.TransformPosition(To),
			                                ECC_Visibility, FCollisionQueryParams(NAME_None, Complex));
			auto* Mesh = Cast<UStaticMeshComponent>(Hit.GetComponent());
			TestEqual(*FString::Printf(TEXT("Visibility from %s complex %d"), *From.ToString(), Complex),
			          Mesh               ? GetNameSafe(Mesh->GetStaticMesh())
			          : Hit.bBlockingHit ? FString(TEXT("Unexpected blocker"))
			                             : FString(),
			          FString(Expected));
			return Mesh;
		};
		for (double Side : {-1., 1.})
		{
			Trace({105 * Side, 0, 130}, {0, 0, 130}, Side < 0 ? TEXT("Chestnut") : TEXT("Oak"));
			Trace({-4, 90 * Side, 130}, {-4, -90 * Side, 130}, TEXT(""));
			Trace({0, 90 * Side, 112}, {0, 0, 112}, TEXT("Wagon"));
			struct FCargo
			{
				double X;
				const TCHAR* Name;
				double Head;
				double Plug;
			};
			static constexpr FCargo Loads[] = {{-39., TEXT("Chestnut"), 85., 87.3},
			                                   {32., TEXT("Oak"), 98., 100.3}};
			for (const auto& [X, Name, Head, Plug] : Loads)
			{
				auto* Mesh = Trace({X, 90 * Side, 130}, {X, 0, 130}, Name);
				if (Mesh && Mesh->GetStaticMesh())
				{
					// Start between the deck and recessed base. Reverse the ray for the head.
					const auto Low = Bed.TransformPosition({X + 5, 1, 64.8});
					const auto High = Bed.TransformPosition({X + 5, 1, 175});
					FHitResult Board;
					const bool FromBelow = Side < 0;
					const bool Blocked = World->LineTraceSingleByChannel(
					    Board, FromBelow ? Low : High, FromBelow ? High : Low, ECC_Visibility,
					    FCollisionQueryParams(NAME_None, Complex));
					const double Height = Bed.InverseTransformPosition(Board.ImpactPoint).Z - 64;
					const double Expected = FromBelow ? 1.35 : Head;
					TestTrue(*FString::Printf(TEXT("Board x=%.0f at %.2f cm, hit %.2f"), X, Expected, Height),
					         Blocked && Board.GetComponent() == Mesh && FMath::Abs(Height - Expected) < .05);
					const auto Bounds = Mesh->GetStaticMesh()->GetBoundingBox();
					TestTrue(TEXT("Profile clears rails and neighbour"),
					         Bounds.Min.X > -35 && Bounds.Max.X < 35 && Bounds.Min.Y > -42 &&
					             Bounds.Max.Y < 42);
					TestTrue(TEXT("Cargo base and plug height"),
					         FMath::Abs(Bounds.Min.Z) < .01 && FMath::Abs(Bounds.Max.Z - Plug) < .1);
					TestTrue(TEXT("Seated at historical depth"),
					         Mesh->GetComponentTransform().Equals(
					             FTransform(Bed.GetRotation(), Bed.TransformPosition({X, 0, 64})), 0.01));
					TestTrue(TEXT("Cargo blocks pawns"),
					         Mesh->GetCollisionResponseToChannel(ECC_Pawn) == ECR_Block);
				}
			}
		}
		Trace({-4, 0, 95}, {-4, 0, 50}, TEXT("Wagon"));
	}
	using namespace VaultWalk;
	using S = EStep;
	static const FStep Road[] = {{S::X, -4110},
	                             {S::Y, 300},
	                             {S::X, -3970},
	                             {S::AimAt, 0, TEXT(""), {-3969, 438, 430}},
	                             {S::Prompt},
	                             {S::View},
	                             {S::X, -3760},
	                             {S::Turn, 180},
	                             {S::ForwardToX, -3900},
	                             {S::AimAt, 0, TEXT(""), {-3898, 447, 430}},
	                             {S::Prompt},
	                             {S::View},
	                             {S::X, -4110},
	                             {S::Y, 0}};
	QueueSteps(*this, Road);
	return true;
}
#endif
