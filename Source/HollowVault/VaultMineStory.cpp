#include "VaultMineStory.h"
#include "Presentation/Edda.h"
#include "VaultCharacter.h"
#include "VaultGameMode.h"
#include "VaultHakon.h"
#include "VaultMetaHuman.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "VaultMine.h"
#include "VaultMineWords.h"
#include "VaultPlace.h"
#include "VaultSmithy.h"
#include "VaultVitality.h"
#include "VaultWestRoad.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundBase.h"

namespace
{
enum EMinePerson
{
	ToBryn,
	ToHalvar,
	ToRuna,
	MinePeople
};
const FName MineGreeting(TEXT("Greeting")), MineQuestion(TEXT("Question")), MineNotYet(TEXT("NotYet"));
const FName ByFacts(TEXT("Mine.Now")), MineWho(TEXT("Who"));

bool IsBelowTheDrift(const FVector& Point)
{
	return Point.X < VaultMine::Inside.X - 1200 && Point.Z < VaultMine::Inside.Z;
}
} // namespace

FVaultMineFacts FVaultMineFacts::Of(const AVaultCharacter& Hero)
{
	using namespace VaultMine;
	FVaultMineFacts Facts;
	Facts.bLead = Hero.HasDiscovered(VaultMineAdventure::Lead);
	Facts.bTookOrder = Hero.HasDiscovered(TookOrder);
	Facts.bHakonFell = Hero.Experience().Awards.Contains(VaultMine::Hakon);
	Facts.bHeardHakon = Hero.HasDiscovered(HeardHakon);
	Facts.bRead = Hero.HasDiscovered(OrderRead);
	Facts.bBurned = Hero.HasDiscovered(OrderBurned);
	Facts.bHasSecond = Hero.FindComponentByClass<UVaultInventory>()->Has(SecondOrder);
	Facts.bGaveSecond = Hero.HasDiscovered(GaveSecond);
	Facts.bSaidNobody = Hero.HasDiscovered(ToldNobody);
	Facts.bComplete = Hero.HasCompleted(VaultMineAdventure::Id);
	return Facts;
}

FString VaultMine::Road(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultMineFacts::Of(Hero);
	if (Facts.bRead || Facts.bBurned)
		return IsBelowTheDrift(Hero.GetActorLocation()) ? TEXT("Ride the cage up and tell Bryn at the forge.")
		                                                : TEXT("Tell Bryn at the forge.");
	if (Facts.bHeardHakon)
		return TEXT("Give the order to Hakon or to Aud.");
	if (Facts.bHakonFell)
		return TEXT("Talk to Hakon, the foreman.");
	if (Facts.bTookOrder)
		return TEXT("Find out who is knocking, deep in the mine.");
	if (!Facts.bLead)
		return TEXT("Ask Bryn what comes next.");
	return VaultPlace::IsInMine(Hero.GetActorLocation()) ? TEXT("Find out who had the mine shut.")
	                                                     : TEXT("Follow the west road to the old mine.");
}
FString VaultMine::Pause(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultMineFacts::Of(Hero);
	if (Facts.bRead)
		return TEXT("Hakon has read the order and the knocking has stopped. Take the cage back up, go home "
		            "to Hollowmere and tell Bryn at the forge what you found.");
	if (Facts.bBurned)
		return TEXT("Aud has burned the order, and the miners are still knocking. Take the cage back up, go "
		            "home to Hollowmere and tell Bryn at the forge what you found.");
	if (Facts.bHeardHakon)
		return TEXT(
		    "Hakon and Aud both want the order that shut the mine. You can give it to either of them, and "
		    "then go home and tell Bryn. If you want to read it again first, it is in your pack.");
	if (Facts.bHakonFell)
		return TEXT("Hakon, the foreman, has put down his hammer. Talk to him and find out what happened to "
		            "the miners before you decide who should have the order.");
	if (Facts.bTookOrder)
		return TEXT("You are carrying the order that shut the mine, signed by Aud. Something is still "
		            "knocking further down. Find a way past the rock fall and see who it is.");
	if (Facts.bLead)
		return TEXT("Bryn has unlocked the old mine at the top of the west road. Go inside and find out who "
		            "had it shut, and why.");
	return TEXT("Ask Bryn at the forge what comes next. The Namesake is home, and the road west of "
	            "Hollowmere is open again.");
}
TArray<FString> VaultMine::Steps(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultMineFacts::Of(Hero);
	TArray<FString> Done;
	auto Add = [&Done](bool bDone, const TCHAR* Step) {
		if (bDone)
			Done.Add(Step);
	};
	Add(Facts.bLead, TEXT("Bryn unlocked the old mine for you."));
	Add(Facts.bTookOrder, TEXT("You found the order that shut the mine."));
	Add(Facts.bHakonFell, TEXT("You beat Hakon, the foreman."));
	Add(Facts.bHeardHakon, TEXT("Hakon told you what happened to the miners."));
	Add(Facts.bRead, TEXT("Hakon read the order and the knocking stopped."));
	Add(Facts.bBurned, TEXT("Aud burned the order."));
	Add(Facts.bComplete, TEXT("You told Bryn what you found."));
	return Done;
}

