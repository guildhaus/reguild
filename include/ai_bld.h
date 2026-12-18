/* ai.h's building record and building type for the units that read buildings without the rest of ai.h (he.c): types only.
   ai.h includes it. */
#ifndef AI_BLD_H
#define AI_BLD_H
#include "ai_types.h" /* AITIME */
struct D3OBJECT;
struct G15PLANT;
#pragma pack(push, 1)
typedef struct
    AIWORKSET { /* 0x10 bytes, a building's work settings (AIBLD.workSet), AICHAR.flags1b4 .. target */
  unsigned int
      flags; /* 0x0, the order flags (AICHAR.flags1b4; ls_ReadBuildings sets bit 0 for saves
                below 0x10043) */
  int budget; /* 0x4, AICHAR.budget */
  int prod;   /* 0x8, AICHAR.prod */
  int target; /* 0xc, AICHAR.target, a building id or -1 */
} AIWORKSET;
typedef struct
    ORDCREDIT { /* 12 bytes, a credit offer of a bank (gm_GetCreditOffers) */
  int amount;   /* 0x0, the sum lent; -1 = the slot is taken */
  int term;     /* 0x4, 2 .. 7 */
  int interest; /* 0x8 */
} ORDCREDIT;
typedef struct AIBLD { /* 0xa9 bytes, ai_lpBuildings[256] */
  unsigned char type;  /* 0x00, index into ai_BTypesPtr */
  int id;              /* 0x01 */
  char name[0x20]; /* 0x05 */
  unsigned short
      masterId; /* 0x25, the character id of the building's master (the AI looks its
                   buildings up by it, am.c 0x497cf0; the upgrade message goes to it) */
  unsigned short owner; /* 0x27, index into ai_Chars */
  unsigned short
      mainRoom; /* 0x29, the room (scene record) the building's panel opens with: sv_UpdatePanel passes it to ai_TechTreeWindow where it passes sv_PanelShown->type for a shown room (reasoned) */
  int saved2b; /* 0x2b, saved and loaded whole (ls_WriteBuildings); no reader read yet */
  unsigned char
      saved2f; /* 0x2f, saved and loaded (ls_WriteBuildings); no reader read yet */
  int travel30; /* 0x30, he_AllocTransport sums it over the start and the goal building into
                   AIJOB.transportTravel (reasoned guess: a travel weight; no other reader read yet) */
  unsigned char
      side; /* 0x34, of a foreign city (kind 'G') the side of the town map it lies at,
               0 .. 7 (lc.c ai_BuildTownMap's direction table: north, then clockwise) */
  int saved35; /* 0x35, saved and loaded (ls_WriteBuildings); no reader read yet */
  int budget; /* 0x39, the money the building may spend this round: main_EndRound spreads its owner's goods value (x 75) over the buildings by AIBTYPE.level (2 / 4 / 8 shares, capped) and copies it to the AICHAR.budget of the local jobs; ai.c buys up to it */
  int wageRate; /* 0x3d, the percent of the job wages its workers get (main_SettleRound pays wage * rate / 100; below 100 lowers their opinion of the owner, above raises it) */
  int workRate; /* 0x41, a percent setting whose distance from 100 moves the workers' opinion the other way (main_SettleRound; reasoned guess: the working hours) */
  int priceRate; /* 0x45, a percent on the goods price of a kind 2 building's store (ai_BuildTradeOffers:
                    price * rate * 0.01f); saved and loaded (ls_WriteBuildings) */
  float
      priceFactor; /* 0x49, the factor on the goods price a trade cart pays when it buys here (he_RunTrade; a
                      market (AIBTYPE.kind 0xa) asks 1.1 instead) */
  int roundIncome; /* 0x4d, the round's takings: the value of the goods made (cm.c), the loot, ransoms and
                       protection money brought home (he.c, cmfight.c); gm_BuildingBalance shows it (its
                       out[0x12]); cleared at every round settlement (main_SettleRound) and day end
                       (gm_EndDayIncomes) */
  int round51; /* 0x51, cleared at every round settlement (main_SettleRound), saved and loaded; no
                  reader read yet */
  int roundInterest; /* 0x55, of a bank: the interest its loans paid this round (he.c's loan event),
                        its income in gm_BuildingBalance; cleared at every round settlement */
  signed char
      prodScroll; /* 0x59, the scroll position of the production window, in rows (lc.c ai_ProductionWindow restores and saves it) */
  unsigned short
      flags5a; /* 0x5a, saved as a word; mostly tested by its low byte, the bits 0x3800 are cleared at the
                  round settlement (cm_SendSetField(id, 0x5a, 2, 0, 0x3800)) */
  signed char
      level; /* 0x5c, the building's level 0 .. 100 (renovation below a rolled
                threshold, 100 - level in the renovation message, am.c) */
  struct AIOBJ *
      objList; /* 0x5d, head of the building's object-instance list (gm_Query 0x4ffe90,
                  released with gm_RemoveObject) */
  struct D3OBJECT *object; /* 0x61, its 3D object in the scene */
  union { /* 0x65 .. 0x95, by the building's type (ls_WriteBuildings saves the 0x30 bytes whole for the types
             without a writer of their own; the create message (type 10, cm_ExCreateBuilding) carries them as one) */
    char kindData[0x30]; /* 0x65 */
    struct { /* the churches (gt_KIRCHE), the town guards (gt_STADTWACHE), the robbers' camps and the class 2
                forest / quarry / mine (gm_BuildingClass) */
      int earnings; /* 0x65, a guard house adds the rewards to it (he.c, field 0x65); with daySum it prices
                       the lease of a forest / quarry / mine (he_PostEvent67's message 0x67, ai_BuildingWindow's
                       buy-out pays half of it and sets it to that payment); a church's goes into
                       gm_BuildingBalance */
      int daySum; /* 0x69, a per-day sum: a church's goes into gm_BuildingBalance and is cleared at every
                     round start (main_BeginPlayerRound); a robbers' camp gets the loot of a robbery added
                     (he.c, field 0x69) */
      int v6d; /* 0x6d, no reader read yet */
      struct G15PLANT *
          plants; /* 0x71, of the forest: the 64 G15PLANT records (0x18 bytes each, rd.h) of its
                     vegetation map (rd.c: veg_Fits / veg_FindPlantId) */
    };
    struct { /* the thieves' guilds (gt_DIEBESGILDE) */
      int hostage; /* 0x65, the netId of the kidnapped character it holds, -1 none (ai_CalcMeisterDiebe
                      posts the kidnap event 0x3c only then, he_AllocKidnap cancels one otherwise; the
                      ransom window, sv_SelectPanelObject and gm_Homeless look the character up by it) */
      int loot; /* 0x69, the ransoms and the burglaries' loot of the day (he.c, field 0x69), cleared at
                   the end of the day (gm_EndDayIncomes) */
    };
    struct { /* the banks (gt_GELDLEIHE) */
      int interest; /* 0x65, the interest rate its owner sets, 5 .. 0x28 (lc.c ai_CreditReleaseWindow
                       sends it as the field delta 0x65) */
      int messengerFee; /* 0x69, the money messenger's fee in percent, 3 .. 0xf (lc.c
                           ai_ExchangeFeesWindow sends it as the field 0x69) */
      int exchangeFee; /* 0x6d, the exchange fee in percent, 3 .. 0xf (lc.c ai_ExchangeWindow takes it
                          of the exchanged value) */
      ORDCREDIT credits[3]; /* 0x71, the credit offers kept for the player (gm_GetCreditOffers) */
    };
    struct { /* the houses (gt_WOHNUNG, gb_HAUS .. gb_PALAZZO) */
      int ownerNetId; /* 0x65, the netId of the character it was built for, -1 none (gm_CreateBuilding) */
      AITIME
      created; /* 0x69, the game time it was created (gm_CreateBuilding; mission.c's goals measure
                  its age) */
    };
    struct { /* the inns (gt_WIRTSHAUS): the round's counters of the inn simulation (he.c 0x54d260 adds
                to them per sale, he_InnReport reports and resets them) */
      int takings; /* 0x65, what the guests paid this round (the prices of the sales) */
      short guests; /* 0x69, the guests of the round */
      short
          served; /* 0x6b, the guests who bought (served / guests below 0.5: the bad report) */
      int lastTakings; /* 0x6d, the takings of the last round (he_InnReport copies them) */
    };
    struct { /* the workers' lodgings (gt_PERSONALWOHNUNG) */
      unsigned char
          residents; /* 0x65, the characters whose bld2 it is, below the capacity of its ord kind
                        record (cm_ExSetHome) */
    };
    struct { /* the Kontor (gb_KONTOR) and the foreign cities */
      int playerSlot; /* 0x65, its ai_PlayerSlotsArr index (sv_OpenBuildingPanel) */
    };
    struct { /* the graveyards (gt_FRIEDHOF) */
      struct GVYARD *yard; /* 0x65, its graveyard record (gv.h, gv_AllocGraveyard) */
    };
    struct { /* the alchemist's buildings (gt_DOMIZIL) */
      struct AHMREC *ahm; /* 0x65, its alchemist record (ahm_types.h, ahm.c's ahm_AllocAhmInfo) */
    };
  };
  int smokeEffect; /* 0x95, the id of the running chimney smoke effect (evt_FindById), -1 none (sv.c 0x528490) */
  AIWORKSET
  workSet; /* 0x99, the work settings a hired worker takes over into AICHAR flags1b4 ..
              target (cm_ExHire copies the 16 bytes; AICHAR.workSet) */
} AIBLD;

