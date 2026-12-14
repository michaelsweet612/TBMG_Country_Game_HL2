// AUTO-GENERATED from TBMG-Country-Collection sh_npc_grigori_brother.lua + spliced lines. Do not edit by hand.
#pragma once
struct TBMGVoiceCaption_t { float delay; float duration; const char *text; };
struct TBMGVoiceClip_t { const char *file; float duration; const char *lipsync; int nCaptions; const TBMGVoiceCaption_t *captions; };
struct TBMGVoiceCategory_t { const char *name; int nClips; const TBMGVoiceClip_t *clips; };

static const TBMGVoiceCaption_t s_cap0[] = { { 0.00f, 7.68f, "Well, Gordon... have you seen any enemies? 'Cause I'd like to know, man." } };
static const TBMGVoiceCaption_t s_cap1[] = { { 0.00f, 8.73f, "Have you seen any enemies? Come on, man, keep looking. We don't want them sneaking up on us." } };
static const TBMGVoiceClip_t s_clips_ask_hostiles[] = {
	{ "npc_grigori_brother/ask_hostiles_1.wav", 7.68f, "00000000698740000000432320000000686879986599652005674387533000000000000031000", 1, s_cap0 },
	{ "npc_grigori_brother/ask_hostiles_2.wav", 8.73f, "0000000000045554569998875200000000000007975332000000003100000000000029996958776232000000", 1, s_cap1 }
};
static const TBMGVoiceCaption_t s_cap2[] = { { 0.00f, 4.50f, "Whoa, whoa, whoa! A bullet just hit the ground next to me!" }, { 4.50f, 3.60f, "Guys, we gotta be more careful!" } };
static const TBMGVoiceClip_t s_clips_bullet_ground[] = {
	{ "npc_grigori_brother/bullet_ground.wav", 8.15f, "0000495779999999854300000075874756759662000000000000020000088637776400000000000000", 2, s_cap2 }
};
static const TBMGVoiceCaption_t s_cap3[] = { { 0.00f, 6.50f, "They're shooting at us from the sky! They're coming for us! Quickly, my friend, get the fuck down!" }, { 6.50f, 5.40f, "Because if you don't, you get shot - it only takes one bullet!" } };
static const TBMGVoiceClip_t s_clips_bullet_sky[] = {
	{ "npc_grigori_brother/bullet_sky.wav", 11.93f, "000000000000988999985784366650002054446432596485404500059085066057874000047865773800156265510100287685669464310000000000", 2, s_cap3 }
};
static const TBMGVoiceCaption_t s_cap4[] = { { 0.00f, 4.50f, "They're fucking shooting at us! Get the fuck down!" }, { 4.50f, 7.50f, "And don't worry, since I have military marine aim, I'll take them down with my special bullets!" }, { 12.00f, 9.00f, "And don't worry, they're like - I think the 400-caliber rounds version. It doesn't fucking matter, just take them down!" } };
static const TBMGVoiceCaption_t s_cap5[] = { { 0.00f, 7.20f, "Whoa, whoa! It seems like somebody decided to use TBMG forces!" }, { 7.20f, 9.40f, "Well, it's time to defend yourself, my friends! Defend yourself! Hurry! HOOO! HOOO!" } };
static const TBMGVoiceCaption_t s_cap6[] = { { 0.00f, 6.50f, "Whoa, whoa, whoa! It seems like my enemies decided to shoot at me!" }, { 6.50f, 6.00f, "Well, you people know what to do - SHOOT BACK! He's resisting!" }, { 12.50f, 6.50f, "And don't worry, you always gotta confirm it, man. If you don't, he gets away with it!" }, { 19.00f, 6.50f, "And I learned it a long time ago! Hehehehe!" } };
static const TBMGVoiceClip_t s_clips_bullet_under_fire[] = {
	{ "npc_grigori_brother/bullet_under_fire.wav", 21.30f, "000000006305367377897823101555319506564100063675775100068476841999949999994388600008254667767625056576210000000000000000000000000571000056653420000000014877436205576588847674456300000969800000079466985744322230000", 3, s_cap4 },
	{ "npc_grigori_brother/react_bullets_1.wav", 16.68f, "00000001776743257888875540230020024025356552264232100005655224236522200000477620042466435523313143032134022210000240431530343100035779964002899988999840089999999888000", 2, s_cap5 },
	{ "npc_grigori_brother/react_bullets_2.wav", 25.62f, "00000007998898758888888872002000200320203405456364422220230200000003235378855878300000469807875306477778757884304730000065998983550066883865567524550000074577994000000367398743002000004466443203689965769999865888998000349974656569585868697888979990000000000", 4, s_cap6 }
};
static const TBMGVoiceCaption_t s_cap7[] = { { 0.00f, 5.00f, "What the heck? Who just shot right next to me?" }, { 5.00f, 7.50f, "I think we're being shot at! Everyone be careful, I think someone's shooting at us!" } };
static const TBMGVoiceClip_t s_clips_bullet_unknown[] = {
	{ "npc_grigori_brother/bullet_unknown.wav", 12.83f, "000000000019063400000000098954755210000000000000000008866100000000000000006898642737400369399667510000000000000000000000000000000", 2, s_cap7 }
};
static const TBMGVoiceCaption_t s_cap8[] = { { 0.00f, 1.72f, "Careful, Gordon." } };
static const TBMGVoiceCaption_t s_cap9[] = { { 0.00f, 2.41f, "Careful, this open field, man." } };
static const TBMGVoiceClip_t s_clips_careful[] = {
	{ "npc_grigori_brother/dir_careful_1.wav", 1.72f, "159494300478830000", 1, s_cap8 },
	{ "npc_grigori_brother/dir_open_field_1.wav", 2.41f, "1594943004576668599810000", 1, s_cap9 }
};
static const TBMGVoiceCaption_t s_cap10[] = { { 0.00f, 4.71f, "Wait for me, Gordon! You're running a little too fast! Slow down!" } };
static const TBMGVoiceCaption_t s_cap11[] = { { 0.00f, 1.71f, "Wait for me, Gordon!" } };
static const TBMGVoiceCaption_t s_cap12[] = { { 0.00f, 2.07f, "Slow down, Gordon!" } };
static const TBMGVoiceClip_t s_clips_catching_up[] = {
	{ "npc_grigori_brother/catching_up.wav", 4.71f, "004426786989905888966575134530000549755321000000", 1, s_cap10 },
	{ "npc_grigori_brother/ally_wait_1.wav", 1.71f, "143478889898020000", 1, s_cap11 },
	{ "npc_grigori_brother/ally_slow_down_1.wav", 2.07f, "068976532200157760000", 1, s_cap12 }
};
static const TBMGVoiceCaption_t s_cap13[] = { { 0.00f, 6.00f, "You little asshole! You just decided to shoot the wrong person, my friend! The wrong person!" }, { 6.00f, 6.50f, "Open fire, everyone! He's hostile!" } };
static const TBMGVoiceCaption_t s_cap14[] = { { 0.00f, 3.20f, "I'm hurt, Gordon! Help me!" } };
static const TBMGVoiceClip_t s_clips_combat_pain[] = {
	{ "npc_grigori_brother/hostile_action.wav", 12.70f, "0100007599757259910988356545437557997957641344100005736888754224100000937618763323100000095366201000000000000000000000000000000", 2, s_cap13 },
	{ "npc_grigori_brother/ally_hurt_1.wav", 3.20f, "395993009996310009845299952170000", 1, s_cap14 }
};
static const TBMGVoiceCaption_t s_cap15[] = { { 0.00f, 5.50f, "Yes, yes my friend, come closer... so I can shoot you!" }, { 5.50f, 6.50f, "Well, I'm still thinking about it. I don't know, I might consider, but I don't know, my friend." }, { 12.00f, 5.70f, "Quick, keep going, my friend! Go without me, you don't need me!" } };
static const TBMGVoiceCaption_t s_cap16[] = { { 0.00f, 1.95f, "Kill them all, Gordon!" } };
static const TBMGVoiceCaption_t s_cap17[] = { { 0.00f, 2.71f, "Shoot them, Gordon! Shoot them!" } };
static const TBMGVoiceClip_t s_clips_combat_taunt[] = {
	{ "npc_grigori_brother/talk_hostiles.wav", 17.71f, "0000003561189988544631423324865464452000045525553200000000000000068877000677662773644431200694985057910697984076686899851344100000665800061874413432000798776786208989796520000000", 3, s_cap15 },
	{ "npc_grigori_brother/ally_kill_them_1.wav", 1.95f, "14998979500299970000", 1, s_cap16 },
	{ "npc_grigori_brother/ally_shoot_1.wav", 2.71f, "4673394028953200037732940000", 1, s_cap17 }
};
static const TBMGVoiceCaption_t s_cap18[] = { { 0.00f, 2.30f, "Come on, this way!" } };
static const TBMGVoiceCaption_t s_cap19[] = { { 0.00f, 3.43f, "This way, Gordon. Follow me!" } };
static const TBMGVoiceClip_t s_clips_dir_ahead[] = {
	{ "npc_grigori_brother/dir_this_way_1.wav", 2.30f, "268400310009945896500000", 1, s_cap18 },
	{ "npc_grigori_brother/dir_this_way_2.wav", 3.43f, "22000799355588690001396259972140000", 1, s_cap19 }
};
static const TBMGVoiceCaption_t s_cap20[] = { { 0.00f, 3.34f, "Go back, Gordon!" } };
static const TBMGVoiceClip_t s_clips_dir_back[] = {
	{ "npc_grigori_brother/dir_go_back_1.wav", 3.34f, "5944267200004869999854600277950000", 1, s_cap20 }
};
static const TBMGVoiceCaption_t s_cap21[] = { { 0.00f, 1.55f, "Down there!" } };
static const TBMGVoiceClip_t s_clips_dir_down[] = {
	{ "npc_grigori_brother/dir_down_there_1.wav", 1.55f, "2999963019940000", 1, s_cap21 }
};
static const TBMGVoiceCaption_t s_cap22[] = { { 0.00f, 1.71f, "Over here, Gordon!" } };
static const TBMGVoiceCaption_t s_cap23[] = { { 0.00f, 2.33f, "Come here, Gordon!" } };
static const TBMGVoiceClip_t s_clips_dir_here[] = {
	{ "npc_grigori_brother/dir_over_here_1.wav", 1.71f, "594247601488820000", 1, s_cap22 },
	{ "npc_grigori_brother/dir_come_here_1.wav", 2.33f, "289996099961600599940000", 1, s_cap23 }
};
static const TBMGVoiceCaption_t s_cap24[] = { { 0.00f, 1.90f, "Gordon, go left." } };
static const TBMGVoiceCaption_t s_cap25[] = { { 0.00f, 2.96f, "On your left, come on, let's go!" } };
static const TBMGVoiceCaption_t s_cap26[] = { { 0.00f, 1.99f, "Go left, Freeman!" } };
static const TBMGVoiceClip_t s_clips_dir_left[] = {
	{ "npc_grigori_brother/dir_go_left_1.wav", 1.90f, "16999109954898360000", 1, s_cap24 },
	{ "npc_grigori_brother/dir_go_left_2.wav", 2.96f, "196993996560159959700963950000", 1, s_cap25 },
	{ "npc_grigori_brother/dir_go_left_3.wav", 1.99f, "69657991704789970000", 1, s_cap26 }
};
static const TBMGVoiceCaption_t s_cap27[] = { { 0.00f, 1.97f, "Gordon, go right." } };
static const TBMGVoiceCaption_t s_cap28[] = { { 0.00f, 3.48f, "On your right, come on, let's go!" } };
static const TBMGVoiceCaption_t s_cap29[] = { { 0.00f, 2.07f, "Go right, Freeman!" } };
static const TBMGVoiceClip_t s_clips_dir_right[] = {
	{ "npc_grigori_brother/dir_go_right_1.wav", 1.97f, "26999109965999790000", 1, s_cap27 },
	{ "npc_grigori_brother/dir_go_right_2.wav", 3.48f, "28932929821036996105871009398420000", 1, s_cap28 },
	{ "npc_grigori_brother/dir_go_right_3.wav", 2.07f, "695589968107399940000", 1, s_cap29 }
};
static const TBMGVoiceCaption_t s_cap30[] = { { 0.00f, 1.62f, "Look, over there!" } };
static const TBMGVoiceClip_t s_clips_dir_there[] = {
	{ "npc_grigori_brother/dir_over_there_1.wav", 1.62f, "17700883229630000", 1, s_cap30 }
};
static const TBMGVoiceCaption_t s_cap31[] = { { 0.00f, 1.97f, "Up there, Gordon!" } };
static const TBMGVoiceClip_t s_clips_dir_up[] = {
	{ "npc_grigori_brother/dir_up_there_1.wav", 1.97f, "09320199305894310000", 1, s_cap31 }
};
static const TBMGVoiceCaption_t s_cap32[] = { { 0.00f, 1.89f, "Watch out, Gordon!" } };
static const TBMGVoiceCaption_t s_cap33[] = { { 0.00f, 2.16f, "Enemies! Over there!" } };
static const TBMGVoiceCaption_t s_cap34[] = { { 0.00f, 2.59f, "Look, Gordon! Over there!" } };
static const TBMGVoiceCaption_t s_cap35[] = { { 0.00f, 2.11f, "Hostile! Kill it!" } };
static const TBMGVoiceClip_t s_clips_enemies_spotted[] = {
	{ "npc_grigori_brother/dir_watch_out_1.wav", 1.89f, "0993388910259991000", 1, s_cap32 },
	{ "npc_grigori_brother/ally_enemies_1.wav", 2.16f, "2569696100194319940000", 1, s_cap33 },
	{ "npc_grigori_brother/ally_look_1.wav", 2.59f, "17700979410000866369640000", 1, s_cap34 },
	{ "npc_grigori_brother/ally_hostile_1.wav", 2.11f, "4989282000427996490000", 1, s_cap35 }
};
static const TBMGVoiceCaption_t s_cap36[] = { { 0.00f, 5.00f, "Oh jeez, man, I think we escaped the Combine." }, { 5.00f, 4.70f, "But I'm not certain, so keep looking." } };
static const TBMGVoiceClip_t s_clips_escaped_combine[] = {
	{ "npc_grigori_brother/escaped_combine.wav", 9.78f, "00000000000000000189779999986796383567510000000000000079983120000000000387345511000000000000000000", 2, s_cap36 }
};
static const TBMGVoiceCaption_t s_cap37[] = { { 0.00f, 8.49f, "Whoa! Watch out! It's an incoming explosive device! Get out of the way!" } };
static const TBMGVoiceCaption_t s_cap38[] = { { 0.00f, 6.50f, "Whoa! That seems like an explosive device! You might want to blow away from it..." }, { 6.50f, 7.80f, "...because it might blow you up - personally! Like a little BOOM! It's gone! He's dead!" }, { 14.50f, 7.30f, "That was supposed to be a joke. You're supposed to laugh! LAUGH, DAMN IT! That's supposed to be fucking funny!" } };
static const TBMGVoiceClip_t s_clips_explosive_danger[] = {
	{ "npc_grigori_brother/react_danger_2.wav", 8.49f, "0000000000000069999999532002540233300000132243355342067235796330004674226975300000000", 1, s_cap37 },
	{ "npc_grigori_brother/react_danger_3.wav", 21.87f, "000068778888977556643300000033022222221069502334300000002334336677743522142233000275457340037824720000333646000089543331002236443200320674300000000245558474970000486999300002998289881100000000000023365529792999810000000", 3, s_cap38 }
};
static const TBMGVoiceCaption_t s_cap39[] = { { 0.00f, 7.54f, "There's an incoming object coming super quickly! Get down!" } };
static const TBMGVoiceCaption_t s_cap40[] = { { 0.00f, 3.50f, "Get out of the way, Gordon! It's coming!" }, { 3.50f, 3.90f, "And it's releasing it in bed! Hehehe!" } };
static const TBMGVoiceClip_t s_clips_fire_danger[] = {
	{ "npc_grigori_brother/react_danger.wav", 7.54f, "0000000000029563866687000068587770778976959930029708988730000000000000000000", 1, s_cap39 },
	{ "npc_grigori_brother/react_danger_joke.wav", 7.43f, "000567755648969306708998773000000000001996799968735334131000044765311000000", 2, s_cap40 }
};
static const TBMGVoiceCaption_t s_cap41[] = { { 0.00f, 5.50f, "Ah, great! You decided for me to help you! Well, don't worry, I'll follow you." }, { 5.50f, 4.30f, "Come on, let's go! Lead the way, Gordon." } };
static const TBMGVoiceCaption_t s_cap42[] = { { 0.00f, 2.75f, "I'll follow you, Gordon. Lead the way." } };
static const TBMGVoiceClip_t s_clips_follow_accepted[] = {
	{ "npc_grigori_brother/accepting_help.wav", 9.85f, "000000029975689539987777687937622696559596205638410000000000000266200000000000000000069798463100000", 2, s_cap41 },
	{ "npc_grigori_brother/ally_follow_you_1.wav", 2.75f, "1109698310258870001776860000", 1, s_cap42 }
};
static const TBMGVoiceCaption_t s_cap43[] = { { 0.00f, 5.00f, "Ah... I see, Gordon. So you decided not for me to come with you." }, { 5.00f, 4.50f, "Well, don't worry. It's okay, I understand." }, { 9.50f, 7.00f, "It's a complicated situation you're in. Makes sense why you wouldn't want me - you probably want me still alive." }, { 16.50f, 9.50f, "Well, come to me, Gordon, when you need me. I'll be around here somewhere, just roaming around, waiting for you to come back, my friend." }, { 26.00f, 7.50f, "And while you're at it, go find my brother! I need him! That son of a bitch!" } };
static const TBMGVoiceClip_t s_clips_follow_declined[] = {
	{ "npc_grigori_brother/refuse_help.wav", 33.78f, "00000165554220020645210000099887856674003321022100000005700001533000000483300684100000000000000000000000077672884784079868977599655210000000036687665440510058897726654110000891899889887643201004987987362523300655000007764434000000897987735430000000352542001984412200001699998637049687858861003405565333300000000000000616666503501000000000", 5, s_cap43 }
};
static const TBMGVoiceCaption_t s_cap44[] = { { 0.00f, 1.81f, "Follow me, Gordon!" } };
static const TBMGVoiceCaption_t s_cap45[] = { { 0.00f, 2.23f, "Come on, let's go!" } };
static const TBMGVoiceClip_t s_clips_follow_me[] = {
	{ "npc_grigori_brother/dir_follow_me_1.wav", 1.81f, "3196267779797020000", 1, s_cap44 },
	{ "npc_grigori_brother/dir_lets_go_1.wav", 2.23f, "00698736761049595400000", 1, s_cap45 }
};
static const TBMGVoiceCaption_t s_cap46[] = { { 0.00f, 2.67f, "Nice shot, Gordon!" } };
static const TBMGVoiceCaption_t s_cap47[] = { { 0.00f, 2.86f, "Whoa! That was wild!" } };
static const TBMGVoiceClip_t s_clips_good_shot[] = {
	{ "npc_grigori_brother/ally_good_shot_1.wav", 2.67f, "499963003499823200268960000", 1, s_cap46 },
	{ "npc_grigori_brother/ally_wow_1.wav", 2.86f, "29683000699758079727997210000", 1, s_cap47 }
};
static const TBMGVoiceCaption_t s_cap48[] = { { 0.00f, 6.00f, "Mr. Freeman, you need to be careful! You almost hurt yourself." }, { 6.00f, 5.00f, "That grenade could have killed you, my friend. It could have." }, { 11.00f, 5.00f, "Now take some cover - I'll kill whoever threw that!" }, { 16.00f, 3.00f, "And BEWARE!" } };
static const TBMGVoiceClip_t s_clips_grenade_aftermath[] = {
	{ "npc_grigori_brother/grenade_aftermath.wav", 19.03f, "00000000000000006824678400008674342415110003999706212200000064345552000038278499972073112000000044510000000000473736466500062308649997818542000005333010000000000000000000000017769987731000000", 4, s_cap48 }
};
static const TBMGVoiceCaption_t s_cap49[] = { { 0.00f, 6.60f, "Beware, my friend! The grenade is coming! Get down!" } };
static const TBMGVoiceCaption_t s_cap50[] = { { 0.00f, 1.46f, "Get down!" } };
static const TBMGVoiceCaption_t s_cap51[] = { { 0.00f, 2.56f, "Incoming! Get down!" } };
static const TBMGVoiceCaption_t s_cap52[] = { { 0.00f, 4.37f, "Grenade! Get down, everyone!" } };
static const TBMGVoiceClip_t s_clips_grenade_danger[] = {
	{ "npc_grigori_brother/react_grenade.wav", 6.60f, "000036899998578630000008779674675300041121000000000001000000000000", 1, s_cap49 },
	{ "npc_grigori_brother/dir_get_down_1.wav", 1.46f, "079349999620000", 1, s_cap50 },
	{ "npc_grigori_brother/ally_incoming_1.wav", 2.56f, "02987799000069349999620000", 1, s_cap51 },
	{ "npc_grigori_brother/ally_grenade_1.wav", 4.37f, "26676300002950000570486663100758766233100000", 1, s_cap52 }
};
static const TBMGVoiceCaption_t s_cap53[] = { { 0.00f, 1.88f, "What was that sound?" } };
static const TBMGVoiceClip_t s_clips_heard_something[] = {
	{ "npc_grigori_brother/ally_what_1.wav", 1.88f, "3956888598457795000", 1, s_cap53 }
};
static const TBMGVoiceCaption_t s_cap54[] = { { 0.00f, 6.50f, "My friend, we need to look carefully. If there's any hostiles, you know what to do." }, { 6.50f, 7.50f, "And don't worry - I have skibidi powers and tiny toes. That means I'm way better than him!" } };
static const TBMGVoiceClip_t s_clips_hostile_jokes[] = {
	{ "npc_grigori_brother/joke_hostiles.wav", 14.04f, "000000885897522784770530100000032228978223330000003999554410000001810071003000485959761004645356534788574779969994410006667630188676586442000", 2, s_cap54 }
};
static const TBMGVoiceCaption_t s_cap55[] = { { 0.00f, 3.18f, "You're my friend, Gordon." } };
static const TBMGVoiceCaption_t s_cap56[] = { { 0.00f, 3.02f, "I want to help you, Gordon." } };
static const TBMGVoiceCaption_t s_cap57[] = { { 0.00f, 3.04f, "Don't worry, I'll defend you." } };
static const TBMGVoiceCaption_t s_cap58[] = { { 0.00f, 4.49f, "Where's my brother? I need to find my brother." } };
static const TBMGVoiceCaption_t s_cap59[] = { { 0.00f, 3.33f, "Okay, Gordon. I'm thinking." } };
static const TBMGVoiceClip_t s_clips_idle_friendly[] = {
	{ "npc_grigori_brother/ally_friend_1.wav", 3.18f, "15735462643002994422300136650000", 1, s_cap55 },
	{ "npc_grigori_brother/ally_help_you_1.wav", 3.02f, "3586985595982469500389895050000", 1, s_cap56 },
	{ "npc_grigori_brother/ally_trust_1.wav", 3.04f, "0789831086879808143979411120000", 1, s_cap57 },
	{ "npc_grigori_brother/ally_brother_1.wav", 4.49f, "331299549799931025167764199365247896788300000", 1, s_cap58 },
	{ "npc_grigori_brother/ally_ok_1.wav", 3.33f, "1948888102789600038848701699960000", 1, s_cap59 }
};
static const TBMGVoiceCaption_t s_cap60[] = { { 0.00f, 6.00f, "My friend, I've been thinking about something." }, { 6.00f, 5.00f, "If there's nothing to do around here, then why are we sitting around?" }, { 11.00f, 4.20f, "Come on, it's time to move, man! React to something!" } };
static const TBMGVoiceCaption_t s_cap61[] = { { 0.00f, 9.26f, "Oh my freaking god! Will you just hurry the fuck up so we can finally get moving?!" } };
static const TBMGVoiceCaption_t s_cap62[] = { { 0.00f, 3.40f, "Come on, man, I don't got all day!" } };
static const TBMGVoiceCaption_t s_cap63[] = { { 0.00f, 6.20f, "Come on, Gordon, we don't got all day! If we sit around, the Combine will find us." }, { 6.50f, 7.20f, "You're seriously gonna still sit there? Come on, man, I'm waiting. I know you're still sitting there." }, { 13.80f, 6.40f, "Lazy ass - keep the fuck moving!" } };
static const TBMGVoiceCaption_t s_cap64[] = { { 0.00f, 3.20f, "Hurry up, Gordon! Come on!" } };
static const TBMGVoiceClip_t s_clips_idle_impatient[] = {
	{ "npc_grigori_brother/impatient.wav", 15.24f, "000000000098820000299733796420589951698975601000000000000000000000054867767598754864889889686642000000000003550000072697653000000099990057998505321100000", 3, s_cap60 },
	{ "npc_grigori_brother/impatient_2.wav", 9.26f, "003456521375756653100007999765767997742462566100075705775005210000000000000000000000000000000", 1, s_cap61 },
	{ "npc_grigori_brother/hurry_up.wav", 3.40f, "0000000799898987777552000000000000", 1, s_cap62 },
	{ "npc_grigori_brother/impatient_crashout.wav", 20.45f, "0000699989986778566647741000178785589427589866132100000000000000000000049879699896389353010000000000048877676700005676730004534796745534322000002675666552100079405411288387421000000000000000000000000000000", 3, s_cap63 },
	{ "npc_grigori_brother/dir_hurry_up_1.wav", 3.20f, "14886696210357795000039798100000", 1, s_cap64 }
};
static const TBMGVoiceCaption_t s_cap65[] = { { 0.00f, 6.70f, "Fuck! I just fucking took a fucking round! Careful, man!" } };
static const TBMGVoiceCaption_t s_cap66[] = { { 0.00f, 5.00f, "Ah, fuck! Jesus, man!" }, { 5.00f, 7.10f, "These fucking assholes are shooting at me - that's all I know!" } };
static const TBMGVoiceClip_t s_clips_injury_general[] = {
	{ "npc_grigori_brother/injury_general_1.wav", 6.70f, "0000009734267605947977752769766540000000039949531000000000000000000", 1, s_cap65 },
	{ "npc_grigori_brother/injury_general_2.wav", 12.12f, "00000017775000000187032000000000059987478885001200000000759999697700000000000004787769752111000000097955310000000000000000", 2, s_cap66 }
};
static const TBMGVoiceCaption_t s_cap67[] = { { 0.00f, 5.50f, "Ow, ow, ow! They just shot me in the hand! I think - I don't know, I might be injured." }, { 5.50f, 4.70f, "Oh wow, I'm being shot at. Get down!" } };
static const TBMGVoiceClip_t s_clips_injury_hand[] = {
	{ "npc_grigori_brother/injury_hand.wav", 10.20f, "000006669579940055867759877544100000004889416999625965410000000000000007997765778558652038468776640000", 2, s_cap67 }
};
static const TBMGVoiceCaption_t s_cap68[] = { { 0.00f, 4.00f, "Ah! I just took a bullet to the head!" }, { 4.00f, 4.30f, "I don't know how I'm still alive, man. This is wild." } };
static const TBMGVoiceClip_t s_clips_injury_head[] = {
	{ "npc_grigori_brother/injury_head.wav", 8.37f, "000000000000009975535646617522243000000899898498856684000099566620000000000000000000", 2, s_cap68 }
};
static const TBMGVoiceCaption_t s_cap69[] = { { 0.00f, 5.00f, "Fuck! Ah, fuck! They fucking shot me in the fucking leg!" }, { 5.00f, 4.60f, "Fuck! Shit! Aaargh!" } };
static const TBMGVoiceClip_t s_clips_injury_leg[] = {
	{ "npc_grigori_brother/injury_leg.wav", 9.67f, "0000000475121677620015616400638665771064886763000000002474030002320000000000067679599899899862100", 2, s_cap69 }
};
static const TBMGVoiceCaption_t s_cap70[] = { { 0.00f, 7.50f, "Ah! It's a zombie! Don't worry, since I have military marine aim, I'll take them down with special bullets." }, { 7.50f, 4.00f, "And don't worry, I think they're the 400-caliber version." }, { 11.50f, 4.00f, "Now come, come my friends, come!" }, { 15.50f, 5.20f, "Since I'll take you down with my... my pickling gun! Hehehe!" } };
static const TBMGVoiceClip_t s_clips_joke_zombies[] = {
	{ "npc_grigori_brother/joke_zombies.wav", 20.70f, "002456663064739999400789971049888847985463587116330000886735654238264430000000000054979531065677198966763200000000047457630005999947716862107965021001540574876788646400006650537674102445400007698777660000000", 4, s_cap70 }
};
static const TBMGVoiceCaption_t s_cap71[] = { { 0.00f, 2.25f, "Keep moving, Gordon!" } };
static const TBMGVoiceCaption_t s_cap72[] = { { 0.00f, 1.83f, "We need to move, now!" } };
static const TBMGVoiceCaption_t s_cap73[] = { { 0.00f, 2.12f, "Quick, Gordon! Move!" } };
static const TBMGVoiceClip_t s_clips_keep_moving[] = {
	{ "npc_grigori_brother/dir_keep_moving_1.wav", 2.25f, "00003993973200167850000", 1, s_cap71 },
	{ "npc_grigori_brother/dir_we_need_to_move_1.wav", 1.83f, "2997889860029970000", 1, s_cap72 },
	{ "npc_grigori_brother/ally_quick_1.wav", 2.12f, "0791025999100298720000", 1, s_cap73 }
};
static const TBMGVoiceCaption_t s_cap74[] = { { 0.00f, 5.42f, "Man, I wish you would stop freaking shooting at me!" } };
static const TBMGVoiceCaption_t s_cap75[] = { { 0.00f, 9.50f, "Ah! Okay, seriously, can you stop freaking shooting at me before I put a bullet in you instead? Thank you!" }, { 11.00f, 7.20f, "Here, I'll make your audio sound worse - AAAAAHHHH! HAHAHAHA!" }, { 18.20f, 5.10f, "There, was that loud? Are you satisfied, stupid player?" } };
static const TBMGVoiceCaption_t s_cap76[] = { { 0.00f, 5.50f, "Ah! I wish you would stop freaking shooting at me!" }, { 5.50f, 5.20f, "I'm gonna fucking shoot you and see how you freaking like it! Huh?" }, { 10.80f, 9.30f, "Ooh, you know how tempting it is for me to just release my nano-bullets?! Kill him! Just kill him! Make him pay!" } };
static const TBMGVoiceCaption_t s_cap77[] = { { 0.00f, 2.21f, "Don't shoot me, Gordon!" } };
static const TBMGVoiceClip_t s_clips_mad_player_shooting[] = {
	{ "npc_grigori_brother/mad_player_shooting.wav", 5.42f, "0000000000009998828985953560275975865466100021000000000", 1, s_cap74 },
	{ "npc_grigori_brother/player_shooting_me_1.wav", 23.36f, "000000479830000000004576623693420004417406957376634300022556874005677246742520693000000009832400000000000000000047575306674586423573200404899999999998877789950000012188787787797888997700052205875555578640045205762577520007423566300000", 3, s_cap75 },
	{ "npc_grigori_brother/player_shooting_me_2.wav", 20.16f, "0000000000000079642000000005724408436453988789860000000000046982463536636543403332000000000000000000135400000002553456730334440000789624030006796479639898860220000455454103603457798204697359854699983000", 3, s_cap76 },
	{ "npc_grigori_brother/ally_dont_shoot_1.wav", 2.21f, "49869983998005899750000", 1, s_cap77 }
};
static const TBMGVoiceCaption_t s_cap78[] = { { 0.00f, 5.00f, "The rise of the times where I just... talk." }, { 5.00f, 5.50f, "I remember Dr. Evil McGee was an evil villain, and he said: Hehehehe!" }, { 10.50f, 5.50f, "'It's time to shoot innocent people for no reason!' Well, that's what he said - but you know what I say?" }, { 16.00f, 7.50f, "I don't believe in doing that. Unless the evil version of me probably decided would do it." }, { 23.50f, 7.50f, "To-dood! That's a word, totally - figured that out right now. Good boy." } };
static const TBMGVoiceCaption_t s_cap79[] = { { 0.00f, 5.00f, "Ah, Mr. Freeman... I love him. I'm actually romantically in a relationship with him right currently." }, { 5.00f, 8.00f, "Secretly, I kind of want to kiss him and make out in bed with him. Like I'm being very honest, I'm not gonna lie, I kinda really like him." }, { 13.00f, 6.50f, "...But now that I think about it..." }, { 19.50f, 9.50f, "Ew, that's gross, man! That's kinda gross, man. I'm gonna move on." } };
static const TBMGVoiceCaption_t s_cap80[] = { { 0.00f, 5.00f, "Hmm... I wish I could kiss the player and own him personally." }, { 5.00f, 5.50f, "But those are bad thoughts and I should probably move on from that." } };
static const TBMGVoiceCaption_t s_cap81[] = { { 0.00f, 7.00f, "You know, I always think the player is a good boy. Don't ask questions, but I always did think that." }, { 7.00f, 7.00f, "You know, if I could personally own him, we would have a romantic relationship with him currently at this current second." }, { 14.00f, 5.50f, "But no... he's gotta be a little bitch sometimes." } };
static const TBMGVoiceCaption_t s_cap82[] = { { 0.00f, 5.50f, "Hmm, I wonder what these walls taste like. Let me try it out..." }, { 5.50f, 4.50f, "*licks wall* Hmm..." }, { 10.00f, 9.00f, "They taste horrible! Absolutely horrible! They taste like dry depression and sad lives being killed." }, { 19.00f, 4.40f, "Well, time to move on to the next wall for no reason!" } };
static const TBMGVoiceCaption_t s_cap83[] = { { 0.00f, 6.50f, "Hmm, I just thought about something. I wonder what would one bullet take to kill one person..." }, { 6.50f, 8.50f, "...but would the bullet also kill another person with the same bullet, and would it have the capability of the 400-caliber bullet?" }, { 15.00f, 4.30f, "You know what, I'm being stupid. I don't know what I'm fucking doing." } };
static const TBMGVoiceCaption_t s_cap84[] = { { 0.00f, 6.50f, "I just thought about reloading. But why did I think about that? Maybe I'm just being stupid..." }, { 6.50f, 7.00f, "But maybe... but maybe..." }, { 13.50f, 4.00f, "Wait - wait a second, hold up! WE'RE BEING ATTACKED!" }, { 17.50f, 6.70f, "Wait, no - I'm just thinking about the skibidi toilet dream that I had like two hours ago. I'm being stupid, I guess." } };
static const TBMGVoiceCaption_t s_cap85[] = { { 0.00f, 8.88f, "I just realized that there's an opening in front of me, and I just breathed it in. It must taste weird, does it?" } };
static const TBMGVoiceCaption_t s_cap86[] = { { 0.00f, 4.50f, "I looked around for you - there's no enemies, we're good." }, { 4.50f, 6.50f, "The room on your left and right are probably fine, but I don't know about this open field, man - I've been worried about it ever since." }, { 11.00f, 4.50f, "And I still dream about that cheese we had last night." }, { 15.50f, 4.50f, "And I'm not talking about my freaking brother - I absolutely despise him." } };
static const TBMGVoiceCaption_t s_cap87[] = { { 0.00f, 8.22f, "The air is clean, the water is blue... I wonder what we can do with the green water." } };
static const TBMGVoiceClip_t s_clips_monologue[] = {
	{ "npc_grigori_brother/monologue_1.wav", 31.56f, "0003456556554546662104465232120000121000000000057977472667995987749855343200002453555000767798967668765848780122453676778785489688593764212300000018860007267749740065799986321000000000047778775654521000379457987927874076764757397000000889650084967956750423420000036410000000000000189309999878630000000000000002000000", 5, s_cap78 },
	{ "npc_grigori_brother/monologue_2.wav", 29.66f, "000025443043327950002764200575044201000000023422650059997499999959759589657685000007898637468960647878714637770000028928959788654549699896764598588888653588598750100000000000000000000178978452200000000000000797403323730000000000000000000000000017764000000000000004643000000000000000000000000000000", 4, s_cap79 },
	{ "npc_grigori_brother/monologue_3.wav", 10.67f, "00000079876651100554627471548896996432340000007556640004967880673892768996752100000000000000000000000000000", 2, s_cap80 },
	{ "npc_grigori_brother/monologue_4.wav", 19.65f, "00000000000445620005996076627885664011000000387217579687897571420000000000000299765627174332330000008898789995578745444546878634622000000000000000633200000000000000006686999858516301775531000000000", 3, s_cap81 },
	{ "npc_grigori_brother/monologue_5.wav", 23.41f, "0000000000000000069889994979978697998253020010000078787500003232412110000000300007987654201000100100053625765100015257576975035698838578763440200000000000004023555300000007976500420010000000000000000070788977793798317766431000000000000", 4, s_cap82 },
	{ "npc_grigori_brother/monologue_6.wav", 19.31f, "00000000000065442324044442200000000017897902093891989899898384727899783972668967483727139764131300000864757620029997976757677776700476979668640100000000000000698848874644774544300343211000000000", 3, s_cap83 },
	{ "npc_grigori_brother/monologue_7.wav", 24.28f, "000000042602555500003344100000077788474300000000000000000000000799964662122000000077519987352000000000000004564100000000000000000000000000084000976771089850057788345300000069699970799501487388986537847748998775524320200000084874874540000000000", 4, s_cap84 },
	{ "npc_grigori_brother/monologue_8.wav", 8.88f, "00000007675976530000001596978385873567820047897505769606622000000000000006956778305200000", 1, s_cap85 },
	{ "npc_grigori_brother/monologue_9.wav", 20.02f, "010004783676055650007768576884006461710007950029997978717997857066565020000000000057789767868596999402899988866252100000177386389677458876735414514200000000000000007875667855587666600047466311000000000", 4, s_cap86 },
	{ "npc_grigori_brother/monologue_10.wav", 8.22f, "00000000000002065562585301699988456764004777867656797699378862200000000000000000200", 1, s_cap87 }
};
static const TBMGVoiceCaption_t s_cap88[] = { { 0.00f, 2.26f, "Hmm. I wonder about something." } };
static const TBMGVoiceCaption_t s_cap89[] = { { 0.00f, 3.16f, "I wonder what the air taste like." } };
static const TBMGVoiceCaption_t s_cap90[] = { { 0.00f, 1.77f, "Time to move on, Gordon." } };
static const TBMGVoiceCaption_t s_cap91[] = { { 0.00f, 3.25f, "The water is blue. The air is clean." } };
static const TBMGVoiceCaption_t s_cap92[] = { { 0.00f, 5.49f, "I had a weird dream. A really weird dream." } };
static const TBMGVoiceClip_t s_clips_monologue_short[] = {
	{ "npc_grigori_brother/idle_think_1.wav", 2.26f, "38767993757758991310000", 1, s_cap88 },
	{ "npc_grigori_brother/idle_taste_1.wav", 3.16f, "19416578608766349787684694730000", 1, s_cap89 },
	{ "npc_grigori_brother/idle_time_1.wav", 1.77f, "018999930279980000", 1, s_cap90 },
	{ "npc_grigori_brother/idle_water_1.wav", 3.25f, "021168997735665100227768359840000", 1, s_cap91 },
	{ "npc_grigori_brother/idle_dream_1.wav", 5.49f, "2976689479973107847848990006893597839994204774856996000", 1, s_cap92 }
};
static const TBMGVoiceCaption_t s_cap93[] = { { 0.00f, 5.50f, "Mr. Freeman! I need your attention! Come over here!" }, { 5.50f, 9.50f, "I seem to be a little stuck. Um, it would be nice if you, you know, pick me up and get me unstuck, man?" }, { 15.00f, 4.50f, "Um... please don't hurt me." } };
static const TBMGVoiceCaption_t s_cap94[] = { { 0.00f, 4.26f, "Gordon, I'm stuck. Help me!" } };
static const TBMGVoiceClip_t s_clips_npc_stuck[] = {
	{ "npc_grigori_brother/npc_stuck.wav", 19.78f, "000000000097331100000000000049765033500000007976763000000000006769979988634201010006899520088868662996520012100000007719641100000000999842400000000210000000000002210000002843100000000000010000000000", 3, s_cap93 },
	{ "npc_grigori_brother/ally_stuck_1.wav", 4.26f, "1366610166255893833130000000653327772130000", 1, s_cap94 }
};
static const TBMGVoiceCaption_t s_cap95[] = { { 0.00f, 5.40f, "Whoa, whoa, whoa! Don't aim that gun at me, or I might have to shoot you! I'm just joking, I won't." }, { 5.50f, 5.50f, "But seriously, I don't think I like the feeling of you pointing a gun at me." } };
static const TBMGVoiceCaption_t s_cap96[] = { { 0.00f, 3.29f, "Don't point that gun at me!" } };
static const TBMGVoiceClip_t s_clips_player_aiming_at_me[] = {
	{ "npc_grigori_brother/player_pointing_gun.wav", 11.09f, "000000038979989999455334043033000044452342430000064395555322000058583434643555450545344554374440000000000034422", 2, s_cap95 },
	{ "npc_grigori_brother/ally_point_1.wav", 3.29f, "147206930176186005668507347651000", 1, s_cap96 }
};
static const TBMGVoiceCaption_t s_cap97[] = { { 0.00f, 6.00f, "Well... I wonder where this man is. I'm still thinking about him." }, { 6.00f, 5.00f, "Ah! There you are! Finally! I was wondering where you were." }, { 11.00f, 8.00f, "Don't worry, Gordon, I was just up here somewhere, in this void that we're in." }, { 19.00f, 5.00f, "Well, don't worry about me, I'm only here for you." }, { 24.00f, 6.50f, "Now, where's this Combine or enemies we're looking for, friend?" } };
static const TBMGVoiceCaption_t s_cap98[] = { { 0.00f, 5.80f, "Ah, Mr. Freeman, you're back! Oh, I haven't seen you in a while." }, { 5.80f, 5.40f, "I was starting to think you were dead, Mr. Freeman. It's okay, at least you're here - that's the only thing that matters." }, { 11.40f, 4.50f, "But Jesus, man, you gotta be more careful!" } };
static const TBMGVoiceCaption_t s_cap99[] = { { 0.00f, 2.37f, "Ah, there you are, Gordon!" } };
static const TBMGVoiceClip_t s_clips_player_found[] = {
	{ "npc_grigori_brother/spots_player.wav", 30.55f, "000000000008987504000000086999996356551000218765320000000000000000002784203775531000035630000029949986111000007887334430002564163141032000000000033000000000002982040055976220000000000000069877000488522100000005699897588510000000000000678202984855899889605796676141850000100000000000000000000000000000000000", 5, s_cap97 },
	{ "npc_grigori_brother/spots_player_2.wav", 15.94f, "0001642325778634754328765495422499864553669899810000475262244032101020232322366300025634335201057355554028835545356530000000000392377333677400299658862672200000", 3, s_cap98 },
	{ "npc_grigori_brother/ally_found_1.wav", 2.37f, "089630089665200257870000", 1, s_cap99 }
};
static const TBMGVoiceCaption_t s_cap100[] = { { 0.00f, 4.00f, "Oh my god, you have to be the most stupidest person I've ever seen!" }, { 4.00f, 4.40f, "Just hit him already! He's point blank, you idiot!" } };
static const TBMGVoiceCaption_t s_cap101[] = { { 0.00f, 6.80f, "Are you freaking stupid? He's literally right there in front of you! How in the world are you missing?" }, { 7.00f, 7.00f, "I don't know, but I'm gonna start thinking that you're stupid." }, { 14.00f, 7.80f, "So I'm gonna need to start thinking that you're better, or you might - you might kill him! So keep aiming the right direction!" } };
static const TBMGVoiceCaption_t s_cap102[] = { { 0.00f, 9.50f, "Are you this stupid, man? I am sitting here watching you shoot at this person - or entity, or foreign creature - with horrible accuracy!" }, { 9.50f, 6.30f, "Just kill them already!" } };
static const TBMGVoiceCaption_t s_cap103[] = { { 0.00f, 4.56f, "That was stupid, Gordon. Really stupid." } };
static const TBMGVoiceClip_t s_clips_player_horrible_aim[] = {
	{ "npc_grigori_brother/horrible_aim_1.wav", 8.47f, "0000599889748236652044404233520320000382059979973101840780026520052687500000000000000", 2, s_cap100 },
	{ "npc_grigori_brother/horrible_aim_2.wav", 21.85f, "000789815443164851004055432533321120000003797420003456865314454624200000045862000005665767554444234222222010077673000012333320420222333789840005444400023200124333462443002331444300003996999000374128946899702899399555400", 3, s_cap101 },
	{ "npc_grigori_brother/horrible_aim_3.wav", 15.87f, "000000000000000598975720536666400000078642332330000058423413442122022000006553255043044153322000000034025897969788360000000490289989995200000000000000000000000", 2, s_cap102 },
	{ "npc_grigori_brother/ally_stupid_1.wav", 4.56f, "0452019988469543397960047883000786644194960000", 1, s_cap103 }
};
static const TBMGVoiceCaption_t s_cap104[] = { { 0.00f, 6.00f, "Well, Gordon, it's been a long time since I've seen you." }, { 6.00f, 6.00f, "You've disappeared - I haven't found you in 38 minutes! Where the hell did you go?" }, { 12.00f, 5.00f, "I was starting to worry this was a simulation, but maybe I am." }, { 17.00f, 6.50f, "You know, we don't have all time, Gordon. The Combine will find us if you take too long, so watch yourself!" }, { 23.50f, 7.00f, "Conflicting with the inspires is the one who fires! Hahaha!" } };
static const TBMGVoiceClip_t s_clips_player_long_absence[] = {
	{ "npc_grigori_brother/where_have_you_been.wav", 30.51f, "000001773320000000000000420566763532200001000000016988737884056770005786978878499999029988344031000098897549873310000000000994999999594774678552007685653442000000006663000299878736651123000000046898755367726967145642000192000792701000000000003939175306403300000006553785451661795789798568846401552221200000", 5, s_cap104 }
};
static const TBMGVoiceCaption_t s_cap105[] = { { 0.00f, 6.50f, "Well, man, I haven't seen a single player around here in a while. I wonder if he's okay." }, { 6.50f, 4.00f, "Well, I'm still looking for him." }, { 10.50f, 7.30f, "Well, I hope he hasn't betrayed me and joined the Combine. It would be horrible if he did." } };
static const TBMGVoiceCaption_t s_cap106[] = { { 0.00f, 1.95f, "Where are you, Gordon?" } };
static const TBMGVoiceClip_t s_clips_player_missing[] = {
	{ "npc_grigori_brother/wonders_where_player.wav", 17.82f, "00000000049975098996748809809966431000000000000049989641420000000000000000001965763212100000000000002341000001774821238430001441000000568514542010000098531897000258000210000000000", 3, s_cap105 },
	{ "npc_grigori_brother/ally_where_1.wav", 1.95f, "02894689800289960000", 1, s_cap106 }
};
static const TBMGVoiceCaption_t s_cap107[] = { { 0.00f, 5.50f, "You know, you might have shot me. I would love to shoot you down..." }, { 5.50f, 6.00f, "...but surprisingly I don't feel like it. That's why I didn't shoot you down." }, { 11.50f, 6.50f, "I just yelled that, um, you know, so everyone would shoot you down, but it sadly did not work." }, { 18.00f, 6.00f, "I think they like you too much. I think they're in a romantic relationship with you - in bed, personally!" }, { 24.00f, 5.50f, "YEEEAAAHHH!" } };
static const TBMGVoiceClip_t s_clips_player_shot_followup[] = {
	{ "npc_grigori_brother/player_shot_followup.wav", 29.51f, "00000000000089889710006654331000000000065788525535456300000001000000425634424632653215006316546332123200000000000000000000006664076453001100000000098768888524533433000004356563330000000000006768624020000000000000566898986647756564264003542762004645740000356567899999999999999978752000000000000000", 5, s_cap107 }
};
static const TBMGVoiceCaption_t s_cap108[] = { { 0.00f, 2.78f, "We're good. No enemies, Gordon." } };
static const TBMGVoiceClip_t s_clips_post_combat[] = {
	{ "npc_grigori_brother/ally_clear_1.wav", 2.78f, "0096939400077997110269980000", 1, s_cap108 }
};
static const TBMGVoiceCaption_t s_cap109[] = { { 0.00f, 5.50f, "Ah, Gordon, that's a barnacle! Watch out!" }, { 5.50f, 5.50f, "If they grab you, they'll tickle your buns - in bed, personally!" }, { 11.00f, 7.50f, "And, um, Thomas McGee most likely got injured by one of those, so you wanna watch out, man." }, { 18.50f, 7.50f, "So get the fuck down! And don't tickle their buns, because their buns are ticklish." }, { 26.00f, 8.80f, "And they will touch your buns personally in bed - and I've seen it happen multiple times!" } };
static const TBMGVoiceCaption_t s_cap110[] = { { 0.00f, 3.04f, "Barnacle! Watch your head!" } };
static const TBMGVoiceClip_t s_clips_react_barnacle[] = {
	{ "npc_grigori_brother/react_barnacle.wav", 34.86f, "0000000476466730055655313200000672342420000063867395886866200037685991877300008984076244000274554000004552267670008750554221231000004650000000588954745892888654233200000069989999971632000000000027625445824653000000000004200000009999999875589899416386958824501131000000589994748667965756673200655156234200104776776658874433320000000000000042000000000", 5, s_cap109 },
	{ "npc_grigori_brother/ally_barnacle_1.wav", 3.04f, "3584333000005943554448740000000", 1, s_cap110 }
};
static const TBMGVoiceCaption_t s_cap111[] = { { 0.00f, 5.50f, "Ah, it's a fellow Resistance member! Finally, something that isn't hostile for once." }, { 5.50f, 6.10f, "Oh right, I forgot - these people are stupid, and they don't think." } };
static const TBMGVoiceClip_t s_clips_react_civilian[] = {
	{ "npc_grigori_brother/react_civilian.wav", 11.65f, "000000388567999927787656774376949676716110000000000000899977267408485623121000000000998165000000000000000000000000000", 2, s_cap111 }
};
static const TBMGVoiceCaption_t s_cap112[] = { { 0.00f, 2.97f, "Combine! Watch out, Gordon!" } };
static const TBMGVoiceClip_t s_clips_react_combine[] = {
	{ "npc_grigori_brother/ally_combine_1.wav", 2.97f, "139974330002991477700258870000", 1, s_cap112 }
};
static const TBMGVoiceCaption_t s_cap113[] = { { 0.00f, 4.50f, "It's a gunship! Get the fuck down, everyone!" } };
static const TBMGVoiceCaption_t s_cap114[] = { { 0.00f, 3.12f, "Gunship! Get to cover!" } };
static const TBMGVoiceClip_t s_clips_react_gunship[] = {
	{ "npc_grigori_brother/react_gunship.wav", 4.50f, "0035364787675530000684853185198997998825310000", 1, s_cap113 },
	{ "npc_grigori_brother/ally_gunship_1.wav", 3.12f, "23899778170000394695462359610000", 1, s_cap114 }
};
static const TBMGVoiceCaption_t s_cap115[] = { { 0.00f, 7.42f, "HEADCRABS! INCOMING! Open fire, everyone!" } };
static const TBMGVoiceClip_t s_clips_react_headcrab[] = {
	{ "npc_grigori_brother/react_headcrab.wav", 7.42f, "000004795579877630100000057775989875200000000049567567752100000000000000000", 1, s_cap115 }
};
static const TBMGVoiceCaption_t s_cap116[] = { { 0.00f, 6.72f, "It's the kibblings - or also called the Manhacks! They're coming!" } };
static const TBMGVoiceClip_t s_clips_react_manhacks[] = {
	{ "npc_grigori_brother/react_manhacks.wav", 6.72f, "00000514567777980000688676979998885210002954866541000000000000000000", 1, s_cap116 }
};
static const TBMGVoiceCaption_t s_cap117[] = { { 0.00f, 6.70f, "MCPD! We gotta get the heck out of here! They're coming for us!" } };
static const TBMGVoiceClip_t s_clips_react_metrocop[] = {
	{ "npc_grigori_brother/react_metrocop.wav", 6.70f, "0000000000000009946555466000088866668489799014837944554300001012000", 1, s_cap117 }
};
static const TBMGVoiceCaption_t s_cap118[] = { { 0.00f, 5.00f, "Ah, Mr. Freeman! My brother over here... um, he's kinda nice." }, { 5.00f, 5.00f, "He doesn't talk that much - he talks repeatedly, constantly." }, { 10.00f, 4.00f, "Why the hell did you put me with this man?" }, { 14.00f, 6.20f, "You know, I moved away from this man for a specific reason. And I still don't understand why you put me next to him." } };
static const TBMGVoiceCaption_t s_cap119[] = { { 0.00f, 6.00f, "This is supposed to be my brother? Ah, hell, fuck him! Jeez, he's weird." }, { 6.00f, 6.50f, "You could've put me anywhere else and you gotta put me with this guy? Something wrong with you, man, something wrong with you." }, { 12.50f, 6.00f, "I'm gonna crash out at you in bed personally..." }, { 18.50f, 5.30f, "...and touch the guts personally. Hehehe!" } };
static const TBMGVoiceClip_t s_clips_react_monk[] = {
	{ "npc_grigori_brother/react_monk_1.wav", 20.25f, "00000000048763101000000000095385410122000000038995000493667663100369889681898464705231230000036895376229767657673630000000000000006989949959779546469433300000000002243554426585879810552003310000000000000", 4, s_cap118 },
	{ "npc_grigori_brother/react_monk_2.wav", 23.79f, "0000006779595765446600000576535799704312220000001699399696200000000000008678468998527848961301000000000178888379981364764100000000000000000996998758410357546878978676534210000000000000000405300000543104300120000000000006887673421000000000", 4, s_cap119 }
};
static const TBMGVoiceCaption_t s_cap120[] = { { 0.00f, 2.25f, "Zombie! Watch out!" } };
static const TBMGVoiceClip_t s_clips_react_zombie[] = {
	{ "npc_grigori_brother/ally_zombie_1.wav", 2.25f, "22689851000695167830000", 1, s_cap120 }
};
static const TBMGVoiceCaption_t s_cap121[] = { { 0.00f, 5.57f, "Ah, it's the player, guys! He's okay - I thought he died!" } };
static const TBMGVoiceCaption_t s_cap122[] = { { 0.00f, 3.28f, "You're alive, Gordon! Thank god!" } };
static const TBMGVoiceClip_t s_clips_relieved_player_alive[] = {
	{ "npc_grigori_brother/relieved_player_alive.wav", 5.57f, "00000000003985456689699943477959888364753200000000000000", 1, s_cap121 },
	{ "npc_grigori_brother/ally_alive_1.wav", 3.28f, "279575996101589920009831799740000", 1, s_cap122 }
};
static const TBMGVoiceCaption_t s_cap123[] = { { 0.00f, 7.50f, "Ah, Mr. Freeman! You need to reload your weapon! I'm just reminding you, friend, since I like you." }, { 7.50f, 5.50f, "Not in a romantic way, you son of a bitch! Mind your own fucking business!" }, { 13.00f, 3.00f, "And I'm way better than you!" } };
static const TBMGVoiceCaption_t s_cap124[] = { { 0.00f, 2.87f, "Reload, Gordon! Reload your weapon!" } };
static const TBMGVoiceClip_t s_clips_reload_reminder[] = {
	{ "npc_grigori_brother/remind_reload.wav", 16.00f, "0000000577765464312331000001995779653222100000028973786436202214000003776410000000000009787854443000000757735010000000699926396652000000000000000878957777971100", 3, s_cap123 },
	{ "npc_grigori_brother/ally_reload_1.wav", 2.87f, "27785102689600049995531330000", 1, s_cap124 }
};
static const TBMGVoiceCaption_t s_cap125[] = { { 0.00f, 5.53f, "What did you just say to me? Shut the fuck up, man!" } };
static const TBMGVoiceClip_t s_clips_respond_npc[] = {
	{ "npc_grigori_brother/respond_npc.wav", 5.53f, "00000000000000799973335600000380642310000000000000000000", 1, s_cap125 }
};
static const TBMGVoiceCaption_t s_cap126[] = { { 0.00f, 5.50f, "Yes! You've decided to come closer. I needed you for something." }, { 5.50f, 5.00f, "Well, I kinda need to ask you a question, player." }, { 10.50f, 6.50f, "Since you're the only one around here, I really have a question for you, and I've been thinking about it for a long time." }, { 17.50f, 5.50f, "So... can I help you?" } };
static const TBMGVoiceClip_t s_clips_spawn_prompt[] = {
	{ "npc_grigori_brother/wants_help_question.wav", 28.49f, "000000499999750310000597658666464332010000001696641332200000155400006278868585026549669414012111000000896989999976774776015629988867272031444000000576856887939878773420000000000003754100000000000256331000000000000000000000000000000000000000000000000000000000000000000000000000000000000", 4, s_cap126 }
};
static const TBMGVoiceCaption_t s_cap127[] = { { 0.00f, 2.97f, "Get to cover, Gordon!" } };
static const TBMGVoiceClip_t s_clips_take_cover[] = {
	{ "npc_grigori_brother/ally_cover_1.wav", 2.97f, "510097972993652388700258870000", 1, s_cap127 }
};
static const TBMGVoiceCaption_t s_cap128[] = { { 0.00f, 2.34f, "Stop! Wait here." } };
static const TBMGVoiceCaption_t s_cap129[] = { { 0.00f, 2.47f, "Hold on, Gordon. Wait." } };
static const TBMGVoiceClip_t s_clips_wait_here[] = {
	{ "npc_grigori_brother/dir_wait_here_1.wav", 2.34f, "244930008931048884140000", 1, s_cap128 },
	{ "npc_grigori_brother/ally_hold_1.wav", 2.47f, "0077467556542000951003000", 1, s_cap129 }
};
static const TBMGVoiceCategory_t s_TBMGBrotherVoice[] = {
	{ "ask_hostiles", 2, s_clips_ask_hostiles },
	{ "bullet_ground", 1, s_clips_bullet_ground },
	{ "bullet_sky", 1, s_clips_bullet_sky },
	{ "bullet_under_fire", 3, s_clips_bullet_under_fire },
	{ "bullet_unknown", 1, s_clips_bullet_unknown },
	{ "careful", 2, s_clips_careful },
	{ "catching_up", 3, s_clips_catching_up },
	{ "combat_pain", 2, s_clips_combat_pain },
	{ "combat_taunt", 3, s_clips_combat_taunt },
	{ "dir_ahead", 2, s_clips_dir_ahead },
	{ "dir_back", 1, s_clips_dir_back },
	{ "dir_down", 1, s_clips_dir_down },
	{ "dir_here", 2, s_clips_dir_here },
	{ "dir_left", 3, s_clips_dir_left },
	{ "dir_right", 3, s_clips_dir_right },
	{ "dir_there", 1, s_clips_dir_there },
	{ "dir_up", 1, s_clips_dir_up },
	{ "enemies_spotted", 4, s_clips_enemies_spotted },
	{ "escaped_combine", 1, s_clips_escaped_combine },
	{ "explosive_danger", 2, s_clips_explosive_danger },
	{ "fire_danger", 2, s_clips_fire_danger },
	{ "follow_accepted", 2, s_clips_follow_accepted },
	{ "follow_declined", 1, s_clips_follow_declined },
	{ "follow_me", 2, s_clips_follow_me },
	{ "good_shot", 2, s_clips_good_shot },
	{ "grenade_aftermath", 1, s_clips_grenade_aftermath },
	{ "grenade_danger", 4, s_clips_grenade_danger },
	{ "heard_something", 1, s_clips_heard_something },
	{ "hostile_jokes", 1, s_clips_hostile_jokes },
	{ "idle_friendly", 5, s_clips_idle_friendly },
	{ "idle_impatient", 5, s_clips_idle_impatient },
	{ "injury_general", 2, s_clips_injury_general },
	{ "injury_hand", 1, s_clips_injury_hand },
	{ "injury_head", 1, s_clips_injury_head },
	{ "injury_leg", 1, s_clips_injury_leg },
	{ "joke_zombies", 1, s_clips_joke_zombies },
	{ "keep_moving", 3, s_clips_keep_moving },
	{ "mad_player_shooting", 4, s_clips_mad_player_shooting },
	{ "monologue", 10, s_clips_monologue },
	{ "monologue_short", 5, s_clips_monologue_short },
	{ "npc_stuck", 2, s_clips_npc_stuck },
	{ "player_aiming_at_me", 2, s_clips_player_aiming_at_me },
	{ "player_found", 3, s_clips_player_found },
	{ "player_horrible_aim", 4, s_clips_player_horrible_aim },
	{ "player_long_absence", 1, s_clips_player_long_absence },
	{ "player_missing", 2, s_clips_player_missing },
	{ "player_shot_followup", 1, s_clips_player_shot_followup },
	{ "post_combat", 1, s_clips_post_combat },
	{ "react_barnacle", 2, s_clips_react_barnacle },
	{ "react_civilian", 1, s_clips_react_civilian },
	{ "react_combine", 1, s_clips_react_combine },
	{ "react_gunship", 2, s_clips_react_gunship },
	{ "react_headcrab", 1, s_clips_react_headcrab },
	{ "react_manhacks", 1, s_clips_react_manhacks },
	{ "react_metrocop", 1, s_clips_react_metrocop },
	{ "react_monk", 2, s_clips_react_monk },
	{ "react_zombie", 1, s_clips_react_zombie },
	{ "relieved_player_alive", 2, s_clips_relieved_player_alive },
	{ "reload_reminder", 2, s_clips_reload_reminder },
	{ "respond_npc", 1, s_clips_respond_npc },
	{ "spawn_prompt", 1, s_clips_spawn_prompt },
	{ "take_cover", 1, s_clips_take_cover },
	{ "wait_here", 2, s_clips_wait_here }
};
