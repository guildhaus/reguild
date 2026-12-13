/* tutchap: the functions 0x00578440..0x0057bf00 of the original, split from sv_t
   unit 0x00578440..0x0057bf00, named by guess; boundaries in decl/text.dcl */
struct AHMSTEP;
struct D3SKY;
#include "d2_types.h"
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sv_t.h"
#include "tutchap.h"
#include "txt.h"
#include "di_input.h"
#include "evt.h"
#include "data_views.h"
#include "ai.h"
#define GAPDATA __declspec(align(1)) unsigned char

/* full rebuild: the symbols whose original addresses the code above spells literally */
extern GAPDATA full_data_5f1890[];
extern GAPDATA full_data_624204[];
extern GAPDATA full_data_602568[];

#include "f3init_types.h"
extern GAPDATA full_data_6024f8[];

extern float d3s_QuadUVArr[6];
extern GAPDATA full_data_5fea38[];

extern GAPDATA full_data_5f36e0[];

extern GAPDATA full_data_62a450[];
extern GAPDATA full_data_62a464[];

extern GAPDATA full_data_60c7b8[];
extern GAPDATA full_data_623594[];

extern GAPDATA full_data_62a634[];


void ai_TutorialHideText2();
void ai_TutorialProgressSlider();
int ai_TutorialShowRunText();
int ai_TutorialIntroAnswered();
int ai_TutorialStepForm();
int ai_TutorialStepClicked();
void ai_TutorialShowText2();
void sv_CameraFollow();
void ai_TutorialShowText();
void ai_TutorialHideText();
struct SBSAMPLE;

extern TUTSTATE *const ai_Tutorial;
extern const int ai_TutorialConst5;
typedef struct SHOTENTRY { /* 0x10 bytes */
  int obj;                 /* +0x0, -1 when empty */
  float dist;              /* +0x4 */
  int a;                   /* +0x8 */
  union {
    int b;    /* +0xc */
    float bf; /* +0xc, read as a float by ai_CannonShotResults (<= 25.0) */
  };
} SHOTENTRY;

typedef struct
    SHOTRESULT { /* 0x38 bytes, three of them in ai_ShotTable: the cannon scene's shot results */
  int id;         /* +0x0, the record index, -1 when empty */
  int unk4;       /* +0x4 */
  SHOTENTRY e[3]; /* +0x8 */
} SHOTRESULT;
extern int ai_TutorialChapterOn[5];
extern TUTRUN *(*ai_TutorialChapterInit[5])(void);
extern char *ai_TutorialStateNames[13];
extern char *ai_TutorialBezierNames[5];
extern struct SBBANK *ai_TutorialBanks[6];
extern TUTRUN *ai_TutorialRuns;
extern int ai_TutorialOn;
extern int ai_TutorialRunning;
extern SHOTRESULT ai_ShotTable [3];

#include "ls.h"
#include "f3init.h"
#include "ahm.h"
#include "ai.h"
#include "am.h"
#include "amt.h"
#include "anm.h"
#include "bmp.h"
#include "f3gm.h"
#include "f3snd.h"
#include "gv.h"
#include "he.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "sblib.h"
#include "tb.h"
#include "tr.h"
#include "mission.h"
#include "lc.h"
#include "vfs.h"
#include "ch.h"
#include "cm.h"
#include "d3_engine.h"
#include "d3_interface.h"
#include "d3_sky.h"
#include "d3_tools.h"
#include "d3_vec.h"
#include "d3s.h"
#include "d3_pose.h"
#include "dd_vesa.h"
#include "menu.h"
#include "d2.h"
#include "sv.h"
#include "sv_quickjump.h" /* SVQUICKJUMP: sv_QuickJump.panelFlag */
#include "gfx.h"
#include "rt.h"   /* d2_OpenForm, d2_SetForm, d2_CloseView ..: the tutorial's form calls */
#include "evtc.h" /* d3_Time: the tutorial markers' time stamps */
#include "d3_io_t.h" /* d3_Time (the text-scene reader's clock) */
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

/* dcp unit split: the declarations of sv_t before the moved functions */
void ai_TutorialStop();

/* dcp unit split: the definitions of sv_t the functions of tutchap use */
int ai_QueryChapter3Step2(TUTEVENT *p);

/* 0x578440, frees the tutorial record chain (82 B, recursive): nothing for a null record; else its next record,
   then its step table (steps) and marker table (marks) (mem_Free, both cleared) and then the record itself */

void ai_TutorialFreeRuns(TUTRUN *rec) {
  if (!rec)
    return;
  if (rec->next)
    ai_TutorialFreeRuns(rec->next);
  if (rec->steps) {
    mem_Free(rec->steps);
    rec->steps = 0;
  }
  if (rec->marks) {
    mem_Free(rec->marks);
    rec->marks = 0;
  }
  mem_Free(rec);
}
/* 0x5784a0, allocates the run record of the tutorial's main intro ("FTInitMainIntro"): 0 when that fails (the
   chain freed: nothing); else the zeroed record as the run 0 'INTR' of the mode 4 with the text 0x3f24 and the
   voice "TUTORIAL_MAIN_INTRO", no text windows, the tail of 0x8e ms and the goal state 0xb; its voice bank
   "TUTORIAL_INTRO_OUTRO.sbf" is loaded into ai_TutorialBanks[0]; the record */

TUTRUN *ai_TutorialInitMainIntro(void) {
  TUTRUN *rec;

  rec = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitMainIntro");
  if (!rec) {
    ai_TutorialFreeRuns(0);
    return 0;
  }
  AI_ZERO_AT(rec, sizeof(TUTRUN));
  rec->id = 0;
  rec->tag = 'INTR';
  rec->mode = 4;
  rec->mainText = TXT_TUTORIAL_MAIN_INTRO;
  rec->mainVoice = "TUTORIAL_MAIN_INTRO";
  rec->text1 = 0;
  rec->text1Voice = 0;
  rec->text2 = 0;
  rec->text2Voice = 0;
  rec->text1Time = -1;
  rec->tail2Time = 0x8e;
  rec->hook = 0;
  rec->stepHook = 0;
  rec->goal = 0;
  rec->tailTime = 0;
  rec->goalState = 0xb;
  rec->allowMask = 0;
  rec->allowMask2 = 0;
  rec->next = 0;
  ai_TutorialBanks[0] = snd_LoadVoiceBank("TUTORIAL_INTRO_OUTRO.sbf", 0);
  return rec;
}
/* 0x578570, builds the run chain of the tutorial's chapter 1 (ai_TutorialChapterInit[0]): eleven run records
   (the intro 'ntr1', the steps 'c1sA' .. 'c1sJ', the outro 'utr1'), each allocated under its "FTInitChapter1*"
   tag, zeroed and filled with its texts / voices ("CHAPTER_1_*"), times, callbacks, goal and allow masks, and
   linked through next; the voice bank "TUTORIAL_CHAPTER_1.sbf" is loaded into ai_TutorialBanks[1]. The first
   record, or 0 after a failed allocation (the records built so far freed) */

