/* f3init.c -- Town initialisation: maps the scene objects to object and building prototypes, loads their scenes and
   places the start objects. */
struct VFSENTRY;
struct D3OBJECT;
struct D3SURF;
struct
    D2SURF; /* d2_types.h (included below): the file-scope tag, so d2_ClearSurface's parameter is not a prototype-scope type of its own */
struct VFSDIR;
struct D3SM;
#include "txt_views.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <d3d.h>
#include "gv.h"
#include "d3.h"
#include "ch.h" /* CHARACTER, ch_List: the scene characters */
#include "d3_quad.h"
#include "txt.h"
#include "evt.h"
#include "d3_light.h"
#include "net.h" /* net_Conn: s is -1 (an invalid socket) when no network game runs */

/* full rebuild: the symbols whose original addresses the code above spells literally */
#include "ai_types.h"
#include "ai_bld.h"  /* AIBTYPE (ai_BTypes) */
#include "ai_char.h" /* AICHAR (ai_Chars) */
extern AICHAR
    ai_Chars[768]; /* 0x770b80, the characters (ai.h is not included here) */
extern AISTORE gm_Offers_xx7[]; /* 0x7e4b20 */

#include "amt_types.h" /* AMTREC, AMTKIND: the office and office kind records (amt_GetOffice / amt_GetKind) */

/* the player record view (ai.h's AIFIN, 0xac bytes, gm_PlayerRecsArr): the camera fields this unit reads */

/* stdlib min / max (the body ai.h defines; f3init does not include ai.h yet) */
#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif
#include "data_views.h"
#include "d3_snd.h"
#include "sblib.h"

/* the object list of init_LoadSiteScene (0x510770): the count, the objects by name and the name substring the
   d3_ForEachObject callback init_CollectSiteObject keeps (a D3OBJECT's name is at its +0x00) */
typedef struct INIT_SITELIST {
  int n;                /* 0x000, the number of collected objects */
  D3OBJECT *obj[0x200]; /* 0x004, the collected objects */
  char key
      [0x80]; /* 0x804, the name substring the collector searches (the site name) */
} INIT_SITELIST; /* 0x884 bytes */
/* the object list of init_StripTorches (0x511600): the collected "ub_FACKEL_" objects, the count after them */
typedef struct INIT_TORCHLIST {
  D3OBJECT *obj[0x20]; /* 0x000, the collected objects */
  int n;               /* 0x080, the number collected */
} INIT_TORCHLIST;      /* 0x84 bytes */
#define INIT_PROTO_OBJECT                                                      \
  0x1000000u /* D3OBJECT.pickId: an index into the object prototypes ai_Goods */
#define INIT_PROTO_BUILDING                                                    \
  0x2000000u /* D3OBJECT.pickId: an index into the building prototypes ai_BTypesPtr */
#define INIT_KONTOR_BUILDING                                                   \
  0x47 /* the building prototype index the special name "KONTOR" maps to */
#define INIT_PROTO_MASK                                                               \
  0xffffffu /* the prototype reference's index bits (o + 0x48), the original's plain  \
               immediates: `and esi, 0xffffff` (init_SyncSceneObjects 0x511f3e,       \
               `and eax, 0xffffff` 0x511fd1) and `and eax, 0xffffff`                  \
               (init_AllocSceneBuilding 0x50d5d3). An absolute constant that must not \
               be written as symbol arithmetic: `&txt_Keys + 0x181bf` spells it only  \
               while txt_Keys keeps its original address 0xfe7e40, and our link puts  \
               it at 0x6d0448 (build/link/exe/exe.map), which made the mask 0x6e8607  \
               and every id / parent lookup miss */
#define INIT_CHARACTER_COUNT                                                   \
  0x300 /* ch.h's CH_MAX: the slots of the character list ch_List (0x1468ae0) */
#define INIT_START_CHARACTERS_END                                              \
  ((intptr_t)&ai_Chars                                                         \
       [16]) /* one past the 16th character record, compared signed (init_StartNewGame) */
#define INIT_FIELD_MONEY                                                       \
  0x1ac /* the character's money field (the field block of the start purse) */

/* the functions of f3gm.c this unit calls (declared by their addresses there) */
int gm_IsBuildingKind(
    int n); /* 0x4fe940, f3gm.c: 1 when the object prototype n is a building part */
int gm_FindBuildingKind(
    char *name); /* 0x502060, f3gm.c: the building kind of the name */
unsigned gm_PermissionBits(
    unsigned p1, struct AIBLD *b, struct AIOBJ *o,
    struct AICHAR *
        c); /* 0x503530, f3gm.c: the permission bits of the character p in the building b (or the object o) */

struct D3SCENE;
extern int sv_FrameMask; /* 0x760638 */
#ifdef REGUILD_TARGET_tl /* dwords in the TL (tl:0xfe58f0 / 0xfe58f4, read with mov / fild dword) */
extern int d2_ScreenWidth; /* 0xfb9072 */
extern int d2_ScreenHVar; /* 0xfb9070 */
#else
extern short d2_ScreenWidth; /* 0xfb9072 */
extern short d2_ScreenHVar; /* 0xfb9070 */
#endif
struct D2FADE;
struct D2FADE *d2_StartFade(int x, int y, int w, int h, char *name, int dur,
                            unsigned int flags);
/* 0x4767d0, d2.h */                                        /* 0x4767d0 */
void d2_ReleaseFade(struct D2FADE *f); /* 0x476860, d2.h */ /* 0x476860 */

/* the canonical declarations of the engine / other-unit functions the scene loaders call (their headers drag the
   gv.h conflicts in; the types match the canonical prototypes) */
struct CHARACTER;
int ch_PlaceOnGround(struct CHARACTER *ch, int force); /* 0x404a80, ch.h */
int tb_SetFunctionOff(void (*proc)(void), int off);    /* 0x42ea10, tb.h */
void d2_ClearScreen(void);                             /* 0x46e990, d2.h */
void d2_ShowPicture(int pic);                          /* 0x46cfd0, d2.c */
int d2_ClearSurface(struct D2SURF *surf);              /* 0x4796c0, gfx.c */
void gm_RandomMarketShake(int unk);
/* 0x4ff450, f3gm.c */ /* the original pushes the player at both call sites; the function does not use it */
extern char *cm_FieldObject; /* 0xa68d2c */
extern int ai_Rivals
    []; /* 0x75e160, the difficulty level 0 .. 4 of each opponent (the seven globals ai_Rivals .. opponent_g of the options 0x5d4c70 / 0x5d5640 and of the selection menu 0x537040) */
void cm_BeginSendGroup(void); /* 0x4c3b30 */
void cm_EndSendGroup(void);   /* 0x4c3b40 */
int cm_SendGroupState();      /* 0x4c3b50 */
int cm_SendCreateCharacter(unsigned char type, int parent1, int parent2, unsigned short age,
                           int bldId, unsigned char job, unsigned char title,
                           unsigned char a8); /* 0x4c4650 */
int cm_FlushSendQueue();                     /* 0x4c3680 */
int cm_ReceiveMessages();                    /* 0x4c3fd0 */
int cm_ExecCommands();                       /* 0x4c4190 */
void *cm_GetSlotValue(int h);                /* 0x4c3b10 */
int cm_SendExSellObject(int buyer, int seller, int item, int count, unsigned char player,
                        int price);                             /* 0x4c4880 */
int cm_SendMoveGoods(int from, int to, unsigned char player, int amount); /* 0x4c47e0 */
int cm_AddFieldValue(unsigned char size, unsigned char n, unsigned short field,
                     void *v); /* 0x4c3d90 */
int cm_SendFieldValues(void);  /* 0x4c49e0 */
int amt_GetOffice(
    unsigned char i,
    struct AMTREC *
        out); /* 0x4e6f30, amt.c: copies the office i to out (an AMTREC, 0x18 bytes) */
int amt_GetKind(
    int k,
    struct AMTKIND *
        out); /* 0x4e6f80, amt.c: copies the office kind k to out (an AMTKIND, 0x18 bytes) */
int amt_GetFirstOffice(
    unsigned int k,
    struct AMTREC *
        out); /* 0x4e6ec0, amt.c: copies the first office of the kind k to out (an AMTREC) */
int amt_SendOfficeOwner(char a, struct AICHAR *b,
                        unsigned char c); /* 0x4e6650, amt.c */
void gm_AgeCharacter(
    struct AICHAR *c,
    unsigned short age); /* 0x4fc6f0, f3gm.c: ages the character c to the age */
int ai_WorksForMaster(struct AICHAR *c); /* 0x47dd70, ai.c */
void hmt_Begin(void);                    /* 0x4ad0a0, hmt.c */
int cm_SendOwnership(
    int a, int b,
    int c); /* 0x4c54a0, cm.c: message 0x38, the building a changes its person from b to c */
void cm_SendBoss(
    int charId,
    int bldId); /* 0x4c5540, cm.c: message 0x39, the building a gets the character b as its boss */
int cm_RequestCreateGeb(
    int owner, int kind, D3VECTOR4 *pos,
    int *rot); /* 0x4c5ae0, cm.c: message 0x4c, a building of kind k at pos */
struct AIBLD *gm_NearestFreeBuilding(struct AIBLD *b,
                                     unsigned kind); /* 0x501f60, f3gm.c */
void main_SetLoadProgress(
    int unused, int pct); /* 0x537af0, main.c: the loading progress bar */
int cm_SendHire(struct AIBLD *bld, unsigned char kind, int title,
                     int job);       /* 0x4c55d0 */
void cm_RequestChrMoveToUniverse(int a, int b, int c,
                                 const char *s); /* 0x4c51b0 */
void d2_DrawAll(void);                           /* 0x46e150, d2.c */
struct AICHAR *ai_JudgeCatholic = 0;       /* 0x6f1bfc / */
struct AICHAR *ai_JudgeProtestant = 0;     /* 0x6f1c00 */
AICHAR *ai_KindBChars[8] = {0}; /* 0x6f1c04, the characters of the kind 0xb */
extern int cm_NetFlags;         /* 0x6f2594 */
unsigned char init_TextureSet = 0; /* 0x6f1c24 */
struct D3QNODE *d3_QuadTree = 0;   /* 0x6f1c28 */
int init_TerrainDivide =
    0; /* 0x6f1c2c, nonzero: ai_GameFrame divides the terrain (d3fl_MakeDivide) at the game start and clears it */
int init_UnreadBss =
    0; /* 0x6f1c30, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
int init_TownSoundCount = 0; /* 0x6f1c34 */
extern char ai_Unk7e3f40_[];

void gm_InitPlayerRecord(int p);           /* 0x4feb60, f3gm.c */
struct G13MIS;
struct G13MIS *ai_NewRandomMission(int owner, int kind,
                                   int x); /* 0x4b3c10, mission.h */
void ai_ShowMissions(int owner);           /* 0x4b5310, mission.c */
void cm_SetSpeedLevel(unsigned int v);     /* 0x4c3ef0, cm.h */
int cm_SendCreateNamedCharacter(int parent1, int parent2, short age, unsigned char job, int coat,
                     unsigned char sex, unsigned char faith, const char *first,
                     const char *family); /* 0x4c46d0, cm.h */
void main_GiveStartBuildings(
    int p); /* 0x534040, main.c range: gm_BuildQuery(1, 0, 6) makes the "Home-Sweet" house and hands it to character c (0x502b60) */
struct D3FLMAP;
int d3fl_ReplaceTexture(struct D3FLMAP *map, char *name,
                        int idx);                     /* 0x442210, d3_fl.c */
int cm_SendExSysMessage(unsigned char id, void *msg); /* 0x4c4db0 */
/* the animation names of a building class (0x6c4 bytes each, in the table 0x61ae08): the class kind, then the
   0x30-byte name slots of which the first 16 are used (ch_PreloadAnims gets 0x10 of them) */
typedef struct INIT_ANIMSET {
  unsigned kind;        /* 0x00, the building class (AIBLD.type) */
  char names[36][0x30]; /* 0x04 .. 0x6c3 */
} INIT_ANIMSET;
extern INIT_ANIMSET init_ClassAnims[19];
#include "anm.h"
#include "rd.h"
void d3if_Prerender(char map); /* 0x447860, d3_interface.c */
#include "menu_types.h"
#include "ch.h"
#include "f3gm.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */
extern int snd_SfxEnabled; /* 0x6f257c, sound on */
struct SBSAMPLE;
struct SBBANK;
/* 0x75e5a0, the player profile of the character creation: main_ChoosePlayer reads it from game.INI ([Network]
   Name, Familienname, Wappen, Geschlecht, Glauben) and writes the result of its stage 5, main_CreateStartCouple
   takes it for the start couple, 0x57bc30 is the default profile of the demo. Layout from those writers and
   from the registration message 0xc (0x4c46d0: short + 0xc, byte + 0xe, int + 0xf, sex + 0x13, faith + 0x14) */
#include "f3init_types.h"
#include "rd_types.h" /* G15BK, the building sites ai_Bauplaetze (rd.h cannot be included here) */
#include "ls.h"
#include "f3init.h"
#include "ahm.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "d3_int_io.h"
#include "d3_interface.h"
#include "d3_io_t.h"
#include "d3_sm.h"
#include "d3_tools.h"
#include "d3_vec.h"
#include "err.h"
#include "he.h"
#include "io_text.h"
#include "main.h"
#include "tb.h"
#include "tr.h"
#include "ts_texture.h"
#include "d3_pose.h"
#include "lc.h"
#include "menu.h"
#include "vfs.h"
#include "sv.h"
#include "sv_quickjump.h" /* SVQUICKJUMP: sv_QuickJump.panelFlag */
#include "d2_types.h"     /* D2FADE: the black fades of the scene loads */
signed char init_BuildingUniverse
    [0x22]; /* 0x76fa60, the universe of each building class's scene */
struct AIOBJ *ai_SceneObject; /* 0x76fa84 */
signed char init_ObjectUniverse
    [0x2dc]; /* 0x76faa0, the universe of each object prototype's scene (-1 = not loaded) */
struct SBSAMPLE *init_TownSounds
    [16]; /* 0x76fd80, the handles of the town's sounds (16 at most), stopped by */
AIBLD *ai_pSceneBldg; /* 0x76fdc0 */
/* 0x50a810, f3gm.c: the first kind 6 / 7 / 1 / 2 character with a job whose master is m */
void amt_InitTable(void);  /* 0x4e5cd0, amt.h */
int cm_SendCreateBuilding(unsigned char kind, int owner, void *block,
                     short flags);     /* 0x4c45c0, cm.h */
void gm_SyncMarket(unsigned p);    /* 0x4fec10, f3gm.c */
static void init_RoomNoOp(
    void); /* unlinked, folded into rmsg's static ai_MsgNoOp (below init_ShowBuildingScene); tl:0x5015e0 */
static void init_NoRoomNoOp(
    void); /* unlinked, folded into rmsg's static ai_MsgNoOp (below init_ShowBuildingScene); tl:0x501650 */
struct G15PLANT;
void ai_FavourComment(CHARACTER *a);

/* ---- the start-of-game setup rules 0x50e0d0 .. 0x50e5a0 (no strings; ROUGH drafts) ---- */

/* ---- the building scenes and the placement of the start objects 0x50dc30 .. 0x5124d0 (ROUGH drafts) ---- */

/* ---- the scene hooks and the local data of the game 0x511600 .. 0x512de0 (ROUGH drafts) ---- */

/* ---- the building scene setup 0x512e40 .. 0x514360 (ROUGH drafts) ---- */

/* ---- the town scene loading 0x5124f0 .. 0x5128d0, 0x510770, 0x510ad0, 0x513050 (ROUGH drafts) ---- */

/* 0x50d100, maps the name of the scene object o (copied: "ob_NAME_X" / "gb_NAME") to a prototype: a variant suffix "_A" .. "_H" is cut off, "ob" looks the name up in the object prototypes (the result 0x1000000 | number at D3OBJECT.pickId), "gb" in the building prototypes (0x2000000 | number), a name containing "KONTOR" is the building 0x47 (0x2000047). Returns 1 when found. */

int init_SceneNameToPrototype(D3OBJECT *o) {
  char head[0x100], rest[0x100], tail[0x80];
  char *u, *t;
  int i;

  strcpy(head, o->name);
  u = strchr(head, '_');
  if (u == 0)
    return 0;
  strcpy(rest, u + 1);
  *u = 0;
  t = strrchr(rest, '_');
  if (t != 0) {
    strcpy(tail, t);
    if (strcmp(tail, "_A") == 0 || strcmp(tail, "_B") == 0 ||
        strcmp(tail, "_C") == 0 || strcmp(tail, "_D") == 0 ||
        strcmp(tail, "_E") == 0 || strcmp(tail, "_F") == 0 ||
        strcmp(tail, "_G") == 0 || strcmp(tail, "_H") == 0)
      *t = 0;
  }
  if (strcmpi(head, "ob") == 0 || strcmpi(head + 1, "ob") == 0) {
    for (i = 0; i < 0xb9dc / 0x41; i++) {
      if (strcmpi(rest, ai_Goods[i].name) == 0) {
        o->pickId = i | INIT_PROTO_OBJECT;
        return 1;
      }
    }
    return 0;
  }
  if (strcmpi(head, "gb") != 0)
    return 0;
  for (i = 0; i < 0xca78 / 0x24d; i++) {
    if (strcmpi(rest, ai_BTypesPtr[i].name) == 0) {
      o->pickId = i | INIT_PROTO_BUILDING;
      return 1;
    }
  }
  if (strstr(rest, "KONTOR") != 0) {
    o->pickId =
        INIT_PROTO_BUILDING |
        INIT_KONTOR_BUILDING; /* the Kontor building, 0x2000000 | 0x47 */
    return 1;
  }
  return 0;
}
/* 0x50d350, the destroy callback of a scene object: removes its gfx infos and it from the quad tree d3_QuadTree */

void init_SceneObjectDestroyCB(D3OBJECT *o) {
  he_RemoveGfxInfos(o);
  if (d3_QuadTree != 0)
    d3q_RemoveObject(o, d3_QuadTree);
}
/* 0x50d380, names the scene object o after its prototype ("gb_NAME" for kind 2, p a building record; "ob_NAME" for
   kind 1, p an object instance), sets its kind (3 for a building, 0 with no mask for a building type of class 10,
   4 for an object), shows a building's tree unless its flags5a bit 0 is set, then maps the name to its prototype,
   makes p the object's owner and sets the destroy callback on its mesh */

void init_HookObject(D3OBJECT *o, void *p, int kind) {
  char *b;

  switch (kind) {
  case 2:
    b = (char *)ai_BTypesPtr + (unsigned)((AIBLD *)p)->type * 0x24d;
    sprintf(o->name, "gb_%s", b + 1);
    ((AIBLD *)p)->object = o;
    if (*b != 10) {
      o->kind = 3;
      if (o->type == 1 && (((AIBLD *)p)->flags5a & 1) == 0)
        d3if_ShowTree(o, 1);
    } else {
      o->kind = 0;
      o->mask = 0;
    }
    break;
  case 1:
    sprintf(o->name, "ob_%s", (char *)ai_Goods + ((AIOBJ *)p)->type * 0x41 + 1);
    o->kind = 4;
    break;
  }
  init_SceneNameToPrototype(o);
  o->owner = p;
  if (o->material != 0)
    o->material->freeCallback = init_SceneObjectDestroyCB;
}
/* 0x50d460, marks every scene universe as not loaded; returns 0 */

char init_ResetSceneUniverses(void) {
  memset(init_ObjectUniverse, -1, sizeof(init_ObjectUniverse));
  memset(init_BuildingUniverse, -1, sizeof(init_BuildingUniverse));
  return 0;
}
/* 0x50d490, frees the loaded scenes of the objects and building classes and the height maps of the 64 scenes */

void init_FreeScenes(void) {
  int i;

  d3if_SelectScene(0, 0);
  if (d3_QuadTree != 0) {
    d3q_FreeNode(d3_QuadTree);
    d3_QuadTree = 0;
  }
  d3if_Reset();
  i = 0;
  do {
    if (init_ObjectUniverse[i] > 0) {
      d3if_SelectScene(init_ObjectUniverse[i], 0);
      d3if_Reset();
      init_ObjectUniverse[i] = -1;
    }
    i++;
  } while (i < 0x2dc);
  i = 0;
  do {
    if (init_BuildingUniverse[i] > 0) {
      d3if_SelectScene(init_BuildingUniverse[i], 0);
      d3if_Reset();
      init_BuildingUniverse[i] = -1;
    }
    i++;
  } while (i < 0x22);
  i = 0;
  do {
    if (d3_Scenes_afa5[i].hmap != 0) {
      d3sm_Destroy(d3_Scenes_afa5[i].hmap);
      d3_Scenes_afa5[i].hmap = 0;
    }
    i++;
  } while (i < D3_MAX_SCENES);
}
/* 0x50d550, the scene object callback (a function start Ghidra missed) that allocates the building for a "gb_NAME" scene object o (0x50d100 resolved the name to the building type, bits 0x2000000 in +0x48): a new instance of the type without an owner (0x501580), for the KONTOR (type 0x47) the office of the player slot whose name is the part after the last '_' of the object name (the slot number goes to +0x65, its name to +5); the object and the building are linked (+0x61 / +0x200) and "f3_init:Gebaeude des Typs %s allokiert" is the (unused) log text. An object without a state of its own takes its parent's record. */

void init_AllocSceneBuilding(D3OBJECT *o) {
  char buf[0x100];
  char tail[0x80];
  unsigned id;
  D3OBJECT *obj;
  AIBLD *b;
  D3OBJECT *par;
  int i, kind;
  char *u;

  if (init_SceneNameToPrototype(o) != 0) {
    obj = o;
    if (obj->pickId != -1) {
      kind = obj->pickBytes[3];
      id = obj->pickId & INIT_PROTO_MASK;
      if (kind == 2 && obj->type != 0) {
        /* @original the Kontor is named by kind and index (the kind tested again, decided by VC6): the
           kind is a register value (movsx ecx, byte ptr [ebp+0x4b] / cmp ecx,2), which a single
           kind compare folds into cmp byte ptr [ebp+0x4b],2 */
        if (kind == 2 && id == INIT_KONTOR_BUILDING) {
          b = gm_CreateBuilding(INIT_KONTOR_BUILDING, 0xffff);
          u = strrchr(o->name, '_') + 1;
          strcpy(tail, u);
          for (i = 1; i < 4; i++) {
            if (ai_PlayerSlotsArr[i].name[0] == 0)
              break;
            if (stricmp(tail, ai_PlayerSlotsArr[i].name) == 0) {
              b->playerSlot = i;
              strcpy(b->name, ai_PlayerSlotsArr[i].name);
              break;
            }
          }
        } else
          b = gm_CreateBuilding(id, 0xffff);
        if (b != 0) {
          sprintf(buf, "f3_init:Geb\xe4ude des Typs %s allokiert",
                  txt_Ptrs[TXT_GEB_KEIN_GEBAEUDE_POOL + (id * 0xe - 2)]);
          b->object = o;
          obj->owner = b;
        }
      }
    }
    if (obj->type == 0) {
      par = obj->parent;
      if (par != 0)
        obj->owner = par->owner;
    }
  }
}
/* 0x50d6a0, the scene object callback (a function start Ghidra missed): an object without an owner record (D3OBJECT.owner) takes the one of its closest ancestor (D3OBJECT.parent) that has one */

