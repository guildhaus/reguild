/* ai.h's character record (ai_Chars) for the units that read characters without the
   rest of ai.h (he.c): types only. ai.h includes it. */
#ifndef AI_CHAR_H
#define AI_CHAR_H
#include "ai_bld.h"   /* AIBLD */
#include "ai_types.h" /* AIJOB */

typedef struct
    AIARG { /* 0x18 bytes, what a decide callback fills for its execute callback (am.h; AICHAR.arg1 / arg2) */
  unsigned char kind; /* 0x00 */
  char pad01[3];
  union {
    int ref; /* 0x04, what the kind refers to: a building id, an item, a character's netId (kind 7) */
    struct D3OBJECT
        *plot; /* 0x04, kind 0xc: the building site object (ai_PickBuildSite) */
  };
  unsigned int
      arg; /* 0x08, a second value of the kind: a count (kind 7 at 0x4a8ad0: 1..5), -1 = none */
  int ref2; /* 0x0c, a second reference: a character's netId (the helper at 0x4ab3e0, the sender msg.fromId) */
  int arg2; /* 0x10, a third value of the kind, passed on in the action's message (msg.arg[3] at 0x48ff40): a count (0x4a9030: graves), a step */
  float
      fvalue; /* 0x14, a float value of the kind: the share 0..1 of a money amount to use (0x4a.. callbacks scale by it), a weight factor, a count */
} AIARG;

/* AICHAR.kind, what a character is (gm_CreateCharacter). 5 / 6 / 7 are the dynasty heads with a player record;
   the creation kinds marked "becomes" are only passed to the creators */
#define AICHAR_WORKER 0     /* a plain worker or inhabitant: a building's title, no job */
#define AICHAR_FOREMAN 1    /* an employee who runs a building's job for its owner (hired with its second title and a job) */
#define AICHAR_MASTER 2     /* a computer-run business owner (hired with a job, then given the building) */
#define AICHAR_CITIZEN 3    /* a citizen without a business: holds or seeks offices, paid wages, never buys or builds */
#define AICHAR_FOUNDER 4    /* a computer-run entrepreneur: founds the businesses the town lacks (he_SpawnFounders); also
                               an heir who takes over a dead owner's buildings. Ranked with the players */
#define AICHAR_COMPUTER 5  /* a computer player */
#define AICHAR_PLAYER 6    /* the player of this machine (the named character its own message created) */
#define AICHAR_NETPLAYER 7 /* another machine's player in a network game */
#define AICHAR_CHILD 8     /* a child born to a couple; AICHAR_CITIZEN when grown up without its parents */
#define AICHAR_GAMBLER 10   /* a stand-in of the games of chance (the bank made at the start, the poker opponents, the dice duel's
                              computer side); never hurt (gm_AddHealth) */
#define AICHAR_FIRST_SPECIAL 10 /* the kinds below it live a normal day (gm_DailyCharacters); the town's staff from it on */
#define AICHAR_GUARD 0xb   /* the eight town guards (ai_KindBChars), armed with a dagger at the start */
#define AICHAR_JUDGE 0xc   /* the two judges, Catholic and Protestant (ai_JudgeCatholic / ai_JudgeProtestant) */
#define AICHAR_SPAWNED 0xd  /* an event's extra (message 0x49, cm_ExSpawnCharacter): every spawn kind becomes it */
#define AICHAR_SPAWN_CARRIER 0xe /* spawn kind of an event's carrier ("PEST", "DunkleEcke") */
#define AICHAR_DEAD 0xf     /* dead, the record kept (gm_KillSpieler); its slot is reused when no other is free */
#define AICHAR_NEW_AVATAR 0x10     /* from a free avatar record (gv_AllocAvatar); becomes AICHAR_CITIZEN */
#define AICHAR_SPAWN_SPY 0x11 /* spawn kind of a spy or thug ("SPIONAGE", "PRUEGEL"): the spy heads */
#define AICHAR_NEW_APPLICANT 0x13  /* an office applicant (amt_InitApplicant); becomes AICHAR_CITIZEN */
#define AICHAR_UNDEAD 0x14 /* a dead person raised from a grave (gv_RaiseDead), decays daily */
#define AICHAR_NEW_HISTEVENT 0x15  /* the character of a historical event (hmt_Create); becomes AICHAR_CITIZEN */
#define AICHAR_NEW_HISTPERSON 0x16 /* a historical person (hmt_Create); becomes AICHAR_CITIZEN */
/* a human player's kind (AICHAR_PLAYER or AICHAR_NETPLAYER, tested in that order) */
#define AICHAR_IS_HUMAN(k) ((k) == AICHAR_PLAYER || (k) == AICHAR_NETPLAYER)

