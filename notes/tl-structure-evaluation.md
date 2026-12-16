# How the TL differs from the exe in our sources: an evaluation

Written 2026-12-12 at tl byte 8386/8486 (draft 100), before the final link-layout / declaration-set fitting. The
question (the user's): how is the difference between GildeGold.exe and GildeGold_TL.exe structured now, is that how
the original source probably did it, and are there simpler or more natural forms that keep the byte match. Report
only: nothing here was restructured. Every prototype named below was built in the tree and reverted; its result is
the build's (`dcp build` exit 0, `dcp check exe|server|tl`).

## 1. Inventory: the mechanisms in use

### The switch

`DCP_TARGET_tl`, defined by CMake for the tl target only (`target_compile_definitions`, CMakeLists.txt), as
`DCP_TARGET_exe` / `DCP_TARGET_server` for the others (`DCP_TARGET_server`: 28 lines in 9 files). tools/tl/declscan.py
builds its probes on the `DCP_TARGET_<target>` name.

### Conditional blocks

555 `#ifdef` / `#ifndef DCP_TARGET_tl` blocks (plus 3 `#if defined(...)` forms) in 74 files; 10846 lines lie inside
them (both branches counted).

| where | files | blocks | lines |
|---|---:|---:|---:|
| src/*.c (and 1 in src/tl/) | 53 | 449 | 9677 |
| include/*.h | 21 | 106 | 1169 |

The heaviest units (blocks / lines inside / the unit's lines):

| unit | blocks | lines | of |
|---|---:|---:|---:|
| src/d2.c | 129 | 3732 | 7997 |
| src/sv.c | 42 | 764 | 8258 |
| src/d3_tools.c | 28 | 1130 | 3107 |
| src/d3_interface.c | 23 | 290 | 1734 |
| src/gfx.c | 18 | 361 | 1209 |
| src/main.c | 16 | 506 | 5831 |
| src/ch.c | 12 | 38 | 3177 |
| src/d3_sm.c | 11 | 288 | 768 |
| src/d3_io_t.c | 10 | 687 | 1354 |
| src/options.c | 10 | 607 | 1621 |
| include/d3.h | 19 | 301 | |
| include/d2.h | 19 | 68 | |
| include/d2_types.h | 15 | 172 | |

297 of the blocks are the plain form `#if(n)def A #else B #endif` with no directive inside.

Dead blocks: 27 blocks (94 lines) sit in exe units the TL no longer compiles because CMake swaps them for a
src/tl/ copy (src/d3_fl.c 8, d3_light.c 7, d3s.c 5, shp.c 3, d3_mir.c 2, d3_par.c 2), and src/tl/d3_fl.c holds
one block whose `#ifdef` is always true there. They are left from before the copies. Removing all of them was built:
exe / server equal, tl unchanged (8386).

Rough split of the blocks in src/ by their comments (keyword-based, so approximate): 74 int / dword against short /
word (parameters, fields, globals), 69 2D display (dirty rectangles, screen clears, pointer, pictures, shapes), 50
a member or function the TL's struct / engine lacks (D3OBJECT bits, D3BGF, TSTEXTURE), 28 no software relighting /
no deflated objects, 26 statement or definition order, about 200 without a telling comment.

### src/tl/ copies (14) and CMake unit swaps

CMakeLists.txt builds the TL from the exe's unit list in the exe's order with 14 `list(TRANSFORM ... REPLACE)` swaps
and 4 `list(REMOVE_ITEM)` (d3_shade, dd_color, surf, shp_asm). Size against the exe original (git diff --numstat):

| copy | lines | exe original | lines | diff (+/-) |
|---|---:|---|---:|---|
| src/tl/d8_vesa.c | 779 | src/dd_vesa.c | 2421 | +676 -2318 |
| src/tl/d3_fl.c | 2233 | src/d3_fl.c | 3307 | +1216 -2290 |
| src/tl/shp.c | 1285 | src/shp.c | 2455 | +1139 -2309 |
| src/tl/d3s.c | 1338 | src/d3s.c | 1469 | +952 -1083 |
| src/tl/d3_d3d.c | 222 | src/d3_d3d.c | 1111 | +184 -1073 |
| src/tl/d3_light.c | 339 | src/d3_light.c | 790 | +268 -719 |
| src/tl/d3_engine.c | 2549 | src/d3_engine.c | 2729 | +472 -652 |
| src/tl/ts_texture.c | 627 | src/ts_texture.c | 1048 | +132 -553 |
| src/tl/surface.c | 696 | src/surface.c | 747 | +446 -497 |
| src/tl/d3_mir.c | 157 | src/d3_mir.c | 477 | +135 -455 |
| src/tl/d3_anim.c | 1980 | src/d3_anim.c | 1690 | +462 -172 |
| src/tl/d3_par.c | 841 | src/d3_par.c | 852 | +165 -176 |
| src/tl/d3_scene.c | 126 | src/d3_scene.c | 187 | +89 -150 |
| src/tl/d3_sky.c | 423 | src/d3_sky.c | 372 | +143 -92 |

None is nearly identical to its original: the smallest share of changed lines is d3_par (about 20 %), and d3_anim
is the only one whose rule was "the image orders the functions differently" (its body is mostly the exe's).

Removed objects: the Rich header counts 154 Utc12_C objects against the exe's 157; we remove 4 and link 153 (Rich
48.9044 x153 against x154): one object too few, open (notes/build-reasons.md, Target tl, units).

### Headers for Direct3D 8

- include/d8_vesa.h: the TL's display layer (d8_vesa.c), on <d3d8.h> and <d3dx8.h>; used by the 14 copies and by
  6 shared units (d2, d3_interface, d3_io_t, main, options, sv; partly in comments).
- include/d8_com.h (72 lines): hand-written vtables D8COM (9 named IDirect3DDevice8 slots) and D8RES (4
  IDirect3DResource8 / vertex buffer slots), D8COLOR_RGBA, two vertex structs and `extern D8COM *d8_Device`, for the
  four shared units d2.c, sv.c, d3_tools.c, d3_interface.c (49 uses; d3_tools 31). Its stated reason: these units
  "cannot include <d3d8.h> beside the exe's <d3d.h>". Tested: that is half true. <d3d8.h> compiles beside the DirectX
  6.1 <d3d.h> (all four units with `#include <d3d8.h>` under the switch: build exit 0, nothing fell); <d3dx8.h> does
  not (d3dx8math.h's D3DXMATRIX needs DirectX 8's `_D3DMATRIX` with its `m[4][4]` union: C2371 / C2039).
- include/d3_d3d.h holds a 199-line `#if defined(DCP_TARGET_tl) && defined(_D3D8_H_)` block: the TL's d3_d3d header
  inside the exe's.

### TL struct layouts in shared headers

d3.h (D3OBJECT without the b4 / normals bits: two complete sets of 37 `D3OF_*` defines; D3BGF without Transform /
TransformNormals; D3SURF / D3MESH), d2_types.h (15 blocks: D2OBJ, D2SEG, ..), d2.h (D2OBJ.w a dword; screen size and
mouse globals int), d3_fl.h (D3FLTILE), ts_texture.h (TSTEXTURE of 0x70), d3_sky.h (D3SKY of 0x390, colours),
shp.h (`#define D2SHP D2FILESHP`, `#define D2BANK D2FILEBANK`), d3_engine.h, cm.h, rt.h, gfx.h.

### Forms that are the identity in the exe

- `MENU_SHORT(v)`: `((short)(v))` in the TL, `(v)` in the exe (src/menu.c, 7 uses).
- `D2CLICK_TEXT` (2 / 0; 106 uses in 18 files) is defined three times (d2.h, cm.h, menu.c: these units do not
  include d2.h); `D2PIC_BLANK` (2 / 0; d2.h, 5 uses in 4 files).
- include/d3_vec.h: `d3_MatMul43` / `d3_MatTranspose` / `d3_MatInverse` are macros onto D3DX in the TL (the exe's
  argument order kept at the call sites); `d3_MatIdentity` an inline function in the TL.
- explicit casts in the exe branch where the TL branch has none (`d2_WinOpenPic((short)rows[i].x + 0x1a, ..)` against
  `d2_WinOpenPic(rows[i].x + 0x1a, ..)`, lcdom.c).

### Renamed declarations

`#define d3_SetBlendState d3_SetBlendState_exe` around `#include "d3.h"` (d3_tools.c, src/tl/d3s.c, d3_fl.c,
d3_mir.c, d3_par.c) and `#define d3d_Viewport d3d_Viewport_exe` around `#include "d3_d3d.h"` (d3_interface.c):
a shared header declares the exe's form of a name whose TL form differs, and the unit hides it to declare the TL's.

### Stubs

src/tl/d8_vesa.c ends with an 80-line STUB section, not in the image: 13 minimal functions (dd_Init, dd_SetMode, ..,
d3d_Init, d3fl_Flush, d3_LightRemoveRecords, d2_Convert16ToRgb), 9 data (d3d_hr_ayu7, dd_Page, ..), and a table of
references keeping the D3DX8 functions the TL's not yet reconstructed code calls. They exist because shared units
still name exe-only functions in code the TL compiles (or would, until their TL forms are in).
Gone (round 19, notes/tl-draft-causes.md): the last of them (d3d_Error, dd_LockNoWait, dd_Unlock,
d3_LightRemoveRecords, d3fl_Flush and seven data) were needed only by exe code the TL copies kept (d2_AddDirty /
d2_DrawPic, d2_DissolveStep, d3_DeflateObject: none in the image), which is deleted from the copies.

### Functions defined elsewhere in the TL

10 functions sit at another place in the TL, each written twice under the switch (`#ifndef` at the exe's place,
`#ifdef` at the TL's): within a unit evtc_RunScript2 (evtc), he_AllocHire (he_c), he_AllocDueInTwo,
he_AllocNextDay, he_AllocRandomHalf, he_RunFinePayment (he_person); across units he_RunDueNow (he -> he_person),
he_AllocDueIsStart (he_c -> he_grave), he_FreeEventNow (he_secret -> he_b), ai_CreateCityPoint (lc -> main).

## 2. What the original probably did

### The evidence

1. **One game source, built in one sitting.** The link times are 2003-10-01 07:36:49 (server.dll 0x3f7a8411),
   07:47:06 (exe 0x3f7a867a) and 07:52:12 (TL 0x3f7a87ac); all three carry the same compiler (Utc12_C 8.0.9044 for
   every game object) and the same version string ("Die Gilde - Gold Edition - Version 2.05"). The TL's game code
   keeps the exe's unit order (3506 exe functions placed in the exe's order, bio at 0x401000 .. shot, then mss32's
   member), its .data order, and is byte for byte the exe's wherever the renderer does not reach. A branched
   game tree would have to carry every Gold-edition game fix twice and still agree byte for byte; a batch build of
   the server, the exe and the TL from one workspace explains it without that. (The gaps, 617 s and 306 s, do not
   decide whether these builds were full or incremental.)
2. **The renderer was replaced by files, not switched inside files.** The exe names its library units by path in
   its D3DCHECK texts: `D:\develop\Units\d2.v1\GFX.C`, `Units\d3\d3_d3d.c`, `d3_engine.c`, `d3_interface.c`,
   `d3_sky.c`, `ts_texture.c`, `Units\d3_tools\d3_tools.c`, `Units\dd_vesa\Dd_vesa.c`, `units\Msx\msx.c`,
   `units\net\net.c`. The engine is a set of shared library units outside the game, and one of them is versioned by
   directory (`d2.v1`). The TL holds only the msx and net paths (unchanged, shared): none of the d2 / d3 / d3_tools
   / dd_vesa texts, no D3DCHECK at all (its one check text is "D3D8.1 failed!"). Its display unit is a file of its
   own, d8_vesa.c ("Too many lines in dd_Line(): Increase dd_MAX_LINES in d8_vesa.c!"), a copy of Dd_vesa.c that
   kept the dd_ function names (the game calls them unchanged) and renamed its own strings (settings "d8_Guid" /
   "d8_Mode", "d8_resource.dll", tag "d8_vesa" where the exe has "dd_Guid", "d3_resource.dll"). The TL's shape code
   still writes a debug dump to "d:\develop\d2_test\textures\surf%02i.bmp" (src/tl/shp.c): the Direct3D 8 2D layer
   was developed in a test project of its own, a new version of the d2 unit.
3. **The TL lacks objects, it adds none.** 154 against 157 game objects; d8_vesa stands where Dd_vesa stood; surf
   and shp_asm (DirectDraw scaling, the 8-bit blitters) are gone. Either a copy of the exe's project with files
   swapped and removed, or one project with per-configuration exclusions, gives that; a new file added in the VC6
   IDE goes to the end of its folder, so d8_vesa.c at Dd_vesa.c's place fits a hand-edited or swapped list.
4. **The moved functions are not evidence of a branch.** All ten are small handlers or copy-paste families
   (`ev->end = ai_Time_rec;`, `ev->end = ev->start;`, `he_FreeEvent(r)`, the evtc_RunScript1/2/3 family,
   ai_CreateCityPoint's city point). /OPT:ICF keeps one copy of identical functions, and which copy survives is
   LINK 6.00.8447's unstable qsort over the whole ICF array (notes/vc6-data.md): with the TL's different set of
   COMDATs another copy wins. So the original probably had identical twins at both places in both builds, and each
   image shows a different survivor. Not proven (an ICF fold leaves no trace of the loser), but it needs no source
   difference at all, where a move needs a deliberate one in an otherwise identical file.
5. **Many call-site differences come from the headers, not from the game sources.** Tested on lcdom.c's
   ai_MercenaryBook: the exe's branch `d2_WinOpenPic((short)rows[i].x + 0x1a, (short)rows[i].y, ..)` replaced by the
   TL's plain `d2_WinOpenPic(rows[i].x + 0x1a, rows[i].y, ..)` stays byte in the exe: the same text compiles to the
   exe's word arguments against the exe's `short` prototype (cm.h) and to the TL's dwords against its `int` one.
   The sweep in section 3 (A) measures how far that goes: 79 of 215 plain blocks of the shared units fold into one
   text, 59 of them into the TL's.
6. **Some differences are real source differences.** Not everything folds: the TL has no software relighting, no
   deflated objects, no dirty rectangles, another screen clearing, `d2_DrawObjects(int)`. And one tested ordering
   block is not an artefact of our declaration set: ob_HandleBepflanzung (lcdom.c) clears `x` before `z` in the TL
   and `z` before `x` in the exe; the exe's order in the TL stayed 2 bytes off for every count of 0..63 file-scope
   declarations put before the function. Something in that function's text differs (the order itself, or its
   locals).

### Verdict

Most probably one source tree for the game, and **separate files for the replaced engine units**: the TL project (or
configuration) compiled the same game sources against Direct3D 8 versions of the d2 / d3 library units (d8_vesa.c
for Dd_vesa.c, a new d2 version from d2_test, rewritten d3 renderer files), with their own headers on the include
path, and a modest number of switches in the game code for what the TL really does differently (no relight, no
deflate, the display, the screen size as int). The many call-site and type differences we write as `#ifdef` would
mostly vanish in that model, because the TL's library headers carry the int prototypes and struct layouts. A full
branched copy of the whole tree is unlikely (point 1); an `#ifdef` inside every engine file is unlikely too
(point 2: whole files renamed, whole check macros gone, directory-versioned units). The switch's name is not
recoverable: no string, path or symbol of either image names it; the TL's own prefix is "d8_" and its product name
"_TL".

Our form matches that for the renderer (14 copies) and differs for the d2 unit (d2.c, gfx.c are shared with 147
blocks) and for the d3 units that are partly rewritten (d3_tools, d3_io_t, d3_sm, d3_interface, d3_mat, d3_vtx), and
in that the type differences are written at the call sites instead of in TL headers.

## 3. Simpler or more natural forms that keep the byte match

Risks common to all: the declaration set (C1's symbol ordinals mod 64 decide the code of sensitive functions:
notes/vc6-matching.md, "Declaration set, headers, unit order"; macros, comments and blank lines count 0, each
declaration, member, parameter and distinct included file counts); `__LINE__` in D3DCHECK / err_Log (pinned by
`#line` in d3_d3d, d3_engine, d3_interface, d3_sky, d3_tools, ts_texture, gfx, surface, dd_vesa, msx, net); object
order (CMake's list); the exe and server must stay equal; and ICF survivors, which any added or removed function
reshuffles.

### A. Fold blocks back into one text where both targets accept it

What: a plain `#if(n)def DCP_TARGET_tl A #else B #endif` becomes one text when both targets compile that text to
their bytes, as the d2_WinOpenPic call above.

Sweep (a script, run in the tree and reverted): for each of the 215 plain blocks of the 31 shared units (not the
headers, not the dead blocks), the TL's text for both targets, else the exe's text for both, kept when `dcp build`
exits 0 and `dcp check exe`, `server` and `tl` stay ok; cumulative, in file order. Result: **79 fold** (59 into the
TL's text, 20 into the exe's), 136 do not; together 733 lines fewer, exe / server equal and tl 8386 at the end. Per
unit (folded / not): d2 35 / 55, contacts2 4 / 0, pokerwin 5 / 0, shot 4 / 0, lcdom 4 / 2, lcamt 4 / 0, options 3 / 6,
main 3 / 6, sv 3 / 14, gfx 3 / 9, d3_io_t 2 / 2, hst 2 / 1, menu 2 / 2, d3_tools 1 / 10, d3_interface 1 / 6,
d3_int_io 1 / 2, he 1 / 0, townwin 1 / 0; none in ch, cmscene, d3_sm, d3_wr_io, di_input, f3init, io_text, lc,
lcmap, lobby, rdroad, svtip, tex_alias.

Most of the folds are the type cases of point 5 (a cast or a short temporary the other target does not need, a
global read as `short` against `int` through the header's declaration): the source needs no switch, the headers
make the difference. The order is greedy (an earlier fold can change whether a later one holds), so 79 is a lower
bound of what one pass finds, not a maximum. Risk: none to the bytes when each fold is judged by the build as the
sweep did; the declaration set does not change when the kept text has the same declarations as the dropped one
(a fold that drops a block-scope local changes it, and the build judges that too). Effort: the sweep is mechanical
(about 25 minutes of builds); reviewing the folded texts for readability (which of the two texts is the natural
one) is the real work, an hour or two. This is the change that most reduces the switch count while moving the
sources toward what the original probably was.

### B. Copy the heavily switched units into src/tl/

What: src/tl/d2.c, gfx.c, d3_tools.c, d3_io_t.c, d3_sm.c, d3_interface.c, options.c, d3_mat.c, d3_vtx.c (the units
with 20 % or more of their lines switched), the TL branch only, the exe file without the TL branch; one CMake
REPLACE each. Done by preprocessing only the switch (an unifdef of `DCP_TARGET_tl`), so each side's token stream is
unchanged.

Prototype: built for d2.c and gfx.c, then for all 46 shared units that have TL blocks: exe and server equal, tl
8386 (unchanged), build exit 0. The token streams are the same, so the declaration set is the same; the line
shifts in the exe files do not reach any `__LINE__` site (the `#line` anchors hold, and the exe stayed equal).

Diff of the 46 prototype copies against their exe halves (changed lines / the exe half's lines): d2 1926/5798,
d3_tools 761/2625, sv 437/7747, d3_io_t 393/882, main 286/5498, d3_interface 273/1525, options 249/1235, d3_sm
237/610, gfx 133/991, d3_vtx 121/495, d3_mat 113/241, f3init 66/4391, he_person 57/7750, lcdom 49/8829, ..; 25 of
the 46 differ in 15 lines or fewer.

Judgement: right for the d2 unit (d2.c, gfx.c: the image's own evidence makes the TL's d2 a new version, and
surface.c / shp.c are copies already) and for the d3 units that are a third or more rewritten (d3_tools, d3_io_t,
d3_sm, d3_mat). Wrong for the game units (sv, main, he_*, lc*, cm*): 46 copies would duplicate 150k lines to carry a
few hundred differing ones, and point 1 says the game was one source. Risk: none to the bytes (prototype); the cost
is that a later fix to shared code of a copied unit must go to both files (the exe side is finished, so rarely).
Effort: mechanical, an hour per batch with the build as the judge; the comments in the dropped branch need care
(a few TL notes sit in exe branches and the reverse).

### C. Remove the dead blocks

27 blocks / 94 lines in the swapped exe units and the always-true one in src/tl/d3_fl.c. Prototype: byte-neutral.
The TL notes in them are stale (their TL forms live in the src/tl/ copies). Effort: minutes.

### D. A Direct3D 8 device header instead of d8_com.h

What: a header that includes only <d3d8.h> (not <d3dx8.h>) and declares `extern LPDIRECT3DDEVICE8 d8_Device`, for
the four shared units; their 49 D8COM / D8RES calls become the real `IDirect3DDevice8` / `IDirect3DVertexBuffer8`
vtable calls (`d8_Device->lpVtbl->SetTexture(d8_Device, ..)`, or the SDK's `IDirect3DDevice8_SetTexture` macros);
d8_com.h keeps only D8COLOR_RGBA and the two vertex structs, or goes. If B copies d2, gfx, d3_tools and
d3_interface, those copies include d8_vesa.h directly (no <d3d.h> in them at all) and only sv.c needs the device
header.

Prototype: `#include <d3d8.h>` under the switch in the four units: build exit 0, nothing fell (thousands of SDK
declarations in front, so these four are not sensitive at that shift). The call rewrite itself is not built; vtable
calls compile the same through either struct, so the risk is the declaration count only (a removed D8COM typedef and
members shift what follows), judged by the build. Effort: an hour or two.

### E. A natural switch name

What: `#ifdef TL` (or `D3D8`, `GG_TL`) in the code, CMake defining it. Byte risk none (the preprocessor, same line
count if done by substitution). But nothing in the images names the original's switch, `DCP_TARGET_<target>` is the
project's convention for all three targets (and tools/tl/declscan.py builds on it), and a new name would be as much
ours as the old. Not worth it.

### F. A coordinate macro for the d2 interface

What: `#define D2COORD short` / `int` by the switch in d2.h, and the 9 d2.h / 6 cm.h prototype pairs become one
(`int d2_OpenPic(D2COORD x, D2COORD y, int pic)`); the globals `d2_ScreenHVar` / `d2_ScreenWidth` / the mouse
pair likewise. A macro, not a typedef: a typedef is one more declaration in every unit including d2.h (k = 1, which
drops sensitive functions: notes/vc6-matching.md lists k in {0, -1, -2, -8, -9} as the safe values for d3.h). The
same parameter count keeps k = 0. Struct members do not fold this way where the exe has padding the TL has not
(`short w; char pad10a[2];` against `int w;`): the member count differs. With A the call sites need no macro at all.
Effort: small; risk: low (k = 0), judged by the build.

### G. src/tl/ as a full tree

What: every unit the TL compiles under src/tl/. Prototype B shows it is byte-neutral, but it contradicts the
evidence (point 1) and doubles the game. No.

### H. ICF twins instead of moved functions

What: the ten functions defined at both places in both builds (the twin under a name of ours, its comment saying the
image proves only the survivor), no switch. Risk: high now: every added function enters the exe's /OPT:ICF array and
reshuffles the exe's survivors (notes/vc6-data.md, "How LINK 6.00.8447 /OPT:ICF picks the survivor"); the exe's
array is fitted and its survivors would move. Effort: small to write, large to fit. Only as part of the ICF fitting,
if that fitting reproduces the original's array for both images.

### I. Macros for the dropped engine API in the TL's headers

What: where the TL has no call of an exe function (d3_RelightObject / d3_RelightObjects, d3_InflateObject, the
dirty-rectangle calls), a TL header defines it as an empty macro after its prototype (`#define
d3_RelightObject(o) 0`), and the game call sites lose their `#ifndef` (28 relight / deflate blocks, more for the
dirty rectangles). That is how a separate TL engine header would have made the game sources compile unchanged.

Prototype: ch.c (11 blocks) and ecmd.c (3) without their relight `#ifndef`s, with `#define d3_RelightObject(o) 0`
and `#define d3_RelightObjects(o) ((void)0)` under the switch after their includes: build exit 0, exe / server
equal, tl 8386. The `if (obj)` left around the vanished call compiles to nothing. Macros count no declaration, so
the set is unchanged if they sit after the prototypes (a function-like macro defined before a prototype of the same
name would break the prototype: they belong at the end of the TL's part of d3.h / d3_light.h, or in a TL header
included last). Risk: low, judged by the build. Effort: an hour for the 28 relight / deflate sites; the dirty
rectangles and screen clears the same way where the TL's call is wholly gone.

### J. One definition of D2CLICK_TEXT

It is defined in d2.h, cm.h and menu.c. A single home costs an `#include` (1 declaration per unit that does not
yet include it): keep the copies, or move the macro to a header those units already include. Cosmetic.

## 4. Recommendation

The current form works and is honest: every switch carries its image address, and nothing in it is wrong for the
bytes. It is heavier than the original probably was in two ways, both fixable without risk to the bytes:

1. **Before the fitting, cheap and byte-neutral:** C (dead blocks, minutes) and A (the fold sweep, then reading the
   79 folded texts; 733 lines and 79 switches fewer). A moves the game units toward "one source, different headers",
   which is what the evidence says.
2. **Before the fitting:** I (empty macros for the dropped engine calls in the TL's headers; 28 relight / deflate
   sites, then the display ones). Same direction.
3. **Before the fitting:** B for the d2 unit (src/tl/d2.c, src/tl/gfx.c) and for d3_tools, d3_io_t, d3_sm, d3_mat
   (each a third or more rewritten). With d2 / gfx / d3_tools / d3_interface copied or folded, D (the Direct3D 8
   device header) shrinks to sv.c; then d8_com.h can go. Order: A and I first (they shrink the blocks), then B on
   what is left, so the copies carry fewer stale exe-side notes.
4. **Not now:** H (ICF twins for the ten moved functions) belongs to the ICF / link-layout fitting itself: it is the
   natural form, but it changes the exe's ICF array; do it only if the fitting reproduces both images' survivors.
   E (renaming the switch) and G (a full src/tl/ tree): not at all. F and J: only if A leaves prototype pairs that
   still need them.

Why before the fitting: the declaration-set fitting measures ordinals mod 64 in front of each sensitive function,
and A, B, C and I keep both targets' bytes (judged by the build) but change which file holds what and which text
a target compiles. Doing them first means the fitting is done once on the final file layout. Each step is judged by
`dcp build` and `dcp check` of all three targets, as the prototypes here were. None of it is needed for the bytes;
it is worth it for readability and for being closer to the original's form.

## 5. Done (2026-12-12, after this evaluation)

Steps C, A, I and B were carried out, in that order, each judged by `dcp build` (exit 0, exe / server equal, every
check ok) and, for A and I, by the TL image itself: the built GildeGold_TL.exe stayed the same file (sha256) after
every step, so no TL draft changed either. Counts after: 287 switch blocks (and the 3 `#if defined(..)` forms) in
58 files, 181 in 37 src/*.c files, 104 in 21 headers, about 4400 lines inside them (before: 555 + 3, 10846 lines).
tl stays 8386/8486; exe gained one byte item (sv_FrameCb, below).

- **C**: the 27 dead blocks (94 lines with the always-true one in src/tl/d3_fl.c) removed.
- **A**: 19 blocks of the game units fold into one text, 105 lines. The sweep tried, for every plain
  `#ifdef / #else` block of the shared game units (the six units B copies were left out; ch / cm and most of
  cmscene were also tried with their else-less blocks, none folded), the TL's text for both, then the exe's. The
  guard alone is not enough for an exe-text fold: it changes the TL's text, and a fold into a TL draft is invisible
  to `dcp check tl` (seen in d2.c: `int d2_OpenForm(short x, ..)` "folded" into the TL's draft). Hence the TL image
  sha256 test. 34 folds passed it; 15 were not kept because they only moved a declaration's type into the other
  target (the local d2 prototypes `d2_CreateWinText` / `d2_CreateChildWindow` / `d2_WinOpenPic` and `extern int
  d2_ScreenWidth / d2_ScreenHVar` in contacts2, menu, options, pokerwin, shot; he_OpenEventSlot's parameters): such
  differences belong to the headers, and the exe would declare a type it does not have. Kept: d2_WinOpenPic /
  d2_MoveObj calls without the exe's casts or temporaries (lcamt 3, lcdom 2, townwin, sv), main_ChooseCity's
  viewport from the globals, MENU_SHORT as the cast for both (the identity on the exe's shorts), ai_LeaveGameScreen's
  `int w, h`, hst's four direct `d2_WinsTbl[win].visible` stores, and three statement orders the exe compiles alike
  (sv_MessageBoxGreen, ai_PokerWindow2, and ob_HandleBepflanzung's `x = 0; z = 0;`: point 6's ordering block is the
  TL's order in both, the exe's bytes do not depend on it), and sv_UnreadBss6[2] + sv_FrameCb in the exe's .bss too
  (0x6f234c, now in decompanion/addrs/exe.txt and byte). Locals left unused went (hst's vis, main_ChooseCity's w / ht);
  ai_FamilyTreeWindow's `short t` stays (ai_CharInfoPanel's declaration set falls without it).
- **I**: `#define d3_RelightObject(obj)` / `d3_RelightObjects(obj)` (empty) under the switch at the end of
  include/d3_light.h replace 23 blocks (ch 11, ecmd 3, cm 2, lcdom 2, d3_interface, he_b, lc, main, rd).
  Not done: d3_InflateObject (the TL's src/tl/d3_engine.c defines it: a function-like macro breaks the definition;
  ch_InflateModel and cm.c keep their blocks), d2_AddDirty (src/tl/d2.c defines and calls it; sv.c's 11 and
  cmscene's 1 dirty-rectangle blocks stay), d3fl_SetDetail (cmscene's block also differs in statement order).
- **B**: src/tl/d2.c, gfx.c, d3_tools.c, d3_io_t.c, d3_sm.c, d3_mat.c (198 blocks resolved; the TL branches'
  directive comments kept as plain comments in the copies), six CMake swaps, reason in notes/build-reasons.md
  (Target tl, units). The notes at the functions stay in both files (the exe files still describe the TL's forms
  at their functions, with tl: addresses).
- **D**: not done, and the prototype in section 3 D was wrong: after the DirectX 6.1 `<d3d.h>`, `<d3d8.h>`
  compiles to nothing (its body is under `DIRECT3D_VERSION >= 0x0800`, and `<d3d.h>` set the version first), so
  "builds, nothing fell" measured an empty include. With the version forced, d3d8types.h redefines _D3DVECTOR,
  _D3DMATRIX and the render state enums (C2011). d8_com.h stays for sv.c, d3_interface.c and the two copies; a copy
  could drop `<d3d.h>` for d8_vesa.h, but that changes its whole declaration set (left to the fitting).