TUTRUN *ai_TutorialInitChapter1(void) {
  TUTRUN *head;
  TUTRUN *r;

  head = 0;
  r = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Intro");
  if (!r)
    goto fail;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'ntr1';
  r->mode = 0;
  r->mainText = TXT_CHAPTER_1_INTRO;
  r->mainVoice = "CHAPTER_1_INTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0;
  r->allowMask2 = 0;
  r->next = 0;
  head = r;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step1");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sA';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_1_A_MAIN;
  r->mainVoice = "CHAPTER_1_A_MAIN";
  r->text1 = TXT_CHAPTER_1_A_REMIND;
  r->text1Voice = "CHAPTER_1_A_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_1_A_DONE;
  r->voice = "CHAPTER_1_A_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x163;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0x16;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step3");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sC';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_1_C_MAIN;
  r->mainVoice = "CHAPTER_1_C_MAIN";
  r->text1 = TXT_CHAPTER_1_C_REMIND;
  r->text1Voice = "CHAPTER_1_C_REMIND";
  r->text2 = TXT_CHAPTER_1_C_AUX;
  r->text2Voice = "Chapter_1_C_Aux";
  r->statusText = TXT_CHAPTER_1_C_DONE;
  r->voice = "CHAPTER_1_C_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 6;
  r->tailTime = 0x2148;
  r->goalState = 9;
  r->allowMask = 1;
  r->allowMask2 = 0;
  r->text2Goal = 7;
  r->stepCount = 0;
  r->stepShown = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step4");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sD';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_1_D_MAIN;
  r->mainVoice = "CHAPTER_1_D_MAIN";
  r->text1 = TXT_CHAPTER_1_D_REMIND;
  r->text1Voice = "CHAPTER_1_D_REMIND";
  r->text2 = TXT_CHAPTER_1_D_AUX;
  r->text2Voice = "Chapter_1_D_Aux";
  r->statusText = TXT_CHAPTER_1_D_DONE;
  r->voice = "CHAPTER_1_D_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 8;
  r->tailTime = 0x2148;
  r->goalState = 9;
  r->allowMask = 3;
  r->allowMask2 = 0;
  r->text2Goal = 9;
  r->stepCount = 0;
  r->stepShown = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step5");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sE';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_1_E_MAIN;
  r->mainVoice = "CHAPTER_1_E_MAIN";
  r->text1 = TXT_CHAPTER_1_E_REMIND;
  r->text1Voice = "CHAPTER_1_E_REMIND";
  r->text2 = TXT_CHAPTER_1_E_AUX;
  r->text2Voice = "Chapter_1_E_Aux";
  r->statusText = TXT_CHAPTER_1_E_DONE;
  r->voice = "CHAPTER_1_E_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = ai_StepChapter1Step5;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 9;
  r->allowMask = 7;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step6");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sF';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_1_F_MAIN;
  r->mainVoice = "CHAPTER_1_F_MAIN";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = 0x429;
  r->tail2Time = 0x47;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 3;
  r->tailTime = 0x47;
  r->goalState = 0xb;
  r->allowMask = 7;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step7");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sG';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_1_G_MAIN;
  r->mainVoice = "CHAPTER_1_G_MAIN";
  r->text1 = TXT_CHAPTER_1_G_REMIND;
  r->text1Voice = "CHAPTER_1_G_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_1_G_DONE;
  r->voice = "CHAPTER_1_G_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0xc;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x17;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step8");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sH';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_1_H_MAIN;
  r->mainVoice = "CHAPTER_1_H_MAIN";
  r->text1 = TXT_CHAPTER_1_H_REMIND;
  r->text1Voice = "CHAPTER_1_H_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_1_H_DONE;
  r->voice = "CHAPTER_1_H_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0x13;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x817;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step9");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sI';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_1_I_MAIN;
  r->mainVoice = "CHAPTER_1_I_MAIN";
  r->text1 = TXT_CHAPTER_1_I_REMIND;
  r->text1Voice = "CHAPTER_1_I_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_1_I_DONE;
  r->voice = "CHAPTER_1_I_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0x14;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x1817;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Step10");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c1sJ';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_1_J_MAIN;
  r->mainVoice = "CHAPTER_1_J_MAIN";
  r->text1 = TXT_CHAPTER_1_J_REMIND;
  r->text1Voice = "CHAPTER_1_J_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_1_J_DONE;
  r->voice = "CHAPTER_1_J_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x163;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = ai_StepChapter1Step10;
  r->goal = 0xd;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x1837;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter1Outro");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'utr1';
  r->mode = 3;
  r->mainText = TXT_CHAPTER_1_OUTRO;
  r->mainVoice = "CHAPTER_1_OUTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x163;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x1837;
  r->allowMask2 = 0;
  r->next = 0;
  ai_TutorialBanks[1] = snd_LoadVoiceBank("TUTORIAL_CHAPTER_1.sbf", 0);
  return head;
fail:
  ai_TutorialFreeRuns(head);
  return 0;
}
/* 0x578e40, builds the run chain of the tutorial's chapter 2 (ai_TutorialChapterInit[1]): nine run records (the
   intro 'ntr2', the steps 'c2sA' .. 'c2sG' with their hooks and step callbacks, the outro 'utr2'), each
   allocated under its "FTInitChapter2*" tag, zeroed and filled with its texts / voices ("CHAPTER_2_*"), times,
   callbacks, goal and allow masks, and linked through next; the voice bank "TUTORIAL_CHAPTER_2.sbf" is loaded
   into ai_TutorialBanks[2]. The first record, or 0 after a failed allocation (the records built so far freed) */

TUTRUN *ai_TutorialInitChapter2(void) {
  TUTRUN *head;
  TUTRUN *r;

  head = 0;
  r = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Intro");
  if (!r)
    goto fail;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'ntr2';
  r->mode = 0;
  r->mainText = TXT_CHAPTER_2_INTRO;
  r->mainVoice = "CHAPTER_2_INTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x1837;
  r->allowMask2 = 0;
  r->next = 0;
  head = r;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Step1");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'c2sA';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_2_A_MAIN;
  r->mainVoice = "CHAPTER_2_A_MAIN";
  r->text1 = TXT_CHAPTER_2_A_REMIND;
  r->text1Voice = "CHAPTER_2_A_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_2_A_DONE;
  r->voice = "CHAPTER_2_A_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_TutorialQueryDefault;
  r->hook = 0;
  r->stepHook = ai_StepChapter2Step1;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x1837;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Step2");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'c2sB';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_2_B_MAIN;
  r->mainVoice = "CHAPTER_2_B_MAIN";
  r->text1 = TXT_CHAPTER_2_B_REMIND;
  r->text1Voice = "CHAPTER_2_B_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_2_B_DONE;
  r->voice = "CHAPTER_2_B_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0xd5;
  r->query = ai_QueryBuilding0f;
  r->hook = ai_HookChapter2Step2;
  r->stepHook = ai_StepChapter2Step2;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xb;
  r->allowMask = 0x5837;
  r->allowMask2 = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Step3");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'c2sC';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_2_C_MAIN;
  r->mainVoice = "CHAPTER_2_C_MAIN";
  r->text1 = TXT_CHAPTER_2_C_REMIND;
  r->text1Voice = "CHAPTER_2_C_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_2_C_DONE;
  r->voice = "CHAPTER_2_C_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_QueryChapter2Step3;
  r->hook = 0;
  r->stepHook = ai_StepChapter2Step3;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x5837;
  r->allowMask2 = 0xe00;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Step4");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'c2sD';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_2_C1_MAIN;
  r->mainVoice = "CHAPTER_2_C1_MAIN";
  r->text1 = TXT_CHAPTER_2_C1_REMIND;
  r->text1Voice = "CHAPTER_2_C1_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_2_C1_DONE;
  r->voice = "CHAPTER_2_C1_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->hook = 0;
  r->query = ai_QueryChapter2Step4;
  r->stepHook = ai_StepChapter2Step4;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e00;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Step5");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'c2sE';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_2_D_MAIN;
  r->mainVoice = "CHAPTER_2_D_MAIN";
  r->text1 = TXT_CHAPTER_2_D_REMIND;
  r->text1Voice = "CHAPTER_2_D_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_2_D_DONE;
  r->voice = "CHAPTER_2_D_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_QueryChapter2Step5;
  r->hook = ai_HookChapter2Step5;
  r->stepHook = ai_StepChapter2Step5;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e00;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Step6");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'c2sF';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_2_E_MAIN;
  r->mainVoice = "CHAPTER_2_E_MAIN";
  r->text1 = TXT_CHAPTER_2_E_REMIND;
  r->text1Voice = "CHAPTER_2_E_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_2_E_DONE;
  r->voice = "CHAPTER_2_E_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_QueryChapter2Step6;
  r->hook = ai_HookChapter2Step5;
  r->stepHook = ai_StepChapter2Step6;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e00;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Step7");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'c2sG';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_2_F_MAIN;
  r->mainVoice = "CHAPTER_2_F_MAIN";
  r->text1 = TXT_CHAPTER_2_F_REMIND;
  r->text1Voice = "CHAPTER_2_F_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_QueryChapter2Step7;
  r->hook = 0;
  r->stepHook = ai_StepChapter2Step7;
  r->goal = 1;
  r->tailTime = 0x429;
  r->goalState = 0xa;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e00;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Outro");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 2;
  r->tag = 'utr2';
  r->mode = 3;
  r->mainText = TXT_CHAPTER_2_OUTRO;
  r->mainVoice = "CHAPTER_2_OUTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x163;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e00;
  r->next = 0;
  ai_TutorialBanks[2] = snd_LoadVoiceBank("TUTORIAL_CHAPTER_2.sbf", 0);
  return head;
fail:
  ai_TutorialFreeRuns(head);
  return 0;
}

/* 0x579570, builds the run chain of the tutorial's chapter 3 (ai_TutorialChapterInit[2]): ten run records (the
   intro 'ntr3', the steps 'c3s1' .. 'c3sA', the outro 'utr3'), each allocated under its "FTInitChapter3*" tag
   (the intro under the copy-pasted "FTInitChapter2Intro"), zeroed and filled with its texts / voices
   ("CHAPTER_3_*"), times, callbacks, goal and allow masks, and linked through next. The steps 1, 2, 4 and 6 get
   a step table ("FTInitScriptChapter3Step*"), the steps 2, 6, 8 and 10 the position marker's path
   ("FTInitAnimChapter3Step*"), whose points depend on the screen width (800, 1024, else). The voice bank
   "TUTORIAL_CHAPTER_3.sbf" is loaded into ai_TutorialBanks[3]. The first record, or 0 after a failed allocation
   (the records built so far freed) */