AVaultMineStory::AVaultMineStory()
{
	PrimaryActorTick.bCanEverTick = true;
	Rap = LoadObject<USoundBase>(nullptr, TEXT("/Game/Mine/Hakon/Knock.Knock"));
	Scrape = LoadObject<USoundBase>(nullptr, TEXT("/Game/Mine/Hakon/Scrape.Scrape"));
	for (const auto& [Name, Words] : VaultMineWords::All())
		Recordings.Add(Name, AVaultPosedSpeaker::Recorded(*Name.ToString()));
}
AVaultAud::AVaultAud()
{
	auto Pose = Standing();
	Pose.Rest = {-16, 6, 0};
	Pose.Phase = 5.2f;
	Pose.Tempo = .66f;
	Pose.BlinkRate = .7f;
	Pose.Lens.X = 116;
	if (!Assemble(TEXT("Aud"), Pose))
		Dress(TEXT("Edda"), VaultPresentation::ForEdda());
}
FVaultLine AVaultMineStory::Tell(FName Recording, TArray<FVaultReply> Replies, FName Discovery) const
{
	FVaultLine Line{VaultMineWords::All().FindChecked(Recording), MoveTemp(Replies), Discovery};
	Line.Speech = Recordings.FindChecked(Recording);
	return Line;
}
void AVaultMineStory::BeginPlay()
{
	Super::BeginPlay();
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(500, 0, 0);
	Range->Attenuation.FalloffDistance = 4500;
	Living.SetNum(MinePeople);
	for (TActorIterator<AVaultSpeaker> Person(GetWorld()); Person; ++Person)
	{
		if (Person->IsA<AVaultBryn>())
			Living[ToBryn] = *Person;
		else if (Person->IsA<AVaultHalvar>())
			Living[ToHalvar] = *Person;
		else if (Person->IsA<AVaultRuna>())
			Living[ToRuna] = *Person;
	}
	for (const auto& Person : Living)
		Usual.Add(Person->Conversation);
	Retell();
	Hakon->Life->OnHit.AddUObject(this, &AVaultMineStory::AfterBlow);
}
// He falls wherever he is standing, which may be far from the place where the player returns to.
void AVaultMineStory::AfterBlow(int32 Remaining, int32)
{
	if (auto* Visitor = Hero(); Visitor && !Remaining && !Visitor->IsDefeated())
		GetWorld()->GetAuthGameMode<AVaultGameMode>()->Autosave.SaveAt(*Visitor, VaultMine::HakonBeaten());
}
AVaultCharacter* AVaultMineStory::Hero() const
{
	return Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
}
void AVaultMineStory::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	auto* Visitor = Hero();
	if (!Visitor)
		return;
	Settle(*Visitor);
	if (const auto Next = FVaultMineFacts::Of(*Visitor); !(Next == Facts))
	{
		Facts = Next;
		Retell();
	}
	auto Show = [](AActor& Person, bool bShown) {
		Person.SetActorHiddenInGame(!bShown);
		Person.SetActorEnableCollision(bShown);
	};
	// Aud goes once she has finished speaking.
	const auto* Dialogue = Visitor->FindComponentByClass<UVaultDialogue>();
	Show(*Aud, !Facts.bBurned || Dialogue->ActiveSpeaker() == Aud);
	Knock();
}

