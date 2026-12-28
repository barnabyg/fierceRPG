#include "VaultHouseStory.h"
#include "VaultBones.h"
#include "VaultCharacter.h"
#include "VaultDoor.h"
#include "VaultGameMode.h"
#include "VaultHouse.h"
#include "VaultHouseAdventure.h"
#include "VaultHouseLamp.h"
#include "VaultHouseWords.h"
#include "VaultMetaHuman.h"
#include "VaultMineAdventure.h"
#include "VaultMineStory.h"
#include "VaultNamesake.h"
#include "VaultOrm.h"
#include "VaultPlace.h"
#include "VaultVitality.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"

namespace
{
const FName HouseGreeting(TEXT("Greeting")), HouseQuestion(TEXT("Question")), HouseNotYet(TEXT("NotYet"));
const FName HouseNow(TEXT("House.Now")), HouseWho(TEXT("House.Who")), HouseLamps(TEXT("House.Lamps"));
const FName MineNow(TEXT("Mine.Now"));
} // namespace

FVaultHouseFacts FVaultHouseFacts::Of(const AVaultCharacter& Hero)
{
	using namespace VaultHouse;
	FVaultHouseFacts Facts;
	Facts.bReady = Hero.HasCompleted(VaultMineAdventure::Id);
	Facts.bLead = Hero.HasDiscovered(VaultHouseAdventure::Lead);
	Facts.bMetEira = Hero.HasDiscovered(MetEira);
	Facts.bHasCandle = Hero.HasDiscovered(TookCandle);
	Facts.bOrmFell = Hero.Experience().Awards.Contains(VaultHouse::Orm);
	Facts.bHeardOrm = Hero.HasDiscovered(HeardOrm);
	Facts.bLit = Hero.HasDiscovered(CandleLit);
	Facts.bKept = Hero.HasDiscovered(CandleKept);
	Facts.bHasLetter = Hero.FindComponentByClass<UVaultInventory>()->Has(Letter);
	Facts.bGaveLetter = Hero.HasDiscovered(GaveLetter);
	Facts.bComplete = Hero.HasCompleted(VaultHouseAdventure::Id);
	return Facts;
}
bool VaultHouse::HasAnswered(const AVaultCharacter& Hero)
{
	return Hero.HasDiscovered(CandleLit) || Hero.HasDiscovered(CandleKept);
}
FString VaultHouse::Road(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultHouseFacts::Of(Hero);
	const bool bInside = VaultPlace::IsInHouse(Hero.GetActorLocation());
	if (Facts.IsAnswered())
		return bInside ? TEXT("Leave by the front door and tell Halvar at his shop.")
		               : TEXT("Tell Halvar at his shop.");
	if (Facts.bHeardOrm)
		return TEXT("Decide whether to light Eira's candle for Orm.");
	if (Facts.bOrmFell)
		return TEXT("Talk to the dark man in the study.");
	if (Facts.bHasCandle)
		return TEXT("Look for Eira's father in the study.");
	if (Facts.bMetEira)
		return TEXT("Talk to Eira in her room.");
	if (!Facts.bLead)
		return TEXT("Talk to Halvar at the provisions shop.");
	return bInside ? TEXT("Find a way up to the lit window.")
	               : TEXT("Follow the west road to the old house.");
}
FString VaultHouse::Pause(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultHouseFacts::Of(Hero);
	if (Facts.bLit)
		return TEXT(
		    "You lit the candle, and Eira and her father have gone. Go out by the front door, back to "
		    "Hollowmere, and tell Halvar at his shop what happened.");
	if (Facts.bKept)
		return TEXT("You left the candle unlit. Orm is at rest, and Eira is still waiting at her window. Go "
		            "out by the front door, back to Hollowmere, and tell Halvar at his shop what happened.");
	if (Facts.bHeardOrm)
		return TEXT("The dark man is Orm, Eira's father. If you light her candle in front of him, they will "
		            "see each other at last, but she will learn that she is dead. If you leave it unlit, he "
		            "can rest and she will go on waiting. Talk to him in the study when you have decided.");
	if (Facts.bOrmFell)
		return TEXT(
		    "The dark man has stopped fighting and is on his knees in the study. Talk to him and find "
		    "out who he is.");
	if (Facts.bHasCandle)
		return TEXT("Eira has given you her last candle and the key to her father's study, which is on the "
		            "other side of the gallery. Get past the dark man and look for her father. The dark man "
		            "can only be hurt while lamplight is on him.");
	if (Facts.bMetEira)
		return TEXT(
		    "A girl called Eira keeps the light in the window. She is waiting for her father. Talk to "
		    "her again and find out how you can help.");
	if (!Facts.bLead)
		return TEXT("Halvar, who keeps the provisions shop in Hollowmere, has something on his mind. Go and "
		            "talk to him.");
	return TEXT(
	    "Halvar wants to know who lights a window in the old house on the west road, where nobody has "
	    "lived for forty years. Light the lamps as you go. Ghosts can only be hurt in the light, and "
	    "bones that fall in the light do not get up again.");
}
TArray<FString> VaultHouse::Steps(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultHouseFacts::Of(Hero);
	TArray<FString> Done;
	auto Add = [&Done](bool bDone, const TCHAR* Step) {
		if (bDone)
			Done.Add(Step);
	};
	Add(Facts.bLead, TEXT("Halvar asked you to find out who lights the window of the old house."));
	Add(Facts.bMetEira, TEXT("You met Eira, who is waiting for her father."));
	Add(Facts.bHasCandle, TEXT("Eira gave you her last candle and the key to the study."));
	Add(Facts.bOrmFell, TEXT("You beat the dark man in the study."));
	Add(Facts.bHeardOrm, TEXT("The dark man told you that he is Orm, Eira's father."));
	Add(Facts.bLit, TEXT("You lit the candle, and Eira and Orm went together."));
	Add(Facts.bKept, TEXT("You left the candle unlit and let Orm rest."));
	Add(Facts.bComplete, TEXT("You told Halvar what happened."));
	return Done;
}

