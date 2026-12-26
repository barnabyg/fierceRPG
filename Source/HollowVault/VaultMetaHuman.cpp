#include "VaultMetaHuman.h"
#include "VaultInstalled.h"
#include "Animation/AnimInstanceProxy.h"
#include "Animation/AnimSequence.h"
#include "BonePose.h"
#include "Components/BoxComponent.h"
#include "Components/LODSyncComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/PlayerController.h"
#include "GroomAsset.h"
#include "GroomBindingAsset.h"
#include "GroomComponent.h"
#include "Misc/App.h"

namespace
{
struct FFigureProxy : FAnimInstanceProxy
{
	using FAnimInstanceProxy::FAnimInstanceProxy;

	void PreUpdate(UAnimInstance* Instance, float DeltaSeconds) override
	{
		FAnimInstanceProxy::PreUpdate(Instance, DeltaSeconds);
		const auto* Pose = CastChecked<UVaultFigurePose>(Instance);
		Idle = Pose->Idle;
		Turn = Pose->Turn;
		if (Idle)
			Time = FMath::Fmod(Time + DeltaSeconds, double(Idle->GetPlayLength()));
	}

	bool Evaluate(FPoseContext& Output) override
	{
		Output.ResetToRefPose();
		if (Idle)
		{
			FAnimationPoseData Data(Output);
			Idle->GetAnimationPose(Data, FAnimExtractContext(Time, false));
		}

		// Read every joint first. Later turns are carried by the parents that already moved.
		FCSPose<FCompactPose> Space;
		Space.InitPose(Output.Pose);
		const auto& Bones = Output.Pose.GetBoneContainer();
		struct FShare
		{
			const TCHAR* Bone;
			double Weight;
		};
		for (const auto& [Bone, Weight] :
		     {FShare{TEXT("neck_01"), .22}, FShare{TEXT("neck_02"), .28}, FShare{TEXT("head"), .5}})
		{
			const int32 Mesh = Bones.GetPoseBoneIndexForBoneName(Bone);
			if (Mesh == INDEX_NONE)
				continue;
			const auto Index = Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(Mesh));
			if (Index == INDEX_NONE)
				continue;
			const FQuat Joint = Space.GetComponentSpaceTransform(Index).GetRotation();
			const FQuat Part = FQuat::Slerp(FQuat::Identity, Turn, Weight);
			auto& Local = Output.Pose[Index];
			Local.SetRotation((Local.GetRotation() * Joint.Inverse() * Part * Joint).GetNormalized());
		}
		return true;
	}

private:
	const UAnimSequence* Idle = nullptr;
	FQuat Turn = FQuat::Identity;
	double Time = 0;
};

struct FFaceProxy : FAnimInstanceProxy
{
	using FAnimInstanceProxy::FAnimInstanceProxy;

	void PreUpdate(UAnimInstance* Instance, float DeltaSeconds) override
	{
		FAnimInstanceProxy::PreUpdate(Instance, DeltaSeconds);
		const auto* Pose = CastChecked<UVaultFacePose>(Instance);
		Eyes = Pose->Eyes;
		Closed = Pose->Closed;
		Lips = Pose->Lips;
		LipTime = Pose->LipTime;
		LipWeight = Pose->LipWeight;
	}

	bool Evaluate(FPoseContext& Output) override
	{
		Output.ResetToRefPose();
		if (Lips && LipWeight > 0)
		{
			// The body leads this mesh, so take only the expression curves.
			FPoseContext Mouth(Output);
			Mouth.ResetToRefPose();
			FAnimationPoseData Data(Mouth);
			Lips->GetAnimationPose(Data, FAnimExtractContext(LipTime, false));
			Mouth.Curve.ForEachElement([&](const UE::Anim::FCurveElement& Curve) {
				Output.Curve.Set(Curve.Name, Curve.Value * LipWeight);
			});
		}
		// A full curve turns the eye about 40 degrees.
		auto Set = [&Output](const TCHAR* Curve, double Value) {
			for (const TCHAR* Side : {TEXT("L"), TEXT("R")})
				Output.Curve.Set(FName(FString(TEXT("CTRL_expressions_")) + Curve + Side),
				                 float(FMath::Clamp(Value, 0., 1.)));
		};
		Set(TEXT("eyeBlink"), Closed);
		Set(TEXT("eyeLookRight"), Eyes.X / 40);
		Set(TEXT("eyeLookLeft"), -Eyes.X / 40);
		Set(TEXT("eyeLookUp"), Eyes.Y / 40);
		Set(TEXT("eyeLookDown"), -Eyes.Y / 40);
		return true;
	}

private:
	FVector2D Eyes = FVector2D::ZeroVector;
	float Closed = 0;
	const UAnimSequence* Lips = nullptr;
	double LipTime = 0;
	float LipWeight = 0;
};
} // namespace