// Whatever a conversation has just decided.
void AVaultMineStory::Settle(AVaultCharacter& Visitor)
{
	using namespace VaultMine;
	// His first words tell the player who knocked and why.
	if (Visitor.FindComponentByClass<UVaultDialogue>()->ActiveSpeaker() == Hakon)
		Visitor.Discover(HeardHakon);
	auto& Pack = *Visitor.FindComponentByClass<UVaultInventory>();
	const bool bBurned = Visitor.HasDiscovered(OrderBurned);
	if (bBurned && Pack.Has(Order) && Pack.Has(SecondOrder))
		Pack.Consume(SecondOrder);
	const bool bJustAnswered = (bBurned || Visitor.HasDiscovered(OrderRead)) && Pack.Consume(Order);
	if (Visitor.HasDiscovered(GaveSecond))
		Pack.Consume(SecondOrder);
	// The choice is never lost, even if the player quits before the next checkpoint.
	if (bJustAnswered)
		GetWorld()->GetAuthGameMode<AVaultGameMode>()->Autosave.SaveAt(Visitor, Answered(!bBurned));
	const bool bTelling = Visitor.HasDiscovered(ToldAud) || Visitor.HasDiscovered(ToldNobody) ||
	                      Visitor.HasDiscovered(ToldBurned);
	if (!bTelling || Visitor.HasCompleted(VaultMineAdventure::Id) || !Visitor.OpenMenu(*this))
		return;
	// Finish everything before the one save, so that it holds the whole ending.
	Visitor.CompleteAdventure(VaultMineAdventure::Id);
	Visitor.AwardExperience(TellingBryn, 40);
	GetWorld()->GetAuthGameMode<AVaultGameMode>()->Autosave.Finish(Visitor);
}
FVaultPage AVaultMineStory::Page() const
{
	FVaultPage Ending;
	Ending.Kind = EVaultPage::Ending;
	Ending.Title = TEXT("Adventure complete");
	const bool bRead = Hero() && Hero()->HasDiscovered(VaultMine::OrderRead);
	const bool bRunaKnows = Hero() && Hero()->HasDiscovered(VaultMine::GaveSecond);
	Ending.Body =
	    bRead ? TEXT("In Hollowmere people now talk openly about Aud and what she did. The nine miners have "
	                 "put down their tools, and the mine is quiet at last. Aud is still digging at the rock "
	                 "fall, although there is nobody left for her to save.")
	    : bRunaKnows ? TEXT("Aud has stopped digging. Runa knows what her mother did, and that she went back "
	                        "to put it right. But anyone who stands at the doors of the mine can still hear "
	                        "the miners calling for help, with two knocks and a long scrape.")
	                 : TEXT("Aud has stopped digging, and Runa can still think well of the mother she "
	                        "remembers. But anyone who stands at the doors of the mine can still hear the "
	                        "miners calling for help, with two knocks and a long scrape.");
	Ending.Help = {{TEXT("E / Esc"), TEXT("Continue")}};
	return Ending;
}
void AVaultMineStory::Cancel()
{
	if (auto* Visitor = Hero())
		Visitor->CloseMenu();
}