void init_InheritOwner(D3OBJECT *o) {
  D3OBJECT *par;

  for (par = o->parent; o->owner == 0 && par != 0; par = par->parent)
    o->owner = par->owner;
}
/* 0x50d6d0, loads the town scene "scenes/*stadt_%s.ed3" (name n) into the current scene; the callback 0x50d730 adjusts its lights. 0 when it does not exist */

char init_LoadTownScene(char *n) {
  char buf[0x100];

  sprintf(buf, "scenes/*stadt_%s.ed3", n);
  if (d3_LoadScene(buf, 0, 0) == 0)
    return 0;
  d3_ForEachObject2(d3_DefaultScene, 0, 6, init_AdjustSceneLights);
  return 1;
}
/* 0x50d730, the callback for the light objects (type 6) of a loaded scene: a key whose blue value is unset gets
   one (the sum of its red and green times 0.05) and its green and value are scaled (0.8 / 0.5); the light's own
   colour is treated the same way, and its power is scaled (0.5) */

void init_AdjustSceneLights(D3OBJECT *o) {
  int i;

  if (o->type == 6) {
    for (i = 0; i < 7; i++) {
      if (o->light->keys[i].color.z == 0.0f) {
        o->light->keys[i].color.z =
            (o->light->keys[i].color.y + o->light->keys[i].color.x) * 0.05f;
        o->light->keys[i].color.y *= 0.8f;
        o->light->keys[i].intensity *= 0.5f;
      }
    }
    if (o->lightColor.z == 0.0f) {
      o->lightColor.z = (o->lightColor.x + o->lightColor.y) * 0.05f;
      o->lightColor.y *= 0.8f;
      o->lightParams.y *= 0.5f;
    }
  }
}
/* 0x50d7f0, loads (or reloads) the scene of the object prototype n ("scenes/*ob_%s.ed3") into a free scene slot
   (d3t_FindFreeScene), registers the callbacks 0x50d100 / 0x50d730 on it; for an already loaded slot that is
   flagged dirty (D3SCENE.dirty) it rebuilds the scene and re-places its characters: at their stored position when
   that is the origin, else at the dummy of their transport (or the object's own dummy, "dummy_EINGANG" /
   "dummy_TRANSPORTER_ENTRY" as the fallbacks). While ai_GameState is on and the frame wait is over, a "BLACK"
   fade box covers the load.
   The new-scene branch restores the clock itself and returns (its own copy of the tail), the dirty test reads
   the table entry again (not uni) */

void init_LoadObjectScene(int n) {
  int k;
  char *p;
  int uni, save;
  char buf[0x100];
  union {
    D3VECTOR vec;
    char raw[0x10];
  } tmp;
  CHARACTER **q;
  CHARACTER *o;
  struct D3OBJECT *d;
  void (*cb)(int, int, int);
  unsigned fl;
  D2FADE *bx;
  int changed;

  save = d3_CurrentScene;
  p = (char *)ai_Goods + n * 0x41;
  cb = 0;
  changed = 0;
  if (ai_GameState != 0 && !(ai_FrameWait > 0)) {
    fl = sv_FrameMask & 0xfffffff7 | 0x100080;
    bx = d2_StartFade(0, 0, (int)d2_ScreenWidth, (int)d2_ScreenHVar, "BLACK", 0x32, 1);
    k = (unsigned char)bx->flags;
    while ((k & 4) == 0) {
      sv_RunFrame(0, fl);
      k = (unsigned char)bx->flags;
    }
    d2_ReleaseFade(bx);
#ifndef REGUILD_TARGET_tl /* the TL's does not clear the screen here (tl:0x4fb9f5) */
    d2_ClearScreen();
#endif
    cb = sv_SceneLoadProgress;
  }
  if ((ai_GameFlags & GAME_SINGLE) != 0 && tb_IsFunctionOff(sv_UpdateClock) == 0) {
    tb_SetFunctionOff(sv_UpdateClock, 1);
    changed = 1;
  }
  if (init_ObjectUniverse[n] == -1) {
    uni = d3t_FindFreeScene();
    if (uni == -1)
      err_Message("init_LoadObjektScene:Could not find a free universe...");
    d3if_SelectScene(uni, 0);
    sprintf(buf, "scenes/*ob_%s.ed3", p + 1);
    strupr(buf);
    if (d3_LoadScene(buf, 0, cb) != 0) {
      d3if_SelectScene(d3_CurrentScene, 0);
      d3_ForEachObject2(d3_DefaultScene, 0, 0x1e0,
                        (void (*)(D3OBJECT *))init_SceneNameToPrototype);
      d3_ForEachObject2(d3_DefaultScene, 0, 6, init_AdjustSceneLights);
      init_ObjectUniverse[n] = uni;
      d3if_SelectScene(save, 0);
    }
    if ((ai_GameFlags & GAME_SINGLE) != 0 && changed)
      tb_SetFunctionOff(sv_UpdateClock, 0);
    return;
  } else if (d3_Scenes_afa5[init_ObjectUniverse[n]].dirty != 0) {
    uni = init_ObjectUniverse[n];
    d3if_SelectScene(uni, 0);
    sprintf(buf, "scenes/*ob_%s.ed3", p + 1);
    strupr(buf);
    if (d3_LoadScene(buf, 0, cb) != 0) {
      d3if_SelectScene(d3_CurrentScene, 0);
      d3sm_Destroy(d3_DefaultScene->hmap);
      d3_DefaultScene->hmap = 0;
      ch_GetSceneHMap(d3_DefaultScene);
      d3sm_Build(d3_DefaultScene->hmap, d3_Terrain);
      d3_ForEachObject2(d3_DefaultScene, 0, 0x1e0,
                        (void (*)(D3OBJECT *))init_SceneNameToPrototype);
      d3_ForEachObject2(d3_DefaultScene, 0, 6, init_AdjustSceneLights);
      /* the original compares the walk pointer as an int (jl): a plain pointer compare would be jb */
      for (q = ch_List; (int)q < (int)(ch_List + INIT_CHARACTER_COUNT); q++) {
        o = *q;
        if (o != 0 && o->scene == &d3_Scenes_afa5[uni]) {
          if (d3_VecEqual(&o->pos, &d3_Origin.v, 0.5f) != 0) {
            if ((o->transport != 0 &&
                 (d = d3_FindObject(0, 0x100, 0, "dummy_TRANSPORTER")) != 0) ||
                (d = ch_FindDummy()) != 0 ||
                ((d = d3_FindObject(0, 0x100, 0, "dummy_EINGANG")) != 0 ||
                 (d = d3_FindObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) !=
                     0)) {
              d3_PointToWorld(d, &d->pos, &tmp.vec);
              ch_SetPos(o, &tmp.vec, 1);
            }
          } else {
            ch_SetPos(o, &o->pos, 1);
            ch_PlaceOnGround(o, 1);
          }
        }
      }
      d3_Scenes_afa5[init_ObjectUniverse[n]].dirty = 0;
      d3if_SelectScene(save, 0);
    }
  }
  if ((ai_GameFlags & GAME_SINGLE) != 0 && changed)
    tb_SetFunctionOff(sv_UpdateClock, 0);
}
/* 0x50dba0, the name of the building kind k into out ("FRIEDHOF" for the type 0x1d, "ZIGEUNERLAGER" for 0x1f, else the prototype's name; that copy is a byte loop over the source with the destination as an offset from it, not strcpy's two-pointer form) */

int init_BuildingKindName(int k, char *out) {
  char t;
  char *s;
  int off;
  char c;

  t = ((char *)ai_BTypesPtr)[k + k * 0x24c];
  if (t == 0x1d) {
    strcpy(out, "FRIEDHOF");
    return 1;
  }
  if (t == 0x1f) {
    strcpy(out, "ZIGEUNERLAGER");
    return 1;
  }
  s = (char *)ai_BTypesPtr + k + k * 0x24c + 1;
  off = out - s;
  do {
    c = *s;
    s[off] = c;
    s++;
  } while (c);
  return 1;
}
/* 0x50dc30, loads (or reloads) the scene of the building kind k ("scenes/*gb_%s.ed3", the name
   init_BuildingKindName) into a free scene slot (kept per building class in init_BuildingUniverse); the callbacks
   0x50d100 / 0x50d730 are registered on it. Like init_LoadObjectScene for the object scenes, plus the detail level
   update of the current terrain (init_SetDetailLevel). A failed load selects the saved scene back in its own
   arm; the new-slot success and the clean-slot exit restore the clock themselves and return (own copies of the
   tail). */

void init_LoadBuildingScene(int k) {
  int save, uni, n, o, cls;
  struct D3OBJECT *d;
  int changed;
  D2FADE *bx;
  signed char *slot;
  void (*cb)(int, int, int);
  unsigned fl;
  char buf[0x104], name[0x200], name2[0x80];
  union {
    D3VECTOR vec;
    char raw[0x10];
  } tmp;
  CHARACTER **q;
  CHARACTER *co;

  save = d3_CurrentScene;
  cb = 0;
  changed = 0;
  if ((ai_GameFlags & GAME_SINGLE) != 0 && tb_IsFunctionOff(sv_UpdateClock) == 0) {
    tb_SetFunctionOff(sv_UpdateClock, 1);
    changed = 1;
  }
  slot = init_BuildingUniverse + ai_BTypesPtr[k].kind;
  if (*slot == -1) {
    if (ai_GameState != 0 &&
        (ai_FrameWait <= 0 || sv_QuickJump.panelFlag != 0)) {
      fl = sv_FrameMask & 0xfffffff7 | 0x80;
      bx = d2_StartFade(0, 0, (int)d2_ScreenWidth, (int)d2_ScreenHVar, "BLACK", 0x32,
                        1);
      n = (unsigned char)bx->flags;
      while ((n & 4) == 0) {
        sv_RunFrame(0, fl);
        n = (unsigned char)bx->flags;
      }
#ifndef REGUILD_TARGET_tl /* the TL's does not clear the screen here */
      d2_ClearScreen();
#endif
      d2_ReleaseFade(bx);
      cb = sv_SceneLoadProgress;
    }
    uni = d3t_FindFreeScene();
    if (uni == -1)
      err_Message("init_LoadGebaeudeScene:Could not find a free universe...");
    d3if_SelectScene(uni, 0);
    init_BuildingKindName(k, name);
    sprintf(buf, "scenes/*gb_%s.ed3", name);
    strupr(buf);
    sprintf(name, "init_LoadGebaeudeScene: %s", buf);
    if (d3_LoadScene(buf, 0, cb) == 0) {
      d3if_SelectScene(save, 0);
    } else {
      d3if_SelectScene(uni, 0);
      if (d3_Terrain != 0)
        init_SetDetailLevel(d3_Terrain, 1);
      d3if_SelectScene(d3_CurrentScene, 0);
      d3_ForEachObject2(d3_DefaultScene, 0, 0x160,
                        (void (*)(D3OBJECT *))init_SceneNameToPrototype);
      d3_ForEachObject2(d3_DefaultScene, 0, 6, init_AdjustSceneLights);
      *slot = uni;
      d3if_SelectScene(save, 0);
      if ((ai_GameFlags & GAME_SINGLE) != 0 && changed)
        tb_SetFunctionOff(sv_UpdateClock, 0);
      return;
    }
  } else {
    if (d3_Scenes_afa5[*slot].dirty == 0) {
      if ((ai_GameFlags & GAME_SINGLE) != 0 && changed)
        tb_SetFunctionOff(sv_UpdateClock, 0);
      return;
    }
    if (ai_GameState != 0 && !(ai_FrameWait > 0)) {
      fl = sv_FrameMask & 0xfffffff7 | 0x80;
      bx = d2_StartFade(0, 0, (int)d2_ScreenWidth, (int)d2_ScreenHVar, "BLACK", 0x32,
                        1);
      n = (unsigned char)bx->flags;
      while ((n & 4) == 0) {
        sv_RunFrame(0, fl);
        n = (unsigned char)bx->flags;
      }
#ifndef REGUILD_TARGET_tl /* the TL's does not clear the screen here */
      d2_ClearScreen();
#endif
      d2_ReleaseFade(bx);
      cb = sv_SceneLoadProgress;
    }
    cls = *slot;
    d3if_SelectScene(cls, 0);
    init_BuildingKindName(k, name2);
    sprintf(buf, "scenes/*gb_%s.ed3", name2);
    strupr(buf);
    if (d3_LoadScene(buf, 0, cb) == 0) {
      d3if_SelectScene(save, 0);
    } else {
      if (d3_Terrain != 0)
        init_SetDetailLevel(d3_Terrain, 1);
      d3if_SelectScene(d3_CurrentScene, 0);
      d3sm_Destroy(d3_DefaultScene->hmap);
      d3_DefaultScene->hmap = 0;
      ch_GetSceneHMap(d3_DefaultScene);
      d3sm_Build(d3_DefaultScene->hmap, d3_Terrain);
      d3_ForEachObject2(d3_DefaultScene, 0, 0x160,
                        (void (*)(D3OBJECT *))init_SceneNameToPrototype);
      d3_ForEachObject2(d3_DefaultScene, 0, 6, init_AdjustSceneLights);
      for (q = ch_List; (int)q < (int)(ch_List + INIT_CHARACTER_COUNT); q++) {
        co = *q;
        if (co != 0 && co->scene == &d3_Scenes_afa5[cls]) {
          if (d3_VecEqual(&co->pos, &d3_Origin.v, 0.5f) != 0) {
            if ((co->transport != 0 &&
                 (d = d3_FindObject(0, 0x100, 0, "dummy_TRANSPORTER")) != 0) ||
                (d = ch_FindDummy()) != 0 ||
                ((d = d3_FindObject(0, 0x100, 0, "dummy_EINGANG")) != 0 ||
                 (d = d3_FindObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) !=
                     0)) {
              /* d + 0x4c: D3OBJECT.pos, the dummy's position */
              d3_PointToWorld(d, &d->pos, &tmp.vec);
              ch_SetPos(co, &tmp.vec, 1);
            }
          } else {
            ch_SetPos(co, &co->pos, 1);
          }
        }
      }
      d3_Scenes_afa5[*slot].dirty = 0;
      d3if_SelectScene(save, 0);
    }
  }
  if ((ai_GameFlags & GAME_SINGLE) != 0 && changed)
    tb_SetFunctionOff(sv_UpdateClock, 0);
}
/* 0x50e0d0, the start of a new game: the first 16 character records are opened in the game - every occupied
   record of the kinds 0 .. 4 gets a start purse (the field INIT_FIELD_MONEY: rand() & 0xffff + 10 through the
   player factor) as a field block of its own. Then the two judges are created (kind 0xc, money 0x12) in one
   send group and fetched back through their send slots as ai_JudgeCatholic / ai_JudgeProtestant, whose
   religion field (AICHAR.faith) is set to 0 / 1 in a second group; eight characters of the kind 0
   (money rand(8) + 0x10, the 6th argument rand(3) + 4) follow in a third and eight of the kind 0xb (the 7th
   argument 0x13, each one also announced as a trade message from object -2) in a fourth; every group is
   waited for by pumping the queue. The message senders leave their send slot in eax where cm.h's prototypes
   say void, so the calls are made through 8-argument int function pointers. No caller in the exe.
   The purse goes through its own address-taken local (money), so the two judge send slots stay in registers. Caller: 0x511400 at 0x511423 (the new-game setup). Readability done: Q1 init_StartNewGame, Q2 cleared, Q3 INIT_START_CHARACTERS_END, Q4 AICHAR view, Q5 marker removed, Q6 described. */

void init_StartNewGame(int unused) {
  AICHAR *c;
  int i;
  int rec[16]; /* the send slots of the created characters (never read) */
  int m;
  int money;
  int w1, w2;

  rand(); /* the first random value of the game is dropped */
  c = &ai_Chars[0];
  do {
    if (c->id != 0xffff && c->kind < 5) {
      money = gm_PlayerFactor(util_Random(0x122) + 10, ai_OwnPlayer);
      cm_BeginFieldBlock(c, c->netId);
      cm_AddFieldValues(4, 1, INIT_FIELD_MONEY, &money);
      cm_SendFieldDeltas();
    }
    c++;
  } while ((intptr_t)c < INIT_START_CHARACTERS_END);
  cm_BeginSendGroup();
  w1 = cm_SendCreateCharacter(AICHAR_JUDGE, -1, -1, 0x12, -1, 0, 0, 0);
  w2 = cm_SendCreateCharacter(AICHAR_JUDGE, -1, -1, 0x12, -1, 0, 0, 0);
  cm_EndSendGroup();
  i = cm_SendGroupState();
  while (i == 0) {
    cm_FlushSendQueue();
    cm_ReceiveMessages();
    cm_ExecCommands();
    i = cm_SendGroupState();
  }
  ai_JudgeCatholic = (struct AICHAR *)cm_GetSlotValue(w1);
  ai_JudgeProtestant = (struct AICHAR *)cm_GetSlotValue(w2);
  cm_BeginSendGroup();
  m = 0;
  cm_BeginFieldBlock(ai_JudgeCatholic, ai_JudgeCatholic->netId);
  cm_AddFieldDelta(1, 1, (char *)&ai_JudgeCatholic->faith - cm_FieldObject, &m);
  cm_SendFieldDeltas();
  m = 1;
  cm_BeginFieldBlock(ai_JudgeProtestant, ai_JudgeProtestant->netId);
  cm_AddFieldDelta(1, 1, (char *)&ai_JudgeProtestant->faith - cm_FieldObject,
                   &m);
  cm_SendFieldDeltas();
  cm_EndSendGroup();
  i = cm_SendGroupState();
  while (i == 0) {
    cm_FlushSendQueue();
    cm_ReceiveMessages();
    cm_ExecCommands();
    i = cm_SendGroupState();
  }
  cm_BeginSendGroup();
  i = 0;
  do {
    rec[i] = cm_SendCreateCharacter(AICHAR_WORKER, -1, -1, util_Random(8) + 0x10, -1,
                                    (char)util_Random(3) + 4, 0, 0);
    i++;
  } while (i < 8);
  cm_EndSendGroup();
  i = cm_SendGroupState();
  while (i == 0) {
    sv_PumpNet();
    i = cm_SendGroupState();
  }
  cm_BeginSendGroup();
  i = 0;
  do {
    rec[i] = cm_SendCreateCharacter(AICHAR_GUARD, -1, -1, util_Random(8) + 0x10, -1, 0,
                                    0x13, 0);
    cm_SendExSellObject(-2, -1, ob_DOLCH, 1, ai_OwnPlayer, 0);
    i++;
  } while (i < 8);
  cm_EndSendGroup();
  i = cm_SendGroupState();
  while (i == 0) {
    sv_PumpNet();
    i = cm_SendGroupState();
  }
}
/* 0x50e330, creates the n opponents of a new game (the count is the player slots minus the human players, the
   list holds m free object prototypes; its caller 0x511400 (at 0x511547) clears the prototypes the existing characters already
   use): per opponent a prototype prm is taken from the list (an entry of 0 is skipped, the walk starts at a
   random index, steps by 1 or 3 and clears the entry it uses), the opponent's character record is created as
   message 0xb kind 5 (0x4c4650, money 0x10), its difficulty k is ai_Rivals[i] (0 .. 4) and it is paid with the
   difficulty's price[k] (500 / 750 / 1000 / 20000 / 40000) through the player factor (0x4c4880), plus a
   random 5000 .. 9999 when init_BonusStart is set. After the group came through, the five skill bytes at +0x80 of every
   created record are moved by the difficulty's delta[k] (-31 / -21 / 0 / +42 / +84, the upper clamp
   through a float compare against 252.0f, the lower one through the byte guard) as single field values
   (0x4c3d90) of the message 0x17 block; the difficulty 2 opponents are left alone and every opponent's block is
   sent on its own. */

void init_CreateOpponents(int n, int m, int *list) {
  int prm;
  int price[5];
  int delta[5];
  int ids[8];
  int i, j, cnt, idx, step, v;
  AICHAR *pc;

  prm = 0;
  i = 0;
  idx = util_Random(m);
  step = util_Random(2) != 0 ? 1 : 3;
  price[0] = 500;
  price[1] = 750;
  price[2] = 1000;
  price[3] = 20000;
  price[4] = 40000;
  delta[0] = -31;
  delta[1] = -21;
  delta[2] = 0;
  delta[3] = 42;
  delta[4] = 84;
  cm_BeginSendGroup();
  for (; i < n; i++) {
    for (cnt = m; cnt != 0;) {
      if (list[idx] != 0) {
        prm = list[idx];
        list[idx] = 0;
        break;
      }
      cnt--;
      idx = (idx + step) % m;
    }
    ids[i] = cm_SendCreateCharacter(AICHAR_COMPUTER, -1, -1, 0x10, -1, prm, 0, 2);
    cm_SendMoveGoods(-2, -1, ai_OwnPlayer,
                     gm_PlayerFactor(price[ai_Rivals[i]], ai_OwnPlayer));
    if (init_BonusStart != 0)
      cm_SendMoveGoods(-2, -1, ai_OwnPlayer,
                       gm_PlayerFactor(util_Random(5000) + 5000, ai_OwnPlayer));
  }
  cm_EndSendGroup();
  while (cm_SendGroupState() == 0) {
    cm_FlushSendQueue();
    cm_ReceiveMessages();
    cm_ExecCommands();
  }
  cm_BeginSendGroup();
  for (i = 0; i < n; i++) {
    pc = (AICHAR *)cm_GetSlotValue(ids[i]);
    if (ai_Rivals[i] != 2) {
      cm_BeginFieldBlock(pc, pc->netId);
      for (j = 0; j < 5; j++) {
        unsigned char b;
        v = pc->skills[j] + delta[ai_Rivals[i]];
        v = (int)(252.0f < v ? 252.0f : v);
        b = v < 0 ? 0 : v;
        cm_AddFieldValue(1, 1, (char *)&pc->skills[j] - cm_FieldObject, &b);
      }
      cm_SendFieldValues();
    }
  }
  cm_EndSendGroup();
  while (cm_SendGroupState() == 0) {
    cm_FlushSendQueue();
    cm_ReceiveMessages();
    cm_ExecCommands();
  }
}
/* 0x50e5a0, lays out the n offices of the list ids (the office indexes, a byte each) in a row: every office x
   is the slot table tab[] (24 39 51 63 69 18 57 6 12 30 75 94 88 81 45, a back-and-forth of the 232-wide row)
   minus half the level of the office's kind (amt_GetOffice -> the AMTREC kind at +8, amt_GetKindLevel), written
   to out[i]; the slot index starts at a random one and wraps through the table. Returns nothing (the
   one caller ignores eax; the idiv's quotient is a by-product of the % 15). */

