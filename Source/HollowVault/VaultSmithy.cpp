#include "VaultSmithy.h"
#include "Presentation/Bryn.h"
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

namespace
{
const FVaultRecipe SmithyRecipes[] = {
    {EVaultStation::Anvil, TEXT("IronIngot"), 1, TEXT("IronSword")},
    {EVaultStation::LeatherBench, TEXT("Leather"), 2, TEXT("LeatherArmour")},
};
const FVaultRecipe &IronSword = SmithyRecipes[0], &LeatherArmour = SmithyRecipes[1];

// The licensed figure stands at the forge. The project's own Bryn sits on the crate.
FVaultPresentation AtForge(FVaultPresentation Pose)
{
	Pose.Rest = {-14, -32, 0};
	Pose.Phase = 3.72f;
	Pose.BlinkRate = .98f;
	Pose.ReplyYaw = -8;
	Pose.PromptFocus = .36f;
	return Pose;
}
} // namespace

const TCHAR* VaultSmithy::Instruction(const AVaultCharacter& Hero)
{
	if (Hero.HasDiscovered(Complete))
		return TEXT("Find Runa in the barrow.");
	if (Hero.HasDiscovered(BoughtIngot))
		return TEXT("Use the anvil beside the forge.");
	return Hero.HasDiscovered(Lesson) ? TEXT("Buy an iron ingot at the smith's counter.")
	                                  : TEXT("Speak to the blacksmith by the well.");
}

TConstArrayView<FVaultRecipe> VaultSmithy::Recipes()
{
	return SmithyRecipes;
}

AVaultBryn::AVaultBryn()
{
	if (!Assemble(TEXT("Smith"), AtForge(Standing())))
		Dress(TEXT("Bryn"), VaultPresentation::ForBryn());
	Conversation.Speaker = TEXT("Bryn the blacksmith");
	Conversation.CarriedItemGreeting = TEXT("Namesake");
	Conversation.Lines.Add(
	    Conversation.CarriedItemGreeting,
	    FVaultLine{TEXT("You've come back in one piece, and you've brought the Namesake with you. Take it "
	                    "over to the well and lay it on the rim, so that everyone can see it."),
	               {}});
	Conversation.RevisitAfter = VaultSmithy::Lesson;
	const FName Home(TEXT("Home")), West(TEXT("West"));
	Conversation.OutcomeGreetings = {FVaultOutcome{VaultSmithy::BoughtIngot},
	                                 FVaultOutcome{VaultSmithy::Complete},
	                                 FVaultOutcome{Home, VaultNamesake::Id}};
	Conversation.Lines.Add(
	    Home, FVaultLine{TEXT("So the Namesake is home at last. Some of my own family are on that rim, and "
	                          "now I can go and read their names whenever I like. I promised Runa I'd send "
	                          "someone who was properly prepared, and I'm glad that I sent you."),
	                     {{TEXT("Is there more I can do?"), West}},
	                     NAME_None,
	                     VaultBelfry::Rite,
	                     TEXT("The Namesake is home, and the twelve people from the last ferry are on it "
	                          "with the rest. Runa stood at the well and read Ivar's name aloud. All I could "
	                          "do for her was bandage that arm. You did everything else.")});
	Conversation.Lines.Add(
	    West,
	    FVaultLine{
	        TEXT("There may be. My iron used to come from a mine at the end of the west road, but it was "
	             "shut in the same week as the barrow, and nobody has ever told me why. Now that the "
	             "Namesake is home, we've opened the road again. You could go and take a look at the mine."),
	        {},
	        VaultMineAdventure::Lead,
	        VaultMineAdventure::Entrance,
	        TEXT("So the mine is still shut tight. In that case there's nothing more you can do up there for "
	             "now, but you're welcome to use my forge while you wait.")});
	Conversation.Lines.Add(
	    VaultSmithy::Complete,
	    FVaultLine{TEXT("You're ready to go. You'll find Runa sitting by her fire in the barrow. If you need "
	                    "to make anything else, my forge is yours to use."),
	               {}});
	Conversation.Lines.Add(VaultSmithy::BoughtIngot,
	                       FVaultLine{TEXT("Good, you have your iron. Now take the ingot over to the anvil "
	                                       "beside the forge, and we'll make a sword of it."),
	                                  {}});
	Conversation.Lines.Add(
	    TEXT("Greeting"),
	    FVaultLine{TEXT("You'll have heard about Runa. She went down into the barrow to fetch her mother's "
	                    "relic, and she came back with her arm torn open. I bandaged it for her here, but "
	                    "she's gone back down to wait by her fire. I promised her that the next person I "
	                    "sent would go properly prepared. Would you like to make your own sword?"),
	               {{TEXT("Teach me"), TEXT("Revisit")}}});
	Conversation.Lines.Add(TEXT("Revisit"),
	                       FVaultLine{TEXT("First you'll need an iron ingot, which you can buy at my "
	                                       "counter. It's just to your left, by the stack of iron bars."),
	                                  {},
	                                  VaultSmithy::Lesson});
	Record(TEXT("Greeting"), TEXT("BrynGreeting"));
	Record(TEXT("Revisit"), TEXT("BrynLesson"));
	Record(VaultSmithy::BoughtIngot, TEXT("BrynIngot"));
	Record(VaultSmithy::Complete, TEXT("BrynReady"));
	Record(Conversation.CarriedItemGreeting, TEXT("BrynNamesake"));
	Record(Home, TEXT("BrynHome"), TEXT("BrynHomeKnown"));
	Record(West, TEXT("BrynWest"), TEXT("BrynWestKnown"));
}

