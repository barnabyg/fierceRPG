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
	Conversation.Lines.Add(Conversation.CarriedItemGreeting,
	                       FVaultLine{TEXT("You kept your edge and brought the Namesake "
	                                       "back. Lay it on the rim of the well."),
	                                  {}});
	Conversation.RevisitAfter = VaultSmithy::Lesson;
	const FName Home(TEXT("Home")), West(TEXT("West"));
	Conversation.OutcomeGreetings = {FVaultOutcome{VaultSmithy::BoughtIngot},
	                                 FVaultOutcome{VaultSmithy::Complete},
	                                 FVaultOutcome{Home, VaultNamesake::Id}};
	Conversation.Lines.Add(
	    Home,
	    FVaultLine{TEXT("So the Namesake is home. My own dead are on that rim, and now I can read their "
	                    "names. I promised Runa I'd send someone prepared. I sent the right one."),
	               {{TEXT("Is there more I can do?"), West}},
	               NAME_None,
	               VaultBelfry::Rite,
	               TEXT("The Namesake is home, with the twelve from the last ferry on it. Runa read Ivar's "
	                    "name aloud at the well. I could only bind that arm. You did the rest.")});
	Conversation.Lines.Add(West,
	                       FVaultLine{TEXT("My iron once came from a mine up the west road. It was shut the "
	                                       "same week as the barrow. Nobody has said why. With the Namesake "
	                                       "home, we've opened the road. Go and look at the door."),
	                                  {},
	                                  VaultMineAdventure::Lead,
	                                  VaultMineAdventure::Entrance,
	                                  TEXT("Still shut fast, then? There's nothing more to do up there for "
	                                       "now. My forge is yours while you wait.")});
	Conversation.Lines.Add(
	    VaultSmithy::Complete,
	    FVaultLine{TEXT("Find Runa by her fire in the barrow. My forge is yours to use."), {}});
	Conversation.Lines.Add(VaultSmithy::BoughtIngot,
	                       FVaultLine{TEXT("Take the ingot to the anvil beside the forge."), {}});
	Conversation.Lines.Add(
	    TEXT("Greeting"), FVaultLine{TEXT("Runa came back with her arm torn open. I bound it here. She's "
	                                      "gone back to the fire in the barrow. I promised her the next soul "
	                                      "I sent down would go prepared. Want to make your own sword?"),
	                                 {{TEXT("Teach me"), TEXT("Revisit")}}});
	Conversation.Lines.Add(
	    TEXT("Revisit"),
	    FVaultLine{TEXT("Buy one iron ingot at my counter. Look to your left for the stack of iron bars."),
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
		Message = TEXT(
		    "Bryn: A good edge. You're ready to go down to Runa.\nIron sword equipped. Press R to draw.");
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
