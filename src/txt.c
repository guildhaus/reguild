/* txt.c -- original file name unknown ("txt_ParseRandomText", "txt_OpenText" strings).
   Text definition files: a definition file includes several text files whose lines are split into
   key/text fields and copied into one text pool. Extent in GildeGold.exe (inferred): starts at 0x42c3b0
   after the mss32 import thunk that ends sfx.c. Functions are kept in their original order.
   Names are ours except the two leaked ones.
   unit of rea 8cef7d5b (src/game/txt.c); boundaries in decl/text.dcl */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "txt.h"
#include "err.h"
#include "io_text.h"
#include "mem.h"
#include "vfs.h"
#include "d2.h"

/* 0x42c3b0, returns the n-th of the NUL-separated fields at p. */
char *txt_Field(char *p, int n, char type) {
  int i = 0;
  char *s = p;
  char *res;
  int k;

  if (type == 8) {
    n += 4;
    res = p;
  }
  while (i < n - 1) {
    k = 0;
    while (s[k++])
      ;
    s = s + k - 1;
    if (!s)
      goto ret_p;
    s++;
    i++;
    if (i == 4)
      res = s;
    if (i == 6 && *s)
      res = s;
  }
  if (!*s) {
    if (type == 4) {
    ret_p:
      return p;
    }
    if (type == 8)
      s = res;
  }
  return s;
}
/* 0x42c430, returns the first non-space character of s, or NULL when s is empty or all spaces */

char *txt_SkipSpaces(char *s) {
  int i;

  for (i = 0; i < strlen(s);)
    if (s[i++] != ' ')
      break;
  if (i == strlen(s))
    return NULL;
  return &s[i - 1];
}
/* 0x42c480, truncates s before its trailing spaces (the last character is left alone) */

void txt_TrimRight(char *s) {
  int i = strlen(s) - 1;

  if (s[i] == ' ' && i > 0) {
    while (i > 0) {
      if (s[i] != ' ') {
        s[i + 1] = 0;
        return;
      }
      i--;
    }
  }
}
/* unlinked, removed by /OPT:REF: the first user of "gb_" (the first string of txt's run; its first surviving user
   is amt_ai) and of fgets (LIBC's fgets.obj, loaded before txt's strncmp): counts the building texts ("gb_" keys)
   of a text file */

int txt_CountBuildingTexts(char *file) {
  FILE *f;
  char line[0x200];
  char *p;
  int n;

  f = fopen(file, "rt");
  if (f == NULL)
    return 0;
  n = 0;
  while (fgets(line, sizeof(line), f) != NULL) {
    p = txt_SkipSpaces(line);
    if (p != NULL && !memcmp(p, "gb_", 3))
      n++;
  }
  fclose(f);
  return n;
}
/* 0x42c4b0, one line of a text file: "(m|w|s)", then up to four texts of the form
   prefix[alt1/alt2]suffix (or prefix[alt1]alt2]suffix); appends both variants of each to the pool. */

