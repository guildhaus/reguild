/* evt_glue: the functions 0x0042b410..0x0042b720 of the original, split from evt
   unit 0x0042b410..0x0042b720, named by guess; boundaries in decl/text.dcl */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "d3_anim.h"
#include "d3_sm.h"
#include "path.h"
#include "ch.h"
#include "evt.h"
#include "evt_glue.h"
#include "evtc.h"
#include "d3_interface.h"
#include "err.h"
#include "f3gm.h"
#include "f3init.h"
#include "mem.h"
#include "vfs.h"

/* dcp unit split: the definitions of evt the functions of evt_glue use */
extern int evt_NoGroup;

/* 0x42b410, frees sc's variable data, includes, variable and function tables, source, lines and stack, zeroes the slot and sets id -1; returns 0 for a null script, else 1 */

int evt_Unload(EVTSCRIPT *sc) {
  int i;

  if (!sc)
    return 0;
  if (sc->vars) {
    for (i = 0; i < sc->nvars; i++) {
      if (sc->vars[i].data.p) {
        mem_Free(sc->vars[i].data.p);
        sc->vars[i].data.p = 0;
        sc->vars[i].data.p = 0;
      }
    }
  }
  for (i = 0; i < 8; i++) {
    if (sc->includes[i]) {
      evt_Unload(sc->includes[i]);
      sc->includes[i] = 0;
    }
  }
  if (sc->vars) {
    mem_Free(sc->vars);
    sc->vars = 0;
  }
  if (sc->funcs) {
    mem_Free(sc->funcs);
    sc->funcs = 0;
  }
  if (sc->source) {
    mem_Free(sc->source);
    sc->source = 0;
  }
  if (sc->lines) {
    mem_Free(sc->lines);
    sc->lines = 0;
  }
  if (sc->stack) {
    mem_Free(sc->stack);
    sc->stack = 0;
  }
  memset(sc, 0, sizeof(EVTSCRIPT));
  sc->id = -1;
  return 1;
}
/* 0x42b540, the engine function with this name among the 256 builtins; 0 if none */

EVTBUILTIN *evt_FindBuiltin(char *name) {
  int i;

  for (i = 0; i < 256; i++)
    if (!strcmp(evt_Builtins[i].name, name))
      break;
  if (i < 256)
    return &evt_Builtins[i];
  return 0;
}
/* 0x42b5b0, registers the engine function fn under name (at most 0x1f chars) with its return type and argument types from the varargs; reports a too long or duplicate name and a full table; returns 1 when registered, 0 on error */

int evt_ImportCommand(char *name, int (*fn)(), int rettype, int nargs, ...) {
  int i = 0;
  int k;
  char *s;
  char *d;
  char c;

  if (strlen(name) > 0x1f) {
    err_Message("evt_ImportCommand: Commandnamelength is invalid...");
    return 0;
  }
  if (evt_FindBuiltin(name)) {
    err_Message("evt_ImportCommand: Commandname already exists...");
    return 0;
  }
  for (; i < 256; i++)
    if (!evt_Builtins[i].fn)
      break;
  if (i >= 256) {
    err_Message("evt_ImportCommand: Too many commands!");
    return 0;
  }
  evt_Builtins[i].fn = fn;
  evt_Builtins[i].nargs = nargs;
  evt_Builtins[i].rettype = rettype;
  {
    va_list ap;
    va_start(ap, nargs);
    for (k = 0; k < nargs; k++)
      evt_Builtins[i].argtype[k] = va_arg(ap, int);
    va_end(ap);
  }
  s = name;
  d = evt_Builtins[i].name;
  do {
    c = *s++;
    *d++ = c;
  } while (c);
  return 1;
}
/* 0x42b6c0, the event handler of every script event (d3e_Resolve gives it to each): loads and runs the script name;
   obj, id and arg are not read */

int evt_StartScript(void *obj, int id, char *name, int arg) {
  EVTSCRIPT *sc;

  sc = evt_Load(name);
  if (sc) {
    evt_RunScript(sc);
    return evt_LastId = sc->id;
  }
  return evt_LastId = -1;
}
/* 0x42b700, the event resolver main sets as d3e_Resolve: every event's handler is evt_StartScript (with the
   handler's name as the script); its parameters are not read */

int (*evt_GetStartScript(void *obj, int id, char *name))(void *obj, int id,
                                                         char *name, int arg) {
  return evt_StartScript;
}
/* 0x42b710, resets evt_NoGroup to -1 */

void evt_ResetNoGroup(void) { evt_NoGroup = -1; }