bool AVaultMineStory::IsKnocking() const
{
	const auto* Visitor = Hero();
	if (!Visitor || Facts.bRead)
		return false;
	const FVector Place = Visitor->GetActorLocation();
	return IsBelowTheDrift(Place) || (Facts.bBurned && Place.X < VaultWestRoad::MineDoor.X + 450);
}
void AVaultMineStory::Knock()
{
	const double Time = GetWorld()->GetTimeSeconds();
	if (Time < NextKnock)
		return;
	// The order may be read in the middle of a signal, and then he stops.
	if (!IsKnocking())
	{
		Beat = 0;
		NextKnock = Time + 1;
		return;
	}
	// Two knocks, then a long scrape, then a rest.
	static constexpr double Pauses[] = {.6, .75, 11};
	const FVector Place = Hero()->GetActorLocation();
	const bool bBelow = IsBelowTheDrift(Place);
	const FVector Source =
	    bBelow ? Hakon->GetActorLocation() : VaultWestRoad::MineDoor + FVector(-60, 0, 100);
	UGameplayStatics::PlaySoundAtLocation(this, Beat < 2 ? Rap : Scrape, Source, bBelow ? 1.f : .4f, 1, 0,
	                                      Range);
	NextKnock = Time + Pauses[Beat];
	Beat = (Beat + 1) % UE_ARRAY_COUNT(Pauses);
}