AVaultHouseStory::AVaultHouseStory()
{
	PrimaryActorTick.bCanEverTick = true;
	for (const auto& [Name, Words] : VaultHouseWords::All())
		Recordings.Add(Name, AVaultPosedSpeaker::Recorded(*Name.ToString()));
}
void AVaultHouseStory::AddGlow(USceneComponent& Part)
{
	Glows.Add(&Part);
}
void AVaultHouseStory::AddLastLight(USceneComponent& Part)
{
	Part.SetVisibility(false);
	LastLights.Add(&Part);
}
FVaultLine AVaultHouseStory::Tell(FName Recording, TArray<FVaultReply> Replies, FName Discovery) const
{
	FVaultLine Line{VaultHouseWords::All().FindChecked(Recording), MoveTemp(Replies), Discovery};
	Line.Speech = Recordings.FindChecked(Recording);
	return Line;
}
AVaultCharacter* AVaultHouseStory::Hero() const
{
	return Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
}
void AVaultHouseStory::BeginPlay()
{
	Super::BeginPlay();
	for (TActorIterator<AVaultHalvar> Person(GetWorld()); Person; ++Person)
		Halvar = *Person;
	for (TActorIterator<AVaultMineStory> Story(GetWorld()); Story; ++Story)
		Mine = *Story;
	Mine->OnRetold.AddUObject(this, &AVaultHouseStory::RetellHalvar);
	Orm->Life->OnHit.AddUObject(this, &AVaultHouseStory::AfterBlow);
	RetellHouse();
	// The mine's story may already have begun.
	if (Mine->HasActorBegunPlay())
		Mine->Retell();
}
// He falls wherever he is, so the player returns to a safe place in the same room.
void AVaultHouseStory::AfterBlow(int32 Remaining, int32)
{
	auto* Visitor = Hero();
	if (!Visitor || Remaining || Visitor->IsDefeated())
		return;
	// Orm may not have heard of the blow yet, and the save must hold a steward who has fallen too.
	Orm->Steward->FindComponentByClass<UVaultVitality>()->Health = 0;
	GetWorld()->GetAuthGameMode<AVaultGameMode>()->Autosave.SaveAt(*Visitor, VaultHouse::OrmBeaten());
}
void AVaultHouseStory::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	auto* Visitor = Hero();
	if (!Visitor)
		return;
	Settle(*Visitor);
	if (const auto Next = FVaultHouseFacts::Of(*Visitor); !(Next == Facts))
	{
		Facts = Next;
		RetellHouse();
		Mine->Retell();
	}
	Arrange(*Visitor);
}
void AVaultHouseStory::Arrange(const AVaultCharacter& Visitor)
{
	const auto* Dialogue = Visitor.FindComponentByClass<UVaultDialogue>();
	const bool bWithOrm = Dialogue->ActiveSpeaker() == Orm;
	// They go once the player has read what they said.
	const bool bShown = !Facts.IsAnswered() || bWithOrm;
	if (Orm->IsHidden() == bShown)
	{
		Orm->SetActorHiddenInGame(!bShown);
		Orm->SetActorEnableCollision(bShown);
	}
	bTogether = Facts.bLit && bWithOrm;
	Reunited->Show(bTogether);
	if (bTogether)
	{
		const FVector Side = Orm->GetActorRotation().RotateVector({-6, 66, 30});
		Reunited->SetActorLocationAndRotation(Orm->GetActorLocation() + Side,
		                                      Orm->GetActorRotation() + FRotator(0, -48, 0));
	}
	Eira->Show(!Facts.bLit);
	for (const auto& Part : Glows)
		Part->SetVisibility(IsWindowLit());
	for (const auto& Part : LastLights)
	{
		Part->SetVisibility(bTogether);
		Part->SetWorldLocation(Orm->GetActorTransform().TransformPosition({72, 30, 62}));
	}
	if (Facts.bHasCandle)
		StudyDoor->Unlock();
}