void init_PlaceOffices(int n, int *out, int *ids) {
  int tab[15];
  unsigned s;
  int *q;
  int w;
  AMTREC rec;

  tab[0] = 0x18;
  tab[1] = 0x27;
  tab[2] = 0x33;
  tab[3] = 0x3f;
  tab[4] = 0x45;
  tab[5] = 0x12;
  tab[6] = 0x39;
  tab[7] = 6;
  tab[8] = 0xc;
  tab[9] = 0x1e;
  tab[10] = 0x4b;
  tab[11] = 0x5e;
  tab[12] = 0x58;
  tab[13] = 0x51;
  tab[14] = 0x2d;
  s = util_Random(0xf);
  if (0 < n) {
    q = out;
    do {
      amt_GetOffice(((unsigned char *)ids)[(char *)q - (char *)out], &rec);
      w = amt_GetKindLevel(rec.kind);
      *q = tab[s] - w / 2;
      s = (int)(s + 1) % 0xf;
      q++;
    } while (--n != 0);
  }
}
/* 0x50e690, the start population of a new town: the ages t[0..29] (the six groups of 4 / 6 shuffled by
   gm_Shuffle, each plus a random 0 .. 2), the characters already there (the first 12 who ai_WorksForMaster and
   are not kind 5) into f0, the free slots filled through cm_SendCreateCharacter (kind 3, up to three of the kind
   0x10 beyond the 13th), then for each character its age (t[k], through gm_AgeCharacter), job and money (the
   office of ids[k]: amt_GetOffice -> amt_GetKind, the age / money tables lv[] / money[]:
   1 3 3 4 4 5 6 7 7 7 and 1000 10000 10000 20000 20000 40000 50000 60000 80000 100000, the money through
   gm_PlayerFactor), the office flags (field 0x1cc) and the first office of the kinds 0x23 .. 0x25, then the
   spouses of the unmarried (cm_SendRelations both ways, a child of kind 8 when the age gap is above 5), and
   eight extra pairs of the kind 3 characters. Sends the field blocks / characters over the network; returns 1. */

int init_CreateStartCharacters(int unused) {
  int cnt = 0;
  int t[30] = {
      0x10, 0x12, 0x14, 0x18, 0x10, 0x12, 0x14, 0x18, 0x10, 0x12, 0x14,
      0x18, 0x16, 0x18, 0x19, 0x1b, 0x1d, 0x1d, 0x16, 0x18, 0x19, 0x1b,
      0x1d, 0x1d, 0x19, 0x1b, 0x1d, 0x20, 0x22, 0x25}; /* the start ages, in shuffled groups of 4 / 6 */
  int lv[10];    /* the base of field 0xd per office level (plus rand(2)) */
  int money[10]; /* the start money per office level */
  int ids[30];
  int out[30];
  AICHAR *f0[30];
  AICHAR *ch, *q, *u, *v;
  AMTREC rec, ob1, ob2, ob3;
  AMTKIND kind;
  int i, n, k, j, h, w;
  int msg3;
  char msg5;
  char c;

  gm_Shuffle(4, t);
  gm_Shuffle(4, t + 4);
  gm_Shuffle(4, t + 8);
  gm_Shuffle(6, t + 12);
  gm_Shuffle(6, t + 18);
  gm_Shuffle(6, t + 24);
  memset(f0, 0, sizeof(f0));
  /* @original the age loop walks t by byte offset (add esi,4 / cmp esi,0x78): VC6 keeps the plain index
     loop over t[i] at i * 4 */
  for (i = 0; i < 30 * 4; i += 4) {
    int *age = (int *)((char *)t + i);

    *age += util_Random(3);
  }
  n = 0;
  for (i = 0; i < 0x300; i++) {
    if (n >= 30)
      break;
    if (n >= 12)
      break;
    if (ai_WorksForMaster(&ai_Chars[i]) != 0 && ai_Chars[i].kind != AICHAR_COMPUTER) {
      f0[n] = &ai_Chars[i];
      n++;
    }
  }
  for (i = 0; i < 30; i++)
    ids[i] = i;
  gm_Shuffle(4, ids);
  gm_Shuffle(4, ids + 4);
  gm_Shuffle(4, ids + 8);
  gm_Shuffle(6, ids + 12);
  gm_Shuffle(6, ids + 18);
  gm_Shuffle(6, ids + 24);
  init_PlaceOffices(30 - n, out + n, ids + n);
  for (i = n; i < 30; i++) {
    cm_BeginSendGroup();
    if (cnt < 3 && i * 4 > 0x30 && util_Random(4) == 0) {
      h = cm_SendCreateCharacter(AICHAR_NEW_AVATAR, -1, -1, 0x10, -1, 0, 0, 0);
      cnt++;
    } else {
      h = cm_SendCreateCharacter(AICHAR_CITIZEN, -1, -1, 0x10, -1, (unsigned char)out[i], 0,
                                 2);
    }
    cm_EndSendGroup();
    while (cm_SendGroupState() == 0) {
      cm_FlushSendQueue();
      cm_ReceiveMessages();
      cm_ExecCommands();
    }
    f0[i] = (AICHAR *)cm_GetSlotValue(h);
  }
  lv[0] = 1;
  lv[1] = 3;
  lv[2] = 3;
  lv[3] = 4;
  lv[4] = 4;
  lv[5] = 5;
  lv[6] = 6;
  lv[7] = 7;
  lv[8] = 7;
  lv[9] = 7;
  money[0] = 1000;
  money[1] = 10000;
  money[2] = 10000;
  money[3] = 20000;
  money[4] = 20000;
  money[5] = 40000;
  money[6] = 50000;
  money[7] = 60000;
  money[8] = 80000;
  money[9] = 100000;
  for (k = 0; k < 30; k++) {
    unsigned short age;
    unsigned lvl;

    lvl = 2;
    amt_GetOffice((unsigned char)ids[k], &rec);
    amt_GetKind(rec.kind, &kind);
    age = (unsigned short)t[k];
    msg5 = (char)(util_Random(0x2a) + ((int)(kind.level) / 3 + 1) * 21.0f);
    lvl = util_Random(2) + lv[kind.level];
    /* @original the money index is converted apart from the lv index (the level loaded once, masked twice:
       and ecx,0xff / and eax,0xff); the plain money[kind.level] shares lv's level * 4 */
    w = money[(unsigned)(char)kind.level & 0xff];
    msg3 = gm_PlayerFactor(w - (int)(util_RandomF() * w * -0.5f), ai_OwnPlayer);
    ch = f0[k];
    cm_SendMoveGoods(ch->netId, -1, ai_OwnPlayer, msg3);
    cm_BeginFieldBlock(ch, ch->netId);
    cm_AddFieldDelta(1, 1, AI_FIELD(AICHAR, level), &lvl);
    if (ch->kind == AICHAR_CITIZEN) {
      cm_AddFieldDelta(1, 1, AI_FIELD(AICHAR, skills[4]), &msg5);
      if (util_Random(2) != 0) {
        unsigned cash;
        float fl;

        fl = util_RandomF() + 1.0f;
        cash = (unsigned)(((util_Random(8) + 1) * fl) * (msg3 * 0.01f));
        cm_AddFieldDelta(4, 1, 0x1ac, &cash);
      }
    }
    cm_SendFieldDeltas();
    gm_AgeCharacter(ch, age);
    j = amt_SendOfficeOwner((unsigned char)ids[k], ch, 0xff);
    while (j != -1 && cm_GetSlotState(j) == CM_SLOT_PENDING)
      sv_PumpNet();
    c = ch->officeKind;
    if (c == 0x18 || c == 0x1a || c == 0x1b) {
      j = cm_SendSetField(ch->netId, AI_FIELD(AICHAR, flags1cc), 4, 0x80, 0);
    } else if (c == 0x16 || c == 0x17 || c == 0x19) {
      j = cm_SendSetField(ch->netId, AI_FIELD(AICHAR, flags1cc), 4, 0x40, 0);
    } else {
      j = -1;
    }
    while (j != -1 && cm_GetSlotState(j) == CM_SLOT_PENDING)
      sv_PumpNet();
    c = ch->officeKind;
    if (c == 0x1b) {
      amt_GetFirstOffice(0x25, &ob1);
      amt_SendOfficeOwner(ob1.idx, ch, 0xff);
    } else if (c == 0x1a) {
      amt_GetFirstOffice(0x24, &ob2);
      amt_SendOfficeOwner(ob2.idx, ch, 0xff);
    } else if (c == 0x19) {
      amt_GetFirstOffice(0x23, &ob3);
      amt_SendOfficeOwner(ob3.idx, ch, 0xff);
    }
  }
  do {
    u = 0;
    v = 0;
    for (k = 0; k < 30 && !(u && v); k++) {
      q = f0[k];

      if (q->age >= 0x17) {
        if (u == 0 && q->sex == 0 && q->relatives[0] == -1)
          u = q;
        else if (v == 0 && q->sex == 1 && q->relatives[0] == -1)
          v = q;
      }
    }
    if (u != 0 && v != 0) {
      n = v->age - 0x12;
      cm_BeginFieldBlock(u, u->netId);
      cm_AddFieldDelta(4, 1, AI_FIELD(AICHAR, relatives[0]), &v->netId);
      cm_SendFieldDeltas();
      cm_BeginFieldBlock(v, v->netId);
      cm_AddFieldDelta(4, 1, AI_FIELD(AICHAR, relatives[0]), &u->netId);
      cm_SendFieldDeltas();
      if (n > 5) {
        unsigned lvl;

        w = gm_TitleNumber(
            gm_TitleGroup(util_Random(2) != 0 ? u->jobId : v->jobId), 1);
        lvl = 2;
        j = cm_SendCreateCharacter(AICHAR_CHILD, u->netId, v->netId, n, -1, w, 0, 2);
        while (j != -1 && cm_GetSlotState(j) == CM_SLOT_PENDING)
          sv_PumpNet();
        ch = (AICHAR *)cm_GetSlotValue(j);
        cm_SendMoveGoods(ch->netId, -1, ai_OwnPlayer,
                         (util_Random(0x400) + 0x200) * 0x20);
        cm_BeginFieldBlock(ch, ch->netId);
        cm_AddFieldDelta(1, 1, AI_FIELD(AICHAR, level), &lvl);
        cm_SendFieldDeltas();
      }
      cm_SendRelations(u->netId, v->netId, util_Random(0x20) + 0x60, 0);
      j = cm_SendRelations(v->netId, u->netId, util_Random(0x20) + 0x60, 0);
      while (j != -1 && cm_GetSlotState(j) == CM_SLOT_PENDING)
        sv_PumpNet();
    }
  } while (u != 0 && v != 0);
  for (i = 8; i != 0; i--) {
    unsigned lvl, num;

    lvl = 2;
    num = util_Random(9) + 1;
    h = cm_SendCreateCharacter(
        3, -1, -1, util_Random(4) + 0xf, -1,
        gm_TitleNumber(util_Random(0xc) + 1, util_Random(2) + 1), 0, 0);
    while (h != -1 && cm_GetSlotState(h) == CM_SLOT_PENDING)
      sv_PumpNet();
    ch = (AICHAR *)cm_GetSlotValue(h);
    cm_SendMoveGoods(ch->netId, -1, ai_OwnPlayer,
                     (util_Random(0x400) + 0x200) * 0x20);
    cm_BeginFieldBlock(ch, ch->netId);
    cm_AddFieldDelta(1, 1, AI_FIELD(AICHAR, level), &lvl);
    cm_AddFieldDelta(1, 1, AI_FIELD(AICHAR, prevOffice), &num);
    cm_SendFieldDeltas();
    h = cm_SendCreateCharacter(
        3, -1, -1, util_Random(4) + 0xe, -1,
        gm_TitleNumber(util_Random(0xc) + 1, util_Random(2) + 1), 0, 1);
    while (h != -1 && cm_GetSlotState(h) == CM_SLOT_PENDING)
      sv_PumpNet();
    ch = (AICHAR *)cm_GetSlotValue(h);
    cm_SendMoveGoods(ch->netId, -1, ai_OwnPlayer,
                     (util_Random(0x400) + 0x200) * 0x20);
    cm_BeginFieldBlock(ch, ch->netId);
    cm_AddFieldDelta(1, 1, AI_FIELD(AICHAR, level), &lvl);
    cm_AddFieldDelta(1, 1, AI_FIELD(AICHAR, prevOffice), &num);
    cm_SendFieldDeltas();
  }
  hmt_Begin();
  return 1;
}
/* 0x50f0b0, the opening objects of the buildings of the types 0x20 / 0x1f / 0x1e: for each building the objects 0xff / 0xfe are made (0x500190) and the goods of the type (0x1b7 .. 0x1c0) are put into them (0x4c4880), the first one with a random extra amount */

void init_CreateOpeningObjects(void) {
  int types[4];
  int *tp;
  int t;
  AIBLD *b;
  AIOBJ *o1, *o2;
  int i, g, k;
  int goods[8];

  types[0] = 0x20;
  t = 0x20;
  types[1] = 0x1f;
  types[2] = 0x1e;
  types[3] = 0;
  tp = types;
  do {
    b = gm_BuildQuery(1, 0, t);
    while (b != 0) {
      o1 = gm_Query(b->objList, 1, 0, ob_POTENTIAL);
      o2 = gm_Query(b->objList, 1, 0, ob_ROHSTOFFVORKOMMEN);
      if (o1 == 0)
        o1 = gm_CreateObject(b->id, ob_POTENTIAL, 1);
      if (o2 == 0)
        o2 = gm_CreateObject(b->id, ob_ROHSTOFFVORKOMMEN, 1);
      for (i = 0; i < 8; i++)
        goods[i] = 0;
      switch (t) {
      case 0x1e:
        goods[1] = ob_BUCHE;
        goods[0] = ob_KIEFER;
        goods[2] = ob_EICHE;
        break;
      case 0x1f:
        goods[1] = ob_GRANIT_ROH;
        goods[0] = ob_LEHM;
        goods[2] = ob_SCHIEFER_ROH;
        break;
      case 0x20:
        goods[1] = ob_GOLDERZ_ROH;
        goods[0] = ob_EISENERZ_ROH;
        goods[2] = ob_SILBERERZ_ROH;
        goods[3] = ob_EDELSTEINE_ROH;
        break;
      }
      i = 0;
      do {
        g = goods[i];
        if (g != 0) {
          if (b->type == gb_WALDSTUECK) {
            cm_SendExSellObject(o1->objId, -1, g, 2, ai_OwnPlayer, 0);
          } else {
            cm_SendExSellObject(o1->objId, -1, g, 2 - (i != 0), ai_OwnPlayer,
                                0);
            if (i == 0) {
              cm_SendExSellObject(o2->objId, -1, goods[0],
                                  util_Random(0x14) + 0x14, ai_OwnPlayer, 0);
            }
          }
          switch (g) {
          case ob_EISENERZ_ROH:
            k = ob_EISEN;
            break;
          case ob_GOLDERZ_ROH:
            k = ob_GOLD;
            break;
          case ob_SILBERERZ_ROH:
            k = ob_SILBER;
            break;
          case ob_EDELSTEINE_ROH:
            k = ob_EDELSTEIN;
            break;
          case ob_KIEFER:
            k = ob_KIEFERNBRETT;
            break;
          case ob_BUCHE:
            k = ob_BUCHENBRETT;
            break;
          case ob_EICHE:
            k = ob_EICHENBRETT;
            break;
          case ob_GRANIT_ROH:
            k = ob_GRANIT;
            break;
          case ob_SCHIEFER_ROH:
            k = ob_SCHIEFER;
            break;
          default:
            goto next;
          }
          cm_SendExSellObject(o1->objId, -1, k, 2 - (i != 0), ai_OwnPlayer, 0);
        }
      next:
        i++;
      } while (i < 8);
      b = gm_BuildNext();
    }
    tp++;
    t = *tp;
  } while (t != 0);
}
/* 0x50f340, the market stalls of the town: for every market building (prototype 0x47) the two stall objects
   of its object list - 0x1db the sale stall, 0x1dc the purchase stall - get the number of goods in the
   city's import list (0x1db) / export list (0x1dc) (the 16 words at +0x2ac / +0x2cc of the owner city's
   player slot) as their count field, the capacity 4, and both directions of the goods are sent to the
   clients (0x4c4880) */

void init_StockMarketStalls(void) {
  AIBLD *b;
  AIOBJ *st;
  int owner, n, i;

  b = gm_BuildQuery(1, 0, INIT_KONTOR_BUILDING);
  while (b != 0) {
    owner = b->playerSlot;
    st = gm_Query(b->objList, 2, 0, ob_IMPORTLAGER, 6);
    if (st != 0) {
      n = 0;
      for (i = 0; i < 0x10; i++) {
        if (ai_PlayerSlotsArr[owner].import[i] != 0)
          n++;
      }
      cm_BeginFieldBlock(st, st->objId);
      cm_AddFieldDelta(1, 1, (char *)&st->kindData - cm_FieldObject, &n);
      n = 4;
      cm_AddFieldDelta(4, 1, (char *)&st->count - cm_FieldObject, &n);
      cm_SendFieldDeltas();
      for (i = 0; i < 0x10; i++) {
        if (ai_PlayerSlotsArr[owner].import[i] != 0) {
          cm_SendExSellObject(st->objId, -1, ai_PlayerSlotsArr[owner].import[i], 1,
                              ai_OwnPlayer, 0);
          cm_SendExSellObject(-1, st->objId, ai_PlayerSlotsArr[owner].import[i], 1,
                              ai_OwnPlayer, 0);
        }
      }
    }
    st = gm_Query(b->objList, 2, 0, ob_EXPORTLAGER, 6);
    if (st != 0) {
      n = 0;
      for (i = 0; i < 0x10; i++) {
        if (ai_PlayerSlotsArr[owner].export[i] != 0)
          n++;
      }
      cm_BeginFieldBlock(st, st->objId);
      cm_AddFieldDelta(1, 1, (char *)&st->kindData - cm_FieldObject, &n);
      n = 4;
      cm_AddFieldDelta(4, 1, (char *)&st->count - cm_FieldObject, &n);
      cm_SendFieldDeltas();
      for (i = 0; i < 0x10; i++) {
        if (ai_PlayerSlotsArr[owner].export[i] != 0) {
          cm_SendExSellObject(st->objId, -1, ai_PlayerSlotsArr[owner].export[i], 1,
                              ai_OwnPlayer, 0);
          cm_SendExSellObject(-1, st->objId, ai_PlayerSlotsArr[owner].export[i], 1,
                              ai_OwnPlayer, 0);
        }
      }
    }
    b = gm_BuildNext();
  }
}
/* 0x50f570, init_Betrieb (the error text "init_Betrieb(): costs are zero" 0x622fe0): stocks a producer
   building b of the classes 1 / 4 (gm_BuildingClass). The first object 0xff of the building that is not
   a kind 0x25 good opens the recipe list: its object list (gm_Query kind 5) is walked while the good's
   prototype name starts with '%'; the four (weight, recipe) pairs at +0x26 / +0x2e of that prototype give the
   cost sum - the price of each recipe (gm_ItemPrice 0x5087f0) times its weight, truncated - and the amount is
   24000 / sum as a float division for the prototype kind 0x15, 16000 / sum
   as an integer one otherwise, at least 1. Each
   recipe is then sent into the stall (the object kind 4) in the amount times its weight, capped at the
   stall's stock (gm_ListStock 0x50ab50); 0xffff recipe slots are skipped, a 0 slot ends the list.
   The error text fires when the sum is zero. */

void init_Betrieb(AIBLD *b) {
  int cls, i, sum, n, v;
  char *p;
  AIOBJ *o1, *st;
  AIGOOD *g;

  cls = gm_BuildingClass(b->type);
  p = (char *)ai_BTypesPtr + (unsigned)b->type * 0x24d;
  if (cls != 1 && cls != 4)
    return;
  o1 = gm_Query(b->objList, 1, 0, ob_POTENTIAL);
  if (o1 == 0)
    return;
  st = gm_Query(o1->list, 1, 5);
  if (st == 0)
    return;
  while (st != 0 && ai_Goods[st->type].type == '%')
    st = gm_QueryNext();
  if (st == 0)
    return;
  sum = 0;
  g = &ai_Goods[st->type];
  for (i = 0; i < 4; i++) {
    if (g->in[i] == 0)
      break;
    if (g->in[i] != 0xffff)
      sum += (int)(gm_ItemPrice(g->in[i], 100) * g->need[i]);
  }
  if (sum != 0) {
    if (*p == 0x15)
      n = (int)(24000.0f / sum);
    else
      n = 16000 / sum;
    if (n <= 1)
      n = 1;
    st = gm_Query(b->objList, 1, 4, 5);
    if (st == 0)
      return;
    for (i = 0; i < 4; i++) {
      if (g->in[i] == 0)
        return;
      if (g->in[i] != 0xffff) {
        v = g->need[i] * n;
        if (v < gm_ListStock(st, g->in[i]))
          n = v;
        else
          n = gm_ListStock(st, g->in[i]);
        cm_SendExSellObject(st->objId, -1, g->in[i], n, ai_OwnPlayer, 0);
      }
    }
  } else {
    err_Message("init_Betrieb(): costs are zero");
  }
}
/* 0x50f750, the opening of a new building b (gm_BuildingClass): its owner pays in the kind 0x136 good
   (the prototype kind 9, plus a 500 fee moved to its character through gm_PlayerFactor / cm_SendMoveGoods) or
   the 0x134 good (every other kind except 4 / 0x10 / 0x13); then the building's person is sent
   (cm_SendHire, or a grave for the cemetery kind 0x1d) and - once the send slot is answered
   (cm_RequestChrMoveToUniverse) - placed at its "dummy_EINGANG" entrance object, except for the homes
   (gm_IsHomeType); finally the building is stocked (init_Betrieb) */

void init_OpenBuilding(AIBLD *b) {
  unsigned char *p;
  char k;
  int h, r, v;
  AICHAR *ch;
  AIOBJ *ent;

  gm_BuildingClass(b->type);
  p = (unsigned char *)ai_BTypesPtr + (unsigned)b->type * 0x24d;
  k = *p;
  if (k == 9) {
    cm_SendExSellObject(b->id, -1, ob_KARREN_GROSS, 1, ai_OwnPlayer, 0);
    v = gm_PlayerFactor(500, ai_OwnPlayer);
    ch = &ai_Chars[b->owner];
    cm_SendMoveGoods(ch->netId, -1, ai_OwnPlayer, v);
  } else if (k != 4 && k != 0x10 && k != 0x13) {
    cm_SendExSellObject(b->id, -1, ob_KARREN, 1, ai_OwnPlayer, 0);
  }
  k = *p;
  if (k != 9) {
    if (k == 4 || k == 0x10 || k == 0x13 || k == 0x1d) {
      if (k == 0x1d) {
        h = gv_SendGrave(b);
      } else {
        if (!AICHAR_IS_HUMAN(ai_Chars[b->owner].kind))
          cm_SendHire(b, AICHAR_WORKER, p[0x230], 0);
        h = cm_SendHire(b, AICHAR_WORKER, p[0x230], 0);
      }
    } else {
      h = cm_SendHire(b, AICHAR_WORKER, p[0x230], 0);
    }
    r = cm_GetSlotState(h);
    while (r == CM_SLOT_PENDING) {
      sv_PumpNet();
      r = cm_GetSlotState(h);
    }
    ch = (AICHAR *)cm_GetSlotValue(h);
    if (gm_IsHomeType(b) == 0) {
      ent = gm_BuildingMainObject(b);
      if (ent != 0)
        cm_RequestChrMoveToUniverse(ch->netId, b->id, ent->objId,
                                    "dummy_EINGANG");
    } else {
      cm_RequestChrMoveToUniverse(ch->netId, b->id, -1, "dummy_EINGANG");
    }
  }
  init_Betrieb(b);
}