int txt_ParseLine(char *line, int group) {
  unsigned char i;
  unsigned char mode;
  char suffix[128];
  char alt2[128];
  char alt1[128];
  char prefix[128];
  char tmp[256];
  char out1[4][160];
  char out2[4][160];
  char *p;
  char *q;
  char *r;
  int k;

  memset(out1, 0, sizeof(out1));
  memset(out2, 0, sizeof(out2));
  memset(alt1, 0, sizeof(alt1));
  memset(alt2, 0, sizeof(alt2));
  mode = 0;
  i = 0;
  suffix[0] = 0;
  prefix[0] = 0;
  p = strtok(line, ",\";\n");
  while (p) {
    if (i == 0) {
      strcpy(tmp, p);
      p = txt_SkipSpaces(tmp);
      txt_TrimRight(p);
      if (!strcmpi(p, "(m)"))
        mode = 0;
      else if (!strcmpi(p, "(w)"))
        mode = 1;
      else if (!strcmpi(p, "(s)"))
        mode = 2;
    } else {
      p = txt_SkipSpaces(p);
      if (p) {
        txt_TrimRight(p);
        q = strchr(p, '[');
        if (!q)
          strcpy(prefix, p);
        else {
          if (q != p) {
            memset(prefix, 0, sizeof(prefix));
            strncpy(prefix, p, q - p);
          }
          r = strchr(q, '/');
          if (r) {
            memset(alt1, 0, sizeof(alt1));
            q++;
            strncpy(alt1, q, r - q - 1);
            q = strchr(r, ']');
            if (!q)
              return 0;
            memset(alt2, 0, sizeof(alt2));
            r++;
            strncpy(alt2, r, q - r - 1);
            if (strlen(q + 1)) {
              memset(suffix, 0, sizeof(suffix));
              strcpy(suffix, q + 1);
            }
          } else {
            r = strchr(q, ']');
            if (!r)
              return 0;
            q++;
            memset(alt1, 0, sizeof(alt1));
            strncpy(alt1, q, r - q - 1);
            memset(alt2, 0, sizeof(alt2));
            q++;
            strncpy(alt2, q, r - q - 1);
            if (strlen(r + 1)) {
              memset(suffix, 0, sizeof(suffix));
              strcpy(suffix, r + 1);
            }
          }
        }
        sprintf(out1[i - 1], "%s%s%s", prefix, alt1, suffix);
        sprintf(out2[i - 1], "%s%s%s", prefix, alt2, suffix);
      }
    }
    p = strtok(NULL, ",\";\n");
    i++;
  }
  for (k = 0; k < 4; k++) {
    strcat(out1[k], "|");
    strcat(txt_Buffer + txt_Count * 0x1000, out1[k]);
    txt_Size += strlen(out1[k]);
  }
  for (k = 0; k < 4; k++) {
    strcat(out2[k], "|");
    strcat(txt_Buffer + txt_Count * 0x1000, out2[k]);
    txt_Size += strlen(out2[k]);
  }
  txt_Random[txt_Count] = mode;
  sprintf(txt_Keys[txt_Count], "%s+%i", txt_NamesTbl[group - 1],
          txt_Count - txt_GroupFirst[group - 1]);
  txt_Size++;
  txt_Count++;
  return 1;
}
/* 0x42c950, reads a "{rN}" random-text escape from p: the chosen variant (N + 9) is queued in
   txt_Random; on a syntax error it reports and queues the pointer itself. */

void txt_ParseRandomText(char *p) {
  int n;
  char *s; /* @original: never assigned; VC6 packs s into p's dead argument slot, so the stores below
              read p back from it (the original's [esp+8] reloads) */

  if (!strncmp(p, "{r", 2)) {
    n = p[2] - '1';
    if (n >= 0 && n <= 9) {
      txt_Random[txt_Count] = n + 9;
      return;
    }
    err_Message("txt_ParseRandomText(): Syntax error...");
    txt_Random[txt_Count] = (int)s;
  } else
    txt_Random[txt_Count] = (int)s;
}
/* 0x42c9c0, reads the #include lines of a text definition file and loads each included file. */