// Whatever a conversation has just decided.
void AVaultHouseStory::Settle(AVaultCharacter& Visitor)
{
	using namespace VaultHouse;
	auto& Autosave = GetWorld()->GetAuthGameMode<AVaultGameMode>()->Autosave;
	const auto* Speaker = Visitor.FindComponentByClass<UVaultDialogue>()->ActiveSpeaker();
	if (Speaker == Eira)
		Visitor.Discover(MetEira);
	// His first words say who he is and how she died.
	if (Speaker == Orm)
		Visitor.Discover(HeardOrm);
	auto& Pack = *Visitor.FindComponentByClass<UVaultInventory>();
	if (Visitor.HasDiscovered(TookCandle) && !HasAnswered(Visitor) && !Pack.Has(Candle))
		Pack.Collect({TEXT("House.Candle"), Candle, 1});
	// The choice is never lost, even if the player quits before the next checkpoint.
	if (HasAnswered(Visitor) && Pack.Consume(Candle))
		Autosave.SaveAt(Visitor, Answered(Visitor.HasDiscovered(CandleLit)));
	if (Visitor.HasDiscovered(GaveLetter) && Pack.Consume(Letter))
		Visitor.AwardExperience(GaveLetter, 25);
	if (!Visitor.HasDiscovered(ToldHalvar) || Visitor.HasCompleted(VaultHouseAdventure::Id) ||
	    !Visitor.OpenMenu(*this))
		return;
	// Finish everything before the one save, so that it holds the whole ending.
	Visitor.CompleteAdventure(VaultHouseAdventure::Id);
	Visitor.AwardExperience(ToldHalvar, 40);
	Autosave.Finish(Visitor);
}
FVaultPage AVaultHouseStory::Page() const
{
	FVaultPage Ending;
	Ending.Kind = EVaultPage::Ending;
	Ending.Title = TEXT("Adventure complete");
	const bool bLit = Hero() && Hero()->HasDiscovered(VaultHouse::CandleLit);
	Ending.Body = bLit
	                  ? TEXT("The old house on the west road is empty, and its windows are dark. Eira knows "
	                         "what happened to her, and she and her father have gone together. Halvar still "
	                         "looks up at her window when he locks the shop at night.")
	                  : TEXT("Orm has stopped searching, and the old house is quiet. Eira's candle burns all "
	                         "night in her window, because nobody puts it out now. She is still waiting for "
	                         "her father. In the evenings Halvar walks up the road to wait with her.");
	Ending.Help = {{TEXT("E / Esc"), TEXT("Continue")}};
	return Ending;
}
void AVaultHouseStory::Cancel()
{
	if (auto* Visitor = Hero())
		Visitor->CloseMenu();
}