FAnimInstanceProxy* UVaultFigurePose::CreateAnimInstanceProxy()
{
	return new FFigureProxy(this);
}

FAnimInstanceProxy* UVaultFacePose::CreateAnimInstanceProxy()
{
	return new FFaceProxy(this);
}

FVaultPresentation AVaultMetaHuman::Standing()
{
	FVaultPresentation Pose;
	Pose.Eyes = {10, 0, 164};
	Pose.MotionRange = .8f;
	Pose.Lens = {138, 6, 160};
	Pose.Target = {10, 0, 141};
	Pose.YawOffset = -19;
	Pose.FieldOfView = 62;
	Pose.Details = {{14, 0, 140}, {17, 0, 112}};
	return Pose;
}

bool AVaultMetaHuman::Assemble(const TCHAR* Name, const FVaultPresentation& Settings)
{
	const FString Folder = FString::Printf(TEXT("/Game/MetaHumans/MHC_%s"), Name);
	auto Load = [&Folder]<class T>(const FString& Asset, TObjectPtr<T>& Result) {
		// Not everyone has a beard.
		Result = Installed<T>(Folder / Asset);
		return Result != nullptr;
	};
	TObjectPtr<USkeletalMesh> Mesh;
	if (!Load(FString::Printf(TEXT("Body/SKM_MHC_%s_BodyMesh"), Name), Mesh))
		return false;
	// Poses suit the first smith. Raise or lower the eyes and camera with this body's head.
	const auto& Bones = Mesh->GetRefSkeleton();
	FTransform Head;
	for (int32 Bone = Bones.FindBoneIndex(TEXT("head")); Bone != INDEX_NONE;
	     Bone = Bones.GetParentIndex(Bone))
		Head *= Bones.GetRefBonePose()[Bone];
	const double Rise = Head.GetLocation().Z - 161.8;
	auto Fitted = Settings;
	for (double* Height : {&Fitted.Eyes.Z, &Fitted.Lens.Z, &Fitted.Target.Z})
		*Height += Rise;
	for (FVector& Detail : Fitted.Details)
		Detail.Z += Rise;
	Present(Fitted);

	auto* Box = CastChecked<UBoxComponent>(GetDefaultSubobjectByName(TEXT("Body")));
	Box->SetRelativeLocation({0, 0, 90});
	Box->SetBoxExtent({24, 27, 90});
	CastChecked<UBoxComponent>(GetDefaultSubobjectByName(TEXT("Legs")))
	    ->SetCollisionProfileName(TEXT("NoCollision"));

	auto* Detail = CreateDefaultSubobject<ULODSyncComponent>(TEXT("Detail"));
	Detail->NumLODs = 4;
	auto Add = [this, Detail](const TCHAR* Part, USceneComponent* Parent, USkeletalMesh* Model,
	                          ESyncOption Sync) {
		auto* Piece = CreateDefaultSubobject<USkeletalMeshComponent>(Part);
		Piece->SetupAttachment(Parent);
		Piece->SetSkinnedAssetAndUpdate(Model);
		Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Detail->ComponentsToSync.Emplace(Part, Sync);
		return Piece;
	};
	Figure = Add(TEXT("Figure"), RootComponent, Mesh, ESyncOption::Drive);
	Figure->SetRelativeRotation(FRotator(0, -90, 0));
	Load(TEXT("Look/Idle"), Idle);

	Load(FString::Printf(TEXT("Face/SKM_MHC_%s_FaceMesh"), Name), Mesh);
	Face = Add(TEXT("Face"), Figure, Mesh, ESyncOption::Drive);
	for (const TCHAR* Garment :
	     {TEXT("Clothing/Shirt"), TEXT("Clothing/Trousers"), TEXT("Clothing/Shoes"), TEXT("Look/Costume")})
	{
		if (!Load(Garment, Mesh))
			continue;
		auto* Piece = Add(*FPaths::GetBaseFilename(Garment), Figure, Mesh, ESyncOption::Passive);
		Piece->SetLeaderPoseComponent(Figure);
	}
	struct FGroom
	{
		const TCHAR* Part;
		const TCHAR* Joint;
	};
	for (const auto& [Part, Joint] :
	     {FGroom{TEXT("Hair"), TEXT("FACIAL_C_FacialRoot")},
	      FGroom{TEXT("Eyebrows"), TEXT("FACIAL_C_FacialRoot")},
	      FGroom{TEXT("Eyelashes"), TEXT("FACIAL_C_FacialRoot")},
	      FGroom{TEXT("Moustache"), TEXT("FACIAL_C_LipUpper")}, FGroom{TEXT("Beard"), TEXT("Facial_C_JAW")}})
	{
		TObjectPtr<UGroomAsset> Hair;
		TObjectPtr<UGroomBindingAsset> Binding;
		if (!Load(FString::Printf(TEXT("Grooms/%s"), Part), Hair))
			continue;
		Load(FString::Printf(TEXT("Grooms/%s_Binding"), Part), Binding);
		auto* Piece = CreateDefaultSubobject<UGroomComponent>(Part);
		Piece->SetupAttachment(Face);
		Piece->AttachmentName = Joint;
		Piece->GroomAsset = Hair;
		// Everyone stands still, and simulated hair loads engine systems that the package leaves out.
		Piece->SimulationSettings.bOverrideSettings = true;
		Piece->SimulationSettings.SolverSettings.bEnableSimulation = false;
		Piece->BindingAsset = Binding;
		Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Detail->ComponentsToSync.Emplace(Part, ESyncOption::Passive);
		// Hair has eight levels for the body's four. The odd ones hold the cards.
		Detail->CustomLODMapping.Add(Part).Mapping = {1, 3, 5, 7};
	}
	SpeakFrom(*Figure, TEXT("head"));
	return true;
}

