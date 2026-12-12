# TL: items left to the final link-layout phase

Link-layout effects (which copy /OPT:ICF keeps, the order of the commons, where library members land) are not
refitted while the TL's code is still changing; they are fixed once, in a final layout phase (tools/icf: tl_link.py,
icfsim.py, the `pads` mode of icfs.c stay for it). An item that is a draft only because of such an effect is listed
here with its cause; matched/tl.txt does not hold it until then. Only instruction or encoding changes inside a
function count when a change is judged; differences that come only from these causes do not.

| item | TL address | cause | what differs |
|---|---|---|---|
| d3t_InflateObjectTree | 0x413700 | ICF survivor | the image's survivor of the empty functions; in our link another empty function survives, so the item is unplaced |
| main_Init | 0x51ff10 | ICF survivor | +0xe `push d3t_InflateObjectTree`: ours pushes the empty function that survives (0x4df5a0) |
| gm_ReleaseCharacter | 0x4f1df0 | ICF survivor | +0x30 `call d3t_InflateObjectTree`: ours calls the surviving empty function |
| ai_LawSelectionEntry | 0x5b1e70 | ICF survivor | +0x2c jmp into the `return 0` group (the image's ch_CreateLowPolyBody): ours reaches another copy (0x52ae00 since the D3BGF change) |
| ai_RegisterBaseActions | 0x48fb60 | ICF survivor | +0x74 stores the `return 1` group's survivor (the image's usegood copy tl:0x5be140, ai_UseGoodWeakenSkills+0x210): ours stores the copy our link keeps |
| ai_DecideLeisureAction | 0x497e60 | ICF survivor | +0x2ee call into the `return 1` group: ours reaches another copy (it flips with each change of the functions our link keeps; byte at commit dff445d6, a draft again since the D2 structs) |
| ai_OfficeApplicantsWindow | 0x58e1b0 | ICF survivor | +0x2e4 `push ch_CreateLowPolyBody`: ours pushes the surviving copy of the `return 0` group |
| ai_MsgPayPct1to3Type0c | 0x4a5430 | ICF survivor | +0x58 call into a `return 1` group: ours reaches another copy (it flips as ai_DecideLeisureAction) |
| ai_MsgNoOp | 0x4a5550 | ICF survivor | rmsg's static empty function, the image's survivor of its group (ai_MsgPayPct1to3Type0c calls it at +0x58); our link keeps another copy, so the item is unplaced |
| ch_CreateLowPolyBody | 0x402da0 | ICF survivor | the image's survivor of the `return 0` group; since the D3BGF change (the set of functions our link keeps changed) ours keeps sv.c's copy (0x52ae00), so the item is unplaced |
| ch_SetLowPoly | 0x402860 | ICF survivor | +0x74 `call ch_CreateLowPolyBody`: ours calls the surviving copy (0x52ae00) |
| d3_DeflateScene / d3_InflateScene | 0x433780 / 0x4337f0 | ICF survivor | the call of the empty functions' survivor (as gm_ReleaseCharacter); byte when d3t_InflateObjectTree is placed |
| D3DX self_destruct / jinit_memory_mgr | 0x5f7bc6 / 0x5f7bf6 | ICF survivor | the call at +0x25 / +0x24 of an empty function: ours reaches _fpclear, the image _matherr+0x3; they flip with the empty functions' survivor |
| ai_RegisterGraveActions | 0x47f080 | ICF survivor | +0x1c6 / +0x1cd store ch_CreateLowPolyBody: ours stores the surviving copy (0x52ae00) |
| _tr_init | 0x456ae0 | ICF survivor | +0x0 call into the empty group (init_RoomNoOp ..): ours reaches rmsg.c's copy (0x4b0810); byte again since the D3DX matrix change, a draft again since the TL's D2VIEW (ours reaches 0x4ad540) |
| d3_Shutdown | 0x4323a0 | ICF survivor | +0x1dc `call d3fl_Exit` into the empty group (the image's d3t_InflateObjectTree): ours calls the surviving copy (d8_vesa.c's 0x41a670 since the TL's d3s) |
| he_ReleaseEvents | 0x52bc00 | ICF survivor | +0x5 / +0x14 / +0x23 calls into the `return 0` group (the image's ch_CreateLowPolyBody): ours reaches another copy since the D3DX matrix change (d3_mat.c's three functions left the TL link); byte with the TL's texture manager (925bc33d .. 2f656f09), a draft again since the TL's D2VIEW (the group's survivor moved from sv.c's copy to amr.c's) |
| cm_InitScenes | 0x4d3940 | ICF survivor | +0x2d push the empty group's survivor (cmscene's registration of main_Nothing's copy, the image's d3t_InflateObjectTree): ours pushes the copy our link keeps |
| he_RegisterEventTypes22 | 0x541690 | ICF survivor | +0x0 / +0x5 push the empty group's survivor (the image's d3t_InflateObjectTree): ours pushes the copy our link keeps |
| ch_ReleaseSit, ch_MoveToScene, ch_StartWalkAnim, ch_ActWalkCells, gm_AssignBuilding, init_AfterTownLoad, he_RunConstruction | 0x405700, 0x4030f0, 0x4089e0, 0x409900, 0x4f0d30, 0x5019d0, 0x55a440 | ICF survivor | the call of ch_InflateModel (empty in the TL, ch.c), the image's d3t_InflateObjectTree: ours calls the copy our link keeps |