int txt_LoadIncludes(char *file) {
  FILE *f;
  char line[200];
  char inc[128][512];
  int n = 0;
  int i;
  char *p;
  char *q;

  txt_Count = 0;
  p = strrchr(file, '\\');
  if (p) {
    memcpy(txt_Dir, file, p - file + 1);
    txt_Dir[p - file + 1] = 0;
  } else
    strcpy(txt_Dir, "");
  f = fopen(file, "rt");
  if (!f) {
    MessageBox(NULL, "Could not open Textfiledefinition!", "Error",
               MB_ICONEXCLAMATION);
    mem_Free(txt_Buffer);
    txt_Buffer = NULL;
    return 0;
  }
  do {
    memset(line, 0, sizeof(line));
    fgets(line, sizeof(line), f);
    if (!strstr(line, "//") && (p = strstr(line, "#include"))) {
      p = strchr(p, '"');
      if (!p) {
        mem_Free(txt_Buffer);
        txt_Buffer = NULL;
        return 0;
      }
      p++;
      q = strchr(p, '"');
      if (!q) {
        mem_Free(txt_Buffer);
        txt_Buffer = NULL;
        return 0;
      }
      *q = 0;
      *strrchr(p, '.') = 0;
      strcpy(inc[n++], p);
      if (n > 128) {
        mem_Free(txt_Buffer);
        txt_Buffer = NULL;
        return 0;
      }
    }
  } while (!feof(f));
  fclose(f);
  for (i = 0; i < n; i++)
    if (!txt_LoadTextFile(inc[i]))
      return 0;
  txt_LoadVal = 1;
  return 1;
}
/* 0x42cbc0, compiles the text files named in a definition file into <outputpath>\<name>.res files
   and optionally writes a C header with one #define per group. */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between txt_LoadIncludes and txt_OpenText) are ours, the
   minimum that has the fitted key (256, 38): 15 stores through p, 38 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_txt_1(int *p, int a) {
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
  gm_GoodBld[24] = a;
  gm_GoodBld[25] = a;
  gm_GoodBld[26] = a;
  gm_GoodBld[27] = a;
  gm_GoodBld[28] = a;
  gm_GoodBld[29] = a;
  gm_GoodBld[30] = a;
  gm_GoodBld[31] = a;
  gm_GoodBld[32] = a;
  gm_GoodBld[33] = a;
  gm_GoodBld[34] = a;
  gm_GoodBld[35] = a;
  gm_GoodBld[36] = a;
  gm_GoodBld[37] = a;
}
#endif
int txt_OpenText(char *file, int header) {
  int i;
  unsigned int col;
  int ngroups;
  int lineno;
  int comment;
  char *name;
  FILE *f;
  int fi;
  int off;
  int ninc;
  int first;
  int needsemi;
  int ndefs;
  int labelpos[10];
  char line[200];
  char num[20];
  char msg[256];
  char cur[128];
  char path[260];
  char labels[10][196];
  char defs[96][256];
  char inc[128][256];
  char *p;
  char *q;
  int len;
  unsigned int end;
  int k;
  int n;

  labelpos[0] = 0;
  labelpos[1] = 20;
  labelpos[2] = 40;
  labelpos[3] = 60;
  labelpos[4] = 80;
  labelpos[5] = 100;
  labelpos[6] = 120;
  labelpos[7] = 140;
  labelpos[8] = 160;
  labelpos[9] = 180;
  ngroups = 0;
  first = 0;
  comment = 0;
  ndefs = 0;
  needsemi = 0;
  ninc = 0;
  txt_Count = 0;
  for (i = 0; i < 0x80; i++)
    txt_FilesTbl[i].buf = NULL;
  txt_Buffer = mem_Alloc(0x4800000, "txt_txt_t:TextArray");
  if (!txt_Buffer) {
    MessageBox(NULL, "Konnte speicher nicht reservieren!", "txt_OpenText",
               MB_ICONEXCLAMATION);
    return 0;
  }
  memset(txt_NamesTbl, 0, sizeof(txt_NamesTbl));
  memset(txt_Buffer, 0, 0x4800000);
  memset(txt_Keys, 0, sizeof(txt_Keys));
  memset(txt_GroupIds, 0, sizeof(txt_GroupIds));
  memset(txt_Ptrs, 0, sizeof(txt_Ptrs));
  memset(txt_FilesTbl, 0, sizeof(txt_FilesTbl));
  memset(txt_Random, 0, sizeof(txt_Random));
  txt_Count = 0;
  txt_Size = 0;
  for (i = 0; i < 0x4800; i++)
    txt_Random[i] = 0xff;
  p = strrchr(file, '\\');
  if (p) {
    memset(txt_BinaryPathStr, 0, sizeof(txt_BinaryPathStr));
    memset(path, 0, sizeof(path));
    memcpy(path, file, p - file + 1);
    strcpy(txt_Dir, path);
    strcat(txt_Dir, "text\\");
    strcpy(txt_BinaryPathStr, file);
    p = strrchr(txt_BinaryPathStr, '\\');
    if (p)
      *p = 0;
    p = strrchr(txt_BinaryPathStr, '\\');
    if (p)
      *p = 0;
    sprintf(path, "%s\\resources\\textbin_%s\\", txt_Language);
    strcpy(txt_BinaryPathStr, path);
  } else {
    strcpy(txt_Dir, "text\\");
    strcpy(txt_BinaryPathStr, "\\project\\DieGilde\\gfx\\textbin\\");
  }
  f = fopen(file, "rt");
  if (!f) {
    MessageBox(NULL, "Could not open Textfiledefinition!", "Error",
               MB_ICONEXCLAMATION);
    mem_Free(txt_Buffer);
    txt_Buffer = NULL;
    return 0;
  }
  do {
    memset(line, 0, sizeof(line));
    fgets(line, sizeof(line), f);
    if (!strstr(line, "//")) {
      if (p = strstr(line, "#outputpath")) {
        p = strchr(p, '"');
        if (!p) {
          mem_Free(txt_Buffer);
          txt_Buffer = NULL;
          return 0;
        }
        p++;
        q = strchr(p, '"');
        if (!q) {
          mem_Free(txt_Buffer);
          txt_Buffer = NULL;
          return 0;
        }
        *q = 0;
        strcpy(txt_BinaryPathStr, p);
      }
      if (p = strstr(line, "#headerfile")) {
        p = strchr(p, '"');
        if (!p) {
          mem_Free(txt_Buffer);
          txt_Buffer = NULL;
          return 0;
        }
        p++;
        q = strchr(p, '"');
        if (!q) {
          mem_Free(txt_Buffer);
          txt_Buffer = NULL;
          return 0;
        }
        *q = 0;
        strcpy(txt_HeaderName, p);
      }
      if (p = strstr(line, "#include")) {
        p = strchr(p, '"');
        if (!p) {
          mem_Free(txt_Buffer);
          txt_Buffer = NULL;
          return 0;
        }
        p++;
        q = strchr(p, '"');
        if (!q) {
          mem_Free(txt_Buffer);
          txt_Buffer = NULL;
          return 0;
        }
        *q = 0;
        strcpy(inc[ninc++], p);
        if (ninc > 128) {
          mem_Free(txt_Buffer);
          txt_Buffer = NULL;
          return 0;
        }
      }
    }
  } while (!feof(f));
  fclose(f);

  for (fi = 0; fi < ninc; fi++) {
    strcpy(line, txt_Dir);
    name = inc[fi];
    strcat(line, name);
    f = fopen(line, "rt");
    if (!f) {
      sprintf(msg, "Could not open TextFile: '%s' !", line);
      MessageBox(NULL, msg, "Error", MB_ICONEXCLAMATION);
      mem_Free(txt_Buffer);
      txt_Buffer = NULL;
      return 0;
    }
    lineno = 0;
    do {
      memset(line, 0, sizeof(line));
      fgets(line, sizeof(line), f);
      if (!strcmp(line, ""))
        break;
      lineno++;
      i = 0;
      if (strstr(line, "#define")) {
        line[strlen(line) - 1] = 0;
        sprintf(defs[ndefs++], "%s\n", line);
        if (ndefs > 0x60)
          MessageBox(NULL, "To many defines!", "Error", MB_ICONEXCLAMATION);
        i = strlen(line);
      }
      if (comment) {
        if (!strchr(line, '"') && strstr(line, "*/"))
          comment = 0;
        i = strlen(line);
      }
      while (line[i++] == ' ')
        ;
      i--;
      col = i;
      if (i < strlen(line)) {
        do {
          switch (line[i]) {
          case '\t':
            col += 4;
            break;
          case '(':
            if (!txt_ParseLine(&line[i], ngroups)) {
              sprintf(msg, "Syntax error in file %s in line %i", name, lineno);
              MessageBox(NULL, msg, "Error in textfile", MB_ICONEXCLAMATION);
            }
            i = strlen(line);
            break;
          case '{':
            txt_ParseRandomText(&line[i]);
            i += 4;
            break;
          case '/':
            if (line[i + 1] == '*') {
              comment++;
              if (strstr(&line[i + 1], "*/"))
                comment--;
            }
            i = strlen(line);
            break;
          case '*':
            if (line[i + 1] == '/')
              comment--;
            if (comment < 0)
              sprintf(msg,
                      "txt_TextOpen(): nested comments found. in file %s in "
                      "line %i",
                      name, lineno);
            break;
          case '_':
            if (needsemi) {
              sprintf(msg, "Syntax error in file %s in line %i: missing ';'",
                      inc[fi], lineno);
              MessageBox(NULL, msg, "txt_OpenText", MB_ICONEXCLAMATION);
              mem_Free(txt_Buffer);
              txt_Buffer = NULL;
              fclose(f);
              return 0;
            }
            txt_GroupFirst[ngroups] = txt_Count;
            end = i; /* the original keeps cmp / jne +0 with this mov between them: a body that is a copy */
            if (txt_Count == 0x71b)
              end = i;
            for (; end < strlen(line); end++)
              if (line[end] == '\n' || line[end] == ' ' || line[end] == '\t')
                break;
            memset(txt_GroupIds[ngroups], 0, sizeof(txt_GroupIds[0]));
            strncpy(txt_GroupIds[ngroups], &line[i], end - i);
            for (k = 0; k < 8; k++) {
              if ((int)col <= labelpos[k]) {
                txt_GroupLevelTbl[ngroups] = k;
                labelpos[k] = col;
                memset(labels[k], 0, 128);
                memset(txt_NamesTbl[ngroups], 0, sizeof(txt_NamesTbl[0]));
                labelpos[k + 1] = col + 10;
                if (k == 0) {
                  strncpy(labels[0], &line[i], end - i);
                  strcpy(cur, labels[0]);
                  for (n = 1; n < 8; n++)
                    labelpos[n] = col + n * 10;
                } else {
                  strcpy(labels[k], labels[k - 1]);
                  strncat(labels[k], &line[i], end - i);
                  strcpy(cur, labels[k - 1]);
                  strcat(cur, labels[k]);
                }
                strcpy(txt_NamesTbl[ngroups], labels[k]);
                ngroups++;
                if (ngroups > 0x4800) {
                  sprintf(msg, "Zuviele Label! Zeile:%i", lineno);
                  MessageBox(NULL, msg, "txt_OpenText", MB_ICONEXCLAMATION);
                  mem_Free(txt_Buffer);
                  txt_Buffer = NULL;
                  fclose(f);
                  return 0;
                }
                col += end - i - 2;
                break;
              }
            }
            i = end - 2;
            col += end - i - 2;
            break;
          case '"':
            i++;
            col++;
            len = strchr(&line[i], '"') - &line[i];
            if (len < 0) {
              sprintf(msg, "Syntax error in file %s in line %i", name, lineno);
              MessageBox(NULL, msg, "Error in textfile", MB_ICONEXCLAMATION);
              break;
            }
            memset(msg, 0, sizeof(msg));
            if (len > 0xff) {
              sprintf(msg, "Line too long in file %s in line %i", name, lineno);
              MessageBox(NULL, msg, "Error in textfile", MB_ICONEXCLAMATION);
              break;
            }
            strncpy(msg, &line[i], len);
            p = strstr(msg, "/*");
            if (p) {
              i += len + 1;
              col += len + 1;
              do {
                q = strstr(msg, "*/");
                if (q < p) {
                  sprintf(msg,
                          "Syntax error in file %s in line %i: Missing '/*'",
                          name, lineno);
                  MessageBox(NULL, msg, "Error in textfile",
                             MB_ICONEXCLAMATION);
                  break;
                }
                if (!q) {
                  sprintf(msg,
                          "Syntax error in file %s in line %i: Missing '*/'",
                          name, lineno);
                  MessageBox(NULL, msg, "Error in textfile",
                             MB_ICONEXCLAMATION);
                  break;
                }
                q += 2;
                memmove(p, q, strlen(q) + 1);
                p = strstr(msg, "/*");
              } while (p);
              n = strlen(msg);
              p = txt_Buffer + txt_Count * 0x1000;
              if (strlen(p) + n > 0xfff) {
                sprintf(msg, "String too long in file %s in line %i", inc[fi],
                        lineno);
                mem_Free(txt_Buffer);
                txt_Buffer = NULL;
                return 0;
              }
              strncat(p, msg, n);
            } else {
              n = len;
              p = txt_Buffer + txt_Count * 0x1000;
              if (strlen(p) + n > 0xfff) {
                sprintf(msg, "String too long in file %s in line %i", inc[fi],
                        lineno);
                mem_Free(txt_Buffer);
                txt_Buffer = NULL;
                return 0;
              }
              strncat(p, &line[i], n);
              i += len + 1;
              col += len + 1;
            }
            txt_Size += n;
            needsemi = 1;
            while (line[i] == ',') {
              i += 2;
              len = strchr(&line[i], '"') - &line[i];
              if (len < 0) {
                sprintf(msg, "Syntax error in file %s in line %i", name,
                        lineno);
                MessageBox(NULL, msg, "Error in textfile", MB_ICONEXCLAMATION);
                i = strlen(line);
                break;
              }
              msg[0] = '|';
              strcpy(&msg[1], &line[i]);
              if (strlen(txt_Buffer + txt_Count * 0x4800000) + strlen(msg) >
                  0xfff) {
                sprintf(msg, "String too long in file %s in line %i", inc[fi],
                        lineno);
                mem_Free(txt_Buffer);
                txt_Buffer = NULL;
                return 0;
              }
              strncat(txt_Buffer + txt_Count * 0x1000, msg, strlen(msg));
              i += len + 1;
              col += len + 1;
              txt_Size += strlen(msg);
            }
            i--;
            col--;
            break;
          case ';':
            strcpy(txt_Keys[txt_Count], txt_NamesTbl[ngroups - 1]);
            strcat(txt_Keys[txt_Count], "+");
            itoa(txt_Count - txt_GroupFirst[ngroups - 1], num, 10);
            strcat(txt_Keys[txt_Count], num);
            txt_Size++;
            txt_Count++;
            if (txt_Count > 0x4800) {
              MessageBox(NULL, "Zuviele Textenums!", "txt_OpenText",
                         MB_ICONEXCLAMATION);
              mem_Free(txt_Buffer);
              txt_Buffer = NULL;
              fclose(f);
              return 0;
            }
            col++;
            needsemi = 0;
            break;
          }
          i++;
          col++;
        } while (i < strlen(line));
      }
    } while (!feof(f));
    fclose(f);

    txt_FilesTbl[fi].buf = mem_Alloc(txt_Size, "txt_txt:txt_textbuffer");
    if (!txt_FilesTbl[fi].buf) {
      MessageBox(NULL, "Memory could not be allocated!", "txt_openText",
                 MB_ICONEXCLAMATION);
      if (txt_Buffer) {
        mem_Free(txt_Buffer);
        txt_Buffer = NULL;
      }
      return 0;
    }
    memset(txt_FilesTbl[fi].buf, 0, txt_Size);
    off = 0;
    for (i = first; i < txt_Count; i++) {
      memcpy(txt_FilesTbl[fi].buf + off, txt_Buffer + i * 0x1000,
             strlen(txt_Buffer + i * 0x1000) + 1);
      txt_Ptrs[i] = txt_FilesTbl[fi].buf + off;
      off += strlen(txt_Buffer + i * 0x1000) + 1;
      if (off > txt_Size)
        err_Message("txt_OpenText():Zugriffsverletzung!");
      n = strlen(txt_Buffer + i * 0x1000);
      for (k = 0; k < n; k++)
        if (txt_Ptrs[i][k] == '|')
          txt_Ptrs[i][k] = 0;
    }
    strcpy(line, txt_BinaryPathStr);
    strcat(line, name);
    p = strrchr(line, '.');
    if (p)
      *p = 0;
    strcpy(txt_FilesTbl[fi].name, name);
    p = strrchr(txt_FilesTbl[fi].name, '.');
    if (p)
      *p = 0;
    txt_FilesTbl[fi].first = first;
    txt_FilesTbl[fi].last = txt_Count - 1;
    strcat(line, ".res");
    f = fopen(line, "wb");
    if (!f) {
      MessageBox(NULL, "Could not write ResourceFile!", "txt_OpenText",
                 MB_ICONEXCLAMATION);
      mem_Free(txt_Buffer);
      txt_Buffer = NULL;
      return 0;
    }
    fseek(f, 0, SEEK_SET);
    i = txt_Count - first;
    fwrite(&i, 4, 1, f);
    fwrite(&txt_FilesTbl[fi].first, 4, 1, f);
    fwrite(&txt_FilesTbl[fi].last, 4, 1, f);
    for (i = first; i < txt_Count; i++) {
      off = txt_Ptrs[i] - txt_FilesTbl[fi].buf;
      fwrite(&off, 4, 1, f);
    }
    for (i = first; i < txt_Count; i++)
      fwrite(txt_Keys[i], 0x50, 1, f);
    for (i = first; i < txt_Count; i++)
      fwrite(&txt_Random[i], 1, 1, f);
    fwrite(&txt_Size, 4, 1, f);
    fwrite(txt_FilesTbl[fi].buf, txt_Size, 1, f);
    fclose(f);
    first = txt_Count;
    txt_Size = 0;
    sprintf(msg, "txt_OpenText(): %s compiled!", name);
    /* @original: this disabled box is our text, not read from the bytes. The original's C1 IL is a few
       expression temporaries larger than ours (one more block of 32 ids, c2ids --acct 36 -> 37); without it
       the inline strcpy loops of the #outputpath / #headerfile lines get [edx+eax] for [eax+edx] (their
       p - dst temporary's id 0x7f1 hashes below 0x800 instead of 0x811). Any small dead statement does it. */
    if (0)
      MessageBox(NULL, msg, "txt_OpenText", MB_OK);
  }

  if (header) {
    strcpy(line, txt_Dir);
    strcat(line, txt_HeaderName);
    f = fopen(line, "wt");
    if (!f) {
      MessageBox(NULL, "Could not write HeaderFile!", "txt_OpenText",
                 MB_ICONEXCLAMATION);
      mem_Free(txt_Buffer);
      txt_Buffer = NULL;
      return 0;
    }
    fseek(f, 0, SEEK_SET);
    for (i = 0; i < ngroups; i++) {
      memset(line, 0, sizeof(line));
      strcpy(line, "#define ");
      strcat(line, txt_NamesTbl[i]);
      strcat(line, "  ");
      itoa(txt_GroupFirst[i], num, 10);
      strcat(line, num);
      strcat(line, "\n");
      fputs(line, f);
    }
    for (i = 0; i < ndefs; i++)
      fputs(defs[i], f);
    fclose(f);
  }
  if (txt_Buffer) {
    mem_Free(txt_Buffer);
    txt_Buffer = NULL;
  }
  txt_GroupCount = ngroups;
  txt_LoadVal = 1;
  return 1;
}
/* 0x42e2a0, frees the text buffers of all loaded files. */

