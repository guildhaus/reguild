# TL drafts by cause

The sweep of the shared causes across every TL draft (GildeGold_TL.exe). Each draft's `dcp diff tl` was bucketed by
the kind of its differing pairs (a call whose target dcp compares by raw address, a library alias, a field offset,
a frame offset, a constant, a register, a data reference, an opcode or structural change); a draft takes the first
cause of the list below that explains it. "differing bytes" is dcp's `differing` summed. Function-specific causes
are only classified here: they are the per-unit workers' starting list.

## What the sweep fixed

| commit | shared cause | dcp status tl after (byte / draft) |
|---|---|---|
| (start) | | 5533 / 1155 |
| f5fd4212 | callees not in decompanion/addrs/tl.txt, compared by raw address (411 game functions, 15 D3DX dispatchers, 18 library functions) | 6123 / 1009 |
| dff445d6 | D3BGF layout (0x2a4 bytes, three callbacks) | 6132 / 1002 |
| 4777a5d6 | D2OBJ / D2WIN layout; the d2 tables and 35 globals in decompanion/addrs/tl.txt; the D3BGF gap cut at its field starts | 6372 / 894 |
| 83b77d7a | D3FLMAP layout (0x8038 bytes, tiles of 0x1f4) | 6370 / 895 (4 new byte, 6 ICF flips deferred) |
| bd3236e4 | D3OBJECT flag bits: the TL's four flag bytes as one bitfield run, the mask sites through D3OF_* (include/d3.h) | 6434 / 869 |
| ab36ce5c | d3_MatMul43 / d3_MatTranspose / d3_MatInverse are D3DX8 calls in the TL (include/d3_vec.h) | 6478 / 859 |
| 50879530 | D3SCENE 0x3dc bytes (no hardware byte; include/d3_types.h) | 6526 / 835 |
| 164c5b36 | D3PARTSYS: points / polys after particles, the emitter bytes 8 further (include/d3.h) | 6555 / 829 |
| 1d165cf1 | D3SKYLAYER: next before flags (include/d3_sky.h) | 6563 / 827 |

Round 8 (2026-12-13, the off-size drafts): gm_LoadTables byte (the TL's extensions update through a pointer, found
by diffing the exe's and the TL's originals); d2_DrawWindow and d3sm_ShadowCB to or toward the image's size;
d3fl_PrepareWater's region walk fixed in meaning (reg < 0xff, unsigned test). dcp status tl: 8426 / 67. The open
off-size drafts and their causes: notes/tl-layout-deferred.md (round 8 paragraph), notes/vc6-matching.md
("Frame slots and register homes").