Byte again with the TL's d3_sky (src/tl/d3_sky.c, the set of functions our link keeps changed once more):
d3t_InflateObjectTree, main_Init, gm_ReleaseCharacter, ai_DecideLeisureAction, he_ReleaseEvents (back in
matched/tl.txt; their rows stay, as they move with the next such change). With the TL's d3_light
(src/tl/d3_light.c) ai_DecideLeisureAction and he_ReleaseEvents fell again (the same calls as in their rows). With sv_RedrawScreen's TL
form (tl:0x5121e0, no fade or back surface copy) main_Init and gm_ReleaseCharacter fell again (the empty group's
survivor moved from agi_geom.c's copy 0x443f50 to d2.c's 0x466830) and he_ReleaseEvents is byte again.

Removed for this phase: the stub keys d8_StubPad0..4 of src/tl/d8_vesa.c (commit 3075e2df), which steered
the survivors above while the TL's sources are incomplete. In the final phase: the TL's own empty functions (ch
tl:0x402da0, usegood tl:0x5be140) as sources first, then a fit with `icfs pads` if survivors still differ.

The survivors of these groups move with every change of which functions our link keeps (/OPT:REF, the TL's
guarded code): the items above fall and come back from commit to commit (ch_CreateLowPolyBody's group was byte
at 4777a5d6, not before or after). They are judged in the final layout phase only.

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
| gm_LoadTables | 0x4ec750 | the TL's D3INITCFG (include/d3_engine.h: no triple, no maxhicol; net k = -2) | from +0x1ce: esi / edi swapped for the two table pointers of its loops (the image: edi the index, esi the pointer) |
| cm_RunTrial | 0x4c9a20 | the TL's D2SEG (include/d2.h: w a dword, no padding; net k = -1) | +0x16ac: the reload of [esp + 0x1c] into ebp after the load of [esp + 0x774] in the image |
| ai_CharInfoPanel | 0x5b2ff0 | never byte in the TL (polish pass: byte with 3..5, 12..15, 18, 19, 38 or 57 dummy externs right before it, mod 64) | +0xaf1: the three reloads at the join, `mov ebx, [esp + 0x10]` last in the image, first in ours |
| d3anim_CreateMorphAnim | 0x42d1a0 | never byte in the TL (d3 polish pass: byte with 37..39, 42..58 or 60 dummy externs right before it, mod 64) | +0x399 / +0xa16: two parameter reloads one instruction later in the image (`mov edi, [ebp + 8]` after `mov ebx, [ebp + 0x1c]`) |
| ai_TutorialInitChapter3 | 0x567b90 | never byte in the TL (polish pass: byte with 41, 43, 51 or 59 dummy externs right before it; sv_t's known sensitive chapter, vc6-matching.md) | from +0x88b: the registers of the float constants stored into the step records (0x420c0000 in edi in the image, 0x428e0000 in ours) |

ai_CalcAngriff is byte again (matched at 34664923; its row removed).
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