/* ours, code-neutral (round 17): 41 unused declarations in the TL build only. VC6 breaks some register ties by the
   number of symbols declared before a function (mod 64); the TL's ai_TutorialInitChapter3 (tl:0x567b90) matches at
   41, 43, 51 or 59 more than this text declares (notes/tl-layout-deferred.md: from +0x88b the float constants of
   the step records, 0x420c0000 in edi). The TL's original had other declarations here that we do not know; the 23
   after the function bring the count of everything behind it back to the current one (41 + 23 = 64). */
#ifdef DCP_TARGET_tl
extern int tut3pad_a0, tut3pad_a1, tut3pad_a2, tut3pad_a3, tut3pad_a4, tut3pad_a5, tut3pad_a6, tut3pad_a7, tut3pad_a8, tut3pad_a9, tut3pad_a10, tut3pad_a11, tut3pad_a12, tut3pad_a13, tut3pad_a14, tut3pad_a15, tut3pad_a16, tut3pad_a17, tut3pad_a18, tut3pad_a19, tut3pad_a20, tut3pad_a21, tut3pad_a22, tut3pad_a23, tut3pad_a24, tut3pad_a25, tut3pad_a26, tut3pad_a27, tut3pad_a28, tut3pad_a29, tut3pad_a30, tut3pad_a31, tut3pad_a32, tut3pad_a33, tut3pad_a34, tut3pad_a35, tut3pad_a36, tut3pad_a37, tut3pad_a38, tut3pad_a39, tut3pad_a40;
#endif
TUTRUN *ai_TutorialInitChapter3(void) {
  TUTRUN *head;
  TUTRUN *r;

  head = 0;
  r = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter2Intro");
  if (!r)
    goto fail;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'ntr3';
  r->mode = 0;
  r->mainText = TXT_CHAPTER_3_INTRO;
  r->mainVoice = "CHAPTER_3_INTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x8e;
  r->hook = ai_HookChapter3Intro;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e00;
  r->next = 0;
  head = r;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Step1");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'c3s1';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_3_A_MAIN;
  r->mainVoice = "CHAPTER_3_A_MAIN";
  r->text1 = TXT_CHAPTER_3_A_REMIND;
  r->text1Voice = "CHAPTER_3_A_REMIND";
  r->statusText = TXT_CHAPTER_3_A_DONE;
  r->voice = "CHAPTER_3_A_DONE";
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = 0x429;
  r->tail2Time = 0xd5;
  r->query = ai_QueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0x1d;
  r->tailTime = 0x58c;
  r->goalState = 0xb;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e10;
  r->text2Goal = 0;
  r->stepCount = 3;
  r->stepShown = 0;
  r->steps =
      (TUTSTEP *)mem_Alloc(3 * sizeof(TUTSTEP), "FTInitScriptChapter3Step1");
  if (!r->steps)
    goto fail;
  r->steps[0].delay = 0x2c6;
  r->steps[0].kind = 1;
  r->steps[0].text = TXT_CHAPTER_3_A_STEP_RIGHT;
  r->steps[0].voice = "CHAPTER_3_A_STEP_RIGHT";
  r->steps[1].delay = 0x2c6;
  r->steps[1].kind = 0;
  r->steps[1].text = TXT_CHAPTER_3_A_STEP_LEFT;
  r->steps[1].voice = "CHAPTER_3_A_STEP_LEFT";
  r->steps[2].delay = 0x2c6;
  r->steps[2].kind = 2;
  r->steps[2].text = TXT_CHAPTER_3_A_STEP_TOP;
  r->steps[2].voice = "CHAPTER_3_A_STEP_TOP";
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Step2");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'c3s2';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_3_B_MAIN;
  r->mainVoice = "CHAPTER_3_B_MAIN";
  r->text1 = TXT_CHAPTER_3_B_REMIND;
  r->text1Voice = "CHAPTER_3_B_REMIND";
  r->text2 = TXT_CHAPTER_3_B_STEP_AUX;
  r->text2Voice = "Chapter_3_B_Step_Aux";
  r->statusText = TXT_CHAPTER_3_B_DONE;
  r->voice = "CHAPTER_3_B_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0xd5;
  r->hook = ai_HookChapter3Step2;
  r->stepHook = 0;
  r->query = ai_QueryChapter3Step2;
  r->goal = 0x1f;
  r->tailTime = 0x58c;
  r->goalState = 9;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e30;
  r->text2Goal = 0x20;
  r->stepCount = 2;
  r->stepShown = 0;
  r->steps =
      (TUTSTEP *)mem_Alloc(2 * sizeof(TUTSTEP), "FTInitScriptChapter3Step2");
  if (!r->steps)
    goto fail;
  r->steps[0].delay = 0x2c6;
  r->steps[0].kind = 1;
  r->steps[0].text = TXT_CHAPTER_3_B_STEP_RIGHT;
  r->steps[0].voice = "CHAPTER_3_B_STEP_RIGHT";
  r->steps[1].delay = 0x2c6;
  r->steps[1].kind = 0;
  r->steps[1].text = TXT_CHAPTER_3_B_STEP_LEFT;
  r->steps[1].voice = "CHAPTER_3_B_STEP_LEFT";
  r->markCount = 1;
  r->marks =
      (TUTMARK *)mem_Alloc(1 * sizeof(TUTMARK), "FTInitAnimChapter3Step2");
  if (!r->marks)
    goto fail;
  if (d2_ScreenWidth == 0x320) {
    r->marks[0].from[0] = 695.0f;
    r->marks[0].from[1] = 300.0f;
    r->marks[0].ctrl1[0] = 626.0f;
    r->marks[0].ctrl1[1] = 400.0f;
    r->marks[0].ctrl2[0] = 366.0f;
    r->marks[0].ctrl2[1] = 380.0f;
    r->marks[0].to[0] = 376.0f;
    r->marks[0].to[1] = 289.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[0].from[0] = 920.0f;
    r->marks[0].from[1] = 300.0f;
    r->marks[0].ctrl1[0] = 846.0f;
    r->marks[0].ctrl1[1] = 440.0f;
    r->marks[0].ctrl2[0] = 516.0f;
    r->marks[0].ctrl2[1] = 450.0f;
    r->marks[0].to[0] = 480.0f;
    r->marks[0].to[1] = 375.0f;
  } else {
    r->marks[0].from[0] = 1026.0f;
    r->marks[0].from[1] = 320.0f;
    r->marks[0].ctrl1[0] = 986.0f;
    r->marks[0].ctrl1[1] = 440.0f;
    r->marks[0].ctrl2[0] = 656.0f;
    r->marks[0].ctrl2[1] = 600.0f;
    r->marks[0].to[0] = 526.0f;
    r->marks[0].to[1] = 440.0f;
  }
  r->marks[0].wait = 35.0f;
  r->marks[0].travel = 142.0f;
  r->marks[0].rest = 71.0f;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Step4");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'c3s4';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_3_D_MAIN;
  r->mainVoice = "CHAPTER_3_D_MAIN";
  r->text1 = TXT_CHAPTER_3_D_REMIND;
  r->text1Voice = "CHAPTER_3_D_REMIND";
  r->text2 = TXT_CHAPTER_3_D_AUX;
  r->text2Voice = "Chapter_3_D_Aux";
  r->statusText = TXT_CHAPTER_3_D_DONE;
  r->voice = "CHAPTER_3_D_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->query = ai_QueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0x21;
  r->tailTime = 0x58c;
  r->goalState = 0xa;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1e70;
  r->text2Goal = 0x22;
  r->stepCount = 3;
  r->stepShown = ai_StepShownChapter3Step4;
  r->steps =
      (TUTSTEP *)mem_Alloc(3 * sizeof(TUTSTEP), "FTInitScriptChapter3Step4");
  if (!r->steps)
    goto fail;
  r->steps[0].delay = 0x2c6;
  r->steps[0].kind = 1;
  r->steps[0].text = TXT_CHAPTER_3_D_STEP_RIGHT;
  r->steps[0].voice = "CHAPTER_3_D_STEP_RIGHT";
  r->steps[1].delay = 0x2c6;
  r->steps[1].kind = 0;
  r->steps[1].text = TXT_CHAPTER_3_D_STEP_LEFT;
  r->steps[1].voice = "CHAPTER_3_D_STEP_LEFT";
  r->steps[2].delay = 0x2c6;
  r->steps[2].kind = 0;
  r->steps[2].text = TXT_CHAPTER_3_D_STEP_NEXT_LEFT;
  r->steps[2].voice = "CHAPTER_3_D_STEP_NEXT_LEFT";
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Step6");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'c3s6';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_3_E_MAIN;
  r->mainVoice = "CHAPTER_3_E_MAIN";
  r->text1 = TXT_CHAPTER_3_E_REMIND;
  r->text1Voice = "CHAPTER_3_E_REMIND";
  r->text2 = TXT_CHAPTER_3_E_STEP_AUX;
  r->text2Voice = "Chapter_3_E_Step_Aux";
  r->statusText = TXT_CHAPTER_3_E_DONE;
  r->voice = "CHAPTER_3_E_DONE";
  r->text1Time = 0x58c;
  r->tail2Time = 0xd5;
  r->hook = 0;
  r->stepHook = 0;
  r->query = ai_QueryChapter3Step6;
  r->goal = 0x23;
  r->tailTime = 0x58c;
  r->goalState = 9;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1f70;
  r->text2Goal = 0x24;
  r->stepCount = 3;
  r->stepShown = 0;
  r->steps =
      (TUTSTEP *)mem_Alloc(3 * sizeof(TUTSTEP), "FTInitScriptChapter3Step6");
  if (!r->steps)
    goto fail;
  r->steps[0].delay = 0x2c6;
  r->steps[0].kind = 1;
  r->steps[0].text = TXT_CHAPTER_3_E_STEP_RIGHT;
  r->steps[0].voice = "CHAPTER_3_E_STEP_RIGHT";
  r->steps[1].delay = 0x2c6;
  r->steps[1].kind = 0;
  r->steps[1].text = TXT_CHAPTER_3_E_STEP_LEFT;
  r->steps[1].voice = "CHAPTER_3_E_STEP_LEFT";
  r->steps[2].delay = 0x2c6;
  r->steps[2].kind = 0;
  r->steps[2].text = TXT_CHAPTER_3_E_STEP_TOP;
  r->steps[2].voice = "CHAPTER_3_E_STEP_TOP";
  r->markCount = 2;
  r->markPick = ai_MarkerChapter3Step6;
  r->marks =
      (TUTMARK *)mem_Alloc(2 * sizeof(TUTMARK), "FTInitAnimChapter3Step6");
  if (!r->marks)
    goto fail;
  if (d2_ScreenWidth == 0x320) {
    r->marks[0].from[0] = 136.0f;
    r->marks[0].from[1] = 430.0f;
    r->marks[0].ctrl1[0] = 336.0f;
    r->marks[0].ctrl1[1] = 450.0f;
    r->marks[0].ctrl2[0] = 466.0f;
    r->marks[0].ctrl2[1] = 270.0f;
    r->marks[0].to[0] = 465.0f;
    r->marks[0].to[1] = 195.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[0].from[0] = 250.0f;
    r->marks[0].from[1] = 515.0f;
    r->marks[0].ctrl1[0] = 466.0f;
    r->marks[0].ctrl1[1] = 540.0f;
    r->marks[0].ctrl2[0] = 566.0f;
    r->marks[0].ctrl2[1] = 380.0f;
    r->marks[0].to[0] = 575.0f;
    r->marks[0].to[1] = 275.0f;
  } else {
    r->marks[0].from[0] = 306.0f;
    r->marks[0].from[1] = 580.0f;
    r->marks[0].ctrl1[0] = 456.0f;
    r->marks[0].ctrl1[1] = 600.0f;
    r->marks[0].ctrl2[0] = 616.0f;
    r->marks[0].ctrl2[1] = 520.0f;
    r->marks[0].to[0] = 626.0f;
    r->marks[0].to[1] = 350.0f;
  }
  r->marks[0].wait = 35.0f;
  r->marks[0].travel = 142.0f;
  r->marks[0].rest = 71.0f;
  if (d2_ScreenWidth == 0x320) {
    r->marks[1].from[0] = 465.0f;
    r->marks[1].from[1] = 195.0f;
    r->marks[1].ctrl1[0] = 286.0f;
    r->marks[1].ctrl1[1] = 290.0f;
    r->marks[1].ctrl2[0] = 406.0f;
    r->marks[1].ctrl2[1] = 530.0f;
    r->marks[1].to[0] = 115.0f;
    r->marks[1].to[1] = 510.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[1].from[0] = 575.0f;
    r->marks[1].from[1] = 275.0f;
    r->marks[1].ctrl1[0] = 436.0f;
    r->marks[1].ctrl1[1] = 340.0f;
    r->marks[1].ctrl2[0] = 536.0f;
    r->marks[1].ctrl2[1] = 620.0f;
    r->marks[1].to[0] = 226.0f;
    r->marks[1].to[1] = 594.0f;
  } else {
    r->marks[1].from[0] = 626.0f;
    r->marks[1].from[1] = 350.0f;
    r->marks[1].ctrl1[0] = 476.0f;
    r->marks[1].ctrl1[1] = 390.0f;
    r->marks[1].ctrl2[0] = 596.0f;
    r->marks[1].ctrl2[1] = 660.0f;
    r->marks[1].to[0] = 286.0f;
    r->marks[1].to[1] = 650.0f;
  }
  r->marks[1].wait = 35.0f;
  r->marks[1].travel = 142.0f;
  r->marks[1].rest = 71.0f;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Step7");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'c3s7';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_3_F_MAIN;
  r->mainVoice = "CHAPTER_3_F_MAIN";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = 0x58c;
  r->tail2Time = 0x47;
  r->query = ai_QueryDefault;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 3;
  r->tailTime = 0x1aa;
  r->goalState = 0xb;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Step8");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'c3s8';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_3_G_MAIN;
  r->mainVoice = "CHAPTER_3_G_MAIN";
  r->text1 = TXT_CHAPTER_3_G_REMIND;
  r->text1Voice = "CHAPTER_3_G_REMIND";
  r->text2 = TXT_CHAPTER_3_G_STEP_AUX;
  r->text2Voice = "Chapter_3_G_Step_Aux";
  r->statusText = TXT_CHAPTER_3_G_DONE;
  r->voice = "CHAPTER_3_G_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0xd5;
  r->hook = 0;
  r->stepHook = 0;
  r->query = ai_QueryChapter3Step8;
  r->goal = 0x17;
  r->tailTime = 0x58c;
  r->goalState = 9;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1f70;
  r->text2Goal = 0x24;
  r->stepCount = 0;
  r->stepShown = 0;
  r->markCount = 5;
  r->markPick = ai_MarkerChapter3Step8;
  r->marks =
      (TUTMARK *)mem_Alloc(5 * sizeof(TUTMARK), "FTInitAnimChapter3Step8");
  if (!r->marks)
    goto fail;
  if (d2_ScreenWidth == 0x320) {
    r->marks[0].from[0] = 465.0f;
    r->marks[0].from[1] = 195.0f;
    r->marks[0].ctrl1[0] = 536.0f;
    r->marks[0].ctrl1[1] = 440.0f;
    r->marks[0].ctrl2[0] = 356.0f;
    r->marks[0].ctrl2[1] = 420.0f;
    r->marks[0].to[0] = 140.0f;
    r->marks[0].to[1] = 170.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[0].from[0] = 575.0f;
    r->marks[0].from[1] = 275.0f;
    r->marks[0].ctrl1[0] = 486.0f;
    r->marks[0].ctrl1[1] = 390.0f;
    r->marks[0].ctrl2[0] = 496.0f;
    r->marks[0].ctrl2[1] = 560.0f;
    r->marks[0].to[0] = 245.0f;
    r->marks[0].to[1] = 255.0f;
  } else {
    r->marks[0].from[0] = 626.0f;
    r->marks[0].from[1] = 350.0f;
    r->marks[0].ctrl1[0] = 406.0f;
    r->marks[0].ctrl1[1] = 290.0f;
    r->marks[0].ctrl2[0] = 176.0f;
    r->marks[0].ctrl2[1] = 290.0f;
    r->marks[0].to[0] = 126.0f;
    r->marks[0].to[1] = 180.0f;
  }
  r->marks[0].wait = 35.0f;
  r->marks[0].travel = 142.0f;
  r->marks[0].rest = 71.0f;
  if (d2_ScreenWidth == 0x320) {
    r->marks[1].from[0] = 75.0f;
    r->marks[1].from[1] = 170.0f;
    r->marks[1].ctrl1[0] = 206.0f;
    r->marks[1].ctrl1[1] = 300.0f;
    r->marks[1].ctrl2[0] = 426.0f;
    r->marks[1].ctrl2[1] = 260.0f;
    r->marks[1].to[0] = 465.0f;
    r->marks[1].to[1] = 195.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[1].from[0] = 180.0f;
    r->marks[1].from[1] = 255.0f;
    r->marks[1].ctrl1[0] = 226.0f;
    r->marks[1].ctrl1[1] = 390.0f;
    r->marks[1].ctrl2[0] = 566.0f;
    r->marks[1].ctrl2[1] = 380.0f;
    r->marks[1].to[0] = 575.0f;
    r->marks[1].to[1] = 275.0f;
  } else {
    r->marks[1].from[0] = 226.0f;
    r->marks[1].from[1] = 320.0f;
    r->marks[1].ctrl1[0] = 276.0f;
    r->marks[1].ctrl1[1] = 410.0f;
    r->marks[1].ctrl2[0] = 626.0f;
    r->marks[1].ctrl2[1] = 450.0f;
    r->marks[1].to[0] = 626.0f;
    r->marks[1].to[1] = 340.0f;
  }
  r->marks[1].wait = 35.0f;
  r->marks[1].travel = 142.0f;
  r->marks[1].rest = 71.0f;
  if (d2_ScreenWidth == 0x320) {
    r->marks[2].from[0] = 465.0f;
    r->marks[2].from[1] = 195.0f;
    r->marks[2].ctrl1[0] = 286.0f;
    r->marks[2].ctrl1[1] = 290.0f;
    r->marks[2].ctrl2[0] = 406.0f;
    r->marks[2].ctrl2[1] = 530.0f;
    r->marks[2].to[0] = 115.0f;
    r->marks[2].to[1] = 510.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[2].from[0] = 575.0f;
    r->marks[2].from[1] = 275.0f;
    r->marks[2].ctrl1[0] = 436.0f;
    r->marks[2].ctrl1[1] = 340.0f;
    r->marks[2].ctrl2[0] = 536.0f;
    r->marks[2].ctrl2[1] = 620.0f;
    r->marks[2].to[0] = 226.0f;
    r->marks[2].to[1] = 594.0f;
  } else {
    r->marks[2].from[0] = 626.0f;
    r->marks[2].from[1] = 350.0f;
    r->marks[2].ctrl1[0] = 476.0f;
    r->marks[2].ctrl1[1] = 390.0f;
    r->marks[2].ctrl2[0] = 596.0f;
    r->marks[2].ctrl2[1] = 660.0f;
    r->marks[2].to[0] = 286.0f;
    r->marks[2].to[1] = 650.0f;
  }
  r->marks[2].wait = 35.0f;
  r->marks[2].travel = 142.0f;
  r->marks[2].rest = 71.0f;
  if (d2_ScreenWidth == 0x320) {
    r->marks[3].from[0] = 700.0f;
    r->marks[3].from[1] = 310.0f;
    r->marks[3].ctrl1[0] = 700.0f;
    r->marks[3].ctrl1[1] = 310.0f;
    r->marks[3].ctrl2[0] = 700.0f;
    r->marks[3].ctrl2[1] = 310.0f;
    r->marks[3].to[0] = 700.0f;
    r->marks[3].to[1] = 310.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[3].from[0] = 924.0f;
    r->marks[3].from[1] = 310.0f;
    r->marks[3].ctrl1[0] = 924.0f;
    r->marks[3].ctrl1[1] = 310.0f;
    r->marks[3].ctrl2[0] = 924.0f;
    r->marks[3].ctrl2[1] = 310.0f;
    r->marks[3].to[0] = 924.0f;
    r->marks[3].to[1] = 310.0f;
  } else {
    r->marks[3].from[0] = 560.0f;
    r->marks[3].from[1] = 420.0f;
    r->marks[3].ctrl1[0] = 710.0f;
    r->marks[3].ctrl1[1] = 370.0f;
    r->marks[3].ctrl2[0] = 860.0f;
    r->marks[3].ctrl2[1] = 320.0f;
    r->marks[3].to[0] = 1020.0f;
    r->marks[3].to[1] = 310.0f;
  }
  r->marks[3].wait = 0.0f;
  r->marks[3].travel = 7.0f;
  r->marks[3].rest = 21.0f;
  if (d2_ScreenWidth == 0x320) {
    r->marks[4].from[0] = 700.0f;
    r->marks[4].from[1] = 280.0f;
    r->marks[4].ctrl1[0] = 700.0f;
    r->marks[4].ctrl1[1] = 280.0f;
    r->marks[4].ctrl2[0] = 700.0f;
    r->marks[4].ctrl2[1] = 280.0f;
    r->marks[4].to[0] = 700.0f;
    r->marks[4].to[1] = 280.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[4].from[0] = 924.0f;
    r->marks[4].from[1] = 280.0f;
    r->marks[4].ctrl1[0] = 924.0f;
    r->marks[4].ctrl1[1] = 280.0f;
    r->marks[4].ctrl2[0] = 924.0f;
    r->marks[4].ctrl2[1] = 280.0f;
    r->marks[4].to[0] = 924.0f;
    r->marks[4].to[1] = 280.0f;
  } else {
    r->marks[4].from[0] = 560.0f;
    r->marks[4].from[1] = 420.0f;
    r->marks[4].ctrl1[0] = 710.0f;
    r->marks[4].ctrl1[1] = 370.0f;
    r->marks[4].ctrl2[0] = 860.0f;
    r->marks[4].ctrl2[1] = 320.0f;
    r->marks[4].to[0] = 1020.0f;
    r->marks[4].to[1] = 280.0f;
  }
  r->marks[4].wait = 0.0f;
  r->marks[4].travel = 7.0f;
  r->marks[4].rest = 21.0f;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Step9");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'c3s9';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_3_H_MAIN;
  r->mainVoice = "CHAPTER_3_H_MAIN";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->query = ai_TutorialQueryDefault;
  r->text1Time = 0x429;
  r->tail2Time = 0x47;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 3;
  r->tailTime = 0x163;
  r->goalState = 0xb;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Step10");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'c3sA';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_3_I_MAIN;
  r->mainVoice = "CHAPTER_3_I_MAIN";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = TXT_CHAPTER_3_I_STEP_AUX;
  r->text2Voice = "Chapter_3_I_Step_Aux";
  r->statusText = TXT_CHAPTER_3_I_DONE;
  r->voice = "CHAPTER_3_I_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0xd5;
  r->hook = 0;
  r->stepHook = 0;
  r->query = ai_QueryChapter3Step10;
  r->goal = 0x12;
  r->tailTime = 0x58c;
  r->goalState = 9;
  r->allowMask = 0x5c37;
  r->allowMask2 = 0x1e70;
  r->text2Goal = 0x26;
  r->stepCount = 0;
  r->stepShown = 0;
  r->markCount = 1;
  r->marks =
      (TUTMARK *)mem_Alloc(1 * sizeof(TUTMARK), "FTInitAnimChapter3Step8");
  if (!r->marks)
    goto fail;
  if (d2_ScreenWidth == 0x320) {
    r->marks[0].from[0] = 465.0f;
    r->marks[0].from[1] = 195.0f;
    r->marks[0].ctrl1[0] = 456.0f;
    r->marks[0].ctrl1[1] = 300.0f;
    r->marks[0].ctrl2[0] = 216.0f;
    r->marks[0].ctrl2[1] = 280.0f;
    r->marks[0].to[0] = 166.0f;
    r->marks[0].to[1] = 170.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[0].from[0] = 575.0f;
    r->marks[0].from[1] = 275.0f;
    r->marks[0].ctrl1[0] = 566.0f;
    r->marks[0].ctrl1[1] = 370.0f;
    r->marks[0].ctrl2[0] = 346.0f;
    r->marks[0].ctrl2[1] = 410.0f;
    r->marks[0].to[0] = 280.0f;
    r->marks[0].to[1] = 255.0f;
  } else {
    r->marks[0].from[0] = 626.0f;
    r->marks[0].from[1] = 350.0f;
    r->marks[0].ctrl1[0] = 636.0f;
    r->marks[0].ctrl1[1] = 430.0f;
    r->marks[0].ctrl2[0] = 376.0f;
    r->marks[0].ctrl2[1] = 440.0f;
    r->marks[0].to[0] = 336.0f;
    r->marks[0].to[1] = 320.0f;
  }
  r->marks[0].wait = 35.0f;
  r->marks[0].travel = 170.0f;
  r->marks[0].rest = 106.0f;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter3Outro");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'utr3';
  r->mode = 3;
  r->mainText = TXT_CHAPTER_3_OUTRO;
  r->mainVoice = "CHAPTER_3_OUTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x163;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  ai_TutorialBanks[3] = snd_LoadVoiceBank("TUTORIAL_CHAPTER_3.sbf", 0);
  return head;
fail:
  ai_TutorialFreeRuns(head);
  return 0;
}
/* ours: the other 23 of ai_TutorialInitChapter3's 64 padding declarations (above) */
#ifdef DCP_TARGET_tl
extern int tut3pad_b0, tut3pad_b1, tut3pad_b2, tut3pad_b3, tut3pad_b4, tut3pad_b5, tut3pad_b6, tut3pad_b7, tut3pad_b8, tut3pad_b9, tut3pad_b10, tut3pad_b11, tut3pad_b12, tut3pad_b13, tut3pad_b14, tut3pad_b15, tut3pad_b16, tut3pad_b17, tut3pad_b18, tut3pad_b19, tut3pad_b20, tut3pad_b21, tut3pad_b22;
#endif
/* 0x57aa80, builds the run chain of the tutorial's chapter 4 (ai_TutorialChapterInit[3]): five run records (the
   intro 'ntr4', the steps 'c4s4', 'c4s2', 'c4s5' with the hook ai_HookChapter4Step and their step callbacks,
   the outro 'utr4'), each allocated under its "FTInitChapter4*" tag (shifted by one: the intro's successor is
   allocated as "FTInitChapter4Step4" and so on), zeroed and filled with its texts / voices ("CHAPTER_4_*"),
   times, callbacks, goal and allow masks, and linked through next. The ids are copy-pasted (the intro 3, the
   steps 1, the outro 4). The voice bank "TUTORIAL_CHAPTER_4.sbf" is loaded into ai_TutorialBanks[4]. The first
   record, or 0 after a failed allocation (the records built so far freed) */

