# TL: items left to the final link-layout phase

Link-layout effects (which copy /OPT:ICF keeps, the order of the commons, where library members land) are not
refitted while the TL's code is still changing; they are fixed once, in a final layout phase (tools/icf: tl_link.py,
icfsim.py, the `pads` mode of icfs.c stay for it). An item that is a draft only because of such an effect is listed
here with its cause; matched/tl.txt does not hold it until then. Only instruction or encoding changes inside a
function count when a change is judged; differences that come only from these causes do not.

## /OPT:ICF survivors (measured 2026-12-12, after 67d42d39)

dcp compares a relocation by the name it reaches, and a folded group's names all reach the survivor, so it does not
see which copy our link keeps (every caller of the groups below is byte for dcp and in matched/tl.txt). The raw
image does. tools/icf/tl_image.py reads the image's survivors from its bytes (a walk of our link's library
contributions in link order over the original's .text, relocations masked; the game's from addrs/tl.txt) and saves
them as tools/icf/tl_survivors.json; `icfsim.py --target tl --dir build/link/tl` (after tl_link.py) compares LINK's
prediction with it. The game's groups, our link (map) against the image:

| group (members) | image's survivor | our link's |
|---|---|---|
| empty (11) | d3t_InflateObjectTree (tl:0x413700) | d2_FlushDirty |
| `return 0` (20) | ch_CreateLowPolyBody (tl:0x402da0) | ai_MsgNothingType2d (rmsg) |
| `return 1` (6) | ai_UseGoodNoEffect (tl:0x5be140) | cm_ExAccept |
| rmsg's empty pair (with tr_static_init) | ai_MsgNoOp (tl:0x4a5550) | the same |
| NextMat pair | agi_NextMat (tl:0x442d10) | bgi_NextMat |
| bio_wr_i / bio_wr_f | bio_wr_f (tl:0x401320) | bio_wr_i |
| gm_SumListAmounts / Money | gm_SumListAmounts | the same |

