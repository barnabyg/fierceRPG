#include "VaultRoughStory.h"
#include "VaultCharacter.h"
#include "VaultGameMode.h"
#include "VaultMetaHuman.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "VaultRoughMine.h"
#include "VaultSmithy.h"
#include "VaultWestRoad.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundBase.h"

// Draft lines for the rough layout. #493 writes the real ones.
namespace
{
enum ERoughPerson
{
	ToBryn,
	ToHalvar,
	ToRuna,
	RoughPeople
};
const FName RoughGreeting(TEXT("Greeting")), RoughQuestion(TEXT("Question")), RoughNotYet(TEXT("NotYet"));
const FName ByFacts(TEXT("Rough.Mine.Now")), RoughWho(TEXT("Who"));

bool IsBelowTheDrift(const FVector& Point)
{
	return Point.X < VaultRoughMine::Inside.X - 1200 && Point.Z < VaultRoughMine::Inside.Z;
}
} // namespace

FVaultRoughFacts FVaultRoughFacts::Of(const AVaultCharacter& Hero)
{
	using namespace VaultRoughMine;
	FVaultRoughFacts Facts;
	Facts.bLead = Hero.HasDiscovered(VaultMineAdventure::Lead);
	Facts.bTookOrder = Hero.HasDiscovered(TookOrder);
	Facts.bHakonFell = Hero.Experience().Awards.Contains(VaultRoughMine::Hakon);
	Facts.bHeardHakon = Hero.HasDiscovered(HeardHakon);
	Facts.bRead = Hero.HasDiscovered(OrderRead);
	Facts.bBurned = Hero.HasDiscovered(OrderBurned);
	Facts.bHasSecond = Hero.FindComponentByClass<UVaultInventory>()->Has(SecondOrder);
	Facts.bGaveSecond = Hero.HasDiscovered(GaveSecond);
	Facts.bSaidNobody = Hero.HasDiscovered(ToldNobody);
	Facts.bComplete = Hero.HasCompleted(VaultMineAdventure::Id);
	return Facts;
}

FString VaultRoughMine::Road(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultRoughFacts::Of(Hero);
	if (Facts.bRead || Facts.bBurned)
		return TEXT("Tell Bryn at the forge.");
	if (Facts.bHeardHakon)
		return TEXT("Give the order to Hakon or to Aud.");
	if (Facts.bHakonFell)
		return TEXT("Hear what Hakon has to say.");
	if (Facts.bTookOrder)
		return TEXT("Get past the fall and hear Hakon.");
	return Facts.bLead ? TEXT("Find who ordered the mine shut.") : TEXT("Ask Bryn what comes next.");
}
FString VaultRoughMine::Pause(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultRoughFacts::Of(Hero);
	if (Facts.bRead)
		return TEXT("Hakon has read the order and the knocking has stopped. Go home and tell Bryn at the "
		            "forge.");
	if (Facts.bBurned)
		return TEXT("Aud has burned the order and the nine still knock. Go home and tell Bryn at the forge.");
	if (Facts.bHeardHakon)
		return TEXT("You hold the sealing order. Hakon and Aud are both waiting for it. Give it to one of "
		            "them, then tell Bryn. You can read it again in your pack.");
	if (Facts.bHakonFell)
		return TEXT(
		    "You hold the sealing order. Hakon has put down his hammer. Hear what he has to say before "
		    "you choose who gets the order.");
	if (Facts.bTookOrder)
		return TEXT("You hold the order that shut the mine, signed by Aud. Go down, find the way round the "
		            "fall and hear Hakon. Then choose who gets the order.");
	if (Facts.bLead)
		return TEXT("The doors of the old mine up the west road will open for you. Go in and find who "
		            "ordered it shut.");
	return TEXT("Ask Bryn at the forge what comes next. The Namesake is home, and the road west of "
	            "Hollowmere is open again.");
}

