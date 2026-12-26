#pragma once
#include "CoreMinimal.h"

// Everything that people say aloud about the house, by the name that its recording will have. None has been
// recorded yet.
namespace VaultHouseWords
{
inline const TMap<FName, const TCHAR*>& All()
{
	static const TMap<FName, const TCHAR*> Words = {
	    {TEXT("HalvarHouseLead"),
	     TEXT("There is something, and it's been on my mind for years. You'll have seen the big old house on "
	          "the west road, about half way up to the mine. Nobody has lived there for forty years, but "
	          "there's a light in one of the upstairs windows every single night. Will you go inside and "
	          "find out who keeps lighting it?")},
	    {TEXT("HalvarHouseWho"),
	     TEXT("It belonged to a man called Orm, who lived there with his daughter Eira and six servants. "
	          "Eira was my best friend when we were ten years old. That's her window. There was a fire one "
	          "winter, and she died in it. By the spring Orm and all his servants were dead as well.")},
	    {TEXT("HalvarHouseLamps"),
	     TEXT("I sold them their lamp oil, so I know there's a lamp in every room, with a flint beside it. "
	          "Light them as you go. A tinker slept in the hall there once, and he swore that the dead walk "
	          "about in the house. He said that you can only touch a ghost while the lamplight is on it, "
	          "and that bones won't get up again if they've fallen in the light.")},
	    {TEXT("HalvarHouseGo"),
	     TEXT("The door of the old house is open for you. It's on the west road, on your right, about half "
	          "way up to the mine. The light is always in the same window, on the upper floor.")},
	    {TEXT("HalvarHouseFirst"),
	     TEXT("So it really is Eira up there, after forty years? I don't know what to say. Please, see it "
	          "through to the end, and then come and tell me everything.")},
	    {TEXT("HalvarHouseDark"),
	     TEXT("I looked up at the house last night, and the window was dark. I've never seen it dark before. "
	          "What happened up there?")},
	    {TEXT("HalvarHouseBright"),
	     TEXT("The window is still lit. I looked up at the house last night, and for once nothing put the "
	          "light out before morning. What happened up there?")},
	    {TEXT("HalvarHouseGone"),
	     TEXT("So she's with her father now, and nobody has to wait any more. I'm glad, I really am. But I "
	          "walked past that house for forty years, and I never once went up and knocked. I would have "
	          "liked to say goodbye to her.")},
	    {TEXT("HalvarHouseStays"),
	     TEXT("Then she still thinks that he's late home, and that it's the same night. Somebody ought to "
	          "keep her company. I think I'll walk up there this evening, when I've shut the shop. I only "
	          "hope that I can think of something to say.")},
	    {TEXT("HalvarHouseAfterLit"),
	     TEXT("I still look up at the house when I lock the shop at night. The window is dark now, and I'm "
	          "slowly getting used to it. Thank you for bringing the two of them together.")},
	    {TEXT("HalvarHouseAfterKept"),
	     TEXT("I go up to see Eira most evenings. She has no idea who I am, because she's expecting a boy of "
	          "ten, but she likes to hear about him. She always asks me whether I passed her father on the "
	          "road, and I tell her that I'll look out for him on the way home.")},
	    {TEXT("HalvarLetterLit"),
	     TEXT("I was ten years old when I wrote that. I gave her the candle for her window, and I have never "
	          "told anybody. I've always been afraid that it was my fault. If she and her father have found "
	          "each other, perhaps I can stop asking myself that. Thank you.")},
	    {TEXT("HalvarLetterKept"),
	     TEXT("I was ten years old when I wrote that. I gave her the candle for her window, and I have never "
	          "told anybody. I've always been afraid that it was my fault. I can't tell her that, not "
	          "without telling her the rest. But I can go and sit with her, and I will.")},
	    {TEXT("EiraGreeting"),
	     TEXT("Oh! You're not my father. I'm Eira, and I live here. Father is late home, and it's snowing, "
	          "so I've put a candle in my window to show him the way. But there's a dark man in the house "
	          "who keeps putting all the lights out. Have you seen my father on the road?")},
	    {TEXT("EiraDarkMan"),
	     TEXT("I don't know who he is. He's very tall, and he never speaks. Whenever I light a candle he "
	          "comes and blows it out, and then I can't see anybody at all until I've lit it again. I think "
	          "he must have taken over Father's study, on the other side of the gallery.")},
	    {TEXT("EiraGives"),
	     TEXT("Will you look for my father for me? This is the spare key to his study, and this is my very "
	          "last candle. Please don't light it until you find him. Then light it so that he can see his "
	          "way to me. You'll have to get past the dark man first.")},
	    {TEXT("EiraWaits"),
	     TEXT("Have you found my father yet? The study is straight across the gallery, and the key I gave "
	          "you will open it. Please save the candle until you've found him.")},
	    {TEXT("EiraAsks"),
	     TEXT("It's gone very quiet over there. Has the dark man gone away? Then Father will be able to come "
	          "home now, won't he? I'll keep my window lit, so that he can't miss the house.")},
	    {TEXT("EiraKept"),
	     TEXT("Nobody blows my candle out any more, so I can keep it burning all night. Father can't be much "
	          "longer now. You can go home if you're tired. I don't mind waiting for him.")},
	    {TEXT("OrmGreeting"),
	     TEXT("The dark man sinks to his knees. \"No more light, please. My name is Orm, and this is my "
	          "house. One night I was late home in the snow, and my daughter Eira stood a candle in her "
	          "window to show me the way. It caught the curtain, and the smoke killed her. I have put out "
	          "every flame in this house since then. I look for her every night, but I can't find her.\"")},
	    {TEXT("OrmServants"),
	     TEXT("They were my servants. After the fire I wouldn't allow so much as a spark in the house, not "
	          "even to cook with. It was a hard winter. They could have left me, but they stayed, and the "
	          "cold killed them all, and then it killed me. They are still doing what I told them to do.")},
	    {TEXT("OrmNotYet"),
	     TEXT("I'm in no hurry. I have been looking for her for a very long time. If you would like to walk "
	          "about the house and think, nobody will trouble you now.")},
	    {TEXT("OrmLit"),
	     TEXT("You light the candle, and Eira is standing beside it. \"Father! You're home!\" Then she looks "
	          "at the flame, and at the burn on her sleeve, and she remembers. \"It was my candle, wasn't "
	          "it?\" she says. \"It was,\" says Orm, \"and it brought me home.\" She takes his hand. When "
	          "the candle burns out, you are alone. Go back to Hollowmere and tell Halvar.")},
	    {TEXT("OrmKept"),
	     TEXT("You put the candle away, and tell Orm that his daughter isn't lost in the dark, and that he "
	          "can stop looking. \"Is she safe?\" he asks. You tell him that she is, and he closes his eyes. "
	          "\"Then I'm very tired,\" he says, and he is gone. Across the gallery Eira's window is still "
	          "lit. Go back to Hollowmere and tell Halvar.")},
	};
	return Words;
}
} // namespace VaultHouseWords