void txt_FreeFiles(void) {
  int i;

  for (i = 0; i < 0x80; i++) {
    if (txt_FilesTbl[i].buf) {
      mem_Free(txt_FilesTbl[i].buf);
      txt_FilesTbl[i].buf = NULL;
      memset(&txt_FilesTbl[i], 0, sizeof(TXTFILE));
    }
  }
}
/* 0x42e2e0, returns the index of a loaded text file, or -1. */

int txt_FindFile(char *name) {
  int i;

  for (i = 0; i < 0x80; i++)
    if (!stricmp(txt_FilesTbl[i].name, name) && txt_FilesTbl[i].name[0])
      return i;
  return -1;
}
/* 0x42e320, frees the text buffer of one file. */

void txt_FreeFile(char *name) {
  int i = txt_FindFile(name);

  if (i != -1) {
    mem_Free(txt_FilesTbl[i].buf);
    txt_FilesTbl[i].buf = NULL;
  }
}
/* 0x42e360, reads the texts of an already known file again from its .res file. */

int txt_ReloadTextFile(char *name) {
  char path[0x100];
  void *f;
  int fi, i, n, size;
  int *offs;

  fi = txt_FindFile(name);
  if (fi == -1)
    return 0;
  sprintf(path, "textbin_%s\\%s.res", txt_Language, txt_FilesTbl[fi].name);
  f = vfs_Tfopen(path, "rb", vfs_Root);
  if (!f)
    return 0;
  vfs_fseek(f, 0, SEEK_SET);
  vfs_fread(&n, 4, 1, f);
  vfs_fread(&txt_FilesTbl[fi].first, 4, 1, f);
  vfs_fread(&txt_FilesTbl[fi].last, 4, 1, f);
  offs = mem_Alloc(n * 4, "txt_txt:txt_ReloadTextFile:PointerTable");
  vfs_fread(offs, n * 4, 1, f);
  for (i = 0; i < n; i++)
    vfs_fread(txt_Keys[txt_FilesTbl[fi].first + i], 0x50, 1, f);
  for (i = 0; i < n; i++)
    vfs_fread(&txt_Random[txt_FilesTbl[fi].first + i], 1, 1, f);
  vfs_fread(&size, 4, 1, f);
  txt_FilesTbl[fi].buf = mem_Alloc(size, "txt_txt:txt_ReloadTextFile:Pointer");
  vfs_fread(txt_FilesTbl[fi].buf, size, 1, f);
  for (i = 0; i < n; i++)
    txt_Ptrs[txt_FilesTbl[fi].first + i] = txt_FilesTbl[fi].buf + offs[i];
  vfs_fclose(f);
  mem_Free(offs);
  return 1;
}
/* 0x42e530, loads a compiled text file (textbin_german\name.res) into a free slot. */