AVaultWorkstation::AVaultWorkstation()
{
	auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Station"));
	Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	SetRootComponent(Mesh);
}

void AVaultWorkstation::SetUp(EVaultStation Kind, const TCHAR* Model, const TCHAR* Name, const TCHAR* Action)
{
	Station = Kind;
	Title = Name;
	Prompt = Action;
	const FString Path = FString::Printf(TEXT("/Game/Village/Smithy/%s.%s"), Model, Model);
	CastChecked<UStaticMeshComponent>(GetRootComponent())
	    ->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, *Path));
}

FVaultOffer AVaultWorkstation::Offer() const
{
	return {Prompt, true};
}

void AVaultWorkstation::Use(APawn& User)
{
	if (auto* Hero = Cast<AVaultCharacter>(&User); Hero && Hero->OpenMenu(*this))
	{
		Visitor = Hero;
		Selected = 0;
		Message.Reset();
	}
}

const FVaultRecipe* AVaultWorkstation::AvailableRecipe() const
{
	if (Station == IronSword.Station && Visitor->HasDiscovered(VaultSmithy::BoughtIngot))
		return &IronSword;
	if (Station == LeatherArmour.Station && Visitor->HasDiscovered(VaultSmithy::Complete))
		return &LeatherArmour;
	return nullptr;
}

FVaultPage AVaultWorkstation::Page() const
{
	FVaultPage View;
	View.Title = Title;
	if (!Message.IsEmpty())
	{
		View.Kind = EVaultPage::Notice;
		View.Body = Message;
		View.Help = {{TEXT("E / Esc"), TEXT("Leave")}};
		return View;
	}
	if (const auto* Recipe = AvailableRecipe())
	{
		const auto* Pack = Visitor->FindComponentByClass<UVaultInventory>();
		const auto* Output = UVaultInventory::FindItem(Recipe->Output);
		View.Rows = {Output->Label, TEXT("Leave")};
		View.Selected = Selected;
		const int32 Owned = Pack->MaterialCount(Recipe->Material);
		View.Body =
		    FString::Printf(TEXT("%s   %d owned / %d required."),
		                    *UVaultInventory::FindItem(Recipe->Material)->Label, Owned, Recipe->Required);
		if (Output->Protection > 0)
			View.Body += TEXT("\n") + Output->ProtectionText();
		if (Owned < Recipe->Required)
			View.Body +=
			    FString::Printf(TEXT("\nNeed %d more from Bryn's counter."), Recipe->Required - Owned);
		View.Help = {{TEXT("Up / Down"), TEXT("Choose")},
		             {TEXT("E / Enter"), Selected == 0 ? TEXT("Craft") : TEXT("Leave")},
		             {TEXT("Esc"), TEXT("Leave")}};
		return View;
	}
	View.Kind = EVaultPage::Notice;
	View.Body = VaultSmithy::Instruction(*Visitor);
	View.Help = {{TEXT("E / Esc"), TEXT("Leave")}};
	return View;
}

void AVaultWorkstation::Confirm()
{
	const auto* Recipe = AvailableRecipe();
	if (!Recipe || Selected != 0 || !Message.IsEmpty())
	{
		Cancel();
		return;
	}
	auto* Pack = Visitor->FindComponentByClass<UVaultInventory>();
	const bool bFirstSword = Recipe == &IronSword && !Visitor->HasDiscovered(VaultSmithy::Complete);
	if (Pack->MaterialCount(Recipe->Material) < Recipe->Required)
		return;
	if (!Pack->Craft(*Recipe, bFirstSword))
	{
		Message = TEXT("Could not finish the craft. You kept your materials.");
		return;
	}
	if (bFirstSword)
	{
		Visitor->Discover(VaultSmithy::Complete);
		Message = TEXT("Bryn: That's a good sharp edge you've put on it. You're ready to go down to "
		               "Runa.\nIron sword equipped. Press R to draw.");
		UGameplayStatics::PlaySound2D(this,
		                              LoadObject<USoundWave>(nullptr, TEXT("/Game/Supplies/Chime.Chime")));
	}
	else
		Message = UVaultInventory::FindItem(Recipe->Output)->Label + TEXT(" added to pack.");
}

void AVaultWorkstation::Cancel()
{
	if (Visitor.IsValid())
		Visitor->CloseMenu();
	Visitor.Reset();
}
