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
	    Greeting, FVaultLine{TEXT("Mind the blood. I came for my mother's relic, the Namesake, but I "
	                              "can't turn those stones with one good arm. Bryn promised "
	                              "me help. Will you find it and bring it home?"),
	                         {{TEXT("How do I open the passage?"), TEXT("Mural")},
	                          {TEXT("Why risk coming here?"), TEXT("Relic")}}});
	Conversation.Lines.Add(TEXT("Mural"),
	                       FVaultLine{TEXT("Look for the mural beyond the gate. Match the three turning "
	                                       "stones to its marks, in the order you see them."),
	                                  {{TEXT("Ask something else"), Greeting}}});
	Conversation.Lines.Add(
	    TEXT("Relic"),
	    FVaultLine{TEXT("My mother carved the names of our lost on that relic, the Namesake. My brother Ivar "
	                    "died on the last ferry. Look for his stone on the Bridge of Names. Mara kept the "
	                    "boarding tally at the Tollhouse, on the left as you enter the Bell Cistern."),
	               {{TEXT("Ask something else"), Greeting}},
	               NAME_None,
	               VaultBelfry::Tally,
	               TEXT("My mother carved the names of our lost on that relic, the Namesake. My brother Ivar "
	                    "died on the last ferry. Mara could only count him. Look for his stone on the Bridge "
	                    "of Names.")});
	const FName Relic(TEXT("Namesake"));
	const FName Names(TEXT("Names"));
	Conversation.CarriedItemGreeting = Relic;
	Conversation.Lines.Add(Relic,
	                       FVaultLine{TEXT("You found it. That's my mother's hand around the rim. Take it up "
	                                       "to the well, where the families can read the names."),
	                                  {{TEXT("Whose names are these?"), Names}}});
	Conversation.Lines.Add(
	    Names,
	    FVaultLine{
	        TEXT("The names of everyone the valley has lost. But my brother Ivar isn't there. He died on the "
	             "last ferry, and no bell was tolled for him. Mara kept the boarding tally at the "
	             "Tollhouse, on the left as you enter the Bell Cistern."),
	        {{TEXT("Back to the relic"), Relic}},
	        NAME_None,
	        VaultBelfry::Tally,
	        TEXT("The names of everyone the valley has lost. But my brother Ivar isn't there. He died on the "
	             "last ferry, and no bell was tolled for him. Mara could only count him.")});
	// This holds whether or not the relic is already in the pack.
	Conversation.OutcomeGreetings = {FVaultOutcome{VaultBelfry::Rite},
	                                 FVaultOutcome{HomeLine, VaultNamesake::Id}};
	Conversation.bOutcomeOutranksItem = true;
	Conversation.Lines.Add(
	    VaultBelfry::Rite,
	    FVaultLine{
	        TEXT(
	            "I heard the bell. Thirteen strokes. My mother made the Namesake to take each name that bell "
	            "tolls for. Look for Ivar on the rim, then bring it to the well. I'll meet you there."),
	        {}});
	Conversation.Lines.Add(
	    HomeLine,
	    FVaultLine{TEXT("Thank you. I went up and read every name on the rim. My brother Ivar isn't there. "
	                    "He died on the last ferry, and this fire is as near as I can sit to him."),
	               {},
	               NAME_None,
	               VaultBelfry::Rite,
	               TEXT("I read Ivar's name aloud at the well. Then I came back down to tell him it was "
	                    "done. I'll sit by the fire with him a while.")});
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
	Conversation.Lines.Add(Greeting,
	                       FVaultLine{TEXT("I was the ferry clerk. They sealed the barrow and I died at this "
	                                       "counter, still counting. Look at my boarding tally. I cut a "
	                                       "notch for each passenger."),
	                                  {{TEXT("Where are their names?"), TEXT("Leads")}}});
	Conversation.Lines.Add(
	    TEXT("Revisit"),
	    FVaultLine{TEXT("You counted twelve fares on my tally. I died with that count and no names. "
	                    "I can tell you where they went."),
	               {{TEXT("Where are their names?"), TEXT("Leads")}}});
	Conversation.Lines.Add(TEXT("Leads"),
	                       FVaultLine{TEXT("The passenger roll went down with the ferry beyond the Flooded "
	                                       "Lock. The Registry kept the burial tablets. Ask there why the "
	                                       "stone was left blank."),
	                                  {{TEXT("Back to the tally"), Greeting}}});

	Conversation.Lines.Add(
	    VaultBelfry::Rite,
	    FVaultLine{TEXT("I heard you count them. Ivar had no mark of his own, so he drew a little boat. "
	                    "I remember his hand now. Pull this rope and listen. It answers from the far wall."),
	               {}});
	Conversation.Lines.Add(
	    HomeLine,
	    FVaultLine{
	        TEXT("I was the ferry clerk. I died at this counter, still counting. The Namesake is home, "
	             "and that's right. The twelve from the last ferry have my notches. I'll keep those."),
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
	     {TEXT("I am Edda, the bell tender. The barrow doors closed while I had my hand on the rope. "
	           "I died waiting for the names. Shall I teach you what I would have done?"),
	      {{TEXT("Teach me the burial rite."), TEXT("Instructions")}}}},
	    {TEXT("Revisit"),
	     {TEXT("You know the rite. Shall we go over it once more before you take the roll to the Belfry?"),
	      {{TEXT("Repeat the burial rite."), TEXT("Instructions")}}}},
	    {VaultBelfry::Rite,
	     {TEXT("I heard the last stroke from here. Twelve for the passengers and one for the crossing. "
	           "I can leave the rope now."),
	      {}}},
	    {TEXT("Instructions"),
	     {TEXT("Take the passenger roll to the Mourning Belfry. Read each name aloud, then toll the bell. "
	           "A stroke for each passenger. One last stroke for the crossing, and for Tor who steered it."),
	      {},
	      TEXT("Edda.Rite")}}};
	Conversation.Lines.Add(
	    HomeLine, FVaultLine{TEXT("I am Edda, the bell tender. I died with my hand on the rope. The Namesake "
	                              "rests at the well, too far away to hear this bell. I'll keep the rope."),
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
	                  {TEXT("I was the ferryman. I drowned with my boat, and now even the crab leaves me "
	                        "be. The bell never answered our last crossing. Ivar tied the roll in oilskin "
	                        "before he went over."),
	                   {{TEXT("Where did the roll come to rest?"), TEXT("Bow")}}}},
	                 {TEXT("Bow"),
	                  {TEXT("Walk the ribs to the bow seat with the bronze nail. The roll caught there. "
	                        "The freight hatch past the bow opens back to Mara."),
	                   {{TEXT("Ask about the crossing"), TEXT("Greeting")}}}},
	                 {VaultBelfry::Rite,
	                  {TEXT("Thirteen strokes. Twelve for my passengers. The last was mine. We've made the "
	                        "crossing now."),
	                   {}}}}};
	Conversation.OutcomeGreetings = {FVaultOutcome{HomeLine, VaultNamesake::Id},
	                                 FVaultOutcome{VaultBelfry::Rite}};
	Conversation.Lines.Add(
	    HomeLine,
	    FVaultLine{TEXT("I was the ferryman. I drowned with my boat, and even the crab leaves me be. No bell "
	                    "will answer our last crossing. But the water's still, and I have my boat."),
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
	FName Opening = Hero->HasDiscovered(Script.RevisitAfter) && Script.Lines.Contains(TEXT("Revisit"))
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
	const auto* Hero = CastChecked<AVaultCharacter>(GetOwner());
	const FName Told = Line().Discovery;
	bKnown = !Line().KnownText.IsEmpty() && Hero->HasDiscovered(Line().KnownAfter) &&
	         (Told.IsNone() || Hero->HasDiscovered(Told));
}
const FVaultSpeech& UVaultDialogue::Speech() const
{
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