int txt_LoadTextFile(char *name) {
  char msg[0x100];
  char path[0x104];
  void *f;
  int fi, i = 0, n = 0, size = 0;
  int *offs;

  for (fi = 0; fi < 0x80; fi++)
    if (!txt_FilesTbl[fi].name[0])
      break;
  if (fi >= 0x80)
    return 0;
  sprintf(path, "textbin_%s\\%s.res", txt_Language, name);
  f = vfs_Tfopen(path, "rb", vfs_Root);
  if (!f) {
    sprintf(msg, "Could not open textfile:%s", path);
    err_Message(msg);
    return 0;
  }
  vfs_fseek(f, 0, SEEK_SET);
  strcpy(txt_FilesTbl[fi].name, name);
  vfs_fread(&n, 4, 1, f);
  vfs_fread(&txt_FilesTbl[fi].first, 4, 1, f);
  vfs_fread(&txt_FilesTbl[fi].last, 4, 1, f);
  offs = mem_Alloc(n * 4, "txt_txt:txt_loadTextFile:PointerTable");
  vfs_fread(offs, 4, n, f);
  for (i = 0; i < n; i++)
    vfs_fread(txt_Keys[txt_FilesTbl[fi].first + i], 0x50, 1, f);
  for (i = 0; i < n; i++)
    vfs_fread(&txt_Random[txt_FilesTbl[fi].first + i], 1, 1, f);
  vfs_fread(&size, 4, 1, f);
  txt_FilesTbl[fi].buf = mem_Alloc(size, "txt_txt:txt_loadTextFile:Pointer");
  vfs_fread(txt_FilesTbl[fi].buf, size, 1, f);
  for (i = 0; i < n; i++)
    txt_Ptrs[txt_FilesTbl[fi].first + i] = txt_FilesTbl[fi].buf + offs[i];
  if (txt_FilesTbl[fi].last > txt_Count + 1)
    txt_Count = txt_FilesTbl[fi].last + 1;
  vfs_fclose(f);
  mem_Free(offs);
  return 1;
}
/* 0x42e770, returns the index of a text key, or -1. */

