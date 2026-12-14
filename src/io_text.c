/* io_text.c -- the text builders and the text engine (0x5142e0 .. 0x519010), tag "io_Text():" (0x6235d8 /
   0x623618): the town display name, the character names with the "$A" markup, and the token engine
   (io_PrintText into a window, txt_Format into a buffer). The string block starts where f3init.c's ends
   (0x623564) and ends before the language getter 0x519010 (its global 0x62364c opens the "ls" unit).
   Open: the 0x21c character record is untyped; the name builders read it as unsigned char at raw offsets
   (0x9, 0xd, 0x164.., 0x166; 0x1cc through gv.h's AICHAR).
   Open: not included yet (dcp headers conflicts io_text HEADER): d2.h; held by an own copy of the owner's
   declaration: d2_Objs_ptr.
   unit of rea 8cef7d5b (src/game/io_text.c); boundaries in decl/text.dcl */
#include "d2_types.h"
extern D2WIN d2_WinsTbl[];
#include "txt_views.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include "gv.h"
#include "txt.h"
#include "data_views.h"
#include "io_text.h"
#include "ahm.h"
#include "ai.h"
#include "f3gm.h"
#include "hst.h"
#include "ls.h"
#include "tr.h"
#include "ch.h"
#include "err.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

struct AITIME;

/* 0x5142e0, the display name of the town called name (the player's town, "General"/"Stadt" of the game INI): the first text of the town's "_STADTAUSWAHL_<NAME>_INFO" group of the text table (txt_FindKey finds its number), else the given name itself; copied to out. Returns 1. */
int io_TownDisplayName(char *name, char *out) {
  char key[0x100];
  int idx;

  sprintf(key, "_STADTAUSWAHL_%s_INFO+0", name);
  strupr(key);
  idx = txt_FindKey(key);
  if (idx != -1) {
    strcpy(out, txt_Ptrs[idx]);
    return 1;
  }
  strcpy(out, name);
  return 1;
}
/* 0x514360, the digits at the end of s[0 .. n] (scanning back from n while isdigit): copied to out, returns the start index */

int io_TrailingDigits(char *s, int n, char *out) {
  int i;

  for (i = n; i >= 0; i--) {
    if (!isdigit(s[i]))
      break;
  }
  i++;
  memcpy(out, s + i, n - i + 1);
  out[n - i + 1] = 0;
  return i;
}

#define G30_ENDS_S(p)                                                          \
  ((p)[strlen(p) - 1] == 's' || (p)[strlen(p) - 1] == 'z' ||                   \
   (p)[strlen(p) - 1] == '\xdf' ||                                             \
   (p)[strlen(p) - 1] ==                                                       \
       'x') /* the sharp s: on an unsigned char record name the original compares the zero-extended byte with -0x21, never equal */
#define CH_NAME(r) ((r) + 0x30)   /* the first name */
#define CH_FAMILY(r) ((r) + 0x40) /* the family name */
/* 0x5143d0, writes the name of the character id (0xfffe: the empty record with the default first name
   TXT_TITEL_MAENNLICH + 2) into out in the form kind: 1 the first name, 2 the level title + first + family name,
   3 the profession title + names, 4 the job / rank title + first name, 5 the profession title, 6 the family
   (else the first) name, 7 first + family name, 8 / 9 the profession (9: the privilege's office from flags1cc)
   or level title + first name; c 2 makes it a genitive ("'" after s / z / ss / x, else "s"), c is also the
   case txt_Field picks for 8 / 9. The player's own character is the player slot's name. Returns 0 for no
   character (the text TXT_MN_PERSONALBUCH_NIEMAND) */
int io_CharacterName(int id, unsigned char c, unsigned char kind, char *out) {
  char A[0x100], B[0x100], C[0x100];
  char tmp[0x21c];
  unsigned char *rec;
  unsigned v;

  A[0] = ""[0]; /* VC6's own lowering of `char A[0x100] = "";`: the initializer form swaps one register pair below */
  memset(A + 1, 0, 0xff);
  C[0] = ""[0];
  memset(C + 1, 0, 0xff);
  B[0] = ""[0];
  memset(B + 1, 0, 0xff);
  if (id < 0 || id == 0xffff) {
    strcpy(out, txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND]);
    return 0;
  }
  if (id != 0xfffe) {
    rec = (unsigned char *)&ai_Chars[id];
  } else {
    memset(tmp, 0, 0x21c);
    rec = (unsigned char *)tmp;
    strcpy(CH_NAME(rec), txt_Ptrs[TXT_TITEL_MAENNLICH + 2]);
  }
  if ((char *)rec == (char *)ai_PlayerChar) {
    strcpy(out, ai_PlayerSlotsArr[ai_OwnPlayer].name);
    if (c == 2)
      strcat(out, "'s");
    return 1;
  }
  switch (kind) {
  case 1:
    strcpy(out, CH_NAME(rec));
    if (c == 2) {
      if (G30_ENDS_S(out))
        strcat(out, "'");
      else
        strcat(out, "s");
    }
    break;
  case 2:
    if (rec[0xd]) {
      if (*CH_FAMILY(rec) == 0)
        sprintf(
            out, "%s %s",
            txt_Field(
                txt_Ptrs[(rec[9] ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                         rec[0xd]],
                1, 4),
            CH_NAME(rec));
      else
        sprintf(
            out, "%s %s %s",
            txt_Field(
                txt_Ptrs[(rec[9] ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                         rec[0xd]],
                1, 4),
            CH_NAME(rec), CH_FAMILY(rec));
    } else {
      sprintf(out, "%s", CH_NAME(rec));
    }
    break;
  case 3:
    if (rec[0x166]) {
      if (*CH_FAMILY(rec))
        sprintf(
            out, "%s %s %s",
            txt_Field(
                txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                         rec[0x166]],
                1, 4),
            CH_NAME(rec), CH_FAMILY(rec));
      else
        sprintf(
            out, "%s %s",
            txt_Field(
                txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                         rec[0x166]],
                1, 4),
            CH_NAME(rec));
    } else if (*CH_FAMILY(rec)) {
      sprintf(out, "%s %s", CH_NAME(rec), CH_FAMILY(rec));
    } else {
      sprintf(out, "%s", CH_NAME(rec));
    }
    if (c == 2) {
      if (G30_ENDS_S(CH_FAMILY(rec)))
        strcat(out, "'");
      else
        strcat(out, "s");
    }
    break;
  case 4:
    if (rec[0x164]) {
      v = (rec[9] ? TXT_BERUFE_WEIBLICH : TXT_BERUFE_MAENNLICH) + rec[0x164];
      sprintf(out, "%s %s", txt_Field(txt_Ptrs[v], 1, 4), CH_NAME(rec));
    } else if (rec[0x165])
      sprintf(out, "%s %s",
              txt_Field(txt_Ptrs[(rec[9] ? TXT_PERSONAL_WEIBLICH
                                         : TXT_PERSONAL_MAENNLICH) +
                                 rec[0x165]],
                        1, 4),
              CH_NAME(rec));
    else
      sprintf(out, "%s", CH_NAME(rec));
    if (c == 2) {
      if (G30_ENDS_S(CH_NAME(rec)))
        strcat(out, "'");
      else
        strcat(out, "s");
    }
    break;
  case 5:
    sprintf(out, "%s",
            txt_Field(
                txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                         rec[0x166]],
                1, 4));
    break;
  case 6:
    if (*CH_FAMILY(rec))
      strcpy(out, CH_FAMILY(rec));
    else
      strcpy(out, CH_NAME(rec));
    break;
  case 7:
    if (c == 2) {
      if (G30_ENDS_S(CH_FAMILY(rec))) {
        if (*CH_FAMILY(rec))
          sprintf(out, "%s %s'", CH_NAME(rec), CH_FAMILY(rec));
        else
          sprintf(out, "%s'", CH_NAME(rec));
      } else {
        if (*CH_FAMILY(rec))
          sprintf(out, "%s %ss", CH_NAME(rec), CH_FAMILY(rec));
        else
          sprintf(out, "%ss", CH_NAME(rec));
      }
    } else if (*CH_FAMILY(rec)) {
      sprintf(out, "%s %s", CH_NAME(rec), CH_FAMILY(rec));
    } else {
      sprintf(out, "%s", CH_NAME(rec));
    }
    break;
  case 8:
    if (rec[0xd])
      strcpy(C,
             txt_Field(
                 txt_Ptrs[(rec[9] ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                          rec[0xd]],
                 c, 4));
    if (rec[0x166])
      strcpy(
          B,
          txt_Field(
              txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       rec[0x166]],
              c, 4));
    if (c == 2) {
      if (G30_ENDS_S(CH_NAME(rec)))
        sprintf(A, "%s'", CH_NAME(rec));
      else
        sprintf(A, "%ss", CH_NAME(rec));
    } else {
      strcpy(A, CH_NAME(rec));
    }
    if (rec[0x166])
      sprintf(out, "%s %s", B, A);
    else
      sprintf(out, "%s %s", C, A);
    break;
  case 9:
    if (((AICHAR *)rec)->flags1cc & 0x3e00) {
      if (((AICHAR *)rec)->flags1cc & 0x1000)
        v = 0x26;
      else if (((AICHAR *)rec)->flags1cc & 0x2000)
        v = 0x27;
      else if (((AICHAR *)rec)->flags1cc & 0x800)
        v = 0x25;
      else if (((AICHAR *)rec)->flags1cc & 0x400)
        v = 0x24;
      else
        v = (((AICHAR *)rec)->flags1cc & 0x200) ? 0x23 : 0;
    } else {
      v = rec[0x166];
    }
    if (rec[0xd])
      strcpy(C,
             txt_Field(
                 txt_Ptrs[(rec[9] ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                          rec[0xd]],
                 c, 4));
    if (v)
      strcpy(
          B,
          txt_Field(
              txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       v],
              c, 4));
    if (c == 2) {
      if (G30_ENDS_S(CH_NAME(rec)))
        sprintf(A, "%s'", CH_NAME(rec));
      else
        sprintf(A, "%ss", CH_NAME(rec));
    } else {
      strcpy(A, CH_NAME(rec));
    }
    if (v)
      sprintf(out, "%s %s", B, A);
    else
      sprintf(out, "%s %s", C, A);
    break;
  }
  return 1;
}

