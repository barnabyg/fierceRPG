#include "VaultSpeaker.h"
#include "VaultMetaHuman.h"
#include "Presentation/Edda.h"
#include "Presentation/Mara.h"
#include "Presentation/Runa.h"
#include "Presentation/Tor.h"
#include "VaultCharacter.h"
#include "VaultBelfry.h"
#include "VaultNamesake.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"

namespace
{
const FName Greeting(TEXT("Greeting"));
// What each of them says once the Namesake is home.
const FName HomeLine(TEXT("Home"));
} // namespace

AVaultSpeaker::AVaultSpeaker()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Feet")));
	auto* Body = CreateDefaultSubobject<UBoxComponent>(TEXT("Body"));
	Body->SetupAttachment(RootComponent);
	Body->SetRelativeLocation({0, 0, 63});
	Body->SetBoxExtent({26, 29, 63});
	Body->SetCollisionProfileName(TEXT("BlockAll"));
	auto* Legs = CreateDefaultSubobject<UBoxComponent>(TEXT("Legs"));
	Legs->SetupAttachment(RootComponent);
	Legs->SetRelativeLocation({39, 0, 24});
	Legs->SetBoxExtent({24, 26, 24});
	Legs->SetCollisionProfileName(TEXT("BlockAll"));
	Legs->CanCharacterStepUpOn = ECB_No;
}

AVaultRuna::AVaultRuna()
{
	auto Pose = Standing();
	Pose.Rest = {-14, 5, 0};
	Pose.HeadBias = {-2, 0, -3};
	Pose.Lens.X = 112;
	Pose.ReplyYaw = 4;
	if (!Assemble(TEXT("Runa"), Pose))
		Dress(TEXT("Runa"), VaultPresentation::ForRuna());
	Conversation.Speaker = TEXT("Runa");
	Conversation.Lines.Add(
	    Greeting,
	    FVaultLine{
	        TEXT("Mind the blood on the floor. It's mine. I came down here to fetch the Namesake, a relic my "
	             "mother made, but the way is shut and I can't turn those heavy stones with only one good "
	             "arm. Bryn promised to send me help. Will you find the Namesake for me and bring it home?"),
	        {{TEXT("How do I open the passage?"), TEXT("Mural")},
	         {TEXT("Why risk coming here?"), TEXT("Relic")}}});
	Conversation.Lines.Add(
	    TEXT("Mural"),
	    FVaultLine{TEXT("Go through the gate and you'll see a mural on the wall, with three stones in front "
	                    "of it that turn. Each stone has to show one of the marks from the mural, in the "
	                    "same order as you see them on the wall."),
	               {{TEXT("Ask something else"), Greeting}}});
	Conversation.Lines.Add(
	    TEXT("Relic"),
	    FVaultLine{TEXT("My mother carved the names of everyone the valley has lost on the Namesake, so that "
	                    "they wouldn't be forgotten. My brother Ivar should be there too. He died on the "
	                    "last ferry, and I'd like you to look for his stone on the Bridge of Names. A clerk "
	                    "called Mara kept the boarding tally for that ferry. Her counter is in the "
	                    "Tollhouse, on the left as you enter the Bell Cistern."),
	               {{TEXT("Ask something else"), Greeting}},
	               NAME_None,
	               VaultBelfry::Tally,
	               TEXT("My mother carved the names of everyone the valley has lost on the Namesake, so that "
	                    "they wouldn't be forgotten. My brother Ivar should be there too. He died on the "
	                    "last ferry. Mara's tally has no names on it, so she could only count him. Please "
	                    "look for his stone on the Bridge of Names.")});
	const FName Relic(TEXT("Namesake"));
	const FName Names(TEXT("Names"));
	Conversation.CarriedItemGreeting = Relic;
	Conversation.Lines.Add(Relic,
	                       FVaultLine{TEXT("You found it! I'd know my mother's hand anywhere, and those are "
	                                       "her letters around the rim. Please take it up to the well in the "
	                                       "village, where the families can come and read the names."),
	                                  {{TEXT("Whose names are these?"), Names}}});
	Conversation.Lines.Add(
	    Names,
	    FVaultLine{TEXT("They're the names of everyone the valley has lost, but my brother Ivar isn't among "
	                    "them. He died on the last ferry, and nobody ever tolled the bell for him. If you "
	                    "want to know more, a clerk called Mara kept the boarding tally for that ferry. Her "
	                    "counter is in the Tollhouse, on the left as you enter the Bell Cistern."),
	               {{TEXT("Back to the relic"), Relic}},
	               NAME_None,
	               VaultBelfry::Tally,
	               TEXT("They're the names of everyone the valley has lost, but my brother Ivar isn't among "
	                    "them. He died on the last ferry, and nobody ever tolled the bell for him. Mara's "
	                    "tally has no names on it, so she could only count him.")});
	// This holds whether or not the relic is already in the pack.
	Conversation.OutcomeGreetings = {FVaultOutcome{VaultBelfry::Rite},
	                                 FVaultOutcome{HomeLine, VaultNamesake::Id}};
	Conversation.bOutcomeOutranksItem = true;
	Conversation.Lines.Add(
	    VaultBelfry::Rite,
	    FVaultLine{TEXT("I heard the bell from here, and I counted thirteen strokes. My mother made the "
	                    "Namesake so that it takes the name of everyone that bell is tolled for, which means "
	                    "my brother should be on it now. Look for Ivar on the rim, and then bring it to the "
	                    "well. I'll meet you there."),
	               {}});
	Conversation.Lines.Add(
	    HomeLine,
	    FVaultLine{
	        TEXT("Thank you for bringing it home. I went up to the well and read every name on the rim, but "
	             "my brother Ivar isn't there. He died on the last ferry, down here in the barrow, and this "
	             "fire is as near as I can sit to him."),
	        {},
	        NAME_None,
	        VaultBelfry::Rite,
	        TEXT("I read Ivar's name aloud at the well, where everyone could hear it, and then I came back "
	             "down here to tell him it was done. I think I'll sit by the fire with him for a while.")});
	Record(Greeting, TEXT("RunaGreeting"));
	Record(TEXT("Mural"), TEXT("RunaMural"));
	Record(TEXT("Relic"), TEXT("RunaRelic"), TEXT("RunaRelicKnown"));
	Record(Relic, TEXT("RunaNamesake"));
	Record(Names, TEXT("RunaNames"), TEXT("RunaNamesKnown"));
	Record(VaultBelfry::Rite, TEXT("RunaRite"));
	Record(HomeLine, TEXT("RunaHome"), TEXT("RunaHomeKnown"));
}