int txt_FindKey(char *key) {
  int i;

  for (i = 0; i < 0x4800; i++)
    if (!stricmp(key, txt_Keys[i]))
      return i;
  return -1;
}

char txt_Language[0x40] =
    "german"; /* 0x5f8ad0, the language name: WinMain reads General/Language of game.INI into it (default "german") and passes it to ls_LanguageOf; main_OpenScreen builds "gilde_add_on_<language>.gfx" from it */
int txt_Count = 0; /* 0x6333b8 */
int txt_GroupCount =
    0; /* 0x6333bc, text groups parsed by the last txt_OpenText, never read */
char *txt_Buffer = 0;        /* 0x6333c0, mem_Alloc'd text pool */
int txt_Size = 0;            /* 0x6333c4, bytes used in txt_Buffer */
char txt_BinaryPathStr[256];       /* 0xfe7c40 */
char txt_Dir[256];           /* 0xfe7d40 */
char txt_Keys[0x4800][0x50]; /* 0xfe7e40 */
char txt_GroupIds[0x4800]
                 [0x50];    /* 0x1161e80, the "_..." identifier of each group */
char txt_HeaderName[0x120]; /* 0x12c9e80, "#headerfile" */
/* 0x143a1c0, the text pointer table: 0x4800 slots, the one block the text loader fills;
   the first 122 are the d2 engine's strings; txt_views.h names the slots the code reads by a fixed index */
char *txt_Ptrs[0x4800];
char txt_NamesTbl[0x4800][0x50]; /* 0x12c9fa0, indexed by group - 1 */
TXTFILE txt_FilesTbl[0x80];      /* 0x1431fc0 */
unsigned char
    txt_GroupLevelTbl[0x4800]; /* 0x14359c0, label column of each group */
int txt_GroupFirst[0x4800]; /* 0x144c1e0, first text of each group */
int txt_Random
    [0x4800]; /* 0x114fe60, per text id its random group (9 + n of "{rn}") or its gender (0 .. 2, 0xff none) */
int txt_LoadVal; /* 0xfe7c20 */