/* AICHAR.flags1c8 bits; 1, 2, 0x10 and 0x20 are not named yet. main_BeginPlayerRound clears the round ones
   (all but 0xe0874703) */
#define AI_CHF_STAFF_CHECKED 4     /* a master looked for free thieves / staff this round (ai_CheckFreeThieves) */
#define AI_CHF_MASTER_DONE 8       /* a master's once-a-round buy or step is done (ai_BuySlots, ai_CalcMeisterBank) */
#define AI_CHF_MEDICUS 0x40        /* paid the medicus (ai_MedicusHandler, ord_MedicusOrder) */
#define AI_CHF_EXPEL_USED 0x80     /* the office's worker expulsion used (ai_ExpelWorkerWindow) */
#define AI_CHF_BLACKMAILER 0x100   /* runs a blackmail (he_AllocBlackmail, partner1) */
#define AI_CHF_BLACKMAILED 0x200   /* is blackmailed (he_AllocBlackmail, partner2) */
#define AI_CHF_QUARREL 0x400       /* in a quarrel: insulted / challenged to a duel (he_AllocInsult) */
#define AI_CHF_SENT_HOME 0x800     /* sent home this evening (he_RunRoutine) */
#define AI_CHF_SENT_TO_WORK 0x1000 /* sent to work this morning (he_RunRoutine; he_StepWalk holds one by clearing it) */
#define AI_CHF_HIRED 0x2000        /* an applicant already taken (gm_FindApplicant) */
#define AI_CHF_CITIZENSHIP_DUE 0x4000 /* the next rank needs the citizenship (gv_CheckRankUp, ai_DecideCitizenship) */
#define AI_CHF_HEARING_USED 0x8000    /* the office's hearing used (ai_HearingWindow) */
#define AI_CHF_STUDY_OFFERED 0x10000  /* a child with a study offered (ai_ExecuteStudy, ai_UniversityWindow) */
#define AI_CHF_BARD_SONG 0x20000      /* heard the bard's song (hmt_ApplyRecord; he_RunBard clears it) */
#define AI_CHF_COURTING 0x40000       /* in a courtship (he_RunCourtship; the wedding clears it) */
#define AI_CHF_LAW1_USED 0x80000      /* the office's first law change used (ord_LawOrder) */
#define AI_CHF_LAW2_USED 0x100000     /* the office's second law change used (ord_LawOrder2) */
#define AI_CHF_DISMISS_USED 0x200000  /* the office's dismissal used (ai_DismissOfficeAsk) */
#define AI_CHF_EMBEZZLE_USED 0x400000 /* the office's misappropriation used (ai_MisappropriationWindow) */
#define AI_CHF_KEPT 0x800000          /* has a keeper (he_StartLover / he_RunLover); also set on starting anew */
#define AI_CHF_BUILT 0x1000000        /* built a building (ai_ExecBuildBuilding; ai_DecideBuildBusiness) */
#define AI_CHF_STAMMTISCH 0x2000000   /* made a regulars' table decision (ai_ExecuteStammtisch) */
#define AI_CHF_MAYOR_PRICE 0x4000000  /* the mayor's price power used (amt_ExecutePriceMessage) */
#define AI_CHF_MAYOR_SHARE 0x8000000  /* the mayor's share power used (amt_ExecuteShareMessage) */
#define AI_CHF_MAYOR_POWER 0x10000000 /* the mayor's third power used (amt_ExecuteMayorPowerMessage) */
#define AI_CHF_FOUGHT 0x20000000      /* fought (cm_Attack, cm_RunCutOrders; cm_FightWeaponLoss clears it) */
#define AI_CHF_WALKING 0x40000000     /* on a walk through town (he_FillWalkSlot / he_StepWalkSlot) */
#define AI_CHF_TITLE_TOLD 0x80000000  /* told that the title period is served (he_RunTitleDue) */

/* AICHAR.flags1cc bits; 1, 2, 0x40 .. 0x100, 0x4000 .. 0x10000 and 0x80000000 are not named yet. main_BeginPlayerRound
   clears the round ones (all but 0x3d31ffc7) */
