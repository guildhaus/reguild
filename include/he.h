/* he.h -- the event bar (0x53d430 ..), see src/game/he.c */
#ifndef HE_H
#define HE_H

struct D3OBJECT;
struct D3VECTOR;
struct AIJOB;
struct HEEVSLOT;
struct AIMSG;
struct AICHAR;
struct AIBLD;
struct AIOBJ;

typedef void (*HEHANDLER)(
    struct AIJOB *
        ev); /* an event type's alloc or run handler (he_SetEventHandlers, he_AllocHandlersTbl / he_aRunHandlers) */

typedef struct
    HEGFXINFO { /* 16 bytes, a gfx info: a 3D model shown over an object for an event (he_CreateGfxInfo) */
  int eventId;  /* 0x0, the event's AIJOB.id */
  struct AIJOB *ev; /* 0x4, the event */
  struct D3OBJECT *
      parent; /* 0x8, the object it is shown over (he_CreateGfxObject sets it), 0: a free entry */
  struct D3OBJECT *obj; /* 0xc, its model object (he_CreateGfxObject) */
} HEGFXINFO;
extern HEGFXINFO he_GraphicsInfos_arr[0x40]; /* 0x7588a0, the gfx infos */

void he_AllocNone(struct AIJOB *ev);
void he_RunNone(struct AIJOB *ev);
int he_InitEvents(void);
void he_FreeEvents(void);
int he_ReleaseEvents(void);
int he_FigureContact(
    struct AICHAR *p, int *bldId,
    int *
        contact); /* 0x55ea60, 1 with the building and contact the character works at, 0: not at work */
int he_FindFigurePlace(
    struct AICHAR *p, int *bldId, int *objId,
    int *
        scene); /* 0x55eba0, 1 with the building, object and scene where the character is, 0: none */
int he_SetEventHandlers(int type, HEHANDLER alloc, HEHANDLER run);
int he_FreeOldestSlot(void);
#ifdef REGUILD_TARGET_tl /* the TL's x / y are shorts (he_OpenEventSlot tl:0x52bdde reads them with movsx word) */
int he_OpenEventSlot(struct AIJOB *ev, short x, short y, char *form, int pic);
#else
int he_OpenEventSlot(struct AIJOB *ev, int x, int y, char *form, int pic);
#endif
void he_ReleaseSlot(struct AIJOB *ev);
void he_CreateEventBar(void);
void he_CloseEventSlots(void);
void he_ShowEventBar(int pl);
void he_SetBarEnabled(int state);
void he_PickActiveEvent(void);
void he_ActivateSlot(struct HEEVSLOT *sl);

typedef struct
    HEEVSLOT { /* 12 bytes, a slot of the event bar (he_EventSlots_tbl) */
  struct AIJOB *
      ev; /* 0x00, the event record the slot shows (ai.h AIJOB: its kind at +0) */
  int obj; /* 0x04, the slot's d2 object, -1 = the slot is free (0x53d6f0) */
  int win; /* 0x08, the event window (0x53dcb0 enables / raises it) */
} HEEVSLOT;
extern HEEVSLOT he_EventSlots_tbl[16]; /* 0x6faa80 */
typedef struct
    HEHINT { /* 16 bytes, an entry of the tutorial hint table he_Hints_arr */
  int year;  /* 0x00, the due day */
  union {
    unsigned short hour; /* 0x04, the due hour */
    int hourW; /* 0x04, the same as he_OpenHelpEvents stores it (a dword) */
  };
  int min;  /* 0x08, the due minute */
  int text; /* 0x0c, the hint's text id (txt_FindKey, txt_Ptrs) */
} HEHINT;
extern HEHINT he_Hints_arr
    [128]; /* 0x6fa260, the tutorial hints he_OpenHelpEvents fills and he_RunHint walks */
extern HEHANDLER he_AllocHandlersTbl
    [0xa8]; /* 0x74df40, the event alloc handlers by type (he_SetEventHandlers; 0xa7 types) */
