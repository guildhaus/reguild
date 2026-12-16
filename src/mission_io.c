/* mission_io: the functions 0x004b62e0..0x004b6480 of the original, split from mission
   unit 0x004b62e0..0x004b6480, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mission.h"
#include "mission_io.h"
#include "di_input.h"
#include "net.h"
#include "d2_types.h" /* D2OBJ, d2_Objs' record */
#include "ahm.h"
#include "anm.h"
#include "cm.h"
#include "f3gm.h"
#include "f3snd.h"
#include "io_text.h"
#include "txt_views.h"
#include "ls.h"
#include "main.h"
#include "sblib.h"
#include "sv.h"
#include "gv.h"

/* dcp unit split: the declarations of mission before the moved functions */
typedef struct G13RADIO { /* 0x8c bytes, d2.h's D2RADIO */
  int unk00;
  int n;          /* 0x04 */
  int sel;        /* 0x08, -1 = none */
  int objs[0x20]; /* 0x0c */
} G13RADIO;
extern G13RADIO d2_arRadios[8]; /* 0xfa5aa0 */
void d2_CreateScrollButtons(int x, int y, int win, int obj,
                            int pic);       /* 0x472270 */
int ai_TimedCondition(G13MIS *m, int ok, int min); /* 0x4b5160 */
int gm_BuildingTypeOfJob(int k); /* 0x503fa0, defined elsewhere */
typedef struct G13STAT { /* 0x0c bytes, filled by 0x4b51f0 */
  int same; /* 0x00, the holders that match (the fillers' local same) */
  int n;    /* 0x04 */
  float v;  /* 0x08 */
} G13STAT;
void ai_CharBuildingShare(AICHAR *c, int k, G13STAT *s); /* 0x4b51f0 */
void ai_PlayerShare(int k, G13STAT *s); /* 0x4b5270 */
struct VFSFILE;
struct ORDSTATS;
void ai_MissionInfoDialog(int type, int id);
void main_PlayOutro(void); /* 0x53cb40, defined elsewhere */

/* dcp unit split: the definitions of mission the functions of mission_io use */
int ai_TimedCondition(G13MIS *m, int ok, int min);
void ai_CharBuildingShare(AICHAR *c, int k, G13STAT *s);
void ai_PlayerShare(int k, G13STAT *s);
void ai_MissionInfoDialog(int type, int id);

/* 0x4b62e0, saves the mission kind and the running missions to f */
int ai_SaveMissions(void *f) {
  int i;

  if (f == 0)
    return 0;
  if (vfs_fwrite(&ai_MissionMode, 1, 1, f) == -1)
    return 0;
  for (i = 0; i < 0x80; i++) {
    if (vfs_fwrite(&ai_Missions[i].type, sizeof(ai_Missions[i].type), 1, f) == -1)
      return 0;
    if (vfs_fwrite(&ai_Missions[i].owner, sizeof(ai_Missions[i].owner), 1, f) == -1)
      return 0;
    if (vfs_fwrite(&ai_Missions[i].time, sizeof(ai_Missions[i].time), 1, f) == -1)
      return 0;
    if (vfs_fwrite(&ai_Missions[i].v18, sizeof(ai_Missions[i].v18), 1, f) == -1)
      return 0;
    if (vfs_fwrite(&ai_Missions[i].progress, sizeof(ai_Missions[i].progress), 1, f) == -1)
      return 0;
    if (vfs_fwrite(&ai_Missions[i].fulfilled, 1, 1, f) == -1)
      return 0;
  }
  return 1;
}

/* 0x4b63b0, loads the mission kind and the running missions from f (cf. 0x4b62e0) */
int ai_LoadMissions(void *f) {
  int i;

  if (f == 0)
    return 0;
  if (!ls_Read(&ai_MissionMode, 1, 1, f))
    return 0;
  for (i = 0; i < 0x80; i++) {
    if (!ls_Read(&ai_Missions[i].type, sizeof(ai_Missions[i].type), 1, f))
      return 0;
    if (!ls_Read(&ai_Missions[i].owner, sizeof(ai_Missions[i].owner), 1, f))
      return 0;
    if (!ls_Read(&ai_Missions[i].time, sizeof(ai_Missions[i].time), 1, f))
      return 0;
    if (!ls_Read(&ai_Missions[i].v18, sizeof(ai_Missions[i].v18), 1, f))
      return 0;
    if (!ls_Read(&ai_Missions[i].progress, sizeof(ai_Missions[i].progress), 1, f))
      return 0;
    if (!ls_Read(&ai_Missions[i].fulfilled, 1, 1, f))
      return 0;
  }
  return 1;
}