typedef struct AIBTYPE { /* 0x24d bytes, ai_BTypesPtr[] */
  unsigned char
      kind; /* 0x000, the building class (gm_BuildingClass; zero-extended at the reads) */
  char name
      [0x20]; /* 0x001, the type's name: its models "gb_<NAME>[_A..].ogr" (cm_ExGebUpgrade,
                 amt_ExecGebaeudeBauen), its ground plan "riss_<name>.bmp" (sv.c) */
  unsigned char
      extensions; /* 0x021, how many room upgrades a building of the type takes (lc.c
                     ai_RoomUpgradeWindow: the built and running ones count against it) */
  unsigned char nslots; /* 0x022, the entries of objs used (gm_LayoutTree) */
  unsigned short objs
      [0x40]; /* 0x023, the objects the type can hold, goods ids (bit 15 = flag; f3gm.c 0x509300) */
  unsigned short parents
      [0x40]
      [2]; /* 0x0a3, the two goods each of objs needs first (gm_LayoutTree's tree) */
  unsigned char objClass
      [0x40]; /* 0x1a3, per object its effect class (0x509300 sums by it) */
  unsigned char objValue[0x40]; /* 0x1e3, per object its effect value */
  unsigned char jobs
      [6]; /* 0x223, the six job ids of the kind, 0-terminated (f3gm.c gm_PermissionBits scans them for a job;
              he_RunHireMaster gives the hired character jobs[i]) */
  unsigned char k229; /* 0x229 .. 0x22e and 0x233 .. 0x23c: no reader read yet (single bytes: the declaration
                         count of the units, period 64, stays as before the overlays went) */
  unsigned char k22a; /* 0x22a */
  unsigned char k22b; /* 0x22b */
  unsigned char k22c; /* 0x22c */
  unsigned char k22d; /* 0x22d */
  unsigned char k22e; /* 0x22e */
  unsigned char
      title; /* 0x22f, the title rank of the type's first job (f3gm_types.h GMBTYPE.title:
                f3gm.c's worker lists take the characters whose AICHAR.title is this) */
  unsigned char
      title2; /* 0x230, the title rank of the type's second job (cm_SendHire asks a worker of it) */
  unsigned char k231; /* 0x231 */
  unsigned char k232; /* 0x232 */
  unsigned char k233; /* 0x233 */
  unsigned char k234; /* 0x234 */
  unsigned char k235; /* 0x235 */
  unsigned char k236; /* 0x236 */
  unsigned char k237; /* 0x237 */
  unsigned char k238; /* 0x238 */
  unsigned char k239; /* 0x239 */
  unsigned char k23a; /* 0x23a */
  unsigned char k23b; /* 0x23b */
  unsigned char k23c; /* 0x23c */
  unsigned char
      roomCap0; /* 0x23d, the room's first capacity: of its object 0x2a cap[0], of 0x116 too (at least 2 / 6;
                   f3gmt.c gm_AllocRaum, gm_SetCapacities) */
  unsigned char roomCap1; /* 0x23e, the second capacity (cap[1]) */
  unsigned char
      roomCapOnly; /* 0x23f, the one capacity (cap[0]) when roomCap0 and roomCap1 are 0 */
  unsigned char min0; /* 0x240 */
  unsigned char min1; /* 0x241 */
  unsigned char
      max116; /* 0x242, the limit of both slot levels for an object of type 0x116 (he_RunSlotOrder) */
  int v243; /* 0x243, a value the type's tooltip shows (ai_OpenBuildingTooltip, text 0x29) */
  unsigned char
      level; /* 0x247, the type's level 1 .. 3 (am.h AIBTYPEX: a count (level)); main_EndRound weighs a building's budget share 2 / 4 / 8 by it */
  unsigned char
      maxLevel; /* 0x248, the highest level of the type's line (reasoned: ai_DecideUpgradeGuild builds the next type only while level is below it) */
  int baseValue; /* 0x249, the type's own value, x 0xf00 the base of gm_EquipmentValue (reasoned: the
                    worth before the equipment) */
} AIBTYPE;
#pragma pack(pop)
#endif