extern HEHANDLER he_aRunHandlers
    [0xa8]; /* 0x758600, the event run handlers by type (he_SetEventHandlers) */
extern struct AIJOB *he_QuickList
    [0x100]; /* 0x74db40, the event records shown in the event bar (he_QuickTop the last used) */
extern struct AIJOB *
    main_CursorPtr; /* 0x7585e0, the record he_NextEvent stands on, 0: the search ended */
extern int he_TipOrder_gzu2
    [0x20]; /* 0x6fa1e0, the tip order: 27 indices into TXT_HINTS_D (gm_Shuffled fills it) */
extern HEEVSLOT *
    he_ActiveSlot; /* 0x6f262c, the slot of the active event window (0x53dcb0, 0x53daf0), 0 = none */
extern unsigned char
    he_SlotConfirmed; /* 0x6f2630, set by a right click / Enter on the active window of the
                         ceremony kinds 0x11 / 0x26 / 0x69 (0x52d940); their run handlers
                         proceed on it and clear it */
extern int
    he_ReaperMusic; /* 0x6f2634, 1 while the reaper event's track "cd2\DerSeuchenzug.mp3" plays (he.c 0x550b60) */
extern struct AIBLD *
    he_PatrolBuilding; /* 0x6f2638, the building kind 0x44 the guard patrol event 0xa6 runs
                          from (0x568220 looks it up; 0x567f50 compares a cart's building with it) */
extern int
    he_MessageFilterMask; /* 0x6f263c, INI "Game" / "message_filter_mask": one bit per message kind 0x605 .. 0x60d
                             (he_IsMessageKindFiltered / he_SetMessageKindFiltered) */
extern char he_OptsPathArr
    [256]; /* 0x6fa0e0, the options INI path he_LoadMessageFilter copies from ai_OptionsFileArray */
int he_ShowNews(int pid, int from, char *text, int tflags, int news,
                char *text2);
void he_MessageBoxQuickjump(int a1, int a2, char *text, int fl, int a5, int a6,
                            int a7, char *jump, char *text2);

struct AIJOB *he_CreateEvent(struct AIMSG *msg);
void he_FreeEvent(struct AIJOB *r);
struct AIJOB *he_NextEvent(void);
struct AIJOB *he_FindEvent(int n, ...);
int he_NoEvent9aFor(
    int bldId,
    struct AICHAR *
        c); /* 0x56f360, 1 when no running type 0x9a event has both the building bldId and the netId of the character c */
int he_NoEvent9bFor(
    struct AICHAR *
        a); /* 0x56f3b0, 1 when no running domicile event 0x9b has the netId of the character a as its partner1 */
void he_LabIncident(struct AICHAR *c, struct AIJOB *ev, struct AIBLD *b,
                    int state); /* 0x56e070 */
int he_SecretRoomAccuse(struct AICHAR *a, struct AICHAR *b,
                        int c); /* 0x56f1b0 */
int he_FindMeetingSlot(int c);  /* 0x56f260 */
int he_SecretRoomAttack(struct AICHAR *a, struct AICHAR *b,
                        int c);                             /* 0x56f2e0 */
int he_SecretRoomDomizil(int bldId, struct AICHAR *victim); /* 0x56f3f0 */
struct AIJOB *he_FindNearestSpying(struct AICHAR *per, struct AICHAR *agent,
                                   int skip); /* 0x56f600 */
int he_SecretRoomCatchSpy(struct AICHAR *agent, struct AIJOB *ev,
                          struct AIJOB *spy); /* 0x56f740 */
int he_RoomBusy(
    struct AIBLD *b,
    unsigned short
        kind); /* 0x56ddc0, 1 when the room `kind` of the building b is locked */
struct AIBLD *he_FindMeetingRoom(
    struct AIJOB *
        ev); /* 0x574fe0, the first building of the meeting event's room classes, 0 when none */
void he_ShowConstruction(
    struct AIJOB
        *ev); /* 0x56b780, the construction state of the building event ev */