TUTRUN *ai_TutorialInitChapter4(void) {
  TUTRUN *head;
  TUTRUN *r;

  head = 0;
  r = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter4Intro");
  if (!r)
    goto fail;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 3;
  r->tag = 'ntr4';
  r->mode = 0;
  r->mainText = TXT_CHAPTER_4_INTRO;
  r->mainVoice = "CHAPTER_4_INTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x8e;
  r->hook = ai_HookChapter3Intro;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x5837;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  head = r;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter4Step4");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c4s4';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_4_D_MAIN;
  r->mainVoice = "CHAPTER_4_D_MAIN";
  r->text1 = TXT_CHAPTER_4_D_REMIND;
  r->text1Voice = "CHAPTER_4_D_REMIND";
  r->text2 = TXT_CHAPTER_4_D_AUX;
  r->text2Voice = "Chapter_4_D_Aux";
  r->statusText = TXT_CHAPTER_4_D_DONE;
  r->voice = "CHAPTER_4_D_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->hook = ai_HookChapter4Step;
  r->query = ai_QueryChapter4Step4;
  r->stepHook = ai_StepChapter4Step4;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x5a37;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter4Step2");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c4s2';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_4_B_MAIN;
  r->mainVoice = "CHAPTER_4_B_MAIN";
  r->text1 = TXT_CHAPTER_4_B_REMIND;
  r->text1Voice = "CHAPTER_4_B_REMIND";
  r->text2 = TXT_CHAPTER_4_B_AUX;
  r->text2Voice = "Chapter_4_B_Aux";
  r->statusText = TXT_CHAPTER_4_B_DONE;
  r->voice = "CHAPTER_4_B_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->hook = ai_HookChapter4Step;
  r->stepHook = ai_StepChapter4Step2;
  r->query = ai_QueryChapter4Step2;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x5b77;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter4Step5");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 1;
  r->tag = 'c4s5';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_4_E_MAIN;
  r->mainVoice = "CHAPTER_4_E_MAIN";
  r->text1 = TXT_CHAPTER_4_E_REMIND;
  r->text1Voice = "CHAPTER_4_E_REMIND";
  r->text2 = TXT_CHAPTER_4_E_AUX;
  r->text2Voice = "Chapter_4_E_Aux";
  r->statusText = TXT_CHAPTER_4_E_DONE;
  r->voice = "CHAPTER_4_E_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->hook = ai_HookChapter4Step;
  r->query = ai_QueryChapter4Step5;
  r->stepHook = ai_StepChapter4Step5;
  r->goal = 1;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x5f77;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter4Outro");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 4;
  r->tag = 'utr4';
  r->mode = 3;
  r->mainText = TXT_CHAPTER_4_OUTRO;
  r->mainVoice = "CHAPTER_4_OUTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x163;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x1837;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  ai_TutorialBanks[4] = snd_LoadVoiceBank("TUTORIAL_CHAPTER_4.sbf", 0);
  return head;
fail:
  ai_TutorialFreeRuns(head);
  return 0;
}
/* 0x57aeb0, builds the run chain of the tutorial's chapter 5 (ai_TutorialChapterInit[4]): eight run records (the
   intro 'ntr5', the steps 'c5s1', 'c5s3', 'c5s2' twice (the second with the C1 texts), 'c5s4', 'c5s5' and the
   closing 'c5s6' with the id 6), each allocated under its "FTInitChapter5*" tag (shifted by one: a record's
   successor is allocated under the name of the next step, some names twice), zeroed and filled with its texts /
   voices ("CHAPTER_5_*"), times, callbacks, goal and allow masks, and linked through next. The first 'c5s2'
   gets the position marker's two paths ("FTInitAnimChapter5Step2"), whose points depend on the screen width
   (800, 1024, else). The voice bank "TUTORIAL_CHAPTER_5.sbf" is loaded into ai_TutorialBanks[5]. The first
   record, or 0 after a failed allocation (the records built so far freed) */

