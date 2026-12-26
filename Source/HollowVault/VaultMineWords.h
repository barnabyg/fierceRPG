#pragma once
#include "CoreMinimal.h"

// Everything that people say aloud about the mine, by the name of its recording. The recordings read only
// what is spoken, without the narration around it. characters.json has their words.
namespace VaultMineWords
{
inline const TMap<FName, const TCHAR*>& All()
{
	static const TMap<FName, const TCHAR*> Words = {
	    {TEXT("AudWho"), TEXT("My name is Aud. I carved the names of the valley's dead, and Runa is my "
	                          "daughter. Does she still keep a fire lit? I came down here to dig these "
	                          "miners out, and I have never been able to stop.")},
	    {TEXT("AudQuiet"),
	     TEXT("It has gone quiet behind the rocks, so Hakon must have read the order. Now they all know that "
	          "it was me. There is nobody left for me to dig for, but I don't know how to stop. Take the "
	          "cage up and go home. You've done what you came to do.")},
	    {TEXT("AudGreeting"),
	     TEXT("I've been trying to clear this rock fall ever since it came down, and I can't get through. "
	          "There is a drain beside it that the animals have dug wide enough to walk along. Hakon, the "
	          "foreman, is on the other side. Listen to what he has to say before you decide what to do with "
	          "that paper you're carrying.")},
	    {TEXT("AudListen"), TEXT("No, not yet. Hakon was trapped behind these rocks and I wasn't, so you "
	                             "should hear what happened from him first.")},
	    {TEXT("AudAsks"),
	     TEXT("So you've talked to Hakon, and you know what I did. When they told me about the knocking I "
	          "thought it was the dead, and I had the doors shut. Please give me the order. I'm not asking "
	          "for my own sake. I'm asking for my daughter, Runa.")},
	    {TEXT("AudWould"),
	     TEXT("I would burn it, and then I would stop digging. Runa could go on remembering me as she does "
	          "now. But it would be a wrong done to the miners. They were alive when I had the doors shut, "
	          "and if the order is gone, nobody will ever answer to them for it. They will go on knocking.")},
	    {TEXT("AudNotYet"), TEXT("Keep it for now, then. Hakon wants it as well, so talk to him again if you "
	                             "need to. I'll be here when you have decided.")},
	    {TEXT("AudBurnsBoth"),
	     TEXT(
	         "Aud holds both orders in the flame of her lamp until only ash is left. \"That is the first and "
	         "the last of it. I've given up on the miners, and I know what that means for them. Let Runa "
	         "think well of me.\" She puts down her pick. The cage by the shaft will take you back up.")},
	    {TEXT("AudBurns"),
	     TEXT("Aud holds the order in the flame of her lamp until only ash is left. \"Then it's finished. "
	          "I've given up on the miners, and I know what that means for them. Let Runa think well of "
	          "me.\" She puts down her pick. The cage by the shaft will take you back up.")},
	    {TEXT("HakonRest"),
	     TEXT("You brought us our answer, and the others can rest now. There is nothing more for you to do "
	          "down here. Take the cage up and go home, but leave us the lamps.")},
	    {TEXT("HakonUnanswered"), TEXT("You knew who shut us in, and you let the proof burn. Then we'll go "
	                                   "on knocking until somebody tells us the truth.")},
	    {TEXT("HakonGreeting"),
	     TEXT("Hakon kneels and lays down his hammer. \"We were alive in here. When the roof came down we "
	          "knocked for help, two knocks and a long scrape, the way any miner would. Nobody came to dig "
	          "us out. Instead we heard them shut the doors. Who did that to us?\"")},
	    {TEXT("HakonWho"),
	     TEXT("I'm Hakon, and I was the foreman here. There were nine of us, and we lived for six days "
	          "behind the rock fall. The village carved our names long ago, so we aren't asking for a bell "
	          "or a prayer. We only want to know who shut us in.")},
	    {TEXT("HakonNotYet"),
	     TEXT("We've waited this long, so we can wait a little longer. There is a woman digging on the other "
	          "side of the rock fall. You could talk to her as well before you decide.")},
	    {TEXT("HakonReads"),
	     TEXT("Hakon reads the order twice. \"It was Aud, the woman who carves the names. She thought we "
	          "were already dead. You can put down your tools now, all of you. We have our answer.\" Behind "
	          "the rocks, the knocking stops. The cage by the shaft will take you back up.")},
	    {TEXT("BrynMineTruth"), TEXT("When people ask about the mine, I tell them what Aud did and why she "
	                                 "did it. We can bring iron out of that mine again, and I'll make sure "
	                                 "that everyone who buys it knows about the nine who died there.")},
	    {TEXT("BrynMineRefuses"),
	     TEXT("I walked up to the mine and listened at the doors, and I heard the knocking for myself. I'll "
	          "buy no iron from a place where people are still calling for help.")},
	    {TEXT("BrynMineQuiet"), TEXT("You've been right to the bottom of the mine, and the knocking has "
	                                 "stopped. Who had the doors shut?")},
	    {TEXT("BrynMineAud"),
	     TEXT("Aud? I made the hinges for her house. So there were nine people alive in there, calling for "
	          "help, and the rest of us walked past those doors and never asked. We can't undo that, but "
	          "from now on we can at least tell the truth about it.")},
	    {TEXT("BrynMineKnocks"), TEXT("You've been right to the bottom of the mine, but the knocking hasn't "
	                                  "stopped. Who had the doors shut?")},
	    {TEXT("BrynMineNobody"),
	     TEXT("Then I suppose we'll never know, and I'll take your word for it. But if there is still "
	          "knocking down there, nobody will want to work in that mine, and I won't ask them to.")},
	    {TEXT("BrynMineBurned"),
	     TEXT("You burned it? Then you must have had a good reason, and I won't ask you what it was. But the "
	          "knocking hasn't stopped, and nobody will work in that mine while it goes on.")},
	    {TEXT("BrynMineFirst"),
	     TEXT("You've been inside the mine, then. Finish what you have to do down there first, and when you "
	          "know the whole story, come back and tell me who had the doors shut.")},
	    {TEXT("BrynMineOpen"),
	     TEXT("The mine is at the top of the west road, and I've unlocked the doors for you. Find out who "
	          "had it shut, and what people are hearing in there.")},
	    {TEXT("HalvarMineTruth"),
	     TEXT(
	         "I knew more about that mine than I told you, and I'm sorry. My father was one of the three who "
	         "barred the doors. He never told me who gave the order, but I should have told you about him.")},
	    {TEXT("HalvarMineNobody"), TEXT("Bryn tells me that nobody had signed the order. Well, if that's "
	                                    "what you found, I won't argue with it.")},
	    {TEXT("HalvarMineBurned"),
	     TEXT("Bryn says that you burned the order. My father helped to bar those doors, and he could never "
	          "bring himself to talk about it. I think he would have thanked you.")},
	    {TEXT("RunaMineSeal"),
	     TEXT("That paper came from the mine, didn't it? It has a seal on it, so don't tell me what it says "
	          "yet. Finish what you have to do down there, and then come back and tell me all of it.")},
	    {TEXT("RunaMineKeeps"), TEXT("I keep my mother's second order here by the fire. She had those doors "
	                                 "shut, and then she died trying to open them again. Both of those "
	                                 "things are true, and I'm learning to live with them.")},
	    {TEXT("RunaMineKnows"),
	     TEXT("I know now that my mother had those miners shut in, and that she went back to save them. I "
	          "only wish that I could have read the first order for myself before it was burned.")},
	    {TEXT("RunaMineRead"), TEXT("You let the miners read my mother's order. She had those doors shut on "
	                                "people who were still alive, and she never told me. Did she know that "
	                                "my brother Ivar was one of the twelve who drowned?")},
	    {TEXT("RunaMineBurned"), TEXT("So that is where my mother died. I always believed that she was lost "
	                                  "in the snow, and I'm glad to know the truth at last. You say that she "
	                                  "was digging down there. What was she digging for?")},
	    {TEXT("RunaMineAsks"), TEXT("She wrote another one? In her own hand? Please, may I have it?")},
	    {TEXT("RunaMineNotYet"), TEXT("All right. I'll be here by the fire if you change your mind.")},
	    {TEXT("RunaMineGivenRead"),
	     TEXT("\"Open the doors of the mine.\" So she found out that she was wrong, and she went back to let "
	          "them out herself. That's where she was going when she went out into the snow. Thank you. I "
	          "want to keep this.")},
	    {TEXT("RunaMineGivenBurned"),
	     TEXT("\"Open the doors of the mine.\" Then the first order was hers too. She had them shut in, and "
	          "when she found out that they were alive she went back for them. You should have let me read "
	          "both, instead of burning the one that you thought would hurt me.")},
	    // Nobody says this one. It tells the player what they are deciding.
	    {TEXT("RunaMineQuestion"),
	     TEXT("You are holding Aud's second order, which says to open the doors. If you give it to Runa, she "
	          "will realise that it was her mother who had them shut.")},
	};
	return Words;
}
} // namespace VaultMineWords
