#if WITH_DEV_AUTOMATION_TESTS
#include "VaultCharacter.h"
#include "VaultGloves.h"
#include "VaultTestInput.h"
#include "VaultTitleWalk.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "Materials/MaterialInterface.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

namespace
{
const FName Weapons[] = {TEXT("IronSword"), TEXT("Sword"), TEXT("Dagger"), TEXT("Axe")};

FVaultPackSnapshot Carrying(FName Weapon, bool bShield, bool bDrawn)
{
	FVaultPackSnapshot Pack;
	Pack.Owned = {{Weapon, Weapon, 1}, {TEXT("Shield"), TEXT("Shield"), 1}};
	Pack.Equipped = Weapon;
	Pack.OffHand = bShield ? FName(TEXT("Shield")) : NAME_None;
	Pack.bDraw = bDrawn;
	return Pack;
}

const UStaticMeshComponent* PartOf(AVaultCharacter& Hero, const TCHAR* Name)
{
	return FindObjectFast<UStaticMeshComponent>(&Hero, Name);
}
// Check the leather that one hand shows.
void CheckGlove(FAutomationTestBase& Test, AVaultCharacter& Hero, const TCHAR* Name,
                const FVaultGloveColour& Expected, const FString& Where)
{
	const auto* Hand = PartOf(Hero, Name);
	const UStaticMesh* Glove = Hand ? Hand->GetStaticMesh() : nullptr;
	const UMaterialInterface* Leather = Hand ? Hand->GetMaterial(0) : nullptr;
	if (!Glove || !Leather)
	{
		Test.AddError(FString::Printf(TEXT("%s has no glove"), Name));
		return;
	}
	FLinearColor Dye;
	const bool bDyed = Leather->GetVectorParameterValue(FName(TEXT("Dye")), Dye);
	bool bRight = Hand->GetNumMaterials() == 1 && bDyed == Expected.Dye.IsSet();
	if (Expected.Dye)
		bRight = bRight && Dye.Equals(*Expected.Dye);
	else
		bRight = bRight && Leather->GetPathName() == TEXT("/Game/Supplies/M_Glove.M_Glove") &&
		         Leather == Glove->GetMaterial(0);
	if (!bRight)
		Test.AddError(FString::Printf(TEXT("%s is not %s %s. It wears %s"), Name, Expected.Label, *Where,
		                              *Leather->GetPathName()));
}

class FGloveStep : public IAutomationLatentCommand
{
public:
	explicit FGloveStep(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() final
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		Player = World ? World->GetFirstPlayerController() : nullptr;
		Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
		Inventory = Hero ? Hero->FindComponentByClass<UVaultInventory>() : nullptr;
		if (!Inventory)
		{
			Test.AddError(TEXT("Missing playable character"));
			return true;
		}
		Now = World->GetTimeSeconds();
		return Step();
	}

protected:
	virtual bool Step() = 0;
	FAutomationTestBase& Test;
	APlayerController* Player = nullptr;
	AVaultCharacter* Hero = nullptr;
	UVaultInventory* Inventory = nullptr;
	double Now = 0;
};

// Draw, guard and stow every weapon in every colour, with and without the shield.
class FGloveColours final : public FGloveStep
{
public:
	using FGloveStep::FGloveStep;

private:
	enum class EPhase
	{
		Equip,
		Draw,
		Guard,
		Stow
	};
	void Press(FKey Key)
	{
		SendVaultKey(Player, Key, true);
		SendVaultKey(Player, Key, false);
	}
	void CheckHand(const TCHAR* Name, const FVaultGloveColour& Expected)
	{
		CheckGlove(Test, *Hero, Name, Expected,
		           TEXT("with ") + Weapons[Weapon].ToString() +
		               (bShield ? TEXT(" and the shield") : TEXT("")));
	}
	void CheckItem(const TCHAR* Name)
	{
		const auto* Item = PartOf(*Hero, Name);
		const UStaticMesh* Mesh = Item ? Item->GetStaticMesh() : nullptr;
		if (!Item || !Mesh || Item->GetMaterial(0) != Mesh->GetMaterial(0))
			Test.AddError(FString::Printf(TEXT("The dye reached %s"), Name));
	}
	bool Step() override
	{
		const auto Colours = VaultGloves::Colours();
		if (Phase != EPhase::Equip)
		{
			const auto* Grip = PartOf(*Hero, TEXT("Grip"));
			if (Grip && Grip->IsVisible())
			{
				CheckHand(TEXT("Grip"), Colours[Colour]);
				CheckHand(TEXT("Reach"), Colours[Colour]);
				CheckItem(TEXT("Held"));
				if (bShield)
					CheckItem(TEXT("HeldShield"));
				++Seen;
			}
		}
		if (Test.HasAnyErrors())
			return true;
		if (Now < Next)
			return false;
		switch (Phase)
		{
		case EPhase::Equip:
			// Choose the colour once. Changing weapons afterwards must keep it.
			if (Weapon == 0 && !bShield)
				Hero->ApplyGloveColour(Colours[Colour].Id);
			Inventory->Restore(Carrying(Weapons[Weapon], bShield, false));
			Press(EKeys::R);
			Seen = 0;
			Phase = EPhase::Draw;
			Next = Now + 1;
			return false;
		case EPhase::Draw:
			Test.TestTrue(TEXT("The weapon is ready"), Inventory->ReadyItem() != nullptr);
			Test.TestTrue(TEXT("Both hands rise into view"), Seen > 10);
			SendVaultKey(Player, EKeys::RightMouseButton, true);
			Phase = EPhase::Guard;
			Next = Now + .25;
			return false;
		case EPhase::Guard:
			SendVaultKey(Player, EKeys::RightMouseButton, false);
			Press(EKeys::R);
			Phase = EPhase::Stow;
			Next = Now + 1;
			return false;
		default:
			Test.TestEqual(TEXT("The hands leave the view"), Inventory->DrawAmount(), 0.f);
			Phase = EPhase::Equip;
			bShield = !bShield;
			if (!bShield && ++Weapon == UE_ARRAY_COUNT(Weapons))
			{
				Weapon = 0;
				++Colour;
			}
			if (Colour < Colours.Num())
				return false;
			CheckFallback();
			return true;
		}
	}
	void CheckFallback()
	{
		const auto& Default = VaultGloves::Colours()[0];
		const FName Dyed = VaultGloves::Colours()[1].Id;
		for (const FName Id : {FName(TEXT("Glove.Gone")), FName()})
		{
			Hero->ApplyGloveColour(Dyed);
			Hero->ApplyGloveColour(Id);
			CheckHand(TEXT("Grip"), Default);
			CheckHand(TEXT("Reach"), Default);
		}
	}
	EPhase Phase = EPhase::Equip;
	int32 Colour = 0;
	int32 Weapon = 0;
	bool bShield = false;
	int32 Seen = 0;
	double Next = .5;
};

// Photograph each colour in the same places at both review sizes.
class FGloveViews final : public FGloveStep
{
public:
	using FGloveStep::FGloveStep;

private:
	struct FView
	{
		const TCHAR* Name;
		FVector Feet;
		FRotator Look;
		FName Weapon;
		bool bShield = false;
	};
	bool Step() override
	{
		static const FView Places[] = {
		    {TEXT("Day"), {-3000, 0, 310}, {-6, 0, 0}, TEXT("IronSword")},
		    {TEXT("DayShield"), {-3000, 0, 310}, {-6, 0, 0}, TEXT("Axe"), true},
		    {TEXT("Camp"), {520, 20, 5}, {-8, -20, 0}, TEXT("IronSword")},
		    {TEXT("CampShield"), {520, 20, 5}, {-8, -20, 0}, TEXT("Axe"), true},
		    {TEXT("Shade"), {1000, 330, 5}, {-8, 60, 0}, TEXT("IronSword")},
		};
		static const FIntPoint Sizes[] = {{2560, 1440}, {1280, 720}};
		if (Now < Next)
			return false;
		const auto Colours = VaultGloves::Colours();
		if (!bWarm)
		{
			// The editor compiles the dyed leather when it is first seen, and shows a chequered stand-in
			// until then.
			bWarm = true;
			Inventory->Restore(Carrying(Weapons[0], false, true));
			Hero->ApplyGloveColour(Colours.Last().Id);
			Next = Now + 20;
			return false;
		}
		const auto& View = Places[Index];
		switch (Stage++)
		{
		case 0:
			if (Index == 0 && Colour == 0)
			{
				if (auto* Resolution = IConsoleManager::Get().FindConsoleVariable(TEXT("r.SetRes")))
					Resolution->Set(*FString::Printf(TEXT("%dx%dw"), Sizes[Size].X, Sizes[Size].Y));
			}
			if (Colour == 0)
			{
				Hero->TeleportTo(View.Feet + FVector(0, 0, Hero->GetDefaultHalfHeight()),
				                 {0, View.Look.Yaw, 0}, false, true);
				Player->SetControlRotation(View.Look);
				Inventory->Restore(Carrying(View.Weapon, View.bShield, true));
			}
			Hero->ApplyGloveColour(Colours[Colour].Id);
			// Let the light settle and the save notice go after a move.
			Next = Now + (Colour == 0 ? 9 : 1);
			return false;
		case 1:
			// The hand behind the shield shows only while the guard is up.
			SendVaultKey(Player, EKeys::RightMouseButton, View.bShield);
			Next = Now + .2;
			return false;
		case 2:
			FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Glove%s%s%d.png"), View.Name,
			                                                      *Colours[Colour].Id.ToString(),
			                                                      Sizes[Size].Y),
			                                      false, false);
			Next = Now + .2;
			return false;
		default:
			SendVaultKey(Player, EKeys::RightMouseButton, false);
			Next = Now + .6;
			Stage = 0;
			if (++Colour < Colours.Num())
				return false;
			Colour = 0;
			if (++Index < UE_ARRAY_COUNT(Places))
				return false;
			Index = 0;
			return ++Size == UE_ARRAY_COUNT(Sizes);
		}
	}
	bool bWarm = false;
	int32 Stage = 0;
	int32 Colour = 0;
	int32 Index = 0;
	int32 Size = 0;
	double Next = 1;
};

