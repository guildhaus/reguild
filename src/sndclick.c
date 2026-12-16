/* sndclick: the functions 0x004c2c70..0x004c3180 of the original, split from f3snd
   unit 0x004c2c70..0x004c3180, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "f3snd.h"
#include "sndclick.h"

/* d3_Time * 13, spelled so that the volatile is read three times */
#define F3SND_TIME ((d3_Time << 3) + (d3_Time << 2) + d3_Time)

/* The engine's inline-asm fill (as D3FL_FILL in d3_fl.h): size and value through temps (declared in
   this order), the destination named directly in the asm. */
#define F3SND_CAT(a, b) a##b
#define F3SND_LABEL(n) F3SND_CAT(f3snd_fill_tail, n)
/* clang-format off */
#define F3SND_FILL(dvar, val, size) {                               \
    int _fn = (size); int _fv = (val);                              \
    __asm mov edi, dvar                                             \
    __asm mov eax, _fv                                              \
    __asm mov ebx, _fn                                              \
    __asm mov ah, al                                                \
    __asm shl eax, 16                                               \
    __asm mov ecx, eax                                              \
    __asm shr ecx, 16                                               \
    __asm add eax, ecx                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle F3SND_LABEL(__LINE__)                                 \
    __asm rep stosb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep stosd                                                 \
    __asm F3SND_LABEL(__LINE__): add ecx, ebx                       \
    __asm rep stosb                                                 \
}
/* clang-format on */
/* stdlib min / max (the body ai.h defines too) */
#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#include "data_views.h"
#include "ahm.h"
#include "ai.h"
#include "anm.h"
#include "d3_snd.h"
#include "d3_tools.h"
#include "f3gm.h"
#include "f3init.h"
#include "mem.h"
#include "msx.h"
#include "sblib.h"
#include "sv.h"
#include "tr.h"
#include "d3_pose.h"
#include "ch.h"
#include "txt.h" /* txt_Language */
#include "bio.h"
#include "cm.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

/* 0x4c2c70, a click comment of the character c (half the time a click noise; never for the building kind
   0x14): plays one of the worker banks loaded by snd_LoadBuildingVoices */

void snd_PlayWorkerClick(AICHAR *c) {
  int r;

  r = util_Random(2);
  if (c->kind == 0x14)
    r = 0;
  if (snd_VoiceBankClick != 0 && r == 0) {
    snd_PlayVoice(c->id, snd_VoiceBankClick, "_ARBEITER_KOMMENTARE_KLICK", -1);
    return;
  }
  if (snd_VoiceBankNoise != 0 && r == 1)
    snd_PlayVoice(c->id, snd_VoiceBankNoise, "_ARBEITER_KOMMENTARE_KLICK", -1);
}
/* 0x4c2ce0, plays the click comment of the first selected character (walks the selected flag +0x188 of the
   ai_Chars records, the same click snd_PlayWorkerClick plays on a click of that character) */

void snd_PlaySelectedClick(void) {
  int i;
  unsigned char *p;

  for (i = 0, p = &ai_Chars[0].selected;
       (intptr_t)p < (intptr_t)&ai_Chars[0x300].selected; p += 0x21c, i++) {
    if (*p != 0) {
      snd_PlayWorkerClick(&ai_Chars[i]);
      return;
    }
  }
}
/* 0x4c2d20, now and then (40% of the calls) a comment of the selected workers (ai_SceneCharsEntries[0x20]) about
   their favour with the player: the average gm_Liking favour over the selected workers selects the text
   ("SCHLECHTE_GUNST" < 0x32, "MITTLERE_GUNST" < 0x4b, "GUTE_GUNST" above), spoken by the more numerous
   sex (w / m, the last selected woman / man), -5 (a neutral voice) when the preferred one is missing */