void he_SpreadGfxInfos(struct D3OBJECT *obj);
struct D3OBJECT *he_CreateGfxObject(HEGFXINFO *e, char *name,
                                    struct D3OBJECT *obj);
void he_CreateGfxInfo(struct AIJOB *ev, char *name, struct D3OBJECT *parent);
void he_FreeGfxInfo(HEGFXINFO *g);
void he_AddEventGfxInfo(struct AIJOB *ev);
void he_RemoveStaleGfxInfos(void);
void he_RemoveGfxInfos(struct D3OBJECT *obj);
void he_ShowObjectInfos(struct D3OBJECT *obj, int a);
void he_RecheckEventPerson(struct AIJOB *r);
void he_RecheckPersonEvents(unsigned short *pl);
void he_RunEvents(void);
void he_RunQuickList(void);
void he_RunEveryFrameEvents(void);
void he_AgeCarryRecs(void);

void he_CountDownApEvents(void);
#pragma pack(push, 1)
typedef struct
    HEAPEVENT { /* 0x50 bytes, an AP event (0x100 of them at 0x758ca0, he_AddApEvent) */
  signed char
      counter; /* 0x00, rounds left (he_CountDownApEvents counts it down, 2 at the start) */
  char pad01[3];
  int key; /* 0x04, the character it belongs to */
  int income; /* 0x08, summed by he_SumApEvents into the round's money (main.c 0x537de0) */
  int cost; /* 0x0c, summed by he_SumApEventCosts and taken from the player at the round change */
  char name[0x40]; /* 0x10, 0x3f characters */
} HEAPEVENT;
#pragma pack(pop)
extern HEAPEVENT he_ApEvents[0x100]; /* 0x758ca0, the AP events */
int he_SumApEvents(int key);
HEAPEVENT *he_AddApEvent(
    int key, char *name, int income,
    int cost); /* 0x53eec0, registers an AP event, returns it (0 when full) */
int he_SumApEventCosts(int key);
void he_PostEvent6d(void);
void he_PostEvent6b(void);
void he_PostEvent7a(void);
void he_PostChurchServices(void);
void he_PostPlayerEvents86a2(void);
void he_PostWorkshopEvents98(void);
void he_InnStaffLeave(void);
void he_ClearInnDarkCorner(void);
void he_TopUpCharMoney(void);

void he_PostEvent67(void);
void he_InnReport(void);
void he_DailyEventChecks(void);
void he_PostEvent3a(void);
void he_PostEvent3b(void);
void he_PostEvent73(void);
void he_PostEventA6(void);
void he_EndEventNow(struct AIJOB *r);
void he_SetEventChar(struct AIJOB *r, int pl);

void he_CharacterBehavior(struct AIJOB *ev, struct D3VECTOR *pos);
void he_CharAccident(
    struct AIJOB *ev, struct AICHAR *c, struct AICHAR *boss, struct AIBLD *bld,
    float value,
    int quiet); /* 0x5414a0, a character's accident: carried away ("Unfall") or dead, with the boss's news */
void he_CharIllness(
    struct AIJOB *ev, struct AICHAR *c, struct AICHAR *boss, struct AIBLD *bld,
    int disease,
    float
        value); /* 0x5417d0, a character's illness: carried away ("Unfall") or dead, with the boss's news */
void he_AllocStammtisch(struct AIJOB *r);

void he_RunPamphlet(struct AIJOB *ev);
void he_DrawPairPicks(struct AIJOB *ev, struct AICHAR *a, struct AICHAR *b);
void he_AllocCourtship(struct AIJOB *ev);
void he_DuelAccepted(struct AIJOB *ev, struct AICHAR *p2, struct AICHAR *p3);

void he_RunFeast(struct AIJOB *ev);

void he_RunRandomMessage(struct AIJOB *ev);

void he_AllocPatrol(struct AIJOB *ev);

void he_AllocPamphlet(struct AIJOB *ev);