TUTRUN *ai_TutorialInitChapter5(void) {
  TUTRUN *head;
  TUTRUN *r;

  head = 0;
  r = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter5Intro");
  if (!r)
    goto fail;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 5;
  r->tag = 'ntr5';
  r->mode = 0;
  r->mainText = TXT_CHAPTER_5_INTRO;
  r->mainVoice = "CHAPTER_5_INTRO";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = -1;
  r->tail2Time = 0x8e;
  r->hook = ai_HookChapter5Intro;
  r->stepHook = 0;
  r->goal = 0;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x5f77;
  r->allowMask2 = 0x1f70;
  r->next = 0;
  head = r;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter5Step1");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 5;
  r->tag = 'c5s1';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_5_B_MAIN;
  r->mainVoice = "CHAPTER_5_B_MAIN";
  r->text1 = TXT_CHAPTER_5_B_REMIND;
  r->text1Voice = "CHAPTER_5_B_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_5_B_DONE;
  r->voice = "CHAPTER_5_B_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x163;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0x2c;
  r->tailTime = 0x1aa;
  r->goalState = 0xb;
  r->allowMask = 0x1877;
  r->allowMask2 = 0x1f78;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter5Step3");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 5;
  r->tag = 'c5s3';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_5_D_MAIN;
  r->mainVoice = "CHAPTER_5_D_MAIN";
  r->text1 = TXT_CHAPTER_5_D_REMIND;
  r->text1Voice = "CHAPTER_5_D_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_5_D_DONE;
  r->voice = "CHAPTER_5_D_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->hook = 0;
  r->stepHook = 0;
  r->goal = 0xf;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x18f7;
  r->allowMask2 = 0x1f78;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter5Step2");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 5;
  r->tag = 'c5s2';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_5_C_MAIN;
  r->mainVoice = "CHAPTER_5_C_MAIN";
  r->text1 = TXT_CHAPTER_5_C_REMIND;
  r->text1Voice = "CHAPTER_5_C_REMIND";
  r->text2 = TXT_CHAPTER_5_C_STEP_AUX;
  r->text2Voice = "Chapter_5_C_Step_Aux";
  r->statusText = TXT_CHAPTER_5_C_DONE;
  r->voice = "CHAPTER_5_C_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0xd5;
  r->stepHook = 0;
  r->hook = ai_HookChapter5Step2;
  r->query = ai_QueryChapter5Step2;
  r->goal = 0x17;
  r->tailTime = 0x58c;
  r->goalState = 9;
  r->allowMask = 0x1877;
  r->text2Goal = 0x29;
  r->stepCount = 0;
  r->stepShown = 0;
  r->markCount = 2;
  r->markPick = ai_MarkerChapter5Step2;
  r->marks =
      (TUTMARK *)mem_Alloc(2 * sizeof(TUTMARK), "FTInitAnimChapter5Step2");
  if (!r->marks)
    goto fail;
  if (d2_ScreenWidth == 0x320) {
    r->marks[0].from[0] = 140.0f;
    r->marks[0].from[1] = 170.0f;
    r->marks[0].ctrl1[0] = 250.0f;
    r->marks[0].ctrl1[1] = 290.0f;
    r->marks[0].ctrl2[0] = 450.0f;
    r->marks[0].ctrl2[1] = 290.0f;
    r->marks[0].to[0] = 600.0f;
    r->marks[0].to[1] = 305.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[0].from[0] = 250.0f;
    r->marks[0].from[1] = 255.0f;
    r->marks[0].ctrl1[0] = 400.0f;
    r->marks[0].ctrl1[1] = 400.0f;
    r->marks[0].ctrl2[0] = 600.0f;
    r->marks[0].ctrl2[1] = 450.0f;
    r->marks[0].to[0] = 710.0f;
    r->marks[0].to[1] = 390.0f;
  } else {
    r->marks[0].from[0] = 626.0f;
    r->marks[0].from[1] = 350.0f;
    r->marks[0].ctrl1[0] = 636.0f;
    r->marks[0].ctrl1[1] = 430.0f;
    r->marks[0].ctrl2[0] = 376.0f;
    r->marks[0].ctrl2[1] = 440.0f;
    r->marks[0].to[0] = 336.0f;
    r->marks[0].to[1] = 320.0f;
  }
  r->marks[0].wait = 35.0f;
  r->marks[0].travel = 177.0f;
  r->marks[0].rest = 106.0f;
  if (d2_ScreenWidth == 0x320) {
    r->marks[1].from[0] = 700.0f;
    r->marks[1].from[1] = 310.0f;
    r->marks[1].ctrl1[0] = 700.0f;
    r->marks[1].ctrl1[1] = 310.0f;
    r->marks[1].ctrl2[0] = 700.0f;
    r->marks[1].ctrl2[1] = 310.0f;
    r->marks[1].to[0] = 700.0f;
    r->marks[1].to[1] = 310.0f;
  } else if (d2_ScreenWidth == 0x400) {
    r->marks[1].from[0] = 924.0f;
    r->marks[1].from[1] = 310.0f;
    r->marks[1].ctrl1[0] = 924.0f;
    r->marks[1].ctrl1[1] = 310.0f;
    r->marks[1].ctrl2[0] = 924.0f;
    r->marks[1].ctrl2[1] = 310.0f;
    r->marks[1].to[0] = 924.0f;
    r->marks[1].to[1] = 310.0f;
  } else {
    r->marks[1].from[0] = 560.0f;
    r->marks[1].from[1] = 420.0f;
    r->marks[1].ctrl1[0] = 710.0f;
    r->marks[1].ctrl1[1] = 370.0f;
    r->marks[1].ctrl2[0] = 860.0f;
    r->marks[1].ctrl2[1] = 320.0f;
    r->marks[1].to[0] = 1020.0f;
    r->marks[1].to[1] = 310.0f;
  }
  r->marks[1].wait = 0.0f;
  r->marks[1].travel = 7.0f;
  r->marks[1].rest = 21.0f;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter5Step2");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 5;
  r->tag = 'c5s2';
  r->mode = 2;
  r->mainText = TXT_CHAPTER_5_C1_MAIN;
  r->mainVoice = "CHAPTER_5_C1_MAIN";
  r->text1 = TXT_CHAPTER_5_C1_REMIND;
  r->text1Voice = "CHAPTER_5_C1_REMIND";
  r->text2 = TXT_CHAPTER_5_C1_STEP_AUX;
  r->text2Voice = "Chapter_5_C1_Step_Aux";
  r->statusText = TXT_CHAPTER_5_C1_DONE;
  r->voice = "CHAPTER_5_C1_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0xd5;
  r->stepHook = 0;
  r->goal = 0x14;
  r->tailTime = 0x2148;
  r->goalState = 9;
  r->allowMask = 0x1877;
  r->text2Goal = 0x2d;
  r->stepCount = 0;
  r->stepShown = 0;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter5Step4");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 5;
  r->tag = 'c5s4';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_5_E_MAIN;
  r->mainVoice = "CHAPTER_5_E_MAIN";
  r->text1 = TXT_CHAPTER_5_E_REMIND;
  r->text1Voice = "CHAPTER_5_E_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_5_E_DONE;
  r->voice = "CHAPTER_5_E_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0x163;
  r->hook = ai_HookChapter5Step4;
  r->stepHook = 0;
  r->goal = 0x2e;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x18f7;
  r->allowMask2 = 0x3f78;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter5Step5");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 5;
  r->tag = 'c5s5';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_5_F_MAIN;
  r->mainVoice = "CHAPTER_5_F_MAIN";
  r->text1 = TXT_CHAPTER_5_F_REMIND;
  r->text1Voice = "CHAPTER_5_F_REMIND";
  r->text2 = 0;
  r->text2Voice = 0;
  r->statusText = TXT_CHAPTER_5_F_DONE;
  r->voice = "CHAPTER_5_F_DONE";
  r->text1Time = 0x429;
  r->tail2Time = 0xd5;
  r->hook = ai_HookChapter5Step5;
  r->stepHook = 0;
  r->goal = 0x2f;
  r->tailTime = 0x2148;
  r->goalState = 0xa;
  r->allowMask = 0x18f7;
  r->allowMask2 = 0xbf78;
  r->next = 0;
  r->next = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitChapter5Step5");
  if (!r->next)
    goto fail;
  r = r->next;
  AI_ZERO_AT(r, sizeof(TUTRUN));
  r->id = 6;
  r->tag = 'c5s6';
  r->mode = 1;
  r->mainText = TXT_CHAPTER_5_G_MAIN;
  r->mainVoice = "CHAPTER_5_G_MAIN";
  r->text1 = 0;
  r->text1Voice = 0;
  r->text2 = 0;
  r->text2Voice = 0;
  r->text1Time = 0x429;
  r->tail2Time = 0x8e;
  r->hook = ai_HookChapter5Step6;
  r->stepHook = 0;
  r->goal = 0x30;
  r->tailTime = 0;
  r->goalState = 0xb;
  r->allowMask = 0x18f7;
  r->allowMask2 = 0xbf78;
  r->next = 0;
  ai_TutorialBanks[5] = snd_LoadVoiceBank("TUTORIAL_CHAPTER_5.sbf", 0);
  return head;
fail:
  ai_TutorialFreeRuns(head);
  return 0;
}
/* 0x57b750, allocates the run record of the tutorial's main outro ("FTInitMainOutro"): 0 when that fails (the
   chain freed: nothing); else the zeroed record as the run 7 'OUTR' of the mode 5 with the text 0x3f27 and the
   voice "TUTORIAL_MAIN_OUTRO", no text windows, no tail, the goal state 0xb and every action but the bit 3
   allowed; the record (its voices are in the main intro's bank) */