void AVaultMetaHuman::Record(FName Line, const TCHAR* Recording, const TCHAR* Known)
{
	if (!Figure)
		return;
	auto& Words = Conversation.Lines.FindChecked(Line);
	Words.Speech = Recorded(Recording);
	if (Known)
		Words.KnownSpeech = Recorded(Known);
}

void AVaultMetaHuman::BeginPlay()
{
	Super::BeginPlay();
	if (!Figure)
		return;
	Figure->SetAnimInstanceClass(UVaultFigurePose::StaticClass());
	CastChecked<UVaultFigurePose>(Figure->GetAnimInstance())->Idle = Idle;
	Face->SetAnimInstanceClass(UVaultFacePose::StaticClass());
	// Tests run without graphics. Leave out the hundreds of bones in a face that nobody sees,
	// which halves the time that a scenario takes.
	if (!FApp::CanEverRender())
		Face->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPose;
}

bool AVaultMetaHuman::Express(const FQuat& Head, FVector2D Eyes, float Closed)
{
	if (!Figure)
		return false;
	if (auto* Pose = Cast<UVaultFigurePose>(Figure->GetAnimInstance()))
		Pose->Turn = Head;
	if (auto* Pose = Cast<UVaultFacePose>(Face->GetAnimInstance()))
	{
		Pose->Eyes = Eyes;
		Pose->Closed = Closed;
	}
	return true;
}

void AVaultMetaHuman::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Figure)
		return;
	auto* Pose = CastChecked<UVaultFacePose>(Face->GetAnimInstance());
	Pose->Lips = Saying.Lips;
	Pose->LipTime = SaidFor;
	// Ease the mouth in and out so that an interruption does not snap it shut.
	Pose->LipWeight = FMath::FInterpConstantTo(Pose->LipWeight, IsSpeaking() ? 1.f : 0.f, DeltaSeconds, 8.f);
}