#define AI_CHF2_ALCHEMIST 4             /* an alchemist (ahm_CreateAlchemist; ahm_HasRecord) */
#define AI_CHF2_BLOODFEUD_USED 8        /* called a blood feud (ai_ExecBlutrache, ai_BloodRevengeWindow) */
#define AI_CHF2_CURSE_USED 0x10         /* cursed somebody (ai_ExecVerfluchen, ai_CurseWindow) */
#define AI_CHF2_HOMAGE_USED 0x20        /* paid homage (ai_ExecEhrerbietung, ai_HomageWindow) */
#define AI_CHF2_OFFICE23 0x200          /* holds the office kind 0x23 (amt_ExecuteOfficeMessage; +0.5 on skill 3) */
#define AI_CHF2_OFFICE24 0x400          /* holds the office kind 0x24 (+0.5 on skill 4) */
#define AI_CHF2_OFFICE25 0x800          /* holds the office kind 0x25 (+0.5 on skill 2) */
#define AI_CHF2_HISTEVENT 0x1000        /* the historical event character (hmt_Create) */
#define AI_CHF2_HISTPERSON 0x2000       /* the historical person character (hmt_Create) */
#define AI_CHF2_CHAT_HELD 0x20000       /* held a chat at the tailor's (ai_TailorChatWindow) */
#define AI_CHF2_DISMISSAL_USED 0x40000  /* had an office holder dismissed (ai_DismissalHandler) */
#define AI_CHF2_INTERROGATED 0x80000    /* held an interrogation (ai_Interrogate) */
#define AI_CHF2_DRAIN_AP3 0x100000      /* loses 3 action points next round (ai_UseGoodDrainActionPoints) */
#define AI_CHF2_DRAIN_AP8 0x200000      /* the same of ai_UseGoodDrainActionPoints8 */
#define AI_CHF2_DISTRUST 0x400000       /* costs a candidate 0.2 trust (ai_UseGoodDistrust; aip.c) */
#define AI_CHF2_SEANCE_HELD 0x800000    /* held a seance (ai_GraveSeance) */
#define AI_CHF2_PROMOTION 0x1000000     /* a promotion event runs (he_AllocPromotion / he_RunPromotion) */
#define AI_CHF2_DARK_CORNER 0x2000000   /* bought the dark corner (ai_ExecuteDarkCorner) */
#define AI_CHF2_ALCHEMY_USED 0x40000000 /* used the alchemy items (ai_ExecUseAlchemyItems) */

/* AICHAR.flags1e8 bits. ai_RollCharFlags draws 2 / 4 / 8 / 0x10 every day for the citizens (kind 3): a citizen
   without the bit leaves the actions it gates alone */
#define AI_CHF3_ROLLED 1               /* always set by the roll (and at creation for the kinds 3 / 0x10 / 0x13) */
#define AI_CHF3_MAY_FOUL 2             /* the bribe, sabotage, beat-up and the training of skill 2 */
#define AI_CHF3_MAY_DEFAME 4           /* the threat, pamphlets, denunciation and the training of skill 4 */
#define AI_CHF3_MAY_TRAIN3 8           /* the training of skill 3 */
#define AI_CHF3_PAMPHLETS 0x100        /* spread pamphlets (ai_ExecutePamphlets): ai_DecidePamphlets 1 in 4 */
#define AI_CHF3_DENOUNCED 0x200        /* denounced somebody (ai_ExecuteDenounce): ai_DecideDenounce 1 in 8 */
#define AI_CHF3_BRIBED 0x400           /* bribed somebody (ai_ExecuteBribe): ai_DecideBribe 1 in 8 */
#define AI_CHF3_EFFECT_ASKED 0x80000000 /* asked for the cannon tower's effect (ai_DecideCannonTower) */