Before 67d42d39 the empty group was right and the rmsg pair was not; agi_NextMat (the image's, one COMDAT more in the
array) moved the sort. Of the 57 library groups (d3dx8 and LIBCMT, 7 game groups besides) 27 keep another copy than
the image: createmesh's GXTri3Mesh<I> / <G> twins (13), cd3dxcodec's destructors and deleting destructors (4), sse /
sse2 (4), jpeg (3: ignore_message, output_message, jpeg_mem_term / fpclear), OnResetDevice (sprite / render to
surface), Frame / ArrayUnwindFilter, strncnt (a_cmp / a_map). They come from the same sort, so one fit has to take
all of them (about 35 constraints) with the game's keys.
Why no fit now: game COMDAT sizes are 16-aligned and 76 drafts still have other sizes than the image's (setting 26
of them to the image's extents changed the model's hits from 34 to 33 of 64), and every source change moves the sort
(VC6's qsort is not stable). A pads hill climb over 10 free keys reached 49 of 64 at best. The fit is left for the
end, once the drafts are byte: then the array's keys are the image's, and the order of the TL-only COMDATs (the
exe's survivors must not move: exe-only COMDATs in shared units are 14, so the exe's array is nearly fixed) is the
only free part.
Round 10 (2026-12-13, after ai_AlchemistResearchWindow byte): does the fit wait for the off-size drafts? No.
The model (icfsim's array of our link, checked against our link.log: all 60 primary fold groups with LINK's
survivor; the 4 others are transitive) scores 31 of the 60 groups the image's survivors constrain (game 2 of 7,
library 29 of 53). With every draft's key set to the image's (size = room for the 12 off-size drafts; relocation
counts from a DIR32 / REL32 count of both images' code: d3_CornerCB +1, d2_RedrawView -1, the others equal) it
scores 30: chance level (one random COMDAT inserted among the game objects: median 32, 5000 trials; every single
deletion of one of the 7274 COMDATs: median 32, best 43). Only one off-size draft moves any survivor at all:
sv_TabButtonRow (ours 336, the image's 320) decides group 58 (sse_ / sse2_D3DXMatrixMultiply, key 336: our
key joins its run); the other 11 change nothing alone or together, nor do the two relocation counts. So the
sizes matter for one group, and the rest is decided by the array's composition: COMDATs the image cannot show
(functions /OPT:REF removed from the TL's own versions of the units, whose number, keys and places are not
known) and their positions. Tried and ruled out as the decider: surf.obj's place in the link order (its 12
COMDATs are all discarded, so the image does not fix it; every one of the 153 object boundaries: 23..40 of 60,
no outlier), VC7's qsort (median-of-three, as a later msvcrt.dll could have given LINK; a scratch port of VC7's
qsort.c written from memory, not checked against a binary): 25 of 60, worse than
VC6's. A fit therefore needs about 60 bits from invented COMDATs; the exe's 5 constraints took two invented
bodies, and a pads hill climb here stopped at 49 of 64. No fit applied: any one found now would be a fit of
invented keys with no evidence for them, and it would have to be redone after sv_TabButtonRow reaches 320.
What the fit needs: sv_TabButtonRow at the image's size (the one draft that counts), then a search over removed
functions in the TL's own units (src/tl/*.c and the shared units' TL versions) with the room-sized array
(scratch: icfsim's array dumped with `room` keys for the drafts; icfs.c `base` / `rand` / `pads` on it).

Model fixes made for this: a COMDAT /OPT:REF discards keeps its place in the sort but joins no group (icfsim reads
`Discarded ..` from link.log; this is why the old model named lobby_Nothing the empty group's survivor, and why the
server's log has 5 groups, not the 7 server_survivors.json listed); icfs.c holds 256 groups (the TL has 66).

## Import address table (mss32's order)

The image's hint/name strings (.idata$6, LINK's pull order) equal ours, Rich equals ours entry for entry, and
tools/iat/iatsim.py predicts our IAT 229/229 and the image's 210/229: every DLL but mss32 (12/31) at the image's
index. The mss32 batch is sfx's, the same in both targets (31 visible imports, 20 of sfx's unlinked wrappers: the
exe's fit, notes/vc6-data.md s28, one of many that fit the exe). With the TL's array the exe's placement of the 20
hidden imports gives the TL's mss32 12/31; a search over the placements (the number of hidden imports between each
pair of visible ones, both arrays sorted with VC6's qsort) finds placements that give both images exactly
(exe 212/212 and TL 229/229 at once), the nearest to the exe's 8 imports away, e.g. per gap before visible import
k = 0..31 (visible order: last_error, startup, shutdown, .., get_timer_highest_delay):
`0 0 0 0 0 0 0 0 0 0 0 1 2 0 0 0 0 4 0 1 1 1 0 0 0 0 2 0 3 1 4 0` (the exe's:
`2 0 0 0 0 0 0 0 0 0 1 0 0 0 0 0 0 7 0 0 3 0 0 0 0 0 2 0 1 0 4 0`). Every joint placement puts one hidden import
between allocate_sample_handle and set_named_sample_file and two between set_named_sample_file and
release_sample_handle, none before startup. Taking one means moving sfx.c's unlinked wrappers in both targets, and
they are part of the exe's /OPT:ICF fit (sfx_ActiveSamples, sfx_GetSamplePos, sfx_GetStreamPan): left for a step
that refits the exe's survivors with them.
Evaluated 2026-12-12: the nearest joint placement needs 8 of sfx's unlinked wrappers moved (sfx_SetRedistDir and
sfx_MsCount from before startup, sfx_ActiveSamples, three of the seven after the 17th visible import, two of the
three after the 20th) to after sfx_AllocSample (1), sfx_SetSampleFile (2), sfx_SetSamplePan (1) and the 21st (1).
Moving them changes the exe's COMDAT array order, and the exe's 7 fold groups (the model, scratch exeicf.py, checked
against the exe relinked with /VERBOSE: same image) then keep other copies: 0 of 398 natural arrangements keep all
7, and 0 of 60000 random arrangements with the keys of the four bodies we do not know (udp_LocalAddresses,
sfx_GetSamplePos, sfx_ActiveSamples, sfx_GetStreamPan, sizes 64..128, 3..4 relocations) varied. An exe ICF survivor
that moves changes the exe's image, so the TL's mss32 row stays at 12/31 until a wider refit of the exe's fit
(other wrappers' bodies, or the order of other sfx wrappers) finds one that holds both.

## The raw image (measured 2026-12-12, after 67d42d39)

Headers: entry 0x6081a3 (image 0x6082a3), .text vsize 0x2135b5 (0x2136b5), .data vsize 0xf03344 (0xf03304);
image size, .rdata, .data1 and .rsrc sizes equal. Differing raw bytes: .text 2081989 of 2179072 (everything behind
bio_rd_v3 is shifted), .rdata 719 of 45056 (mss32's IAT, code pointers), .data 1404 of 258048 (code pointers
into the shifted .text), .data1 and .rsrc 0.
.text -256: the game's code ends -288 (the 76 drafts' sizes; the non-draft shifts cancel: bio_wr_i / f, the ICF
survivors above each 16 apart, d3if_Prerender's order), and the library part adds +32 (its ICF survivors and the
alignment behind them, the createmesh / cd3dxcodec / sse runs). The entry (mainCRTStartup) moves with it (-256).
.data +0x40: the commons. The image puts d2_Quads (shp's 0x2b000-byte quad queue) last among the game's commons
(tl:0x14f6f40, after udp's group, before d3dx8's rsqrt_nr statics); ours in shp's group (0xfb62e0): by LINK's
common rule (notes/vc6-data.md) the image's owner is an object before udp in link order (bio, bio_rw, bmp) or a
library member, none of which plausibly has a tentative definition of it. With the in-group name order (the COMM
bumps behind huge commons depend on the names) the extent differs by 0x40. Open: who defined d2_Quads.

## Declaration-set casualties (fitted once, with the final headers)

The code of a few functions depends on their literals' C1 ordinals mod 64 (notes/vc6-matching.md, "Declaration
set"), so a header change elsewhere can flip them without any change of their own. While the TL's headers are still
changing, a header change whose net declaration count no plausible form can steer is accepted, and the functions it
flips are listed here instead of steering the count with invented declarations. Once the headers are final, the
declaration set is fitted once (tools/tl/declscan.py) and these return to byte.

| item | TL address | fell in | what differs |
|---|---|---|---|
| ai_CalcMeisterDiebe | 0x470360 | the TL's tex_ReloadAll without keep (include/d3_engine.h, one parameter) | 11 bytes from +0x366: `mov [esp + 0x30], edi` after `mov esi, ai_Grid+2` in the image (twice) |
| ai_CalcMeisterWache | 0x46f2e0 | the TL's D3SURF box / pts (include/d3.h: the stock box's corners and their points before nkeys, a union with ours keys / tris; net k = +3) | 10 bytes from +0x289: `mov [esp + ..], edi` after `mov esi, ai_Grid+2` (as ai_CalcAngriff's) |
| ai_ChangeProfessionWindow | 0x5bb050 | the same D3MESHSUB change | `mov ebx, [esp + 0x630]` 4 bytes later at +0xe9 in the image; and +0x26c / +0x468 push its own address, which our link places 0x740 lower since the TL's d3s |
| ai_CharInfoPanel | 0x5b2ff0 | never byte in the TL (polish pass: byte with 3..5, 12..15, 18, 19, 38 or 57 dummy externs right before it, mod 64) | +0xaf1: the three reloads at the join, `mov ebx, [esp + 0x10]` last in the image, first in ours |
| d3anim_CreateMorphAnim | 0x42d1a0 | never byte in the TL (d3 polish pass: byte with 37..39, 42..58 or 60 dummy externs right before it, mod 64) | +0x399 / +0xa16: two parameter reloads one instruction later in the image (`mov edi, [ebp + 8]` after `mov ebx, [ebp + 0x1c]`) |
| ai_TutorialInitChapter3 | 0x567b90 | never byte in the TL: an open declaration-set case (polish pass and round 17, at the current headers: byte with 41, 43, 51 or 59 dummy externs right before it, mod 64; sv_t's known sensitive chapter, vc6-matching.md). Round 17's padding (41 in front, 23 behind under DCP_TARGET_tl) was reverted in round 18: no dummy padding, the set is fitted once at the end with the final headers (tools/tl/declscan.py) | from +0x88b: the registers of the float constants stored into the step records (0x420c0000 in edi in the image, 0x428e0000 in ours) |
| cm_RunCouncilSession | 0x4c7160 | never byte in the TL (4 bytes differing with 6, 7, 10..16 or 21..53 dummy externs right before it, 5569 / 5570 with the others, mod 64; re-measured 2026-12-12, with cm_RandomCitizenModel's local in front) | +0x145e after the holder rows' loop: the image reloads `mov esi, [esp + 0x20]` before `mov ebx, [esp + 0x24]`, ours the other way round, under every set; tried: the shown flag, the nested ifs, the row step, a named count |

Sizes (round 5 of the polish, 2026-12-12; raw = the function's bytes, al = its 16-aligned COMDAT): two of these
casualties change the image's layout as well, so their size is part of the final fit. cm_RunCouncilSession ours 7050
(al 7056) against the image's 7057 (al 7072), raw -7: the voters loop's 1 is the constant in edi in the image (`mov
edi, 1`, the exe's code from the same source) and a 0 in ours, plus the +0x145e reload order. gm_LoadTables is byte
since round 8 (a pointer to the extensions field under DCP_TARGET_tl, f3gmt.c). The other rows are at the image's size
(ai_CharInfoPanel, d3anim_CreateMorphAnim, ai_TutorialInitChapter3, ai_CalcMeisterDiebe, ai_CalcMeisterWache,
ai_ChangeProfessionWindow: raw +0).

Drafts off the image's 16-aligned size (round 10, 2026-12-13): as round 9's list below without
ai_AlchemistResearchWindow (byte: x / y block locals of its two place loops, notes/vc6-matching.md, "Frame slots
and register homes"): net -16. Of these only sv_TabButtonRow moves an /OPT:ICF survivor (above).

Drafts off the image's 16-aligned size (round 9, 2026-12-13; ours - room, al; `exetldiff.py --table` lists them):
d2_DrawTextLine +32, d3fl_PrepareWater +16, d3iot_ExpandVerts +16, d3sm_ShadowCB +16, sv_TabButtonRow +16,
ai_AlchemistResearchWindow +16 (frame 0x260 against the image's and the exe's 0x25c, the code otherwise equal with
registers masked), ai_ShowBldCarts +16, d2_RedrawView -32, d3fl_BuildLayers -32, d3_CornerCB -16 (was +32; raw 3
bytes short of the image's 1379), cm_RunCouncilSession -16, d2_CreateWindow -16, d2_DrawSlider -16: net 0 (round
8's end +48). Round 8's list follows.

Drafts off the image's 16-aligned size (round 8, 2026-12-13; ours - room, al): d3_CornerCB +32, d2_DrawTextLine
+32, d3fl_PrepareWater +16, d3iot_ExpandVerts +16, d3sm_ShadowCB +16 (was +48), sv_TabButtonRow +16,
ai_AlchemistResearchWindow +16, ai_ShowBldCarts +16, d2_RedrawView -32, d3fl_BuildLayers -32,
cm_RunCouncilSession -16, d2_CreateWindow -16, d2_DrawSlider -16: net +48 (round 8's start: -32 with 15 rows).
At the image's size now: d2_DrawWindow (was -32, 31 bytes of slots differ); byte: gm_LoadTables (was +16). The
causes are allocation and frame (notes/vc6-matching.md, "Frame slots and register homes"), cm_RunCouncilSession's
the declaration count (row above; at room with 5, 6, 9..15 or 20..39 dummy externs in front).

ai_CalcAngriff is byte again (matched at 34664923; its row removed).
Fit attempt (2026-12-12), counts re-measured with N dummy externs right in front of each item (`dcp try`, N mod 64):
ai_CalcMeisterWache 15, 18..37, 42, 43; ai_CalcMeisterDiebe 3..5, 29, 30, 50, 51, 56 (both in ai.c, Diebe behind
Wache: one block in front of Wache needs 29 or 30); ai_CharInfoPanel 3..5, 12..15, 18, 19, 38, 57 and
ai_ChangeProfessionWindow 34..43 (lcamt, ChangeProfessionWindow behind: one block needs 38); gm_LoadTables 3, 5, 7,
12, 14, 16; ai_TutorialInitChapter3 41, 43, 51, 59; d3anim_CreateMorphAnim 37..39, 42..58, 60; cm_RunCouncilSession
4 bytes at 6, 7, 10..16, 21..53, else 5569. A shift in a shared header is no route: the TL's own d3_anim
declarations in d3_anim.h (D3ANIMVERT, which d3_interface.c and d3_anim.c both hold, and the prototypes of
d3anim_CreateAnimMesh / BlendWeights / WriteVerts / GetMesh, 35 symbols; d3_anim.h reaches every casualty unit
through ch.h) made Wache, cm_RunTrial and ChangeProfessionWindow byte but dropped ai_CalcAngriff,
ai_CalcMeisterRaeuber, main_RoundReport, ai_TutorialInitChapter2, ai_PersonnelBook and ai_HelperBook; a declscan at
its end (N = 0..29) and behind D3INITCFG in d3_engine.h (N = 1, 2, 62, 63) found no N that gains without a fall
(best +1 at N = 4, 5). The byte sensitive functions of the exe's fit hold only at the current counts, so each
casualty needs a declaration local to its unit, and lcamt.c, ai.c, f3gmt.c and tutchap.c have no TL-only text (no
TL call, prototype or record) that would give one; src/tl/d3_anim.c's TL declarations (the D3ANIMVERT record, the
new functions' prototypes) count 22..31 in front of d3anim_CreateMorphAnim, none of its counts. Left as listed.
Round 18 (climb.py `--declset`, report only, no padding applied): at the current headers d3anim_CreateMorphAnim
byte with 36..38, 41..57 or 59 in front; ai_CalcMeisterDiebe 3..5, 29, 30, 50, 51, 56; ai_ChangeProfessionWindow
32..41; ai_CalcMeisterWache 15, 18.. as above. Closer text forms found there and not applied (declaration-set
cases are left alone): CreateMorphAnim 8 -> 4 with a declaration moved out of its block, Wache 10 -> 3 with half
inlined, Diebe TL byte with p = ch->target and the arms swapped (the exe's copy goes to 10).

cm_RunTrial is byte with one more symbol in front of it in cmscene: cm_RandomCitizenModel (unlinked, its body ours)
spells the model through a local (its row removed). The TL's d2_HidePicture prototype moved from cmscene.c / lobby.c
into d2.h (beside d2_ShowPicture): no item moved.
cm_RunTrial (b708a618) was byte again with the TL's tex_Reload (net k = -1 there) and fell with tex_ReloadAll's TL
prototype (row above). With that prototype he_RunBurglary (b708a618, D2SURF) and ai_TutorialInitChapter2 (the TL's
D3SKY) are byte again; their rows are removed.

With src/tl/d3_engine.c on <d3d8.h> (the exe's d3_DrawSortedD3D and d3_EvictTextures dropped from the copy, the TL
has neither) our link keeps lobby.c's empty function instead of d3_tools.c's: d3t_InflateObjectTree, main_Init,
gm_ReleaseCharacter, d3_DeflateScene, d3_InflateScene, ai_MsgPayPct1to3Type0c and two D3DX jpeg members fell (their
rows above); _tr_init and ai_RegisterGraveActions are byte again.
With the TL's d3d_SetViewport prototype ai_ProductionWindow is byte again (its row removed).
With the TL's d3_Shutdown (an empty d3fl_Exit and d3d_Exit in the TL) ai_RegisterGraveActions fell again (its row).
With the TL's D3FLTILE cm_RunTrial and ai_ChangeProfessionWindow are byte again (cm_RunTrial's row removed).
With the TL's d3_Render (src/tl/d3_engine.c, D3SURF's box / pts) d3_AddFLChunk, ls_ReadSaveHeader and he_RunBurglary
are byte again (rows removed); d3t_InflateObjectTree, main_Init, gm_ReleaseCharacter, d3_DeflateScene,
d3_InflateScene and ai_MsgPayPct1to3Type0c are byte again (ICF, their rows stay); _tr_init fell again (its row).
With the TL's d3s (src/tl/d3s.c, the exe's d3s.c no longer in the TL link) our link keeps d8_vesa.c's empty
function (0x41a670) as the empty group's survivor: d3t_InflateObjectTree, main_Init, gm_ReleaseCharacter,
d3_DeflateScene, d3_InflateScene and d3_Shutdown (its call of d3fl_Exit at +0x1dc, row below) fell; _tr_init and
ai_TutorialInitChapter2 are byte again (the latter's row removed). ai_CalcMeisterRaeuber and ai_ChangeProfessionWindow
fell with the D3MESHSUB change (rows above).
With the TL's d3_fl (src/tl/d3_fl.c, the TL's D3FLTILE / D3FLMAP in include/d3_fl.h) ai_CalcAngriff is byte again
(its row removed), ai_DecideLeisureAction and he_ReleaseEvents are byte again (ICF, their rows stay); _tr_init fell
again (its row).
With the TL's d3_anim (src/tl/d3_anim.c) and the TL's d3_io_t stock objects (D3BGF tl:0x204..0x2a0)
d3t_InflateObjectTree, main_Init, gm_ReleaseCharacter, d3_DeflateScene, d3_InflateScene, d3_Shutdown and
ai_MsgPayPct1to3Type0c are byte again (ICF, their rows stay); ai_DecideLeisureAction and he_ReleaseEvents fell again
(their rows); ai_CalcMeisterRaeuber and rt_EditPointDialog are byte again (the former's row removed); ai_CalcAngriff and
ai_TutorialInitChapter2 fell (rows above).
With the TL's d3sm_BoundsCB / d3sm_Build (src/d3_sm.c, the stock object's box in world space) ai_MsgPayPct1to3Type0c
fell again (ICF, its row); gm_LoadTables is byte. Removing the exe's d3_TransformSurf / d3_TransformMeshes from
src/tl/d3_engine.c (not in the image, now unreferenced) moves the empty group's survivor again (d3t_InflateObjectTree,
main_Init, gm_ReleaseCharacter, d3_DeflateScene, d3_InflateScene, d3_Shutdown fall): they stay in the copy for now
(/OPT:REF drops them).
With he_RunDueNow and he_StartExam at their TL places in he_person (tl:0x5318e0 / 0x5320e0) d3t_InflateObjectTree,
main_Init, gm_ReleaseCharacter, d3_DeflateScene, d3_InflateScene and d3_Shutdown are byte again (ICF, their rows
stay); he_ReleaseEvents and the two D3DX jpeg members fell again (their rows).
With the TL's empty ch_InflateModel (ch.c) the empty group's survivor moved again: d3t_InflateObjectTree, main_Init,
gm_ReleaseCharacter, d3_DeflateScene, d3_InflateScene, d3_Shutdown, _tr_init and he_RegisterEventTypes22 fell (their
rows); ch_CreateLowPolyBody, ch_SetLowPoly, ai_RegisterGraveActions, ai_DecideLeisureAction, he_ReleaseEvents,
ai_OfficeApplicantsWindow, ai_LawSelectionEntry and the two D3DX jpeg members are byte again (their rows stay).
With the TL's light presets init_RoomNoOp / init_NoRoomNoOp (f3init.c, tl:0x5015e0 / 0x501650; empty and folded in
the exe) the `return 0` group's survivor moved: ch_CreateLowPolyBody, ch_SetLowPoly, ai_RegisterGraveActions,
ai_DecideLeisureAction, he_ReleaseEvents, ai_OfficeApplicantsWindow and ai_LawSelectionEntry fell (their rows);
ai_MsgPayPct1to3Type0c is byte again (its row stays).
Without the relights in ecmd, cm, he_b and rd (the TL has no software relighting) the survivors moved again: the
callers of ch_InflateModel, _tr_init, ch_CreateLowPolyBody, ch_SetLowPoly, ai_RegisterGraveActions, he_ReleaseEvents,
ai_OfficeApplicantsWindow and ai_LawSelectionEntry are byte again (their rows stay); ai_MsgPayPct1to3Type0c and the
two D3DX jpeg members fell (their rows).

## Callers not reconstructed yet

Items that are missing only because the TL functions that call them are still stubs in src/tl/d8_vesa.c (the TL's
d3_Render calls the stubs, the exe's callers in our sources are no longer reached, so /OPT:REF drops them):

| item | TL address | its TL caller (stubbed) |
|---|---|---|
| (none) | | |

With the TL's device reset (d3_ResetDevice tl:0x434120, main_WindowProc's TL form, d3_tools' weather vertex
buffers, d2's screen surface pair, shp's vertex buffer group, d2_Open / d2_Exit's TL calls) par_FreeBuffers,
par_CreateBuffers, d3s_ReleaseTargets, d3s_FreeAll and d2's four render-target functions are placed (their rows are
removed); the two D3DX jpeg members fell (ICF, their row above).
ai_MsgPayPct1to3Type0c fell again with the TL's d3_par (its ICF row: ours reaches f3init.c's empty function).
With the TL's d3s d3s_CacheBind, d3s_CacheTexture, tex_Create's callee ts_CreateSurface and d3d_BuildMipmaps are placed
(byte); their rows are removed.
With the TL's d3_fl d3fl_UpdateWater is placed (byte); its row is removed.
With the TL's ai_CreateCityPoint in main.c (tl:0x5252c0; lc.c's copy no longer in the TL link) d3t_InflateObjectTree,
main_Init, gm_ReleaseCharacter, d3_DeflateScene, d3_InflateScene and d3_Shutdown fell again (ICF, their rows);
_tr_init and the two D3DX jpeg members are byte again.
With the TL's shape module (src/tl/shp.c) d3t_InflateObjectTree, d3_Shutdown, d3_DeflateScene and d3_InflateScene are
byte again (ICF, their rows stay). With sv_RunFrame's TL form (byte; d2_EndFrame placed, its row removed; the TL's
d2_FlushDirty is empty) ai_DecideLeisureAction fell again (ICF, its row).
With d2_DrawObjCaption's TL form (byte) d2_DrawTexNow and d2_SetQuadAlpha are placed (their row removed);
ai_DecideLeisureAction fell again with d2's TL functions (ICF, its row).
With the TL's d2_DrawObjects (byte) and d2_DrawPointer d2_DrawShapeScaledLit and d2_DrawMousePointer are placed
(the row removed).
With d2_DrawWindowBackground's TL form (byte; tl:0x4613e0, the caller of tl:0x461659) d2_DrawQuadNow is placed (its
row removed); no TL item is missing now.
With d2's TL d2_SetViewEnabled / d2_ShowPicture / d2_CloseView (byte) ai_DecideLeisureAction fell again (ICF, its
row: the `return 1` copy ours reaches moved).
With the TL's D2SEG (a dword width) main_RoundReport and ai_TutorialInitChapter2 are byte again (rows removed);
cm_RunTrial fell again (its row).
