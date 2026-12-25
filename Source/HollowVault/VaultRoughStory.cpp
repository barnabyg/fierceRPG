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
		return IsBelowTheDrift(Hero.GetActorLocation()) ? TEXT("Ride the cage up and tell Bryn at the forge.")
		                                                : TEXT("Tell Bryn at the forge.");
	if (Facts.bHeardHakon)
		return TEXT("Give the order to Hakon or to Aud.");
	if (Facts.bHakonFell)
		return TEXT("Talk to Hakon, the foreman.");
	if (Facts.bTookOrder)
		return TEXT("Find out who is knocking, deep in the mine.");
	return Facts.bLead ? TEXT("Find out who had the mine shut.") : TEXT("Ask Bryn what comes next.");
}
FString VaultRoughMine::Pause(const AVaultCharacter& Hero)
{
	const auto Facts = FVaultRoughFacts::Of(Hero);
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
	                 FVaultLine{TEXT("My name is Aud. I carved the names of the valley's dead, and Runa is "
	                                 "my daughter. Does she still keep a fire lit? I came down here to dig "
	                                 "these miners out, and I have never been able to stop."),
	                            {{TEXT("Ask something else"), RoughGreeting}}});
	if (Facts.bRead)
		Digger.Lines.Add(
		    RoughGreeting,
		    FVaultLine{
		        TEXT("It has gone quiet behind the rocks, so Hakon must have read the order. Now they all "
		             "know that it was me. There is nobody left for me to dig for, but I don't know how to "
		             "stop. Take the cage up and go home. You've done what you came to do."),
		        {}});
	else if (Facts.bBurned)
		Digger.Lines.Add(RoughGreeting, FVaultLine{TEXT("It's done."), {}});
	else if (!Facts.bHeardHakon)
	{
		Digger.Lines.Add(
		    RoughGreeting,
		    FVaultLine{TEXT("I've been trying to clear this rock fall ever since it came down, and I can't "
		                    "get through. There is a drain beside it that the animals have dug wide enough "
		                    "to walk along. Hakon, the foreman, is on the other side. Listen to what he has "
		                    "to say before you decide what to do with that paper you're carrying."),
		               {AskWho, {TEXT("Will you take the order?"), RoughNotYet}}});
		Digger.Lines.Add(RoughNotYet,
		                 FVaultLine{TEXT("No, not yet. Hakon was trapped behind these rocks and I wasn't, so "
		                                 "you should hear what happened from him first."),
		                            {{TEXT("Ask something else"), RoughGreeting}}});
	}
	else
	{
		Digger.Lines.Add(
		    RoughGreeting,
		    FVaultLine{TEXT("So you've talked to Hakon, and you know what I did. When they told me about the "
		                    "knocking I thought it was the dead, and I had the doors shut. Please give me "
		                    "the order. I'm not asking for my own sake. I'm asking for my daughter, Runa."),
		               {{TEXT("What would you do with it?"), RoughQuestion}, AskWho}});
		Digger.Lines.Add(
		    RoughQuestion,
		    FVaultLine{TEXT("I would burn it, and then I would stop digging. Runa could go on remembering me "
		                    "as she does now. But it would be a wrong done to the miners. They were alive "
		                    "when I had the doors shut, and if the order is gone, nobody will ever answer to "
		                    "them for it. They will go on knocking."),
		               {{TEXT("Not yet"), RoughNotYet}, {TEXT("Give Aud the order"), OrderBurned}}});
		Digger.Lines.Add(RoughNotYet,
		                 FVaultLine{TEXT("Keep it for now, then. Hakon wants it as well, so talk to him "
		                                 "again if you need to. I'll be here when you have decided."),
		                            {{TEXT("Ask something else"), RoughGreeting}}});
		Digger.Lines.Add(
		    OrderBurned,
		    FVaultLine{Facts.bHasSecond
		                   ? TEXT("Aud holds both orders in the flame of her lamp until only ash is left. "
		                          "\"That is the first and the last of it. I've given up on the miners, and "
		                          "I know what that means for them. Let Runa think well of me.\" She puts "
		                          "down her pick. The cage by the shaft will take you back up.")
		                   : TEXT("Aud holds the order in the flame of her lamp until only ash is left. "
		                          "\"Then it's finished. I've given up on the miners, and I know what that "
		                          "means for them. Let Runa think well of me.\" She puts down her pick. The "
		                          "cage by the shaft will take you back up."),
		               {},
		               OrderBurned});
	}

	auto& Foreman = KneelingHakon->Conversation;
	Foreman = {};
	Foreman.Speaker = TEXT("Hakon");
	if (Facts.bRead)
		Foreman.Lines.Add(
		    RoughGreeting,
		    FVaultLine{TEXT("You brought us our answer, and the others can rest now. There is nothing more "
		                    "for you to do down here. Take the cage up and go home, but leave us the lamps."),
		               {}});
	else if (Facts.bBurned)
		Foreman.Lines.Add(RoughGreeting,
		                  FVaultLine{TEXT("You knew who shut us in, and you let the proof burn. Then we'll "
		                                  "go on knocking until somebody tells us the truth."),
		                             {}});
	else
	{
		Foreman.Lines.Add(
		    RoughGreeting,
		    FVaultLine{
		        TEXT(
		            "Hakon kneels and lays down his hammer. \"We were alive in here. When the roof came down "
		            "we knocked for help, two knocks and a long scrape, the way any miner would. Nobody came "
		            "to dig us out. Instead we heard them shut the doors. Who did that to us?\""),
		        {{TEXT("I have the order here."), RoughQuestion}, {TEXT("Who are you?"), RoughWho}}});
		Foreman.Lines.Add(
		    RoughWho,
		    FVaultLine{TEXT("I'm Hakon, and I was the foreman here. There were nine of us, and we lived for "
		                    "six days behind the rock fall. The village carved our names long ago, so we "
		                    "aren't asking for a bell or a prayer. We only want to know who shut us in."),
		               {{TEXT("Ask something else"), RoughGreeting}}});
		Foreman.Lines.Add(
		    RoughQuestion,
		    FVaultLine{TEXT("You are holding the order that Aud signed. She carved the names of the dead, "
		                    "and she is Runa's mother. The miners were still alive when she had the doors "
		                    "shut. If you let Hakon read it, the miners can rest, but Runa and the whole "
		                    "valley will learn what Aud did."),
		               {{TEXT("Not yet"), RoughNotYet}, {TEXT("Give Hakon the order"), OrderRead}}});
		Foreman.Lines.Add(
		    RoughNotYet,
		    FVaultLine{
		        TEXT("We've waited this long, so we can wait a little longer. There is a woman digging on "
		             "the other side of the rock fall. You could talk to her as well before you decide."),
		        {{TEXT("Ask something else"), RoughGreeting}}});
		Foreman.Lines.Add(
		    OrderRead, FVaultLine{TEXT("Hakon reads the order twice. \"It was Aud, the woman who carves the "
		                               "names. She thought we were already dead. You can put down your tools "
		                               "now, all of you. We have our answer.\" Behind the rocks, the "
		                               "knocking stops. The cage by the shaft will take you back up."),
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
	Smith.Lines.Add(
	    West,
	    FVaultLine{
	        TEXT("My iron used to come from a mine at the top of the west road. It was shut in the same week "
	             "as the barrow, and nobody has ever told me why. Now people say that they can hear knocking "
	             "behind the doors. The lock was made at this forge, so I still have a key, and I'll unlock "
	             "it for you. I'd like to know who had it shut, and what is making that noise."),
	        {},
	        VaultMineAdventure::Lead});
	if (Facts.bComplete)
		Say(ToBryn,
		    FVaultLine{
		        Facts.bRead
		            ? TEXT("When people ask about the mine, I tell them what Aud did and why she did it. We "
		                   "can bring iron out of that mine again, and I'll make sure that everyone who buys "
		                   "it knows about the nine who died there.")
		            : TEXT("I walked up to the mine and listened at the doors, and I heard the knocking for "
		                   "myself. I'll buy no iron from a place where people are still calling for help."),
		        {}});
	else if (Facts.bRead)
	{
		Say(ToBryn, FVaultLine{TEXT("You've been right to the bottom of the mine, and the knocking has "
		                            "stopped. Who had the doors shut?"),
		                       {{TEXT("It was Aud. The miners were alive."), ToldAud}}});
		Smith.Lines.Add(
		    ToldAud,
		    FVaultLine{TEXT("Aud? I made the hinges for her house. So there were nine people alive in there, "
		                    "calling for help, and the rest of us walked past those doors and never asked. "
		                    "We can't undo that, but from now on we can at least tell the truth about it."),
		               {},
		               ToldAud});
	}
	else if (Facts.bBurned)
	{
		Say(ToBryn, FVaultLine{TEXT("You've been right to the bottom of the mine, but the knocking hasn't "
		                            "stopped. Who had the doors shut?"),
		                       {{TEXT("Nobody had signed the order."), ToldNobody},
		                        {TEXT("I burned the order."), ToldBurned}}});
		Smith.Lines.Add(
		    ToldNobody,
		    FVaultLine{
		        TEXT("Then I suppose we'll never know, and I'll take your word for it. But if there is still "
		             "knocking down there, nobody will want to work in that mine, and I won't ask them to."),
		        {},
		        ToldNobody});
		Smith.Lines.Add(
		    ToldBurned,
		    FVaultLine{
		        TEXT("You burned it? Then you must have had a good reason, and I won't ask you what it was. "
		             "But the knocking hasn't stopped, and nobody will work in that mine while it goes on."),
		        {},
		        ToldBurned});
	}
	else if (Facts.bTookOrder)
		Say(ToBryn,
		    FVaultLine{
		        TEXT("You've been inside the mine, then. Finish what you have to do down there first, and "
		             "when you know the whole story, come back and tell me who had the doors shut."),
		        {}});
	else if (Facts.bLead)
		Say(ToBryn,
		    FVaultLine{TEXT("The mine is at the top of the west road, and I've unlocked the doors for you. "
		                    "Find out who had it shut, and what people are hearing in there."),
		               {}});

	if (Facts.bComplete)
		Say(ToHalvar,
		    FVaultLine{
		        Facts.bRead ? TEXT("I knew more about that mine than I told you, and I'm sorry. My father "
		                           "was one of the three who barred the doors. He never told me who gave the "
		                           "order, but I should have told you about him.")
		        : Facts.bSaidNobody
		            ? TEXT("Bryn tells me that nobody had signed the order. Well, if that's what you found, "
		                   "I won't argue with it.")
		            : TEXT("Bryn says that you burned the order. My father helped to bar those doors, and he "
		                   "could never bring himself to talk about it. I think he would have thanked you."),
		        {}});

	if (Facts.IsCarryingOrder())
	{
		Say(ToRuna, FVaultLine{TEXT("That paper came from the mine, didn't it? It has a seal on it, so don't "
		                            "tell me what it says yet. Finish what you have to do down there, and "
		                            "then come back and tell me all of it."),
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
		    FVaultLine{Facts.bRead ? TEXT("I keep my mother's second order here by the fire. She had those "
		                                  "doors shut, and then she died trying to open them again. Both of "
		                                  "those things are true, and I'm learning to live with them.")
		                           : TEXT("I know now that my mother had those miners shut in, and that she "
		                                  "went back to save them. I only wish that I could have read the "
		                                  "first order for myself before it was burned."),
		               {}});
	else if (Facts.bRead)
		Say(ToRuna, FVaultLine{TEXT("You let the miners read my mother's order. She had those doors shut on "
		                            "people who were still alive, and she never told me. Did she know that "
		                            "my brother Ivar was one of the twelve who drowned?"),
		                       Facts.bHasSecond
		                           ? TArray<FVaultReply>{{TEXT("She wrote a second order."), RoughQuestion}}
		                           : TArray<FVaultReply>{}});
	else
		Say(ToRuna, FVaultLine{TEXT("So that is where my mother died. I always believed that she was lost in "
		                            "the snow, and I'm glad to know the truth at last. You say that she was "
		                            "digging down there. What was she digging for?"),
		                       Facts.bHasSecond
		                           ? TArray<FVaultReply>{{TEXT("She wrote a second order."), RoughQuestion}}
		                           : TArray<FVaultReply>{}});
	if (!Facts.bHasSecond)
		return;
	Daughter.Lines.Add(
	    RoughQuestion,
	    FVaultLine{Facts.bRead
	                   ? TEXT("She wrote another one? In her own hand? Please, may I have it?")
	                   : TEXT("You are holding Aud's second order, which says to open the doors. If you give "
	                          "it to Runa, she will realise that it was her mother who had them shut."),
	               {Keep, Offer}});
	Daughter.Lines.Add(RoughNotYet,
	                   FVaultLine{TEXT("All right. I'll be here by the fire if you change your mind."), {}});
	Daughter.Lines.Add(
	    GaveSecond,
	    FVaultLine{
	        Facts.bRead
	            ? TEXT("\"Open the doors of the mine.\" So she found out that she was wrong, and she went "
	                   "back to let them out herself. That's where she was going when she went out into the "
	                   "snow. Thank you. I want to keep this.")
	            : TEXT("\"Open the doors of the mine.\" Then the first order was hers too. She had them shut "
	                   "in, and when she found out that they were alive she went back for them. You should "
	                   "have let me read both, instead of burning the one that you thought would hurt me."),
	        {},
	        GaveSecond});
}