AVaultMara::AVaultMara()
{
	auto Pose = Standing();
	// Look down at the tally board.
	Pose.Rest = {-18, 5, 0};
	Pose.Phase = 2.25f;
	Pose.Tempo = 1.18f;
	Pose.BlinkRate = 1.17f;
	Pose.ReplyYaw = -6;
	Pose.Lens.X = 112;
	if (!Assemble(TEXT("Mara"), Pose))
		Dress(TEXT("Mara"), VaultPresentation::ForMara());
	Conversation.Speaker = TEXT("Mara");
	Conversation.RevisitAfter = VaultBelfry::Tally;
	Conversation.OutcomeGreetings = {FVaultOutcome{HomeLine, VaultNamesake::Id},
	                                 FVaultOutcome{VaultBelfry::Rite}};
	Conversation.Lines.Add(
	    Greeting,
	    FVaultLine{
	        TEXT("I was the clerk for the ferry. When they sealed the barrow I was shut in with everyone "
	             "else, and I died here at this counter, still counting. Look at my boarding tally if you "
	             "want to know about the last crossing. I cut one notch in it for each passenger."),
	        {{TEXT("Where are their names?"), TEXT("Leads")}}});
	Conversation.Lines.Add(
	    TEXT("Revisit"),
	    FVaultLine{TEXT("So you counted the twelve fares on my tally. That count was all I had with me when "
	                    "I died, because I didn't cut any names into the wood. They were written down, "
	                    "though, and I can tell you where to look for them."),
	               {{TEXT("Where are their names?"), TEXT("Leads")}}});
	Conversation.Lines.Add(
	    TEXT("Leads"),
	    FVaultLine{TEXT("Their names were on the passenger roll, and that went down with the ferry. You'll "
	                    "find the wreck beyond the Flooded Lock. The burial tablets were kept in the "
	                    "Registry, so go there as well if you want to know why their stone was left blank."),
	               {{TEXT("Back to the tally"), Greeting}}});

	Conversation.Lines.Add(
	    VaultBelfry::Rite,
	    FVaultLine{TEXT("I heard you read out all twelve of them. Ivar had no mark of his own to sign with, "
	                    "so he drew a little boat instead. I remember his hand now. If you pull this rope "
	                    "and listen, you'll hear it answer from the far wall."),
	               {}});
	Conversation.Lines.Add(
	    HomeLine,
	    FVaultLine{
	        TEXT("I was the clerk for the ferry, and I died here at this counter, still counting. I'm told "
	             "the Namesake has gone home, and I'm glad, because that's where it belongs. The twelve from "
	             "the last ferry still have the notches I cut for them, and I'll look after those."),
	        {}});
	Record(Greeting, TEXT("MaraGreeting"));
	Record(TEXT("Revisit"), TEXT("MaraTally"));
	Record(TEXT("Leads"), TEXT("MaraLeads"));
	Record(VaultBelfry::Rite, TEXT("MaraRite"));
	Record(HomeLine, TEXT("MaraHome"));
}