void AVaultHouseStory::RetellHouse()
{
	using namespace VaultHouse;
	auto& Girl = Eira->Conversation;
	Girl = {};
	Girl.Speaker = TEXT("Eira");
	const FVaultReply AskDark{TEXT("Who is the dark man?"), HouseWho};
	const FVaultReply Back{TEXT("Ask something else"), HouseGreeting};
	Girl.Lines.Add(HouseWho, Tell(TEXT("EiraDarkMan"), {Back}));
	if (Facts.bKept)
		Girl.Lines.Add(HouseGreeting, Tell(TEXT("EiraKept")));
	else if (Facts.bOrmFell)
		Girl.Lines.Add(HouseGreeting, Tell(TEXT("EiraAsks")));
	else if (Facts.bHasCandle)
		Girl.Lines.Add(HouseGreeting, Tell(TEXT("EiraWaits"), {AskDark}));
	else
	{
		Girl.Lines.Add(HouseGreeting,
		               Tell(TEXT("EiraGreeting"), {{TEXT("I'll look for him."), TookCandle}, AskDark}));
		Girl.Lines.Add(TookCandle, Tell(TEXT("EiraGives"), {}, TookCandle));
	}

	auto& Man = Orm->Conversation;
	Man = {};
	Man.Speaker = TEXT("Orm");
	Man.Lines.Add(HouseGreeting,
	              Tell(TEXT("OrmGreeting"), {{TEXT("Eira gave me her last candle."), HouseQuestion},
	                                         {TEXT("Who are the others in the house?"), HouseWho}}));
	Man.Lines.Add(HouseWho, Tell(TEXT("OrmServants"), {Back}));
	Man.Lines.Add(
	    HouseQuestion,
	    FVaultLine{
	        TEXT("Eira can only be seen by candlelight, and Orm has kept to the dark, so they have "
	             "never found each other. If you light the candle, they can go together, but she will "
	             "learn that she is dead and that her own candle killed her. If you leave it unlit, Orm "
	             "can rest, and Eira will never know. She will go on waiting for him at her window."),
	        {{TEXT("Not yet"), HouseNotYet},
	         {TEXT("Light the candle"), CandleLit},
	         {TEXT("Leave it unlit"), CandleKept}}});
	Man.Lines.Add(HouseNotYet, Tell(TEXT("OrmNotYet"), {Back}));
	Man.Lines.Add(CandleLit, Tell(TEXT("OrmLit"), {}, CandleLit));
	Man.Lines.Add(CandleKept, Tell(TEXT("OrmKept"), {}, CandleKept));
}
void AVaultHouseStory::RetellHalvar()
{
	using namespace VaultHouse;
	auto& Talk = Halvar->Conversation;
	// An older save can take the mine back a frame before this story notices.
	if (!Facts.bReady || !Talk.Lines.Contains(MineNow))
		return;
	const FVaultReply AskWho{TEXT("Who lived there?"), HouseWho}, AskLamps{TEXT("Is it safe?"), HouseLamps};
	const FName Lead = VaultHouseAdventure::Lead;
	Talk.Lines.Add(HouseWho, Tell(TEXT("HalvarHouseWho"), {AskLamps}));
	Talk.Lines.Add(HouseLamps, Tell(TEXT("HalvarHouseLamps"), {AskWho}));
	if (!Facts.bLead)
	{
		// His words about the mine still come first.
		Talk.Lines.FindChecked(MineNow).Replies = {{TEXT("Is anything else worrying you?"), Lead}};
		Talk.Lines.Add(Lead, Tell(TEXT("HalvarHouseLead"), {AskLamps, AskWho}, Lead));
		return;
	}
	FVaultLine Now;
	const FVaultReply Offer{TEXT("I found your letter to Eira in the cellar."), GaveLetter};
	if (Facts.bComplete)
		Now = Tell(Facts.bLit ? TEXT("HalvarHouseAfterLit") : TEXT("HalvarHouseAfterKept"));
	else if (Facts.bLit)
	{
		Now = Tell(TEXT("HalvarHouseDark"), {{TEXT("She and her father have gone together."), ToldHalvar}});
		Talk.Lines.Add(ToldHalvar, Tell(TEXT("HalvarHouseGone"), {}, ToldHalvar));
	}
	else if (Facts.bKept)
	{
		Now = Tell(TEXT("HalvarHouseBright"), {{TEXT("Eira is still waiting for her father."), ToldHalvar}});
		Talk.Lines.Add(ToldHalvar, Tell(TEXT("HalvarHouseStays"), {}, ToldHalvar));
	}
	else if (Facts.bMetEira)
		Now = Tell(TEXT("HalvarHouseFirst"), {AskLamps});
	else
		Now = Tell(TEXT("HalvarHouseGo"), {AskLamps, AskWho});
	if (Facts.bComplete && Facts.bHasLetter && !Facts.bGaveLetter)
	{
		Now.Replies.Add(Offer);
		Talk.Lines.Add(GaveLetter,
		               Tell(Facts.bLit ? TEXT("HalvarLetterLit") : TEXT("HalvarLetterKept"), {}, GaveLetter));
	}
	Talk.Lines.Add(HouseNow, MoveTemp(Now));
	Talk.OutcomeGreetings.Add(FVaultOutcome{HouseNow, VaultMineAdventure::Id});
	Talk.bOutcomeOutranksItem = true;
}