TUTRUN *ai_TutorialInitMainOutro(void) {
  TUTRUN *rec;

  rec = (TUTRUN *)mem_Alloc(sizeof(TUTRUN), "FTInitMainOutro");
  if (!rec) {
    ai_TutorialFreeRuns(0);
    return 0;
  }
  AI_ZERO_AT(rec, sizeof(TUTRUN));
  rec->id = 7;
  rec->tag = 'OUTR';
  rec->mode = 5;
  rec->mainText = TXT_TUTORIAL_MAIN_OUTRO;
  rec->mainVoice = "TUTORIAL_MAIN_OUTRO";
  rec->text1 = 0;
  rec->text1Voice = 0;
  rec->text2 = 0;
  rec->text2Voice = 0;
  rec->text1Time = -1;
  rec->tail2Time = 0;
  rec->hook = 0;
  rec->stepHook = 0;
  rec->goal = 0;
  rec->tailTime = 0;
  rec->goalState = 0xb;
  rec->allowMask = ~8;
  rec->next = 0;
  return rec;
}
/* 0x57b810, a cubic Bezier of two floats (134 B): u = 1.0f (0x5eb780) - t, out[0] / out[1] =
   u^3 * a + 3 * u * t * (u * b + t * c) + t^3 * d for the components +0 / +4 of the float vectors a, b, c, d;
   `t` is the fifth argument (a float on the stack), `out` the sixth. The term nesting is the original's FP stack
   (u * b + t * c scaled by 3 * u * t) */