// Choose each colour as a player does, then find it again after a retry, a load and another launch.
class FGloveChoice final : public VaultSaved::FTitleWalk
{
public:
	using FTitleWalk::FTitleWalk;

private:
	static const FVaultGloveColour& ColourAt(int32 Index)
	{
		return VaultGloves::Colours()[Index];
	}
	static int32 Count()
	{
		return VaultGloves::Colours().Num();
	}
	// Characters are named after their gloves, so the title screen can find them.
	static FString Stranger()
	{
		return TEXT("Stranger");
	}
	void Wears(const FVaultGloveColour& Expected, const TCHAR* Where) const
	{
		Test.TestTrue(FString(Where) + TEXT(", both hands show"), ShowsHands());
		for (const TCHAR* Hand : {TEXT("Grip"), TEXT("Reach")})
			CheckGlove(Test, *Hero, Hand, Expected, Where);
	}
	void Hold(bool bShield)
	{
		Hero->FindComponentByClass<UVaultInventory>()->Restore(Carrying(TEXT("IronSword"), bShield, true));
		Wait(.2);
	}
	bool Walk() override
	{
		return ThisLaunch() == 1 && Index < Count() ? Make() : Find();
	}
	// One new character for each colour, all in one session.
	bool Make()
	{
		const auto& Colour = ColourAt(Index);
		switch (Stage++)
		{
		case 0:
			AtTitle();
			Choose(TEXT("New character"));
			return false;
		case 1:
			Write(Colour.Label);
			Press({EKeys::Enter, EKeys::Enter, EKeys::Right, EKeys::Right, EKeys::Enter});
			for (int32 Row = 0; Row < Index; ++Row)
				Press({EKeys::Down});
			return false;
		case 2:
			// Let the camera move the hands.
			Wait(.1);
			return false;
		case 3:
			Shows(TEXT("Choose your gloves"));
			Test.TestEqual(TEXT("The chosen row"), Selected(), FString(Colour.Label));
			Wears(Colour, TEXT("while choosing"));
			Test.TestTrue(TEXT("The waiting character keeps their own"),
			              Hero->CaptureRecord().GloveColour.IsNone());
			Press({EKeys::Enter, EKeys::Enter});
			return false;
		case 4:
			Playing(TEXT("The character starts"), VaultSaved::TitleArrival);
			Test.TestEqual(TEXT("The choice is recorded"), Hero->CaptureRecord().GloveColour, Colour.Id);
			Test.TestFalse(TEXT("The hands wait for a weapon"), ShowsHands() || ShowsLamp());
			Hold(false);
			return false;
		case 5:
			Wears(Colour, TEXT("with a sword"));
			Hold(true);
			return false;
		case 6:
			Wears(Colour, TEXT("with the shield"));
			GoTo(BeyondArch);
			return false;
		case 7:
			SavedAt(TEXT("They save"), VaultSaved::TitleArch);
			Hero->Hurt(1000);
			Press({EKeys::Enter});
			return false;
		case 8:
			Wait(.2);
			return false;
		case 9:
			Test.TestFalse(TEXT("They are back on their feet"), Hero->IsDefeated());
			Wears(Colour, TEXT("after a retry"));
			LeaveByKeys();
			return false;
		default:
			AtTitle();
			Test.TestFalse(TEXT("No gloves are on show"), ShowsHands() || ShowsLamp());
			for (const TCHAR* Hand : {TEXT("Grip"), TEXT("Reach")})
				CheckGlove(Test, *Hero, Hand, ColourAt(0), TEXT("on the waiting character"));
			Stage = 0;
			++Index;
			return false;
		}
	}
	// Load everyone in turn, then someone whose gloves this build does not know.
	bool Find()
	{
		const bool bStranger = Found == Count();
		const auto& Colour = ColourAt(bStranger ? 0 : Found);
		const FString Name = bStranger ? Stranger() : FString(Colour.Label);
		switch (Stage++)
		{
		case 0:
			AtTitle();
			if (bStranger && ThisLaunch() == 1)
			{
				auto It = Someone(Name, 10);
				It.Character.GloveColour = Unknown;
				It.Character.Pack = Carrying(TEXT("IronSword"), true, true);
				Test.TestTrue(TEXT("Add someone from another version"), Store.Write(FGuid::NewGuid(), It));
			}
			Choose(TEXT("Load"));
			return false;
		case 1:
			Choose(*Name);
			return false;
		case 2:
			Wait(.2);
			return false;
		case 3:
			Playing(TEXT("They carry on"), VaultSaved::TitleArch);
			Wears(Colour, TEXT("after a load, with the shield"));
			Keeps(bStranger ? Unknown : Colour.Id);
			Hold(false);
			return false;
		case 4:
			Wears(Colour, TEXT("after a load, with a sword"));
			Hold(true);
			return false;
		case 5:
			GoTo(Square);
			return false;
		case 6:
			GoTo(BeyondArch);
			return false;
		case 7:
			SavedAt(TEXT("They save again"), VaultSaved::TitleArch);
			Keeps(bStranger ? Unknown : Colour.Id);
			LeaveByKeys();
			return false;
		default:
			Stage = 0;
			return ++Found > Count();
		}
	}
	void Keeps(FName Id) const
	{
		Test.TestEqual(TEXT("The record keeps the colour"), Hero->CaptureRecord().GloveColour, Id);
		Test.TestEqual(TEXT("So does the file"), Store.ReadLatest().Snapshot.Character.GloveColour, Id);
	}
	const FName Unknown{TEXT("Glove.Gone")};
	int32 Index = 0;
	int32 Found = 0;
};

