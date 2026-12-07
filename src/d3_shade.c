/* d3_shade: the functions 0x00453920..0x004539b0 of the original, split from d3_light
   unit 0x00453920..0x004539b0, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "d3_engine.h"
#include "d3_light.h"
#include "d3_shade.h"
#include "d3_anim.h"
#include "d3_fl.h"
#include "d3_vec.h"
#include "mem.h"
#include "txt.h"
#include "d3_pose.h"
#include "d3_vtx.h"
#include "ts_texture.h"

/* dcp unit split: the definitions of d3_light the functions of d3_shade use */
extern unsigned int d3_LightKeyBudgetCulled;
extern unsigned int d3_LightKeyBudgetVisible;
extern unsigned int d3_LightKeysCulled;
extern unsigned int d3_LightKeysVisible;
extern unsigned int d3_LightGeneration;

/* 0x453920, fills d3fl_Shade with 1 - 2/pi * acos(i / 1024) and sets the per-frame light key
 * budgets for lights that are culled (out of view) and for the ones that pass the clip test */
void d3_ShadeInit(unsigned int visible_budget, unsigned int culled_budget) {
  int i;

  for (i = 0; i < 0x400; i++)
    d3fl_Shade[i] = 1.0f - (float)acos(i * 0.0009765625f) * 0.63661975f;
  d3_LightKeyBudgetVisible = visible_budget;
  d3_LightKeyBudgetCulled = culled_budget;
  d3_LightKeysVisible = 0;
  d3_LightKeysCulled = 0;
  d3_LightGeneration = 0;
}
/* 0x453990, clears the light key budgets and the per-frame key counters and resets the lightmap generation */

void d3_ShadeReset(void) {
  d3_LightKeyBudgetCulled = 0;
  d3_LightKeyBudgetVisible = 0;
  d3_LightKeysVisible = 0;
  d3_LightKeysCulled = 0;
  d3_LightGeneration = 0;
}