void ai_TutorialBezier(float *a, float *b, float *c, float *d, float t,
                       float *out) {
  float u;
  float u3;
  float t3;

  u = 1.0f - t;
  u3 = u * u * u;
  t3 = t * t * t;
  out[0] = u3 * a[0] + (u * b[0] + t * c[0]) * u * t * 3.0f + t3 * d[0];
  out[1] = u3 * a[1] + (u * b[1] + t * c[1]) * u * t * 3.0f + t3 * d[1];
}

struct AICHAR;
struct G9REC;
struct VFSFILE;

/* 0x57b8a0, moves the tutorial's position marker along the run's paths (TUTRUN.marks), once per frame: nothing
   while the tutorial is off or the run has no paths. `mode` is the caller's; the run's markPick (when set)
   answers the path for it: -1 and below hides the marker (mode 2), another valid path than the current one
   restarts the marker on it (phase 2). The shown marker is raised and enabled while its frame depth is the
   current one. Mode 0 places it at the path's start (created as the picture 0x1d when there is none) and waits
   (phase 2); mode 1 runs the phases: 2 waits `wait` ms at the start, 3 moves along the Bezier for `travel` ms,
   4 rests `rest` ms at the end and starts over; mode 2 removes it (phase 1) */

void ai_TutorialMarkerUpdate(int mode) {
  int pick;
  TUTMARK *m;
  float t;
  float pos[2];

  if (!ai_TutorialOn)
    return;
  if (!ai_Tutorial->run->marks)
    return;
  if (ai_Tutorial->run->markCount < 1)
    return;
  if (ai_Tutorial->run->markPick) {
    pick = ai_Tutorial->run->markPick(mode);
    if (pick <= -1) {
      mode = 2;
    } else if (pick >= 0 && pick < ai_Tutorial->run->markCount &&
               pick != ai_Tutorial->markerStep) {
      ai_Tutorial->markerPhase = 2;
      ai_Tutorial->markerAt = d3_Time;
      ai_Tutorial->markerStep = pick;
    }
  }
  if (ai_Tutorial->markerObj != -1) {
    d2_RaiseObject(ai_Tutorial->markerObj);
    if (ai_Tutorial->markerDepth != sv_FrameDepth)
      d2_EnableObject(ai_Tutorial->markerObj, 0);
    else
      d2_EnableObject(ai_Tutorial->markerObj, 1);
  }
  if (mode == 0) {
    ai_Tutorial->markerDepth = sv_FrameDepth;
    ai_Tutorial->markerAt = d3_Time;
    ai_Tutorial->markerPhase = 2;
    if (ai_Tutorial->markerObj == -1) {
      m = &ai_Tutorial->run->marks[ai_Tutorial->markerStep];
      ai_Tutorial->markerObj =
          d2_CreatePicObj((short)m->from[0], (short)m->from[1], 0x1d);
    }
    m = &ai_Tutorial->run->marks[ai_Tutorial->markerStep];
    d2_MoveObj((short)m->from[0], (short)m->from[1], ai_Tutorial->markerObj);
  } else if (mode == 1) {
    if (ai_Tutorial->markerPhase == 2) {
      if ((float)ai_Tutorial->markerAt +
              ai_Tutorial->run->marks[ai_Tutorial->markerStep].wait >
          (float)(unsigned)d3_Time)
        return;
      ai_Tutorial->markerPhase = 3;
      ai_Tutorial->markerAt = d3_Time;
    }
    if (ai_Tutorial->markerPhase == 3) {
      m = &ai_Tutorial->run->marks[ai_Tutorial->markerStep];
      if ((float)ai_Tutorial->markerAt + m->travel > (float)(unsigned)d3_Time) {
        t = (float)(d3_Time - ai_Tutorial->markerAt) / m->travel;
        ai_TutorialBezier(m->from, m->ctrl1, m->ctrl2, m->to, t, pos);
        d2_MoveObj((short)pos[0], (short)pos[1], ai_Tutorial->markerObj);
        return;
      }
      ai_Tutorial->markerPhase = 4;
      ai_Tutorial->markerAt = d3_Time;
      m = &ai_Tutorial->run->marks[ai_Tutorial->markerStep];
      d2_MoveObj((short)m->to[0], (short)m->to[1], ai_Tutorial->markerObj);
    }
    if (ai_Tutorial->markerPhase == 4) {
      if ((float)ai_Tutorial->markerAt +
              ai_Tutorial->run->marks[ai_Tutorial->markerStep].rest >
          (float)(unsigned)d3_Time)
        return;
      ai_Tutorial->markerPhase = 2;
      ai_Tutorial->markerAt = d3_Time;
      m = &ai_Tutorial->run->marks[ai_Tutorial->markerStep];
      d2_MoveObj((short)m->from[0], (short)m->from[1], ai_Tutorial->markerObj);
      return;
    }
  } else if (mode == 2) {
    if (ai_Tutorial->markerObj != -1)
      d2_RemoveObj(ai_Tutorial->markerObj);
    ai_Tutorial->markerObj = -1;
    ai_Tutorial->markerPhase = 1;
  }
}

