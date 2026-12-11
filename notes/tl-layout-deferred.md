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
| ai_DecideLeisureAction | 0x497e60 | ICF survivor | +0x2ee call into the `return 1` group: ours reaches another copy (0x40ba10) |
| ai_LawSelectionEntry | 0x5b1e70 | ICF survivor | +0x2c jmp into the `return 0` group: ours reaches another copy (0x40ba20) |
| ai_MsgPayPct1to3Type0c | 0x4a5430 | ICF survivor | +0x58 call into a `return 1` group: since the TL's minimal d3_MirDrawObject (`return 1`, src/d3_mir.c) joined the group, ours reaches another copy (0x45fb00) |

Removed for this phase: the stub keys d8_StubPad0..4 of src/tl/d8_vesa.c (commit 3075e2df), which steered
the survivors above while the TL's sources are incomplete. In the final phase: the TL's own empty functions (ch
tl:0x402da0, usegood tl:0x5be140) as sources first, then a fit with `icfs pads` if survivors still differ.