typedef struct AICHAR { /* 0x21c bytes, ai_Chars[768] */
  unsigned short id;    /* 0x000 */
  unsigned char kind;   /* 0x002, AICHAR_* */
  char pad003;
  unsigned int netId; /* 0x004 */
  unsigned char
      health; /* 0x008, 100 at creation (ahm.c), > 0 = alive (0x4adff0 'lives') */
  unsigned char
      sex; /* 0x009, 0 / non-0 (reasoned: 0x4a8ad0 asks the partner search for flags 0xf00502 / 0xf00501 by it, the other sex) */
  unsigned short
      age; /* 0x00a, the age in years (gm_CharAge; children above 11, below 40; 0x4fc7a0 projects
              the age at death from it); 0x10 for a raised dead person (gv_RaiseDead) */
  unsigned char
      faith; /* 0x00c, the faith, 0 / 1: the person tooltip names it (text 0x486 + it,
                ai_OpenCharTooltip), the baptism window sets it to 1 - it (text 0x197a + it),
                the church donation reaches the characters of the owner's faith (lc.c) */
  unsigned char
      level; /* 0x00d, the level the level orders test (gv.h ord.c), 1 .. 2 (gv: kept in a
                grave as GVGRAVE.v30) */
  char pad00e[2];
  float
      f010; /* 0x010, start values set by the character creators (ahm_CreateAlchemist, gv_RaiseDead) */
  float
      f014; /* 0x014, the step gm_AgeCharacter ages f01c by; a raised dead person loses it daily (gv_DecayRaisedDead) */
  float f018; /* 0x018 */
  float
      f01c; /* 0x01c, a life value: 1000.0 at creation, aged by gm_AgeCharacter, the character dies when it is used up (f3gm.c 0x4fbe90, gv_DecayRaisedDead) */
  float f020; /* 0x020 */
  int v024; /* 0x024, a value ai.c decays every frame (sent as message field 0x24), 0 at creation */
  short w028; /* 0x028, 0 at creation */
  char pad02a[2];
  unsigned int
      ailments; /* 0x02c, the ailment counters, 0 at creation: the fields at bits 0, 4, 8, 12, 14, 17,
                   20, 23, 25 (4, 4, 4, 2, 3, 3, 3, 2, 4 bits), the daily step 0x4fbe90 halves each,
                   the diseases 2 .. 9 sit in the field pairs (f3gm.c gm_CatchDisease) */
  char first
      [0x10]; /* 0x030, the first name (gv: copied to the grave, GVGRAVE.first); its first four bytes
                 read as one number (*(unsigned int *)first) are gm_BirthDate's seed for the birthday */
  char family[0x10]; /* 0x040, the family name (GVGRAVE.family) */
  unsigned short
      w050; /* 0x050, must equal the grave entry's GVENTRY.w08 to be buried there (gv_BuryCharacter);
               a running number (ai_NextCharNumber: main_ReplaceFigure; the start couple get the
               player's, main_CreateStartCouple) */
  char pad052[2];
  int ref54; /* 0x054, a reference word (the save adds the base 0x59a back,
                ls_ReadCharacters); its low byte picks a cart's texture set
                ('g' + it, ls_ReadSceneRecords) */
  unsigned char
      generation; /* 0x058, 1 for a character created without parents, else the parent's + 1
                     (gm_CreateCharacter; reasoned guess: the generation); 0 at creation by hmt_Create */
  char pad059[3];
  int relatives
      [8]; /* 0x05c, the netIds of the character's relatives (gm_KillSpieler clears
              them when one dies, ai_DecideUseDynastyObject walks [3..7]): [0] the husband / wife (the
              start couple point at each other; never picked as a partner, ai_DecideOfficePartner),
              [1] / [2] the parents (the player gets the start couple), [3] a child (the start couple
              get the player) */
  float
      pregnancy; /* 0x07c, above 1.0 the mother gives birth (gm_PartnerStep), set from the birth
                    chance, reset below 0 after the birth; set to 1.1 for the partner of sex 1 when
                    a courtship ends in the party (he.c 0x544840, a float delta of 1.1 - it) */
  unsigned char skills
      [5]; /* 0x080, five values (gv: copied to the grave, GVGRAVE.traits) */
  char pad085[3];
  float mood[14]
            [3]; /* 0x088, 13 triples (a, b, value), the current one at 0x124 */
  unsigned char sel;  /* 0x130 */
  unsigned char prev; /* 0x131, the previous action */
  unsigned char act;  /* 0x132, the current action */
  char pad133;
  AIARG
  arg1; /* 0x134, what the current action's decide callback filled (am.h) */
  AIARG arg2;          /* 0x14c */
  unsigned char jobId; /* 0x164 */
  unsigned char title; /* 0x165, the title rank (f3gm.c 0x4fda70 / 0x504840) */
  unsigned char
      officeKind; /* 0x166, the kind of the office held, 0 = none (amt.h AMTCHARVIEW.officeKind;
                     amt_KindColumn / amt_GetKind take it) */
  unsigned char
      prevOffice; /* 0x167, the office kind held before the current one (amt.h AMTCHARVIEW.prevOffice) */
  unsigned char
      appliedOffice; /* 0x168, the office kind applied for, 0 = none (amt.h AMTCHARVIEW.appliedOffice) */
  unsigned char
      secondOffice; /* 0x169, the second office kind, the deputy one (amt.h AMTCHARVIEW.secondOffice) */
  char pad16a[2];
  union {
    AIBLD *bld; /* 0x16c */
    struct AICHAR *
        side; /* 0x16c, of a fighter record (cm_FightersTbl): the leader of its side,
                 cm_FightAttacker or cm_FightDefender (cm_SetupFightScene 0x4d0fa0) */
  };
  AIBLD *
      bld2; /* 0x170, the character's own building (the f3gm.c 0x4fdcb0 comment: its home), 0 when none */
  int jobDays; /* 0x174, the days served in the current job: 0 when hired (cm_ExHire), a job change
                  clears it (gm_SetJob), gm_TitlePeriodServed weighs it against the title period; ai.c 0x487b40 wants it >= 4 with a title
                  (reasoned: rounds in the job) */
  struct AIOBJ *
      inventory; /* 0x178, the character's goods inventory (a G8 object list of item ids,
                    next at +0x3f): gm_Query finds a prototype kind in it, gm_SumSlotAmounts
                    sums a need slot over it (am.c 0x4a5760) */
  AIJOB *job; /* 0x17c */
  unsigned char
      jobKind; /* 0x180, the kind (first byte) of job, refreshed on load */
  char pad181[3];
  union {
    struct CHARACTER *
        scene; /* 0x184, the scene character (ch.h): its group is the building the character
                  was sent to (f3gm.c 0x4fbd10), its obj the body */
    int sceneId; /* 0x184, the scene character's id as loaded (ls_ReadCharacters), until the
                    fix-up sets the pointer */
  };
  unsigned char
      selected; /* 0x188, nonzero: the character is in the player's selection (sv_ClearSelection clears it, sv_HandleObjects sets it) */
  char pad189[3];
  int picture; /* 0x18c, the portrait picture (sv.c: the person panel, the member list; the player's
                  INIT_PLAYER.modelId, main_CreateStartCouple) */
  int v190; /* 0x190, a sum the round change prints on the player's balance page (text 0x1eff, main.c 0x5384e0) */
  int money;    /* 0x194, the character's money (amt.c) */
  int spent198; /* 0x198, the money paid for goods bought (cm.c 0x4c70b0 adds count * price, unless the
                   goods go to an object of kind 0x1db / 0x1dc) */
  int wage; /* 0x19c, the wage the character was paid in the last round settlement (main_SettleRound sends it as a field delta) */
  int v1a0; /* 0x1a0, the money of sales from an object of kind 0x1dc / purchases into one of kind
               0x1db (cm.c 0x4c70b0) */
  int v1a4; /* 0x1a4, the same for sales from 0x1db / purchases into 0x1dc */
  int v1a8; /* 0x1a8, saved and loaded (ls_WriteCharacters); no reader read yet */
  union {
    int donated; /* 0x1ac, the money the character gave the church: ai_IndulgenceWindow adds the
                    price (cm_AddFieldValues 0x1ac) and shows it (text 0x1964), gm_DonationRank
                    ranks the characters by it */
    int v1ac; /* 0x1ac, the word ls_WriteCharacters saves */
    struct D3OBJECT *
        fightWare; /* 0x1ac, in a fight: the ware the fighter picked up and carries (cm_PickUpAction
                      sets it, a fallen fighter's is put at the body, shown and cleared; the fighter
                      copy cm_AddFighter starts with 0) */
  };
  unsigned char
      b1b0; /* 0x1b0, saved and loaded (ls_WriteCharacters); no reader read yet */
  unsigned char
      heldRounds; /* 0x1b1, rounds the character is held: message 0x5b (cm.c 0x4ccb10) adds to it, each
                     round adds 0xff (main.c); nonzero: the AI chooses no new action (ai.c
                     0x47e360), the character takes no office (amt.c), the player's room click
                     does not switch rooms (sv.c); reasoned (a jail term or the like) */
  char pad1b2[2];
  union {
    AIWORKSET
    workSet; /* 0x1b4, the work settings the character took over from its building (AIBLD.workSet;
                cm_ExHire copies the 16 bytes, main_SettleRound and the master letter window too) */
    struct {
      unsigned int flags1b4; /* 0x1b4, the order flags */
      int budget;            /* 0x1b8, money */
      union {
        int prodAll;         /* 0x1bc, prod read as the whole int */
        unsigned short prod; /* 0x1bc, the item the workshop makes */
      };
      union {
        int target; /* 0x1c0, a building id or -1 */
        int unk1c0; /* 0x1c0 */
      };
    };
  };
  unsigned char
      formation; /* 0x1c4, the fighter's formation type 0 .. 5 (cm.c 0x4d3120 switches on it, 0x4d2e30 rates by it) */
  unsigned char
      b1c5; /* 0x1c5, a per-worker value am.c 0x49a390 averages over a building's workers (at least 6 with a random 0..3 added lets the AI use the good 0x161 there); the meaning is not known */
  char pad1c6[2];
  unsigned int flags1c8; /* 0x1c8, AI_CHF_* */
  unsigned int flags1cc; /* 0x1cc, AI_CHF2_* */
  float
      loyalty; /* 0x1d0, 0 .. 1, starts at 0.25 .. 0.75; gm_ShiftLoyalty / gm_HandOutMoney move it
                  (reasoned guess: the loyalty) */
  int worth
      [4]; /* 0x1d4, the character's worth (gm_GetWorth) of the last rounds, worth[3] the newest
              (gm_UpdateWorthMood shifts it); saved and loaded as one block (ls_WriteCharacters) */
  float
      mood3Rate; /* 0x1e4, scales the base growth of mood need 3; message 0x1a keeps it in sync */
  unsigned int
      flags1e8; /* 0x1e8, AI_CHF3_*; 1 at creation for the kinds 3 / 0x10 / 0x13 (gm_CreateCharacter) */
  unsigned int
      goodsMask; /* 0x1ec, the classes of the Domizil goods in use (am.h / lc.c goodsMask: ai_UseGood sets them), cleared for every character at the round start (main_BeginPlayerRound) */
  int v1f0;      /* 0x1f0, 0 at creation */
  char ownName
      [0x18]; /* 0x1f4, the character's own name, empty: the job's name record
                 (gm_CharNameRecord) */
  int partyId; /* 0x20c, the scene party the character belongs to (sv_RunFrame passes it to
                  cm_PartyById) */
  int partner; /* 0x210 */
  signed char
      relationBias; /* 0x214, added to the partner's relation memory of the character when the partner search advances (ai_FindPartner 0x47ddf0: the search advances while the sum is > 0); reasoned name */
  unsigned char
      b215; /* 0x215, a step counter of the partner search (ai_FindPartner: 0 when a partner is picked, advanced towards b216); reasoned */
  unsigned char
      b216; /* 0x216, the steps the partner search needs (ai_FindPartner: from the liking, clamped by ai_Difficulty); reasoned */
  unsigned char
      b217; /* 0x217, sent as field 0x218 when the partner search is done (ai_FindPartner) */
  unsigned char mask; /* 0x218, the action groups it may use */
  char pad219[3];
} AICHAR;