Round 9 (2026-12-13, the exe-vs-TL original diff): tools/tl/exetldiff.py disassembles each TL draft in both
originals (GildeGold.exe at decompanion/addrs/exe.txt's address, GildeGold_TL.exe at decompanion/addrs/tl.txt's, each to its next entry),
names every address through the target's own table (a literal no entry starts at by its bytes, a branch inside the
function as `L`) and compares the two instruction lists; with --ours it compares our TL build with the TL original
the same way and tags each hunk `drift` (the exe's original agrees with the TL's there), `port` (ours is the exe's
code there and the TL's differs: a TL change not reconstructed), `tl` or `/reg` (registers or frame slots only);
--table prints the counts once more with registers, frame slots and callee-saved pushes / pops masked ("alloc
masked": what allocation cannot explain). `python tools/tl/exetldiff.py --table` (capstone; dcp on PATH).

Classes of the 67 drafts (after round 9): (a) the two originals equal modulo addresses: 2 (ai_CalcMeisterWache,
ai_CalcMeisterDiebe, the declaration-set casualties of notes/tl-layout-deferred.md: our TL differs by its C1
ordinals, not its source); (a1) equal modulo registers / frame slots, (a2) modulo those and displacements: 0;
(b) the originals differ: 52 (every one by the TL's own layouts at least: D2OBJ / D2WIN records, the TL's
D3FLMAP, D3DX calls); TL-only (no exe counterpart, out of scope): 13 (d3fl_BuildLayers, d3anim_WriteVerts,
d2_LoadBank, d3iot_ExpandVerts, d2_QueueShape, d8_CreateDevice, d3_DrawObject, d8_EnumAdapters, d3_ResetDevice,
d2_DrawShp, d3anim_GetMesh, d3fl_Prepare, d2_PlanTiles). No class (b) draft has an unported TL change left that
the masked compare shows as code: ours against the TL with allocation masked is 0..3 hunks for 23 of the 52 (frame
sizes, one load's place, push order), and every `port` hunk read was a register choice (ours keeps the exe's
register where the TL's allocation moved). The exe-vs-TL diff is the lever for drafts whose TL source is still
the exe's in a spot; for these 52 the TL source is already ported and what is left is allocation, frame slots and
operand order, which the masked compare locates (a `sub esp` hunk = a frame slot; a product order = parentheses).
Made with it: d3_CornerCB 1356 -> 312 differing and +32 -> -16 (the image's frame 0x78: x and y out of the dead
parameter slots), d3_GetBoxVerts 36 -> 15 (the corners' sums parenthesised). dcp status tl: 8426 / 67.

Round 11 (2026-12-13, sv): sv_OpenBook byte. Its `count > 2` was a misread, not a TL change: the image's
`mov eax, [esp + 0x14]` at tl:0x51d7a4 stands before the RedrawView call's `add esp, 4` and reads i's slot (0x10),
so the TL tests `i > 2` as the exe does; the frame slot and ebx hunks followed from it (vc6-matching, Counters).
Before calling a hunk an allocation difference, recompute every `[esp + N]` against the pushes pending at it.
sv_TabButtonRow / sv_ButtonRow stay drafts (the allocation they need and the variants ruled out: src/sv.c,
sv_ButtonRow's note); sv_TabButtonRow is still 336 (raw 323, the image's 319).

Round 12 (2026-12-13, the twelve near misses): ai_BuildTownMap byte (8429). Seven of the twelve are commutative
operand orders that C2's sort key decides from symbol / temporary ids (vc6-matching, "The hash in a commutative
operand's sort key"): measure the ids with `c2ids --line N --keys` / `--vn` per variant (a scratch wrapper that
finds the line in each variant) before running dcp try; a lever is a code-neutral spelling that moves the right id
by the right amount, and C1 blocks (disabled code) only move all optimizer ids by 32. ai_BuildTownMap needed +4
VN ids (its first clear loop on j) and one block (a disabled trace). Still open, each with the needed shift in its
source note: ai_AlchemistWindow (t's product into [0x400 + G/2 - 12, 0x400 + G/2) with u and r outside),
tex_Load (the copy's delta temporary 0x401 needs two ids fewer), d3anim_CalculateAnimNormals (index 0x807, the
exe's copy 0x800: 7 strength-reduction temporaries more from the TL's points / indices loops), d2_ReadBmpPixels.
Register / rover / slot cases: d2_StepAnims (one rover step), d2_DrawWindowText (a flags copy gives the dword
load; `id += o->w` the registers but a folded load), ai_DrawStatisticsCharts (not declaration-set sensitive,
0..63), d2_PlanTiles (the image's memcpy does not kill the address-taken n), par_Draw (the offset temporary
shares vs / ps's slot in the image). d3_GetBoxVerts not retried (2304 variants of round 9). d3anim_CreateMorphAnim
is class (ii), already in tl-layout-deferred.md (byte only at some declaration counts mod 64); not worked.

Round 13 (2026-12-13, d2's off-size drafts): meaning first, read from the image instruction by instruction.
d2_OpenForm 1648 -> 4 differing: the TL opens a picture item with d2_FindPic's result untested, lays the version-0
font's fnt != 0 arm first and moves the form when x OR y is set (exetldiff's `drift` / `port` hunks were these);
then the version-0 parent read twice, the margins in the exe's order and one disabled sum of 10 terms (ours, C1
blocks) for two commutative orders; the four d2_Objs_ptr[o] SIB stores stay (their id window excludes the parent
sum's). d2_DrawTextLine 1444 -> 1109 (first 0x188 bytes equal): `font = -1` at the top (the -1 store read through
its pending pushes is font's slot, not the headline picture's) and the in-loop start from `saved = w->flags`; left:
the segment offset in edi (ours y). d2_RedrawView, d2_CreateWindow, d2_DrawSlider: every instruction of the image
is accounted for modulo allocation; their size differences are allocation, not meaning: RedrawView's caption mode
spilled in the image (8-byte stores, `mov eax,[slot]; or al,8; mov [slot],eax`, the 25 bytes), CreateWindow's
index in a slot (frame 0x60 against 0x5c; c2trace: j 42 / const 0 41 / flags 38 for {ebx ebp esi}, the image
serves flags before j), DrawSlider's spr0->h hoisted above the greyed test by head merging (the image's greyed arm
picks eax for it, one rover step apart) and the arrows' sums' operand orders. d2_DrawWindow: slot permutation only.
dcp status tl: 8429 / 64.

Round 14 (2026-12-13, d3_fl's drafts): meaning and declarations read from the image. d3fl_MakeLight 1772 -> 2
differing (the map->height[idx] operand order left; dead-block id sweeps over a whole 0x400 period and local
declaration orders do not flip it): min(0xff, c) clamps (jbe), layers[k] indexing (the pointer at the first
field), h read before lp, v / rc / gc / bc as block locals of the layer loop (the image's shared slots; frame 0x84
-> 0x70), n a D3VECTOR4, v++ before i++. d3fl_DrawWater 1428 -> 141 (masked 33 -> 14 hunks): min(0xff, c), the
region's f assigned inside the p.x sum (fst), v++ before x++, the draw loop's texture in a local; left: allocation
and load order at the head and the draw call's arguments. d3fl_BuildLayers 5260 -> 4730 at the room's size (masked
73 -> 9): the diagonal bit with & 0x80 (jns), the uv stores through map->lightofs, the jitter's
((float)rand() / RAND_MAX), loop init / step orders, nv before blendAdd, attr[0] before attr[1]; left: slot
sharing and three allocation hunks. d3fl_PrepareWater unchanged (3328, masked 43): the diagonals loop's `(j + 1)
& map->mask` needs one C1 block more (first id 0x7c0), which breaks the mask loop (51 hunks); the rest is
allocation (t reloaded in both arms after the TileRegions alloc, the image once at the join, tl:0x4373c1). d3fl_MakeDivide (28) and
d3fl_Prepare (21): no change (the store's association and the prologue's push edi). dcp status tl: 8429 / 64.

Round 15 (2026-12-13, d3_anim's and d3_io_t's drafts; the table's differing and room columns updated for these,
its hunk columns are round 13's): d3iot_LoadBGF 2598 -> 1: one `if (m) { flag, Finish, return m; }` per
d3_FindBGF lookup as the exe's (the image jumps into the merged second copy, tl:0x4419a2) and bv.x's products
s2 * t2 first; left the reorder loop's SIB order (tl:0x442030, an optimizer id window: the IV's temp hashes 0x740,
desc.polys' 0x340). d3iot_ExpandVerts 977 -> 24 and back at the room's size: both point walks take the refs row
by index, `r = &refs[i * max]` (r in ebx through the corner loops, tl:0x4411b0); left frame slots only (refs and
cnt share 0x18 in the image, ours open refs' slot after three temps; spellings of the walks, the fills and the
frees do not move it). d3iot_CalcBounds 756 -> 276: radius and diagonal are the sqrt of the last vertex's d (the
image reloads d's home after the loop, tl:0x4409c4), `d = z * z; d += x * x + y * y` (tl:0x440993), the last
loop's own nverts > 0 test; left the `pop ebx` placement (tl:0x440abc) and the esp offsets it shifts.
d3anim_WriteVerts 3678 -> 3818 raw, masked hunks 55 -> 32, 4119 bytes against 4127: parenthesised weights load
first (tl:0x42eeaf), max(*radius, ..) (tl:0x42f122), the copy loops step v and uv before j, repeat[i]
(tl:0x42f1c5); left the slot loop's IV base (slot + 4 in the image: needs nextFrame to outrank the weight's 13
uses), S / B frame order (equal counts) and the point sums' operand orders. d3anim_GetMesh (70): the image's
joins need a `goto` to the final return and then put mesh in esi (84); not taken. dcp status tl: 8429 / 64.

Round 16 (2026-12-13, d3s's and d3_sm's drafts; differing and room columns updated for these, hunk columns are
round 13's): d3s_Project 2162 -> 1454 (masked hunks 48 -> 20, frame 0x104 as the image's): z0 / z1 through the
min / max macros (fld / fstp copies, tl:0x44dc12; x0 / x1 stay `if (!(..))` copies), the render part re-reads
slot->tex (tl:0x44df71), `vp.Height = vp.Width = ..` and `vp.X = vp.Y = 0` after MaxZ (store order tl:0x44e235),
the subset loop unsigned (jb), surf a block local of `if (!slot->simple)`; left the t arm's allocation (slot->iz0's
CSE spilled with a piece in ebx, cz0 in memory, tl:0x44ddf9). d3s_ShadowTriangle 780 -> 154 (masked 36 -> 7): the
exe's @original spellings of the top row and the `y += n` arms; left t kept in eax over the corner lookups
(tl:0x44b9bb) and the second count in ebx. d3s_TerrainShadowMesh 517 -> 53 (masked 38 -> 4, frame 0x30 as the
image's): dx / hs / dz and the start x / y are two four-float arrays (cell[4] / org[4]: the image's
[esp+0x20..0x3c], each fourth element and org[2..3] unreferenced), the height as a float temporary converted
before v->x (tl:0x44d511), v cleared after the vertex Unlock, the corner indices written out (k * (nx + 1) + i:
hoisted after the row's nx > 0 guard, tl:0x44d5dd; named a / b they are computed before it, or CSE'd inside the
loop), `idx += 6; ntris += 2;` in both arms (after the arms VC6 folds ntris into 2 * nx per row); left &v's push
scheduled before the clears (tl:0x44d41c). d3s_MeshFromMap 166 -> 374 raw at masked 11 -> 5 (frame 0x20 as the
image's): the same org[4] for the start x / y, the height temporary, the clears after nx / nz, idx[0] first; the
earlier 166 was a move-one-statement optimum on the wrong frame. Left two register choices (rect[0] / rect[2]
in edx / ecx at the head; nx + 1 by `inc` in the first triangle, ours `lea`, 2 bytes longer; `(WORD)` casts and
operand orders did not move it). d3sm_ShadowCB (1685): allocation only (s spilled to its own slot, frame 0x58 to
ours 0x54; radius before fl worse); not changed. d3sm_Build (24): the corner[3] sums load ax / ay / az first in the
image; a VN-zero index on corner[2], `(&corner[2])->x`, ax first, and `corner[3].x = ax; corner[3].x +=
corner[2].x` are all one code (a D3VECTOR a: 104). dcp status tl: 8429 / 64.

Round 17 (2026-12-13, the game / UI drafts with few masked hunks; differing column updated for these): three byte.
d2_DrawPointer: the pointer look read as a dword and masked (`*(int *)&d2_PointerLook & 0xffff`, tl:0x46655d; every
spelling on the short loads the word). ai_EspionageAmountCB: the click id through a local and the close button's
test repeating it (`click != -1 &&`, threaded away), its reference puts win in ebp and price in edi (tl:0x5a1caf
loads d2_ClickId into eax); the exe stays byte with the same text. ai_TutorialInitChapter3: 41 unused declarations
in front of it under DCP_TARGET_tl (the declaration-count tie-break of notes/tl-layout-deferred.md; 23 behind it keep
the rest of tutchap at its count), ours and code-neutral; reverted in round 18 (no dummy padding: the declaration set
is fitted once at the end with the final headers; the function is back on tl-layout-deferred.md's list, byte at 41,
43, 51 or 59). Not changed: d3_MirDrawObject (437) and d3_DrawObject: the
image keeps s->mesh in eax from `r += s->mesh->radiusAdd` to the loop guard, across the store to r; in ours that
store kills the CSE (r's address went to d3anim_GetMesh: `r += 1.0f` alone kills it, no store keeps it), so the
reload at tl:0x447971 stays. A separate non-escaping `radius = r + ..` gives the image's instructions (437 -> 100,
DrawObject 435 -> 60) but one slot more (frame 0x50 / 0x14 against 0x4c / 0x10): an escaped local conflicts with
every other local in the packer, block-scoped or not, and the image has r and the radius in one slot; nor
`#pragma optimize("a")`, a block-local copy, the scale statements moved, the arm's spellings. init_SetDetailLevel
(154): the TL's set-2 arm survives as the size test's copy (the last test jumps back, tl:0x50188b); without set,
separate ifs, a switch, nested forms all compile to ours (the later copy kept). ai_CreditListWindow (151) and
ai_ShowBldCarts (616): allocation only, the masked hunks are scheduling of the same instructions; CreditListWindow's
click-local and branch spellings do nothing; ShowBldCarts needs the const 0 (ai_BldCartCount = 0) in ebx coalesced
with i after the clamp: i = 0 written early gives the zero register but threads the clamp's guard (533), the init
loop indexed does nothing. cm_RunCouncilSession, ai_UpdateProdColumns, ai_AlchemistCandidates: not reached. dcp
status tl: 8432 / 61.

Round 18 (2026-12-13, the automated search: tools/search/climb.py ported to the Zig dcp, tools/search/idwalk.py
new; notes/vc6-quick.md section 5). Revert first: ai_TutorialInitChapter3's 41 + 23 dummy externs (round 17) removed,
the function back on tl-layout-deferred.md's list (no dummy padding: the declaration set is fitted at the end).
climb.py over the drafts, closest first (dcp try, or the fallback compile for K&R / #if definitions), then a
second driver on the middle and large ones: nine byte. d3fl_MakeLight (h = map->height before mask), d2_StepAnims
(the timer test through a float local, a->back read at both tests), ai_DrawStatisticsCharts ((height - 0x1e) / 2 at
its three uses; the exe stays byte), par_Draw (vs a block local: the offset shares ps's slot), d3iot_CalcBounds
(`0 < n`: 276 -> 0), d3fl_MakeDivide (the level-0 pass counts with j), d3fl_DrawWater (three moves and no tr local:
141 -> 0) by climb; tex_Load by an OURS-IDSHIFT block at its end (34 dead strcpy: +9 C1 blocks move the copies'
delta VN 0x401 -> 0x521; idmeter found no code-neutral spelling that moves the VN count). Closer, kept:
d2_DrawWindow 31 -> 4 (both frame loops count with saved, the side loop with ph, the plain arm first; the image's
slot sharing says saved holds the counter), d3iot_ExpandVerts 24 -> 12, d3s_ShadowTriangle 154 -> 126,
d3s_MeshFromMap 374 -> 253, d2_DrawWindowText 8 -> 7 (the flags through k). Found and NOT applied: byte or closer
forms that break the exe's copy of the same unit (ai_CalcMeisterDiebe TL byte with p = ch->target and the arms
swapped, exe 10; sv_ButtonRow 296 -> 171 / sv_TabButtonRow 300 -> 178 with unsigned locals; ai_AlchemistCandidates
via a w.win2 local; ai_AlchemistWindow TL byte by idwalk with three w.win2 locals + a 5-line if (0) tail, exe 3),
meaning changes (d3_ResetDevice 357 -> 198 rereads d3_CurrentScene across d3if_SelectScene; d2_DrawShp with nx
unsigned), and the declaration-set cases (d3anim_CreateMorphAnim 8 -> 4 by a declaration moved out of its block,
ai_CalcMeisterWache 10 -> 3 with half inlined: both left alone per the rule; --declset confirms their counts).
No move by climb: d3iot_LoadBGF (1), d3anim_CalculateAnimNormals (6), d2_OpenForm (4), ai_CharInfoPanel,
ai_ChangeProfessionWindow, d2_PlanTiles, d2_ReadBmpPixels, d3_GetBoxVerts, d3fl_Prepare, d2_MakeSurface, d3sm_Build,
d3_CornerCB, d3sky_Build, d3sky_DrawLayer, init_SetDetailLevel, ai_CreditListWindow, d3_DrawObjectCB,
d3anim_GetMesh (3 rounds each). idwalk (code-neutral VN walk): d3iot_LoadBGF's j * 0x38 temp 0x81d -> 0x818 in 7
rounds (needs 0x800..0x80c; counter renames move it by 1..2 each); CalculateAnimNormals' offset only moves up
(0x807 -> 0x828, needs 0x800). Not reached (stopped): d3_SetLightSet, d3s_TerrainShadowMesh, d3t_GetFootprint and
the larger drafts (d3s_Project upward). dcp status tl: 8439 / 54.

Round 19 (2026-12-13, the link stubs at the end of src/tl/d8_vesa.c). The block defined, not in the image, only so
that the TL linked: d3d_Error, dd_LockNoWait, dd_Unlock (the exe's DirectDraw layer), d3_LightRemoveRecords (the
exe's software lighting), d3fl_Flush (the exe's floor cache), the data d3d_D3D, d3d_Device, d3d_hr_ayu7, dd_WVar,
dd_HVal, dd_Page, dd_StridePixelsVal and the counter d8_StubCalls. With the block removed the link missed three:
dd_Page (d2_AddDirty), dd_StridePixelsVal (d2_DissolveStep), both in src/tl/d2.c, and d3_LightRemoveRecords
(d3_DeflateObject, src/tl/d3_engine.c); the other ten were named by nothing the TL compiles any more (d3_interface's
users sit under #ifndef DCP_TARGET_tl, src/tl/d3_engine.c no longer calls the lock / flush functions). None of the
three referencing functions is in the image (decompanion/addrs/tl.txt), and the TL has no page or stride datum under another
name: they are exe code the copies kept. Deleted from the TL copies: d2_AddDirty, its only caller here d2_DrawPic
(itself called by nothing in the TL), d2_DissolveStep, d3_DeflateObject (nothing calls the last two). The data the
image holds stay (d2_Dirty tl:0x71b89c, d2_rRectDirty tl:0xfe58e0). No stub is left; dd_EnumDrivers above it stays
(the Rich header's import-library count). All three targets unchanged: exe 7377/7377, server 1116/1117, tl
8439/8493, nothing fell. No other link stub of this kind in src / include.

Round 20 (2026-12-13, climb.py over the drafts not searched in round 18, the shared-source forms of round 18
revisited; the `if (0)` id-shift block allowed again for a function's own ids, tag OURS-IDSHIFT). Seven byte.
d3s_Project (1454 -> 0: the box loop counts with m, not k), d3_DrawObject / d3_MirDrawObject (435 / 437 -> 0: `float
r` declared in the drawing block; round 17's escape explanation was wrong), ai_UpdateProdColumns (844 -> 0: the
first loop through a column pointer t; the exe stays byte with the same text), all by climb.py with dcp try;
d3_SetLightSet (26 -> 0: `d3i_Levels_arr[n = (set + 1) % 7]`, by the fallback climb; the exe falls with it and an
exe climb from that text finds nothing, so the TL form is under DCP_TARGET_tl, exetldiff b 17);
ai_AlchemistWindow (2 -> 0: round 18's idwalk text, three code-neutral w.win2 copies and a five-line OURS-IDSHIFT
tail, under DCP_TARGET_tl: the exe goes to 3 with it, exetldiff b 143; the tail alone gives 6..8). Closer, kept:
d3fl_BuildLayers 4730 -> 2621 (nblend / nunique cleared after the frees), ai_AlchemistCandidates 1213 -> 1194
(the portrait ys from y under DCP_TARGET_tl: the image's lea [esi - 0x19] / [esi - 0x17], the exe keeps py).
Ruled out: sv_ButtonRow / sv_TabButtonRow's unsigned locals (round 18's 296 -> 171 / 300 -> 178) are a meaning
change, the TL's divisions are signed (cdq / sar, tl:0x51c401); without unsigned no move (285 / 206 only with
meaning breaks); the TL keeps wmax in memory in the label loop and in ecx after it (the exe: ebx), the counter in
edi. ai_CalcMeisterDiebe / Wache left for the declaration-set fit. Climb's other best rows were meaning changes and
not taken: d2_RedrawView 505 (float locals for int fields), d2_CreateWindow 661 (win->flags cached across
d2_MakeSurface, the image rereads it at tl:0x4620e8), d2_DrawSlider 1009 (w->x cached across calls, the image
rereads [esi + 0x10]), d2_DrawTextLine 912, d3anim_WriteVerts 2214 (float reassociation), d2_LoadBank 1287 (`if (1
!= 0)`), d3t_GetFootprint 280 (the first loop's counter renamed leaves the second loop's i unset),
ai_ShowBldCarts 42 (txt_Format moved into the 'D' arm), d2_QueueShape 608 (two moves alone 613 -> 579 by the
fallback, an FP reassociation for the rest), d3sm_ShadowCB, d3fl_PrepareWater, d8_CreateDevice, d8_EnumAdapters.
No move (3 rounds, and a second fallback batch with seed 7, beam 8, 5 rounds): d3sky_Build, d3sky_DrawLayer,
d3_CornerCB, d3s_TerrainShadowMesh, d3sm_Build, d2_MakeSurface, d3fl_Prepare, d3_GetBoxVerts, d2_ReadBmpPixels,
d2_PlanTiles, d3iot_ExpandVerts, d2_DrawWindowText, d3anim_CalculateAnimNormals, d2_OpenForm, d3_DrawObjectCB,
d3anim_GetMesh, d3s_ShadowTriangle, d3s_MeshFromMap, init_SetDetailLevel, ai_CreditListWindow, d2_DrawShp. An
id-shift sweep (an `if (0)` block of 1..40 copies of one of four of the function's statements, at the top or the
end; d3iot_LoadBGF up to 160) found no byte for d3iot_LoadBGF, d2_OpenForm, d3anim_CalculateAnimNormals,
d2_DrawWindowText, d3iot_ExpandVerts, d2_PlanTiles, d2_ReadBmpPixels, d3_GetBoxVerts, d3fl_Prepare,
d2_MakeSurface, d3sm_Build. cm_RunCouncilSession (5597): the exe's and the TL's originals agree up to +0xa7d, and
the TL's first real difference is the holders loop's constant register (tl:0x4c75ec mov edi, 1: the TL keeps the
1, ours the 0; everything after follows). climb's `npresent = 0` moved above the second cm_LoadVoiceBank gives 33
in the TL but takes the exe from byte to 29, and the image stores npresent's 0 where the exe's text has it
(tl:0x4c74a8, after the test of a->used): not taken. `--declset` gives 4 at five extra declarations: a
declaration-set case, for the final fit. dcp status tl: 8445 / 48.

Round 21 (2026-12-13, per draft the first real divergence read from `dcp diff tl`, its cause from
notes/vc6-matching.md, targeted `dcp try` batches, climb.py only from a hypothesis seed). Four byte, one closer:

- d3_DrawObjectCB (80 -> 0): the frame-stamp case is the first arm of an if / else-if with one final `return
  m->flags`, so ebp is pushed behind the surf test as in the image (tl:0x4316e0, shrink-wrapped behind the guard);
  the y sum's member read parenthesised (climb.py) to tie the z sum's address temporaries (tl:0x4317cf).
- d3_ResetDevice (357 -> 0): the result is a char local, 0 at the top (xor ebx, tl:0x434123), 1 after the restore,
  one `return ret` (mov al, bl, tl:0x43428e); the early `return 1` gave its own epilogue.
- d3t_GetFootprint (396 -> 0): both height loops index m->points[i] instead of walking a pointer p; the
  strength-reduced pointer then starts in the preheader behind the guard as in the image. Parens on the second
  sum's first product are ours, an id lever.
- d3sky_Build (308 -> 0): the index loop's tests read i = y * 8 + x (the pushed indices stay x + .. + y * 8), so
  fog[i] shares the first loop's walk and distance ([esp + 0x1c], tl:0x44ec35, s in edi); i unsigned (climb.py)
  sorts the walk before the distance in [ebx + edx] (tl:0x44ec3d).
- d3sky_DrawLayer (208 -> 10): rows counted with y, i = y * D3SKY_COLS + x, the fields stored in order (sx first).
  Left: the image stores (right - left) before loading top for dy (tl:0x44e6b3); 24 dx / dy spellings and all 24
  orders of the four statements before the loop leave it (scheduling).

Diagnoses of the drafts that stay (first real divergence -> cause class):

| draft | diff | first real divergence | cause class |
|---|---|---|---|
| d3iot_LoadBGF | 1 | `cmp [ebx + edx + 0x28]`, tl:0x442030: SIB order | ids: the SR offset temp (0x81d) must land in 0x800..0x80c; `if (0)` shifts by 32 cannot change its residue |
| d2_DrawWindow | 4 | reload order `mov eax, [esp + 0x48]` vs edx at +0x49c | ids / reload order |
| d2_OpenForm | 4 | d2_Objs_ptr SIB order | ids |
| ai_CharInfoPanel | 4 | reload order esi / ebx | declaration set (list) |
| d3anim_CalculateAnimNormals | 6 | `[esi + eax + ..]` SIB order (0x807 vs 0x800) | ids |
| d2_DrawWindowText | 7 | object-walk sum at +0x13cf: the image adds o->w (loaded unfolded into edx) to the o->x CSE | the sort puts a load before a leaf, so o->w is a leaf (CSE / variable) or a non-folding `+=` in the original; 26 forms (+=, holders, casts) give 7 or the fold (893); FontHeight / HelpY follow |
| ai_ChangeProfessionWindow | 9 | ebx / edi reload order at a loop head | declaration set (list) |
| d3sky_DrawLayer | 10 | `mov [esp + 0x10], edx` (right - left) before `mov esi, [ViewportInfo + 4]`, tl:0x44e6b3 | scheduling |
| d3iot_ExpandVerts | 12 | frame slot [esp + 0x38] vs [esp + 0x24] | frame slot sharing (refs / cnt) |
| d2_PlanTiles | 14 | `rep movsd` count register (ecx vs eax) | register allocation |
| d2_ReadBmpPixels | 15 | test sum p[0] + p[1] + p[2], the image's sorted order p1, p0, p2 | ids: C1 canonicalises the terms (all 12 orders the same VNs); p + 2 / p + 1 are made 4 apart and tie, the tie keeps p2 first; the original makes p + 1 or p + 2 elsewhere (an earlier statement) |
| d3_GetBoxVerts | 15 | lea order and fmul product order at +0x25a | ids |
| d3fl_Prepare | 21 | `push edi; mov [esp + 0x10], ecx` before the fld st(2) block | scheduling / prologue push placement |
| d2_MakeSurface | 23 | tw / th in esi / edi swapped | register priority tie |
| d3sm_Build | 24 | corner sum operand order (fld [ebp + 0xc] first) | ids |
| d3s_TerrainShadowMesh | 53 | head: rect[0] in edx and rect[2] in ecx (ours ecx / ebp); the image clears v / idx / ntris before &v's push (tl:0x44d404) | scheduling of the head; all 120 orders of the five head statements and three spellings give 53 or worse |
| d3anim_GetMesh | 70 | the 0 exits join the anim return's pops with eax = mesh's 0 web; the anim mesh loaded to eax and copied to esi (mesh split) | return-web shape: v1 (`return s->mesh->dxMesh` after the if) gives the stock tail but its own xor-eax epilogue (152, +16); a goto / shared return gives 84; byte in TL round 75 (the stock in the else arm falling into the shared return, the test reading the field itself: see tl-layout-deferred.md) |
| init_SetDetailLevel | 154 | block layout: the image places the set-2 arm right after the size / map test (tl:0x50188b) and the `ai_GfxFloorLod == 2` test jumps back to it | block order; the earlier rounds' list of forms (ternary, switch, set-2 first, duplicated arms, goto, int / unsigned set) all compile to the same graph; byte in TL round 71 (goto into the arm plus the chain's own copy, see tl-layout-deferred.md) |
| ai_CreditListWindow | 151 | ebp / ebx and edi swapped from the prologue (the window pointer in ebp, the 1 in edi) | register allocation from the first web (ids or the declaration set) |
| cm_RunCouncilSession | 5597 | tl:0x4c75ec mov edi, 1 (the holders loop's constant register) | declaration set (list; `--declset` 4) |

The larger drafts not listed (d3anim_WriteVerts, d3fl_PrepareWater, d3fl_BuildLayers, d2_DrawSlider, d2_LoadBank,
d3sm_ShadowCB, ai_AlchemistCandidates, d2_DrawTextLine, d2_CreateWindow, d2_QueueShape, d2_RedrawView,
ai_ShowBldCarts, d8_CreateDevice, d8_EnumAdapters, sv_TabButtonRow, d3_CornerCB, sv_ButtonRow, d3s_MeshFromMap,
d3s_ShadowTriangle, ai_TutorialInitChapter3, d3anim_CreateMorphAnim, ai_CalcMeisterWache, ai_CalcMeisterDiebe) keep round 20's
diagnoses: climb's best rows there are meaning changes, the rest are on the declaration-set list. dcp status tl:
8449 / 44 (exe 7377 / 7377 image=equal, server image=equal).

Round 22 (2026-12-13, the large drafts walked block by block against the image, the small ones by targeted `dcp
try` batches). One byte, two closer (dcp's `differing` counts the shifted bytes; the non-jump changed lines of
`dcp diff` measure the structure):

- d2_DrawShp (283 -> 0): one final `return q` for the three cases, and the texture-tile arm counts with its own w
  (tl:0x46af5e, 0x46ae1c / 0x46ae37); the image's 0x12 bytes less were the second epilogue.
- d3fl_BuildLayers (non-jump lines 1015 -> 160): the image's frame says which values are separate variables
  (the unique / blend counts n / nb, the vertex index per pass nv / nbv, the blend pass's bidx / bxlim / bylim,
  the overdraw loop's own counter i in k's slot, tl:0x4353cc); stepping i before m wins the count tie for i.
  Left: mask in memory with the back edge's reload (tl:0x43531f), m / bestmask and two row temporaries in other
  slots, the vertex sums' operand order.
- d2_LoadBank (non-jump lines 448 -> 241): the min / max loop reloads f->n after every d2_GetFileShape call
  (tl:0x469de6). VC6 hoists the load for a same-unit callee it knows writes nothing, so the original's
  d2_GetFileShape counts as writing through bank: a dead `if (0) bank->n = 0;` there (ours, @original, the
  vc6-matching precedent of the callee summary) gives the reload, d2_GetFileShape stays byte. Natural spellings
  (ternary, a local, byte pointer, if / else, array form) keep the hoist. Left: mixed in its slot [esp + 0x18]
  (the image only ever stores 1 there, tl:0x469e20; dropping or moving `mixed = 0` is worse: 325 / 383), the 0
  in edi and maxw in ebx, the frame 4 bytes larger.

Tried without a move:

- d2_QueueShape: the image divides wf / tw and hf / tw by the float slot (tl:0x46ac50); ours turns the two
  divisions by one value into a reciprocal multiply. A float tw, a copy, a reciprocal local and `/=` all keep it.
- ai_AlchemistCandidates: the image's y walk is based on y itself (esi, win2 in edi); ours on y - 0x17 (edi, win2
  in esi). c2trace: win2 2377 against the walk's 2366; y forms, unfolded offsets, a py pointer, valueY and the i & 1
  test do nothing; a win2 local makes 1600 bytes.
- d3anim_WriteVerts: the image's strength-reduced base is nextFrame (+0x32c), ours weight (+0x368, 14 uses);
  inlining f1 / f2 moves the base to data, not to nextFrame.
- sv_TabButtonRow: c2trace wants wmax's piece in ecx; earlier rounds' forms stand.
- d2_DrawSlider: in the greyed arrow block (tl:0x45bbe2..) the image loads the two heights in the other order
  and swaps w->x ([esi + 0x10]) with a stack value between the sums; d2_CreateWindow: the index in [esp + 0x10] and flags in ebx (round 13's c2trace
  diagnosis stands); not attempted further.
- d3iot_LoadBGF (1): the inner loop as braces, `n == ..`, pointer arithmetic, used[n] set after, desc.npoly as
  the bound: 1 or worse. d2_MakeSurface (23): dead `if (0) tw = 0;` defs anywhere are removed before the
  priority tie and change nothing; th before tw neither.
- d3fl_PrepareWater (grow +16): the image packs 13 slots differently (c2frame: vmin / vmax share with the h0 /
  h1 temporaries); not attempted.

dcp status tl: 8450 / 43 (exe and server image=equal).

Round 23 (2026-12-13, the declaration-set phase begins): the survey of every draft's dependence on the declaration
count, per unit the counts that keep the unit's byte functions, the shared headers' sweeps and the forms tried are in
notes/tl-layout-deferred.md ("Declaration-set casualties", round 23). 35 of the 43 drafts do not depend on the count.
d3anim_CreateMorphAnim (8 -> 0): the TL's d3_anim.c writes the morph frames' copy as a macro (D3ANIM_COPY3, the
unit's other copies' form; the static __inline function was ours), one function's declarations fewer in front of it.
The other count cases (ai_CalcMeisterWache / Diebe, ai_CharInfoPanel, ai_ChangeProfessionWindow,
ai_TutorialInitChapter3, cm_RunCouncilSession) have no plausible lever in their shared units, and the shared headers
are locked by the sensitive byte functions of their other includers. dcp status tl: 8451 / 42.

Round 24 (2026-12-13, the TL's final headers): the TL-only prototypes local to their callers inventoried, a model of
each count-sensitive unit's keep set per include position, and a search over every subset / spelling of the moves
(notes/tl-layout-deferred.md, "Declaration-set casualties", round 24; tools/tl/declfit.py judges a combination over
every unit it reaches). ai_CharInfoPanel (4 -> 0): d2.h, d3_tools.h and shp.h now declare the TL's d2 / weather /
shape functions main.c, sv.c and d2.c declared (k 11 in lcamt). ChangeProfessionWindow, Chapter3, Wache / Diebe and
cm_RunCouncilSession stay: their constraints conflict with lcdom's, svtip's, f3gmt's and d3_anim's byte functions
(the reasons there). dcp status tl: 8452 / 41.

Round 29 (2026-12-13, the 9 drafts whose size differs from their room: each read against the image for a structural
difference, the relocation counts measured; climb.py (2 rounds) on d2_RedrawView, d2_DrawTextLine, d2_CreateWindow,
ai_ShowBldCarts, sv_TabButtonRow, 3 rounds on d3_CornerCB). One to its room, none byte:

- d3_CornerCB (1376 -> 1392 = room, raw 1379 as the image's; differing 312 -> 56; relocations 32 -> 33 = the
  image's): the fourth corner's test goes through `p = &c->pt[3]` as in the exe's d3_CornerCB (0x448dbb). The image
  reads d8_DisplayMode.Width twice there (tl:0x43d20d / 0x43d223, the +1 relocation) and loads every operand into
  a register before the sub; with c->pt[3] written out VC6 folds the two Width loads and subtracts from memory. It
  also gives the image's slots of t, x, y (0x24 / 0x1c / 0x20). p for pt[0] too (the exe's other p) is worse (1274,
  +48). Left: the anim loop's load order (tl:0x43cf4d) and SIB base / index orders; climb's best is 54 (the repeat
  loop counted with k).
- Relocation counts (DIR32 / REL32 fields: absolute operands, calls, jump-table entries, counted over each code
  range): after d3_CornerCB all 9 equal the image's. d2_RedrawView's -1 (round 10's count) is not there any more:
  46 / 46 with the jump table.
- Ruled out as structure, so the other 8 stay off-size by allocation: d2_DrawTextLine reaches its room with a
  segment pointer `D2SEG *t = &d2_TextSegs_tbl[j]` (climb, 1536 -> 1488, differing 978), but the image's
  relocations are the indexed form's (74: `[edi + d2_TextSegs_tbl + k]` at each access, edi the offset j * 0x10c
  from `xor edi, edi`, tl:0x45edfe; the pointer form has 60): not taken. sv_TabButtonRow reaches its room with
  unsigned wmax / step (climb, differing 195): the divisions are signed (round 20). ai_ShowBldCarts reaches its
  room by moving txt_Format into the 'D' arm (climb, 42): a meaning change (round 20); `twocalls` / `!=` forms of
  the same arm stay at 656 (283 / 296). d2_CreateWindow: d2_LastWindow stored before d2_LastWindowPtr (the image's
  store order, tl:0x462310) and `return d2_LastWindow` change nothing (842); climb's best caches win->flags (round
  20's meaning change). d2_RedrawView: climb's best (514) keeps o->highlighted in a float local across the shape
  calls (the image rereads [esi + 0x3c] for mode). d3sm_ShadowCB: the radius computed before fl (the image's fld /
  fdiv stands right after mem_Alloc, tl:0x44faf0) grows it to 2080; f = 50.0f / h->cell.x first 1667 at 2064.
- Three of the drafts need the same thing: a candidate c2trace rejects with `memory: savings 0 < 1` is in a
  register in the image: ai_ShowBldCarts' const 0 (lines count = 0 / for (i = 0)) in ebx, sv_TabButtonRow's wmax
  piece in ecx, d2_DrawTextLine's segment offset k#338 in edi. Not a compiler difference: byte TL functions have
  such pieces left in memory with registers free (d2_DrawTextBox: 10). So the original has one more reference to
  each (or a piece boundary less); none found in the image's code (every use there is one of ours).
- d2_DrawSlider (-16): head merging of spr0->h (`xor ecx, ecx; mov cx, [ebp + 6]` above the greyed test; the image
  loads it in each arm, tl:0x45bbf8 / 0x45bd23), and w->x read from the frame instead of [esi + 0x10]: allocation
  and block order over 13 sites of 3..12 bytes; d3fl_PrepareWater (+16, raw +20): 5..10 bytes each in the
  diagonals loop (tl:0x436bcf, round 14's id window), the strip loop's map->n (tl:0x43718b, ours stores it in
  two slots) and the tile part; d3sm_ShadowCB (+16): the image keeps a / b / c in esi / ebp / ebx and s / h / obj
  in slots in the triangle loop (s split: ebx and [esp + 0x20], frame 0x58; ours 0x54 now, against the source comment's "the frame is the
  image's 0x58", s in edi throughout).

Raw image after d3_CornerCB: 1458650 -> 1953155 bytes differ (everything behind 0x43cd80 moved by 16 against the
other drafts' errors; the metric only falls once the remaining 8 are at their room). /OPT:ICF (icfsim on the real
link, tl_link.py): 60 of 64 groups right, unchanged (the same 4 wrong: `return 0`, empty, cd3dxcodec's destructors
and deleting destructors). dcp status tl: 8452 / 41.

Round 30 (2026-12-14, the off-size drafts' "one reference more" lead, notes/vc6-matching.md "Which references
the priority / savings count"): the lead is refuted for invisible code. Dead stores, `if (0)` uses, self
assignments, `(void)x`, duplicated identical tests / stores and dead locals are removed before allocation and move
no priority (11 forms on ai_ShowBldCarts' dest: 164 / 36 each, bytes unchanged); `if (0)` id shifts k = 1..40 change
nothing there. Only forms merged after allocation count (both-arm statements cross-jumped: sv_TabButtonRow's
`+ step / 2` is counted twice, sav 12 -> 14). Measured per draft: ai_ShowBldCarts' image skeleton (diff 0 in
hkdiff, the zero in ebx included) needs only i below the row IV k#1bf (C2HACK `_i:-15,k#1bf:15` or `_i:-40`;
i = k#1bf + 20 now); `i = 0` at the top gives -19 (145 / 144) but VC6 then threads the clamp's arm past the loop
guard (a jmp, 656); a named row counter (y, y2), clamp spellings (>= 3, >= 4, 3 <), guards and probes left it at
656. d2_CreateWindow (round 5's `_j:-6`): j's terms are -39 through the surface blocks, +44 / +28 / +8 at its uses;
flags 38, const 0 41: no form tried. The other six not reached this round. No source change, no commit of code:
sizes unchanged (table of round 29 stands), dcp status tl 8452 / 41, raw image 1953155 bytes differ, /OPT:ICF 60 of
64 (icfsim unchanged, nothing refitted).

Round 31 (2026-12-14, the off-size drafts with the priority probe, hkdiff / hksweep / c2trace --prio; cut short for
another task): no source change, sizes unchanged (round 29's table stands), dcp status tl 8452 / 41. Measured:

- ai_ShowBldCarts: the probe's window is exactly an ORDER, dest > k#1bf > i (dest 164, i 164, k#1bf 144 now; the
  tie dest / i goes to i). `_i:-21 .. -60` gives diff 0, `_i:-20` or less 28, `_i:-90` 24 again;
  `k#1bf:10,_i:-11`, `k#1bf:19,_i:-2`, `_dest:30,k#1bf:25` give 0; k#1bf above dest (`k#1bf:21`) 37. i - k#1bf = 20 is
  the loop's own shape: the latch counts i twice (inc + the compare, +40 at P 5) against the IV's once (+20), the
  def blocks cancel (+6 - 2 against +4), every other block references both alike (blocks 9 and 16 through the
  i * 4 CSE temps temp#10e / temp#21a, one i reference each). So a form with i and the IV in the same blocks can
  not do it; the lever must reference k#1bf (or remove an i reference) in a block the other does not touch.
  Ruled out (hkdiff, all 36 = control or worse): `continue` for the button test, while / do-while loops, the
  CreateWinText pair written in both job arms (191 instructions, not cross-jumped), a named row y (k renamed,
  144), dest through a second local with an else, txt_Format moved behind the arms with a goto, txt_Format in
  both arms of the 'D' test (184, not merged). `i = 0` at the top (also `ai_BldCartCount = i = 0`, `= i`, while /
  do / goto loops after it): i 145, and with `_i:-2` on top the only difference left is the jump threading of the
  clamp arm (`mov [count], 3; jmp` against the image's `mov eax, 3; mov [count], eax; cmp eax, ebx`): the image's
  guard compares with the const-0 web in ebx, so the for-init form is right and only the order is missing.
- d2_CreateWindow (src/tl/d2.c): `_j:-6` (and -8 .. -40) gives diff 24, not 0: the callee-saved layout is the
  image's (flags ebx, 0 in ebp, i in the slot), the rest is scratch registers in the three desc / memset blocks
  (`lea edx, [esp]` before rep stosd, eax / ecx) and the tail. The image also splits i: a tail piece in edi
  loaded after the second mem_Alloc (tl:0x462270 `mov edi, [esp + 0x18]`) serves the three WinOpenPic calls,
  d2_LastWindow and the return; the pic / input stores reload the slot twice (tl:0x46219b, 0x4621b5). j's terms:
  +6 def, -39 through the surface blocks, +44 (pic, input, P 11), +4, +28, +8 (return).
- sv_TabButtonRow: no name pair (8 names x 6 deltas, --pairs) nor coordinate descent (10 names x 10 deltas)
  passes diff 23 (control 29; best `_row:-15..-60`: row to edx as in the image, but w#2 then takes ecx and the
  wmax piece of the entry / after-loop lines still finds no register). On top of `_row:-15`, single queue
  inserts (C2HACKQ N:+-40, N 1..34 swept) reach 17 at best (Q22:-40, Q34:-40). So the image's layout is not a
  priority change of the first-pass names: it needs the pass-3 piece wmax#2 (lines wmax = 0, the after-loop
  tests, step, wmax / 2) served into ecx, a split / interference matter.
- d2_DrawTextLine: the 48 bytes are mostly one head merge: the image hoists the strlen setup of both character
  loops (`or ecx, -1; xor ebp, ebp; lea edi, [edi + d2_TextSegs_tbl text]`, tl:0x45f018) above the `hl` test,
  which needs both arms to begin with identical instructions (the segment offset in edi, k#338). Swapping the
  arms (`if (!hl)`) is worse (226 against 220). d2_RedrawView: as round 7 (mode in the frame slot), not reworked.
- d3fl_PrepareWater, d3sm_ShadowCB, d2_DrawSlider: not reached.

Raw image unchanged (1953155 bytes differ); /OPT:ICF 60 of 64 (icfsim unchanged, nothing refitted).

Round 32 (2026-12-14, the four off-size drafts round 31 did not reach; register probe hkdiff / hksweep / C2SAVQ /
C2CNTADD on the cached originals). One to its room, none byte:

- d3sm_ShadowCB (2064 -> 2048 = room, differing 1685 -> 1704 (shift), probe 240 -> 53; bf7d6033): the k loops of the
  triangle loop read the mesh through a block local `struct D3BGF *m = s->mesh;` of each arm (solid: the first k
  loop, the TriEdge test and the clamp loop; plain: its k loop). The image loads s->mesh once in front of each k
  loop (tl:0x44fed3 / tl:0x45012e `mov esi, [edx + 0x318]`) and indexes [esi + 0x280] behind it. Found with the
  probe: `C2HACK=_s:-90` (s below c, 302 -> < 222) gave 240 -> 94; c2trace --prio showed s's priority came from its
  references in the k loops (loop depth 2, +40..+64 per block); m takes them. With m, s lives in ebx and its slot
  (frame 0x58 as the image), a / b / c in esi / ebp / ebx. m in the plain arm alone: 87, in the solid arm's first loop
  only: 226 / size 2080; the whole solid arm needs m (60), both arms 53 and the size. Left: the transform loop's
  operand order (pt.z first), the flags byte's scratch registers (cl / dl), the solid edge test's lea order.
  Lesson for the other drafts: a candidate that is too high because of loop references, where the image loads the
  field once in front of the loop, was a block local copy of the field (the opposite of round 29's "s->mesh
  written out").
- d2_RedrawView (no change): `C2SAVQ=23:-200` (mode#1 savings < 1, the caption mode in memory as the image) 123 ->
  115; one more pressure unit at the ey lines or the DrawTextBox call (`C2CNTADD=*@85-85:0:1`, IL lines 85 / 86 /
  88) cuts mode the same way (112), the rest is v#4 in edi (the image: ebp) with captionY's CSE in edi and yoff loaded
  first (the head merge of the two ey arms). hksweep --ids 1-90 on top of the pressure: best 110, no priority gives
  the rest. Source forms measured (hkdiff, all control 123 or worse): ey as a ternary (189), as `ey = yoff - viewY;
  ey += ..` (168), captionY first (123), ey before ex (193), the call in both ey arms (206), mode after
  d2_GetObjPicSize (155), ew at function level, the ex / ew sum orders (123), named vx / vy (133), oy = yoff - viewY
  (192), cx / cy / txt / a block D2VIEW copy / mode and tw / th block locals (123), hh = o->h (144).
- d2_DrawTextLine (no change): `C2SAVQ=178:+10` (k#338's pass-7 piece, savings 0 -> 10: the segment offset in edi as
  the image) 220 -> 109; with the plain loop's text-address piece temp#33b#8 removed too (`111:-200`) 96. Ours keeps
  &d2_TextSegs_tbl[j].text of the second (draw) loop as a CSE piece in edx and the glyph slot ([esp + 0x60]); the
  image recomputes it from k's slot in both loops (`mov edx, [esp + 0x54]; lea eax, [edx + tbl]`), so the two arms'
  heads differ in ours and VC6 cannot merge the strlen setup above the `hl` test. The head merge is a consequence of
  the allocation, not a hoisted statement of the original. No source form tried beyond the probe.
- d3fl_PrepareWater, d2_DrawSlider, ai_ShowBldCarts: read, not reworked. PrepareWater's strip loop (tl:0x43718b):
  the map->n CSE flows around the x loop's back edge (reloaded after the r-> stores at the latch, used by the next
  iteration's instrip test); the image keeps it in one slot ([ebp - 0x1c]), ours in two pieces ([ebp - 0x10] /
  [ebp - 0x14]). DrawSlider's greyed arm: the image loads spr0->h into eax and copies it to ecx (tl:0x45bbfd), ours
  in ecx in both arms (hoisted), and the `spr0->w + w->x + len` sums add w->x from memory where ours adds len.

Raw image 1953155 -> 1458249 bytes differ (the shift behind tl:0x44fa90 cancels the earlier drafts' net again).
/OPT:ICF 60 of 64 (tl_link.py + icfsim, nothing refitted). dcp status tl 8452 / 41 (exe, server image=equal).

Round 33 (2026-12-14, round 32's block-local lever applied to the off-size drafts, then to same-size drafts with a
register cause; probe hkdiff / C2HACK / C2HACKQ / c2trace --prio). No draft moved: no source change, sizes as round
32 (the off-size table stands), dcp status tl 8452 / 41. The lever needs a value the image loads ONCE in front of a
loop or block and then reuses from a register; none of the seven off-size drafts has one where ours differs:

- d2_DrawTextLine: `char *text = d2_TextSegs_tbl[j].text;` as a block local of each character loop compiles
  identically (forward-substituted, 220); `sw = d2_TextSegs_tbl[j].w` (the declared, unused sw) in the obstacle
  block identical (the image's [esp + 0x3c] copy is already VC6's hoisted CSE), in front of the k loop worse (251); a
  d2_FontPic copy identical. y has no first-pass lever (y#6 is a pass-8 piece; `C2HACK=_y:..` reaches only y#1).
  The image loads y INTO edi inside the obstacle loop per iteration and restores k#338's piece behind it: the
  opposite of a hoisted copy.
- d2_CreateWindow: why the TL loses a register the exe has: the exe keeps flags ebx, i ebp, the 0 in edi, win esi
  (0x4723db mov ebp, eax); the TL's three desc blocks clear D2SURF with rep stosd (edi), so only ebx / ebp / esi
  stay for values live across them, and flags (byte tests: avail{ebx} only) loses to j (42) and const 0 (41).
  j must fall below flags (38): its terms are +44 in the object-fill block (P 11), +28 in the 0x20 block (P 7,
  the two 16-bit WinOpenPic calls), +8 at the return, -39 through the surface blocks. desc as a block local of each
  of the three blocks: identical (40); the (short) casts dropped, surf written through win->surf2, desc.h first,
  i copied to j for the tail, `return d2_LastWindow = i`, 0x400 + i: j stays 42 (40 / worse). Under `_j:-6`
  (diff 24) the rest is block 1's store order (the image stores desc.h before desc.w, tl:0x46207b) and the
  scratch rotation (d2_WinBorderPic in eax, the &desc lea before rep stosd in blocks 2 and 3).
- ai_ShowBldCarts: the TL forwards ai_BldCartTexts[i] / ai_BldCartButtons[i] into the next call before
  allocation, so `f(a[i] = g(..))` forms and a block-local cart pointer are identical (36); round 31's order
  (dest > k#1bf > i) stands.
- d2_RedrawView, d2_DrawSlider, d3fl_PrepareWater, sv_TabButtonRow: read for a value loaded once in front of a
  loop: none (RedrawView reads v->viewX / viewY per use; DrawSlider's tile loops load spr1->w / spr0->w / w->x per
  iteration; PrepareWater's map->n is a CSE reloaded at the latch after the r-> stores, not a named copy;
  TabButtonRow's wmax piece starts at the loop exit). DrawSlider's greyed-arm difference is one scratch-rover step
  (ours zero-extends spr0->h in ecx and pushes the xor'd ecx as the 0, so the push and the load merge above the
  test; the image takes eax, tests w->greyed in eax first, pushes an immediate 0): no hunk before it in the
  skeleton, so the step lies in a preferred pick, not in a temp count.
- Same-size drafts: d3s_ShadowTriangle (126): the exe's form of the second arm (`y += n;` before
  d3s_RightEdge, src/d3s.c; round 18's climb had moved it behind the call) gives the image's hoisted `add ebp, edi`
  in front of the left test (skeleton 22 -> 19) but 126 -> 154 bytes, so not kept. What is left after it is the
  second count: the image keeps it in e's ebx (tl:0x44bb4e / 0x44bb8d; the exe in e's esi, 0x45a5f9), ours in
  eax, because the count's web (i#3, 13 IL refs at P 6 / 7) ranks 126 above e (105) and b (106);
  `C2HACKQ=16:-30` (count below e) or e and b +25 give skeleton 7 (only the corner-lookup hunk). In the exe e ranks
  139 > count 130 because the exe reloads d3s_EdgeYTbl[e] after d3s_RightEdge (unknown there) at `left = ..` and in
  the second arm's count; in the TL d3s_RightEdge is defined above (the image reuses the spilled table values in
  that arm, tl:0x44bb7c), so e loses those references. `y += n` before the left test brings the count to 90 below
  e 91 / b 92 but minY (101) then takes ebx first (e ebp: 42); the count's spelling (negated, two steps, the
  name n / e / b / d / l / t, DrawSpans in both arms) is canonical. d3anim_GetMesh: a block-local `am` for the anim
  mesh (with or without mesh = am, return am) identical (6). init_SetDetailLevel: a block-layout hunk (the set-2
  arm placed after the size test), not an allocation.

Raw image 1458249 bytes differ (unchanged). /OPT:ICF: tl_link.py + icfsim --target tl: predicted 64 groups =
link.log 64, survivors_wanted 60 / 77 (unchanged, nothing refitted). dcp status tl 8452 / 41 (exe, server
image=equal).

Round 34 (2026-12-14, the callee-knowledge hypothesis of round 33 over all 41 drafts: what each draft knows of its
callees). Probe (scratch, not in the tree): every draft's unit preprocessed for the TL, each same-unit callee defined
above the draft made opaque for it (`extern` renamed prototype + `#define` around the caller, the callee's own text
unchanged), compiled /O2 /Gy and compared with the image (instructions outside equal runs, relocations and jump
displacements masked); a control variant with the same declaration but no rename separates declaration-count effects.
Image order binds definition order (dcp: unplaced 0), so the only free levers are the unit boundaries and the callees'
text (summary). Result:
- 21 of the 41 drafts call a same-unit function defined above them. Opaque made no difference for 17 of them
  (d8_EnumAdapters, d3anim_WriteVerts / GetMesh, d3fl_PrepareWater / Prepare, d3iot_LoadBGF, d3sm_Build,
  d2_DrawTextLine, d2_DrawWindowText (but d2_FindPic: worse), d2_DrawWindow, d2_CreateWindow, d2_OpenForm,
  d2_RedrawView, d2_MakeSurface, cm_RunCouncilSession, ai_TutorialInitChapter3, ai_CreditListWindow) and made
  d3s_ShadowTriangle (d3s_RightEdge opaque 18 -> 45, d3s_FtoI 18 -> 48) and d2_QueueShape (d2_SetQuad /
  d2_SetQuadColour 42 -> 53) worse: their callees' knowledge is the image's. Round 33's ShadowTriangle reading (e
  ranks 139 in the exe because the exe's d3s_RightEdge is unknown there) is right for the exe (its RightEdge is inline
  asm, which VC6 treats as doing everything), but the TL image does use the summary (tl:0x44bb7c) and the count's
  rank there needs another cause.
- ai_CalcMeisterDiebe: ai_CalcAngriff opaque 11 -> 3, but the control (the declaration alone) gives the same 3: the
  known declaration-set casualty (round 23), not the callee.
- d2_LoadBank: d2_GetFileShape opaque 131 -> 90 (scratch measure), and the normalized listing 76 -> 18 lines off, the
  rest the min / max loop's registers; no part of the summary alone gives it (a dead write of a global, a call out,
  an escape of bank: all = round 22's dead write of bank->n). The rest of an unknown callee is its register set
  (d2_GetFileShape uses eax / ecx only; ours kept a value in edx across the calls). d2_PlanTiles (above, the same
  caller) opaque: 131 -> 271, so it is known. Applied as a unit boundary (74be6873): src/tl/shp.c (the exe's shp
  functions, tl:0x469280..0x469560) and src/tl/shp_d3d.c (the Direct3D shape code, tl:0x469560..0x46be40), placed by
  shp's data (each block: the exe's shp data first, the Direct3D data behind it); surf leaves the link so the Rich
  header's 154 stay (now equal to the image's Rich entries); round 22's dead write is gone. dcp: 2042 -> 174. Then
  maxw = -1 among the block's other inits (5722012b, 174 -> 95: maxw in ebx through the loop as the image) and b->n
  = 0 after b->kind (aaabc2ce, 95 -> 88: the image's store order). Left: the frame 4 bytes larger and the slot
  packing (j / name / the atlas loop counter as block locals or other variables: no change).
- No draft calls a function of the neighbouring unit that sits at that unit's end (the only merge a boundary move
  could make): d3fl_Prepare's d3_ClipBox lies mid-d3_engine; the other cross-unit callees are below (next unit).
- Step 3 (a reload the image does not have because of a dirty summary): the `if (0)` blocks of the TL units (d2_OpenForm,
  d3anim_CreateMorphAnim, d3fl_MakeDivide, d3fl_PrepareWater, tex_Load: id-shift hacks) are in functions none of whose
  same-unit callers below is a draft affected by it; round 22's dead write (d2_GetFileShape) now has its real
  explanation, the object boundary.

Per draft: d2_LoadBank 2042 -> 88 (draft, size = room); every other draft unchanged. dcp status tl 8452 / 41 (exe,
server image=equal). Raw image 1458249 -> 1864896 bytes differ: all of it /OPT:ICF layout (surf's 12 COMDATs left
the array round 28 fitted; with surf kept the split alone gives 1458253 and ICF 60 / 77). /OPT:ICF: icfsim
survivors_wanted 60 / 77 -> 37 / 77 (predicted 64 = link.log 64), not refitted (notes/tl-layout-deferred.md, round 34).

Round 35 (2026-12-14, sizes first: the user's order is every TL function at its room, bytes inside a draft may stay
different; `if (0)` blocks and other single-function forms are allowed, tagged OURS-SIZE). All 7 off-size drafts are
at their room; the forms (each commented in its source with the evidence) and what was learnt:

- Probes, cheap and decisive: a sweep that inserts `if (0) { v = v; }` for every local / parameter v before every
  statement (one `dcp try` of 300..3300 variants, 1..4 minutes) and the same with an `if (0)` call taking &v. Round
  30's "dead code moves nothing" holds for most functions (sv_TabButtonRow, d2_DrawTextLine, d3fl_PrepareWater,
  d2_CreateWindow: no size change at any place), but not for all: a self assignment is a definition C2 still sees
  when it forwards values and builds webs (it leaves no code), and an address taken in a dead block still puts the
  variable in memory. A plain `v = v;` and `if (0) v = ..;` behaved alike wherever both were tried.
- ai_ShowBldCarts (656 -> 640, raw 640 = the image's, differing 616 -> 21): TL-only `i = i;` behind the button's
  store (src/lcdom.c, #ifdef DCP_TARGET_tl: an `if (0)` there shifted the unit's later ids and broke ai_TransportWindow
  in both targets; the self assignment does not). The forwarded button id was round 31 / 33's ORDER problem: with
  i redefined there the uses reload the array and i gets ebx with the count's 0 as in the image. Left: the button
  store after `mov ecx, eax` (tl:0x59888f). `(void)i`, dead stores of dest / bld / the array: nothing.
- d2_RedrawView (1408 -> 1440, raw 1433 = the image's, differing 687 -> 500): the caption's mode as its own variable
  cmode (case 5) whose address a dead block takes: the mode in a frame slot (tl:0x464c4b) and v in a register, as
  round 7 / 32 diagnosed. One shared mode in memory: 1456. Left: the frame 4 bytes larger (every slot 4 off).
- d2_CreateWindow (944 -> 960, raw 947, image 950, differing 842 -> 850): a dead block taking &j: the index in a
  frame slot ([esp + 0x10] as the image's) and the image's frame 0x60; &i (raw 954) and &flags (946) reach the room
  too, with the frame or the scan further off. Measured on an ANSI definition (dcp try cannot read K&R; the ANSI
  form compiles the same, round 5); the source stays K&R.
- d2_DrawSlider (4688 -> 4704, raw 4690, image 4699): `w = w;` behind the horizontal track's clip; it changes only
  the vertical slider's tail (+0x1147..). 18 places of `w = w` give the room, none a raw of 4699.
- d3fl_PrepareWater (4560 -> 4544, raw 4530, image 4535, differing 3328 -> 2845, first +0xb5 -> +0xe2): mn = map->n
  at the tile's head, read by the strips' allocation and the strip loop's tests up to the instrip start (a range
  sweep of the copy over the tile part: mn throughout or from y1 on gives 4528, the frame changes when it starts
  above the j / i loops). Round 32's two slots of the map->n CSE (tl:0x43718b) become one.
- d2_DrawTextLine (1536 -> 1488, raw 1486, image 1483, relocations -1): s = the segment's text and sw = strlen(s)
  before the hl test, the hl loop `i < sw`, the plain loop `for (i = 0, sw = strlen(s); ..)`. s alone (all four uses)
  gives 1504 and makes the hl loop the image's (a partial s is forward-substituted back: 15 of 16 mixes = control);
  the 16 strlen placements per loop give 1456 / 1488 / 1504 / 1520 / 1536, the 1488 ones all one or two relocations
  short (the image reads the text indexed at every use). No form at the room keeps the image's count.
- sv_TabButtonRow (336 -> 320, raw 317, image 319): TL-only centring through one difference (`x = row - w; if (x <
  0) x = -x;`); the image has the two arms with wmax in ecx, which nothing reaches (sweeps above: no change at all).
  abs() 316, the arms with a shared tail 323.

dcp status tl 8452 / 41 (exe, server image=equal); no `grow` left in `dcp list tl --state draft`. Game .text net at
the game's end +32 -> 0. Raw image 1864896 -> 1814764 bytes differ (.text 1813483, .rdata 439, .data 840): the
/OPT:ICF survivors' shifts and the drafts' bytes. /OPT:ICF not refitted (notes/tl-layout-deferred.md, round 35).

| function | unit | exe vs TL original | exe | TL | ours | ours - room | differing | exe vs TL (alloc masked) | ours vs TL | ours vs TL (alloc masked) | drift / port / reg-only hunks |
|---|---|---|---|---|---|---|---|---|---|---|---|
| cm_RunCouncilSession | cmscene | b 141 | 7089 | 7057 | 7056 | -16 | 5597 | 67 | 4 | 2 | 3 / 0 / 0 |
| d3fl_BuildLayers | d3_fl | TL-only | | 5419 | 5424 | +0 | 4667 (round 22: non-jump lines 1015 -> 160, a 2-byte shift) | | | 243 |
| d3anim_WriteVerts | d3_anim | TL-only | | 4127 | 4128 | +0 | 3818 | | | 72 |
| d3fl_PrepareWater | d3_fl | b 212 | 3853 | 4535 | 4530 | +0 | 2845 (round 35: at its room, OURS-SIZE) | 178 | 173 | 43 | 24 / 0 / 132 |
| d3iot_LoadBGF | d3_io_t | b 97 | 3054 | 3131 | 3136 | +0 | 1 | 27 | 20 | 7 | 7 / 3 / 10 |
| d2_DrawSlider | d2 | b 169 | 4716 | 4699 | 4690 | +0 | 2275 (round 35: at its room, OURS-SIZE) | 223 | 59 | 42 | 9 / 1 / 3 |
| d3s_Project | d3s | b 103 | 2059 | 2324 | 2304 | -32 | 0 (byte, round 20) | 95 | 127 | 48 | 1 / 7 / 64 |
| d2_LoadBank | shp_d3d | TL-only | | 2268 | 2272 | +0 | 88 (round 34: d2_GetFileShape in another object, 2042 -> 174 -> 88) | | | 60 |
| d3fl_MakeLight | d3_fl | b 41 | 1008 | 1814 | 1824 | +0 | 0 (byte, round 18) | 49 | 122 | 74 | 3 / 1 / 55 |
| ai_AlchemistResearchWindow | alchwin | b 109 | 1871 | 1839 | 1856 | +16 | 1769 | 42 | 68 | 3 | 51 / 0 / 65 |
| d3sm_ShadowCB | d3_sm | b 40 | 844 | 2040 | 2048 | +0 | 1704 (round 32: at its room) | 39 | 118 | 84 | 11 / 2 / 40 |
| d2_OpenForm | d2 | b 90 | 2358 | 2307 | 2320 | +0 | 1648 | 84 | 50 | 21 | 3 / 10 / 23 |
| d2_DrawTextLine | d2 | b 97 | 1319 | 1483 | 1486 | +0 | 1326 (round 35: at its room, OURS-SIZE) | 89 | 44 | 40 | 3 / 0 / 13 |
| d3fl_DrawWater | d3_fl | b 60 | 1825 | 1789 | 1792 | +0 | 0 (byte, round 18) | 63 | 46 | 38 | 5 / 0 / 10 |
| ai_AlchemistCandidates | alchwin | b 89 | 1629 | 1601 | 1616 | +0 | 1194 (round 20) | 63 | 49 | 31 | 31 / 2 / 23 |
| d3iot_ExpandVerts | d3_io_t | TL-only | | 1227 | 1232 | +0 | 12 | | | 28 |
| ai_UpdateProdColumns | lc | b 129 | 2827 | 2795 | 2800 | +0 | 0 (byte, round 20) | 79 | 9 | 9 | 1 / 2 / 1 |
| d2_CreateWindow | d2 | b 51 | 967 | 950 | 947 | +0 | 850 (round 35: at its room, OURS-SIZE) | 64 | 40 | 20 | 4 / 5 / 20 |
| d3s_ShadowTriangle | d3s | b 28 | 905 | 889 | 896 | +0 | 126 | 14 | 46 | 37 | 20 / 1 / 13 |
| d3iot_CalcBounds | d3_io_t | b 40 | 882 | 985 | 992 | +0 | 0 (byte, round 18) | 13 | 57 | 16 | 38 / 0 / 34 |
| d2_QueueShape | shp | TL-only | | 944 | 944 | +0 | 723 | | | 14 |
| d2_RedrawView | d2 | b 81 | 1607 | 1433 | 1433 | +0 | 500 (round 35: at its room, OURS-SIZE) | 84 | 40 | 20 | 0 / 1 / 18 |
| sv_OpenBook | sv | b 29 | 452 | 741 | 752 | +0 | 681 | 18 | 43 | 26 | 12 / 8 / 14 |
| ai_ShowBldCarts | lcdom | b 41 | 657 | 640 | 640 | +0 | 21 (round 35: at its room, OURS-SIZE) | 26 | 30 | 3 | 3 / 11 / 23 |
| d8_CreateDevice | d8_vesa | TL-only | | 1031 | 1040 | +0 | 517 | | | 30 |
| d3s_TerrainShadowMesh | d3s | b 11 | 1470 | 809 | 816 | +0 | 53 | 22 | 52 | 37 | 1 / 2 / 24 |
| d3_MirDrawObject | d3_mir | b 9 | 974 | 760 | 768 | +0 | 0 (byte, round 20) | 21 | 4 | 3 | 0 / 0 / 2 |
| d3_DrawObject | d3_engine | TL-only | | 600 | 608 | +0 | 0 (byte, round 20) | | | 3 |
| d2_DrawPointer | gfx | b 35 | 588 | 525 | 528 | +0 | 0 (byte, round 17) | 14 | 2 | 2 | 0 / 0 / 0 |
| d3t_GetFootprint | d3_tools | b 24 | 406 | 504 | 512 | +0 | 0 (byte, round 21) | 19 | 32 | 18 | 7 / 1 / 10 |
| d8_EnumAdapters | d8_vesa | TL-only | | 1359 | 1360 | +0 | 388 | | | 32 |
| d3_ResetDevice | d3_engine | TL-only | | 371 | 384 | +0 | 0 (byte, round 21) | | | 13 |
| d3_CornerCB | d3_interface | b 11 | 573 | 1379 | 1392 | +0 | 56 (round 29) | 45 | 28 | 15 | 0 / 0 / 16 |
| ai_EspionageAmountCB | lcdom | b 7 | 1117 | 1110 | 1120 | +0 | 0 (byte, round 17) | 5 | 18 | 3 | 15 / 0 / 11 |
| d3sky_Build | d3_sky | b 47 | 1217 | 1246 | 1248 | +0 | 0 (byte, round 21) | 32 | 57 | 14 | 15 / 11 / 30 |
| sv_TabButtonRow | sv | b 15 | 333 | 319 | 317 | +0 | 244 (round 35: at its room, OURS-SIZE) | 12 | 15 | 10 | 6 / 3 / 6 |
| sv_ButtonRow | sv | b 27 | 352 | 328 | 336 | +0 | 296 | 17 | 14 | 10 | 0 / 4 / 6 |
| d2_DrawShp | shp | TL-only | | 423 | 432 | +0 | 0 (byte, round 22) | | | 2 |
| d3sky_DrawLayer | d3_sky | b 30 | 457 | 580 | 592 | +0 | 10 (round 21) | 37 | 33 | 9 | 3 / 0 / 21 |
| d3s_MeshFromMap | d3s | b 17 | 960 | 906 | 912 | +0 | 253 | 13 | 69 | 12 | 3 / 2 / 52 |
| init_SetDetailLevel | f3init | b 20 | 275 | 230 | 240 | +0 | 154 | 12 | 2 | 2 | 1 / 1 / 0 |
| ai_CreditListWindow | lc | b 70 | 1224 | 1225 | 1232 | +0 | 151 | 22 | 45 | 2 | 2 / 16 / 39 |
| d3_DrawObjectCB | d3_engine | b 26 | 1197 | 391 | 400 | +0 | 0 (byte, round 21) | 17 | 11 | 2 | 2 / 1 / 1 |
| d3anim_GetMesh | d3_anim | TL-only | | 207 | 208 | +0 | 70 | | | 2 |
| ai_TutorialInitChapter3 | tutchap | b 47 | 5377 | 5386 | 5392 | +0 | 38 (declaration set: byte at count 41; padding reverted, round 18) | 14 | 10 | 5 | 2 / 0 / 5 |
| d2_DrawWindow | d2 | b 71 | 1871 | 1876 | 1888 | +0 | 4 | 112 | 24 | 1 | 1 / 1 / 21 |
| d3fl_MakeDivide | d3_fl | b 5 | 852 | 889 | 896 | +0 | 0 (byte, round 18) | 3 | 4 | 5 | 4 / 0 / 0 |
| d3_SetLightSet | d3_interface | b 17 | 898 | 849 | 864 | +0 | 0 (byte, round 20, #ifdef) | 9 | 13 | 6 | 4 / 6 / 3 |
| d3sm_Build | d3_sm | b 56 | 2184 | 1136 | 1136 | +0 | 24 | 49 | 3 | 0 | 0 / 0 / 3 |
| d2_MakeSurface | surface | b 24 | 754 | 565 | 576 | +0 | 23 | 32 | 12 | 0 | 0 / 1 / 3 |
| d3fl_Prepare | d3_fl | TL-only | | 931 | 944 | +0 | 21 | | | 2 |
| par_Draw | d3_par | b 24 | 2239 | 1139 | 1152 | +0 | 0 (byte, round 18) | 36 | 15 | 0 | 0 / 0 / 15 |
| d3_GetBoxVerts | d3_vtx | b 37 | 711 | 892 | 896 | +0 | 15 | 23 | 6 | 6 | 0 / 1 / 0 |
| d2_ReadBmpPixels | surface | b 27 | 325 | 521 | 528 | +0 | 15 | 18 | 3 | 3 | 0 / 0 / 0 |
| d2_PlanTiles | shp | TL-only | | 410 | 416 | +0 | 14 | | | 3 |
| ai_DrawStatisticsCharts | lcamt | b 79 | 1422 | 1353 | 1360 | +0 | 0 (byte, round 18) | 63 | 12 | 2 | 1 / 4 / 10 |
| ai_CalcMeisterWache | ai | a | 2340 | 2340 | 2352 | +0 | 10 | 0 | 8 | 0 | 8 / 0 / 4 |
| ai_CalcMeisterDiebe | ai | a | 4100 | 4100 | 4112 | +0 | 10 | 0 | 11 | 3 | 11 / 0 / 4 |
| ai_ChangeProfessionWindow | lcamt | b 23 | 1211 | 1200 | 1200 | +0 | 9 | 19 | 2 | 0 | 1 / 0 / 0 |
| d3anim_CreateMorphAnim | d3_anim | b 26 | 2814 | 2824 | 2832 | +0 | 0 (byte, round 23) | 24 | 4 | 4 | 4 / 0 / 0 |
| d2_DrawWindowText | d2 | b 268 | 6174 | 6073 | 6080 | +0 | 7 | 262 | 4 | 1 | 1 / 0 / 3 |
| d3anim_CalculateAnimNormals | d3_anim | b 81 | 2023 | 2053 | 2064 | +0 | 6 | 29 | 6 | 0 | 6 / 0 / 6 |
| d2_StepAnims | shp | b 35 | 389 | 360 | 368 | +0 | 0 (byte, round 18) | 35 | 1 | 0 | 0 / 0 / 1 |
| ai_CharInfoPanel | lcamt | b 108 | 3385 | 3295 | 3296 | +0 | 0 (byte, round 24) | 68 | 2 | 0 | 1 / 1 / 0 |
| tex_Load | ts_texture | b 53 | 1246 | 1276 | 1280 | +0 | 0 (byte, round 18, OURS-IDSHIFT) | 85 | 3 | 1 | 0 / 2 / 2 |
| ai_AlchemistWindow | alchwin | b 143 | 3264 | 3288 | 3296 | +0 | 0 (byte, round 20, #ifdef, OURS-IDSHIFT) | 119 | 2 | 0 | 0 / 0 / 2 |
| ai_BuildTownMap | lcmap | b 97 | 3049 | 2962 | 2976 | +0 | 1 | 78 | 1 | 0 | 0 / 1 / 1 |

## Remaining drafts (827) by cause

| cause | items | differing bytes | units |
|---|---|---|---|
| function-specific | 312 | 186369 | 60 |
| library: literal / data reference by raw address (dcp) | 192 | 1803 | 67 |
| library alias name (dcp) | 105 | 563 | 45 |
| library: unplaced library callee | 77 | 857 | 21 |
| function-specific (with struct field offsets) | 57 | 43670 | 19 |
| small: unplaced callee / global or taken address | 34 | 192 | 25 |
| small: constant / other | 22 | 180 | 15 |
| D3OBJECT flag byte read (layout done, function-specific) | 11 | 6068 | 7 |
| link layout (ICF survivor), deferred | 9 | 48 | 9 |
| small: struct field offset | 8 | 17 | 4 |

- library alias name (dcp): our call or reference names one alias of a library function (strupr, stricmp,
  itoa, _chkstk, mkdir, getcwd ..) and tl.txt the other (_strupr, _strcmpi, _itoa, _alloca_probe, _mkdir,
  _getcwd); dcp resolves only the relocation's own name, so it compares the raw address. Equal code: a dcp feature,
  not a source cause.
- library: literal / data reference by raw address (dcp): library members' references to `__real@..` literals and
  library data that no item covers (the COMDAT's first definition is a d3dx8 / CRT member). Equal bytes in most;
  a dcp feature.
- library: unplaced library callee: library-internal calls to static helpers that have no item (cd3dxcodec,
  dxtn, jmemmgr, x3d_*, jdphuff; a_sincos / a_cos is again an alias). dcp feature or library item placement.
- D3OBJECT flag bits: done (bd3236e4). The 11 drafts still classed so read a flag byte but differ for their own
  reasons (main_ChooseCity's TL stores the bits one by one and calls no relight; d3t_GetFootprint /
  d3t_GetMeshBounds / d3t_SetGrey / d3_SetObjectAlpha / d3_FreeObjectData / d3if_SelectTextureSet / cm_ExCharModel
  are rewritten in the TL; d3t_QueryHeight, sv_OpenBook, ob_HandleBepflanzung differ in frame size): function-specific.
- d3_Mat* -> D3DX API: done (ab36ce5c); no draft left in this class.
- small: drafts of at most 16 differing bytes. "unplaced callee / global or taken address": a target dcp compares
  by raw address because no item covers ours (ICF members, unplaced static functions, taken addresses of
  callbacks such as d3t_InflateObjectTree, d3s_FreeShadows+0x270, the par_* emitter callbacks). "constant / other":
  one constant or an instruction choice (cm_CreateDummyFlag's bits are the D3OBJECT shift above).
- link layout (ICF survivor), deferred: notes/tl-layout-deferred.md.

Struct field clusters still visible in the function-specific drafts (TL offset = ours + delta):

| struct / unit | ours -> TL | units |
|---|---|---|
| ts_texture record | TL TSTEXTURE 0x70 bytes (tex_Find / ts_AllocSlot step 0x70): refs 0x40, mask 0x44 (the alias index, tex_Load tl:0x451740), group 0x48, 0x4c, the D3D8 texture 0x50 (tex_Free tl:0x451030 releases it), bits / f69 / f6a 0x54..0x56, flags 0x58, anim 0x5c..0x5e, 0x60, size / origsize 0x64 / 0x68 (tex_Load's alias copy), a byte replicated to a dword at 0x6c. Open: data / hicol / surf / d3dtex / src / reserved / bpp / filebpp have about 170 uses in TL-compiled units (ts_texture, d3_*, d2, tex_alias) | ts_texture, d3_tools (d3t_EarthCB 0x70 -> 0x5c), d3_wr_io |
| d3_par emitter | done (164c5b36) | |
| d3_sky | done: D3SKYLAYER (1d165cf1); D3SKY 0x390 bytes with the TL's src/tl/d3_sky.c (vertex / index buffer at tl:0x00 / 0x04, color .. dt tl:0x08..0x2c, visible / fog tl:0x30 / 0x60, dir tl:0x90). Open: d3sky_DrawLayer / d3sky_Build (register / induction variables, see the functions) | d3_sky |
| d3_anim | 0x40 -> 0x27c, 0x48 -> 0x280, 0x208 -> 0x2a0 (open) | d3_anim |
| D3SCENE array step | done (50879530) | |
| D3LIGHTINFO | done with the TL's src/tl/d3_light.c: flicker tl:0x198, interval tl:0x19c, the flicker level tl:0x1a0 (d3_LightFlicker writes it, d3_LightSet reads it), phase tl:0x1a4, no list; D3OBJECT tl:0x1f0 is nextLight (d3_LightCollectCB) | d3_engine, d3_wr_io |
| D3FLMAP regions | done: the TL tile's wregions tl:0x1b8, lodLevel tl:0x1ee, lod tl:0x1ef (include/d3_fl.h); map_Pick, map_Region, d3fl_Invalidate byte | d3_fl |
| d3_CloneObject | copy 0x18 -> 0x14 and `and 0xe7` -> `0xef` (the TL clears shadowFake only) (open) | d3_engine |
| d2 local records | 6 -> 2, 0x2e -> 8, 0x2c -> 6; d2_SetLabel / d2_SetList 0xac / 0xec -> 0xa8 / 0xe8 | d2 |
| pokerwin | 0x60 -> 0x3c | pokerwin |

## Remaining drafts per area and unit

### 2D layer / base (115)

- function-specific: 53
- library alias name (dcp): 27
- function-specific (with struct field offsets): 26
- small: struct field offset: 4
- small: unplaced callee / global or taken address: 2
- small: constant / other: 2
- link layout (ICF survivor), deferred: 1

| unit | drafts | causes |
|---|---|---|
| d2 | 61 | function-specific 37, function-specific (with struct field offsets) 15, small: struct field offset 4, small: unplaced callee / global or taken address 2, library alias name (dcp) 2, small: constant / other 1 |
| ts_texture | 9 | function-specific (with struct field offsets) 7, function-specific 2 |
| hst | 9 | library alias name (dcp) 7, function-specific 2 |
| vfs | 8 | library alias name (dcp) 8 |
| surface | 7 | function-specific 4, function-specific (with struct field offsets) 3 |
| txt | 5 | library alias name (dcp) 5 |
| gfx | 4 | function-specific 3, library alias name (dcp) 1 |
| shp | 4 | function-specific 4 |
| io_text | 3 | library alias name (dcp) 2, small: constant / other 1 |
| d8_vesa | 2 | function-specific 1, function-specific (with struct field offsets) 1 |
| bio | 1 | library alias name (dcp) 1 |
| evt | 1 | library alias name (dcp) 1 |
| rmsg | 1 | link layout (ICF survivor), deferred 1 |

### d3 (104)

- function-specific: 58
- function-specific (with struct field offsets): 16
- library alias name (dcp): 12
- D3OBJECT flag byte read (layout done, function-specific): 7
- small: struct field offset: 4
- small: constant / other: 4
- small: unplaced callee / global or taken address: 3

| unit | drafts | causes |
|---|---|---|
| d3_engine | 18 | function-specific 14, D3OBJECT flag byte read (layout done, function-specific) 2, small: constant / other 1, library alias name (dcp) 1 |
| d3_tools | 17 | function-specific 7, library alias name (dcp) 4, D3OBJECT flag byte read (layout done, function-specific) 4, small: struct field offset 1, small: unplaced callee / global or taken address 1 |
| d3_fl | 14 | function-specific 9, function-specific (with struct field offsets) 2, small: struct field offset 2, small: constant / other 1 |
| d3_interface | 12 | function-specific 5, function-specific (with struct field offsets) 4, D3OBJECT flag byte read (layout done, function-specific) 1, small: unplaced callee / global or taken address 1, library alias name (dcp) 1 |
| d3_anim | 6 | function-specific 3, function-specific (with struct field offsets) 2, library alias name (dcp) 1 |
| d3_io_t | 6 | function-specific 4, library alias name (dcp) 1, function-specific (with struct field offsets) 1 |
| d3_sky | 6 | function-specific (with struct field offsets) 5, function-specific 1 |
| d3_sm | 5 | function-specific 4, library alias name (dcp) 1 |
| d3_wr_io | 3 | small: struct field offset 1, function-specific (with struct field offsets) 1, function-specific 1 |
| d3_int_io | 3 | function-specific 2, function-specific (with struct field offsets) 1 |
| d3_par | 3 | small: constant / other 1, function-specific 1, small: unplaced callee / global or taken address 1 |
| rdroad | 3 | library alias name (dcp) 2, function-specific 1 |
| d3s | 2 | function-specific 2 |
| d3_event | 1 | library alias name (dcp) 1 |
| d3_io_fl | 1 | function-specific 1 |
| d3_light | 1 | function-specific 1 |
| d3_quad | 1 | small: constant / other 1 |
| d3_vtx | 1 | function-specific 1 |
| rd | 1 | function-specific 1 |

### data (28)

- library: literal / data reference by raw address (dcp): 23
- small: unplaced callee / global or taken address: 4
- function-specific: 1

| unit | drafts | causes |
|---|---|---|
| cd3dxcodec | 13 | library: literal / data reference by raw address (dcp) 13 |
| createmesh | 2 | library: literal / data reference by raw address (dcp) 2 |
| dxguid | 2 | library: literal / data reference by raw address (dcp) 2 |
| output | 2 | library: literal / data reference by raw address (dcp) 2 |
| d3_light | 2 | small: unplaced callee / global or taken address 2 |
| sv_t | 1 | small: unplaced callee / global or taken address 1 |
| dilib2 | 1 | library: literal / data reference by raw address (dcp) 1 |
| dilib1 | 1 | library: literal / data reference by raw address (dcp) 1 |
| zutil | 1 | function-specific 1 |
| _file | 1 | library: literal / data reference by raw address (dcp) 1 |
| nlsdata1 | 1 | library: literal / data reference by raw address (dcp) 1 |
| d3_engine | 1 | small: unplaced callee / global or taken address 1 |

### game logic (108)

- function-specific: 53
- library alias name (dcp): 28
- small: unplaced callee / global or taken address: 14
- small: constant / other: 6
- link layout (ICF survivor), deferred: 5
- D3OBJECT flag byte read (layout done, function-specific): 1
- function-specific (with struct field offsets): 1

| unit | drafts | causes |
|---|---|---|
| cmscene | 12 | function-specific 8, library alias name (dcp) 2, function-specific (with struct field offsets) 1, small: unplaced callee / global or taken address 1 |
| ch | 11 | function-specific 6, library alias name (dcp) 3, link layout (ICF survivor), deferred 1, small: unplaced callee / global or taken address 1 |
| he_person | 10 | function-specific 9, small: constant / other 1 |
| f3gmt | 9 | library alias name (dcp) 4, function-specific 3, small: unplaced callee / global or taken address 1, link layout (ICF survivor), deferred 1 |
| f3init | 9 | function-specific 5, library alias name (dcp) 3, small: unplaced callee / global or taken address 1 |
| he | 7 | function-specific 4, library alias name (dcp) 2, link layout (ICF survivor), deferred 1 |
| he_c | 7 | function-specific 6, library alias name (dcp) 1 |
| cmfight | 6 | function-specific 3, library alias name (dcp) 2, small: unplaced callee / global or taken address 1 |
| cm | 5 | library alias name (dcp) 3, function-specific 1, D3OBJECT flag byte read (layout done, function-specific) 1 |
| ai | 3 | small: constant / other 3 |
| f3gm | 3 | library alias name (dcp) 3 |
| chwalk | 2 | small: unplaced callee / global or taken address 2 |
| sblib | 2 | small: constant / other 1, library alias name (dcp) 1 |
| amt_ai | 2 | library alias name (dcp) 2 |
| rt | 2 | small: constant / other 1, function-specific 1 |
| he_b | 2 | function-specific 1, small: unplaced callee / global or taken address 1 |
| he_grave | 2 | function-specific 2 |
| inflate | 2 | small: unplaced callee / global or taken address 2 |
| inftrees | 2 | small: unplaced callee / global or taken address 1, function-specific 1 |
| ecmd | 1 | small: unplaced callee / global or taken address 1 |
| am_grave | 1 | link layout (ICF survivor), deferred 1 |
| amr_b | 1 | function-specific 1 |
| aip | 1 | link layout (ICF survivor), deferred 1 |
| amt | 1 | library alias name (dcp) 1 |
| gs | 1 | library alias name (dcp) 1 |
| crc32 | 1 | function-specific 1 |
| infblock | 1 | function-specific 1 |
| infcodes | 1 | small: unplaced callee / global or taken address 1 |
| inffast | 1 | small: unplaced callee / global or taken address 1 |

### lc UI (98)

- function-specific: 70
- library alias name (dcp): 11
- small: unplaced callee / global or taken address: 7
- function-specific (with struct field offsets): 4
- small: constant / other: 4
- D3OBJECT flag byte read (layout done, function-specific): 1
- link layout (ICF survivor), deferred: 1

| unit | drafts | causes |
|---|---|---|
| lc | 41 | function-specific 23, library alias name (dcp) 9, function-specific (with struct field offsets) 4, small: unplaced callee / global or taken address 4, small: constant / other 1 |
| lcdom | 31 | function-specific 27, small: unplaced callee / global or taken address 2, library alias name (dcp) 1, D3OBJECT flag byte read (layout done, function-specific) 1 |
| lcamt | 22 | function-specific 16, small: constant / other 3, link layout (ICF survivor), deferred 1, small: unplaced callee / global or taken address 1, library alias name (dcp) 1 |
| lcmap | 4 | function-specific 4 |

### libraries (251)

- library: literal / data reference by raw address (dcp): 169
- library: unplaced library callee: 77
- library alias name (dcp): 5

| unit | drafts | causes |
|---|---|---|
| cd3dxcodec | 58 | library: unplaced library callee 31, library: literal / data reference by raw address (dcp) 27 |
| createmesh | 18 | library: literal / data reference by raw address (dcp) 17, library: unplaced library callee 1 |
| pngrutil | 13 | library: literal / data reference by raw address (dcp) 13 |
| d3dxmathsse | 12 | library: literal / data reference by raw address (dcp) 12 |
| d3dxmath | 11 | library: literal / data reference by raw address (dcp) 11 |
| cd3dxblt | 11 | library: literal / data reference by raw address (dcp) 11 |
| dxtn | 10 | library: unplaced library callee 6, library: literal / data reference by raw address (dcp) 4 |
| d3dx8core | 6 | library: unplaced library callee 6 |
| jmemmgr | 5 | library: unplaced library callee 5 |
| frame | 5 | library: literal / data reference by raw address (dcp) 2, library: unplaced library callee 2, library alias name (dcp) 1 |
| cpudetect | 4 | library: literal / data reference by raw address (dcp) 4 |
| cd3dximage | 4 | library: unplaced library callee 3, library: literal / data reference by raw address (dcp) 1 |
| pngread | 4 | library: literal / data reference by raw address (dcp) 3, library: unplaced library callee 1 |
| d3dxmathsse2 | 4 | library: literal / data reference by raw address (dcp) 4 |
| x3d_quat | 4 | library: unplaced library callee 4 |
| x3d_matx | 4 | library: unplaced library callee 4 |
| jdphuff | 4 | library: unplaced library callee 4 |
| jquant1 | 3 | library: literal / data reference by raw address (dcp) 3 |
| cvt | 3 | library: literal / data reference by raw address (dcp) 2, library: unplaced library callee 1 |
| d3dx8tex | 2 | library: literal / data reference by raw address (dcp) 1, library: unplaced library callee 1 |
| d3dxmathx3d | 2 | library: literal / data reference by raw address (dcp) 2 |
| pngrtran | 2 | library: literal / data reference by raw address (dcp) 2 |
| pngset | 2 | library: literal / data reference by raw address (dcp) 2 |
| pngrio | 2 | library: literal / data reference by raw address (dcp) 2 |
| d3dxquatsse | 2 | library: literal / data reference by raw address (dcp) 2 |
| jdinput | 2 | library: unplaced library callee 1, library: literal / data reference by raw address (dcp) 1 |
| jdcolor | 2 | library: literal / data reference by raw address (dcp) 1, library: unplaced library callee 1 |
| ehvecdtr | 2 | library: unplaced library callee 1, library alias name (dcp) 1 |
| testfdiv | 2 | library: literal / data reference by raw address (dcp) 2 |
| powhlp | 2 | library: literal / data reference by raw address (dcp) 2 |
| fpexcept | 2 | library: literal / data reference by raw address (dcp) 2 |
| d3dx8dbg | 1 | library: literal / data reference by raw address (dcp) 1 |
| ssefasttable | 1 | library: literal / data reference by raw address (dcp) 1 |
| ssefasttable2 | 1 | library: literal / data reference by raw address (dcp) 1 |
| d3dxmathx86 | 1 | library: literal / data reference by raw address (dcp) 1 |
| jerror | 1 | library: literal / data reference by raw address (dcp) 1 |
| pngerror | 1 | library: literal / data reference by raw address (dcp) 1 |
| pngget | 1 | library: literal / data reference by raw address (dcp) 1 |
| png | 1 | library: literal / data reference by raw address (dcp) 1 |
| pngmem | 1 | library: literal / data reference by raw address (dcp) 1 |
| jdcoefct | 1 | library: literal / data reference by raw address (dcp) 1 |
| jdhuff | 1 | library: unplaced library callee 1 |
| jddctmgr | 1 | library: literal / data reference by raw address (dcp) 1 |
| jdmerge | 1 | library alias name (dcp) 1 |
| jquant2 | 1 | library: literal / data reference by raw address (dcp) 1 |
| jidctflt | 1 | library: literal / data reference by raw address (dcp) 1 |
| miint | 1 | library: literal / data reference by raw address (dcp) 1 |
| mifst | 1 | library: literal / data reference by raw address (dcp) 1 |
| assert | 1 | library: literal / data reference by raw address (dcp) 1 |
| floor | 1 | library: literal / data reference by raw address (dcp) 1 |
| realloc | 1 | library: literal / data reference by raw address (dcp) 1 |
| ceil | 1 | library: literal / data reference by raw address (dcp) 1 |
| wincrt0 | 1 | library: literal / data reference by raw address (dcp) 1 |
| ieeemisc | 1 | library: literal / data reference by raw address (dcp) 1 |
| ehvecctr | 1 | library: unplaced library callee 1 |
| longjmp | 1 | library: unplaced library callee 1 |
| 87cdisp | 1 | library: literal / data reference by raw address (dcp) 1 |
| cfin | 1 | library: unplaced library callee 1 |
| common | 1 | library: literal / data reference by raw address (dcp) 1 |
| heapinit | 1 | library: literal / data reference by raw address (dcp) 1 |
| asctime | 1 | library: literal / data reference by raw address (dcp) 1 |
| crtmbox | 1 | library: literal / data reference by raw address (dcp) 1 |
| a_str | 1 | library: literal / data reference by raw address (dcp) 1 |
| a_map | 1 | library: literal / data reference by raw address (dcp) 1 |
| util | 1 | library: literal / data reference by raw address (dcp) 1 |
| crt0msg | 1 | library: literal / data reference by raw address (dcp) 1 |
| msize | 1 | library: literal / data reference by raw address (dcp) 1 |
| hooks | 1 | library: literal / data reference by raw address (dcp) 1 |
| intrncvt | 1 | library: unplaced library callee 1 |
| tzset | 1 | library: literal / data reference by raw address (dcp) 1 |
| mbctype | 1 | library: literal / data reference by raw address (dcp) 1 |
| unhandld | 1 | library alias name (dcp) 1 |
| x10fout | 1 | library: literal / data reference by raw address (dcp) 1 |
| chsize | 1 | library alias name (dcp) 1 |
| a_cmp | 1 | library: literal / data reference by raw address (dcp) 1 |

### main / menus / windows (73)

- function-specific: 42
- library alias name (dcp): 16
- function-specific (with struct field offsets): 5
- small: unplaced callee / global or taken address: 4
- small: constant / other: 3
- link layout (ICF survivor), deferred: 2
- D3OBJECT flag byte read (layout done, function-specific): 1

| unit | drafts | causes |
|---|---|---|
| main | 28 | function-specific 18, function-specific (with struct field offsets) 3, small: unplaced callee / global or taken address 2, library alias name (dcp) 2, small: constant / other 1, link layout (ICF survivor), deferred 1, D3OBJECT flag byte read (layout done, function-specific) 1 |
| menu | 9 | library alias name (dcp) 7, function-specific 2 |
| options | 8 | function-specific 7, library alias name (dcp) 1 |
| ls | 5 | library alias name (dcp) 4, function-specific 1 |
| mission | 4 | function-specific 2, small: constant / other 2 |
| lobby | 4 | function-specific 2, small: unplaced callee / global or taken address 1, library alias name (dcp) 1 |
| townwin | 4 | function-specific 2, link layout (ICF survivor), deferred 1, small: unplaced callee / global or taken address 1 |
| tutchap | 3 | function-specific 3 |
| alchwin | 3 | function-specific 3 |
| trialwin | 2 | function-specific 1, function-specific (with struct field offsets) 1 |
| cmdump | 1 | library alias name (dcp) 1 |
| crimewin | 1 | function-specific 1 |
| pokerwin | 1 | function-specific (with struct field offsets) 1 |

### sv UI (50)

- function-specific: 35
- library alias name (dcp): 6
- function-specific (with struct field offsets): 5
- small: constant / other: 3
- D3OBJECT flag byte read (layout done, function-specific): 1

| unit | drafts | causes |
|---|---|---|
| sv | 34 | function-specific 23, library alias name (dcp) 5, small: constant / other 3, function-specific (with struct field offsets) 2, D3OBJECT flag byte read (layout done, function-specific) 1 |
| svtip | 8 | function-specific 7, library alias name (dcp) 1 |
| svgrave | 6 | function-specific 4, function-specific (with struct field offsets) 2 |
| svcannon | 2 | function-specific 1, function-specific (with struct field offsets) 1 |

## Libraries after tools/tl/tl_pair.py

tools/tl/tl_pair.py placed the library items that decompanion/addrs/tl.txt lacked (run with `--all --max-diff 100000 --fields
--search --siblings --write` until it accepts nothing; then `dcp build`, `dcp check tl`). Four ways, each checked
against the member's bytes where it has any: the drafts' differing relocated fields (callees, vtables); the DIR32
and REL32 fields of the library code with entries (literals, callbacks, statics two members define as
`unit:name`); a unique find of the member's bytes in a gap of the table (or next to an entry, for small or
repeated ones); a placed symbol of the same non-COMDAT member section. 561 new entries (one moved), 580 new byte items; the drafts
ai_OpenMasterListPage, ai_Tutorial, d3d_LoadTexture, _iob and __decimal_point_length (0x65c0c0 was "acos", the
datum is at 0x65c0b8) are byte too.

`dcp status tl`: library 1870 items (1820 byte, 50 draft) -> 2429 (2394 byte, 35 draft); libcode (library code no
entry names, compared at its own address) 736 -> 184.

What is left in the libraries:

- 33 drafts, all at +0x1 (`mov eax, offset`): the EH funclet of a d3dx8 function (`__ehhandler`, a `$L` label of the
  member's associative `.text$x` COMDAT: `mov eax, $T (FuncInfo); jmp ___CxxFrameHandler`). Our map does not name
  it, dcp shows ours as a raw address (`ours 0x6136a5 | the original's _validdrive+0x313`) and does not take a `$L`
  label as a table name (`cd3dxcodec:$L52733` stays missing). The funclets sit at 0x6141f4..0x6146b5 in the original
  (the `.text other` gaps there, about 1.2 KB). A dcp matter: naming the labels of members (and the `$T` FuncInfo in
  `.xdata$x` they load) would make these byte. Units: createmesh 15, cd3dxcodec 7, cd3dxblt 9, cd3dximage 1,
  d3dx8tex 2 (CreateTextureFromFileInMemoryEx, SaveSurfaceToFile).
- IID_ID3DXMesh, IID_ID3DXBaseMesh: byte since d3dx8.lib is searched before dxguid.lib (notes/build-reasons.md,
  Target tl, library_order). Not another SDK release: the image's values ({CCAE5C3B-4DD1-4D0F-997E-4684CA64557F} at
  0x619938) are the DirectX 8.1 SDK's own (d3dx8mesh.h, d3dx8.lib's init.obj); the 8.1 SDK's dxguid.lib still
  carries the 8.0 values ({9D84AC46-...}), and the first object loaded keeps a selectany GUID.
- /OPT:ICF folds that differ: the original keeps apart or folds otherwise what ours folds (the GXTri3Mesh<WORD> and
  <DWORD> members, sse_/sse2_ variants, the NeighborInfo / D3DXCOLOR / SVertexHashEntry constructors,
  jpeg_free_large / zcfree, _CallMemberFunction0/1, the CD3DXCodec_DXT1..5 / UYVY / YUY2 destructors). Not another
  d3dx8.lib either: the original holds all seven codec constructors (their `mov [esi], vtable` at 0x5e662b,
  0x5e6643, 0x5e6660, 0x5e6694, 0x5e66ac, 0x5e670d, 0x5e6725 for the seven vtables 0x619d94..0x619df4, as ours),
  only the folded destructor / ??_G survivors sit elsewhere among them (0x5e664f after the second constructor,
  ours after the first): which identical copy survives is LINK's unstable qsort over the whole /OPT:ICF array
  (notes/vc6-data.md, "How LINK 6.00.8447 /OPT:ICF picks the survivor"), a matter of the final link-layout fitting.
  Their names stay without entries; the tabled alias covers the address.
- Literals and small data with no unique bytes and no placed reference (4-byte floats, the `_real` names our map
  truncates, LIBCMT's ambiguous strings): about 60 literals and 20 data (`_amblksiz`, `__lc_time_c` ..).
- Three small LIBCMT gaps (`.text other`): 0x606b50 (3 bytes before strchr), 0x60bd6c (int 3 fill), 0x60d75c
  ("VC20XC00", the EH magic in .text).