void he_SpawnFounders(void);
extern const float he_FounderOdds[5]; /* 0x5eebc4 */
typedef struct HEBLDMODEL { /* 0x50 bytes, a record of he_BuildingModels */
  int types[4];     /* 0x00, the building types it serves (0 ends the list) */
  char model[0x40]; /* 0x10, the construction model's group file */
} HEBLDMODEL;
extern HEBLDMODEL he_BuildingModels
    [37]; /* 0x627e98, the construction models, the record with type 0 ends it */

void he_StammtischCommand(
    unsigned cmd, struct AIBLD *inn, struct AIOBJ *table,
    int figId); /* 0x541b40, the inn meeting hears of a table request: join / leav / cler / exec / new */

void he_AllocChurchService(struct AIJOB *ev);

void he_RunChurchService(struct AIJOB *ev);

void he_AllocThreat(struct AIJOB *ev);
void he_RunThreat(struct AIJOB *ev);

void he_RunDenounceMsg(struct AIJOB *ev);

void he_AllocFeast(struct AIJOB *ev);

void he_AllocTrial(struct AIJOB *ev);

void he_RunTrial(struct AIJOB *ev);

void he_RunStammtisch(struct AIJOB *ev);

void he_SaveMessageFilter(void); /* 0x575600 */

/* declared in other units' headers before (moved to the owner) */
int he_NoProtectionEvent(struct AIBLD *p);                /* 0x553cc0 */
int he_NoEvent2ePair(struct AICHAR *a, struct AICHAR *b); /* 0x553d10 */
int he_NoEvent4bPair(struct AICHAR *a, struct AICHAR *b); /* 0x553d60 */
int he_EventOnBuilding(int owner);                        /* 0x56f170 */
int he_NoEvent88Pair(
    struct AICHAR *a,
    struct AICHAR *
        b); /* 0x570ea0, 1 when no running haunting event 0x88 has b's netId as its character and a's netId as its victim */
int he_IsMessageKindFiltered(int id);                        /* 0x575640 */
struct D3OBJECT *he_RandomTransporter(struct D3OBJECT *obj); /* 0x555210 */
struct AIJOB *ai_FindCurseEvent(struct AIBLD *a);            /* 0x5741d0 */
int he_HasGraveWork(
    struct AIBLD *bld, int size,
    int index); /* 0x573200, 1 when a work event 0x8d of bld is pending on the grave (size, index) */
int he_NoEvent35Pair(struct AICHAR *a, struct AICHAR *b,
                     int *count); /* 0x553db0 */

extern unsigned char
    he_FindKind; /* 0x625708, he_FindEvent's filter on AIJOB.kind (key 0), 0xff = any */
extern int he_FindId; /* 0x62570c, its filter on AIJOB.id (key 1), -1 = any */
extern unsigned short
    he_FindChr; /* 0x625710, its filter on AIJOB.chr (key 2), 0xffff = any */
extern int
    he_FindFrom; /* 0x625714, its filter on AIJOB.from (key 3: the sending building), -1 = any */
extern int
    he_FindUnused; /* 0x6f2628, set 0 by he_FindEvent; nothing reads it (the name says only that) */
extern char
    he_FindFirst; /* 0x6f2624, 1 while main_CursorPtr stands on the first record he_FindEvent found:
                     he_NextEvent tests it before stepping on */
extern int
    he_LastSlot; /* 0x625718, the highest slot index given an event (he_OpenEventSlot), -1 = none; sv_UpdateCityPanel places the bar's end by it */
extern int
    he_BarShown; /* 0x62571c, he_BarView_val while the event bar is shown (he_ShowEventBar), -1 = hidden */
extern int
    he_BarView_val; /* 0x6faa60, the view "Panel\Event_Leiste" (he_CreateEventBar opens it) */
void he_SetLifeByAge(
    struct AICHAR *c,
    unsigned short
        num); /* 0x56fbc0, ages the character's life value by num years */
void he_LoadMessageFilter(
    char *s); /* 0x5755c0, reads the message filter from the INI */

#endif
