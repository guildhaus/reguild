/* msx_amb: the functions 0x004243f0..0x00424510 of the original, split from msx
   unit 0x004243f0..0x00424510, named by guess; boundaries in decl/text.dcl */
#line 1 "D:\\develop\\units\\Msx\\msx.c"
/* msx.c -- D:\develop\units\Msx\msx.c (leaked assert path).
   Streamed music and ambient tracks: a worker thread updates the track fades every 50 ms, music
   tracks cross-fade (the next track is queued until the playing one has faded out), and a master
   fade scales the music driver volume. Extent in GildeGold.exe: 0x423770..0x424510.
   Functions are kept in their original order. Names are ours.
   @named_by leaked
   @boundary plausible */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
/* the original's msx_Last (a LARGE_INTEGER, 0x6325b4) is only 4-aligned: winnt.h's LARGE_INTEGER was declared
   under a 4-byte packing in this file (a cl test: #pragma pack(4) before windows.h puts a LARGE_INTEGER global
   at 4 mod 8, the default packing at 0 mod 8; the CRT headers push their own packing) */
#pragma pack(4)
#include <windows.h>
#include "msx.h"
#include "msx_amb.h"
#include "sfx.h"

extern volatile unsigned long d3_Time; /* 0x6333cc, see d3.h */
/* d3_Time * 13, spelled so that the volatile is read three times */
#define MSX_TIME ((d3_Time << 3) + (d3_Time << 2) + d3_Time)

extern LARGE_INTEGER msx_Last;

/* 0x4243f0, plays the named sound once on the ambient driver: reuses the slot of that name or takes a
   free one, closes a stream still open in it and starts the track at `vol`. Returns the track, NULL
   when no slot is free or the stream fails, &msx_Placeholder when no ambient driver is open; takes msx_LockInfo */

MSXTRACK *msx_PlayAmbient(char *name, int vol) {
  MSXTRACK *t;

  if (!msx_AmbDriver)
    return &msx_Placeholder;
  EnterCriticalSection(&msx_LockInfo);
  t = msx_Find(name);
  if (!t) {
    t = msx_Alloc();
    if (!t)
      goto fail;
    memset(t, 0, sizeof(*t));
    strcpy(t->name, name);
  }
  t->bAmbient = 1;
  if (t->stream) {
    sfx_CloseStream(t->stream);
    t->stream = 0;
  }
  if (msx_Start(t, 1) == 0) {
    msx_SetTrackVolume(t, vol);
    LeaveCriticalSection(&msx_LockInfo);
    return t;
  }
fail:
  LeaveCriticalSection(&msx_LockInfo);
  return NULL;
}
/* 0x4244b0, stops an ambient track at once (no fade; msx_Stop with fade 0): asserts that the track is
   ambient, then pauses and closes its stream under msx_LockInfo. Does nothing without the ambient driver,
   no return value */

void msx_StopAmbient(MSXTRACK *hTrack) {
  if (msx_AmbDriver) {
    /* clang-format off */
#line 741
    assert(hTrack->bAmbient);
    /* clang-format on */
    EnterCriticalSection(&msx_LockInfo);
    msx_Stop(hTrack, 0);
    LeaveCriticalSection(&msx_LockInfo);
  }
}