AVaultEdda::AVaultEdda()
{
	auto Pose = Standing();
	Pose.Rest = {-14, -8, 0};
	Pose.Phase = 3.9f;
	Pose.Tempo = .69f;
	Pose.BlinkRate = .73f;
	Pose.Lens.X = 112;
	if (!Assemble(TEXT("Edda"), Pose))
		Dress(TEXT("Edda"), VaultPresentation::ForEdda());
	Conversation.Speaker = TEXT("Edda");
	Conversation.RevisitAfter = TEXT("Edda.Rite");
	Conversation.OutcomeGreetings = {FVaultOutcome{HomeLine, VaultNamesake::Id},
	                                 FVaultOutcome{VaultBelfry::Rite}};
	Conversation.Lines = {
	    {TEXT("Greeting"),
	     {TEXT("I am Edda, the bell tender. I had my hand on the rope when they closed the "
	           "barrow doors, and I died waiting for someone to bring me the names of the dead. I never "
	           "tolled the bell for them, but you still could. Shall I teach you the burial rite?"),
	      {{TEXT("Teach me the burial rite."), TEXT("Instructions")}}}},
	    {TEXT("Revisit"),
	     {TEXT("You know the rite already. Would you like to go over it once more before you take the roll "
	           "to the Belfry?"),
	      {{TEXT("Repeat the burial rite."), TEXT("Instructions")}}}},
	    {VaultBelfry::Rite,
	     {TEXT("I heard the last stroke from here. You gave the passengers their twelve, and one more for "
	           "the crossing, just as it should have been done at the time. I can let go of the rope now."),
	      {}}},
	    {TEXT("Instructions"),
	     {TEXT("Take the passenger roll to the Mourning Belfry and read each name aloud, and then toll the "
	           "bell. Give it one stroke for each of the twelve passengers. Then give it one more for the "
	           "crossing itself, and for Tor, who steered the ferry."),
	      {},
	      TEXT("Edda.Rite")}}};
	Conversation.Lines.Add(
	    HomeLine,
	    FVaultLine{TEXT("I am Edda, and I looked after the bell until I died with my hand on this rope. The "
	                    "Namesake rests at the well in the village now, and that's too far away for it to "
	                    "hear this bell. I'll stay here and keep hold of the rope all the same."),
	               {}});
	Record(Greeting, TEXT("EddaGreeting"));
	Record(TEXT("Instructions"), TEXT("EddaInstructions"));
	Record(TEXT("Revisit"), TEXT("EddaRevisit"));
	Record(VaultBelfry::Rite, TEXT("EddaRite"));
	Record(HomeLine, TEXT("EddaHome"));
}

AVaultTor::AVaultTor()
{
	auto Pose = Standing();
	Pose.Rest = {-10, 14, 0};
	Pose.Phase = 2.6f;
	Pose.Tempo = .86f;
	Pose.BlinkRate = .83f;
	Pose.Lens.X = 124;
	if (!Assemble(TEXT("Tor"), Pose))
		Dress(TEXT("Tor"), VaultPresentation::ForTor());
	Conversation = {TEXT("Tor"),
	                {{TEXT("Greeting"),
	                  {TEXT("I'm Tor, and I steered the ferry. I drowned when it went down, and these days "
	                        "even the crab leaves me alone. Nobody ever tolled the bell for our last "
	                        "crossing. The passengers' names aren't lost, though. One of them, Ivar, wrapped "
	                        "the roll in oilskin and tied it up before he went over the side."),
	                   {{TEXT("Where did the roll come to rest?"), TEXT("Bow")}}}},
	                 {TEXT("Bow"),
	                  {TEXT("Walk along the ribs of the wreck until you reach the seat in the bow, the one "
	                        "with a bronze nail in it. The roll caught on that nail. When you have it, go on "
	                        "past the bow to the freight hatch, which will take you back to Mara."),
	                   {{TEXT("Ask about the crossing"), TEXT("Greeting")}}}},
	                 {VaultBelfry::Rite,
	                  {TEXT("I counted thirteen strokes. Twelve of them were for my passengers, and the last "
	                        "was mine. It's taken us a long time, but we've made the crossing now."),
	                   {}}}}};
	Conversation.OutcomeGreetings = {FVaultOutcome{HomeLine, VaultNamesake::Id},
	                                 FVaultOutcome{VaultBelfry::Rite}};
	Conversation.Lines.Add(
	    HomeLine,
	    FVaultLine{TEXT("I'm Tor, and I steered the ferry. I drowned when it went down, and these days even "
	                    "the crab leaves me alone. No bell will be tolled for our last crossing now, but the "
	                    "water is still, and I have my boat. That's enough for me."),
	               {}});
	Record(Greeting, TEXT("TorGreeting"));
	Record(TEXT("Bow"), TEXT("TorBow"));
	Record(VaultBelfry::Rite, TEXT("TorRite"));
	Record(HomeLine, TEXT("TorHome"));
}