/* 0x514e90, io_CharacterName with the text markup "$A" between the title and the name ("%s$A%s", "%s$A%ss",
   "%s$A%s'") in the kinds 2, 4, 7 and 8, for the ids 0 .. 0x2ff (anything else: the text TXT_NIEMAND,
   returns 0); kind 8 always takes the titles in case 1 and has the name only in the genitive (else the
   empty text), kinds 3 and 9 keep the plain space; the player's own
   name gets a plain "s" genitive. A kind 4 name without a title gets its genitive twice (as the original
   does: the "%s'" / "%ss" sprintf, then the append). */
int io_CharacterNameMarkup(int id, unsigned char c, unsigned char kind,
                           char *out) {
  char A[0x100] = "";
  char C[0x100] = "";
  char B[0x100] = "";
  char tmp[0x21c];
  unsigned char *rec;
  unsigned int v;


  if (id < 0 || id >= 0x300) {
    strcpy(out, txt_Ptrs[TXT_NIEMAND]);
    return 0;
  }
  if (id != 0xfffe) {
    rec = (unsigned char *)&ai_Chars[id];
  } else {
    memset(tmp, 0, 0x21c);
    rec = (unsigned char *)tmp;
    strcpy(CH_NAME(rec), txt_Ptrs[TXT_TITEL_MAENNLICH + 2]);
  }
  if ((char *)rec == (char *)ai_PlayerChar) {
    strcpy(out, ai_PlayerSlotsArr[ai_OwnPlayer].name);
    if (c == 2)
      strcat(out, "s");
    return 1;
  }
  switch (kind) {
  case 1:
    strcpy(out, CH_NAME(rec));
    if (c == 2) {
      if (G30_ENDS_S(CH_NAME(rec)))
        strcat(out, "'");
      else
        strcat(out, "s");
    }
    break;
  case 2:
    if (rec[0xd])
      sprintf(out, "%s$A%s",
              txt_Field(
                  txt_Ptrs[(rec[9] ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                           rec[0xd]],
                  1, 4),
              CH_NAME(rec));
    else
      sprintf(out, "%s", CH_NAME(rec));
    break;
  case 3:
    if (rec[0x166]) {
      if (*CH_FAMILY(rec))
        sprintf(
            out, "%s %s %s",
            txt_Field(
                txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                         rec[0x166]],
                1, 4),
            CH_NAME(rec), CH_FAMILY(rec));
      else
        sprintf(
            out, "%s %s",
            txt_Field(
                txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                         rec[0x166]],
                1, 4),
            CH_NAME(rec));
    } else if (*CH_FAMILY(rec)) {
      sprintf(out, "%s %s", CH_NAME(rec), CH_FAMILY(rec));
    } else {
      sprintf(out, "%s", CH_NAME(rec));
    }
    if (c == 2) {
      if (G30_ENDS_S(CH_FAMILY(rec)))
        strcat(out, "'");
      else
        strcat(out, "s");
    }
    break;
  case 4:
    if (rec[0x164]) {
      sprintf(
          out, "%s$A%s",
          txt_Field(
              txt_Ptrs[(rec[9] ? TXT_BERUFE_WEIBLICH : TXT_BERUFE_MAENNLICH) +
                       rec[0x164]],
              1, 4),
          CH_NAME(rec));
    } else if (rec[0x165]) {
      sprintf(out, "%s$A%s",
              txt_Field(txt_Ptrs[(rec[9] ? TXT_PERSONAL_WEIBLICH
                                         : TXT_PERSONAL_MAENNLICH) +
                                 rec[0x165]],
                        1, 4),
              CH_NAME(rec));
    } else if (c == 2) {
      if (G30_ENDS_S(CH_NAME(rec)))
        sprintf(out, "%s'", CH_NAME(rec));
      else
        sprintf(out, "%ss", CH_NAME(rec));
    } else {
      sprintf(out, "%s", CH_NAME(rec));
    }
    if (c == 2) {
      if (G30_ENDS_S(CH_NAME(rec)))
        strcat(out, "'");
      else
        strcat(out, "s");
    }
    break;
  case 5:
    sprintf(out, "%s",
            txt_Field(
                txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                         rec[0x166]],
                1, 4));
    break;
  case 6:
    if (*CH_FAMILY(rec))
      strcpy(out, CH_FAMILY(rec));
    else
      strcpy(out, CH_NAME(rec));
    break;
  case 7:
    if (c == 2) {
      if (G30_ENDS_S(CH_FAMILY(rec))) {
        if (*CH_FAMILY(rec))
          sprintf(out, "%s$A%s'", CH_NAME(rec), CH_FAMILY(rec));
        else
          sprintf(out, "%s'", CH_NAME(rec));
      } else {
        if (*CH_FAMILY(rec))
          sprintf(out, "%s$A%ss", CH_NAME(rec), CH_FAMILY(rec));
        else
          sprintf(out, "%ss", CH_NAME(rec));
      }
    } else if (*CH_FAMILY(rec)) {
      sprintf(out, "%s$A%s", CH_NAME(rec), CH_FAMILY(rec));
    } else {
      sprintf(out, "%s", CH_NAME(rec));
    }
    break;
  case 8:
    if (rec[0xd])
      strcpy(C,
             txt_Field(
                 txt_Ptrs[(rec[9] ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                          rec[0xd]],
                 1, 4));
    if (rec[0x166])
      strcpy(
          B,
          txt_Field(
              txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       rec[0x166]],
              1, 4));
    if (c == 2) {
      if (G30_ENDS_S(CH_NAME(rec)))
        sprintf(A, "%s'", CH_NAME(rec));
      else
        sprintf(A, "%ss", CH_NAME(rec));
    }
    if (rec[0x166])
      sprintf(out, "%s$A%s", B, A);
    else
      sprintf(out, "%s$A%s", C, A);
    break;
  case 9:
    if (((AICHAR *)rec)->flags1cc & 0x3e00) {
      if (((AICHAR *)rec)->flags1cc & 0x1000)
        v = 0x26;
      else if (((AICHAR *)rec)->flags1cc & 0x2000)
        v = 0x27;
      else if (((AICHAR *)rec)->flags1cc & 0x800)
        v = 0x25;
      else if (((AICHAR *)rec)->flags1cc & 0x400)
        v = 0x24;
      else
        v = (((AICHAR *)rec)->flags1cc & 0x200) ? 0x23 : 0;
    } else {
      v = rec[0x166];
    }
    if (rec[0xd])
      strcpy(C,
             txt_Field(
                 txt_Ptrs[(rec[9] ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                          rec[0xd]],
                 c, 4));
    if (v)
      strcpy(
          B,
          txt_Field(
              txt_Ptrs[(rec[9] ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       v],
              c, 4));
    if (c == 2) {
      if (G30_ENDS_S(CH_NAME(rec)))
        sprintf(A, "%s'", CH_NAME(rec));
      else
        sprintf(A, "%ss", CH_NAME(rec));
    } else {
      strcpy(A, CH_NAME(rec));
    }
    if (v)
      sprintf(out, "%s %s", B, A);
    else
      sprintf(out, "%s %s", C, A);
    break;
  }
  return 1;
}