void CheckList(FAutomationTestBase& Test)
{
	const auto Colours = VaultGloves::Colours();
	Test.TestTrue(TEXT("There are at least three colours"), Colours.Num() >= 3);
	TSet<FName> Ids;
	TSet<FString> Labels;
	for (const auto& Colour : Colours)
	{
		Ids.Add(Colour.Id);
		Labels.Add(Colour.Label);
		Test.TestTrue(TEXT("Each colour is found by its ID"), &VaultGloves::Find(Colour.Id) == &Colour);
	}
	Test.TestTrue(TEXT("Each colour has its own ID and name"),
	              Ids.Num() == Colours.Num() && Labels.Num() == Colours.Num() && !Ids.Contains(NAME_None) &&
	                  !Labels.Contains(FString()));
	// Saves will hold these, so a change here breaks them.
	for (const TCHAR* Id : {TEXT("Walnut"), TEXT("IronBlack"), TEXT("Moss")})
		Test.TestTrue(TEXT("The first colours keep their IDs"), Ids.Contains(FName(Id)));
	for (const FName Id : {FName(TEXT("Glove.Gone")), FName()})
		Test.TestEqual(TEXT("Anything else is the default"), VaultGloves::Find(Id).Id, FName(TEXT("Walnut")));
}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGlovesTest, "HollowVault.Gloves",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FGlovesTest::RunTest(const FString&)
{
	CheckList(*this);
	if (FParse::Param(FCommandLine::Get(), TEXT("CaptureInventory")))
	{
		ADD_LATENT_AUTOMATION_COMMAND(FGloveViews(*this));
	}
	else
	{
		ADD_LATENT_AUTOMATION_COMMAND(FGloveColours(*this));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCreateGlovesTest, "HollowVault.CreateGloves",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCreateGlovesTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FGloveChoice(*this));
	return true;
}
#endif