FVaultOffer AVaultSpeaker::Offer() const
{
	if (Conversation.Speaker.IsEmpty() || !Conversation.Lines.Contains(Greeting))
		return {};
	return {TEXT("Talk to ") + Conversation.Speaker, true};
}
void AVaultSpeaker::Use(APawn& User)
{
	if (auto* Dialogue = User.FindComponentByClass<UVaultDialogue>())
		Dialogue->BeginConversation(*this);
}
AVaultSpeaker* UVaultDialogue::ActiveSpeaker() const
{
	const auto* Hero = Cast<AVaultCharacter>(GetOwner());
	return Hero && Hero->IsMenuOpen(*this) ? Participant.Get() : nullptr;
}
void UVaultDialogue::BeginConversation(AVaultSpeaker& Speaker)
{
	const auto& Script = Speaker.Conversation;
	auto* Hero = Cast<AVaultCharacter>(GetOwner());
	if (!Hero || !Script.Lines.Contains(Greeting) || !Hero->OpenMenu(*this))
		return;
	Participant = &Speaker;
	ReplyTime = -1;
	Conversation = Script;
	GreetingsHeard.Reset();
	Opening = Hero->HasDiscovered(Script.RevisitAfter) && Script.Lines.Contains(TEXT("Revisit"))
	              ? FName(TEXT("Revisit"))
	              : Greeting;
	bool bOutcome = false;
	for (const auto& Outcome : Script.OutcomeGreetings)
		if ((Outcome.Completed.IsNone() ? Hero->HasDiscovered(Outcome.Line)
		                                : Hero->HasCompleted(Outcome.Completed)) &&
		    Script.Lines.Contains(Outcome.Line))
		{
			Opening = Outcome.Line;
			bOutcome = true;
		}
	const FName Item = Script.CarriedItemGreeting;
	if (!(bOutcome && Script.bOutcomeOutranksItem) && !Item.IsNone() && Script.Lines.Contains(Item) &&
	    Hero->FindComponentByClass<UVaultInventory>()->Has(Item))
		Opening = Item;
	BeginLine(Opening);
}
const FVaultLine& UVaultDialogue::Line() const
{
	return Conversation.Lines.FindChecked(Current);
}
void UVaultDialogue::BeginLine(FName Name)
{
	Current = Name;
	Selected = 0;
	++Begun;
	bHeard = false;
	if (Name == Opening || Name == Greeting)
		GreetingsHeard.Add(Name, &bHeard);
	const auto* Hero = CastChecked<AVaultCharacter>(GetOwner());
	const FName Told = Line().Discovery;
	bKnown = !Line().KnownText.IsEmpty() && Hero->HasDiscovered(Line().KnownAfter) &&
	         (Told.IsNone() || Hero->HasDiscovered(Told));
}
const FVaultSpeech& UVaultDialogue::Speech() const
{
	static const FVaultSpeech Silence;
	if (bHeard)
		return Silence;
	return bKnown ? Line().KnownSpeech : Line().Speech;
}
FVaultPage UVaultDialogue::Page() const
{
	FVaultPage Result;
	Result.Title = Conversation.Speaker;
	Result.Body = bKnown ? Line().KnownText : Line().Text;
	for (const auto& Reply : Line().Replies)
		Result.Rows.Add(Reply.Label);
	Result.Rows.Add(TEXT("Leave"));
	Result.Selected = Selected;
	Result.bNumbered = true;
	Result.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	               {TEXT("E / Enter"), TEXT("Reply")},
	               {TEXT("Esc"), TEXT("Leave")}};
	return Result;
}
void UVaultDialogue::Select(int32 Delta)
{
	Selected = FMath::Clamp(Selected + Delta, 0, Conversation.Lines.FindChecked(Current).Replies.Num());
}
void UVaultDialogue::Confirm()
{
	const auto& Replies = Conversation.Lines.FindChecked(Current).Replies;
	if (!Replies.IsValidIndex(Selected) || !Conversation.Lines.Contains(Replies[Selected].Next))
	{
		Cancel();
		return;
	}
	BeginLine(Replies[Selected].Next);
	ReplyTime = GetWorld()->GetTimeSeconds();
	CastChecked<AVaultCharacter>(GetOwner())->Discover(Line().Discovery);
}
void UVaultDialogue::Cancel()
{
	CastChecked<AVaultCharacter>(GetOwner())->CloseMenu();
}
