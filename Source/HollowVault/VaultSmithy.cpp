#include "VaultSmithy.h"
#include "Presentation/Bryn.h"
#include "VaultCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

const TCHAR* VaultSmithy::Instruction(const AVaultCharacter& Hero)
{
	if (Hero.HasDiscovered(BoughtIngot))
		return TEXT("Use the anvil beside the forge.");
	return Hero.HasDiscovered(Lesson) ? TEXT("Buy an iron ingot at the smith's counter.")
	                                  : TEXT("Speak to the blacksmith by the well.");
}

AVaultBryn::AVaultBryn()
{
	Dress(TEXT("Bryn"), VaultPresentation::ForBryn());
	Conversation.Speaker = TEXT("Bryn the blacksmith");
	Conversation.RevisitAfter = VaultSmithy::Lesson;
	Conversation.OutcomeGreeting = VaultSmithy::BoughtIngot;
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
}

AVaultWorkstation::AVaultWorkstation()
{
	auto* Station = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Station"));
	Station->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	SetRootComponent(Station);
}

void AVaultWorkstation::SetUp(const TCHAR* Model, const TCHAR* Name, const TCHAR* Action)
{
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
		Visitor = Hero;
}

FVaultPage AVaultWorkstation::Page() const
{
	FVaultPage View;
	View.Kind = EVaultPage::Notice;
	View.Title = Title;
	View.Body = VaultSmithy::Instruction(*Visitor);
	View.Help = {{TEXT("E / Esc"), TEXT("Leave")}};
	return View;
}

void AVaultWorkstation::Cancel()
{
	if (Visitor.IsValid())
		Visitor->CloseMenu();
	Visitor.Reset();
}