typedef char ai_AssertAICHAR[sizeof(AICHAR) == 0x21c ? 1 : -1];

/* declpad_*: not from the original, the prefix marks them. They keep the declaration count (notes/vc6/declarations.md,
   period 64) of every unit that includes this header as before: the overlay unions at 0x030 and 0x1f4 (the views
   name / nameKey / sk81 .. sk84 / spouse .. child / padname*, padOwnName and their anonymous structs) were 24
   declarations more than the sequential fields. Never defined nor used. */
extern int declpad_aichar_00;
extern int declpad_aichar_01;
extern int declpad_aichar_02;
extern int declpad_aichar_03;
extern int declpad_aichar_04;
extern int declpad_aichar_05;
extern int declpad_aichar_06;
extern int declpad_aichar_07;
extern int declpad_aichar_08;
extern int declpad_aichar_09;
extern int declpad_aichar_10;
extern int declpad_aichar_11;
extern int declpad_aichar_12;
extern int declpad_aichar_13;
extern int declpad_aichar_14;
extern int declpad_aichar_15;
extern int declpad_aichar_16;
extern int declpad_aichar_17;
extern int declpad_aichar_18;
extern int declpad_aichar_19;
extern int declpad_aichar_20;
extern int declpad_aichar_21;
extern int declpad_aichar_22;
extern int declpad_aichar_23;

#endif