void AVaultMineStory::Retell()
{
	RetellBelow();
	RetellHome();
	OnRetold.Broadcast();
}
void AVaultMineStory::RetellBelow()
{
	using namespace VaultMine;
	auto& Digger = Aud->Conversation;
	Digger = {};
	Digger.Speaker = TEXT("Aud");
	const FVaultReply AskWho{TEXT("Who are you?"), MineWho};
	Digger.Lines.Add(MineWho, Tell(TEXT("AudWho"), {{TEXT("Ask something else"), MineGreeting}}));
	if (Facts.bRead)
		Digger.Lines.Add(MineGreeting, Tell(TEXT("AudQuiet"), {}));
	else if (Facts.bBurned)
		Digger.Lines.Add(MineGreeting, FVaultLine{TEXT("It's done."), {}});
	else if (!Facts.bHeardHakon)
	{
		Digger.Lines.Add(MineGreeting,
		                 Tell(TEXT("AudGreeting"), {AskWho, {TEXT("Will you take the order?"), MineNotYet}}));
		Digger.Lines.Add(MineNotYet, Tell(TEXT("AudListen"), {{TEXT("Ask something else"), MineGreeting}}));
	}
	else
	{
		Digger.Lines.Add(MineGreeting,
		                 Tell(TEXT("AudAsks"), {{TEXT("What would you do with it?"), MineQuestion}, AskWho}));
		Digger.Lines.Add(MineQuestion, Tell(TEXT("AudWould"), {{TEXT("Not yet"), MineNotYet},
		                                                       {TEXT("Give Aud the order"), OrderBurned}}));
		Digger.Lines.Add(MineNotYet, Tell(TEXT("AudNotYet"), {{TEXT("Ask something else"), MineGreeting}}));
		Digger.Lines.Add(OrderBurned,
		                 Tell(Facts.bHasSecond ? TEXT("AudBurnsBoth") : TEXT("AudBurns"), {}, OrderBurned));
	}

	auto& Foreman = Hakon->Conversation;
	Foreman = {};
	Foreman.Speaker = TEXT("Hakon");
	if (Facts.bRead)
		Foreman.Lines.Add(MineGreeting, Tell(TEXT("HakonRest"), {}));
	else if (Facts.bBurned)
		Foreman.Lines.Add(MineGreeting, Tell(TEXT("HakonUnanswered"), {}));
	else
	{
		Foreman.Lines.Add(MineGreeting,
		                  Tell(TEXT("HakonGreeting"), {{TEXT("I have the order here."), MineQuestion},
		                                               {TEXT("Who are you?"), MineWho}}));
		Foreman.Lines.Add(MineWho, Tell(TEXT("HakonWho"), {{TEXT("Ask something else"), MineGreeting}}));
		Foreman.Lines.Add(
		    MineQuestion,
		    FVaultLine{TEXT("You are holding the order that Aud signed. She carved the names of the dead, "
		                    "and she is Runa's mother. The miners were still alive when she had the doors "
		                    "shut. If you let Hakon read it, the miners can rest, but Runa and the whole "
		                    "valley will learn what Aud did."),
		               {{TEXT("Not yet"), MineNotYet}, {TEXT("Give Hakon the order"), OrderRead}}});
		Foreman.Lines.Add(MineNotYet,
		                  Tell(TEXT("HakonNotYet"), {{TEXT("Ask something else"), MineGreeting}}));
		Foreman.Lines.Add(OrderRead, Tell(TEXT("HakonReads"), {}, OrderRead));
	}
}
void AVaultMineStory::Say(int32 Person, FVaultLine Line)
{
	auto& Talk = Living[Person]->Conversation;
	Talk.Lines.Add(ByFacts, MoveTemp(Line));
	Talk.OutcomeGreetings.Add(FVaultOutcome{ByFacts, VaultNamesake::Id});
	Talk.bOutcomeOutranksItem = true;
}
void AVaultMineStory::RetellHome()
{
	using namespace VaultMine;
	for (int32 Person = 0; Person < MinePeople; ++Person)
		Living[Person]->Conversation = Usual[Person];

	auto& Smith = Living[ToBryn]->Conversation;
	if (Facts.bComplete)
		Say(ToBryn, Tell(Facts.bRead ? TEXT("BrynMineTruth") : TEXT("BrynMineRefuses"), {}));
	else if (Facts.bRead)
	{
		Say(ToBryn, Tell(TEXT("BrynMineQuiet"), {{TEXT("It was Aud. The miners were alive."), ToldAud}}));
		Smith.Lines.Add(ToldAud, Tell(TEXT("BrynMineAud"), {}, ToldAud));
	}
	else if (Facts.bBurned)
	{
		Say(ToBryn, Tell(TEXT("BrynMineKnocks"), {{TEXT("Nobody had signed the order."), ToldNobody},
		                                          {TEXT("I burned the order."), ToldBurned}}));
		Smith.Lines.Add(ToldNobody, Tell(TEXT("BrynMineNobody"), {}, ToldNobody));
		Smith.Lines.Add(ToldBurned, Tell(TEXT("BrynMineBurned"), {}, ToldBurned));
	}
	else if (Facts.bTookOrder)
		Say(ToBryn, Tell(TEXT("BrynMineFirst"), {}));
	else if (Facts.bLead)
		Say(ToBryn, Tell(TEXT("BrynMineOpen"), {}));

	if (Facts.bComplete)
		Say(ToHalvar, Tell(Facts.bRead         ? TEXT("HalvarMineTruth")
		                   : Facts.bSaidNobody ? TEXT("HalvarMineNobody")
		                                       : TEXT("HalvarMineBurned"),
		                   {}));

	if (Facts.IsCarryingOrder())
	{
		Say(ToRuna, Tell(TEXT("RunaMineSeal"), {}));
		return;
	}
	if (!Facts.bRead && !Facts.bBurned)
		return;
	const FVaultReply Offer{TEXT("Give her the second order"), GaveSecond}, Keep{TEXT("Not yet"), MineNotYet};
	auto& Daughter = Living[ToRuna]->Conversation;
	if (Facts.bGaveSecond)
		Say(ToRuna, Tell(Facts.bRead ? TEXT("RunaMineKeeps") : TEXT("RunaMineKnows"), {}));
	else if (Facts.bRead)
		Say(ToRuna,
		    Tell(TEXT("RunaMineRead"),
		         Facts.bHasSecond ? TArray<FVaultReply>{{TEXT("She wrote a second order."), MineQuestion}}
		                          : TArray<FVaultReply>{}));
	else
		Say(ToRuna,
		    Tell(TEXT("RunaMineBurned"),
		         Facts.bHasSecond ? TArray<FVaultReply>{{TEXT("She wrote a second order."), MineQuestion}}
		                          : TArray<FVaultReply>{}));
	if (!Facts.bHasSecond)
		return;
	Daughter.Lines.Add(MineQuestion,
	                   Tell(Facts.bRead ? TEXT("RunaMineAsks") : TEXT("RunaMineQuestion"), {Keep, Offer}));
	Daughter.Lines.Add(MineNotYet, Tell(TEXT("RunaMineNotYet"), {}));
	Daughter.Lines.Add(GaveSecond, Tell(Facts.bRead ? TEXT("RunaMineGivenRead") : TEXT("RunaMineGivenBurned"),
	                                    {}, GaveSecond));
}