extern int d2_LastWindow; /* 0x6ed938, the current text window */
extern D2OBJ *d2_Objs_ptr;    /* 0xf8f080, d2.c (d2.h) */
/* ---- the text engine (0x515960 .. 0x519010) ---- */
void d2_DrawAll(void);           /* 0x46e150 */
void d2_DrawWindow(int win,
                   struct D2SURF *surf); /* 0x471a90, draws a window (d2.h) */
int d2_RemoveWindowObjects(
    int win, int all); /* 0x472d20, removes the objects of a window (d2.h) */
void d2_RedrawView(int view);        /* 0x474e80 */
extern struct D2SURF *d2_ScreenSurf; /* 0x6ed924, the screen surface (d2.c) */
void gm_FormatAmount(int v, unsigned char k, char *out); /* 0x508a80 */
int ls_GetLanguage(); /* 0x5190a0, the language number */
/* @original why: io_PrintText computes the window's byte offset once, before its first test, keeps it in a slot
   over the whole loop and addresses every field as [o + d2_WinsTbl.field] (as d2_CreateScrollButtons, d2.c);
   a D2WIN * adds the base, the index form d2_WinsTbl[win] factors args[n] into (win * 0xf1 + n) * 4. */
#define D2WOP(o) ((D2WIN *)((char *)d2_WinsTbl + (o)))

/* 0x515960, the text engine: prints the text fmt (a literal or an id of txt_Ptrs below 0x4800) with the arguments of its tokens ("%" "$" "{" + an optional digit + a letter) appended to the text of the current window d2_LastWindow and redraws the window (or its view; "%X" redraws all). Returns the window's object count (nobjs: the index the object of this text's "%ia" gets, the redraw has created it before the caller's d2_GetWinObj), -1 when the texts are not loaded, the window is not active, or the text is missing / too long.
   The tokens: "%s" / "%S" a text id (or a string above 0x4800) whose grammar field dig (or 1) is taken when the text has a gender in txt_Random; after "%u" / "%U" / "%b" / "%B" / "%e" / "%E" (gcase 1 .. 6: the article tables txt_Ptrs[TXT_UNBESTIMMTER_ARTIKEL / TXT_BESTIMMTER_ARTIKEL / TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL + gender], the even ones capitalised in German) the article goes in front, with a number found before the token ("3 %us") moved between them; the scan restarts at the substitution, so a substituted text's own tokens are expanded too ("%ia[Weiter]"). "$S" is ten blanks, "%G" a good's name (and ">variant<"), "%N" a character name (io_CharacterName, dig the case, the digit after N the kind), "%T" an amount (gm_FormatAmount), "%D" a clock as "<season> <year>", "%i" a number with a '.' between the thousands ("%Ni" zero padded to N; a count other than 1 makes the next "%s" plural), "%I" a number without dots, "%f" a double ("%Nf<p>"), "%a" a number followed by 0x14, "%w" the city name of a player, "{r<group><n>}" one of the next n texts of the random group, "%v" / "%vv" skips an argument, "%%" the char 0x16. "%ii" / "%ic" / "%ib" / "%ia" / "%in" / "%it", "%l" / "%t" and "%m" / "%mt" / "%mb" keep their argument (or -1) in the window's argument table args for the redraw (the icons and buttons of the text); "$C" clears the window's text and that table and removes its objects; "%W" flushes the text so far and switches the form (d2_SetForm(dig, n)). Every other '$' / '%' command ("$A", "$Z", "$R", "$L", "$Y", "$[", "$]" ...) stays in the text for the window's text drawing. */