AVaultRoughStory::AVaultRoughStory()
{
	PrimaryActorTick.bCanEverTick = true;
	Rap = LoadObject<USoundBase>(nullptr, TEXT("/Game/Crab/ShellKnock.ShellKnock"));
	Scrape = LoadObject<USoundBase>(nullptr, TEXT("/Game/Puzzle/Grind.Grind"));
}
void AVaultRoughStory::BeginPlay()
{
	Super::BeginPlay();
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(500, 0, 0);
	Range->Attenuation.FalloffDistance = 4500;
	Living.SetNum(RoughPeople);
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
}
AVaultCharacter* AVaultRoughStory::Hero() const
{
	return Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
}
void AVaultRoughStory::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	auto* Visitor = Hero();
	if (!Visitor)
		return;
	Settle(*Visitor);
	if (const auto Next = FVaultRoughFacts::Of(*Visitor); !(Next == Facts))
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
	const bool bClear = !KneelingHakon->IsHidden() ||
	                    FVector::Dist2D(Visitor->GetActorLocation(), KneelingHakon->GetActorLocation()) > 90;
	Show(*KneelingHakon, Facts.bHakonFell && FightingHakon->IsHidden() && bClear);
	Knock();
}

// Whatever a conversation has just decided.
void AVaultRoughStory::Settle(AVaultCharacter& Visitor)
{
	using namespace VaultRoughMine;
	// His first words tell the player who knocked and why.
	if (Visitor.FindComponentByClass<UVaultDialogue>()->ActiveSpeaker() == KneelingHakon)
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
FVaultPage AVaultRoughStory::Page() const
{
	FVaultPage Ending;
	Ending.Kind = EVaultPage::Ending;
	Ending.Title = TEXT("Adventure complete");
	const bool bRead = Hero() && Hero()->HasDiscovered(VaultRoughMine::OrderRead);
	const bool bRunaKnows = Hero() && Hero()->HasDiscovered(VaultRoughMine::GaveSecond);
	Ending.Body =
	    bRead ? TEXT("In Hollowmere they say Aud's name aloud, and what she did. The nine have laid "
	                 "down their tools. Aud still digs at the fall, with nobody left to dig for.")
	    : bRunaKnows
	        ? TEXT("Aud has stopped digging. Runa knows what her mother did, and that she went back to "
	               "undo it. At the mouth of the mine you can still hear it: two knocks and a long "
	               "scrape.")
	        : TEXT("Aud has stopped digging, and Runa keeps the mother she remembers. At the mouth "
	               "of the mine you can still hear it: two knocks and a long scrape.");
	Ending.Help = {{TEXT("E / Esc"), TEXT("Continue")}};
	return Ending;
}
void AVaultRoughStory::Cancel()
{
	if (auto* Visitor = Hero())
		Visitor->CloseMenu();
}

bool AVaultRoughStory::IsKnocking() const
{
	const auto* Visitor = Hero();
	if (!Visitor || Facts.bRead)
		return false;
	const FVector Place = Visitor->GetActorLocation();
	return IsBelowTheDrift(Place) || (Facts.bBurned && Place.X < VaultWestRoad::MineDoor.X + 450);
}
void AVaultRoughStory::Knock()
{
	const double Time = GetWorld()->GetTimeSeconds();
	if (Time < NextKnock)
		return;
	if (Beat == 0 && !IsKnocking())
	{
		NextKnock = Time + 1;
		return;
	}
	// Two knocks, then a long scrape, then a rest.
	static constexpr double Pauses[] = {.6, .75, 11};
	const FVector Place = Hero()->GetActorLocation();
	const bool bBelow = IsBelowTheDrift(Place);
	const FVector Source =
	    bBelow ? FightingHakon->GetActorLocation() : VaultWestRoad::MineDoor + FVector(-60, 0, 100);
	UGameplayStatics::PlaySoundAtLocation(this, Beat < 2 ? Rap : Scrape, Source, bBelow ? 1.f : .4f,
	                                      Beat < 2 ? .55f : .7f, 0, Range);
	NextKnock = Time + Pauses[Beat];
	Beat = (Beat + 1) % UE_ARRAY_COUNT(Pauses);
}

void AVaultRoughStory::Retell()
{
	RetellBelow();
	RetellHome();
}
void AVaultRoughStory::RetellBelow()
{
	using namespace VaultRoughMine;
	auto& Digger = Aud->Conversation;
	Digger = {};
	Digger.Speaker = TEXT("Aud");
	const FVaultReply AskWho{TEXT("Who are you?"), RoughWho};
	Digger.Lines.Add(RoughWho,
	                 FVaultLine{TEXT("I am Aud. I carved the names of the valley's dead. Does Runa still "
	                                 "keep a fire? I came back to dig these nine out. I haven't "
	                                 "stopped."),
	                            {{TEXT("Ask something else"), RoughGreeting}}});
	if (Facts.bRead)
		Digger.Lines.Add(RoughGreeting,
		                 FVaultLine{TEXT("It's quiet behind the wall. So he has read it, and they "
		                                 "know it was me. There's nobody to dig for now. I don't "
		                                 "know how to stop."),
		                            {}});
	else if (Facts.bBurned)
		Digger.Lines.Add(RoughGreeting, FVaultLine{TEXT("It's done."), {}});
	else if (!Facts.bHeardHakon)
	{
		Digger.Lines.Add(RoughGreeting,
		                 FVaultLine{TEXT("I can't clear this fall. Go round by the drain. The "
		                                 "diggers have made it wide enough to walk. Hear Hakon "
		                                 "before you decide anything about that paper."),
		                            {AskWho, {TEXT("Will you take the order?"), RoughNotYet}}});
		Digger.Lines.Add(RoughNotYet,
		                 FVaultLine{TEXT("No. You haven't heard him. He was behind this wall and I "
		                                 "wasn't."),
		                            {{TEXT("Ask something else"), RoughGreeting}}});
	}
	else
	{
		Digger.Lines.Add(RoughGreeting,
		                 FVaultLine{TEXT("You've heard him, then. I took their knocking for the "
		                                 "dead and I had the doors shut. Give me the order. Not "
		                                 "for my sake. For Runa's."),
		                            {{TEXT("What would you do with it?"), RoughQuestion}, AskWho}});
		Digger.Lines.Add(
		    RoughQuestion,
		    FVaultLine{TEXT("Burn it, and stop digging. The nine were alive when I had the doors shut. If it "
		                    "burns, nobody ever answers to them, and they go on knocking. That wrongs them. "
		                    "But Runa is my daughter, and she keeps the mother she remembers."),
		               {{TEXT("Not yet"), RoughNotYet}, {TEXT("Give Aud the order"), OrderBurned}}});
		Digger.Lines.Add(RoughNotYet, FVaultLine{TEXT("Keep it, then. Hakon wants it too. I'll be here."),
		                                         {{TEXT("Ask something else"), RoughGreeting}}});
		Digger.Lines.Add(
		    OrderBurned,
		    FVaultLine{Facts.bHasSecond
		                   ? TEXT("She holds both orders in her lamp until they are ash. \"The "
		                          "first and the last of it. I've given up on them. Let Runa "
		                          "think well of me.\" She puts down the pick.")
		                   : TEXT("She holds the order in her lamp until it is ash. \"That's the "
		                          "end of it. I've given up on them. Let Runa think well of "
		                          "me.\" She puts down the pick."),
		               {},
		               OrderBurned});
	}

	auto& Foreman = KneelingHakon->Conversation;
	Foreman = {};
	Foreman.Speaker = TEXT("Hakon");
	if (Facts.bRead)
		Foreman.Lines.Add(RoughGreeting, FVaultLine{TEXT("That's answered, then. Leave us the lamps."), {}});
	else if (Facts.bBurned)
		Foreman.Lines.Add(RoughGreeting,
		                  FVaultLine{TEXT("You had the name and you let it burn. Then we'll knock until "
		                                  "somebody says it."),
		                             {}});
	else
	{
		Foreman.Lines.Add(
		    RoughGreeting,
		    FVaultLine{TEXT("He kneels and lays the hammer flat. \"We were alive. The roof came down "
		                    "and we knocked for help. Two knocks and a scrape. Then we heard the "
		                    "doors shut. Who did that to us?\""),
		               {{TEXT("I have the order here."), RoughQuestion}, {TEXT("Who are you?"), RoughWho}}});
		Foreman.Lines.Add(RoughWho,
		                  FVaultLine{TEXT("Hakon, foreman. Nine of us. We lasted six days. We've had our "
		                                  "names, and we don't want a bell. We want to know who shut us in."),
		                             {{TEXT("Ask something else"), RoughGreeting}}});
		Foreman.Lines.Add(
		    RoughQuestion,
		    FVaultLine{
		        TEXT("You hold an order signed by Aud, who carved the names. She is Runa's mother. The nine "
		             "were alive when she had the doors shut. If you let Hakon read it, they can rest, "
		             "and Runa and the whole valley will know."),
		        {{TEXT("Not yet"), RoughNotYet}, {TEXT("Give Hakon the order"), OrderRead}}});
		Foreman.Lines.Add(RoughNotYet,
		                  FVaultLine{TEXT("We can wait. There's a woman digging beyond the fall. Hear "
		                                  "her too, if you like."),
		                             {{TEXT("Ask something else"), RoughGreeting}}});
		Foreman.Lines.Add(
		    OrderRead,
		    FVaultLine{TEXT("\"Aud, who carves the names.\" He reads it twice. \"She took us for the "
		                    "dead. Put down your tools, all of you. It's answered.\" Behind the "
		                    "rock, the knocking stops."),
		               {},
		               OrderRead});
	}
}
void AVaultRoughStory::Say(int32 Person, FVaultLine Line)
{
	auto& Talk = Living[Person]->Conversation;
	Talk.Lines.Add(ByFacts, MoveTemp(Line));
	Talk.OutcomeGreetings.Add(FVaultOutcome{ByFacts, VaultNamesake::Id});
	Talk.bOutcomeOutranksItem = true;
}
void AVaultRoughStory::RetellHome()
{
	using namespace VaultRoughMine;
	for (int32 Person = 0; Person < RoughPeople; ++Person)
		Living[Person]->Conversation = Usual[Person];

	auto& Smith = Living[ToBryn]->Conversation;
	const FName West(TEXT("West"));
	Smith.Lines.Add(West,
	                FVaultLine{TEXT("My iron once came from a mine up the west road. It was shut the same "
	                                "week as the barrow, and nobody has said why. People hear knocking "
	                                "up there. The lock was made here, so I have the key. The doors will "
	                                "open for you."),
	                           {},
	                           VaultMineAdventure::Lead});
	if (Facts.bComplete)
		Say(ToBryn,
		    FVaultLine{Facts.bRead ? TEXT("I say her name when people ask. There'll be iron out of that "
		                                  "mine again, and I'll tell whoever buys it who dug there first.")
		                           : TEXT("I walked up and listened at the doors. I'll buy no iron from "
		                                  "a mine that knocks."),
		               {}});
	else if (Facts.bRead)
	{
		Say(ToBryn, FVaultLine{TEXT("You've been to the bottom of it. Who shut the doors?"),
		                       {{TEXT("Aud did. The nine were alive."), ToldAud}}});
		Smith.Lines.Add(ToldAud, FVaultLine{TEXT("Aud. I made the hinges for her house. And they were alive, "
		                                         "all nine, and we walked past and said nothing. Well. We'll "
		                                         "say it now."),
		                                    {},
		                                    ToldAud});
	}
	else if (Facts.bBurned)
	{
		Say(ToBryn,
		    FVaultLine{TEXT("You've been to the bottom of it. Who shut the doors?"),
		               {{TEXT("Nobody signed it."), ToldNobody}, {TEXT("I burned it."), ToldBurned}}});
		Smith.Lines.Add(ToldNobody, FVaultLine{TEXT("Nobody signed it. Then I'll take your word. And they "
		                                            "still knock? Then nobody will work that mine, and I "
		                                            "won't ask them to."),
		                                       {},
		                                       ToldNobody});
		Smith.Lines.Add(ToldBurned, FVaultLine{TEXT("You burned it. Then you had a reason, and I won't ask "
		                                            "for it. But I hear they still knock. Nobody will work "
		                                            "that mine."),
		                                       {},
		                                       ToldBurned});
	}
	else if (Facts.bTookOrder)
		Say(ToBryn,
		    FVaultLine{TEXT("You've been down there. Who shut the doors? No, finish it first, then tell "
		                    "me. My forge is yours."),
		               {}});
	else if (Facts.bLead)
		Say(ToBryn,
		    FVaultLine{TEXT("The mine's up the west road, and the doors will open for you. Find out who "
		                    "had it shut, and what's knocking."),
		               {}});

	if (Facts.bComplete)
		Say(ToHalvar,
		    FVaultLine{Facts.bRead ? TEXT("I knew more than I told you. My father was one of the three who "
		                                  "barred the mine. He never said whose order it was. I should have "
		                                  "said that much.")
		               : Facts.bSaidNobody ? TEXT("Nobody signed it. Well. If that's what you found.")
		                                   : TEXT("You burned it, Bryn says. Well. My father helped bar "
		                                          "those doors. He'd have thanked you."),
		               {}});

	if (Facts.IsCarryingOrder())
	{
		Say(ToRuna,
		    FVaultLine{TEXT("That paper's from the mine. It's sealed, so don't tell me yet. Finish what "
		                    "you have to do down there. Then come and tell me all of it."),
		               {}});
		return;
	}
	if (!Facts.bRead && !Facts.bBurned)
		return;
	const FVaultReply Offer{TEXT("Give her the second order"), GaveSecond},
	    Keep{TEXT("Not yet"), RoughNotYet};
	auto& Daughter = Living[ToRuna]->Conversation;
	if (Facts.bGaveSecond)
		Say(ToRuna,
		    FVaultLine{Facts.bRead ? TEXT("I keep her second order by the fire. She shut the doors, and "
		                                  "she died trying to open them. I can hold both.")
		                           : TEXT("I have only the half you left me. She shut them in, and she "
		                                  "went back for them. I'd have liked to read the other half "
		                                  "myself."),
		               {}});
	else if (Facts.bRead)
		Say(ToRuna,
		    FVaultLine{TEXT("You read it out to them. My mother had those doors shut on people who were "
		                    "alive, and she never told me. Did she know about Ivar? That he was one of "
		                    "the twelve?"),
		               Facts.bHasSecond
		                   ? TArray<FVaultReply>{{TEXT("There was a second order."), RoughQuestion}}
		                   : TArray<FVaultReply>{}});
	else
		Say(ToRuna, FVaultLine{TEXT("So that's where she lies. I always thought it was the snow. I'm glad to "
		                            "know. She was digging, you say. What was she digging for?"),
		                       Facts.bHasSecond
		                           ? TArray<FVaultReply>{{TEXT("There was a second order."), RoughQuestion}}
		                           : TArray<FVaultReply>{}});
	if (!Facts.bHasSecond)
		return;
	Daughter.Lines.Add(RoughQuestion,
	                   FVaultLine{Facts.bRead
	                                  ? TEXT("A second one? In her hand? Will you let me have it?")
	                                  : TEXT("You hold a second order, to open the doors. If you give it to "
	                                         "Runa, she will know that her mother shut them."),
	                              {Keep, Offer}});
	Daughter.Lines.Add(RoughNotYet, FVaultLine{TEXT("I'll be here, by the fire."), {}});
	Daughter.Lines.Add(
	    GaveSecond,
	    FVaultLine{Facts.bRead
	                   ? TEXT("\"Open the doors.\" So she found out, and she went back to do it "
	                          "herself. That's where she went in the snow. I want to keep this.")
	                   : TEXT("\"Open the doors.\" Then the first order was hers too. She shut them in, "
	                          "she found out they were alive, and she went back for them. And you "
	                          "burned the half you didn't like."),
	               {},
	               GaveSecond});
}