unsigned char init_Detail =
    2; /* 0x61adf8, the detail level of the scene (4 = high / 2 / 1 = low, a byte) */
float init_SoundVolume =
    0.699999988f; /* 0x61adfc, 0.7f: the volume factor of a started town sound ( */
int init_ShopScript =
    -1; /* 0x61ae00, the handle of the shopping script running in the town scene (-1 = none; */
INIT_ANIMSET init_ClassAnims[19] = {{20,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "gestik/kinn_kratzen",
                                      "gestik/kopf_kratzen",
                                      "gestik/bein_kratzen",
                                      "arbeit/mist_schaufeln",
                                      "arbeit/neufegen2",
                                      "arbeit/schweissab",
                                      "arbeit/schmieden",
                                      "",
                                      "",
                                      "spezial/runterbeug_such",
                                      "spezial/einhand_vom_tisch",
                                      "spezial/einhand_vom_tisch",
                                      "gestik/herranwinken",
                                      "gestik/gespraech1",
                                      "gestik/gespraech5",
                                      "gestik/gespraech6",
                                      "gestik/manipulieren_stehend",
                                      "gestik/zeigen",
                                      "gestik/kopf_nicken",
                                      "gestik/steh_noise7",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "spezial/auf_tisch_legen",
                                      "spezial/meckern",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {5,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "gestik/gespraech1",
                                      "gestik/kopf_nicken",
                                      "gestik/steh_noise7",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/kinn_kratzen",
                                      "gestik/kopf_kratzen",
                                      "gestik/haende_reiben",
                                      "arbeit/schreiben",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {7,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "sitzend/hinsetzen",
                                      "sitzend/aufstehen",
                                      "gestik/manipulieren_stehend",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/bein_kratzen",
                                      "gestik/zeigen",
                                      "spezial/runterbeug_such",
                                      "spezial/einhand_vom_tisch",
                                      "arbeit/neufegen2",
                                      "",
                                      "",
                                      "gestik/gespraech1",
                                      "gestik/kopf_nicken",
                                      "gestik/steh_noise7",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {6,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "sitzend/sitz_noise2",
                                      "sitzend/sitz_noise3",
                                      "sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "sitzend/aufstehen",
                                      "sitzend/hinsetzen",
                                      "sitzend/wuerfeln",
                                      "spezial/meckern",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {8,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "gestik/manipulieren_sitzend",
                                      "spezial/runterbeug_such",
                                      "spezial/einhand_vom_tisch",
                                      "spezial/auf_tisch_legen",
                                      "spezial/meckern",
                                      "",
                                      "sitzend/hinsetzen",
                                      "sitzend/aufstehen",
                                      "sitzend/sitz_noise3",
                                      "sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "sitzend/sitzgespraech3",
                                      "gestik/gespraech1",
                                      "gestik/kopf_nicken",
                                      "gestik/steh_noise7",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/kinn_kratzen",
                                      "gestik/kopf_kratzen",
                                      "gestik/bein_kratzen",
                                      "gestik/herranwinken",
                                      "gestik/gespraech5",
                                      "gestik/gespraech6",
                                      "gestik/zeigen",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {14,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "sitzend/hinsetzen",
                                      "sitzend/aufstehen",
                                      "sitzend/sitz_noise3",
                                      "spezial/meckern",
                                      "spezial/runterbeug_such",
                                      "spezial/einhand_vom_tisch",
                                      "spezial/auf_tisch_legen",
                                      "arbeit/umruehren_auftisch",
                                      "",
                                      "sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "gestik/zeigen",
                                      "gestik/kinn_kratzen",
                                      "gestik/kopf_kratzen",
                                      "gestik/bein_kratzen",
                                      "gestik/herranwinken",
                                      "gestik/gespraech1",
                                      "gestik/gespraech5",
                                      "gestik/gespraech6",
                                      "gestik/kopf_nicken",
                                      "gestik/steh_noise7",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/manipulieren_stehend",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {15,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "gestik/steh_noise9",
                                      "gestik/durch_haar_fahr",
                                      "spezial/einhand_vom_tisch",
                                      "arbeit/neufegen2",
                                      "arbeit/schweissab",
                                      "",
                                      "sitzend/hinsetzen",
                                      "sitzend/aufstehen",
                                      "sitzend/sitz_noise2",
                                      "sitzend/sitz_noise3",
                                      "sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "gestik/bein_kratzen",
                                      "gestik/steh_noise7",
                                      "gestik/steh_noise8",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {16,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "gestik/kopf_kratzen",
                                      "gestik/bein_kratzen",
                                      "arbeit/schoepfen",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {18,
                                     {"sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "gestik/gespraech1",
                                      "gestik/kopf_nicken",
                                      "gestik/steh_noise7",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/zeigen",
                                      "gestik/kinn_kratzen",
                                      "gestik/kopf_kratzen",
                                      "gestik/bein_kratzen",
                                      "gestik/herranwinken",
                                      "gestik/gespraech5",
                                      "gestik/gespraech6",
                                      "gestik/manipulieren_hockend",
                                      "bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "spezial/auf_tisch_legen",
                                      "spezial/in_andere_hand_geben",
                                      "spezial/runterbeug_such",
                                      "spezial/einhaendig_vom_boden_nehmen",
                                      "arbeit/schweissab",
                                      "arbeit/schmieden",
                                      "arbeit/schoepfen",
                                      "arbeit/metall_erhitzen",
                                      "arbeit/neufegen2",
                                      "gestik/manipulieren_stehend",
                                      "spezial/meckern",
                                      "spezial/einhand_vom_tisch",
                                      "sitzend/hinsetzen",
                                      "sitzend/aufstehen",
                                      "sitzend/sitz_noise3",
                                      "",
                                      "",
                                      ""}},
                                    {19,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "sitzend/hinsetzen",
                                      "sitzend/aufstehen",
                                      "sitzend/sitz_noise2",
                                      "sitzend/sitz_noise3",
                                      "sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "sitzend/sitzgespraech1",
                                      "sitzend/sitzgespraech2",
                                      "sitzend/sitzgespraech3",
                                      "sitzend/sitzgespraech4",
                                      "sitzend/sitzgespraech5",
                                      "sitzend/sitzgespraech6",
                                      "sitzend/sitzgespraech7",
                                      "gestik/steh_noise7",
                                      "gestik/steh_noise8",
                                      "gestik/steh_noise9",
                                      "gestik/gespraech1",
                                      "gestik/kopf_nicken",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/gespraech5",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {9,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "spezial/runterbeug_such",
                                      "spezial/einhand_vom_tisch",
                                      "spezial/auf_tisch_legen",
                                      "gestik/zeigen",
                                      "gestik/gespraech1",
                                      "gestik/kopf_nicken",
                                      "gestik/steh_noise7",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {13,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "arbeit/schreiben",
                                      "arbeit/schoepfen",
                                      "",
                                      "gestik/zeigen",
                                      "kampf/stechen",
                                      "kampf/streich",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {21,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "spezial/einhand_vom_tisch",
                                      "spezial/runterbeug_such",
                                      "arbeit/schweissab",
                                      "arbeit/schmieden",
                                      "arbeit/saegen",
                                      "arbeit/hobeln",
                                      "arbeit/neufegen2",
                                      "",
                                      "",
                                      "sitzend/sitz_noise3",
                                      "sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "gestik/kinn_kratzen",
                                      "gestik/kopf_kratzen",
                                      "gestik/zeigen",
                                      "gestik/kopf_nicken",
                                      "gestik/bein_kratzen",
                                      "gestik/herranwinken",
                                      "gestik/gespraech1",
                                      "gestik/gespraech5",
                                      "gestik/gespraech6",
                                      "gestik/steh_noise7",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/manipulieren_hockend",
                                      "spezial/meckern",
                                      "spezial/auf_tisch_legen",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {11,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "spezial/einhand_vom_tisch",
                                      "arbeit/schreiben",
                                      "arbeit/schoepfen",
                                      "arbeit/schmieden",
                                      "arbeit/schweissab",
                                      "arbeit/baumfaellen",
                                      "gestik/kinn_kratzen",
                                      "gestik/kopf_kratzen",
                                      "gestik/bein_kratzen",
                                      "gestik/herranwinken",
                                      "gestik/gespraech1",
                                      "gestik/gespraech5",
                                      "gestik/gespraech6",
                                      "gestik/jubeln",
                                      "spezial/meckern",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {22,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "gestik/bein_kratzen",
                                      "gestik/herranwinken",
                                      "gestik/zeigen",
                                      "spezial/meckern",
                                      "spezial/runterbeug_such",
                                      "spezial/einhand_vom_tisch",
                                      "spezial/auf_tisch_legen",
                                      "arbeit/zapfen",
                                      "arbeit/umruehren_auftisch",
                                      "sitzend/hinsetzen",
                                      "sitzend/aufstehen",
                                      "sitzend/sitz_noise2",
                                      "sitzend/sitz_noise3",
                                      "sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "sitzend/sitzgespraech1",
                                      "sitzend/sitzgespraech2",
                                      "sitzend/sitzgespraech3",
                                      "sitzend/sitzgespraech4",
                                      "sitzend/sitzgespraech5",
                                      "sitzend/sitzgespraech6",
                                      "sitzend/sitzgespraech7",
                                      "gestik/steh_noise7",
                                      "gestik/steh_noise8",
                                      "gestik/steh_noise9",
                                      "gestik/gespraech1",
                                      "gestik/gespraech5",
                                      "gestik/gespraech6",
                                      "gestik/kopf_nicken",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/kinn_kratzen",
                                      "gestik/kopf_kratzen"}},
                                    {1,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "sitzend/hinsetzen",
                                      "sitzend/aufstehen",
                                      "sitzend/sitz_noise2",
                                      "sitzend/sitz_noise3",
                                      "sitzend/sitz_noise4",
                                      "sitzend/sitz_noise5",
                                      "gestik/steh_noise7",
                                      "gestik/steh_noise8",
                                      "gestik/steh_noise9",
                                      "gestik/gespraech1",
                                      "gestik/kopf_nicken",
                                      "gestik/kopf_schuetteln",
                                      "gestik/durch_haar_fahr",
                                      "gestik/gespraech5",
                                      "gestik/haende_reiben",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {4,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {12,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "spezial/runterbeug_such",
                                      "spezial/einhand_vom_tisch",
                                      "arbeit/hacken",
                                      "arbeit/mist_schaufeln",
                                      "arbeit/schweissab",
                                      "",
                                      "gestik/manipulieren_stehend",
                                      "gestik/bein_kratzen",
                                      "gestik/manipulieren_hockend",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}},
                                    {0,
                                     {"bewegung/dreh_90_links",
                                      "bewegung/dreh_90_rechts",
                                      "bewegung/gehen",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      ""}}}; /* 0x61ae08 .. */
extern signed char ai_MissionMode;           /* 0x624580 */
/* 0x50f910, the opening of a new town's buildings (called by the new-game setup 0x511400; no return
   value, the caller ignores it). For each of up to eight player characters (kind 5 / 6 / 7) the first free building
   whose class lists the character's job (+0x164) is opened (0x50f750); a character without one gets a building of its
   job built from the prototypes (0x58f640 / 0x58f7a0, 0x4c5ae0). The characters are then sent into houses (0x501190 /
   0x501f60 / 0x4c5540 / 0x4c54a0), the buildings of the classes 0xb .. 0xd and 0x10 get their persons and goods, the
   other free buildings whose class is marked 1 in the table below are stocked (cls[]: 0 = nothing, 1 = one or two
   persons, 2 / 3 = special), the start characters (0x50e690) and the opening goods (0x4f8ed0) are made, a message
   0x1b goes to every building (types E / D / F skipped) and the mission-mode message 0x4c out, and finally the
   characters of the kinds 2 .. 7 greet each other (0x4c4b00 both ways). */
void init_OpenTown(void) {
  int ncl = 0;
  char cls[0x22] = {0, 0, 3, 0, 1, 1, 0, 1, 1, 1, 0, 2, 2, 2, 1, 0, 2,
                    1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 3, 3, 1, 0, 1, 1, 0};
  int cnt[0x22];
  AICHAR *pl[8];
  AICHAR *ch2[16];
  D3VECTOR4 vecA; /* the plot's position */
  int vecB[3];    /* its angles (ai_ObjectAngle), handed on as their bits */
  char buf260[96];
  D3OBJECT *list200[128];
  int i, j, k;
  AIBLD *r, *q;
  int h, n, nch, m, ok;
  AIBLD *geb;
  AICHAR *hc;
  AIBLD *b;
  AICHAR *c;
  AIBTYPE *cl; /* the type record of the building b */
  int bk;      /* the class of the type (cl->kind) */

  memset(cnt, 0, sizeof(cnt));
  memset(pl, 0, sizeof(pl));
  memset(ch2, 0, sizeof(ch2));
  c = ai_Chars;
  do {
    if (ncl >= 8)
      break;
    if (c->id != 0xffff && (c->kind == AICHAR_PLAYER || c->kind == AICHAR_NETPLAYER || c->kind == AICHAR_COMPUTER)) {
      pl[ncl] = c;
      ncl++;
    }
    c++;
  } while ((intptr_t)&c->kind < (intptr_t)&ai_Chars[0x300].kind);
  for (i = 0; i < ncl; i++) {
    c = pl[i];
    if (c == 0 || !(c->kind == AICHAR_PLAYER || c->kind == AICHAR_NETPLAYER || c->kind == AICHAR_COMPUTER))
      continue;
    ok = 0;
    k = 0;
    do {
      if (ok)
        break;
      b = &ai_lpBuildings[k];
      if (b->type != 0 && b->owner == 0xffff) {
        cl = &ai_BTypesPtr[b->type];
        for (j = 0; j < 6; j++) {
          if (cl->jobs[j] != 0 && cl->jobs[j] == c->jobId) {
            h = cm_SendOwnership(b->id, c->netId, c->netId);
            while (cm_GetSlotState(h) == CM_SLOT_PENDING)
              sv_PumpNet();
            init_OpenBuilding(b);
            ok = 1;
            cnt[cl->kind]++;
            break;
          }
        }
      }
      k++;
    } while (k < 0x100);
    if (!ok) {
      int proto = gm_FirstTitleNumber(c->jobId);

      if (ai_BuildingName(proto, buf260) != 0 &&
          (n = ai_FindBauplaetze(buf260, list200)) != 0) {
        m = 0;
        if (n > 0) {
          do {
            if (list200[m] != 0)
              break;
            m++;
          } while (m < n);
        }
        d3_PointToWorld(list200[m], &list200[m]->pos, &vecA.v);
        ai_ObjectAngle(vecB, list200[m]);
        h = cm_RequestCreateGeb(c->netId, proto, &vecA, vecB);
        while (h != -1 && cm_GetSlotState(h) == CM_SLOT_PENDING)
          sv_PumpNet();
        geb = cm_GetSlotValue(h);
        if (geb != 0)
          init_OpenBuilding(geb);
      }
    }
  }
  main_SetLoadProgress(0, 0x55);
  for (i = 0; i < ncl; i++) {
    c = pl[i];
    if (c == 0)
      continue;
    q = gm_BuildQuery(1, 4, c->id);
    if (q != 0 && gm_IsHomeType(q) != 0)
      q = 0;
    if (c->kind != AICHAR_COMPUTER && c->kind != AICHAR_FOUNDER) {
      if (q != 0) {
        r = gm_NearestFreeBuilding(q, 4);
        if (r == 0)
          r = gm_NearestFreeBuilding(q, 5);
      } else {
        r = gm_BuildQuery(2, 0, gb_HAUS, 4, 0xffff);
        if (r == 0)
          r = gm_BuildQuery(2, 0, gb_BUERGERHAUS, 4, 0xffff);
      }
    } else if (q != 0) {
      r = gm_NearestFreeBuilding(q, 5);
      if (r == 0)
        r = gm_NearestFreeBuilding(q, 4);
    } else {
      r = gm_BuildQuery(2, 0, gb_BUERGERHAUS, 4, 0xffff);
      if (r == 0)
        r = gm_BuildQuery(2, 0, gb_HAUS, 4, 0xffff);
    }
    if (r == 0)
      break;
    cm_SendBoss(c->netId, r->id);
    h = cm_SendOwnership(r->id, c->netId, c->netId);
    while (cm_GetSlotState(h) == CM_SLOT_PENDING)
      sv_PumpNet();
  }
  main_SetLoadProgress(0, 0x5a);
  for (i = gt_WALDSTUECK; i <= gt_MINE; i++) {
    b = gm_BuildQuery(2, 4, 0xffff, 5, i);
    if (b != 0) {
      int v;

      v = gm_EquipmentValue(b, 100);
      cm_BeginFieldBlock(b, b->id);
      cm_AddFieldDelta(4, 1, 0x65, &v);
      v = v * 2;
      cm_AddFieldDelta(4, 1, 0x69, &v);
      cm_SendFieldDeltas();
      cl = &ai_BTypesPtr[b->type];
      cm_SendOwnership(b->id, ai_PlayerChar->netId, ai_PlayerChar->netId);
      cm_SendHire(b, AICHAR_FOREMAN, ai_BTypesPtr[b->type].title2, cl->jobs[0]);
      cm_SendHire(b, AICHAR_WORKER, ai_BTypesPtr[b->type].title, 0);
      cm_SendHire(b, AICHAR_WORKER, ai_BTypesPtr[b->type].title, 0);
      cm_SendExSellObject(b->id, -1, ob_KARREN_MITTEL, 1, ai_OwnPlayer, 0);
      cnt[i]++;
    }
  }
  main_SetLoadProgress(0, 0x5f);
  b = gm_BuildQuery(2, 4, 0xffff, 5, gt_RAEUBERLAGER);
  if (b != 0) {
    h = cm_SendHire(b, AICHAR_MASTER, ai_BTypesPtr[b->type].title2, 0x2d);
    while (cm_GetSlotState(h) == CM_SLOT_PENDING)
      sv_PumpNet();
    hc = cm_GetSlotValue(h);
    cm_SendOwnership(b->id, hc->netId, hc->netId);
    cm_SendHire(b, AICHAR_WORKER, ai_BTypesPtr[b->type].title, 0);
    cm_SendHire(b, AICHAR_WORKER, ai_BTypesPtr[b->type].title2, 0);
    cm_SendExSellObject(b->id, -1, ob_KARREN_MITTEL, 1, ai_OwnPlayer, 0);
    cnt[0x10]++;
  }
  if (init_AiTown != 0) {
    nch = 0;
    for (k = 0; k < 0x100; k++) {
      b = &ai_lpBuildings[k];
      if (b->type != 0 && b->owner == 0xffff) {
        cl = &ai_BTypesPtr[b->type];
        bk = cl->kind;
        if (cls[bk] == 1 && cnt[bk] < 2) {
          int w = 0;

          cm_BeginSendGroup();
          for (j = 5; j >= 0; j--) {
            if (cl->jobs[j] != 0) {
              w = cl->jobs[j];
              break;
            }
          }
          h = cm_SendHire(b, AICHAR_MASTER, ai_BTypesPtr[b->type].title2, w);
          while (cm_GetSlotState(h) == CM_SLOT_PENDING)
            sv_PumpNet();
          hc = cm_GetSlotValue(h);
          cm_SendOwnership(b->id, hc->netId, hc->netId);
          cm_SendMoveGoods(hc->netId, -1, ai_OwnPlayer,
                           gm_PlayerFactor(3000, ai_OwnPlayer));
          if (nch < 0x10) {
            ch2[nch] = hc;
            nch++;
          }
          if (cl->kind != gt_LAGERHAUS && cl->kind != gt_GELDLEIHE) {
            if (cl->kind == gt_DIEBESGILDE || cl->kind == gt_RAEUBERLAGER || cl->kind == gt_STADTWACHE) {
              cm_SendHire(b, AICHAR_WORKER, cl->title, 0);
              cm_SendHire(b, AICHAR_WORKER, cl->title2, 0);
            } else {
              cm_SendHire(b, AICHAR_WORKER, cl->title, 0);
            }
          }
          cm_SendExSellObject(b->id, -1, ob_KARREN_MITTEL, 1, ai_OwnPlayer, 0);
          if (cl->kind == gt_GELDLEIHE)
            cm_SendMoveGoods(hc->netId, -1, ai_OwnPlayer,
                             gm_PlayerFactor(6000, ai_OwnPlayer));
          init_Betrieb(b);
          cm_EndSendGroup();
          cnt[bk]++;
        }
      }
    }
    while (cm_SendGroupState() == 0) {
      cm_FlushSendQueue();
      cm_ReceiveMessages();
      cm_ExecCommands();
    }
    for (i = 0; i < nch; i++) {
      c = ch2[i];
      if (c == 0)
        continue;
      q = gm_BuildQuery(1, 4, c->id);
      if (q != 0 && gm_IsHomeType(q) == 0) {
        r = gm_NearestFreeBuilding(q, 5);
        if (r == 0)
          r = gm_NearestFreeBuilding(q, 4);
      } else {
        r = gm_BuildQuery(2, 0, gb_BUERGERHAUS, 4, 0xffff);
        if (r == 0)
          r = gm_BuildQuery(2, 0, gb_HAUS, 4, 0xffff);
      }
      if (r == 0)
        break;
      cm_SendBoss(c->netId, r->id);
      h = cm_SendOwnership(r->id, c->netId, c->netId);
      while (cm_GetSlotState(h) == CM_SLOT_PENDING)
        sv_PumpNet();
    }
    for (; i < nch; i++) {
      if (ch2[i] != 0)
        cm_SendMoveGoods(ch2[i]->netId, -1, ai_OwnPlayer,
                         gm_BuildingKindValue(4));
    }
  }
  cm_BeginSendGroup();
  for (k = 0; k < 0x100; k++) {
    unsigned short o;

    b = &ai_lpBuildings[k];
    cl = &ai_BTypesPtr[b->type];
    o = b->owner;
    if (o != 0xffff && (cls[cl->kind] == 2 || cls[cl->kind] == 1) &&
        (ai_Chars[o].kind == AICHAR_COMPUTER || ai_Chars[o].kind == AICHAR_FOUNDER)) {
      if (init_AiTown != 0) {
        if (cl->kind != gt_LAGERHAUS && cl->kind != gt_GELDLEIHE) {
          if (cl->kind == gt_DIEBESGILDE || cl->kind == gt_RAEUBERLAGER || cl->kind == gt_STADTWACHE) {
            cm_SendHire(b, AICHAR_WORKER, cl->title, 0);
            cm_SendHire(b, AICHAR_WORKER, cl->title2, 0);
          } else {
            cm_SendHire(b, AICHAR_WORKER, cl->title, 0);
          }
        }
        cm_SendHire(b, AICHAR_FOREMAN, ai_BTypesPtr[b->type].title2,
                         ai_BTypesPtr[b->type].jobs[0]);
        cm_SendExSellObject(b->id, -1, ob_KARREN_MITTEL, 1, ai_OwnPlayer, 0);
        init_Betrieb(b);
      }
    } else if (cls[cl->kind] == 0 && o == 0xffff) {
      cm_SendOwnership(b->id, ai_PlayerChar->netId, ai_PlayerChar->netId);
    }
  }
  cm_EndSendGroup();
  while (cm_SendGroupState() == 0) {
    cm_FlushSendQueue();
    cm_ReceiveMessages();
    cm_ExecCommands();
  }
  /* @original a disabled check of the opened buildings. Its text is ours, not recovered: the original function
     holds statements that leave no code. Their IL is counted in C2's symbol ids, and the id of the induction
     temporary of the building walk above orders the base and index of its ai_lpBuildings access (the rule in
     notes/vc6-matching.md, "Operand order of commutative ops"). Without about this much disabled text that walk
     compiles to [iv + ai_lpBuildings]; the original has [ai_lpBuildings + iv]. */
  if (0) {
    char old[0x22] = {0, 0, 3, 0, 1, 1, 0, 1, 1, 1, 0, 2, 2, 2, 1, 0, 2,
                      1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 3, 3, 1, 0, 1, 1, 0};

    for (i = 0; i < 0x22; i++) {
      n = 0;
      m = 0;
      for (k = 0; k < 0x100; k++) {
        b = &ai_lpBuildings[k];
        if (b->type == 0 || ai_BTypesPtr[b->type].kind != i)
          continue;
        if (b->masterId != 0xffff && ai_lpBuildings[b->masterId].type == 0)
          sprintf(buf260, "building %d: master %d is gone", b->id, b->masterId);
        if (b->owner == 0xffff)
          m++;
        else if (ai_Chars[b->owner].kind == AICHAR_COMPUTER ||
                 ai_Chars[b->owner].kind == AICHAR_FOUNDER ||
                 ai_Chars[b->owner].kind == AICHAR_PLAYER ||
                 ai_Chars[b->owner].kind == AICHAR_NETPLAYER)
          n++;
        for (j = 0; j < 6; j++) {
          if (ai_BTypesPtr[b->type].jobs[j] != 0 && b->owner != 0xffff &&
              ai_BTypesPtr[b->type].jobs[j] == ai_Chars[b->owner].jobId)
            break;
        }
        if (j == 6 && b->owner != 0xffff)
          sprintf(buf260, "building %d (type %d): owner %d has job %d", b->id, b->type,
                  ai_Chars[b->owner].netId, ai_Chars[b->owner].jobId);
      }
      if ((old[i] != cls[i]) || (cls[i] == 0 && n != 0) ||
          (cls[i] == 1 && n > 2) ||
          (cls[i] == 2 && n != cnt[i]) ||
          (cls[i] == 3 && n > cnt[i] + 1))
        sprintf(buf260, "class %d (%d): %d buildings owned, %d free, %d opened", i, cls[i], n, m, cnt[i]);
      if (cls[i] != 0 && n + m == 0 && cnt[i] != 0)
        sprintf(buf260, "class %d: %d opened, none left", i, cnt[i]);
    }
  }
  init_CreateStartCharacters(
      0); /* the original call pushes one argument (0x510494), which the callee does not read */
  ord_UpdateStatistics();
  b = gm_BuildQuery(1, 6);
  while (b != 0) {
    if (b->masterId == 0xffff && b->type != gb_TRANSPORT_UMLAND && b->type != gb_TRANSPORT_STADT &&
        b->type != gb_TRANSPORT_FERN) {
      AIMSG m2;

      m2.type = HE_GEB_VERKAUFEN;
      m2.to = ai_PlayerChar->netId;
      m2.fromId = -1;
      m2.flags = 2;
      m2.arg[0] = b->id;
      m2.arg[1] = gm_EquipmentValue(b, b->level);
      cm_SendOwnership(b->id, ai_PlayerChar->netId, ai_PlayerChar->netId);
      cm_SendLongMessage(&m2);
    }
    b = gm_BuildNext();
  }
  if (ai_MissionMode == 5) {
    AIMSG m2;
    AITIME *clock = &ai_Time_rec;

    for (i = 0; i < 0x300; i++) {
      if (ai_Chars[i].kind == AICHAR_PLAYER)
        break;
    }
    memset(&m2, 0, sizeof(m2));
    m2.type = HE_MISSION_SUPERVISOR;
    m2.to = ai_Chars[i].netId;
    m2.fromId = ai_Chars[i].netId;
    m2.nIds = 0;
    m2.reserved14 = 0;
    m2.time = *clock;
    m2.flags = 1;
    cm_SendLongMessage(&m2);
  }
  he_PostEvent6d();
  he_PostEvent6b();
  he_PostEvent7a();
  he_PostChurchServices();
  for (i = 0; i < 0x2ff; i++) {
    c = &ai_Chars[i];
    if (c->kind == AICHAR_PLAYER || c->kind == AICHAR_NETPLAYER || c->kind == AICHAR_COMPUTER || c->kind == AICHAR_CITIZEN ||
        c->kind == AICHAR_FOUNDER || c->kind == AICHAR_MASTER) {
      m = 0;
      for (j = i + 1; j < 0x300; j++) {
        if (ai_Chars[j].kind == AICHAR_PLAYER || ai_Chars[j].kind == AICHAR_NETPLAYER ||
            ai_Chars[j].kind == AICHAR_COMPUTER || ai_Chars[j].kind == AICHAR_CITIZEN ||
            ai_Chars[j].kind == AICHAR_FOUNDER || ai_Chars[j].kind == AICHAR_MASTER) {
          cm_SendRelations(c->netId, ai_Chars[j].netId,
                           util_Random(0x40) - 0x20, 0);
          h = cm_SendRelations(ai_Chars[j].netId, c->netId,
                               util_Random(0x40) - 0x20, 0);
          m += 2;
          while (h != -1 && m % 10 == 0 && cm_GetSlotState(h) == CM_SLOT_PENDING)
            sv_PumpNet();
        }
      }
    }
  }
}
/* 0x510730, d3_ForEachObject callback of init_LoadSiteScene: keeps the object o when its name contains the
   group key of the list (ctx->key, the site name); returns 0 once 0x200 objects are collected */

char init_CollectSiteObject(D3OBJECT *o, void *ctx) {
  INIT_SITELIST *list = (INIT_SITELIST *)ctx;

  if (strstr(o->name, list->key) != 0) {
    list->obj[list->n] = o;
    list->n++;
  }
  return list->n < 0x200;
}

/* 0x510770, merges the scene objects of one building site group ("bk_BRUNNEN" .. "bk_STATUEN", the names of the
   caller 0x510ad0): the objects whose name contains the site name are collected (init_CollectSiteObject); a
   site name of its own ("bk_" / "!bk_" prefix) is recorded in the building sites ai_Bauplaetze with the
   bounding box of the 8 corners of its first object (min at +0x40, max at +0x50) unless it is known already;
   then every collected object is replaced by ONE object spawned from the loaded site scene (d3_SpawnObject
   type 2, named like the site) that takes over its parent, position, rotation and children, and the old
   objects are disposed. The site name is the collector key. */
/* 0x510770, adopts the site scene named name: adds a bk_ site's bounds to ai_Bauplaetze, then re-spawns the scene's objects */
void init_LoadSiteScene(char *name) {
  INIT_SITELIST list;
  D3MATRIX cam;
  D3OBJECT *o, *p, *next, *id;
  D3VERTEX *box;
  int i;

  memset(&list, 0, sizeof list);
  strcpy(list.key, name);
  d3_ForEachObject(d3_DefaultScene, 0, 0x1c0, init_CollectSiteObject, &list);
  if (list.n != 0) {
    o = list.obj[0];
    if (strnicmp(name, "bk_", 3) == 0 || strnicmp(name, "!bk_", 4) == 0) {
      for (i = 0; i < ai_NSites; i++) {
        if (strcmpi(name, ai_Bauplaetze[i].name) == 0)
          break;
      }
      if (i >= ai_NSites) {
        d3_MatIdentity(&cam);
        box = o->info->mesh->GetBox(o, o->info, &cam);
        ai_Bauplaetze =
            (G15BK *)realloc(ai_Bauplaetze, (ai_NSites * 3 + 3) * 0x20);
        strcpy(ai_Bauplaetze[ai_NSites].name, name);
        ai_Bauplaetze[ai_NSites].x0 = box[0].x;
        ai_Bauplaetze[ai_NSites].y0 = box[0].y;
        ai_Bauplaetze[ai_NSites].z0 = box[0].z;
        ai_Bauplaetze[ai_NSites].x1 = box[0].x;
        ai_Bauplaetze[ai_NSites].y1 = box[0].y;
        ai_Bauplaetze[ai_NSites].z1 = box[0].z;
        for (i = 1; i < 8; i++) {
          ai_Bauplaetze[ai_NSites].x0 =
              min(box[i].x, ai_Bauplaetze[ai_NSites].x0);
          ai_Bauplaetze[ai_NSites].y0 =
              min(box[i].y, ai_Bauplaetze[ai_NSites].y0);
          ai_Bauplaetze[ai_NSites].z0 =
              min(box[i].z, ai_Bauplaetze[ai_NSites].z0);
          ai_Bauplaetze[ai_NSites].x1 =
              max(box[i].x, ai_Bauplaetze[ai_NSites].x1);
          ai_Bauplaetze[ai_NSites].y1 =
              max(box[i].y, ai_Bauplaetze[ai_NSites].y1);
          ai_Bauplaetze[ai_NSites].z1 =
              max(box[i].z, ai_Bauplaetze[ai_NSites].z1);
        }
        ai_NSites++;
      }
    }
    for (i = 0; i < list.n; i++) {
      o = list.obj[i];
      id = d3_SpawnObject(2, name);
      d3_LinkTop(id);
      d3_SetParent(id, o->parent);
      d3_SetObjectPos(id, &o->pos);
      d3_SetObjectRot(id, &o->rotation);
      p = o->child;
      while (p != 0) {
        next = p->next;
        d3_SetParent(p, id);
        p = next;
      }
      d3if_Delete(o);
    }
  }
}
/* 0x510ad0, initialises the town of the city file `city` (the start of a game): reads the city INI into the
   player slot table (init_LoadCityINI), loads the town scene "scenes/*stadt_%s.ed3" (init_LoadTownScene) and
   returns 1 when it does not exist, empties the offices (amt_InitTable) and the crimes (gv_ClearCrimes),
   allocates the buildings and the site names of the scene objects (init_AllocSceneBuilding /
   init_SceneNameToPrototype), inherits the owners (init_InheritOwner) and merges the 16 building site groups
   (init_LoadSiteScene). Then it creates the bank (character kind 10, named "STADT", 200000000 for every player
   slot in use), the opening objects and stalls (init_CreateOpeningObjects / init_StockMarketStalls), hands the
   type 0x1c buildings to the players (gm_AssignBuilding), updates and initialises the player records
   (gm_UpdatePlayers / gm_InitPlayerRecord) and syncs the market (gm_SyncMarket). At the end the display scene
   is selected again and the shadow map of the terrain (0x40 / 0x80 cells) is built (d3sm_Create) and stored in
   the scene (hmap). Every step waits for the network group. Returns 0. */

int init_InitTown(char *city) {
  char ok;
  AIBLD *h;
  int i;
  GMPLAYERSLOT *p;
  AICHAR *ch;
  GMPLAYERSLOT *pc;
  int bank;

  ai_NextObjectId = 1;
  init_LoadCityINI(city, 0);
  d3if_SelectScene(0, 0);
  ok = init_LoadTownScene(city);
  if (ok == 0)
    return 1;
  amt_InitTable();
  gv_ClearCrimes();
  d3_ForEachObject2(d3_DefaultScene, 0, 0x140, init_AllocSceneBuilding);
  d3_ForEachObject2(d3_DefaultScene, 0, 0x40,
                    (void (*)(D3OBJECT *))init_SceneNameToPrototype);
  d3_ForEachObject2(d3_DefaultScene, 0, 0x20, init_InheritOwner);
  init_LoadSiteScene("bk_BRUNNEN");
  init_LoadSiteScene("bk_GEFAENGNIS");
  init_LoadSiteScene("bk_HANDWERK");
  init_LoadSiteScene("bk_KIRCHE_KL");
  init_LoadSiteScene("bk_KIRCHE_MT");
  init_LoadSiteScene("bk_KIRCHE_GR");
  init_LoadSiteScene("bk_RATHAUS");
  init_LoadSiteScene("bk_STADTWACHE");
  init_LoadSiteScene("bk_WIRTSHAUS_KL");
  init_LoadSiteScene("bk_WIRTSHAUS_GR");
  init_LoadSiteScene("bk_WOHNSITZ_KL");
  init_LoadSiteScene("bk_WOHNSITZ_GR");
  init_LoadSiteScene("bk_ZUNFTHAUS");
  init_LoadSiteScene("bk_RAUBRITTERFESTE");
  init_LoadSiteScene("bk_DOMIZIL");
  init_LoadSiteScene("bk_STATUEN");
  cm_BeginSendGroup();
  cm_SendCreateBuilding(0x44, -1, 0, 0);
  cm_SendCreateBuilding(0x45, -1, 0, 0);
  bank = cm_SendCreateCharacter(AICHAR_GAMBLER, -1, -1, 0x12, -1, 0, 0, 1);
  cm_EndSendGroup();
  i = cm_SendGroupState();
  while (i == 0) {
    cm_FlushSendQueue();
    cm_ReceiveMessages();
    cm_ExecCommands();
    i = cm_SendGroupState();
  }
  cm_BeginSendGroup();
  ch = (AICHAR *)cm_GetSlotValue(bank);
  ai_PlayerChar = ch;
  strcpy(ch->first, "STADT");
  cm_SendMoveGoods(ai_PlayerChar->netId, -1, ai_OwnPlayer, 200000000);
  i = cm_SendGroupState();
  while (i == 0) {
    cm_FlushSendQueue();
    cm_ReceiveMessages();
    cm_ExecCommands();
    i = cm_SendGroupState();
  }
  cm_EndSendGroup();
  i = 1;
  p = &ai_PlayerSlotsArr[1];
  do {
    if (p->moneyGood != 0)
      cm_SendMoveGoods(ai_PlayerChar->netId, -1, i, 200000000);
    p++;
    i++;
  } while ((intptr_t)&p->moneyGood < (intptr_t)&ai_PlayerSlotsArr[4].moneyGood);
  init_CreateOpeningObjects();
  cm_BeginSendGroup();
  init_StockMarketStalls();
  cm_EndSendGroup();
  i = cm_SendGroupState();
  while (i == 0) {
    sv_PumpNet();
    i = cm_SendGroupState();
  }
  h = gm_BuildQuery(1, 5, gt_KONTOR);
  while (h != 0) {
    gm_AssignBuilding(h, ai_PlayerChar->id, ai_PlayerChar->id);
    h = gm_BuildNext();
  }
  gm_UpdatePlayers();
  i = 0;
  pc = ai_PlayerSlotsArr;
  do {
    if (pc->name[0] == 0)
      break;
    gm_InitPlayerRecord(i);
    pc++;
    i++;
  } while ((intptr_t)pc < (intptr_t)&ai_PlayerSlotsArr[4]);
  cm_BeginSendGroup();
  gm_SyncMarket(ai_OwnPlayer);
  cm_EndSendGroup();
  i = cm_SendGroupState();
  while (i == 0) {
    sv_PumpNet();
    i = cm_SendGroupState();
  }
  d3if_SelectScene(1, 0);
  d3if_SelectScene(0, 0);
  if (d3_Terrain->size == 0x80)
    d3_DefaultScene->hmap = d3sm_Create(d3_Terrain, 0x100, 2);
  else if (d3_Terrain->size == 0x40)
    d3_DefaultScene->hmap = d3sm_Create(d3_Terrain, 0x80, 2);
  else
    d3_DefaultScene->hmap = d3sm_Create(d3_Terrain, 0x100, 2);
  return 0;
}
/* 0x510e20, prints the title ("$C") and the text t in the form 0x75df00 */

void init_ShowStatus(intptr_t t) {
  d2_SetForm(init_StatusForm, 2);
  io_PrintText((intptr_t)"$C");
  io_PrintText(t);
  d2_DrawAll();
}

/* 0x75e5a0, the player profile of the character creation: main_ChoosePlayer reads it from game.INI ([Network]
   Name, Familienname, Wappen, Geschlecht, Glauben) and writes the result of its stage 5, main_CreateStartCouple
   takes it for the start couple, 0x57bc30 is the default profile of the demo. Layout from those writers and
   from the registration message 0xc (0x4c46d0: short + 0xc, byte + 0xe, int + 0xf, sex + 0x13, faith + 0x14) */

/* 0x510e50, the start of a network game for the joining or hosting player (strings "%s/AUGSBURG.NET", "scenes/*network.ed3", "\\game.INI", section "Network"): waits for the flags in 0x6f2594 (1 = host, 4 = ready), loads the city file `name` (default "gamedata/cities/AUGSBURG.NET"), writes the player names to game.INI, registers the player profile (0x4c46d0), sets up the network scene, gives each player slot its start objects (0x4fec10 / 0x4ff450). Returns 1 when the city could not be loaded, 2 when 0x520b80 fails, else 0.
   The remaining difference is the frame (0x310 against the original's 0x384): 0x74 bytes of locals are missing, every local below ini is shifted. */
extern unsigned ai_nSeedMission;      /* 0x75e120 */
extern struct D2SURF *d2_ScreenSurf; /* 0x6ed924 */

/* 0x510e50, starts a network game: waits for the session flags (cm_NetFlags), the host sends the city file
   (gamedata/cities/AUGSBURG.NET unless name holds one) and every side receives it, stores the player's names in
   game.INI, creates the player's character (message 0x0c, repeated until a slot is free) and waits for it,
   the host picks the mission (message 9 with a new seed), pays the start money (500000 with main_MoneyCheat,
   else 2000), the host sets up the town and the markets, and the mission screen is shown; 0 on success, 1 when
   the game could not be sent, 2 when it could not be received */
int init_StartNetworkGame(char *name) {
  char c[0x200];
  char ini[0x104];
  unsigned flags;
  unsigned args[31];
  int h, r, i;
  int saved, free;
  AICHAR *ch;
  short s;

  sprintf(c, txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_WAIT_CLIENTS],
          ai_NumPlayers);
  init_ShowStatus((intptr_t)c);
  cm_NetFlags = 0;
  do {
    sv_PumpMessages();
    sv_PumpNet();
  } while (cm_NetFlags == 0);
  if ((cm_NetFlags & CM_NET_HOST) != 0) {
    if (*name == 0)
      sprintf(name, "%s/AUGSBURG.NET", main_CitiesDir);
    init_ShowStatus((intptr_t)txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_SEND]);
    if (ls_SendGame(name) == 0)
      return 1;
  }
  flags = cm_NetFlags & CM_NET_HOST;
  init_ShowStatus((intptr_t)txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_RECIEVE]);
  if (ls_ReceiveGame() == 0)
    return 2;
  GetModuleFileNameA(main_pInstance, ini, 0x104);
  strcpy(strrchr(ini, '\\'), "\\game.INI");
  saved = d3_CurrentScene;
  d2_CutsceneActive = 0;
  free = d3t_FindFreeScene();
  d3if_SelectScene(free, 0);
  d3_LoadScene("scenes/*network.ed3", 0, 0);
  d2_SetViewEnabled(init_StatusForm, 0);
  d2_CutsceneActive = 1;
  d3if_Reset();
  d3if_SelectScene(saved, 0);
  d2_SetViewEnabled(init_StatusForm, 1);
  WritePrivateProfileStringA("Network", "Name", init_PlayerProfileData.firstName,
                             ini);
  WritePrivateProfileStringA("Network", "Familienname",
                             init_PlayerProfileData.familyName, ini);
  d2_ClearSurface(d2_ScreenSurf);
  s = util_Random(2);
  d2_ShowPicture((s != 1 ? 3 : 0) + 0x78e);
  d2_DrawAll();
  if ((cm_NetFlags & CM_NET_HOST) != 0) {
    args[0] = ai_NumPlayers;
    cm_SendExSysMessage(CMSYS_NUM_PLAYERS, args);
  }
  h = cm_SendCreateNamedCharacter(0xffff, 0xffff, init_PlayerProfileData.status,
                       init_PlayerProfileData.job, init_PlayerProfileData.coat + 0x59a,
                       init_PlayerProfileData.sex, init_PlayerProfileData.faith,
                       init_PlayerProfileData.firstName,
                       init_PlayerProfileData.familyName);
  while (h == -1) {
    sv_PumpMessages();
    sv_PumpNet();
    h = cm_SendCreateNamedCharacter(
        0xffff, 0xffff, init_PlayerProfileData.status, init_PlayerProfileData.job,
        init_PlayerProfileData.coat + 0x59a, init_PlayerProfileData.sex,
        init_PlayerProfileData.faith, init_PlayerProfileData.firstName,
        init_PlayerProfileData.familyName);
  }
  r = cm_GetSlotState(h);
  while (r == CM_SLOT_PENDING) {
    sv_PumpMessages();
    sv_PumpNet();
    r = cm_GetSlotState(h);
  }
  ch = (AICHAR *)cm_GetSlotValue(h);
  if ((cm_NetFlags & CM_NET_HOST) != 0) {
    ai_MissionMode = -1;
    args[0] = 0xffffffff;
    ai_nSeedMission = timeGetTime();
    args[CMSYS_MISSION_SEED] = ai_nSeedMission;
    cm_SendExSysMessage(CMSYS_MISSION_MODE, args);
  }
  while (ai_MissionMode == -2) {
    sv_PumpMessages();
    sv_PumpNet();
  }
  if (ai_MissionMode != -1) {
    if (ai_MissionMode != 5)
      ai_nSeedMission = timeGetTime();
    ai_NewRandomMission(ch->netId, (int)ai_MissionMode, 1);
  }
  if (main_MoneyCheat != 0)
    cm_SendMoveGoods(ch->netId, -1, ai_OwnPlayer,
                     gm_PlayerFactor(500000, ai_OwnPlayer));
  else
    cm_SendMoveGoods(ch->netId, -1, ai_OwnPlayer,
                     gm_PlayerFactor(2000, ai_OwnPlayer));
  while ((cm_NetFlags & CM_NET_STARTED) == 0) {
    sv_PumpMessages();
    sv_PumpNet();
  }
  if (flags != 0) {
    init_ShowStatus((intptr_t)txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_INIT]);
    init_SetupNewGame(ai_OwnPlayer);
  }
  sv_NetworkSyncWait(0x24087);
  init_ShowStatus((intptr_t)txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_INIT_LOCAL]);
  init_LocalData();
  sv_NetworkSyncWait(0x24087);
  if (flags != 0) {
    init_FillMarkets(ai_OwnPlayer);
    for (i = 0; i < 4; i++) {
      if (ai_PlayerSlotsArr[i].name[0] == 0)
        break;
      gm_SyncMarket(i);
      gm_RandomMarketShake(i);
    }
    cm_SetSpeedLevel(2);
  }
  d2_CutsceneActive = 0;
  if (ai_MissionMode > -1 && ai_MissionMode <= 5) {
    saved = d3_CurrentScene;
    free = d3t_FindFreeScene();
    d3if_SelectScene(free, 0);
    d3_LoadScene("scenes/*network.ed3", 0, 0);
    ai_ShowMissions(ch->netId);
    d3if_Reset();
    d3if_SelectScene(saved, 0);
  }
  return 0;
}
/* 0x5112d0, the client's side of a network game: names gamedata/network/<saveName>.SAV / .SRV, sends its .SRV when the host asks, waits for the host's flags, then loads the .SAV the host sent (ls_LoadGame, 5) and the local data. Returns 1 when the .SRV could not be read, else 0. */
int init_JoinNetworkGame(int saveName) {
  int r;
  char a[0x104], b[0x104], c[0x200];

  sprintf(a, "gamedata/network/%s.SAV", (char *)saveName);
  sprintf(c, txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_WAIT_CLIENTS],
          ai_NumPlayers);
  init_ShowStatus((intptr_t)c);
  cm_NetFlags = 0;
  do {
    sv_PumpMessages();
    sv_PumpNet();
  } while (cm_NetFlags == 0);
  if ((cm_NetFlags & CM_NET_HOST) != 0) {
    sprintf(b, "gamedata/network/%s.SRV", (char *)saveName);
    init_ShowStatus((intptr_t)txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_SEND]);
    r = ls_SendGame(b);
    if (r == 0)
      return 1;
    if ((cm_NetFlags & CM_NET_HOST) != 0) {
      int args[31];

      args[0] = ai_NumPlayers;
      cm_SendExSysMessage(CMSYS_NUM_PLAYERS, args);
    }
  }
  while ((cm_NetFlags & CM_NET_STARTED) == 0) {
    sv_PumpMessages();
    sv_PumpNet();
  }
  ls_LoadGame(a, 5);
  sv_NetworkSyncWait(0x24087);
  init_ShowStatus((intptr_t)txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_INIT_LOCAL]);
  init_LocalData();
  d2_CutsceneActive = 0;
  return 0;
}
/* 0x511400, the setup of a new game for the player slot n: seeds the random generator once (timeGetTime; the
   only place that seeds it, so every new game starts the same), init_StartNewGame (0x50e0d0), with the cheat
   flag 0x6f2430 the start house of the first kind 6 character (0x534040), hands out the opponent slots for the
   players the city supports beyond the first (init_CreateOpponents with a table of eight job kinds
   0x18 0x27 0x33 0x3f 0x45 0x4b 0x12 0x06, without the kinds the persons already have; with the flag 0x80
   of ai_GameFlags only the kind 0x12), init_OpenTown (0x50f910), and gives the first building of the class 1 the
   480000 start money. Returns 1 */

int init_SetupNewGame(int n) {
  unsigned long t;
  char *p;
  int i, d;
  unsigned tab[8];
  unsigned *q;
  AIOBJ *o;
  AIBLD *b;
  int *pi;

  if (NET_OFFLINE()) {
    t = timeGetTime();
    srand(t);
  }
  init_StartNewGame(
      0); /* the original call pushes one argument (0x511422), which the callee does not read */
  if (main_StartHouseCheat != 0) {
    i = 0;
    p = (char *)&ai_Chars[0].kind;
    do {
      if (*p == 6) {
        main_GiveStartBuildings(i);
        break;
      }
      p += 0x21c;
      i++;
    } while ((intptr_t)p < (intptr_t)&ai_Chars[0x300].kind);
  }
  if ((int)ai_PlayerSlotsArr[n].maxPlayers - ai_NumPlayers > 0) {
    tab[0] = 0x18;
    tab[1] = 0x27;
    tab[2] = 0x33;
    tab[3] = 0x3f;
    tab[4] = 0x45;
    tab[5] = 0x4b;
    tab[6] = 0x12;
    tab[7] = 6;
    if (ai_GameFlags & GAME_TUTORIAL) {
      D3_ZERO(tab, sizeof(tab));
      tab[0] = 0x12;
    } else {
      p = (char *)&ai_Chars[0].kind;
      do {
        if (*p == 6 || *p == 7) {
          i = 0;
          do {
            if ((unsigned char)p[0x162] == tab[i]) {
              tab[i] = 0;
              break;
            }
            i++;
          } while (i < 8);
        }
        p += 0x21c;
      } while ((intptr_t)p < (intptr_t)&ai_Chars[0x300].kind);
    }
    init_CreateOpponents((int)ai_PlayerSlotsArr[n].maxPlayers - ai_NumPlayers, 8,
                         tab);
  }
  init_OpenTown();
  b = gm_FirstBuilding(1);
  if (b != 0) {
    o = gm_Query(b->objList, 2, 6, 0, ob_STADTKASSE);
    if (o != 0)
      cm_SendMoveGoodsUnchecked(o->objId, -1, ai_OwnPlayer, 480000);
  }
  return 1;
}
/* 0x5115b0, d3_ForEachObject callback of init_StripTorches: collects o into the list when its name contains
   "ub_FACKEL_"; returns 0 once 0x20 objects are collected */

char init_CollectTorchObject(D3OBJECT *o, void *ctx) {
  INIT_TORCHLIST *list = (INIT_TORCHLIST *)ctx;

  if (strstr(o->name, "ub_FACKEL_") != 0) {
    list->obj[list->n] = o;
    list->n++;
  }
  return list->n < 0x20;
}
/* 0x511600, under the object s: for every "ub_FACKEL_" object (0x5115b0 collects them, up to 0x20) the
   children whose type is above 4 and whose name contains "rLicht" are handed on (0x449960), then the object
   is released (0x447190) */
void init_StripTorches(D3OBJECT *s) {
  INIT_TORCHLIST list;
  D3OBJECT *c, *next;
  int i;

  i = 0;
  list.n = 0;
  d3_ForEachObject(d3_DefaultScene, s, 0x2c0, init_CollectTorchObject, &list);
  if (0 < list.n) {
    do {
      c = list.obj[i]->child;
      while (c != 0) {
        next = c->next;
        if (c->type >= 5 && strstr(c->name, "rLicht") != 0)
          d3_SetParent(c, s);
        c = next;
      }
      d3if_Delete(list.obj[i]);
      i++;
    } while (i < list.n);
  }
}
/* 0x5116b0, collects the torch objects of the scene (0x511600) and re-creates the quad tree 0x6f1c28 */

void init_RebuildQuadTree(void) {
  d3_ForEachObject2(d3_DefaultScene, 0, 0xc0, init_StripTorches);
  if (d3_QuadTree != 0) {
    d3q_FreeNode(d3_QuadTree);
    d3_QuadTree = d3q_Create(0, 0x40, 8, 7);
  }
  d3_LightInvalidate(1);
}
/* 0x511700, the scene object callback of the town scene (0x511790 hooks every scene object with it): a
   "gb_" building object (kind byte 2 at +0x4b) gets the flag 4 in +0x212 (bit 8 cleared; the bits 4 and 8
   for the building type 0x1f), objects with "_TOR_" in the name are left alone; returns 1. The return type is char (the original sets only al). The prototype pointer is 0 for a non-building, and that test leads to the "_TOR_" arm, which the original lays out inline */

char init_TownBuildingHook(D3OBJECT *o, void *ctx) {
  char *p;

  if (strncmp(o->name, "gb_", 3) != 0)
    return 1;
  if (o->pickBytes[3] == 2)
    p = (char *)ai_BTypesPtr + (o->pickId & INIT_PROTO_MASK) * 0x24d;
  else
    p = 0;
  if (p == 0) {
    if (strstr(o->name, "_TOR_") != 0)
      return 1;
    o->stateFlags = (o->stateFlags & ~D3OF_TRANSIENT2) | D3OF_TRANSIENT1;
    return 1;
  }
  if (*p != 0x1f) {
    o->stateFlags = (o->stateFlags & ~D3OF_TRANSIENT2) | D3OF_TRANSIENT1;
    return 1;
  }
  o->stateFlags = o->stateFlags | D3OF_TRANSIENT;
  return 1;
}
/* 0x511790, prepares the town scene: the flag 4 on every building scene object of the class 6, the hook 0x511700 on all "gb_" objects, the torches (0x5116b0), and the scene's tree is rebuilt */

void init_PrepareTownScene(void) {
  AIBLD *b;
  D3OBJECT *o;

  b = gm_BuildQuery(1, 6);
  while (b != 0) {
    o = b->object;
    if (o != 0) {
      o->stateFlags = (o->stateFlags & ~D3OF_TRANSIENT2) | D3OF_TRANSIENT1;
      sv_UpdateChimneySmoke(b);
    }
    b = gm_BuildNext();
  }
  d3_ForEachObject(d3_DefaultScene, 0, 0x40, init_TownBuildingHook, 0);
  init_RebuildQuadTree();
  ai_CheckBuildSites();
  d3sm_Build(d3_DefaultScene->hmap, d3_Terrain);
}
/* 0x511810, scene object callback: an object of the type 0 / 1 / 3 / 4 (+0x220) gets the flag 4 in +0x213 */

int init_FlagTreeObject(D3OBJECT *o) {
  int t;

  t = o->kind;
  if (t == 3 || t == 4 || t == 1 || t == 0)
    o->flags |= D3OF_INQUAD;
  return t;
}
/* 0x511840, frees and re-creates the quad tree 0x6f1c28 from the scene's objects (0x511810) */

void init_RecreateQuadTree(void) {
  if (d3_QuadTree != 0) {
    d3q_FreeNode(d3_QuadTree);
    d3_QuadTree = 0;
  }
  d3_ForEachObject2(d3_DefaultScene, 0, 0x40,
                    (void (*)(D3OBJECT *))init_FlagTreeObject);
  d3_QuadTree = d3q_Create(0, 0x40, 8, 7);
}
/* 0x511890, gives every building of the class 6 (not the type 0x1c) a name: the names of its kind (the 0xc names at 0x143b400 + 0x38 per kind) that no building uses yet, up to 0x20 characters ("Building name too long: %s" is the error text), one picked at random into the building's name field (+5). The original returns nothing (no eax at the end; init_LocalData ignores it) */

void init_NameBuildings(void) {
  AIBLD *b;
  char names[0xc][0x40];
  int cnt, i, j;
  char *u, *src;
  char err[0x200]; /* the "Building name too long" text handed to err_Message */
  unsigned r;
  AIBLD *bl;

  b = gm_BuildQuery(1, 6);
  while (b != 0) {
    if (ai_BTypesPtr[b->type].kind != gt_KONTOR)
      strcpy(b->name, "");
    b = gm_BuildNext();
  }
  for (b = gm_BuildQuery(1, 6); b != 0; b = gm_BuildNext()) {
    if (ai_BTypesPtr[b->type].kind != gt_KONTOR) {
      cnt = 0;
      strcpy(b->name, "");
      for (i = 0; i < 0xc; i++) {
        src = txt_Ptrs[TXT_GEB_KEIN_GEBAEUDE_POOL + (i + b->type * 0xe)];
        if (*src != 0) {
          char one[0x100];
          char text[0x200]; /* the first (dead) check's text: formatted and dropped */

          strcpy(one,
                 txt_Ptrs[TXT_GEB_KEIN_GEBAEUDE_POOL + (i + b->type * 0xe)]);
          bl = ai_lpBuildings;
          for (j = 0; j < 0x100; j++, bl++) {
            if (bl->type != 0 && strcmp(bl->name, one) == 0)
              break;
          }
          if (j < 0x100)
            continue;
          if (strlen(one) < 0x20)
            strcpy(names[cnt++], one);
          else
            sprintf(text, "Building name too long: %s", one);
        }
      }
      if (cnt != 0) {
        r = util_Random((unsigned char)cnt);
        u = names[r & 0xffff];
        if (strlen(u) < 0x20)
          strcpy(b->name, u);
        else {
          sprintf(err, "Building name too long: %s", u);
          err_Message(err);
        }
      }
    }
  }
}
/* 0x511ad0, "init_LocalData": selects the town universe, makes the player records (0x4feb30 / 0x4feb60) unless the flag 0x40 is set, finds the two judges (the characters of the kind 0xc, from the second record on, with the faith 0 / 1: the "Richter Katholisch" / "Richter Evangelisch", stored in 0x6f1bfc / 0x6f1c00) and the list of the characters of the kind 0xb (0x6f1c04); a missing judge is an error; names the buildings (0x511890) unless the flags 0x44 are set; then 0x50cc60 */

void init_LocalData(void) {
  int i, n;

  d3if_SelectScene(0, 0);
  if ((ai_GameFlags & GAME_NETSAVED) == 0) {
    gm_UpdatePlayers();
    for (i = 0; i < 4; i++) {
      if (ai_PlayerSlotsArr[i].name[0] == 0)
        break;
      gm_InitPlayerRecord(i);
    }
  }
  n = 2;
  for (i = 1; i < 0x300; i++) {
    if (n == 0)
      break;
    if (ai_Chars[i].kind == AICHAR_JUDGE) {
      if (ai_Chars[i].faith == 0)
        ai_JudgeCatholic = &ai_Chars[i];
      else if (ai_Chars[i].faith == 1)
        ai_JudgeProtestant = &ai_Chars[i];
      else
        continue;
      n--;
    }
  }
  n = 0;
  for (i = 0; i < 0x300; i++)
    if (ai_Chars[i].kind == AICHAR_GUARD)
      ai_KindBChars[n++] = &ai_Chars[i];
  if (ai_JudgeCatholic == 0)
    err_Message("init_LocalData(): gm_RichterKatholisch==NULL");
  if (ai_JudgeProtestant == 0)
    err_Message("init_LocalData(): gm_RichterEvangelisch==NULL");
  if ((ai_GameFlags & (GAME_NETWORK | GAME_NETSAVED)) == 0)
    init_NameBuildings();
  gm_ResetStock();
}
/* 0x511bc0, fills the markets of the player p: for every one of the 0x55 goods records of the player's stock
   (0x7d6a70 + p * 0x2a90) that has a market object (gm_FindMarketObject) a random part of the record's demand
   is sent to the market (cm_SendExSellObject): 0.5 .. 1.5 of it for the goods kinds 0x17 / 0x25, 0.2 .. 1.2
   for the others. 0x55 fills all of the player's slots at the start of a game */

void init_FillMarkets(int p) {
  int i;
  char *pr;
  GMSTOCK *g;
  AIOBJ *m;

  i = 0x55;
  g = &gm_StockBlocks_abu7[p].goods[0];
  do {
    pr = (char *)ai_Goods + g->item * 0x41;
    m = gm_FindMarketObject(g->item);
    if (m != 0) {
      if (*pr == 0x17 || *pr == 0x25)
        cm_SendExSellObject(m->objId, -1, g->item,
                            (int)((util_RandomF() + 0.5) * g->demand),
                            ai_OwnPlayer, 0);
      else
        cm_SendExSellObject(m->objId, -1, g->item,
                            (int)((util_RandomF() + 0.2) * g->demand),
                            ai_OwnPlayer, 0);
    }
    g++;
    i--;
  } while (i != 0);
}
/* 0x511c70, gives the buildings of the classes 1 / 4 / 2 and of the types 0x13 / 4 / 0x10 / 5 / 9 (not 0xb) to the first character of the kind 6: 64000 in the building's money word (+0x39), the ownership (0x4c54a0), the staff (0x4c55d0) and the object 0x135 */

void init_GiveFirstPlayerBuildings(void) {
  AICHAR *c;
  int i;
  AIBLD *b;
  char k;

  c = &ai_Chars[0];
  for (i = 0; i < 0x300; i++) {
    if (c->kind == AICHAR_PLAYER)
      break;
    c += 1;
  }
  b = ai_lpBuildings;
  while (1) {
    if (b->type != 0 &&
        ((gm_BuildingClass(b->type) == 1 || gm_BuildingClass(b->type) == 4 ||
          gm_BuildingClass(b->type) == 2 ||
          ((k = ai_BTypesPtr[b->type].kind) == 0x13 || k == gt_DIEBESGILDE)) ||
         (k == gt_RAEUBERLAGER || (k == gt_GELDLEIHE || k == gt_LAGERHAUS))) &&
        ai_BTypesPtr[b->type].kind != gt_WALDSTUECK) {
      int v = 64000;
      cm_BeginFieldBlock(b, b->id);
      cm_AddFieldDelta(4, 1, (char *)&b->budget - cm_FieldObject, &v);
      cm_SendFieldDeltas();
      cm_SendOwnership(b->id, c->netId, c->netId);
      cm_SendHire(b, AICHAR_FOREMAN, 0, ai_BTypesPtr[b->type].jobs[0]);
      cm_SendExSellObject(b->id, -1, ob_KARREN_MITTEL, 1, ai_OwnPlayer, 0);
    }
    b += 1;
  }
}
/* 0x511dc0, the universe of the scene of the object prototype p (a new one marked dirty (0xfd7f75) is only reserved, named after the prototype, and loaded later; the current prototype 0x6f2310 is loaded at once by 0x50d7f0) */

int init_ObjectSceneUniverse(AIOBJ *p) {
  int uni;
  char *d, *s;
  char c;

  if (init_ObjectUniverse[p->type] == -1) {
    if (p == sv_PanelShown) {
      init_LoadObjectScene(p->type);
      return init_ObjectUniverse[p->type];
    }
    uni = d3t_FindFreeScene();
    if (uni == -1)
      return -1;
    init_ObjectUniverse[p->type] = uni;
    d3_Scenes_afa5[uni].dirty = 1;
    strcpy(d3_Scenes_afa5[uni].name, (char *)ai_Goods + p->type * 0x41 + 1);
  }
  return init_ObjectUniverse[p->type];
}
/* 0x511e60, the universe of the scene of the building b's type (0x76fa60): reserved (marked dirty, named after the type) when it is not the current building, else loaded at once by 0x50dc30; -1 when no universe is free; both paths reach the one final return, which re-reads init_BuildingUniverse[k] */

int init_BuildingSceneUniverse(AIBLD *b) {
  unsigned k;
  int uni;

  k = ai_BTypesPtr[b->type].kind;
  if (init_BuildingUniverse[k] == -1) {
    if (b != ai_FallbackBuilding && b->type != gb_WALDSTUECK) {
      uni = d3t_FindFreeScene();
      if (uni == -1)
        return -1;
      init_BuildingUniverse[k] = uni;
      d3_Scenes_afa5[uni].dirty = 1;
      strcpy(d3_Scenes_afa5[uni].name, (char *)ai_BTypesPtr + b->type * 0x24d + 1);
    } else
      init_LoadBuildingScene(b->type);
  }
  return init_BuildingUniverse[k];
}

extern unsigned char init_TextureSet; /* 0x6f1c24 */
/* 0x511f20, a scene callback of the object o (a function start Ghidra missed, registered with 0x438e60 (0x1e0) by
   0x513050; base is the object list of the scene: the scene object's +0x14, else the scene building's list): links an
   object of the object prototypes (kind byte +0x4b = 1) with its instance record and shows / hides it.
   An object whose goods class is none of 2 / 0x1d / 0x21 / 6 and that has an instance in the scene list: with a
   parent of the object prototypes it is shown only when the parent has an instance too, and a building part is then
   hidden when a part of the same class precedes it in the scene building's part list (ai_BTypesPtr +0x22 / +0x23) or
   comes after the parent's; without a parent (or with another parent) it is hidden behind later parts of its class.
   A class 2 / 0x21 / 6 object takes its instance from the scene building (gm_Query 2, 6), its mask 1 when the player
   may use it (gm_PermissionBits 0x4000); an object without an instance is hidden (classes 0x1d / 0x21 excepted).
   An instance flagged 0xa0 (+0x13) gets the effect "Effekte/upgrade2.esc" at its bounding sphere once (the flags are
   cleared). The objects named "no_*" are hidden when the prototype after the prefix has an instance, "pfl_*" /
   "vg_*" select the texture set init_TextureSet. */
void init_SyncSceneObjects(D3OBJECT *o) {
  AIOBJ *base; /* the object list of the scene */
  char *
      g; /* the ai_Goods record (0x41 bytes) of o's prototype, its class at 0 */
  AIOBJ *rec, *s, *e;
  D3OBJECT *parent;
  AIBTYPE *bt;
  EVTSCRIPT *sc;
  unsigned id;
  unsigned short a, b;
  int kind, fx, i, ia, ib;

  rec = 0;
  id = o->pickId & INIT_PROTO_MASK;
  kind = o->pickBytes[3];
  base = ai_SceneObject != 0 ? ai_SceneObject->list : ai_pSceneBldg->objList;
  if (kind == 1) {
    g = (char *)ai_Goods + id * 0x41;
    if (g[0] != 2 && g[0] != 0x1d && g[0] != 0x21 && g[0] != 6 &&
        (rec = gm_Query(base, 1, 0, id)) != 0) {
      rec->obj = 0;
      parent = o->parent;
      if (parent != 0) {
        unsigned pid = parent->pickId & INIT_PROTO_MASK;

        if (parent->pickBytes[3] == 1) {
          s = gm_Query(base, 1, 0, pid);
          if (s != 0) {
            char *sg;

            d3if_ShowTree(o, 1);
            o->owner = rec;
            o->mask = 0;
            rec->obj = o;
            if (gm_IsBuildingKind(rec->type) != 0) {
              for (e = gm_Query(base, 1, 4, (unsigned char)g[0]); e != 0;
                   e = gm_QueryNext()) {
                a = e->type;
                b = rec->type;
                if (a != b) {
                  ia = -1;
                  ib = -1;
                  bt = &ai_BTypesPtr[ai_pSceneBldg->type];
                  for (i = 0; i < bt->nslots; i++) {
                    if ((bt->objs[i] & 0x7fff) != 0) {
                      if (a == (bt->objs[i] & 0x7fff))
                        ia = i;
                      else if (b == (bt->objs[i] & 0x7fff))
                        ib = i;
                    }
                  }
                  if (ia != -1 && ia > ib)
                    d3if_ShowTree(o, 0);
                }
              }
            }
            sg = (char *)ai_Goods + s->type * 0x41;
            if (gm_IsBuildingKind(rec->type) != 0) {
              for (e = gm_Query(base, 1, 4, (unsigned char)sg[0]); e != 0;
                   e = gm_QueryNext()) {
                if (e->type > s->type)
                  d3if_ShowTree(o, 0);
              }
            }
          } else {
            d3if_ShowTree(o, 0);
            o->owner = 0;
          }
        } else {
          d3if_ShowTree(o, 1);
          o->owner = rec;
          o->mask = 0;
          rec->obj = o;
          if (gm_IsBuildingKind(rec->type) != 0) {
            for (e = gm_Query(base, 1, 4, (unsigned char)g[0]); e != 0;
                 e = gm_QueryNext()) {
              if (e->type > rec->type)
                d3if_ShowTree(o, 0);
            }
          }
        }
      } else {
        g = (char *)ai_Goods + id * 0x41;
        d3if_ShowTree(o, 1);
        o->owner = rec;
        if (g[0] != 0x1d)
          o->mask = 0;
        rec->obj = o;
        if (gm_IsBuildingKind(rec->type) != 0) {
          for (e = gm_Query(base, 1, 4, (unsigned char)g[0]); e != 0;
               e = gm_QueryNext()) {
            if (e->type > rec->type)
              d3if_ShowTree(o, 0);
          }
        }
      }
    } else if (g[0] != 0x1d &&
               (rec = gm_Query(ai_pSceneBldg->objList, 2, 6, 0, id)) != 0) {
      d3if_ShowTree(o, 1);
      o->owner = rec;
      if (g[0] == 6 || g[0] == 2) {
        if (ai_FallbackBuilding != 0) {
          if (gm_PermissionBits(ai_PlayerId, ai_pSceneBldg, rec, 0) & 0x4000)
            o->mask = 1;
        } else {
          o->mask = 0;
        }
      } else {
        o->mask = 0;
      }
      rec->obj = o;
    } else if (ai_Goods[id].type != 0x1d && ai_Goods[id].type != 0x21) {
      o->owner = 0;
      if (o->type != 1)
        d3if_ShowTree(o, 0);
    }
    if (rec != 0 && (rec->flags13 & 0xa0) != 0) {
      D3VECTOR4 center;
      float radius;

#ifndef REGUILD_TARGET_tl /* no deflated objects in the TL (tl:0x500522) */
      if (o->info == 0)
        d3_InflateObject(o);
#endif
      if (o->material != 0 &&
          d3t_GetBoundingSphere(o, d3_pCamera, &center.v, &radius) != 0) {
        fx = (int)(radius * 1.5);
        sc = evt_Load("Effekte/upgrade2.esc");
        if (sc != 0)
          evt_RunScriptArgs(sc, 6, (int)center.v.x, (int)center.v.y, (int)center.v.z,
                            (int)radius, fx, o);
      }
      rec->flags13 &= 0x5f;
    }
  }
  if (strncmp(o->name, "no_", 3) == 0) {
    i = gm_FindObjectProto(o->name + 6);
    if (i != -1) {
      if (ai_Goods[i].type == 2) {
        s = gm_Query(ai_pSceneBldg->objList, 1, 0, i);
        if (s != 0)
          d3if_ShowTree(o, 0);
        else
          d3if_ShowTree(o, 1);
      } else {
        s = gm_Query(base, 1, 0, i);
        if (s != 0)
          d3if_ShowTree(o, 0);
        else
          d3if_ShowTree(o, 1);
      }
    }
    return;
  }
  if (strncmp(o->name, "pfl_", 4) == 0 || strncmp(o->name, "vg_", 3) == 0) {
    if (o->info != 0)
      d3if_SelectTextureSet(o, o->info, init_TextureSet, 1);
    else
      d3if_SelectTextureSet(o, &o->material->surf[0], init_TextureSet, 1);
  }
}
/* 0x5124d0, the first building of the type 0xb: 0x511e60 */

void init_LoadTypeBScene(void) {
  AIBLD *b;

  b = gm_BuildQuery(1, 5, gt_WALDSTUECK);
  if (b != 0)
    init_BuildingSceneUniverse(b);
}
/* 0x5124f0, loads the shopping script of the building b for the character of b's master (gm_FindCharacterByMaster)
   when it is among the scene characters ai_SceneCharsEntries with its byte +8 above 1 and, with an object o, its model
   belongs to o's group (+0x30): "%slocations\%s\Einkauf_%s.esc" in the script folder evt_Path with the name of b's
   type for a home, else of o's prototype. When the file exists, an earlier script of the character's model (+0x28)
   is stopped, the new one runs with the model and ai_FavourComment, the script records the model and its id goes to
   the model and to init_ShopScript (-1 when the script does not load). */
void init_LoadShopScript(AIBLD *b, AIOBJ *o) {
  AICHAR *c, *w, *m;
  int i;
  char *goods; /* the prototype name of o (null-checked, the home type wins) */
  EVTSCRIPT *h, *old;
  char *name;
  int id;
  char buf[0x104];
  VFSDIR *dir; /* the directory vfs_FindFile found the script in (unread) */
  char s2[0x30];

  name = 0;
  w = 0;
  c = 0;
  m = gm_FindCharacterByMaster(b);
  for (i = 0; i < 0x20; i++) {
    if (w != 0)
      break;
    c = ai_SceneCharsEntries[i];
    if (c != 0 && c == m)
      w = c;
  }
  if (w != 0 && w->health > 1 &&
      (o == 0 || w->scene->scriptGroup == o->objId)) {
    goods = 0;
    if (gm_IsHomeType(b) != 0)
      name = (char *)&ai_BTypesPtr[b->type];
    else
      goods = (char *)ai_Goods + o->type * 0x41;
    if (goods == 0)
      sprintf(buf, "%slocations\\%s\\Einkauf_%s.esc", evt_Path, name + 1,
              name + 1);
    else
      sprintf(buf, "%slocations\\%s\\Einkauf_%s.esc", evt_Path, goods + 1,
              goods + 1);
    if (vfs_FindFile(buf, vfs_Root, &dir) != 0) {
      sprintf(s2, "sp_%i", c->netId);
      h = evt_LoadScript(buf);
      if (h != 0) {
        id = c->scene->scriptId;
        if (id != -1 && (old = evt_FindById(id)) != 0)
          evt_Stop(old);
        evt_RunScriptArgs(h, 2, c->scene, ai_FavourComment);
        h->character = c->scene;
        c->scene->scriptId = h->id;
        init_ShopScript = h->id;
        return;
      }
      init_ShopScript = -1;
    }
  }
}
/* 0x5126a0, the scene callback for the "sfx_" objects (a function start Ghidra missed): starts the sound
   named after the prefix (the name's "_l" / "_r" suffixes decide on looping and a 2000 ms delay) at the
   object's position (d3snd_Attach, volume 0x7f, range the object's sound radius + 50) when sound is on
   (snd_SfxEnabled), then clears the object's state (0x224) */

void init_SoundObjectHook(D3OBJECT *o) {
  char name[0x100];
  int loop, delay;
  struct D3SOUND *h;
  struct SBSAMPLE *s;
  int radius;

  if (strncmp(o->name, "sfx_", 4) == 0) {
    strcpy(name, o->name + 4);
    loop = strstr(name, "_l") == 0;
    if (strstr(name, "_r") != 0) {
      delay = 2000;
      loop = 0;
    } else
      delay = 0;
    if (snd_SfxEnabled != 0) {
      s = sb_GetSample(0, name);
      if (s != 0) {
        radius = (int)o->soundRange;
        h = d3snd_Attach(s, o, 0x7f, (float)(radius + 0x32));
        if (h != 0)
          d3snd_Play(h, 0, loop, delay);
      }
    }
    o->mask = 0;
  }
}
/* 0x512780, the scene object callback for "gate" objects: sets the state (+0x224 = 1, the flag 1 of +0x211 cleared) when the name contains "gate", else the state 0 */

void init_GateObjectHook(D3OBJECT *o) {
  if (strstr(o->name, "gate") != 0) {
    o->mask = 1;
    o->D3OF_SAVEDPOSE_B &= ~D3OF_SAVEDPOSE;
    return;
  }
  o->mask = 0;
}
/* 0x5127c0, the sound hook of the "sfx_" scene objects: frees the sound at D3OBJECT.sound (0x4179d0) */

void init_SoundObjectFreeHook(D3OBJECT *o) {
  if (strncmp(o->name, "sfx_", 4) == 0 && o->sound != 0)
    d3snd_Free(o->sound);
}
/* 0x5127f0, starts the looped sound name once (its volume scaled by the 0.7 of 0x61adfc) and keeps its handle in
   the table 0x76fd80 (16 entries) */

void init_PlayTownSound(char *name, int volume, int delay) {
  struct SBSAMPLE *h;

  h = sb_PlaySample(0, name, 0, 0x3f, (int)(volume * init_SoundVolume), 1,
                    delay);
  if (init_TownSoundCount < 0x10) {
    init_TownSounds[init_TownSoundCount] = h;
    init_TownSoundCount++;
  }
}
/* 0x512840, the ambient sound of a graveyard building b of the type 0x1e on the map (the word +0x29 == 0xfd): "AesteKnacken_s" */

void init_PlayGraveyardSound(AIBLD *bld) {

  gm_ClockSeason(&ai_Time_rec);
  if (bld != 0) {
    if (gm_IsHomeType(bld) != 0 && bld->mainRoom == ob_AUSSEN_RAUM && bld->type == gb_WALDSTUECK)
      init_PlayTownSound("AesteKnacken_s", 0x50, 8000);
  }
}
/* 0x512890, stops all sounds of the town table (0x427290) */

void init_StopTownSounds(void) {
  int i, n;

  i = 0;
  if (0 < init_TownSoundCount) {
    do {
      sb_Stop(init_TownSounds[i], 1);
      n = init_TownSoundCount;
      init_TownSounds[i] = 0;
      i++;
    } while (i < n);
  }
  init_TownSoundCount = 0;
}
/* 0x5128d0, switches the seasonal textures of the town scene (the 8 tile type names D3FLMAP.typenames of d3_Terrain) to
   the current season (gm_ClockSeason): when no name carries the season's suffix yet, each is cut at its old suffix
   ("_FRUEHLING" / "_HERBST" / "_SNOW") and gets the season's suffix when that texture exists (tex_FindFile), then
   the tile is set again (d3fl_ReplaceTexture). The summer (1) only cuts the suffixes (a name without one stays as
   it is); the four seasons are four near copies in the original. */

void init_SetSeasonTextures(void) {
  int season, i, found;
  char *nm, *u;
  char a[0x80], b[0x80];

  season = gm_ClockSeason(&ai_Time_rec);
  if (d3_Terrain == 0)
    return;
  if (season == 3) {
    found = 0;
    i = 0;
    while (!found) {
      if (i >= 8)
        break;
      nm = d3_Terrain->typenames[i];
      if (*nm != 0 && strstr(nm, "_SNOW") != 0)
        found = 1;
      i++;
    }
    if (found)
      return;
    for (i = 0; i < 8; i++) {
      nm = d3_Terrain->typenames[i];
      if (*nm != 0) {
        strcpy(a, nm);
        if ((u = strstr(a, "_FRUEHLING")) != 0 ||
            (u = strstr(a, "_HERBST")) != 0 || (u = strstr(a, "_SNOW")) != 0)
          *u = 0;
        sprintf(b, "%s_SNOW", a);
        if (tex_FindFile(b) != 0)
          d3fl_ReplaceTexture(d3_Terrain, b, i);
        else
          d3fl_ReplaceTexture(d3_Terrain, a, i);
      }
    }
    return;
  }
  if (season == 2) {
    found = 0;
    i = 0;
    while (!found) {
      if (i >= 8)
        break;
      nm = d3_Terrain->typenames[i];
      if (*nm != 0 && strstr(nm, "_HERBST") != 0)
        found = 1;
      i++;
    }
    if (found)
      return;
    for (i = 0; i < 8; i++) {
      nm = d3_Terrain->typenames[i];
      if (*nm != 0) {
        strcpy(a, nm);
        if ((u = strstr(a, "_FRUEHLING")) != 0 ||
            (u = strstr(a, "_HERBST")) != 0 || (u = strstr(a, "_SNOW")) != 0)
          *u = 0;
        sprintf(b, "%s_HERBST", a);
        if (tex_FindFile(b) != 0)
          d3fl_ReplaceTexture(d3_Terrain, b, i);
        else
          d3fl_ReplaceTexture(d3_Terrain, a, i);
      }
    }
    return;
  }
  if (season == 0) {
    found = 0;
    i = 0;
    while (!found) {
      if (i >= 8)
        break;
      nm = d3_Terrain->typenames[i];
      if (*nm != 0 && strstr(nm, "_FRUEHLING") != 0)
        found = 1;
      i++;
    }
    if (found)
      return;
    for (i = 0; i < 8; i++) {
      nm = d3_Terrain->typenames[i];
      if (*nm != 0) {
        strcpy(a, nm);
        if ((u = strstr(a, "_FRUEHLING")) != 0 ||
            (u = strstr(a, "_HERBST")) != 0 || (u = strstr(a, "_SNOW")) != 0)
          *u = 0;
        sprintf(b, "%s_FRUEHLING", a);
        if (tex_FindFile(b) != 0)
          d3fl_ReplaceTexture(d3_Terrain, b, i);
        else
          d3fl_ReplaceTexture(d3_Terrain, a, i);
      }
    }
    return;
  }
  if (season == 1) {
    found = 0;
    i = 0;
    while (!found) {
      if (i >= 8)
        break;
      if (d3_Terrain->typenames[i][0] != 0 &&
          (strstr(d3_Terrain->typenames[i], "_FRUEHLING") != 0 ||
           strstr(d3_Terrain->typenames[i], "_HERBST") != 0 ||
           strstr(d3_Terrain->typenames[i], "_SNOW") != 0))
        found = 1;
      i++;
    }
    if (!found)
      return;
    for (i = 0; i < 8; i++) {
      nm = d3_Terrain->typenames[i];
      if (*nm != 0) {
        strcpy(a, nm);
        if ((u = strstr(a, "_FRUEHLING")) != 0 ||
            (u = strstr(a, "_HERBST")) != 0 || (u = strstr(a, "_SNOW")) != 0) {
          *u = 0;
          if (tex_FindFile(a) != 0)
            d3fl_ReplaceTexture(d3_Terrain, a, i);
        }
      }
    }
  }
}
/* 0x512de0, for the scene objects "pfl_" / "vg_" / "!vg_": switches their mesh textures (0x446f30, the mesh data
   at +0x1cc) to the current set (init_TextureSet) */

void init_PlantTextureSetHook(D3OBJECT *o) {
  if (strncmp(o->name, "pfl_", 4) != 0 && strncmp(o->name, "vg_", 3) != 0 &&
      strncmp(o->name, "!vg_", 4) != 0)
    return;
  d3if_SelectTextureSet(o, o->info, init_TextureSet, 1);
}
/* 0x512e40, the scene object callback: unless the object is of the kind 2 / 4 it switches the textures of the
   object's mesh (D3OBJECT.material, the set list at +0xf4) to the current set (init_TextureSet, 0x446f30) */

char init_TextureSetHook(D3OBJECT *o) {
  int s;

  s = o->kind;
  if (s != 2 && s != 4) {
    /* @original: the kind 3 had its own arm, the same call; VC6 merged the two calls and left the
       dead cmp ecx,3 in the argument setup */
    if (s == 3)
      d3if_SelectTextureSet(o, &o->material->surf[0], init_TextureSet, 1);
    else
      d3if_SelectTextureSet(o, &o->material->surf[0], init_TextureSet, 1);
  }
  return 1;
}
/* 0x512e80, the scene callback (a function start Ghidra missed) for the objects of a building b whose state is not 2 / 3 / 4 and whose name does not start with "pfl_" / "vg_" / "!vg_": registers (0x446f30) the object with its list for every slot 0 .. (the building kind's rank byte (+0x247) - 1, + 1 for the type 2) */

char init_BuildingTextureSetHook(D3OBJECT *o, void *ctx) {
  unsigned char *b = ctx;
  char *p;
  int n, i;
  int st;

  p = (char *)ai_BTypesPtr + (unsigned)*b * 0x24d;
  n = (unsigned char)p[0x247] - 1;
  if (*p == 2)
    n++;
  st = o->kind;
  if (st == 2 || st == 4 || st == 3)
    return 1;
  if (strncmp(o->name, "pfl_", 4) != 0 && strncmp(o->name, "vg_", 3) != 0 &&
      strncmp(o->name, "!vg_", 4) != 0) {
    for (i = 0; i <= n; i++)
      d3if_SelectTextureSet(o, o->info, i, 1);
  }
  return 1;
}
/* 0x512f30, sets the 16 character animations (ch_PreloadAnims, 0x404200) of the characters that live in or belong
   to the building b (its scene object +0x16c or the group id +0x2c), from the class animation record of the table
   0x61ae08 whose kind is b's class (init_ClassAnims) */

void init_SetCharacterAnimations(AIBLD *b) {
  int idx;
  unsigned char *cls;
  AICHAR *c;
  CHARACTER *ch;
  INIT_ANIMSET *r;

  cls = (unsigned char *)&ai_BTypesPtr[b->type];
  for (idx = 0; init_ClassAnims[idx].kind != 0; idx++)
    if (init_ClassAnims[idx].kind == *cls)
      break;
  r = init_ClassAnims + idx;
  sv_CollectGroupCharacters(b);
  c = ai_Chars;
  do {
    ch = c->scene;
    if (ch != 0 && (c->bld == b || ch->group == b->id)) {
      ch_PreloadAnims(ch, 0x10, r->names[0], r->names[1], r->names[2],
                      r->names[3], r->names[4], r->names[5], r->names[6],
                      r->names[7], r->names[8], r->names[9], r->names[10],
                      r->names[11], r->names[12], r->names[13], r->names[14],
                      r->names[15]);
    }
    c++;
  } while (
      (intptr_t)&c->scene <
      (intptr_t)&ai_Chars[INIT_CHARACTER_COUNT]
          .scene); /* the original walks and compares the model field's address */
}
/* 0x513050, enters the scene of the building b (init_ShowBuildingScene): the room object o (the slot of b's object
   list, or 0xfd = the building's own scene) selects the universe (init_ObjectUniverse / init_BuildingUniverse),
   the scene object ai_SceneObject / the building ai_pSceneBldg are set, the detail tree "ordner_DETAILS" is
   shown, the group / dialog state (ch_CurrentGroup / evt_NoGroup) and the fog / light / season defaults are set
   (d3o_FogScale = 1.0, d3_LightKeyBudgetVisible = 0x800, init_TextureSet = season), the scene callbacks are
   registered for home-type buildings (init_PlantTextureSetHook / init_TextureSetHook, mask 0xc0), for the gates
   (init_GateObjectHook, 0x20) and for the scene records (init_SyncSceneObjects, 0x1e0), the objects of the
   building / of its person are shown and the characters near it placed (at most 4, or 8 for the class 0x16;
   ch_List first, then the models of the ai_Chars records) */

#ifdef REGUILD_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 92's minimal functions for the /OPT:ICF survivors
   (notes/vc6-data.md, "How LINK 6.00.8447 /OPT:ICF picks the survivor"). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place are ours
   (between init_SetCharacterAnimations and init_ShowBuildingScene), the minimum that has the fitted key (144, 16):
   14 stores through p, 16 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_f3init_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
  p[7] = a;
  p[8] = a;
  p[9] = a;
  p[10] = a;
  p[11] = a;
  p[12] = a;
  p[13] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
  gm_GoodBld[6] = a;
  gm_GoodBld[7] = a;
  gm_GoodBld[8] = a;
  gm_GoodBld[9] = a;
  gm_GoodBld[10] = a;
  gm_GoodBld[11] = a;
  gm_GoodBld[12] = a;
  gm_GoodBld[13] = a;
  gm_GoodBld[14] = a;
  gm_GoodBld[15] = a;
}
#endif
void init_ShowBuildingScene(AIBLD *b, int slot) {
  AIOBJ *o, *cart;
  CHARACTER *t;
  AICHAR *c;
  struct D3OBJECT *d;
  int season, cls, i, uni, limit, k;
  unsigned short proto;
  char *p;

  season = gm_ClockSeason(&ai_Time_rec);
  cls = gm_BuildingClass(b->type);
  p = (char *)ai_BTypesPtr + (unsigned)b->type * 0x24d;
  o = gm_Query(b->objList, 1, 0, slot);
  if (o == 0 || (proto = o->type) == 0xfd) {
    uni = init_BuildingUniverse[ai_BTypesPtr[b->type].kind];
    ai_SceneObject = 0;
    init_NoRoomNoOp();
  } else {
    ai_SceneObject = o;
    uni = init_ObjectUniverse[proto];
    init_RoomNoOp();
  }
  if (d3_CurrentScene == uni &&
      (ai_PlayerBuilding == 0 || ai_PlayerBuilding == b) &&
      (ai_FallbackBuilding == 0 || ai_FallbackBuilding == b)) {
    d = d3_FindObject(0, 0x180, 0, "ordner_DETAILS");
    if (d != 0) {
      if (ai_GfxDetail == 0)
        d3if_ShowTree(d, 0);
      else
        d3if_ShowTree(d, 1);
    }
    ch_CurrentGroup = b->id;
    if (sv_PanelShown != 0)
      evt_NoGroup = sv_PanelShown->objId;
    else
      evt_NoGroup = b->id;
    if (season == 1)
      init_TextureSet = 1;
    else if (season == 0)
      init_TextureSet = 0;
    else if (season == 2)
      init_TextureSet = 2;
    else if (season == 3)
      init_TextureSet = 3;
    d3_FogByDistance = 0;
    d3o_FogScale = 1.0f;
    d3_LightKeyBudgetVisible = 0x800;
    if (gm_IsHomeType(b) != 0) {
      d3_ForEachObject2(d3_DefaultScene, 0, 0xc0, init_PlantTextureSetHook);
      d3_ForEachObject2(d3_DefaultScene, 0, 0xc0,
                        (void (*)(D3OBJECT *))init_TextureSetHook);
    }
    if (b->type == gb_WALDSTUECK && slot == 0xfd)
      veg_ShowPlants(b->plants);
    ai_pSceneBldg = b;
    sv_CollectGroupCharacters(b);
    d3_ForEachObject2(d3_DefaultScene, 0, 0x1e0, init_SyncSceneObjects);
    d3_ForEachObject2(d3_DefaultScene, 0, 0x20, init_GateObjectHook);
    gm_ShowBuildingObjects(b);
    i = 0;
    if (*p == 0x16)
      limit = 8;
    else if (*p == 1)
      limit = 4;
    else
      limit = 8;
    for (k = 0; k < INIT_CHARACTER_COUNT; k++) {
      t = ch_List[k];
      if (t != 0 && d3t_SceneIndex(t->scene) == uni) {
        if (t->group == b->id || t->scriptGroup == o->objId) {
          ch_SetVisible(t, 1);
          ch_PlaceOnGround(t, 0);
        } else
          ch_SetVisible(t, 0);
      }
    }
    for (k = 0; k < INIT_CHARACTER_COUNT; k++) {
      c = &ai_Chars[k];
      if (c->scene != 0 && d3t_SceneIndex(c->scene->scene) == uni) {
        t = c->scene;
        if ((t->group == b->id || t->scriptGroup == o->objId) && i < limit) {
          ch_SetVisible(t, 1);
          ch_PlaceOnGround(c->scene, 0);
          gm_SelectModelVariant(c);
          gm_ChooseHeadIcon(c);
          i++;
        } else
          ch_SetVisible(t, 0);
      }
    }
    cart = gm_Query(0, 2, 7, 4, 0x1d);
    while (cart != 0) {
      t = cart->sceneObj;
      if (t->scene == d3_DefaultScene && t->group == b->id) {
        ch_SetVisible(t, 1);
        ch_PlaceOnGround(t, 0);
        ch_PlaceTransport(t, 1);
      } else if (t->scene == d3_DefaultScene)
        ch_SetVisible(t, 0);
      cart = gm_QueryNext();
    }
  }
}
/* unlinked: an empty no-argument call of the valid-room branch of init_ShowBuildingScene; LINK folds it (/OPT:ICF)
   into ai_MsgNoOp, 0x4b70f0, where both of the original's calls point. A distinct symbol, as the original keeps the
   two calls apart (one symbol in both arms is merged into one call). static: LINK 6 folds a static COMDAT only with
   static ones, and the exe's 0x4b70f0 is a second `ret` beside d3io_NoopCallback */
#ifdef REGUILD_TARGET_tl
/* the TL's hardware lights (src/tl/d3_light.c) */
extern D3VECTOR4 d3_DiffuseColor; /* tl:0x6264a4 */
extern D3VECTOR4 d3l_AttenConst;  /* tl:0x6264b4 */
extern D3VECTOR4 d3l_AttenScale;  /* tl:0x6264c4 */
extern float d3l_DirScale;        /* tl:0x6264d4 */
extern float d3l_PointScale;      /* tl:0x6264d8 */

/* tl:0x5015e0, the TL's body: the light of a room scene (the material's diffuse colour 1 / 0.9 / 1, the point lights'
   attenuation, the directional and point light scales); the exe's is empty (software relighting). The name is the
   exe's */
static void init_RoomNoOp(void) {
  d3_DiffuseColor.x = 1.0f;
  d3_DiffuseColor.y = 0.9f;
  d3_DiffuseColor.z = 1.0f;
  d3l_AttenConst.x = 0.0f;
  d3l_AttenConst.y = 0.001f;
  d3l_AttenConst.z = 1.0f;
  d3l_AttenScale.x = 0.001f;
  d3l_AttenScale.y = 0.001f;
  d3l_AttenScale.z = 1.0f;
  d3l_DirScale = 1.2e-05f;
  d3l_PointScale = 0.064962998f;
}

/* tl:0x501650, the same for the building's own scene and the town (init_AfterTownLoad): diffuse 1 / 1 / 1 */
static void init_NoRoomNoOp(void) {
  d3_DiffuseColor.x = 1.0f;
  d3_DiffuseColor.y = 1.0f;
  d3_DiffuseColor.z = 1.0f;
  d3l_AttenConst.x = 0.0f;
  d3l_AttenConst.y = 0.001f;
  d3l_AttenConst.z = 1.0f;
  d3l_AttenScale.x = 0.001f;
  d3l_AttenScale.y = 0.001f;
  d3l_AttenScale.z = 1.0f;
  d3l_DirScale = 1.1e-05f;
  d3l_PointScale = 0.008f;
}
#else
static void init_RoomNoOp(void) {}

/* unlinked: the same for the other branch of init_ShowBuildingScene (folded into ai_MsgNoOp, 0x4b70f0) */
static void init_NoRoomNoOp(void) {}
#endif
/* 0x513400, finishes the scene of the building b (init_FinishBuildingScene): one of the "contact_EINKAUF*" shop
   counter dummies ("contact_EINKAUF", then _METALL / _SKRIPTE / _HOLZ / _STEIN) is shown for the local player and
   its state (+0x224) set, else the shopping script of the building is loaded (init_LoadShopScript, also for the
   class 5 buildings without a contact dummy); then the sound hook of the "sfx_" objects is registered (mask 0x20),
   the graveyard ambience played, the texture-set slot hook registered for the buildings that are no home type
   (mask 0xc0), the detail level set (d3_Terrain), the season textures switched and the sky colours updated */

void init_FinishBuildingScene(AIBLD *b, AIOBJ *o) {
  D3OBJECT *d;
  char *p;

  p = (char *)ai_BTypesPtr + (unsigned)b->type * 0x24d;
  if (o == 0)
    o = gm_Query(b->objList, 2, 6, 0, ob_AUSSEN_RAUM);
  d = d3_FindObject(0, 0xa0, 0, "contact_EINKAUF");
  if (d == 0)
    d = d3_FindObject(0, 0xa0, 0, "contact_EINKAUF_METALL");
  if (d == 0)
    d = d3_FindObject(0, 0xa0, 0, "contact_EINKAUF_SKRIPTE");
  if (d == 0)
    d = d3_FindObject(0, 0xa0, 0, "contact_EINKAUF_HOLZ");
  if (d == 0)
    d = d3_FindObject(0, 0xa0, 0, "contact_EINKAUF_STEIN");
  if (d != 0) {
    if (b->owner == ai_PlayerId)
      d3if_Show(d, 0);
    else {
      d3if_Show(d, 1);
      init_LoadShopScript(b, o);
    }
    d->mask = 1;
  } else if (*p == 5 && b->owner != ai_PlayerId)
    init_LoadShopScript(b, o);
  d3_ForEachObject2(d3_DefaultScene, 0, 0x20, init_SoundObjectHook);
  init_PlayGraveyardSound(b);
  if (gm_IsHomeType(b) == 0)
    d3_ForEachObject(d3_DefaultScene, 0, 0xc0, init_BuildingTextureSetHook, b);
  init_SetDetailLevel(d3_Terrain, 0);
  init_SetSeasonTextures();
  d3if_Prerender(0);
  sv_UpdateSkyColors();
}
/* 0x513590, sets the detail level of the scene s (its D3FLMAP.lod bitfield: 4 = high, 2 = middle, 1 = low) from the setting byte 0x6f35c8 + 2 and the frame limits, and tells the renderer (0x43f8a0 the size 0x80 / 0x40, 0x446dc0 the level); the flag f forces the update */

#ifdef REGUILD_TARGET_tl
/* the TL's (tl:0x501850): no floor cache, so no d3fl_SetDetail and no cache size (a) to compare. The image lays out
   the set-2 arm right behind the size / map tests (`je` from the size test, `jl` past it from the map test,
   tl:0x50188b) and the chain's `set == 2` test jumps back to it (`jne join; jmp`, tl:0x5018e0): the walk reached
   the map test before the arm, and the chain's arm is a second copy that the tail merger folded into the first.
   OURS-FIT (round 71): the goto into the size test's arm with the chain's own copy is that graph (the vc6-matching
   rule "if (A || B) X; else Y with X laid out before Y"); the image proves the graph and the merged copy, not the
   label. Every `||` / set-2-first / ternary / switch form (rounds 44, polish) is the `||` graph; a `goto L` for the
   chain's arm too (one copy) keeps the old layout (the walk reaches the arm from the chain first) */
void init_SetDetailLevel(D3FLMAP *s, char f) {
  int lvl, oldlvl;
  char set;

  lvl = 0;
  if (s == 0)
    return;
  oldlvl = s->lod;
  if (d3_CurrentScene == 0) {
    if (s->size == 0x40) {
    L:
      lvl = 1;
      s->lod = 1;
      init_Detail = 1;
    } else {
      if (ai_MapSz >= 0x780)
        goto L;
      set = ai_GfxFloorLod;
      if (set == 0) {
        lvl = 4;
        s->lod = 4;
        init_Detail = 4;
      } else if (set == 1) {
        lvl = 2;
        s->lod = 2;
        init_Detail = 2;
      } else if (set == 2) {
        lvl = 1;
        s->lod = 1;
        init_Detail = 1;
      }
    }
  } else if (ai_GfxFloorLod == 2) {
    lvl = 1;
    s->lod = 1;
  } else {
    lvl = 2;
    s->lod = 2;
  }
  if (oldlvl != s->lod || f != 0)
    d3fl_SetShift(s, lvl >> 1, 1);
}
#else
void init_SetDetailLevel(D3FLMAP *s, char f) {
  int a, lvl, size, oldlvl;
  char set;

  a = 0;
  lvl = 0;
  if (s == 0)
    return;
  oldlvl = s->lod;
  size = d3fl_DetailScale << d3fl_DetailSizeShift;
  if (d3_CurrentScene == 0) {
    if (s->size == 0x40 || ai_MapSz >= 0x780)
      set = 2;
    else
      set = ai_GfxFloorLod;
    if (set == 0) {
      lvl = 4;
      a = 0x80;
      s->lod = 4;
      init_Detail = 4;
    } else if (set == 1) {
      lvl = 2;
      a = 0x40;
      s->lod = 2;
      init_Detail = 2;
    } else if (set == 2) {
      lvl = 1;
      a = 0x40;
      s->lod = 1;
      init_Detail = 1;
    }
  } else if (ai_GfxFloorLod == 2) {
    lvl = 1;
    a = 0x40;
    s->lod = 1;
  } else {
    lvl = 2;
    a = 0x40;
    s->lod = 2;
  }
  if (a != size || f != 0)
    d3fl_SetDetail(a);
  if (oldlvl != s->lod || f != 0)
    d3fl_SetShift(s, lvl >> 1, 1);
}
#endif
/* 0x5136b0, leaves the town scene (a building is entered): unregisters the sound hooks (0x5127c0), stops the town
   sounds (0x512890), restores the frame limits, stops the shop script (init_ShopScript, whose scene object runs to
   its end) and clears the scene callbacks and the current group */

void init_LeaveTownScene(void *bld) {
  EVTSCRIPT *h;

  d3_ForEachObject2(d3_DefaultScene, 0, 0xa0, init_SoundObjectFreeHook);
  init_StopTownSounds();
  d3_LightKeyBudgetVisible = 0x400;
  d3_LightKeyBudgetCulled = 0x40;
  if (init_ShopScript != -1) {
    h = evt_FindById(init_ShopScript);
    if (h != 0) {
      evt_Stop(h);
      sv_RunFramesUntilStopped(h->id);
      init_ShopScript = -1;
    }
  }
  ch_ClearSceneCallbacks(d3_DefaultScene);
  ch_CurrentGroup = -1;
}
/* 0x513740, after loading a town: the season's texture set (gm_ClockSeason), the camera of the player's character
   (its player record: the saved camera angle / position / angle, the default 0.33 when it has none), the characters
   without a house (-1) that are not in the shown scene (ch_InflateModel / ch_SetVisible / gm_SelectModelVariant),
   the scene callbacks 0x512de0 (0xe0) / 0x512e40 (0xc0), the scene's own event 4 handler, the frame limits
   (init_SetSeasonTextures / init_SetDetailLevel) and the fog factor ai_FloatOne - 0.01 * the detail byte; then the
   sky (sv_UpdateSkyPhase) and the prerender (the map only when no scene switch evicted the textures) */

void init_AfterTownLoad(void) {
  AIFIN *cam;
  AICHAR *c;
  D3EVENT *events;
  int phase;

  phase = gm_ClockSeason(&ai_Time_rec);
  if (d3_CurrentScene == 0) {
    cam = gm_PlayerRecord(&ai_Chars[(unsigned short)ai_PlayerId]);
    if (cam == 0 || cam->camAngle == -1.0f) {
      sv_PlaceCamera(0.33f);
    } else {
      d3_SetObjectPos(d3_pCamera, &cam->camPos.v);
      sv_PlaceCamera(cam->camAngle);
      d3_pCamera->rotation.y = cam->camRot.y;
      d3_SetObjectRot(d3_pCamera, &d3_pCamera->rotation);
    }
    c = ai_Chars;
    do {
      if (c->scene != 0) {
        if (d3t_SceneIndex(c->scene->scene) == 0 && c->scene->group == -1) {
          if (c->scene->obj->info == 0 ||
              (c->scene->lowPolyBody != 0 && c->scene->lowPolyBody->info == 0))
            ch_InflateModel(c->scene);
          ch_SetVisible(c->scene, 1);
          gm_SelectModelVariant(c);
        }
      }
      c++;
    } while ((intptr_t)&c->scene <
             (intptr_t)&ai_Chars[INIT_CHARACTER_COUNT].scene);
    if (phase == 1)
      init_TextureSet = 1;
    else if (phase == 0)
      init_TextureSet = 0;
    else if (phase == 2)
      init_TextureSet = 2;
    else if (phase == 3)
      init_TextureSet = 3;
    d3_ForEachObject2(d3_DefaultScene, 0, 0xe0, init_PlantTextureSetHook);
    d3_ForEachObject2(d3_DefaultScene, 0, 0xc0,
                      (void (*)(D3OBJECT *))init_TextureSetHook);
#ifdef REGUILD_TARGET_tl
    init_NoRoomNoOp(); /* the town's light (tl:0x501b55) */
#endif
    if (d3_DefaultScene != 0) {
      events = d3_DefaultScene->events;

      if (events != 0 && events[4].fn != 0)
        events[4].fn(d3_DefaultScene, 4, events[4].name, 0);
    }
    init_SetSeasonTextures();
    init_SetDetailLevel(d3_Terrain, 0);
    d3_FogByDistance = 1;
    evt_NoGroup = 0;
    d3o_FogScale = 1.0f - (float)(ai_GfxFog.word & 0xff) * 0.01f;
    sv_UpdateSkyPhase(&ai_Time_rec);
    if (d3if_TexturesEvicted != 0) {
      d3if_Prerender(0);
      return;
    }
    d3if_Prerender(1);
  }
}
/* 0x513970, splits the comma separated list s into at most n numbers (atoi of each part) in out; returns the count */

int init_ParseNumberList(char *s, int *out, int n) {
  int done, cnt;
  char *c;
  char buf[0x100];

  cnt = 0;
  done = 0;
  c = strchr(s, ',');
  if (0 < n) {
    do {
      memset(buf, 0, sizeof(buf));
      strncpy(buf, s, c - s);
      out[cnt] = atoi(buf);
      cnt++;
      if (done)
        return cnt;
      s = c + 1;
      c = strchr(s, ',');
      if (c == 0) {
        c = strchr(s, 0);
        done = 1;
      }
    } while (cnt < n);
  }
  return cnt;
}
/* 0x513a20, reads the city file "<gfx dir><cities dir>/<name>.ini" (sections "A - ALLGEMEIN", "A - EINWOHNER", "A - PRUNK", "B - WETTER", "C - PRIVILEGIEN", "E - UMLAND", "F - GESETZE", "KONTOR") into the town slot `slot` of the table 0x7e3f40 (0x2f4 bytes each): the name "Stadtname" (+0), the map position "KartenPosition" (+0x40, two numbers), the faith "Glaube" (+0x49), the history "HistorieStart" / "HistorieEnde" (+0x4c / +0x50), the currency "Waehrung" (+0x54, an object name 3 characters in), "Land" (+0x60) and "Sprache" (+0x61), the map offset "KartenOffset" (+0x2ec), "MaxPlayer" (+0x48), the ten "Einwohner_%i" / "Prunk_%i" pairs (+0x64 / +0xb4), the weather chances (+0x108 / +0x118 four numbers, +0x128 the freezing chance), the eleven privileges (+0x12c), the eight "Umland%i" entries (+0x145: type, number, up to eight object ids), the six law lists of 12 numbers (+0x1dc .. +0x290), and the "Import" / "Export" lists of up to 16 goods (+0x2ac / +0x2cc); slot 0 additionally clears the whole table first and loads the neighbour cities "NachbarStadt" (up to 8, recursive with the slot numbers 1 ..). Returns 1. */

int init_LoadCityINI(char *city, int slot) {
  char val[0x100];
  char ini[0x104];
  int nums[64];
  char buf[0x200]; /* the neighbour names (0x40 bytes each), then the keys */
  GMPLAYERSLOT *s;
  char *p;
  int i;

  if (slot == 0)
    memset(ai_PlayerSlotsArr, 0, sizeof ai_PlayerSlotsArr);
  s = &ai_PlayerSlotsArr[slot];
  sprintf(ini, "%s%s/%s.ini", main_GfxPath, main_CitiesDir, city);
  GetPrivateProfileStringA("A - ALLGEMEIN", "Stadtname", "Unknown", val, sizeof(val),
                           ini);
  strcpy(s->name, val);
  GetPrivateProfileStringA("A - ALLGEMEIN", "KartenPosition", "0,0", val, sizeof(val),
                           ini);
  init_ParseNumberList(val, &s->mapX, 2);
  GetPrivateProfileStringA("A - ALLGEMEIN", "Glaube", "0", val, sizeof(val), ini);
  s->faith = atoi(val);
  GetPrivateProfileStringA("A - ALLGEMEIN", "HistorieStart", "1400", val, sizeof(val),
                           ini);
  s->historyStart = atoi(val);
  GetPrivateProfileStringA("A - ALLGEMEIN", "HistorieEnde", "1400", val, sizeof(val),
                           ini);
  s->historyEnd = atoi(val);
  GetPrivateProfileStringA("A - ALLGEMEIN", "Waehrung", "ob_GOLDGULDEN", val,
                           sizeof(val), ini);
  s->moneyGood = gm_FindObjectProto(val + 3);
  GetPrivateProfileStringA("A - ALLGEMEIN", "Land", "0", val, sizeof(val), ini);
  s->land = atoi(val);
  GetPrivateProfileStringA("A - ALLGEMEIN", "Sprache", "0", val, sizeof(val), ini);
  s->language = atoi(val);
  GetPrivateProfileStringA("A - ALLGEMEIN", "KartenOffset", "0, 0", val, sizeof(val),
                           ini);
  init_ParseNumberList(val, &s->townX, 2);
  if (slot == 0) {
    int n;

    n = 0;
    GetPrivateProfileStringA("A - ALLGEMEIN", "NachbarStadt", "", val, sizeof(val),
                             ini);
    for (p = strtok(val, ","); p != 0 && n < 8; n++) {
      while (*p == ' ')
        p++;
      strcpy(buf + n * 0x40, p);
      p = strtok(0, ",");
    }
    for (i = 0; i < n; i++)
      init_LoadCityINI(buf + i * 0x40, i + 1);
  }
  GetPrivateProfileStringA("A - ALLGEMEIN", "MaxPlayer", "4", val, sizeof(val), ini);
  s->maxPlayers = atoi(val);
  for (i = 0; i < 10; i++) {
    sprintf(buf, "Einwohner_%i", i);
    GetPrivateProfileStringA("A - EINWOHNER", buf, "1400,0", val, sizeof(val), ini);
    init_ParseNumberList(val, nums, 2);
    s->inhabitants[i].year = nums[0];
    s->inhabitants[i].value = nums[1];
  }
  for (i = 0; i < 10; i++) {
    sprintf(buf, "Prunk_%i", i);
    GetPrivateProfileStringA("A - PRUNK", buf, "1400,0", val, sizeof(val), ini);
    init_ParseNumberList(val, nums, 2);
    s->splendour[i].year = nums[0];
    s->splendour[i].value = nums[1];
  }
  GetPrivateProfileStringA("B - WETTER", "Regenwahrscheinlichkeit", "0,0,0,0",
                           val, sizeof(val), ini);
  init_ParseNumberList(val, s->rainChance, 4);
  GetPrivateProfileStringA("B - WETTER", "Schneewahrscheinlichkeit", "0,0,0,0",
                           val, sizeof(val), ini);
  init_ParseNumberList(val, s->snowChance, 4);
  GetPrivateProfileStringA("B - WETTER", "Zufrierenwahrscheinlichkeit", "0",
                           val, sizeof(val), ini);
  s->freezeChance = atoi(val);
  GetPrivateProfileStringA("C - PRIVILEGIEN", "Privilegien",
                           "0,0,0,0,0,0,0,0,0,0,0", val, sizeof(val), ini);
  init_ParseNumberList(val, nums, 11);
  for (i = 0; i < 11; i++)
    s->privileges[i] = nums[i];
  {
    int k;

    for (k = 0; k < 8; k++) {
      i = 0;
      sprintf(buf, "Umland%i", k);
      GetPrivateProfileStringA("E - UMLAND", buf, "", val, sizeof(val), ini);
      p = strtok(val, ",");
      for (; p != 0 && i < 10; i++) {
        while (*p == ' ')
          p++;
        if (i == 0)
          s->umland[k].kind = gm_FindBuildingKind(p + 3);
        else if (i == 1)
          s->umland[k].count = atoi(p);
        else
          s->umland[k].objects[i - 2] = gm_FindObjectProto(p + 3);
        p = strtok(0, ",");
      }
    }
  }
  GetPrivateProfileStringA("F - GESETZE", "Verfassungsgesetze", "0,0,0,0", val,
                           sizeof(val), ini);
  init_ParseNumberList(val, s->constitutionLaws, 12);
  GetPrivateProfileStringA("F - GESETZE", "Finanzgesetze", "0,0,0,0", val,
                           sizeof(val), ini);
  init_ParseNumberList(val, s->financeLaws, 12);
  GetPrivateProfileStringA("F - GESETZE", "Strafgesetze", "0,0,0,0", val, sizeof(val),
                           ini);
  init_ParseNumberList(val, s->penalLaws, 12);
  GetPrivateProfileStringA("F - GESETZE", "Gildengesetze", "0,0,0,0", val,
                           sizeof(val), ini);
  init_ParseNumberList(val, s->guildLaws, 12);
  GetPrivateProfileStringA("F - GESETZE", "Kirchengesetze", "0,0,0,0", val,
                           sizeof(val), ini);
  init_ParseNumberList(val, s->churchLaws, 12);
  GetPrivateProfileStringA("F - GESETZE", "DiebeRaeubergesetze", "0,0,0,0", val,
                           sizeof(val), ini);
  init_ParseNumberList(val, s->thiefLaws, 12);
  {
    char sep[] = ",";

    i = 0;
    GetPrivateProfileStringA("KONTOR", "Import", "", val, sizeof(val), ini);
    p = strtok(val, sep);
    for (; p != 0 && i < 16; i++) {
      while (isspace(*p))
        p++;
      s->import[i] = gm_FindObjectProto(p + 3);
      p = strtok(0, sep);
    }
  }
  {
    char sep[] = ",";

    i = 0;
    GetPrivateProfileStringA("KONTOR", "Export", "", val, sizeof(val), ini);
    p = strtok(val, sep);
    for (; p != 0 && i < 16; i++) {
      while (isspace(*p))
        p++;
      s->export[i] = gm_FindObjectProto(p + 3);
      p = strtok(0, sep);
    }
  }
  return 1;
}