void snd_PlayFavourComment(void) {
  AICHAR *c;
  int w;
  int m;
  int f;
  int men;
  int women;
  int i;

  women = 0;
  men = 0;
  w = 0xffff;
  m = 0xffff;
  f = 0;
  if (util_RandomF() > 0.4)
    return;
  if (snd_VoiceBankOrders == 0)
    snd_VoiceBankOrders =
        snd_LoadVoiceBank("ARBEITER_KOMMENTARE_BEFEHL_HANDWERK.sbf", 0);
  for (i = 0; i < 0x20; i++) {
    c = ai_SceneCharsEntries[i];
    if (c != 0 && c->selected != 0) {
      if (c->sex == 0) {
        men++;
        m = c->id;
        f += gm_Liking(ai_PlayerId, m, 1);
      } else {
        women++;
        w = c->id;
        f += gm_Liking(ai_PlayerId, w, 1);
      }
    }
  }
  if (men + women != 0)
    f /= men + women;
  if (f < 0x32)
    f = 0;
  else if (f < 0x4b)
    f = 1;
  else if (f > 0x4b)
    f = 2;
  if (men < women && (w != 0xffff || m != 0xffff)) {
    if (w == 0xffff)
      return;
    if (f == 0)
      snd_PlayVoice(w, snd_VoiceBankOrders, "SCHLECHTE_GUNST", -1);
    else if (f == 1)
      snd_PlayVoice(w, snd_VoiceBankOrders, "MITTLERE_GUNST", -1);
    else if (f >= 2)
      snd_PlayVoice(w, snd_VoiceBankOrders, "GUTE_GUNST", -1);
    return;
  }
  if (m == 0xffff) {
    m = -5;
    f = 1;
  }
  if (f == 0)
    snd_PlayVoice(m, snd_VoiceBankOrders, "SCHLECHTE_GUNST", -1);
  else if (f == 1)
    snd_PlayVoice(m, snd_VoiceBankOrders, "MITTLERE_GUNST", -1);
  else if (f >= 2)
    snd_PlayVoice(m, snd_VoiceBankOrders, "GUTE_GUNST", -1);
}
/* 0x4c2f30, plays the greeting of the character a's building: the player's favour for the building's owner
   (gm_Liking / 33) picks "_SCHLECHTE_GUNST" (0), "_MITTLERE_GUNST" (1) or "_GUTE_GUNST" (2 and up); with the
   building's goods list empty (AIRECIPE.count 0) the variation is 3, else the random r. a is the character's
   scene record (CHARACTER). */

void ai_FavourComment(CHARACTER *a) {
  int x;
  AIRECIPE out;
  unsigned int r;
  AICHAR *c;
  AIBLD *g;
  int level;

  x = 0;
  r = util_Random(3);
  c = (AICHAR *)a->obj->owner;
  if (c == 0)
    return;
  g = c->bld;
  level = (int)gm_Liking((unsigned short)ai_PlayerId, g->owner, 1) / 33;
  /* the three building kinds with their own goods list, all others the generic one */
  if (g->type == gb_MINE || g->type == gb_STEINBRUCH || g->type == gb_WALDSTUECK) {
    if (gm_BuildingGoodsList17(g, &out, 0)) {
      if (out.count == 0)
        x = 1;
    }
  } else {
    if (gm_BuildingGoodsList(g, &out, 0)) {
      if (out.count == 0)
        x = 1;
    }
  }
  if (level == 0) {
    if (x)
      snd_PlayVoice(c->id, snd_VoiceBankGreeting, "_SCHLECHTE_GUNST", 3);
    else
      snd_PlayVoice(c->id, snd_VoiceBankGreeting, "_SCHLECHTE_GUNST", r);
  } else if (level == 1) {
    if (x)
      snd_PlayVoice(c->id, snd_VoiceBankGreeting, "_MITTLERE_GUNST", 3);
    else
      snd_PlayVoice(c->id, snd_VoiceBankGreeting, "_MITTLERE_GUNST", r);
  } else if (level >= 2) {
    if (x)
      snd_PlayVoice(c->id, snd_VoiceBankGreeting, "_GUTE_GUNST", 3);
    else
      snd_PlayVoice(c->id, snd_VoiceBankGreeting, "_GUTE_GUNST", r);
  }
}
/* 0x4c30e0, starts the market ambience ("Athmo_Marktplatz_Mono_4Bit") at the market building's object:
   attaches it as the ambient track (volume 0x7f, range 2200.0), holds and plays it; does nothing when a
   track is already playing or the building has no object */

void snd_StartMarketAmbience(void) {
  struct D3OBJECT *o;
  struct SBSAMPLE *smp;

  if (snd_AmbientTrack == 0) {
    o = ai_MarketBuilding->object;
    if (o != 0) {
      smp = sb_GetSample(0, "Athmo_Marktplatz_Mono_4Bit");
      snd_AmbientTrack = d3snd_Attach(smp, o, 0x7f, 2200.0f);
      if (snd_AmbientTrack != 0) {
        d3snd_SetHold(snd_AmbientTrack, 1);
        d3snd_Play(snd_AmbientTrack, 0, 0, 0);
      }
    }
  }
}
/* 0x4c3140, stops the market ambience: releases the hold, stops and detaches the ambient track, clears the
   handle */

void snd_StopMarketAmbience(void) {
  if (snd_AmbientTrack != 0) {
    d3snd_SetHold(snd_AmbientTrack, 0);
    d3snd_Stop(snd_AmbientTrack, 1);
    d3snd_Detach(snd_AmbientTrack);
    snd_AmbientTrack = 0;
  }
}