int io_PrintText(intptr_t fmt, ...) {
  char buf[0x17d0]; /* the text being expanded */
  char tmp[0x17d0]; /* the substitution */
  char fmtbuf
      [0x20]; /* a sprintf format built at run time, or the plain digits of "%i" */
  char num[0x14];  /* _itoa digits */
  GMDATE date;     /* gm_ClockToDate's calendar record */
  char rnum[0x20]; /* the count of a "{r}" token */
  char goodname[0x100];
  char digits1[0x40], digits2[0x40], digits3[0x40];
  va_list ap;
  int woff; /* the byte offset of the window d2_LastWindow on entry (D2WOP) */
  /* @original why: every args store goes through this pointer (argp = ..->args; argp[nargs] = v), assigned anew
     at each store: a store through a pointer variable may alias anything (buf[pos + 1] and d2_LastWindow are
     reloaded after it, as in the original), the same store spelled on d2_WinsTbl itself aliases nothing. */
  int *argp;
  int pos, dig, st, toklen, i, k, n, len, v;
  int cnt; /* "%i": the digits written since the last dot */
  int grp; /* "{r}": the random group */
  intptr_t id; /* a text id, or the address of a string (above 0x4800) */
  int gcase, gender, plural, redraw, drawall;
  char code, c;
  char *s, *art, *p;
  char *wtext; /* "%W": the window's text */
  char *rtext; /* "{r}": the text picked */
  unsigned char *good;
  D2VIEW *ctrl; /* the drawing buffer of the window's object (a view) */
  int saved, ret;

  redraw = 0;
  drawall = 0;
  gcase = 0;
  gender = 0;
  plural = 0;
  if (txt_LoadVal == 0)
    return -1;
  woff = d2_LastWindow * (int)sizeof(D2WIN);
  if (D2WOP(woff)->active == 0)
    return -1;
  va_start(ap, fmt);
  memset(buf, 0, sizeof(buf));
  if ((uintptr_t)fmt < 0x4800) {
    s = txt_Ptrs[fmt];
    if (s == 0)
      return -1;
    if (strlen(s) > 0x17c0)
      return -1;
    strncpy(buf, s, 0x17c0);
  } else {
    strcpy(buf, (char *)fmt);
  }
  for (pos = 0; pos < strlen(buf) && pos <= 0x17d0; pos++) {
    while (buf[pos] == '%' || buf[pos] == '$' || buf[pos] == '{') {
      pos++;
      dig = buf[pos] - '0';
      if (dig >= 0 && dig <= 9)
        pos++;
      else
        dig = -1;
      code = buf[pos];
      switch (code) {
      case 'C':
        pos++;
        memset(D2WOP(woff)->text, 0, 0x80);
        D2WOP(woff)->nargs = 0;
        memset(D2WOP(woff)->args, 0, sizeof(D2WOP(woff)->args));
        d2_RemoveWindowObjects(D2WOP(woff)->id, 0);
        break;
      case 'S':
      case 's':
        if (buf[pos - 1] == '$') {
          memmove(&buf[pos + 9], &buf[pos + 1], strlen(buf) - pos);
          memset(&buf[pos - 1], ' ', 10);
          break;
        }
        gender = 0xff;
        if (buf[pos - 1] == '{') {
          pos++;
          break;
        }
        {
          pos++;
          id = va_arg(ap, intptr_t);
          if (id > 0x4800) {
            s = (char *)id;
          } else {
            s = txt_Ptrs[id];
            gender = txt_Random[id];
          }
          toklen = (dig != -1) + 2;
          if (gender != 0xff) {
            if (dig == -1)
              dig = 1;
            if (buf[pos - 1] == 's' && plural == 0)
              s = txt_Field(s, dig, 4);
            else
              s = txt_Field(s, dig, 8);
          } else if (s == 0) {
            s = txt_Ptrs[id];
          }
          if (gcase == 0) {
            if (strlen(s) + pos > 0x17cb)
              return -1;
            st = pos - toklen;
            memmove(&buf[st + strlen(s)], &buf[pos], strlen(buf) + 2 - pos);
            memcpy(&buf[st], s, strlen(s));
            pos = st;
          } else {
            /* a number right before the token (only blanks between) goes between the article and
               the word */
            for (i = pos - toklen - 1; i >= 0; i--) {
              if (isdigit(buf[i]))
                break;
              if (buf[i] != ' ') {
                i = -1;
                break;
              }
            }
            if (gcase == 1 || gcase == 2) {
              if (buf[pos - 1] == 's' && plural == 0)
                art = txt_Field(txt_Ptrs[gender + TXT_UNBESTIMMTER_ARTIKEL],
                                dig, 4);
              else
                art = txt_Field(txt_Ptrs[gender + TXT_UNBESTIMMTER_ARTIKEL],
                                dig, 8);
              if (i <= -1) {
                sprintf(tmp, "%s %s", art, s);
              } else {
                n = io_TrailingDigits(buf, i, digits1);
                sprintf(tmp, "%s %s %s", art, digits1, s);
                toklen = pos - n;
              }
              if (ls_GetLanguage() == 0 && gcase == 2)
                tmp[0] = toupper(tmp[0]);
            }
            if (gcase == 3 || gcase == 4) {
              if (buf[pos - 1] == 's' && plural == 0)
                art = txt_Field(txt_Ptrs[gender + TXT_BESTIMMTER_ARTIKEL], dig,
                                4);
              else
                art = txt_Field(txt_Ptrs[gender + TXT_BESTIMMTER_ARTIKEL], dig,
                                8);
              if (i <= -1) {
                sprintf(tmp, "%s %s", art, s);
              } else {
                n = io_TrailingDigits(buf, i, digits2);
                sprintf(tmp, "%s %s %s", art, digits2, s);
                toklen = pos - n;
              }
              if (ls_GetLanguage() == 0 && gcase == 4)
                tmp[0] = toupper(tmp[0]);
            }
            if (gcase == 5 || gcase == 6) {
              if (buf[pos - 1] == 's' && plural == 0)
                art = txt_Field(
                    txt_Ptrs[gender + TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL],
                    dig, 4);
              else
                art = txt_Field(
                    txt_Ptrs[gender + TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL],
                    dig, 8);
              if (i <= -1) {
                sprintf(tmp, "%s %s", art, s);
              } else {
                n = io_TrailingDigits(buf, i, digits3);
                sprintf(tmp, "%s %s %s", art, digits3, s);
                toklen = pos - n;
              }
              if (ls_GetLanguage() == 0 && gcase == 6)
                tmp[0] = toupper(tmp[0]);
            }
            if (strlen(tmp) + pos > 0x17cb)
              return -1;
            st = pos - toklen;
            memmove(&buf[st + strlen(tmp)], &buf[pos],
                    strlen(buf) - pos + toklen);
            memcpy(&buf[st], tmp, strlen(tmp));
            gcase = 0;
            pos = st;
          }
          plural = 0;
          break;
        }
      case 'F':
        pos++;
        break;
      case 'l':
        /* 'l' and 't' (as "%u" / "%U", "%b" / "%B", "%e" / "%E") are written out twice: VC6 merges the
           copies into one code, but each counts in the register priorities and the frame slot weights */
        argp = D2WOP(woff)->args;
        argp[D2WOP(woff)->nargs] = va_arg(ap, intptr_t);
        redraw = 1;
        D2WOP(woff)->nargs++;
        pos++;
        break;
      case 't':
        argp = D2WOP(woff)->args;
        argp[D2WOP(woff)->nargs] = va_arg(ap, intptr_t);
        redraw = 1;
        D2WOP(woff)->nargs++;
        pos++;
        break;
      case 'T':
        if (buf[pos - 1] == '%') {
          gm_FormatAmount(va_arg(ap, int), ai_OwnPlayer, tmp);
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        }
        pos++;
        break;
      case 'w':
        /* the argument is a player index: the city id (word +0x54) of its player slot picks the city
           name (the text pairs from txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME]) */
        strcpy(tmp, txt_Field(
                        txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME +
                                 ai_PlayerSlotsArr[va_arg(ap, int)].moneyGood * 2],
                        1, 8));
        memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                strlen(buf) + 1 - pos);
        memcpy(&buf[pos - 1], tmp, strlen(tmp));
        break;
      case 'i':
        c = buf[pos + 1];
        if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n' ||
            c == 't') {
          if (D2WOP(woff)->nargs > 0x40) {
            err_Message("io_Text(): too many icons before redraw!");
            pos += 2;
            break;
          }
          argp = D2WOP(woff)->args;
          argp[D2WOP(woff)->nargs] = -1;
          if (buf[pos + 1] == 'a') {
            if (d2_WinsTbl[d2_LastWindow].font == 0x53 ||
                d2_WinsTbl[d2_LastWindow].font == 0x55) {
              argp = D2WOP(woff)->args;
              argp[D2WOP(woff)->nargs] = -1;
            } else {
              argp = D2WOP(woff)->args;
              argp[D2WOP(woff)->nargs] = -1;
            }
          } else if (buf[pos + 1] == 'n') {
            if (d2_WinsTbl[d2_LastWindow].font == 0x53 ||
                d2_WinsTbl[d2_LastWindow].font == 0x55) {
              argp = D2WOP(woff)->args;
              argp[D2WOP(woff)->nargs] = -1;
            } else {
              argp = D2WOP(woff)->args;
              argp[D2WOP(woff)->nargs] = -1;
            }
          } else if (buf[pos + 1] == 't') {
            if (d2_WinsTbl[d2_LastWindow].font == 0x53 ||
                d2_WinsTbl[d2_LastWindow].font == 0x55) {
              argp = D2WOP(woff)->args;
#ifdef DCP_TARGET_tl
              argp[D2WOP(woff)->nargs] = 2; /* tl:0x504816 */
#else
              argp[D2WOP(woff)->nargs] = 0;
#endif
            } else {
              argp = D2WOP(woff)->args;
              argp[D2WOP(woff)->nargs] = 5;
            }
          } else {
            argp = D2WOP(woff)->args;
            argp[D2WOP(woff)->nargs] = va_arg(ap, int);
          }
          redraw = 1;
          D2WOP(woff)->nargs++;
          pos += 2;
          break;
        }
        if (dig != -1) {
          /* zero padded to dig places, then the dots: tmp -> fmtbuf backwards (n reads, i writes: n is
             the same variable as the digit run of "%s", which decides its frame slot) */
          itoa(dig, num, 10);
          strcpy(fmtbuf, "%0");
          strcat(fmtbuf, num);
          strcat(fmtbuf, "i");
          v = va_arg(ap, int);
          if (v > 1 || v == 0)
            plural = 2;
          sprintf(tmp, fmtbuf, v);
          cnt = -1;
          len = strlen(tmp) / 3 + strlen(tmp);
          i = len;
          for (n = strlen(tmp); n >= 0; n--) {
            fmtbuf[i--] = tmp[n];
            if (n != 0 && cnt > 0 && (cnt + 1) % 3 == 0)
              fmtbuf[i--] = '.';
            cnt++;
          }
          fmtbuf[len] = 0;
          memmove(&buf[pos + strlen(fmtbuf) - 3], &buf[pos],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 2], fmtbuf, strlen(fmtbuf));
        } else {
          /* the digits into fmtbuf, then with the dots: fmtbuf -> tmp backwards */
          v = va_arg(ap, int);
          if (v > 1 || v == 0)
            plural = 2;
          sprintf(fmtbuf, "%i", v);
          cnt = -1;
          len = (strlen(fmtbuf) - 1) / 3 + strlen(fmtbuf);
          i = len;
          for (n = strlen(fmtbuf); n >= 0; n--) {
            tmp[i--] = fmtbuf[n];
            if (n != 0 && cnt > 0 && (cnt + 1) % 3 == 0)
              tmp[i--] = '.';
            cnt++;
          }
          tmp[len] = 0;
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        }
        break;
      case 'I':
        if (dig != -1) {
          v = va_arg(ap, int);
          sprintf(fmtbuf, "%0%ii", dig);
          sprintf(tmp, fmtbuf, v);
          memmove(&buf[pos + strlen(tmp) - 3], &buf[pos],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 2], tmp, strlen(tmp));
        } else {
          sprintf(tmp, "%i", va_arg(ap, int));
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        }
        break;
      case 'f':
        /* "%f<p>" / "%<w>f<p>": p decimals (1 .. 8, else 2), w the zero padded width */
        k = buf[pos + 1] - '0';
        if (k > 0 && k < 9)
          pos++;
        else
          k = 2;
        if (dig != -1) {
          itoa(dig, num, 10);
          strcpy(fmtbuf, "%0");
          strcat(fmtbuf, num);
          itoa(k, num, 10);
          strcat(fmtbuf, ".");
          strcat(fmtbuf, num);
          strcat(fmtbuf, "f");
          sprintf(tmp, fmtbuf, va_arg(ap, double));
          if (strlen(tmp) + pos > 0x17cb)
            return -1;
          pos++;
          p = &buf[pos - (k != -1) - 2];
          memmove(p + strlen(tmp), &buf[pos], strlen(buf) + 1 - pos);
          memcpy(p, tmp, strlen(tmp));
        } else {
          itoa(k, num, 10);
          strcpy(fmtbuf, "%.");
          strcat(fmtbuf, num);
          strcat(fmtbuf, "f");
          sprintf(tmp, fmtbuf, va_arg(ap, double));
          if (strlen(tmp) + pos > 0x17cb)
            return -1;
          pos++;
          p = &buf[pos - (k != -1) - 2];
          memmove(p + strlen(tmp), &buf[pos], strlen(buf) + 1 - pos);
          memcpy(p, tmp, strlen(tmp));
        }
        break;
      case 'v':
        pos++;
        if (buf[pos] == 'v')
          va_arg(ap, int);
        break;
      case 'm':
        pos++;
        redraw = 1;
        if (buf[pos] == 't') {
          argp = D2WOP(woff)->args;
          argp[D2WOP(woff)->nargs] = va_arg(ap, int);
          D2WOP(woff)->nargs++;
          argp = D2WOP(woff)->args;
          argp[D2WOP(woff)->nargs] = va_arg(ap, int);
          D2WOP(woff)->nargs++;
          pos++;
        } else if (buf[pos] == 'b') {
          argp = D2WOP(woff)->args;
          argp[D2WOP(woff)->nargs] = -1;
          D2WOP(woff)->nargs++;
          pos++;
        } else {
          argp = D2WOP(woff)->args;
          argp[D2WOP(woff)->nargs] = -1;
          D2WOP(woff)->nargs++;
        }
        break;
      case 'X':
        buf[pos - 1] = ' ';
        drawall = 1;
        buf[pos] = ' ';
        pos++;
        break;
      case 'W':
        /* "%<view>W<n>": the text so far goes to the window, the rest stays in buf */
        if (dig == -1)
          dig = 0;
        k = buf[pos + 1] - '0';
        if (k <= 0 || k >= 9)
          k = -1;
        wtext = d2_WinsTbl[d2_LastWindow].text;
        if (strlen(wtext) + strlen(buf) < 0x17cf) {
          strncat(wtext, buf, pos);
          strcat(d2_WinsTbl[d2_LastWindow].text, " ");
          d2_WinsTbl[d2_LastWindow].drawFrames = 2;
        }
        memmove(buf, &buf[pos + 2], strlen(buf) - pos);
        buf[strlen(buf) - pos] = 0;
        d2_SetForm(dig, k);
        if (k != -1)
          pos += 2;
        else
          pos++;
        break;
      case 'u':
        gcase = 1;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
        pos = st - 1;
        break;
      case 'U':
        gcase = 2;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
        pos = st - 1;
        break;
      case 'b':
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        if (buf[st] == '%') {
          gcase = 3;
          memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
          pos = st - 1;
        } else
          pos++;
        break;
      case 'B':
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        if (buf[st] == '%') {
          gcase = 4;
          memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
          pos = st - 1;
        } else
          pos++;
        break;
      case 'e':
        gcase = 5;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        if (buf[pos + 1] != ' ') {
          st = pos - toklen;
          memmove(&buf[st], &buf[pos + 2], strlen(buf) + 2 - pos);
        } else {
          st = pos - toklen;
          memmove(&buf[st], &buf[pos + 1], strlen(buf) + 2 - pos);
        }
        pos = st - 1;
        break;
      case 'E':
        gcase = 6;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        if (buf[pos + 1] != ' ') {
          st = pos - toklen;
          memmove(&buf[st], &buf[pos + 2], strlen(buf) + 2 - pos);
        } else {
          st = pos - toklen;
          memmove(&buf[st], &buf[pos + 1], strlen(buf) + 2 - pos);
        }
        pos = st - 1;
        break;
      case 'N':
        /* "%<case>N<kind>" */
        pos++;
        if (dig != -1 && buf[pos - 3] == '%' && buf[pos - 2] != '$') {
          io_CharacterName(va_arg(ap, int), dig, buf[pos] - '0', tmp);
          memmove(&buf[pos - 4 + strlen(tmp)], &buf[pos],
                  strlen(buf) + 2 - pos);
          memcpy(&buf[pos - 3], tmp, strlen(tmp));
        }
        break;
      case 'a':
        /* a number (the call sites pass an int: main_EndRound's "$LRunden APs:$R+%a$A") */
        if (buf[pos - 1] == '%') {
          sprintf(tmp, "%i%c", va_arg(ap, int), 0x14);
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        } else {
          sprintf(tmp, "%c", 0x14);
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        }
        break;
      case 'r':
        /* "{r<group><n>}": a random one of the n texts of txt_Random group 9 + group from this text on */
        if (code == 'r') {
          grp = 0;
          memset(rnum, 0, sizeof(rnum));
          v = buf[pos + 1] - '1';
          if (v >= 0 && v <= 9)
            grp = v + 9;
          len = pos + 3;
          while (isdigit(buf[len++]))
            ;
          len = len - 4 - pos;
          strncpy(rnum, &buf[pos + 3], len);
          n = atoi(rnum);
          for (i = (int)fmt; i < txt_Count; i++) {
            if (txt_Random[i] == grp)
              break;
          }
          if (i < txt_Count) {
            rtext = txt_Ptrs[i + util_Random(n)];
            if (rtext != 0) {
              memmove(&buf[pos - len + strlen(rtext) - 5], &buf[pos],
                      strlen(buf) + len - pos + 5);
              memcpy(&buf[pos - 1], rtext, strlen(rtext));
            }
            break;
          }
          err_Message("io_Text(): Missing Random-Text (e.g. {r1})...");
        }
        break;
      case 'D':
        gm_ClockToDate(va_arg(ap, struct AITIME *), &date);
        sprintf(tmp, "%s %i", txt_Ptrs[TXT_JAHRESZEITEN + gm_Season(&date)],
                date.year);
        memmove(&buf[pos + strlen(tmp) - 2], &buf[pos], strlen(buf) + 2 - pos);
        memcpy(&buf[pos - 1], tmp, strlen(tmp));
        break;
      case 'G':
        /* the argument is a good record: its byte 0 is the good (the text pairs from 0x48e), +5 a
           variant name */
        pos++;
        good = va_arg(ap, unsigned char *);
        id = good[0] * 0xe + TXT_GEB_KEIN_GEBAEUDE_NAME;
        if (id > 0x4800) {
          s = (char *)id;
        } else {
          s = txt_Ptrs[id];
          gender = txt_Random[id];
        }
        if (dig != -1) {
          s = txt_Field(s, dig, 4);
          pos--;
        }
        if (s == 0)
          s = txt_Ptrs[id];
        if (good[5] != 0)
          sprintf(goodname, "%s >%s<", s, good + 5);
        else
          strcpy(goodname, s);
        if (gcase == 0) {
          if (strlen(goodname) + pos > 0x17cb)
            return -1;
          if (dig != -1)
            memmove(&buf[pos + strlen(goodname) - 3], &buf[pos],
                    strlen(buf) + 2 - pos);
          else
            memmove(&buf[pos + strlen(goodname) - 2], &buf[pos],
                    strlen(buf) + 2 - pos);
          memcpy(&buf[pos - 2], goodname, strlen(goodname));
          pos -= 2;
          break;
        }
        if (gcase == 1 || gcase == 2) {
          art = txt_Field(txt_Ptrs[gender + TXT_UNBESTIMMTER_ARTIKEL], dig, 4);
          sprintf(tmp, "%s %s", art, goodname);
          if (ls_GetLanguage() == 0 && gcase == 2)
            tmp[0] = toupper(tmp[0]);
        }
        if (gcase == 3 || gcase == 4) {
          art = txt_Field(txt_Ptrs[gender + TXT_BESTIMMTER_ARTIKEL], dig, 4);
          sprintf(tmp, "%s %s", art, goodname);
          if (ls_GetLanguage() == 0 && gcase == 4)
            tmp[0] = toupper(tmp[0]);
        }
        if (gcase == 5 || gcase == 6) {
          art = txt_Field(
              txt_Ptrs[gender + TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL], dig, 4);
          sprintf(tmp, "%s %s", art, goodname);
          if (ls_GetLanguage() == 0 && gcase == 6)
            tmp[0] = toupper(tmp[0]);
        }
        if (strlen(tmp) + pos > 0x17cb)
          return -1;
        if (dig != -1)
          memmove(&buf[pos + strlen(tmp) - 3], &buf[pos],
                  strlen(buf) + 2 - pos);
        else
          memmove(&buf[pos + strlen(tmp) - 2], &buf[pos],
                  strlen(buf) + 2 - pos);
        memcpy(&buf[pos - 2], tmp, strlen(tmp));
        gcase = 0;
        pos -= 2;
        break;
      case '%':
        buf[pos - 1] = 0x16;
        memmove(&buf[pos], &buf[pos + 1], strlen(buf) + 1 - pos);
        break;
      }
    }
  }
  if (strlen(d2_WinsTbl[d2_LastWindow].text) + strlen(buf) > 0x17cf)
    return -1;
  strcat(d2_WinsTbl[d2_LastWindow].text, buf);
  d2_WinsTbl[d2_LastWindow].drawFrames = 2;
  ret = d2_WinsTbl[d2_LastWindow].nobjs;
  if (redraw && !drawall) {
    saved = d2_LayoutMode;
    d2_LayoutMode = 1;
    ctrl = d2_Objs_ptr[d2_WinsTbl[d2_LastWindow].parent].buf;
    if (ctrl != 0) {
      if (ctrl->loaded != 0)
        d2_RedrawView(ctrl->id);
      else
        d2_DrawWindow(d2_LastWindow, d2_ScreenSurf);
    } else {
      d2_DrawWindow(d2_LastWindow, d2_ScreenSurf);
    }
    d2_LayoutMode = saved;
    return ret;
  }
  if (drawall)
    d2_DrawAll();
  return ret;
}
/* 0x5176d0, the text engine of io_PrintText into the buffer out instead of a window: expands the text id0 (an id of txt_Ptrs below 0x4800, else a literal) with the arguments of its tokens and copies the result to out (nothing when the texts are not loaded or the text is missing / too long). Its own token set: "%s" / "%S" a text id (or string) in its grammar field dig, with the article of "%u" / "%U" / "%b" / "%B" / "%e" / "%E" (gcase 1 .. 6) and a number before the token moved between them, "%G" a good's name (and ">variant<"), "%N" a character name, "%T" an amount, "%D" a clock as "<season> <year>", "%I" a number with a '.' between the thousands ("%NI" zero padded; negative numbers keep their sign), "%i" a number without dots ("%Ni" zero padded), "%f" a double ("%Nf<p>", p decimals, default none), "%a" a number followed by 0x14, "%w" the city name of a player, "{r<group><n>}" a random text of the group, "%v" / "%vv" skips an argument, "%%" the char 0x16, "$C" clears out. A count other than 1 ("%i" / "%I") makes the next "%s" plural. The window tokens "%ii" / "%ic" / "%ib" / "%ia" / "%in" are skipped without their argument; every other command stays in the text. */
void txt_Format(char *out, intptr_t id0, ...) {
  char buf[0x17d0]; /* the text being expanded */
  char tmp[0x17d0]; /* the substitution */
  char fmtbuf
      [0x20]; /* a sprintf format built at run time, or the plain digits of "%I" */
  char num[0x20];  /* _itoa digits */
  GMDATE date;     /* gm_ClockToDate's calendar record */
  char rnum[0x20]; /* the count of a "{r}" token */
  char goodname[0x80];
  char digits1[0x40], digits2[0x40],
      digits3[0x40]; /* "%s": the number before the token */
  char digits4[0x40], digits5[0x40],
      digits6[0x40]; /* "%G": the number before the token */
  char sign[0x100];  /* "%I": the grouped number with its sign */
  va_list ap;
  int pos, dig, st, toklen, i, k, n, len, v;
  intptr_t id; /* a text id, or the address of a string (above 0x4800) */
  int gcase, gender, plural, prec;
  char code, c;
  char *s, *art, *p;
  unsigned char *good;

  gcase = 0;
  gender = 0;
  plural = 0;
  if (txt_LoadVal == 0)
    return;
  va_start(ap, id0);
  memset(buf, 0, sizeof(buf));
  if (id0 < 0x4800) {
    s = txt_Ptrs[id0];
    if (s == 0)
      return;
    if (strlen(s) > 0x17c0)
      return;
    strncpy(buf, s, 0x17c0);
  } else {
    strcpy(buf, (char *)id0);
  }
  for (pos = 0; pos < strlen(buf) && pos <= 0x17d0; pos++) {
    while (buf[pos] == '%' || buf[pos] == '$' || buf[pos] == '{') {
      pos++;
      dig = buf[pos] - '0';
      if (dig >= 0) {
        if (dig <= 9)
          pos++;
        else
          dig = -1;
      } else
        dig = -1;
      code = buf[pos];
      switch (code) {
      case 'C':
        pos++;
        memset(out, 0, 0x80);
        break;
      case 'S':
      case 's':
        pos++;
        id = va_arg(ap, intptr_t);
        if (id > 0x4800) {
          s = (char *)id;
        } else {
          gender = txt_Random[id];
          s = txt_Ptrs[id];
        }
        toklen = (dig != -1) + 2;
        if (gender != 0xff) {
          if (dig == -1)
            dig = 1;
          if (buf[pos - 1] == 's' && plural == 0)
            s = txt_Field(s, dig, 4);
          else
            s = txt_Field(s, dig, 8);
        } else if (s == 0) {
          s = txt_Ptrs[id];
        }
        if (gcase == 0) {
          if (strlen(s) + pos > 0x17cb)
            return;
          st = pos - toklen;
          memmove(&buf[st + strlen(s)], &buf[pos], strlen(buf) + 2 - pos);
          memcpy(&buf[st], s, strlen(s));
          pos = st;
        } else {
          /* a number right before the token (only blanks between) goes between the article and the word */
          for (i = pos - toklen - 1; i >= 0; i--) {
            if (isdigit(buf[i]))
              break;
            if (buf[i] != ' ') {
              i = -1;
              break;
            }
          }
          if (gcase == 1 || gcase == 2) {
            if (buf[pos - 1] == 's' && plural == 0)
              art =
                  txt_Field(txt_Ptrs[gender + TXT_UNBESTIMMTER_ARTIKEL], dig, 4);
            else
              art =
                  txt_Field(txt_Ptrs[gender + TXT_UNBESTIMMTER_ARTIKEL], dig, 8);
            if (i <= -1) {
              sprintf(tmp, "%s %s", art, s);
            } else {
              n = io_TrailingDigits(buf, i, digits1);
              sprintf(tmp, "%s %s %s", art, digits1, s);
              toklen = pos - n;
            }
            if (ls_GetLanguage() == 0 && gcase == 2)
              tmp[0] = toupper(tmp[0]);
          }
          if (gcase == 3 || gcase == 4) {
            if (buf[pos - 1] == 's' && plural == 0)
              art = txt_Field(txt_Ptrs[gender + TXT_BESTIMMTER_ARTIKEL], dig, 4);
            else
              art = txt_Field(txt_Ptrs[gender + TXT_BESTIMMTER_ARTIKEL], dig, 8);
            if (i <= -1) {
              sprintf(tmp, "%s %s", art, s);
            } else {
              n = io_TrailingDigits(buf, i, digits2);
              sprintf(tmp, "%s %s %s", art, digits2, s);
              toklen = pos - n;
            }
            if (ls_GetLanguage() == 0 && gcase == 4)
              tmp[0] = toupper(tmp[0]);
          }
          if (gcase == 5 || gcase == 6) {
            if (buf[pos - 1] == 's' && plural == 0)
              art = txt_Field(
                  txt_Ptrs[gender + TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL], dig,
                  4);
            else
              art = txt_Field(
                  txt_Ptrs[gender + TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL], dig,
                  8);
            if (i <= -1) {
              sprintf(tmp, "%s %s", art, s);
            } else {
              n = io_TrailingDigits(buf, i, digits3);
              sprintf(tmp, "%s %s %s", art, digits3, s);
              toklen = pos - n;
            }
            if (ls_GetLanguage() == 0 && gcase == 6)
              tmp[0] = toupper(tmp[0]);
          }
          if (strlen(tmp) + pos > 0x17cb)
            return;
          st = pos - toklen;
          memmove(&buf[st + strlen(tmp)], &buf[pos], strlen(buf) + 2 - pos);
          memcpy(&buf[st], tmp, strlen(tmp));
          gcase = 0;
          plural = 0;
          pos = st;
        }
        break;
      case 'i':
        c = buf[pos + 1];
        if (c == 'i' || c == 'c' || c == 'b' || c == 'a' || c == 'n') {
          /* a window token of io_PrintText: no window here */
          pos += 2;
          break;
        }
        if (dig != -1) {
          v = va_arg(ap, int);
          if (v > 1 || v == 0)
            plural = 1;
          sprintf(
              fmtbuf, "%0%ii",
              dig); /* as the original: "%0%" is a '%', the format becomes "%ii" */
          sprintf(tmp, fmtbuf, v);
          memmove(&buf[pos + strlen(tmp) - 3], &buf[pos],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 2], tmp, strlen(tmp));
        } else {
          v = va_arg(ap, int);
          if (v > 1 || v == 0)
            plural = 1;
          sprintf(tmp, "%i", v);
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        }
        continue;
      case 'I':
        if (dig != -1) {
          /* zero padded to dig places, then the dots: tmp -> fmtbuf backwards */
          itoa(dig, num, 10);
          strcpy(fmtbuf, "%0");
          strcat(fmtbuf, num);
          strcat(fmtbuf, "i");
          v = va_arg(ap, int);
          if (v > 1 || v == 0)
            plural = 1;
          sprintf(tmp, fmtbuf, v);
          k = -1;
          len = strlen(tmp) / 3 + strlen(tmp);
          n = len;
          for (i = strlen(tmp); i >= 0; i--) {
            fmtbuf[n--] = tmp[i];
            if (i != 0 && k > 0 && (k + 1) % 3 == 0)
              fmtbuf[n--] = '.';
            k++;
          }
          fmtbuf[len] = 0;
          memmove(&buf[pos + strlen(fmtbuf) - 3], &buf[pos],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 2], fmtbuf, strlen(fmtbuf));
        } else {
          /* the digits of |v| into fmtbuf, then with the dots: fmtbuf -> tmp backwards, the sign in
             front */
          v = va_arg(ap, int);
          if (v > 1 || v == 0)
            plural = 1;
          /* @original: k / len written in both arms (VC6 cross-jumps them back into one copy): the strlen
             code makes each arm use every register, so the arms stay out of v's bulk-split region and
             reload v from its slot */
          if (v < 0) {
            sprintf(fmtbuf, "%i", -v);
            k = -1;
            len = (strlen(fmtbuf) - 1) / 3 + strlen(fmtbuf);
          } else {
            sprintf(fmtbuf, "%i", v);
            k = -1;
            len = (strlen(fmtbuf) - 1) / 3 + strlen(fmtbuf);
          }
          n = len;
          for (i = strlen(fmtbuf); i >= 0; i--) {
            tmp[n--] = fmtbuf[i];
            if (i != 0 && k > 0 && (k + 1) % 3 == 0)
              tmp[n--] = '.';
            k++;
          }
          if (v >= 0) {
            tmp[len] = 0;
            strcpy(sign, tmp);
          } else {
            tmp[len] = 0;
            strcpy(sign + 1, tmp);
            sign[0] = '-';
          }
          memmove(&buf[pos - 1 + strlen(sign)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], sign, strlen(sign));
        }
        break;
      case 'T':
        if (buf[pos - 1] == '%') {
          gm_FormatAmount(va_arg(ap, int), ai_OwnPlayer, tmp);
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        }
        break;
      case 'w':
        /* the argument is a player index: the city id (word +0x54) of its player slot picks the city
           name (the text pairs from txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME]) */
        strcpy(tmp, txt_Field(
                        txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME +
                                 ai_PlayerSlotsArr[va_arg(ap, int)].moneyGood * 2],
                        1, 8));
        memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                strlen(buf) + 1 - pos);
        memcpy(&buf[pos - 1], tmp, strlen(tmp));
        break;
      case 'f':
        /* "%f<p>" / "%<w>f<p>": p decimals (1 .. 8, else 0), w the zero padded width */
        prec = buf[pos + 1] - '0';
        if (prec > 0 && prec < 9)
          pos++;
        else
          prec = 0;
        if (dig != -1) {
          itoa(dig, num, 10);
          strcpy(fmtbuf, "%0");
          strcat(fmtbuf, num);
          itoa(prec, num, 10);
          strcat(fmtbuf, ".");
          strcat(fmtbuf, num);
          strcat(fmtbuf, "f");
          /* @original: the parenthesised va_arg adds one scheduling node, so the block's 81-node cut
             falls before sprintf's add esp, which then sinks behind the next strlen's setup */
          sprintf(tmp, fmtbuf, (va_arg(ap, double)));
          if (strlen(tmp) + pos > 0x17cb)
            return;
          pos++;
          memmove(&buf[pos - 4 + strlen(tmp)], &buf[pos],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 4], tmp, strlen(tmp));
        } else {
          itoa(prec, num, 10);
          strcpy(fmtbuf, "%.");
          strcat(fmtbuf, num);
          strcat(fmtbuf, "f");
          sprintf(tmp, fmtbuf, va_arg(ap, double));
          if (strlen(tmp) + pos > 0x17cb)
            return;
          pos++;
          memmove(&buf[pos - 3 + strlen(tmp)], &buf[pos],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 3], tmp, strlen(tmp));
        }
        break;
      case 'v':
        pos++;
        if (buf[pos] == 'v')
          va_arg(ap, int);
        break;
      case 'F':
        pos++;
        break;
      case 'u':
        gcase = 1;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
        pos = st - 1;
        break;
      case 'U':
        gcase = 2;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
        pos = st - 1;
        break;
      case 'b':
        gcase = 3;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
        pos = st - 1;
        break;
      case 'B':
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        if (buf[st] == '%') {
          gcase = 4;
          memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
          pos = st - 1;
        } else
          pos++;
        break;
      case 'e':
        gcase = 5;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
        pos = st - 1;
        break;
      case 'E':
        gcase = 6;
        if (dig != -1)
          toklen = 2;
        else
          toklen = 1;
        st = pos - toklen;
        memmove(&buf[st], &buf[pos + 1], strlen(buf) - pos);
        pos = st - 1;
        break;
      case 'N':
        /* "%<case>N<kind>" */
        pos++;
        if (dig != -1 && buf[pos - 3] == '%' && buf[pos - 2] != '$') {
          io_CharacterName(va_arg(ap, int), dig, buf[pos] - '0', tmp);
          memmove(&buf[pos - 4 + strlen(tmp)], &buf[pos],
                  strlen(buf) + 2 - pos);
          memcpy(&buf[pos - 3], tmp, strlen(tmp));
        }
        break;
      case 'a':
        if (buf[pos - 1] == '%') {
          sprintf(tmp, "%i%c", va_arg(ap, int), 0x14);
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        } else {
          sprintf(tmp, "%c", 0x14);
          memmove(&buf[pos - 1 + strlen(tmp)], &buf[pos + 1],
                  strlen(buf) + 1 - pos);
          memcpy(&buf[pos - 1], tmp, strlen(tmp));
        }
        break;
      case 'D':
        gm_ClockToDate(va_arg(ap, struct AITIME *), &date);
        sprintf(tmp, "%s %i", txt_Ptrs[TXT_JAHRESZEITEN + gm_Season(&date)],
                date.year);
        memmove(&buf[pos + strlen(tmp) - 2], &buf[pos], strlen(buf) + 2 - pos);
        memcpy(&buf[pos - 1], tmp, strlen(tmp));
        break;
      case 'G':
        /* the argument is a good record: its byte 0 is the good (the text pairs from 0x48e), +5 a
           variant name */
        pos++;
        good = va_arg(ap, unsigned char *);
        id = good[0] * 0xe + TXT_GEB_KEIN_GEBAEUDE_NAME;
        if (id > 0x4800) {
          s = (char *)id;
        } else {
          s = txt_Ptrs[id];
          gender = txt_Random[id];
        }
        if (dig == -1) {
          toklen = 2;
          dig = 1;
        } else {
          toklen = 3;
        }
        s = txt_Field(s, dig, 4);
        if (s == 0)
          s = txt_Ptrs[id];
        if (good[5] != 0)
          sprintf(goodname, "%s >%s<", s, good + 5);
        else
          strcpy(goodname, s);
        if (gcase == 0) {
          if (strlen(goodname) + pos > 0x17cb)
            return;
          st = pos - toklen;
          memmove(&buf[st + strlen(goodname)], &buf[pos],
                  strlen(buf) + 2 - pos);
          memcpy(&buf[st], goodname, strlen(goodname));
          pos = st;
        } else {
          for (i = pos - toklen - 1; i >= 0; i--) {
            if (isdigit(buf[i]))
              break;
            if (buf[i] != ' ') {
              i = -1;
              break;
            }
          }
          if (gcase == 1 || gcase == 2) {
            art = txt_Field(txt_Ptrs[gender + TXT_UNBESTIMMTER_ARTIKEL], dig, 4);
            if (i <= -1) {
              sprintf(tmp, "%s %s", art, goodname);
            } else {
              n = io_TrailingDigits(buf, i, digits4);
              sprintf(tmp, "%s %s %s", art, digits4, goodname);
              toklen = pos - n;
            }
            if (ls_GetLanguage() == 0 && gcase == 2)
              tmp[0] = toupper(tmp[0]);
          }
          if (gcase == 3 || gcase == 4) {
            art = txt_Field(txt_Ptrs[gender + TXT_BESTIMMTER_ARTIKEL], dig, 4);
            if (i <= -1) {
              sprintf(tmp, "%s %s", art, goodname);
            } else {
              n = io_TrailingDigits(buf, i, digits5);
              sprintf(tmp, "%s %s %s", art, digits5, goodname);
              toklen = pos - n;
            }
            if (ls_GetLanguage() == 0 && gcase == 4)
              tmp[0] = toupper(tmp[0]);
          }
          if (gcase == 5 || gcase == 6) {
            art = txt_Field(
                txt_Ptrs[gender + TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL], dig, 4);
            if (i <= -1) {
              sprintf(tmp, "%s %s", art, goodname);
            } else {
              n = io_TrailingDigits(buf, i, digits6);
              sprintf(tmp, "%s %s %s", art, digits6, goodname);
              toklen = pos - n;
            }
            if (ls_GetLanguage() == 0 && gcase == 6)
              tmp[0] = toupper(tmp[0]);
          }
          if (strlen(tmp) + pos > 0x17cb)
            return;
          st = pos - toklen;
          memmove(&buf[st + strlen(tmp)], &buf[pos], strlen(buf) + 2 - pos);
          memcpy(&buf[st], tmp, strlen(tmp));
          gcase = 0;
          pos = st;
        }
        break;
      case 'r':
        /* "{r<group><n>}": a random one of the n texts of txt_Random group 9 + group from this text on */
        if (code == 'r') {
          k = 0;
          memset(rnum, 0, sizeof(rnum));
          v = buf[pos + 1] - '1';
          if (v >= 0 && v <= 9)
            k = v + 9;
          len = pos + 3;
          while (isdigit(buf[len++]))
            ;
          len = len - 4 - pos;
          strncpy(rnum, &buf[pos + 3], len);
          n = atoi(rnum);
          for (i = id0; i < txt_Count; i++) {
            if (txt_Random[i] == k)
              break;
          }
          if (i < txt_Count) {
            p = txt_Ptrs[i + util_Random(n)];
            if (p != 0) {
              memmove(&buf[pos - len + strlen(p) - 5], &buf[pos],
                      strlen(buf) + len - pos + 5);
              memcpy(&buf[pos - 1], p, strlen(p));
            }
          } else
            err_Message("io_Text(): Missing Random-Text (e.g. {r1})...");
        }
        break;
      case '%':
        buf[pos - 1] = 0x16;
        memmove(&buf[pos], &buf[pos + 1], strlen(buf) + 1 - pos);
        break;
      }
    }
  }
  strcpy(out, buf);
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 36's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after txt_Format, the unit's last
   function) are ours, the minimum that has the fitted key (256, 24):
   35 stores through p, 24 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_io_text_1(int *p, int a) {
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
  p[14] = a;
  p[15] = a;
  p[16] = a;
  p[17] = a;
  p[18] = a;
  p[19] = a;
  p[20] = a;
  p[21] = a;
  p[22] = a;
  p[23] = a;
  p[24] = a;
  p[25] = a;
  p[26] = a;
  p[27] = a;
  p[28] = a;
  p[29] = a;
  p[30] = a;
  p[31] = a;
  p[32] = a;
  p[33] = a;
  p[34] = a;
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
  gm_GoodBld[16] = a;
  gm_GoodBld[17] = a;
  gm_GoodBld[18] = a;
  gm_GoodBld[19] = a;
  gm_GoodBld[20] = a;
  gm_GoodBld[21] = a;
  gm_GoodBld[22] = a;
  gm_GoodBld[23] = a;
}
/* removed by /OPT:REF, not in the image: one of round 36's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after txt_Format, the unit's last
   function) are ours, the minimum that has the fitted key (32, 1):
   2 stores through p, 1 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_io_text_2(int *p, int a) {
  p[0] = a;
  p[1] = a;
  gm_GoodBld[0] = a;
}
#endif