/* 0x57bc30, the tutorial character: sets init_PlayerProfileData to the tutorial player - the tools 0x4b / 0x18, the
   status 0x10, the job 0x33, the coat 0x59a, sex 0 / faith 0, the model id of "patrizier_MANN2" (gm_HeadIconNumber
   + 0x639), the default first / family name (texts 0x3f22 / 0x3f23) and the talents of the job */
void ai_SetupTutorialPlayer(void) {
  JOBTALENTS t;

  init_PlayerProfileData.tool1 = 0x4b;
  init_PlayerProfileData.tool2 = 0x18;
  init_PlayerProfileData.job = 0x33;
  init_PlayerProfileData.status = 0x10;
  init_PlayerProfileData.coat = 0x59a;
  init_PlayerProfileData.sex = 0;
  init_PlayerProfileData.faith = 0;
  init_PlayerProfileData.modelId = gm_HeadIconNumber("patrizier_MANN2") + 0x639;
  strcpy(init_PlayerProfileData.firstName, txt_Ptrs[TXT_TUTORIAL_CHR_NAME]);
  strcpy(init_PlayerProfileData.familyName, txt_Ptrs[TXT_TUTORIAL_CHR_NAME + 1]);
  t = gm_GetJobTalents(init_PlayerProfileData.job);
  memcpy(init_PlayerProfileData.talents, t.skills, 5);
}

/* 0x57bce0, the tutorial's chapter chooser: opens the form "tutorial\CHOOSE_tutorial" centred, writes its title
   (text 0x3f1a) into control 1 and into control 2 five checkboxes for the chapters (texts 0x3f1b ..), each
   checked as ai_TutorialChapterOn says, then the buttons start (0x3f20) and back (0x3f21). The frame pump runs
   it (mask 0x86): start is enabled only while a chapter is checked; the right mouse button, the escape key or
   the control 1 close the window; back closes it, start closes it and stores the checkboxes into
   ai_TutorialChapterOn. 1 when start was clicked with a chapter checked (the tutorial starts), else 0 */
int ai_TutorialWindow(void) {
  int start;
  int result;
  int back;
  int ids[5];
  int i;
  /* @original n's initializer emits no code; with it VC6 keeps the original's two counters in the
     chapter scan (edx for i, esi for n, cmp edx,5) instead of merging them into one */
  int n = 0;
  int id;

  result = 0;
  id = d2_OpenForm(0, 0, "tutorial\\CHOOSE_tutorial");
  d2_CentreViewWindows(id);
  d2_SetForm(id, 1);
  io_PrintText((intptr_t)"$Z%s", TXT_TUTORIAL_MAIN_MENU + 1);
  d2_SetForm(id, 2);
  for (i = 0; i < 5; i++) {
    ids[i] = d2_GetWinObj(
        id, 2, io_PrintText((intptr_t)"%ia[%s]$N", TXT_TUTORIAL_MENU + i));
    d2_Objs_ptr[ids[i]].checkable = 1;
    d2_Objs_ptr[ids[i]].checked = ai_TutorialChapterOn[i];
    d2_Objs_ptr[ids[i]].style &= ~2;
  }
  start = d2_GetWinObj(
      id, 2, io_PrintText((intptr_t)"%ia[%s]$N", TXT_TUTORIAL_MENU + 5));
  back = d2_GetWinObj(
      id, 2, io_PrintText((intptr_t)"%ia[%s]$N", TXT_TUTORIAL_MENU + 6));
  d2_SetForm(id, 2);
  while (sv_RunFrame(ai_TutorialWindow, 0x86) != 0) {
    for (i = 0, n = 0; i < 5; i++) {
      if (d2_Objs_ptr[ids[i]].checked != 0) {
        d2_SetObjEnabled(start, 1);
        break;
      }
      n++;
    }
    if (n == 5)
      d2_SetObjEnabled(start, 0);
    if (dm_L.rup != 0 || dii_Last == 1 || d2_ClickId == 1)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == back) {
        sv_PopRequest = 1;
      } else if (d2_PointerObj == start) {
        sv_PopRequest = 1;
        n = 0;
        for (i = 0; i < 5; i++) {
          if (d2_Objs_ptr[ids[i]].checked != 0) {
            n++;
            ai_TutorialChapterOn[i] = 1;
          } else {
            ai_TutorialChapterOn[i] = 0;
          }
        }
        if (n != 0)
          result = 1;
      }
    }
  }
  d2_CloseView(id);
  return result;
}
