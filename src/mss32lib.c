/* mss32lib.c -- MSS_auto_cleanup, the Miles Sound System's automatic cleanup at exit. */

#include <stdlib.h>

/* the import, as mss32.lib's own code calls it: through the import library's thunk (no dllimport) */
void __stdcall AIL_shutdown(void);

static void mss_AutoCleanupExit(void);

/* 0x5de460, mss32.lib's MSS_auto_cleanup: registers the library's exit callback (mss_AutoCleanupExit, 0x5de470)
   and returns 0 */
int MSS_auto_cleanup(void) {
  atexit(mss_AutoCleanupExit);
  return 0;
}
/* 0x5de470, mss32.lib's exit callback that MSS_auto_cleanup registers: shuts the sound library down (a jump to
   the AIL_shutdown import thunk at 0x5de480) */

static void mss_AutoCleanupExit(void) { AIL_shutdown(); }
