# TL: items left to the final link-layout phase

Link-layout effects (which copy /OPT:ICF keeps, the order of the commons, where library members land) are not
refitted while the TL's code is still changing; they are fixed once, in a final layout phase (tools/icf: tl_link.py,
icfsim.py, the `pads` mode of icfs.c stay for it). An item that is a draft only because of such an effect is listed
here with its cause; decompanion/matched/tl.txt does not hold it until then. Only instruction or encoding changes inside a
function count when a change is judged; differences that come only from these causes do not.

## Round 81 (2026-12-15): d2_ReadBmpPixels byte (dcp 15 -> 0)

Exe and server image=equal; TL byte 8484 -> 8485, drafts 9 -> 8; no listed item fell. d2_ReadBmpPixels
(tl:0x468080, unit surface, src/tl/surface.c, room 528): dcp 15 -> 0, masked 3 -> 0, size 528 = room. Raw image:
.text 3751 -> 3736, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (total 3785 -> 3770). Scratch r81 (gen1..3.py,
v1..v3.txt; win.c the byte text).

- **Re-measured**: 15 on today's base, one spot: the colour-key sum loads p[2] first (`mov bl, [eax + ecx + 2]`,
  then p[0], p[1]); the image p[0] first (tl:0x46820e). `c1ids need --map 13d:13f`: add(p, 1) residue 3 with
  add(p, 2) in {0, 1, 2}; today both r1 (ranks 57 / 61).
- **Why no spelling inside the sum reaches it**: C1 forward-substitutes and sorts the sum (p[2], p[1], p[0]) and
  every term is four walk entries (add / adr / ld / cvt, or adr / ld / cvt + the sum's add), so the two first
  entries always differ by 0 mod 4. Measured again (all 15): 13 casts / no-op operators on each term (`& 0xff`,
  `* 1`, `| 0`, `(short)`, ...; `(char)` 117..124), the sum through an int local over 1..4 statements (forwarded:
  the walk unchanged), `&buf[..]`, an index local k (`p = buf + k`, `k * 3`); buf[k + n] without p 343..423.
- **Lever**: a self store `p[1] = p[1];` right behind p's assignment (60 placements of 12 self stores scored:
  only this one byte; `p[2] = p[2]` there 2, `p[1] = p[1]` behind d's assignment 14, elsewhere 15). Its first
  entry add(p, 1) at rank 47 (r3), ahead of the sum, add(p, 2) at rank 60 (r0); C2 removes the store. Kept as ours
  (a fit, commented in the source).

Exe and server image=equal; TL byte 8483 -> 8484, drafts 10 -> 9; no listed item fell. d3_GetBoxVerts
(tl:0x44b0d0, unit d3_vtx, the TL's definition first in src/d3_vtx.c, room 896): dcp 15 -> 0, masked 8 -> 0,
size 896 = room. Raw image: .text 3766 -> 3751, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (total 3800 ->
3785). Scratch r80 (gen1.py: the per-row parenthesis subsets; v1..v6.txt the variants files; raw2.py: the raw
section compare without pefile).

- **Re-measured**: 15 on today's base, three spots: (1) `lea ecx, [esp + 0x30]` (the corner pointer) before `lea
  edx, [edi + 8]` (the box pointer) at tl:0x44b32a, the image box first; (2) e[1]'s first two products z, x
  against the image's x, z (tl:0x44b358); (3) the mesh loop's `xor ecx, ecx` before `lea edx, [edi + 8]`
  (tl:0x44b3a4), the image box first. (1) and (3) are the same: the destination's IV init comes second.
- **Lever 1 (from the exe's copy, which writes the keys through `v`)**: `D3VERTEX *v; v = info->box; for (i = 0;
  i < 8; i++, v++)` in both loops (the mesh loop `XFORM(v, &info->mesh->box[i], mat)`): both leas in the image's
  order, no other change in the mesh loop; the corner loop's operand orders moved (31 with the old parentheses;
  26 with v in the mesh loop only fixing that loop's spot).
- **Lever 2**: the corner rows' parentheses searched again on that base: 3 x 128 subsets per row (rows 1 / 2
  plain): row 0 mask 92 alone 4, then row 1 plain: byte. Final e[0] `c[i].x * mat->_11 + (c[i].y) * (mat->_21) +
  (c[i].z) * mat->_31 + (mat->_41)`, e[1] / e[2] plain. All 768 forms of row 0 (6 term orders x 128): 12 byte,
  every one with four parentheses; `XFORM(v, &c[i], mat)` / `XFORM(v, c + i, mat)`: 29.

## Round 79 (2026-12-15): ai_ShowBldCarts byte (dcp 21 -> 0)

Exe and server image=equal; TL byte 8482 -> 8483, drafts 11 -> 10; no listed item fell. ai_ShowBldCarts
(tl:0x5986b0, unit lcdom, room 640): dcp 21 -> 0, masked 6 -> 0, size 640 = room. Raw image: .text 3787 -> 3766,
.rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r79 (gen1..7.py: the variants; score.sh: i / dest /
the row IVs' prio and register per variant through c2trace; put.py: a variant into the source; raw.py).

- **Re-measured**: without round 35's `i = i;` 656 / 616 (the plain text): the button arm is already the image's
  (`mov ecx, eax` before the button store), only the registers differ: i 164 ties dest 164 and takes esi, the row
  step k#1bf 144 ebx. The image needs dest > k#1bf > i (esi, edi, ebx). `i = i;` behind the button store
  (the only one of 42 positions that works) gives i 122, but by keeping the first use's
  `ai_BldCartButtons[i]` unforwarded until after allocation: the store then goes ahead of the copy (the 21
  bytes, tl:0x59888d).
- **Cause**: c2trace --prio, plain against the fit: i's block-15 reference (the text store `ai_BldCartTexts[i]`,
  +28) is gone when the text store's index joins the carts' `i * 4` temporary from the loop head. That happens
  when the button arm counts six `i * 4` occurrences, not five (a second `d2_SetObjFont(ai_BldCartButtons[i], ..)`
  does it with code: i 125, ebx).
- **Lever**: `ai_BldCartButtons[i] = ai_BldCartButtons[i];` at the arm's END (TL only, OURS, commented): no code,
  the sixth occurrence, the forwarding intact: byte. The same self store right behind the button store, dead
  loads into a local, `(void)ai_BldCartButtons[i]`, `if (0)` uses: unchanged (616).
- Tried without effect on the priorities (all i 164 esi): `continue` for the arm, `dest != bld`, the text id
  through a local (before or after SetObjFont, or nested in its call), a button local, a carts pointer local,
  `dest = bld` first, while / `++i` / `count > i`, `*(t + i)`, declaration orders, unsigned i. `i = 0` at the top
  with `for (; ..)`: i 145 (one above the row step) and the clamp's jump threaded past the guard (533); the text
  creation in both arms: i 184.

## Round 78 (2026-12-15): d3fl_Prepare byte (dcp 21 -> 0)

Exe and server image=equal; TL byte 8481 -> 8482, drafts 12 -> 11; no listed item fell. d3fl_Prepare (tl:0x439a10,
unit d3_fl, room 944): dcp 21 -> 0, masked 4 -> 0, size 944 = room. Raw image: .text 3808 -> 3787, .rdata 34,
.data 0, .data1 0, .rsrc 0, headers 0. Scratch r78 (gen1..4.py: the variants; lst2.py: a variant's listing or
scheduler trace; lats.py: the edge latencies; raw.py).

- **The 21 bytes were one scheduling spot**: the image issues the prologue's `push edi` and `n = 0`'s store
  between the third subtraction and the first product's `fld st(2)` (tl:0x439a33), ours two products later (the
  first stall of the x87 chain). `c2sched.py trace`: the fld's edges were fsub(dz0) -> fld latency 1 (stack
  order) and fsub(dx0) -> fld latency 3, ready one cycle after the last fsub. `hack l0:14:15:1` (and `:2`) gave
  the image's listing; region cuts (13..85, 15 + 68) did not (a cut at 15 fixes the head but moves the y / lea
  stores of the later products).
- **Lever**: the origin difference through the vector c (`c.x = map->orgx - cam->pos.x; ..`, products `c.x *
  cam->matrix._11 + ..`): the read of a member gets a data edge from each member's fsub, the last latency 3, so
  push edi and the store fill the two idle cycles. A new D3VECTOR4 / D3VECTOR / `float o[3]` local is byte as
  well; kept: c (the function's existing vector, no new declaration). The exe's d3fl_Draw (src/d3_fl.c) keeps
  dx0 / dy0 / dz0 (byte there).
- Tried before the lever (all 21 or worse): no cam local, cam initialised in its declaration, n = 0 in front of
  the first product, the subtractions inline (864, +16 bytes), 431 paren / `(float)` / `(double)` pairs over the
  three subtractions and the first row's products and sums (21: 37 variants; otherwise 25..164).

## Round 77 (2026-12-15): d3sm_Build byte (dcp 24 -> 0)

Exe and server image=equal; TL byte 8480 -> 8481, drafts 13 -> 12; no listed item fell. d3sm_Build (tl:0x450350,
unit d3_sm, room 1136): dcp 24 -> 0, masked 0 -> 0, size 1136 = room. Raw image: .text 3832 -> 3808, .rdata 34,
.data 0, .data1 0, .rsrc 0, headers 0. Scratch r77 (gen1.py: the variants; raw.py: the raw per-section count).

- **The 24 bytes were one cause, operand order** (not frame slots: masked 0 because `fld [ebp + 0xc]; fadd
  [ebp - 0xac]` and the reverse mask alike): the three corner[3] sums (tl:0x45053e / 0x45054d / 0x45055c) load
  the product first. `c2ids --keys` on today's text: ax is a leaf local, id 0xc0 (hash 0x1800), corner[2].x a
  piece, id 0xc6 (0x18c0): the piece sorts first, as in the exe (0xcc / 0xd2, byte there with the same text).
- **Lever**: no ax / ay / az locals in the TL's; corner[3] repeats corner[1]'s products, `corner[3].x =
  corner[2].x + f * t->scale;` .., and C2 makes each product one CSE temporary (home [ebp + 0xc], the slot ax
  had). A CSE temporary hashes `(id << 6) & 0xffff` with an optimizer id (>= 0x220 here): far above the corner
  pieces' `id << 5`. Byte with either operand order and with or without the dead `float ax, ay, az;`
  declaration (4 of 4 variants); kept: corner[2] first (the exe's order), no declaration. Round 16 / the d3 polish
  pass had tried every spelling that kept the named ax (all one code).
- Not re-measured: round 73's dead `if (0)` id-base block of d3sm_ShadowCB (that function stays byte; d3sm_Build
  needed no id fit).

## Round 76 (2026-12-15): d3_CornerCB byte (dcp 56 -> 0)

Exe and server image=equal; TL byte 8479 -> 8480, drafts 14 -> 13; no listed item fell. d3_CornerCB (tl:0x43cd80,
unit d3_interface, room 1392): dcp 56 -> 0, masked 17 -> 0, size 1379 = the image's (room 1392). Raw image: .text
3888 -> 3832, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r76 (lste.py: differing stretches with an
env; var.py: the body with replacements; rk.py: the watched temporaries' residues; orc.py: c1ids with 3 jobs;
ed1.txt: the hand edits for `c1ids solve --edits`; fin.c the result).

0. **Measuring**: c1ids.Func / dcp try take the FIRST definition, the exe's (under `#ifndef DCP_TARGET_tl`). The
   exe's copy was renamed in the working tree for the whole round (`Func(.., nth=2)` would do too) and put back
   before the build. Pitfall of our own: a harness that chdirs to the root before opening its file arguments
   writes / reads them there; resolve the paths first.
1. **Old fits re-measured**: `x = y = 0` (round 9, frame) and the stock copy's `p` / indexed x (round 9) are still
   needed on the new text (91 / 83 without). Round 41's sweep fits were never applied.
2. **The anim loop's load order** (tl:0x43cf4d, 4 of the 17 masked; no id moves it: the c1ids greedy map left
   exactly these): the image loads verts[i].x / y / z before v's three stores. Notes rule "Which pointers alias a
   block local: those produced inside its scope": v declared in the loop body (verts fetched before) frees the
   loads. With v in the anim loop only the frame grew by 12 (two v slots); v declared in BOTH loop bodies (no v
   at function scope) shares the slot 0x3c: masked 17 -> 10, size right. The stock loop keeps its interleaved
   order (m->points is read inside v's scope).
3. **Compare with the exe's copy**: the exe's (byte) first test reads `p = &c->pt[0]; if (y + x < p->y + p->x)
   { p->x = x; p->y = y; ..`; the TL text had `c->pt[0]` written out. The exe's form takes the first test's loads
   (tl:0x43d0df) and the fourth test's x / y order (tl:0x43d1fe), i.e. the ids 302 / 303 / 359 of rounds 45 / 46
   and 70, which were residues of the written-out text: 10 -> 6. (The exe's y-first store order in the second
   test: 8, worse; the TL stores x first.)
4. **The two residues left** (`c1ids oracle --greedy`: 2b4 add(m, #27c) and 2ec add(m, #28c), both r0, any other
   residue fits; `need`: every constraint is met by a total shift of 3 (or -1) before rank 84, the stock loop's
   first entry). The generated mutants (344) have no fit; 32 hand edits of the anim arm (ed1.txt) give four
   neutral +1 edits, all parentheses: `w = (1.0f / ..)`, `((ScaleXVal * w) * x) + XCenter`, `(..x)`, `((ScaleY *
   y) * w) + CentreY`. Three of them (w, the x sum, the y sum): byte. A uniform id shift could not do it (scan of
   C2IDS_IDSHIFT from 0x265, step 1: best 10, at K = 1 mod 4 only; dead text moves by 32).

Fits (marked OURS-FIT in the source): the three outer parentheses (the image proves three more value-number entries
in front of the stock loop, not their spelling); round 9's two stay. v per loop body and the exe's `p = &c->pt[0]`
are plain source forms the image proves (the addresses in the source comment). Rules added to vc6-matching.md.

## Round 75 (2026-12-15): d3anim_GetMesh byte (dcp 70 -> 0); the c2ids proxy takes `0x`

Exe and server image=equal; TL byte 8478 -> 8479, drafts 15 -> 14; no listed item fell. d3anim_GetMesh
(tl:0x42fe50, unit d3_anim, room 208): dcp 70 -> 0, masked 8 -> 0, size 207 = the image's (room 208). Raw image:
.text 3958 -> 3888, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r75 (show.py: full listing against
the image; gen1..gen4.py the variant families; t10..t13.try the byte forms).

0. **Tool**: C2IDS_IDSHIFT / C2IDS_IDMAP (tools/c2dag/c2ids.c) take `0x` now; a bare number of two or more decimal
   digits is still read as hex (the notes' values keep their meaning) but warned about (stderr, a WARNING line in
   the .ids output that c2ids.py echoes), C2IDS_STRICTHEX=1 rejects it. Documented in c2ids.py's docstring.
1. **No old fit**: the draft held none (TL-only function, no exe copy). Round 15's goto form (stock `return
   s->mesh->dxMesh` after the active block, anim `goto done`) re-measured on today's base: 84, as recorded.
2. **Block layout** (c2tail `--il all`): ours had the stock block falling into the shared `return mesh` = the 0
   exits' target, so the 0 exits jumped to the stock's pops (tl:0x42ff18 in ours) and the stock's load could not
   be scheduled into them. The image's order is anim, shared return (a lone `jmp exit` the epilogue is copied
   over: the 0 exits land behind the anim's `mov eax, esi`, tl:0x42ff09), stock falling into the exit (its load
   between the pops, tl:0x42ff17): the stock arm assigns mesh and the anim arm reaches the return by fall-through,
   `if (s->active && s->mesh->animMesh) {..} else mesh = s->mesh->dxMesh;` (or a goto over the stock assignment).
   Masked 8 -> 6.
3. **The anim mesh in eax, then esi** (tl:0x42fecb): two webs of mesh were already right (0 + return in eax, the
   anim value in esi); the image's load is a third value, the test's CSE temporary, copied into mesh: the test
   reads `s->mesh->animMesh`, the arm `m = s->mesh; mesh = m->animMesh;`. 6 -> 0. Forms that load straight into
   esi: `(mesh = m->animMesh) != 0`, `am = ..; if (am)`, copies through a second local (propagated away), m read
   before the test or after the assignment (70), no m (199).

Fits: none. The spelling is ours (the `&&` chains; the nested ifs and the goto form with the same graph compile the
same); the image proves the graph and the test-then-read (addresses in the source comment). Rules added to
vc6-matching.md (the d3anim_GetMesh bullets of "Jumps into another arm, goto chains, shared tails").

## Round 74 (2026-12-15): d2_LoadBank byte (dcp 78 -> 0)

Exe and server image=equal; TL byte 8477 -> 8478, drafts 16 -> 15; no listed item fell. d2_LoadBank (tl:0x469ce0,
unit shp_d3d, room 2272): dcp 78 -> 0, masked 2 -> 0, size 2268 = the image's (room 2272). Raw image: .text 4036
-> 3958, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r74 (fmap3.py: frame map with stdcall calls
and branch targets tracked; fr.py: c2frame names per reference against the image's slots; sa2.py / merge3.py:
packer replay and merge search; kr.py / krs2.py: K&R sort replay; tid.py: the s + 0x30 temporary's id; fin.c the
result).

1. **Old fits**: none left in the function (round 47's sizes[32] is the image's frame, round 22's dead block went
   in round 34). The masked 2 were one store pair (tl:0x46a357 / 0x46a35f: the image stores the atlas cells
   counter's 0 before `first = k`).
2. **Frame map**: every scalar of ours mapped to one image slot only in the min / max part; k, i, m, per, cells and
   y each went to two image slots (one per arm), and the image's slots held flag + tile counter + atlas cells
   counter (A3), maxh + tile-arm shape counter + atlas counter (A4), the decoded shape + the atlas (A5). Per-arm
   declarations alone (v1..v3, v10) got the late slots right (per / cells / x / y / size of the two arms pair up
   as the image's) but not the early ones.
3. **Symbols by merge search** (notes/vc6-matching.md, round 74): over the finest split, the packer replay with
   every subset of same-image-slot merges has one exact solution: flag = inner counters (j), outer counters (i),
   tmp = atlas. Compiled (x4): the partition was the image's; 34 frame references left = the density order of
   three slots of equal density 3000 (j / i + maxh / atlas). The K&R replay over B: j one count higher is the
   only single change; `if (a) j = 1; else if (b) j = 1;` for the ratio's `||` gives it with no code (f4: frame
   mismatches 0, masked 3).
4. **The atlas counter's store order** (masked 2 -> 0 of them): `j = 0;` in front of `first = k;` (`for (j = 0; ..)`
   behind it stores it after, x4 / y1 / y2).
5. **Three SIB orders** (tl:0x46a1c6, 0x46a1d1, 0x46a23e, `[coords + iv]`): the temporary `s + 0x30` was 0x304
   (load key 0x0007, below the IV's 0x11f80) where round 47's text had 0x303 (0xc007). Over 70 variants (names,
   declarations, flag tests, dead mentions) it moved only with the min / max loop's counter: on i (the arms' outer
   counter, as round 34's text had it on the tile counter) it is 0x303. Byte (mm_i.c); x / size per arm or shared
   tested: size shared is byte too (kept, as before), x shared breaks the frame.

Fits (marked in the source): `j = 0;` in front of `first = k;` (the image proves the store order, the spelling is
ours). Everything else is a plain variable choice the image's slots prove (the comment lists the addresses).

## Round 73 (2026-12-15): d3sm_ShadowCB byte (dcp 99 -> 0)

Exe and server image=equal; TL byte 8476 -> 8477, drafts 17 -> 16; no listed item fell. d3sm_ShadowCB
(tl:0x44fa90, unit d3_sm, room 2048): dcp 99 -> 0, masked 31 -> 0 (c2prio's count 3 at the end: the three
`d3_TriEdge` displacements, a relocation artifact of the tool, equal in dcp), size 2040 = the image's (room 2048).
Raw image: .text 4135 -> 4036, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r73 (lst.py / lsti.py:
aligned listings with a probe or an id shift; shift.py: C2IDS_IDSHIFT base scans; gen1..gen6.py the variant
families; fin.c the result).

1. **Old fits**: none in the function (round 32's block local m and round 42's parenthesized operands are the
   image's code); round 32's "s->mesh written out in the loops" re-measured on today's base: still worse (64 /
   322: the load is not hoisted, it is reloaded per use).
2. **The arm heads** (the probe `C2HACK=_solid:20` left 27): ours reloaded s into ecx at the solid arm's head, the
   image into edx (tl:0x44fec5), and the probe compile even head-merged both arms' `mov ecx, [s]; mov esi,
   [ecx + 0x318]` above the je. The reload is a scratch pick: ecx is busy in the image because k = 0 is defined
   before m = s->mesh. `k = 0; m = s->mesh; for (; k < 3; k++)` in the solid arm: edx.
3. **solid's register (rounds 42-47, 70)**: in the else arm the image clears ecx before h->size - 1 (tl:0x45011f).
   `k = 0; lim = (float)(h->size - 1); m = s->mesh; for (; ..)`: k's ecx is defined while h->size's CSE piece
   (k#4a9#2) is live, the piece takes edx and solid cl, without any probe (31 -> 15). The ~1600 priority forms of
   rounds 42-47 could not reach it: the lever is the rival's interference, not solid's priority.
4. **The second clamp loop's xor ecx** (tl:0x450037): `min((float)(h->size - 1), uv[k][..])` inline (the conversion
   hoisted behind k = 0; no lim there; natural, no fit) 15 -> 12.
5. **The fsubp** (tl:0x44ff9d): c2sched hack h38:21 (+80000..90000 on the first fsub's node) is the image; the
   spelling `- 2 * lo` / `- 2 * hi` (same fadd st, st) gives it: 12 -> 7.
6. **The five SIB orders** (tl:0x44feef [edx + ebx]; tl:0x4500fb, 0x450140, 0x45019b, 0x4501f6 [ebx + edx]): the
   three k loops' IVs (ids 0x701 / 0x756 / 0x7d5, base 0x3e0) against the indices loads' key. The id oracle on the
   step-3 base (killed by the session's memory reaper after 3 candidates, not re-run) and a base scan agree: only
   a base shift of 170 .. 254 gives all three (K = 192 / 224: 7 -> 3, the artifact). A dead `if (0)` sum of 230
   terms at the function's end raises the base 0x3e0 -> 0x4a0: byte.

Fits (OURS-FIT, marked in the source with the image's addresses): the explicit `k = 0;` in front of the solid
arm's m and the else arm's lim / m (the image proves the definition order, not the spelling; `for (k = 0, m =
s->mesh; ..)` compiles the same); the dead `if (0)` sum (the image proves the SIB orders, i.e. ~200 more C1 tuples
without value-number entries, not what they were). Rules added to vc6-matching.md (after round 72's).

## Round 72 (2026-12-15): d3s_ShadowTriangle byte (dcp 126 -> 0)

Exe and server image=equal; TL byte 8475 -> 8476, drafts 18 -> 17; no listed item fell. d3s_ShadowTriangle
(tl:0x44b840, unit d3s, room 896): dcp 126 -> 0, masked 24 -> 0 (`c2prio` diff 23 -> 2: its two remaining "hunks",
tl:0x44b9a0 / 0x44b9c6, are `cmp [reg*4 + d3s_EdgeYTbl], ebp` with a relocation, a key-masking artifact of the
tool, equal in dcp), size 889 at the original's 889 (room 896). Raw image: .text 4261 -> 4135, .rdata 34, .data 0,
.data1 0, .rsrc 0, headers 0. Scratch r72 (show.py: a probe's code against the image, masked; gen*.py the variant
families; fit1.c the result).

1. **Old fit dropped first**: round 18's `d3s_RightEdge(e, b)` before `y += n` (climb, 154 -> 126) put back to the
   exe's order: 23 masked on today's base (round 33's 154 was another base), the y hoist then right.
2. **The second count** (tl:0x44bb4e, image ebx, ours eax): `scan`: only `C2HACKQ=16:-500` (i#3 below e) helps
   (23 -> 9); window: i#3 126 must fall below e 105 / b 106; no lever in the count's own blocks, 12 spellings of
   the tail statements (`left`, the tests, n, Dst / SpanRow order, the count's sign) and 5 of the arms (calls in
   both arms, a ternary, i reused as n / e) all 23 or worse.
3. **The corner arms** (tl:0x44b9a7..0x44b9e6; no single queue move fixes them, `scan --probe` on top of the
   count probe: nothing): read with `c2trace --split '^t$'` for both targets. The exe's (byte) first split of t
   grows its piece from the loops (only ebx free there) through the test block and both first arms and is cut in
   the third arm at `b = l` (b holds ebx in the exe): t stays in one register over arms 1 and 2 and is reloaded
   in arm 3, which is the TL image too. In the TL e holds ebx (b esi, round 33's callee knowledge) and is DEFINED
   in the test block, so the piece ends there, arms 1 and 2+3 are seeded as their own pieces, t is reloaded in
   every arm and the two `d = t` stores merge in front of the second test. The image needs the cut in arm 3, i.e.
   e's ebx defined there in front of t's uses and not in the test block: `if (d3s_EdgeYTbl[d3_TriEdge[t][0]] ==
   minY)` with `d = d3_TriEdge[t][0]; e = d3_TriEdge[d][0];` in arm 1 and `e = d3_TriEdge[t][0];` in arms 2
   (after its t uses) and 3 (first): corner = image (27 orders of the three arms: two codes, e first in arm 2
   is the worse). Then two priority races remained (56): the rounded top row (temp, 97) above minY (96), and the
   count (126) above e (110) / b (116).
4. **The races**: the left n as `- y` takes one use off the top-row temp (97 -> 88, below minY: y in minY's ebp
   again; scan on that state: only the count left, diff 16 -> 2 with its probe), and `y += n;` once in front of
   the left test instead of at the head of both arms (the same instruction, hoisted) takes y and n out of the arm
   blocks: count 90 < e 96 < b 102, the count shares e's ebx: byte.

Left: nothing in this function. The three spellings are marked OURS-FIT in the source (the image proves the code:
the reload in arm 3 tl:0x44b9de, the hoisted add tl:0x44bb41, the count in ebx tl:0x44bb4e, y in ebp tl:0x44bab2).
Rule added to vc6-matching.md (the first split's cut, after round 70's register choice).

## Round 71 (2026-12-15): init_SetDetailLevel byte (dcp 154 -> 0)

Exe and server image=equal; TL byte 8474 -> 8475, drafts 19 -> 18; no listed item fell. init_SetDetailLevel
(tl:0x501850, unit f3init, room 240): dcp 154 -> 0, masked 14 -> 0, size 240 at its room (no change). Raw image:
.text 4415 -> 4261, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r71 (v1.c: the two goto variants;
sec.py: raw bytes differing per section).

1. **No old fit**: the TL copy (first in src/f3init.c under `#ifdef DCP_TARGET_tl`) held no scaffolding; the exe's
   copy (byte, s73's `||`-to-`set` form with a char set) differs only by the floor cache (a, size, d3fl_SetDetail).
2. **The flow graph**: the exe image lays out the set-2 arm in chain order (tl's twin at 0x513591 + 0x91); the TL
   image puts it right behind the map test (`je` from the size test, `jl` over it from the map test, tl:0x50188b)
   and the chain's `set == 2` test reads `jne join; jmp arm` (tl:0x5018e0). By the block-order rule (round 66) the
   arm is first reached from the map test's fall-through, and the chain's arm is a second copy merged by the tail
   merger after layout. `if (size == 0x40) { L: arm } else { if (ai_MapSz >= 0x780) goto L; set = opt; chain
   with its own set-2 arm }`: byte at the first try. The same with `goto L` in the chain: 154 (the old layout).
   Round 44's "goto into the set-2 arm" and "two copies" were each tried alone; the image needs both.

Left: nothing in this function. Rule added to vc6-matching.md (after round 66's `if (A || B)` rule).

## Round 70 (2026-12-15): sv_ButtonRow, sv_TabButtonRow and d2_PlanTiles byte; the register choice read and made a tool

- **Results** (TL 8471 -> 8474 byte items, 22 -> 19 drafts; exe and server image=equal):
  - sv_ButtonRow (tl:0x51c350): dcp 296 -> 0, masked 29 -> 0, size 332 -> 328. sv_TabButtonRow (tl:0x51c4a0):
    dcp 244 -> 0, size 319. One text for both targets now (every `#ifdef DCP_TARGET_tl` and round 35's OURS-SIZE
    centring gone): `win = &d2_WinsTbl[f]` first, and the slider's x from the index,
    `d2_WinCreateSlider(x + i * step - wmax / 2, ..)` in a plain `for (i = 0; i < n; i++)`.
  - d2_PlanTiles (tl:0x469560): dcp 14 -> 0. `#pragma optimize("a", on)` around the function, OURS-FIT: the
    image proves that the memcpy's store does not kill n (tl:0x4696da / 0x4696e3), not the pragma.
  - d3fl_BuildLayers: unchanged (dcp 1643, masked 39, size 5424 against 5419), a simpler full probe found.
  - Raw image: .text 4969 -> 4415, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0.
- **The cause of sv_ButtonRow** (the model is in notes/vc6-matching.md, "The register choice: what a probe's
  target depends on"): the choice function scores a register by the waiting neighbours that have it ALONE
  (100 x savings). Round 69's probe (wmax#2 without edi) is "the labels pointer (edi) is defined while wmax is
  live", and in a loop preheader that order is the strength reducer's creation order: `x - wmax / 2` of a header-
  stepped x is a round-1 temporary (before the labels pointer), of an index-computed x a later round's (after).
  Round 11 had excluded the index form on another base (`wmax = 0` first): an exclusion holds for its base only.
- **The tool**: `python tools/c2dag/c2prio.py why FUNC --target tl --probe P [--mutate]` (the choice a probe turns,
  its inputs, the inputs that turn it with their source constructs, and the form edits ivindex / ivstep /
  ternself / tailarms / namesum compiled and ranked). Validated on rounds 62, 64, 67 and 70: the solving form
  comes first each time (the list is in the vc6-matching section). Scratch r70 (ev.py, pr.py, pd.py, sub.py,
  fm.py: variants / probes / instruction diffs of one function; prag.py: the optimize pragma on every draft).
- **Next step per remaining register-class draft**:
  - d3fl_BuildLayers (39): the full probe is now `C2AVAILQ=137:3,139:3;C2SAVQ=297:-1000` (0 / 5419): the row
    stride `map->n + 1` of BOTH passes (lines 723-724 unique, 815-816 blend) without edx, and the blend's v10#3
    unprofitable. Alone: 137:3 -> 26, 139:3 -> 30, both -> 17, 297 alone -> 24. By the model "n + 1 loses edx" is
    a holder of edx defined while n + 1 is live: in the image the blend block reads `mov ecx, [esi + 4]; inc ecx;
    mov edx, ecx; imul edx, ebx; add edx, edi; mov [v00], edx; lea edx, [ebx + 1]; imul edx, ecx`: n + 1 (ecx) is
    live across v00's product in edx, i.e. v00's product is a DEFINITION into another register while n + 1 lives.
    No pass-1 holder of edx is defined near lines 723 / 815 in our text, so the
    missing fact is in the form of the two sums. Untested hypotheses, in order: (a) `m = map->n + 1` as a named
    value read twice a pass with v00 stored to its slot before v10 is computed (the image stores v00, then
    reloads it for the compare); (b) v10's value built in a temporary and copied (`t = (y + 1) * m + x; v10 =
    t`: 3 references, 192 - 256 < 0, which is the SAVQ item); (c) the vertex map compare reading v00 from memory
    (`vmap[v00]` behind a store that kills it). Run `why d3fl_BuildLayers --probe 'C2AVAILQ=137:3'` and
    `--probe 'C2AVAILQ=139:3'` first: the AVAIL rows name the edx holders nearest to lines 723 / 815; then
    `--mutate --lines 715-730` and `805-820`. namesum does not fire (the sum is `map->n + 1`, a load): write the
    variants by hand (`c2prio.py try`).
  - d3sm_ShadowCB (`C2HACK=_solid:20`, 31 -> 27): `why` gives the choice: k#4a9#2 (pass 2, lines 251 / 294, the
    only rival, avail {ecx edx}) takes ecx by the tie order where solid#1 waits with {ecx edx}; the image needs
    solid popped first (priority 0 -> 3) or k#4a9#2 preferring edx / solid#1 without edx (+1200 on ecx: an edx
    holder defined while solid is live; k#6e2#1 of lines 253-258 is the nearest). Next: `why .. --mutate --lines 236-260`, then `scan --probe
    'C2HACK=_solid:20'` for the second decision (27 remain).
  - d3s_ShadowTriangle (24): no probe on record that closes it; `scan` first, then `why` on the best item.
    The optimize pragma changes nothing in it (no aliasing question), nor in d3_CornerCB (17) and d3_GetBoxVerts
    (8): for these three run `scan`.
  - d3s_TerrainShadowMesh (1: `test byte ptr [ebx + eax]` against ours `[eax + ebx]`, tl:0x44d5f5): a SIB order
    is the second sort's key, not the allocator ("A value that sorts first in every sum is an induction
    variable", round 65): row must sort before i, i.e. row + i with row the strength-reduced or later-numbered
    term. The declaration order of row / i does not move it (3 forms, round 70). Next (untested): forms that
    change which of the two is numbered later (the index sums `k * m + i` in front of the test in the IL, row
    read through a stepped pointer), checked with `c1ids --vn` on the two ids before compiling for bytes.
  - the rest of `dcp list tl --state draft` (masked instruction counts of the round's base): d2_DrawWindowText 50,
    init_SetDetailLevel 14, d3anim_GetMesh 8, d2_OpenForm 7, d3anim_CalculateAnimNormals 6, ai_ShowBldCarts 6,
    d3fl_Prepare 4, d2_ReadBmpPixels 3, cm_RunCouncilSession 3, d2_LoadBank 2, d3sky_DrawLayer 2,
    d3iot_ExpandVerts 0 and d3sm_Build 0 (masked 0: frame slots or encodings only, c2frame's class). None is
    moved by a form edit of `why --mutate` alone (fm.py over all 19: no ternself / tailarms / ivindex / namesum
    lowers a diff) nor by the optimize pragma ("a" / "w": all far worse). For each: `scan`, then `why` on the
    best item; where `why` says "the first difference is the pop ORDER" and no register differs, it is `race`'s
    case (a priority window), not a choice.

## Round 69 (2026-12-15): sv_ButtonRow / sv_TabButtonRow: the outside of the function ruled out (not byte)

- Unchanged (no source change): sv_ButtonRow dcp 296, frame-masked 29, size 336 at room (raw 332, image 328);
  sv_TabButtonRow dcp 244 (round 35's OURS-SIZE kept), size 320 at room. Raw image: .text 4969, .rdata 34, .data
  0, .data1 0, .rsrc 0, headers 0 (as round 67). Scratch r69 (pp.py: both targets' `cl /E`; dsweep.py: N
  declarations inserted anywhere in the unit's text in front of the function; shift.py: C2IDS_IDSHIFT scans;
  flags.py: the compile with other cl flags; qscan.py: C2SAVQ / C2AVAILQ on every queue insert; aw.py: per
  variant the QUEUE / assignment lines with avail and prefs; p1..p17 / sw1..sw3 / rnd: the variant files).
- **The exe / TL difference of the unit, as compiled**: the preprocessed text of sv.c for both targets is the
  same function text; what differs for it is D2WIN (int x, y, w, h, margins, nobjs: w at 0xc, font at 0x28c,
  stride 0x3cc against short fields at 8 / 0x27c and 0x3c4), D2OBJ (font an int at 0x84, stride 0x2f4), and
  d2_SetObjWidth's width (int / short). The flags differ by /MT only. Every one of those is what the image
  shows (dword loads at +0xc / +0x28c, a dword store at +0x84, the 3 x 9 x 9 x 4 lea chain).
- **Measured against the decision (each = control, diff 29 / 332, unless said)**:
  - prototypes redeclared in front of the function (VC6 C accepts them): d2_SetObjWidth with short w (the exe's),
    d2_TextWidth with short / char font (30), d2_WinCreateSlider with short x / y / win / all (x: 67, win / y:
    control), K&R declarations of all three;
  - the declaration set: 0..63 declarations at the unit's top (every ordinal of the unit, d2_WinsTbl's included);
  - ids: C2IDS_IDSHIFT from 0x100 by -512..512 (step 16) and from 0 by -64..64: control everywhere;
  - flags: /G3../G5, /GB, /Op, /Oa, /Ow, /Ob0, /Ob2, /Gs, /Gf, /GF, /Zi, /Z7, /Ox, the /O2 set spelled out,
    without /MT: control; /G6, /Oi-, /Oy-, /O1: other code;
  - callee summaries: no callee is in the unit; `static __inline` wrappers for each callee (and the font store,
    and an inline window getter) in front of the function: control (the TextWidth wrapper 37);
  - the struct shapes taken back to the exe's one at a time (a cast view with short w / short font, a short font
    store, short SetObjWidth): control; only the exe's stride 0x3c4 moves the decision (f gets two more uses in
    the entry block: f#2 savings 2, row#1 takes edx), with the exe's multiply (34). That is why the exe's text is
    byte in the exe: the TL's stride took those two references of f away, and nothing else in the unit puts them
    back.
  - parameter types of the definition (unsigned / long f, y, out, `int out[]`): control; short y 29 at 333.
- **The decision is unique**: C2SAVQ (+1 / +3 / +10 / +30) and C2AVAILQ (each register) on every one of the 45
  queue inserts: only q31 avail -edi and q32 savings give masked 0 (q34 / q35 savings: 15 / 16 at other sizes).
- **In-function forms added to round 68's** (all control or other code): declaration initializers (`D2WIN *win =
  &d2_WinsTbl[f]; int wmax = 0, ..`, five layouts: control; they would explain the win-first order but move
  nothing), a separate label-loop counter (j / id), `f ? f : f` / `wmax ? wmax : wmax` at every statement and at
  every use site (folded; in wmax / 2 it breaks the reduction: 101), `if (0) v = 0;` and `if (0) g(&v);` before
  every statement for 13 names (729 variants: control), a dummy global store of each value at every statement
  (best: the store at the then-arm's end gives the zero through ecx, 11, but keeps row in ecx), `win->id` for f
  in the slider call (19: the button loop becomes the image's but for the push's source, the race stays),
  `out[i]` read back, a user pointer for the labels (48 forms: 57, see below), explicit guards with for /
  do-while, `do { } while (0)` / `for (;;) { break; }` around the centring, hand-written string copies, and 1500
  random 3..5-edit combinations of a 30-edit catalogue (round 68's 22 + 8): best 27 (the swapcalls hunk only).
  A third sweep of no-code statements (`v += 0`, `v = v * 1`, `-(-v)`, `~~v`, `v | v`, `v & v`, `if (v) ;`,
  `if (v != v) v = 0;`, .. for f, n, wmax, row, step, x, w at 23 positions, 1932 variants): 1849 control, the 84
  at the position in front of `step = x` (the else arm's body moves out of the arm: 55) other code; none folds
  into a reference the allocator counts.
- **Why a user pointer for the labels cannot be the answer (the avail form)**: with `p` stepped in the for header
  wmax#2 does lose edi (avail {ecx}) and row takes edx, but p's init stands where the statement stands, in front
  of the rotated guard: it also takes edi from n (the guard's operand; the image keeps n in edi there), and the
  reduced x lands in edi, p in ebx. Only a pointer initialised after the guard and before `wmax / 2` would do,
  and no loop form puts a user statement there (an explicit guard keeps the for's own test, a guarded do-while
  changes pass 1). An SR temporary's init stands behind the hoisted `wmax / 2` (round 68), so the labels IV of
  the plain text never interferes with wmax#2.
- Left: as round 68. The cause is inside the function's text after all (the compile environment, the headers'
  shapes, the declaration set, the ids and the flags give the same decision) and is not any of ~2000 forms more.
  sv_TabButtonRow keeps its OURS-SIZE form (the two-arm form is 16 bytes over its room without the cause).

## Round 68 (2026-12-15): sv_ButtonRow / sv_TabButtonRow reduced to ONE allocator decision (not byte)

- Unchanged: sv_ButtonRow dcp 296, masked 29, size 336 at room; sv_TabButtonRow dcp 244 (OURS-SIZE kept), size 320
  at room. Committed: sv_ButtonRow's TL entry order `win = &d2_WinsTbl[f]; wmax = 0;` (no byte change on its own).
- The entry order is proven by the image (tl:0x51c371: the win lea's ecx, then `xor ecx, ecx; mov [wmax], ecx`):
  with any of the probes below, `wmax = 0` first leaves 12 instructions (the zero scheduled ahead of the lea, a
  rover step in the label loop: `mov eax,[win]; mov ecx,[eax+0x28c]` against the image's edx / eax); win first: 0.
- The remaining decision, all three probes giving masked 0 and the image's raw size (328 / 319) for BOTH functions
  (TabButtonRow with the exe's two-arm centring + win first; queue numbers equal in both):
  `C2HACKQ=31:500` (wmax#2, pass 3, prio 29, window 57.. above row#1's 56), `C2SAVQ=32:2` (f#2, pass 3, avail
  {ecx} only, savings 0 -> 1+: row#1's choice then scores ecx 100 x sav and takes edx; f#2 pops after wmax#2 at
  the equal 29 by tie 0f < 2a), `C2AVAILQ=31:8` (edi taken from wmax#2: it then has ecx alone, same effect).
  `scan` on the win-first text finds only q31 (it moves priorities and makes pieces unprofitable; it does not
  raise savings or remove registers: those two were found by reading row#1's ASSIGN scores in `--raw`).
- Where the three values come from: wmax#2 = entry def (+14, P7) + after-loop compare (+10) + step (+10) +
  preheader wmax / 2 (+8) - 13 for four live-through blocks; f#2 savings 0 = its uses (2 entry, 4 loop push)
  minus a reload at the label loop edge (-2) and one in a w2 block (-4); wmax#2's edi: only k#151 (the button
  loop's labels IV, edi, pass 1) could take it, but the IL preheader is `eax = wmax; ..; x -= s3; k#14f = x;
  k#151 = &labels` (IV inits in creation order, k#14f first), so wmax dies before k#151 is born.
- Ruled out (r68 scratch, each watched with `c2prio try --watch`): ~300 forms, none moves any of the three:
  `?:` zero tests on f / wmax (fold), `(wmax + 8) / 2` in the arms (CSE'd into step), step / row / half / max
  locals and copy chains (`step = wmax; step += 8`, `m` for the label max, row as x / i / id), every declaration
  order of i / x, local types (short / long / unsigned), win-less forms, the label max as ternary / `<`, the
  centring as ternary / one difference / goto / braced / `x +=`, step defined before the test or after va_end
  (row 56 -> 48 but other code), the button loop through a named pointer, the slider's argument orders, while /
  do / guard forms of the label loop, va_end placement, and all pairs of 22 such edits (pairs.txt: best 27, the
  swapcalls hunk only). Next: find what adds a reload-free savings term to f#2 (a use of f in the after-loop
  blocks without code) or what makes SR create the labels IV before x's (k#151 before k#14f); the TL author's
  change may be outside this text (a callee or prototype that changes f's / wmax's pieces).
- Tooling: `c2prio scan` hung for 40 minutes on one probe compile (CL.EXE spinning at 1200 s CPU); killing the CL
  let the scan finish. C2AVAILQ register numbers are 1-based (eax 1, ecx 2, edx 3, ebx 4, esp 5, ebp 6, esi 7,
  edi 8).

## Round 67 (2026-12-15): d3s_MeshFromMap byte (dcp 363 -> 0); d3s_TerrainShadowMesh 53 -> 1

Exe and server image=equal; TL byte 8470 -> 8471, drafts 23 -> 22; no listed item fell. d3s_MeshFromMap
(tl:0x44d700, room 912): dcp 363 -> 0, frame-masked instruction diff (c2prio) 31 -> 0, size 912 at its room. Its
sibling d3s_TerrainShadowMesh (tl:0x44d3d0, room 816): dcp 53 -> 1, masked 24 -> 1, size 816. Raw image: .text
5384 -> 4969, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r67 (gen.py / ev.py / pd.py as round 66;
the RMW split pass's rover traced by the new tools/c2dag/c2rmw.py, see vc6-matching.md).

1. **No old fit to remove**: round 18's `v = 0` first stays (not tested against the image again; the function is
   byte with it). c2prio `scan`: no single queue insert moves the code (95 inserts): not the allocator.
2. **The prologue's registers are the RMW split's, the split's rover follows the scratch picks**: rect[0] /
   rect[2] (image edx / ecx, ours ecx / ebp, tl:0x44d710) are the loads of `sub ebx, [esi]` / `sub edi, [esi + 8]`
   split by FUN_1070d607, which walks the block backward and steps its rover at every push / shl / cmp of the
   two Lock calls. With the image's scratch registers in those calls (vtables edx, &v eax, nx + 1 ecx, sizes ecx)
   the simulated walk gives edx / ecx. So the whole head is one cause: the scratch picks of the first Lock call.
3. **The scratch picks**: two probe picks before the Lock (rover at edx) gave every head register but the
   vertex count's (eax, image ecx); the image fits only if nx + 1 is no rover pick but an allocated value in ecx
   (vtable then in conflict with eax and ecx -> edx). `(nx + 1) ? (nx + 1) : (nx + 1)` proved it (31 -> 5). The
   first triangle's `inc edx` (tl:0x44d94a) is the same rover one step on: a probe pick before idx[0] gave it.
4. **The source**: `m = nx + 1;` after nz, used in the Lock and in all idx lines (the exe's d3s_MeshFromMap has
   `m = nx + 1`): byte. m only in the loops is byte too; m only in the Lock is 363 (propagated away); m defined
   after lim (behind the Lock) 869.
5. **The sibling**: d3s_TerrainShadowMesh had the same head (image rect[0] / rect[2] edx / ecx, vtable edx, nx + 1
   ecx): `m = nx + 1;` there gives 53 -> 1. Left: the diagonal test `test byte ptr [ebx + eax], 0x80`
   (tl:0x44d5f5, row in ebx, i in eax), ours `[eax + ebx]`; row[i], i[row], *(row + i), *(i + row), `!= 0`,
   `>> 7`, `& 128` all give ours (`(char)row[i] < 0` worse). Not worked further (one function per round).

Left: nothing in d3s_MeshFromMap.

## Round 66 (2026-12-15): d8_EnumAdapters byte (dcp 388 -> 0)

Exe and server image=equal; TL byte 8469 -> 8470, drafts 24 -> 23; no listed item fell. d8_EnumAdapters
(tl:0x4180c0, room 1360): dcp 388 -> 0, frame-masked instruction diff (c2prio) 38 -> 0, size 1360 at its room
(code 1359). Raw image: .text 5772 -> 5384, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r66
(gen.py: the function and its D16 block; ev.py: masked diff / size per variant; v1.py / v2.py the variants).

1. **No old fit to remove**: the source held no OURS-SIZE scaffolding; all 38 masked differences were the D16
   block (tl:0x418457..0x4184b9): keep (tl:0x418481) before remove (tl:0x41849a), and the remove block's
   registers (edx for nModes) that follow from its position.
2. **The flow graph, not ids**: by the block-order rule (vc6-matching.md, the reverse postorder that follows the
   jump edge first) the image needs the format test's jump edge to the match test and the match test's jump edge
   to the remove block, keep reached by fall-through. `CheckDeviceFormat(D16) >= 0) { d16: keep } else { if
   (CheckDepthStencilMatch(D16) < 0) goto d16; remove }` gives masked 0 (also as a nested else, same code). Two
   keep copies (`else if (..) keep; else if (..) keep; else remove`) 22 at 1375; nested with keep last 36 at 1372.
   The goto is ours (OURS-FIT in the comment), the graph the image's. Round 44's forms were all the `||` graph.

Left: nothing in this function.

## Round 65 (2026-12-15): d2_RedrawView byte (dcp 500 -> 0)

Exe and server image=equal; TL byte 8468 -> 8469, drafts 25 -> 24; no listed item fell. d2_RedrawView (tl:0x464990,
room 1440): dcp 500 -> 0, frame-masked instruction diff (c2prio) 67 -> 0 (the round-35 fit's frame 4 bytes larger),
size 1440 at its room. Raw image: .text 6272 -> 5772, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r65
(ev.py: variants by masked diff, `--probe`; pd.py / pd2.py: side by side, pd2 with `--shift` for C2IDS_IDSHIFT;
vnid.py: per variant the VN id of the o->x address; shift.py / shiftlo.py: id shift scans; apply.py: a variant into
the tree; v1..v16.py the variants). In order:

1. **Old fit out**: without round 35's `if (0) d2_GetObjPicSize(0, &cmode, 0)` the frame is the image's (0x2c),
   masked 74, size 1408. `C2HACK=_cmode:-1500` (the name probe works; the notes' "no effect" was the old text) gives
   62 at 1433: the mode in memory, but the text address temporary keeps ebp and v edi.
2. **The term orders**: every sum with yoff had yoff first in the image (yoff + wy, yoff - viewY + sy, yoff - viewY +
   captionY), tw first in tw - viewX + o->x + 6; 90 spellings / parens / splits / ternaries were canonical. Mention
   blocks that number yoff after wy and sy fixed the first two (58): yoff needed a key above every symbol.
3. **yoff is an induction variable**: `for (k = 0; k < 2; k++) { yoff = -0x100 * k; surf = (&v->viewSurf)[k]; ..
   (&v->viewTex)[k] .. }`: 74 -> 43 without any probe (mode in memory, v in ebp, the text address cut and recomputed,
   the latch's store order): only the caption's ex sum left.
4. **ex**: the load o->x keys by its address temporary's id & 3 (0x203); `C2IDS_IDSHIFT=100:100000:1` gives 32 = all
   real code (the rest relocation / jump-table artefacts of the masked compare), only id 0x203 matters (LO 0x200..
   0x203, HI 0x204). The VN count in front of it: do-while -1, the tp pointer -2, together 0x200: byte. Committed
   with the tp / do-while marked OURS-FIT (the image proves the IV and the id; the counted for loop with the indexed
   fields is the image but for that one sum). One `mode` again (the exe's; cmode no longer needed).

Left: nothing in this function.

## Round 64 (2026-12-15): d8_CreateDevice byte (dcp 517 -> 0)

Exe and server image=equal; TL byte 8467 -> 8468, drafts 26 -> 25. d8_CreateDevice: dcp 517 -> 0, frame-masked
instruction diff (c2prio) 130 -> 0, size 1040 at its room 1040 (code 1031 = 0x407). Raw image: .text 6789 ->
6272, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r64 (pd.py: a probe-aware side-by-side diff
against the image; climb.py: coordinate descent on C2HACK names by the masked diff; perm.py: move-one-statement
climb over the d8_PresParams store order; gen1.py / gen2.py: the ad-pointer and store-order variants).

1. **The address is the compiler's CSE, not a pointer local**: the scan's first single decision (`C2HACKQ=39:
   -1500`, the modes walker k#241 below temp#18e, the address &d8_Adapters[adapter]) already gives the image's
   `lea edi, [edx + ecx*8]; mov ecx, [edx + ecx*8 + 0x500]` in the pick arm (tl:0x41878d) from the plain
   source: the lea forwarded into the load is the allocator's choice of a register other than the lea's
   operands. A `D8ADAPTER *ad` (16 forms: assigned in the pick test and the search arm, the loop test / body /
   copy / caps through it or not) gets the temporary's priority (74) and decision; 108..133.
2. **The decisions the image needs** (climb on names, then `scan --probe` twice): `C2HACK=_sel:-100,k#241:100,
   k#10:-100;C2SAVQ=47:-1006,21:-1002` gives 36: sel below temp#18e (window 2..73 against 110), the walker
   above the adapter (>= 89 against 81), sel's second piece in memory, then the PresParams region. sel's
   priority is mostly the copy block (`modes[sel]`, 3 references at P 13: +78).
3. **The lever: the copy in both arms** (`mode = d8_Adapters[adapter].modes[sel];` at the end of the pick arm
   and of the search arm, no copy after them): 130 -> 50, everything up to tl:0x41882f the image's. The image's
   single copy at tl:0x418824 is the two arms' tails cross-jumped; the search arm's `mov eax, [ebp - 0xc]`
   (tl:0x418821) is its own tail's load of sel, the pick arm jumps past it with sel still in eax (the earlier
   reading "sel in memory, one variable split" was wrong: sel is two separate ranges).
4. **The store order re-searched** under the new allocation (perm.py, from the image's own store order): only
   BackBufferCount moved to the front gives masked 0 (from the round-42 order 16 at best, from the struct order
   another 0-order). dcp 8: the last attempt's `return 0` jumped to the pick arm's early return (tl:0x4189d7 /
   0x418a02 `je +0x3f3` in the image, the final `return d8_Device != NULL`).
5. **Old fits removed**: the eight `goto ok` + `return 0` (round 42's fit for the jumps to the copy) replaced by
   the plain nested form (`if (!d8_Device && triple)` retries, `if (!d8_Device) { BackBufferCount = triple + 1;
   .. }` for the next level, `if (d8_Device) { copy }`): byte, like the goto form without its `return 0`. sel is
   `int` (pick returns int; `sel < 0 || sel >= (int)nModes`, the old `(int)` casts on sel gone; `int i` too is
   byte, `int i` with a bare `sel >= nModes` is 1 byte off).

## Round 63 (2026-12-15): d3fl_BuildLayers only; the `v ? v : v` lever does not reach it; a choice probe

Exe and server image=equal; TL unchanged (no source change): BuildLayers dcp 1643, c1ids 39 real differing
instructions (43 with the four `and ecx, 0x1000000` artefacts), size 5424 (room 5424, image 5419). Raw image:
.text 6789, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (as round 62). Scratch r63 (gen.py: the function
body and a substitution helper; v1..v9.py: the variant files, each run by `c2prio.py try --watch`; il.py: IL dump;
side.py: hunks side by side through r62's pr.py; seq0.txt / raw0.txt: the allocator's sequence and raw trace).

1. **`v ? v : v` on the (n + 1) temporary**: as the multiply's operand, in v00's, v10's or both statements, in
   the unique pass, the blend pass or both (9 variants), on a named copy w (`y * (w ? w : w)`, `(w ? w : w) *
   y`, `w != 0 ? ..`, 12 variants), as a statement (`w = w ? w : w` before and after the uses), as the
   definition (`w = map->n + 1 ? map->n + 1 : map->n + 1`), with `!w`, `w + 0`, `w * 1`, `w - 0`, `w << 0`,
   a cast in the arm (16 variants): the temporary keeps 3 references, the code is unchanged (diff 39, 5424).
   `w = w ? w : -w` survives as code (5428). Whole-expression arms (`v00 = w ? y * w + x : y * w + x`, v10 the
   same) stay blocks: 4 references but prio 1024 / 1408 (the arm blocks), 5433. On v00, v10, x and map (a
   statement `v = v ? v : v` after the pair): nothing. Why round 62 worked: its x was a parameter in its home
   slot; the ternary made it a candidate through a reload and a home store (r62/il_fit.txt), both merged away.
   A value that is already a register candidate gets no reference from it (vc6-matching.md).
2. **The block's IL is invariant** (40 forms: named w with `w++`, `w = 1; w += map->n`, `++w` inside,
   assignment / comma inside, v10 holding n + 1 with `v10 *= y + 1` / `v10 = v10 * (y + 1) + x`, a named yy =
   y + 1, operand orders, `static __inline` index helpers on n, n + 1, map): n + 1 is always `w = n + 1`,
   `v00 = w; v00 *= y; v00 += x`, `v10 = y + 1; v10 *= w; v10 += x`, 3 references. The only exception is v00
   holding n + 1 (`v00 = map->n + 1; v10 = v00; v00 *= y; ..`): 7 references, ecx, but v00 is then the web
   that is multiplied in place (diff 37), the image's v00 is the copy (`mov edx, ecx; imul edx, ebx`).
3. **Lowering n instead** (temp#929#13, 4096: n + 1 must be served before the def pieces exist): `C2HACKQ=107:
   -1000..-4000` all 223 (vmap#8 takes eax first). n stays where it is.
4. **A second full probe, by choice** (new): `C2AVAILQ=381:2,382:2,431:2;C2SAVQ=297:-1000` gives diff 0 at
   5419. q381 / q382 are the unique pass's def pieces temp#2d1 / temp#783 (pass 10, 2560, avail {ecx, edx},
   scores all 0 -> ecx by the tie), q431 the blend pass's temp#40c (pass 14, 3200); with ecx taken from them
   n + 1 is served last and still gets ecx. The unique pass alone: `C2AVAILQ=381:2,382:2` 39 -> 26 (as `#a7`).
   So the unique pass needs either n + 1 at 2560 (5 references at P 8, or P 14 at 3 references) or a
   preference that pushes the def pieces off ecx: a waiting interfering candidate preferring ecx (n + 1 has
   `prefs[ eax:1 ]`, the lea base n), or the def piece preferring edx. Preferences come from copies with a
   physical / assigned register and a lea's base only; none of those is in the block.
5. **Proof status**: the block's own text cannot reach either decision (2. fixes the references; P 8 -> 14
   would need six more candidates referenced in the block without code; the ternary lever makes a candidate
   only of a memory-homed value, and the block has none but map, which is one). What the image's source
   changes lies outside the vertex block: the pass in which v00 / v10 are cut (the def pieces made after n +
   1 is served: v00#6 / v10#6 are cut where temp#929#13 takes eax), a preference, or the blend v10#3 piece's
   savings (448 against 4 spill terms; savings 0 needs three more reloads inside or fewer references; round
   59). Next step: `c2prio.py scan d3fl_BuildLayers --probe 'C2AVAILQ=381:2,382:2'` and `C2AVAILN` probes
   on the assignments before pass 10 (who could carry an ecx preference), then the cut of v00#6 / v10#6
   (`c2trace.py --split v00`).

## Round 62 (2026-12-15): d2_CreateWindow byte (the no-code second reference of x: `x ? x : x`)

Exe and server image=equal; TL byte 8467/8493, drafts 26, none off its room; no listed item fell. d2_CreateWindow
(tl:0x461f70, room 960, image 950): dcp 798 -> 0; c1ids 2 -> 0 differing instructions; frame-masked 2 -> 0 (the
`test [esi+0x14], 0x10000` c1ids artefact gone with the rest); size 954 -> 950. Raw image: .text 7585 -> 6789,
.rdata 34, .data 0, .data1 0, .rsrc 0, headers 0, file sizes equal. Scratch r62 (v3..v8.py: the forms below, each
compiled by hh.fev; c2prio try --watch on the race). In order:

1. **A field read back is forwarded** (`desc.w = win->x` after the store: x a candidate with 2 references, the
   race the image's, but the store stays): value numbering turns a load of a just-stored field into the stored
   value. So a reference may come through the field too; it still needs a use that leaves no code.
2. **Removed before allocation (no reference)**: a second `win->x = x` (adjacent, after flags, at the block's
   end), `win->x = win->x`, `win->x = win->x = x`, dead stores of x into a field overwritten in the block
   (ml, y, visible, x itself), `desc.w = x; desc.w = w;`, 22 identity spellings (`x + w - w`, `x ^ w ^ w`,
   `2 * x - x`, `-(-x)`, `x / 1`, `(int)(unsigned)x` ..), `x ? x : 0`, `x == 0 ? 0 : x`, `x > 0 ? x : x`,
   `x < 0 ? x : x`, `x > 5 ? x : x`, `flags & 2 ? x : x`, `w ? x : x`.
3. **Equal arms as blocks** (an `if (x > 5) {S} else {S}` around any run of the block's statements, 70
   placements; `if (x) win->x = x; else win->x = 0;`): the arms are blocks the rivals live through (-P each),
   flags drops to 22..26: 29 at best.
4. **A zero test of x whose arms are both x, as a ternary in the store**: `win->x = x ? x : x;` (also `x != 0 ?
   x : x`, `!x ? x : x`, `x ? x : -x`, `x ? x : x + 0`): the test and the two arm copies reach the allocator
   (x: a candidate, the race the image's) and are merged away after it (size 950): byte. A relational test
   (`x > 0`) or a constant arm (`x ? x : 0`) folds earlier and does nothing; a y version (`y ? y : y`) gives 3.

Committed as OURS-FIT (round 62, no instruction): the original's spelling of that reference is not known; the
image proves only a second reference of x in that block that leaves no code. Left: nothing in this function.

## Round 61 (2026-12-15): d2_CreateWindow's structure the image's; one no-code reference of x open

Exe and server image=equal; TL byte 8466/8493, drafts 27, none off its room; no listed item fell. d2_CreateWindow
(tl:0x461f70, room 960, image 950): dcp 718 -> 798 (positional bytes; the fit below shifts the rest by 4);
frame-masked hunks 50 -> 2, c1ids 51 -> 2 differing instructions, size 960 (fit) -> 954. Raw image: .text 7507 ->
7585, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0, file sizes equal. Scratch r61 (hh.py fev / side, pr.py
probes through c2prio.compile_trace, one.py store orders + a probe, sweep2.py the q__ reference sweep). In order:

1. **Old fit out.** Without the OURS-SIZE `if (0) d2_GetObjPicSize(0, &i, 0)` (it made i escape: size 960): 71
   masked at 944 (no room). The exe's scan (`j = -1; for (ob ..) { j = ob; break; } i = j; if (j == -1) return
   j;`, src/d2.c) gives 59: the scan block is then the image's.
2. **Priorities (c2prio explain).** j#1 42, const 0 41, flags#1 38; the image needs j below both (flags ebx, 0
   ebp, j in its slot). The exe has j 34 / flags 35 / const 34: the TL gets +4 from the 0x2f4 multiply's
   temporary block and +4 from the const-10 web (MakeSurface 0xa and `win->h - 10`; constants are candidates
   by value). C2HACKQ=16:-4 (j down) or 3:2,21:4 gives 11. Constant / pointer spellings, declarations,
   duplicated statements, dead locals, return forms, the i = j copy's position, 351 climb mutants: unchanged.
3. **Where one more candidate helps.** A `q__ = CONST` store swept over every statement: only the block from
   `win = &d2_WinsTbl[j]` to `if (flags & 4)` turns the race (j 41, flags 42, const 43). The values it shifts
   also move the scratch rotation of the later temporaries (WinBorderPic, the desc blocks) by one step.
4. **Store orders.** With the extra candidate as `q__ = x;` (x then a register candidate with 2 references, eax)
   the natural order x, y, w, h, flags and the tail drawFrames, parent, backgroundState give the image whole
   but for the probe store (2: the store and the c1ids immediate artefact `test [esi+0x14], 0x10000`). A y
   reference gives 4, any other block 12..28, the old tail order 4.
5. **No source form found for the second x reference**: x = x, (void)x, `if (0)` uses, `x = x + 0` and every
   identity, x = (short)x, copies through a new local (xx = x; win->x = xx), `x = win->x` after the store
   (all removed before allocation), x read back from the field before the store (wrong value, 954), register /
   short / char / unsigned / long declarations, x reused as the object index, the obj block reading x, a dead
   definition of x. A store of x into desc (`desc.w = x`) is the probe's code exactly (2, 954).

Committed: the exe scan, natural order, drawFrames first, and `desc.w = x;` as OURS-FIT (one instruction the
image does not have, tl:0x461fee). Left: the reference of x in that block which leaves no instruction (per
vc6-matching.md only post-allocation merges qualify: an arms-cross-jumped statement, a folded bit test, a
lea-cheap local's deleted piece, a duplicated goto block); with it the function is byte.

## Round 60 (2026-12-15): ai_AlchemistCandidates byte (dcp 1194 -> 0)

Exe and server image=equal; TL byte 8466/8493, drafts 27, none off its room; no listed item fell. Candidates
(room 1616, size 1601 = the image's): dcp 1194 -> 0; c1ids 112 -> 0 differing instructions; masked ([esp + X],
mention.masked) 111 -> 0. Raw image (section bytes compared): .text 8701 -> 7507, .rdata 34, .data 0, .data1 0,
.rsrc 0, headers 0, file sizes equal. Scratch r60 (hh.py: fev / side as r57, its frame-masked first number reads
8 on the byte function, an artefact of the image-side key masking; p*.py: the probes in order; mk.py: a body
into a whole unit for c2base; raw.py: the section compare). Commit e1c9e00e. In order:

1. **Exe against TL.** Same source but the TL's py removal and the struct sizes (d2 objects 0xc0, windows 0x3cc
   bytes, int w). The exe image keeps y (esi) as the base with 9 uses (c2base): its d2_CreateWinText /
   d2_WinOpenPic take shorts, and a y + c passed to a short is no strength-reduction member (the add stays on y,
   `26e@line` in y's use list). The TL's d2_CreateWinText takes ints: every y + c is a member.
2. **Prototype probes** (a macro-renamed short declaration in front of the body): short d2_WinOpenPic gave the
   image's code but for the base (112 -> 27; base y - 0x1a, the other coordinates re-expressed from it); short
   d2_CreateWinText too gave the base but broke the scratch order at the three label / bar pairs; short
   sv_ValueBar gave y the base with other priorities (173). The TL header with a short d2_WinOpenPic: nine byte
   functions in other units fall (reverted). So: which expressions are members was the question, not the type.
3. **The value text's y** as a plain `y - 0xe` (no valueY record field, the exe's fit): 27 -> 23, only the base
   left.
4. **The base.** c2base on the TL text: ten members y + c, all made from the copy-propagated y one round after
   y's own temporary, so listed first; y is compared last with 3 uses against the leader's 13. Written from the
   index (`i * 0x64 + k`; the picture ys `i * 0x64 + 0x18` / `+ 0x1a` needed it too, the name row is free), the
   members are direct and y (`y = i * 0x64 + 0x31`, read by the third attribute row's label and bar) takes over
   from the first member (i * 0x64 + 0x30, 2 uses) and keeps the lead: byte. Group enumeration (picture /
   name / label / bar / info coordinates, 32 combinations): byte needs pictures, labels, bars and info written
   from i. `(i * 0x64 + 0x31) - c` and a row-top local (`top = i * 0x64; y = top + 0x31; top + k`) are byte too;
   y as the row top (`y = i * 0x64; y + k`) or no y at all (every coordinate from i) are not (109 / 131).
   The TL's loop body is its own block under DCP_TARGET_tl; the exe's text stays as it was.

Left: nothing in this function. Tool: c2base.c `C2BASE_FORCEID=ID` (force a member by temporary id; forcing y
gave 1622 bytes of other code, the earlier rewrites stay, so it is a hint only).

## Round 59 (2026-12-15): the allocator's priority read from c2.dll; tools/c2dag/c2prio.py; BuildLayers' three decisions measured, not reached

Exe and server image=equal; TL byte 8465/8493, drafts 28, none off its room; no listed item fell; no source
change but a comment. d3fl_BuildLayers unchanged: dcp 1643, c1ids 43 differing instructions (39 real: four are
`and ecx, 0x1000000`, an immediate c1ids.keys_of takes for an image address; c2prio's diff drops them), frame
slots right. Raw image: .text 8701, .rdata 34, .data 0, .data1 0, .rsrc 0 (as round 58). Scratch r59.

1. **The model** (notes/vc6-matching.md, "Register priority: from the probe to the source"): the priority pass
   FUN_10707a0b, the driver FUN_1073122d, the unprofitable path FUN_10743332, the pressure test FUN_10708af7.
   What the earlier rounds did not have: priorities are computed once, in the pass that made the piece (stale
   afterwards); P is the number of distinct candidates the block references at that pass; reloads and spill
   stores inside a piece subtract from its savings; an unprofitable candidate is postponed once before it is
   spilled or split; the pressure rule that makes a rival's def piece.
2. **The tool** `tools/c2dag/c2prio.py` (explain / race / scan / try). Validation: the two known answers come
   out first: d2_MakeSurface put back to `th *= 2` with `C2HACK=_tw:20`: window 71..192 (tw must pass th's 70 by
   one), `--mutate` ranks `th <<= 1` first of 51 edits (13 of 13 hunks, diff 0); ai_CreditListWindow in its
   round-45 text with `_full:20`: window 70..153, `defarms:full` (the definition into both arms) first of 88
   (42 of 42, diff 0).
3. **BuildLayers** (`c2prio.py race d3fl_BuildLayers --target tl --probe 'C2HACK=#a7:1100,#a9:1800;
   C2SAVQ=297:-1000'`: whole probe diff 0, size 5419 = the image's):
   - `#a7` (n+1 of the unique pass, temp#92b#3, pass 1, one block 719-721, def + 2 uses, 1536): window 2560..4095.
     Lower edge the def pieces temp#783 / temp#2d1 (2560, tie keys 266 / 262 below n+1's 26a: a tie is enough),
     upper edge the n piece temp#929#13 (4096). Alone: 39 -> 26.
   - `#a9` (n+1 of the blend pass, temp#92b#5, 1536): window 3200..3599. Lower edge v00#3 / temp#40c (3200, tie
     465 below 469), upper edge vmap#7 (3600). Alone 39 -> 30 (three new hunks: it needs the next item).
   - `C2SAVQ=297` (v10#3, pass 4, lines 812 / 835 / 846: sum(cost * w) 448, three reloads inside: savings 192):
     the edge is savings 1 / 0. Alone 39 -> 24. With it v10#3 is postponed and its def piece is made only in
     pass 35, after n+1 has its register: "the rival made later" is the same lever as "n+1 higher".
   - The (cost, P) pairs of a one-block piece at w 32 inside BOTH windows: 14 x 8 (7 references; 3584), 12 x 9,
     10 x 10 / 10 x 11, 8 x 13 / 8 x 14, 6 x 17 / 6 x 18. With the block as it is (P 8) n+1 needs exactly four
     more references.
   - `scan` (549 queue inserts x C2HACKQ +-500 / 1500 / 100000 and C2SAVQ unprofitable, 9 minutes): the only
     single decisions that bring the code nearer are these (q137, q139, q297). Nothing upstream (the pass-1..3
     assignments, the bulk splits) is involved.
   - Source forms measured against this (all leave n+1 at 3 references, code unchanged, unless said): n+1 in a
     named local (i, m, u, n, cost, mask, bestcost, c; `i = map->n; i++`), in v10 itself (`v10 = map->n + 1;
     v00 = y * v10 + x; v10 = (y + 1) * v10 + x`: v10's first web takes the temporary's place, 3 references),
     the sums as `x + y * ..`, `(n + 1) * y + x`, two statements with `+= x`, `v10 = y + 1; v10 *= ..`, casts,
     long / register int. Other code: unsigned / DWORD v00 / v10 (118), `v10 = (v00 = ..) + map->n + 1` (125,
     size 5408), `v00 = v10 - map->n - 1` (129), volatile (116), `&v00` / `&v10` in a dead block (106..127,
     frame broken), an array or struct for the pair (frame broken), named v01 / v11 for the + 1 indices (43
     when beside their base, 128..130 when after both, P 10 but n+1 still 3). **v10's statement first** (or
     `v00 = map->n + 1; v10 = (y + 1) * v00 + x; v00 = y * v00 + x`): n+1 gets 7 references (v00 is built in
     place in it) and the size is the image's 5419, but the code is not (v00 stays in the register; the image
     has `mov edx, ecx` and computes v00 first): 47 / 40.
   - climb's and c1ids' 740 single edits over the two vertex passes judged per hunk group (unique n+1, blend
     n+1, blend v10): none repairs a group without more damage (best: 32 edits that repair the blend
     n+1 hunk at 72+ instructions).
   So the image's source differs from ours in something that gives the (n + 1) temporary of each vertex block
   four more references (or the equivalents above) AND costs the blend v10 piece its savings, without changing
   an instruction. Not found. Next step for this function: IL-level, not text-level: dump the block's tuples
   (`C2TRACE_IL=1 C2TRACE_OPV=1`, scratch il.py) for forms that keep the image's instruction order, and look for
   one whose (n + 1) operand appears in more tuples before the allocator (a copy that is deleted as a self
   copy; `T DEL` rows of C2TRACE_DEL list them); check each with `c2prio.py try FILE --watch 'temp#92b'
   --lines 719-721`.
4. **The register-class drafts, next step with the tool** (`scan` first where the probe is stale, partial or
   missing: it finds the probe):
   - d2_CreateWindow (`_j:-6`): the probe changes NO instruction (race: 50 -> 50; it moved hkdiff's skeleton
     only). The function is 10 bytes longer than the image (960 / 950): not a register draft. Lead from
     `--mutate`: the order of the five field stores (`win->h = h` before `win->y = y`: 50 -> 33 instructions,
     702 -> 283 differing bytes, size 959; all 120 orders: best 32, none the image's size). Next: read the
     image's store order at tl:0x461fce.. against the frame, then `scan`.
   - d3sm_ShadowCB (`_solid:20`): partial: 31 -> 27, repairs 8 hunks, opens 5; window 3..264 (lower edge
     k#4a9#2 at 2, upper pts#1 at 263). solid has two definitions (lines 242 / 245) and one use; needed +3: one
     more reference anywhere. Next: `scan` for the second decision, then `race --mutate --lines 236-256` with
     both.
   - d8_CreateDevice (`_ad:100,_sel:-30`): stale: no candidate is named ad now, the whole probe gives 169
     against 130. Next: `scan d8_CreateDevice`, then race.
   - sv_ButtonRow (twin sv_TabButtonRow: one answer): `scan` (39 inserts, a minute) finds one decision:
     `C2HACKQ=31:500` 29 -> 12 (repairs 14 hunks, opens 3). q31 is wmax#2, a piece of pass 3 (lines 6238 / 6251
     / 6252 / 6260, prio 29, savings 4 with two reloads inside), split alone because no register was left where
     n#2 took edi; window 57 and up: it must pass row#1 (56). 72 edits in the function: none (best: `unsigned
     wmax` repairs 6 of 14 at 28). Next: wmax needs +28 (three references at P 5, or the piece made before n#2
     is assigned: look at what cuts wmax in pass 2, `c2trace.py --split wmax`), then `scan` again for the 12.
   - d2_PlanTiles: `scan` (37 inserts): `C2SAVQ=8:-1002` 5 -> 2 (size 412 for 410): n#2 (pass 1, lines 142 /
     143, two references, savings 2, in ecx). The edge is NOT savings 0 (1 / 0 / -1 give other code): only a
     strongly negative value does it, so the decision is not "unprofitable" but what the low savings change
     later; next: `c2trace.py` on the two runs (kept as build/c2dag/prio/race_base.dag and a `try --probe`
     run) to see which later choice reads n#2's savings. `--mutate`: `memcpy(.., n << 2)` repairs 2 of 3 hunks
     at other cost (12).
   - d3s_ShadowTriangle, d3s_TerrainShadowMesh, d3s_MeshFromMap: no probe on record. `python
     tools/c2dag/c2prio.py scan NAME --target tl`, take the inserts it lists into `race --probe 'C2HACKQ=N:D'
     --mutate`; read the window's edges before any source try (a window one wide is a tie: spelling levers; a
     wide one above a split's piece: look for the cut that makes the rival).

## Round 58 (2026-12-15): d3fl_BuildLayers frame slots right; the vertex passes' registers proved by probes

Exe and server image=equal; TL byte 8465/8493, drafts 28, none off its room; no listed item fell. BuildLayers
(room 5424, image 5419, ours 5424): dcp 1679 -> 1643; c1ids 68 -> 43 differing instructions; masked ([esp + X])
68 -> 43; frame-masked ([ebp - X] too) 49 -> 43; slot pairs that differ (fmapx.py) 19 -> 0. Raw image (section
bytes compared): .text 8737 -> 8701, .rdata 34, .data 0, .data1 0, .rsrc 0. Scratch r58 (hh.py: fev; ex.py:
apply / ren / decl / cross (slot pairs) / frame (c2frame P rows of a text); fmapx.py: every aligned pair whose
ebp offset differs; mut.py / pairs.py: climb's operators, singles and random pairs). Commit 8496b927.

1. **Plain form**: the function held no old fit (no OURS-SIZE local, no disabled block); measured as it stood.
2. **Frame slots** (all from c2frame P rows against the image's slot contents read off fmapx):
   - `nunique = nblend = 0` (the image's first store goes to nblend's slot, tl:0x4355e5): masked 68 -> 66.
   - The overdraw loop's rows counted by their own variable (u for y): the mask loop's and the cell loop's
     (row + x) address and type byte were ONE pair of temporaries (same expression text, count 5 / 4) in
     [ebp - 0x20] / [ebp - 0x14]; the image has four, crossed over [ebp - 0x58] / [ebp - 0x50]. Renaming x
     instead, or both, or the cost loop's counters too: the same code (the cost loop's are neutral). 66 -> 57.
   - m / bestmask / the cell loop's (y + 1) row: with idx += 6 in both arms of the unique pass's diagonal test
     (c2frame counts both; idx 4 -> 5 opens [ebp - 0x4c] before the count-4 group) and `for (m = mask, i = 0;
     i < 8; m >>= 1, i++)` (m reaches 4 before i; with i first i took [ebp - 0x4c] and m k's slot): every slot
     the image's, masked 43. bidx += 6 in both blend arms: neutral (not taken).
3. **Left (43 instructions, all registers)**: the (n + 1) temporary of `v00 = y * (map->n + 1) + x; v10 = (y +
   1) * (map->n + 1) + x` in edx where the image has ecx in both passes (tl:0x4359a9, 0x4360b7: `inc ecx`), the
   blend pass's v10 piece in ecx (ours reloads it at +0xfe9 and keeps it; the image reloads per use, tl:0x436330 /
   0x436468), and the following vertex blocks' scratch registers. The proof (hkdiff skeleton, 39 -> 0):
   - unique pass: n+1 (temp#92b, pass 1, block 712-714, 3 refs, prio 1536 = 3 * 2 * P 8 * w 32) is assigned after
     the v00 / v10 def pieces temp#783 / temp#2d1 (pass 10, 5 refs, 2560), which take ecx first (scores equal,
     ecx before edx). `C2HACK=#a7:1100` (n+1 above 2560) or `temp#783:-1100,temp#2d1:-1100`: that pass's
     skeleton is the image's (39 -> 26).
   - blend pass: the v10 piece v10#3 (pass 4, lines 805 / 828 / 839, 7 refs, sav 192) gets ecx; the image keeps it
     in memory. `C2SAVQ=297:-1000` (that piece unprofitable) plus n+1 of the blend pass above temp#40c (3200,
     `#a9:+1700..2000`) with the unique probe: skeleton diff 0.
   So three allocator decisions, all priority / savings of pieces made by the pass-4..14 splits. Searched with no
   source form reaching them (frame-masked stays 43, size 5424): climb's 832 single mutants over the layer loop
   and 1091 over the head and mask search (best 40 but size 5419 by another order of v00 / v10, wrong code),
   2500 random pairs over both vertex loops, hksweep over 38 source names x 8 deltas (pass-1 inserts: all 39),
   a named w = map->n + 1 (copy-propagated: identical), the two-statement / comma / cast / paren / order forms
   of v00 / v10 (canonical), `v10 = v00 + map->n + 1` (other code), per-pass v00 / v10 locals (frame broken),
   `&v00` / `&v10` in a dead block (worse), the faces / attr / bidx statements in both arms (other code or none).
   Not id-decided either (c1ids oracle --greedy --joint: no move changes it).

## Round 57 (2026-12-15): d3fl_PrepareWater byte (dcp 2845 -> 0)

Exe and server image=equal; TL byte 8465/8493, drafts 28, none off its room; no listed item fell. PrepareWater
byte (room 4544, size 4530 = the image's): dcp 2845 -> 0; c1ids 381 -> 0 differing instructions; masked
([esp + X] only, as mention.masked) 381 -> 0; masked with [ebp - X] too (this function has an ebp frame) 247 -> 0.
Raw image (section bytes compared): .text 11580 -> 8737, .rdata 34, .data 0, .data1 0, .rsrc 0; file sizes equal.
Scratch r57 (hh.py: fev = frame-masked / esp-masked / c1ids / size, side, fdiff; scan0.py / scanx.py /
scan2s.py / scanxf.py: uniform, start-point and two-segment shift scans; orc.py: the oracle scored with the
frame masked; edits.py / e*.py: hand edits with walk ranks; mut.py: climb's mutants, every operator; fmap.py:
the ebp frame map). One commit, c46ba8b6. In order:

1. **The plain form** (round 54's triage: write the head plainly first). Round 35's OURS-SIZE `mn` removed
   (map->n everywhere, the exe's text): frame-masked 247 -> 95, but 4550 bytes (off room). The mask loop and the
   diagonals were already right in it; what was left was the operand order of every `(j + 1) * map->n` and
   `(j + 1) & map->mask` (map->n's / map->mask's load temporaries 0x7d3 / 0x7ed hash near 0x3d3 / 0x3ed and sort
   before j + 1's 0x844: an id window, not a residue; the oracle with +1..+3 found nothing).
2. **The dead block was a fit for the mn form.** A uniform shift scan over the whole 0x400 period (not +-64:
   the valleys were at K = -96 .. -256 and +221 .. +501) gave 23 / 21 masked; dropping blocks of the disabled
   smoothing / strip-check text (ours, round 8) moved the base 0x7a0 -> 0x700 (none of it), 0x740 (one
   smoothing pass), 0x720 (the strip check): all in the window. Without the block at all: frame-masked 21, size
   4530, only two frame slots of the seen loop wrong (and the SIB of the found-water loop right without the
   `0 < y` residue edit an intermediate fit needed). The exe's src/d3_fl.c keeps its own block (its volume is
   the exe's question).
3. **Frame slots** (145 instructions differing in [ebp - X] only). fmap.py (ours -> image by aligned
   instructions): one slot of ours, {vmin, map->n's strip-loop CSE, h0, regs}, went to two image slots; the
   image's [ebp - 0x24] holds ip (the Lock target, tl:0x4373c6), h0 (tl:0x436ac6) and regs (tl:0x436ff5).
   c2frame's X rows: ip conflicts with every local of the function (its address escapes). Declared as a block
   local of the tile block it conflicts only inside it: every slot the image's but the seen loop's two bounds
   (frame-masked 25, full 25). With the TL's other new locals (`int n, reg, nidx, start, vmin, vmax, i0, i1,
   i2`) in the same block those two are right too (seen in the block swaps seen / msg: stays at function
   scope). Other locals moved into the block (t, r, np, npoly, x1, y1, instrip, left, pos, msg): neutral.
4. **The TileRegions stores' SIB** (`[edi + edx + 8]`, tl:0x43768b, 0x4376a8, 0x4376c1, 0x4376d6): the block
   locals moved three walk entries (the strip loop's water[k] loads get their own value numbers). Start-point
   scan: +1 or +2 entries (not +3) between add(map, #18) (rank 112) and add(t, #1b4) (rank 427, the t->wtregs
   address). Spelling edits there (paren, compound, `!x` / `== 0`, ?: / if-else, size expressions, comparisons)
   are all canonical: walk unchanged. climb's `counter` operator found it: the two cmask loops counting rows
   with j and columns with i (the convention of the rest of the function; the exe's loops use i for rows) give
   the residue, byte. Also byte but not taken: only the first of the two loops renamed, the x counter of the
   strip loop renamed to an unrelated local, `regs[j].tex2 = tex; regs[j].tex = regs[j].tex2;`.

Left: nothing in this function. The `(unsigned)k < 0xff` of the seen loop stays (the image's jae; `k < 0xff`,
`k != 0xff` change the code).

## Round 56 (2026-12-15): d3anim_WriteVerts byte (dcp 1030 -> 0)

Exe and server image=equal; TL byte 8464/8493, drafts 29, none off its room; no listed item fell. WriteVerts byte
(room 4128, size 4127): dcp 1030 -> 1029 -> 19 -> 0, c1ids 165 -> 0 differing instructions, masked 3 -> 0. Raw
image (section bytes compared): .text 11580, .rdata 34, .data 0, .data1 0, .rsrc 0; file sizes equal. Scratch r56
(hh.py: ev / vnprobe; scan1.py / scan3.py: shift scans with a start point; reg.py: every scheduling region's
tuples; mini.py / mini2.py: one statement's tuples; fmap3.py / fmap4.py: the frame map; vol*.py: dead volumes;
cf.py / t19.py / t20.py: the normal forms per case). Three commits:

1. **The case-2 y read (tl:0x42f854)**, acc3264a. A shift scan with a start point (X, K over the walk ids) said
   "1..8 walk entries fewer anywhere between the m->points temporary (0x84a) and the read's difference
   temporary". `k = main != sl ? n : 0;` as `if (main == sl) k = 0; else k = n;`: 9 entries fewer there (the
   select tuple's later walks), same code. Masked 3 -> 2.
2. **Frame slots (115 instructions)**, 251c9803. fmap3 / fmap4 (our [esp + X] mapped to the image's by esp depth)
   showed one slot of ours, {first, n}, whose references went to three image slots: `first` (set at the top of
   each case's point loop) was three variables. As a block local of each loop (`D3ANIMVERT *first = v;`) every
   slot is the image's (c2frame --names: a function-scope first counts 6 and lists early, three block locals count
   2 each and join a slot of their own loop). The block locals add 62 walk entries in the later cases; a uniform
   shift scan asked for one C1 block fewer (optimizer base 0x7a0 -> 0x780). The dead block's one-slot loop without
   the uv / repeat part is exactly that (vol2.py / vol4.py: single statements or groups dropped from either copy
   move the base in 0x20 steps, 0x700 .. 0x7a0; the shape without uv / repeat is our choice among those at 0x780,
   the volume is the image's). Masked 2: the fmul.
3. **The nz fmul of case 2 (tl:0x42fa3b)**, 3c1ebadb. C2DAG_CUT (region index from the `tuples region N` lines,
   C2DAG_TUP=1, not the block number) put the image's cut one tuple later in region 45 (82 / 83: the image's code;
   region 44 at 80 / 82 broke; case 1's region tolerated 82, not 83): one op-263 rounding node fewer in front of
   nz's fild. Every one-expression spelling keeps the 263 of the parenthesised sum (macro orders, casts, double,
   locals, __inline, int constant: all 3 per normal line). A compound assignment does not: `v->nx = (a - 128.0f) *
   wa + (b - 128.0f) * wb; v->nx /= 127.5f;` is the same code (the store is forwarded, `/= 127.5f` is the same
   `fmul [1 / 127.5]`) with no 263 for the sum. Which loops use it is decided by the walk ids it moves (each line
   +1..+7 entries): cases 3 and 2 (with or without the dead copy of case 3, which keeps the form of its source):
   byte; all three cases or case 1 in any combination: 3..5 masked (case 2's y reads, case 1's points reads).
   1363 generated mutants (climb's operators) of the all-cases form: none below 3.


## Round 55 (2026-12-15): d3anim_WriteVerts masked 9 -> 3, dcp 1055 -> 1030; the second term sort

Exe and server image=equal; TL byte 8463/8493, drafts 30, none off its room; no listed item fell. WriteVerts: dcp
1055 -> 1030 (room 4128, size 4127 = the image's), c1ids 188 -> 165 differing instructions (1031 -> 1006 bytes),
masked 9 -> 3. Raw image (section bytes compared): headers 0, .text 12610, .rdata 34, .data 0, .data1 0, .rsrc 0;
total 12644, file sizes equal. Scratch r55 (model.py: the two sorts; joint.py / perm.py / perm2.py: the searches;
ord.py: the emission order of case 3's products from a compile; fmap2.py: the frame map by esp depth).

**What the masked count hid.** S and B are arrays indexed by k, so their pieces sit at fixed offsets: an `fmul
[esp + X]` on S that differs from the image in X only is an operand order, not a frame slot. In case 3 all three
point lines emitted their six products in another order than the image (x: S[2][3], S[0][0], S[1][0], S[2][0],
S[0][3], S[1][3] against the image's S[2][3], S[1][0], S[0][0], S[0][3], S[2][0], S[1][3]; y: S[2][4] three places
late; z: S[0][2] / S[2][5] first in the image); the masked diff showed one pair of them. Check: map our offsets to
the image's over the aligned instructions (fmap2.py); a region whose map is not one-to-one is not frame slots.

**The second sort** (read from c2ids --keys dumps and checked by compiles that move one S piece's id): after strength reduction a line's terms are sorted
again, grouped by address form (`[difference + base]` first, then `[iv - c]`, then `[iv]`), inside a group by
(difference id + 2 * base id + S id) mod 0x400 descending (operands of the add in H order), ties in the first sort's order; `[iv -
c]` by iv + S, ties to the larger c. A model of both sorts (model.py: first sort pk + S with ties in written
order = the lists; second sort as above) reproduces all nine lines of the compile.

**Solved with the model.** The image's emission orders need S pieces numbered with gaps (S[2][4] >= S[1][1] + 10,
S[2][5] >= S[1][2] + 10, S[0][3] >= S[2][0] + 12 against the IVs, S[0][2] close to S[2][5] i.e. not split by the
0x19f -> 0x240 block jump). No per-line term order with the B terms as a block, no structured order (slot / frame
/ axis in any priority), and no uniform optimizer shift does it (searched); per-line orders with B terms
interleaved do for x and y but not for z. A block of S stores in front of the switch does: annealing over the
block's order (the model as score) found 0 violations from 16 stores up (12: 1 violation), and the compiler gives
the image's order in all three lines at once. With it the z line's round-54 placement is no longer needed (plain
again, same code). The block is a fit and marked so in the source.
Then: the block's volume moved the `[difference + pointer]` reads (one-slot + three-slot copy behind the switch
instead of three one-slot copies: masked 8, all case-3 reads right, the latch's `add ecx, 3` right). The three
points reads of each case (`fadd [ebx + edx]` case 3, `[edx + ebx]` cases 2 / 1) need the `m + 0x27c`
temporary's walk rank = 2 mod 4: the load's key keeps (id & 3) << 14 | 7, which must lie between case 1's i * 12
hash (0x7940) and case 3's (0xbc00). With the block, `mul(i, #c)` and `add(m, #27c)` swap places in the walk (both
orders are self-consistent; the symbol ids of the block decide), rank 0x48. Parens around f1->radius / f2->radius
inside the max add two walk entries in front of it (no code change): 0x84a, the points reads right (masked 3).

**Left in WriteVerts (masked 3):**
- tl:0x42f854 (case 2 y, `[ebx + ecx]`): with the +2 its pk[0][0] difference is 0x1400 = 0 mod 0x400, below its
  base 0x1346. Needs 1..9 walk entries fewer behind the m->points temporary (all strength-reduction temporaries
  come after the walk), or one C1 block less with 23 or more entries more (IDSHIFT scan of both, to 23). `c1ids solve
  --map 1400:1347-13ff --modulus 1024 --generated`: 985 mutants, only +2 / +3 shifts, none fits. Removing two
  entries in front instead (the -2 side, masked 2 by IDSHIFT) is not reachable either: the only paren entries
  there are the (sl->weight) and (w[k][..]) parens, which the blend products need (masked 49..57 without them).
- tl:0x42fa3b (case 2 nz fmul): the region cut, as round 54 (c2sched trace: case 2's body region ends with the nz
  fild / fsub at nodes 80 / 81, the 263 and fmul fall into the next). Two no-code nodes fewer in front of it; the
  normal lines' op 263 nodes are not made by the macro's parens around wa / wb (removing them changes nothing)
  nor removed by `(float)(..)` for a paren, other operand orders or the constant first (all measured: no change).
- Frame slots: 115 instructions differ in [esp + X] only (S / B, pk, nm, w and the loop's spill slots map
  one-to-one; about 30 4-byte slots are permuted, fmap2.py by esp depth). Not worked this round: each code change
  above moves the counts c2frame sorts by, so the slots come after the two items above
  (`c2frame.py src/tl/d3_anim.c d3anim_WriteVerts --target tl --names` gives the table).

## Round 54 (2026-12-15): why the drafts stalled; d3anim_WriteVerts 35 -> 9 masked; tools/c1ids/mention.py

Exe and server image=equal; TL byte 8463/8493, drafts 30, none off its room; no listed item fell. WriteVerts: dcp
1053 -> 1055 (room 4128, size 4127 = the image's; the count is frame slots), c1ids 249 -> 188 differing
instructions (1029 -> 1031 bytes), masked (frame offsets [esp + X] as X) 35 -> 9. Raw image (section bytes
compared): headers 0, .text 12635, .rdata 34, .data 0, .data1 0, .rsrc 0; total 12669, file sizes equal. Scratch
r54 (h.py / e1..e13.py: the structure probes; wvgen.py: lists by array name; dead.py / dead2.py: the disabled
code; m1.py / m2.py: the id-sum model). The rules are in notes/vc6-matching.md, "Symbol ids are a first-mention
order; from the image's lists to the source"; the tool is tools/c1ids/mention.py (tools/c1ids/README.md).

**The core cause of the stall.** Rounds 40-53 each found the compiler's decision with an override and then
searched spellings of the tree's text. Three things were wrong with that, all visible on WriteVerts:
1. The measure. dcp's differing bytes of a function with open frame slots are ~90% frame offsets, and they move
   with every edit. Round 50's climb took per-line term orders because the bytes fell from 3162 to 1039; in the
   image's own terms (the candidate lists of the nine strength-reduction rounds, readable in the preheaders) that
   text had 5 of 9 right, exactly as many as the plain text it replaced, and it had the y lists wrong that the
   plain text has right. Every later round then worked on a fitted structure and "proved" things about it (round
   52: no id shift reaches the SIB orders; round 53: the +0 list is the +2 list) that were true of the fit only
   in part: with the right lists a uniform shift does reach all 30 SIB orders.
2. The search space. What a spelling changes, C1 folds. What decides these orders are symbol ids, and those are
   set by the order in which the function's text first mentions each local, piece and global, and by the volume
   of the text (dead text included). Neither is reached by mutating expressions in place.
3. The direction. The image was used as a judge of variants, not as a source of structure. Its preheaders give
   the lists directly; the lists give the term order; a displaced term names the symbol mentioned late.

**What the image's lists say about WriteVerts** (`mention.py subs`, arrays by name; `a<-b,c` = base a, the
differences made in that order, so the list is b, a, c):
- case 3: y 20<-21,11,10,01,00; z 01<-21,11,10,00; +0 11<-10,00,21. case 2: y 10<-11,01,00; z 11<-01,00; +0
  00<-01. case 1: 00<-01 and the two normal arrays.
- The y lists are the plain order descending in every case: the lines are written 00, 01, 10, 11, 20, 21 and the
  symbols numbered in that order (the B terms' emitted order says the same of B).
- The z lists have 01 two places up in case 3 and one place up in case 2 (in front of slot 1). The term's sort key
  is 0x40 * (id(pk[a][b]) + id(S[a][c])); pk[0][1] is shared with the x and y lines, S[0][5] with nothing, and
  both loops read the same symbol. So S[0][5]'s id is 3..8 above S[2][5]'s: it was first mentioned behind (or
  among) the B terms of case 3's z line. Written with that product at the end of the statement, case 3's z list,
  case 2's z list and case 2's +0 list are the image's at once, the z register is pk[0][1] + 2 and the size is
  4127. Placed behind B[0][5] / B[1][2] / B[1][5] instead, the latch's `add ecx, 3` (tl:0x42f6d7) is also in
  place (masked 7 with the disabled code); the end placement is kept as the form a person writes.
- Case 3's +0 list is the last to come right, and not through the text of the lines. The image has 10, 11, 00,
  21 (leader 10, base 11). Without the disabled code (below) ours is 21, 11, 10, 00, the z line's order; WITH
  it ours is the image's: all nine lists equal, slot for slot (`mention.py subs`, checked after the commit). So
  the +0 list is not the z line's list by necessity, as round 53 proved for its fit and as this round first
  believed too: its order also depends on the optimizer temporaries' ids (the +1 / +2 differences made before
  it), and the same shift that puts the 30 SIB orders right puts it right. Probes made before that was seen, kept
  for what they show about the mechanism: a pointer per array (`p = pk[a][b] + i * 3;` in the body, p[0..2] in the lines) makes the
  +0 list the assignments' statement order and nothing else of the code changes (the pointers are substituted
  away), so the image's list would be assignments in the order 10, 11, 00, .., 21; with it the y / z lists then
  follow the pointers' ids and need their own mentions. Not applied: no reason for that statement order was
  found, and the lists that are right now are right for a plain reason. Not it: an index local (`k = i * 3`, three
  locals: folded back or another loop, size 4080), a second induction variable (4096 / 4129), the arrays' own
  pointers stepped (3952 / 3984), user pointers stepped by 3 (4064), a 3-byte struct (same code as the index
  form), the lines in another statement order, the pk[0][0] product late in the x line.
- 1920 compiles of the pointer form (30 assignment orders x 4 plain orders per line) give no triple of lists;
  the model says why (m1.py: with consecutive ids no plain y order is descending once 10, 11 precede 00). The
  pointer form is not needed (above).

**The disabled code.** With the lists right, `C2IDS_IDSHIFT=300:100000:K` over K (step 8) has its valley at K =
0x1d0 (masked 12) and 0x260 .. 0x2b0 (14); multiples of 32 are C1 blocks, i.e. dead text. Copies of the
function's own loops in an `if (0)` behind the switch (so that they mention nothing first):

| disabled loops (case numbers) | masked | c1ids diff | what is left |
|---|---|---|---|
| none | 36 | 272 | 23 of the 30 SIB orders, case 3's +0 list (8 of 9 lists), fmul, latch |
| 1 or 2 or 3 | 27 | 244 / 258 | |
| 2, 2 or 1, 3 | 12 | 189 | |
| 2, 3 | 11 | 192 | case 2's five reads, the x pair, fmul, latch |
| 1, 1, 1 | 9 | 188 | all 9 lists; the x pair, case 3's three points reads, fmul, latch |
| 1, 1, 1 with the z product behind B[0][5] | 7 | 186 | the same without the latch |

Three one-slot loops are in the tree (the exe's d3_TransformVerts is one loop per slot and carries a disabled
block of the same kind, src/d3_vtx.c). The text is ours; the image proves a volume, and that only up to what the
other open items still move.

**Left in WriteVerts (masked 9; all nine candidate lists are the image's):** one product pair of case 3's x line
(tl:0x42f2f2 / 0x42f301: `[esi - 2]` before `[ecx - 1]`, two terms read through the y and z base registers, a
residue between those two temporaries); `fadd [ebx +
edx (+4, +8)]` in case 3 (tl:0x42f34a / 0x42f423 / 0x42f509: the i * 12 temporary against the m->points load,
right under the 2, 3 block and wrong under 1, 1, 1: a residue between two temporaries made in different rounds);
the latch `add ecx, 3` (S[0][5]'s id, above); the nz fmul of case 2 (tl:0x42fa3b, round 52's region cut: two
no-code nodes fewer in the nx / ny lines); then ~180 instructions that differ only in [esp + X]. Next step: the
four residues with `c1ids need` on the tree as it is (the disabled block's text is ours: another text of about
the same volume may settle the x pair and the three fadd), the fmul by node count, then c2frame.

**Triage of the 30 drafts** (differing bytes now; class; the next step with this round's method). "lists" =
`mention.py subs` + c2base on every loop first; "shift scan" = step 4 of the vc6-matching section; "nodes" =
count no-code nodes against `c2sched.py trace`.

| draft | diff | class | next step |
|---|---|---|---|
| d3fl_PrepareWater | 2845 | structure (slot numbering of the first 0xe00 bytes) + 1 residue | lists; write the head plainly and compare the preheaders before any slot work |
| d3fl_BuildLayers | 1643 | registers (round 58: frame right; three allocator decisions proved by probes) | a source form for n+1's priority / the blend v10 piece |
| ai_AlchemistCandidates | 1194 | candidate list (the y family's base) | lists: the base is the list's second entry on equal counts, so find the term mentioned late; not a count hunt |
| d3anim_WriteVerts | 1055 | 4 residues (masked 9), then frame slots | above (byte in round 56) |
| d2_CreateWindow | 718 | register priority (i / j one candidate) | lists for the scan loop: if j's IV family differs, the priority follows; then hksweep |
| d8_CreateDevice | 517 | register priority (ad / sel) | c2base on the adapter access (which address is the temporary), then the pair |
| d2_RedrawView | 500 | structure (the caption's cmode) | not ids; block layout by hand (round 65: byte; it was ids: yoff an IV, an address temporary's id) |
| d8_EnumAdapters | 388 | structure (keep block before remove block) | block layout by hand |
| d3s_MeshFromMap | 363 | scratch registers (rect[2] a CSE piece) | `mention.py ids`: rect's pieces by first mention; a piece mentioned earlier takes the earlier id and CSE slot |
| sv_ButtonRow / sv_TabButtonRow | 296 / 244 | register (wmax's entry piece) | one cause for both: fix in ButtonRow first, lists for its loop |
| init_SetDetailLevel | 154 | structure | by hand (round 44's tries) |
| d3s_ShadowTriangle | 126 | register (corner arms) | lists; then pairs |
| d3sm_ShadowCB | 99 | SIB windows + solid's register | shift scan (windows are temporaries against symbols: the symbols' first mention is the other side) |
| d2_LoadBank | 78 | frame slots | c2frame with the esp depth tracked; nothing above applies |
| d3anim_GetMesh | 70 | structure (early exits' block layout) | by hand |
| d3_CornerCB | 56 | ids (three residues, m + 0x27c / 0x28c, p + 4) | shift scan first (a valley at a multiple of 32 = dead text), then `c1ids need` |
| d3s_TerrainShadowMesh | 53 | register | lists (two row IVs, round 48's merge rule) |
| d3sm_Build | 24 | operand order, not ids (param loaded first in three sums) | the key is height / nodes there: `c2ids --keys` on one sum, look for a no-code node on the local's side |
| d3fl_Prepare | 21 | scheduling | nodes |
| ai_ShowBldCarts | 21 | register + scheduling | nodes for the store / shl; then the copy |
| d3_GetBoxVerts | 15 | scheduling + a product pair | product pair: id sum of its two symbols (`mention.py ids`), the lea: nodes |
| d2_ReadBmpPixels | 15 | ids (p + 1 against p + 2, inside one statement) | not reachable by dead text; needs one more distinct expression between the two in the live text |
| d2_PlanTiles | 14 | register (rep movsd count through eax) | by hand |
| d3iot_ExpandVerts | 12 | frame slots | c2frame |
| d3sky_DrawLayer | 10 | scheduling | nodes |
| d2_DrawWindowText | 7 | scratch registers / scheduling | nodes |
| d3anim_CalculateAnimNormals | 6 | window (IV temporary 0x807 needs 0x800) | -7 walk entries or one C1 block less with +25; measured this round: 1..4 mention statements in front change nothing, the fifth adds a C1 block and flips six other reads, so the lever is the live text's volume (30 C1 blocks: one less) |
| d2_OpenForm | 4 | two windows (P against idx, Q against d2_Objs_ptr) | the symbols are the movable side: idx by first use among the locals, d2_Objs_ptr by first read among the globals (1 or 2 places measured: no change; compute the needed ids with `c2ids --keys` first) |
| cm_RunCouncilSession | 4 | scheduling | nodes |

Order of attack: the small id / window drafts with the shift scan (CornerCB, CalculateAnimNormals, OpenForm,
ShadowCB), then the scheduling ones by node count (DrawLayer, RunCouncilSession, Prepare, Build), then the
candidate-list ones with `subs` (AlchemistCandidates, PrepareWater, BuildLayers), the frame slots last.

## Round 53 (2026-12-15): d3anim_WriteVerts only (the case-3 candidate lists proved out of reach of term orders)

No source change: WriteVerts stays at 1053 (dcp, room 4128), c1ids 249 instructions, masked 35; exe / server
image=equal, TL as round 52. Scratch r53 (lists.py: per-line orders -> c2base rounds; pre2.py: the preheader's
`sub` order in array names; samp.py / ylines.py / zl.py: the samples).

**The image's preheader shows the creation order of the difference temporaries directly.** The masked score hides
it (the reads are `mov edx, [esp + X]`): in case 3's preheader (tl:0x42f1ad..0x42f29e) each round's `sub`s stand in
the order the strength reducer made them (checked on ours and 6 variants with other orders: the y and z rounds'
code order is the creation order exactly; in the x round only nm01's sub moves one place up). Per round (IV: the
arrays in creation order):
- image: y (pk20 + 1): pk21 pk11 pk10 pk01 pk00; z (pk01 + 2): pk21 pk11 pk10 pk00; x (pk11): pk10 pk00 pk21
- ours:  y: pk10 pk11 pk21 pk01 pk00; z: pk10 pk11 pk00 pk21; x: pk10 pk00 pk21 (equal)
The creation order is the candidate list's (c2base: the LEADER rewritten onto the second, then the CANDs in list
order), so the image's lists are y [pk21, pk20, pk11, pk10, pk01, pk00], z [pk21, pk01, pk11, pk10, pk00] (pk20
gone in round y), x [pk10, pk11, pk00, pk21] (pk20, pk01 gone).

**Proof that no term order reaches them:**
- The pk element symbols (s181..s18b) are numbered in the x line's written order; each list is that order
  descending with at most two places of displacement (1590 compiles: 400 random per-line orders, all 720 y
  orders, 50 z, 50 x). pk21 never led a list.
- **The +0 list (round x) is always the +2 list (round z)**: in every one of those compiles, and varying only the
  z line changes both, varying the x line changes all three. The +0 address `add(27c(i, 3), s)` is a
  subexpression of the z line's `add(add(27c(i, 3), s), 2)` and its candidate is made there. `2 + i * 3`,
  `3 * i + 2`, `(i + 1) * 3 - 1`, `i * 3 + 0`, `1 + i * 3` canonicalize alike (probe.py: lists unchanged).
- The image's z list has pk21 before pk11, its x list pk11 (the winner, second) before pk21: two different lists.
  So the image's case 3 was not the tree's three lines with another term order: its loop body made the +0 and
  +2 candidates in different orders (another line or index structure). Round 52's ring proof (L(d42), L(d47) <
  L(1129) < L(d33), L(d38) unreachable) is the same fact seen in the ids: it holds for every term order, since the
  nm candidates of the +0 list always come after the x line's (the nx line follows the x line).
- Round 50's 183 register hits need no re-scoring: none can have the image's lists.

**The trailing nop is not a difference**: dcp shows `+0x101f +0x101f nop` in both; c1ids compares the object's
function (with its padding byte) against the image's 4127 bytes.

Not done: the nz fmul of case 2 (tl:0x42fa3b, the region cut, round 52) and the frame slots, both waiting on the
case-3 structure. Next: find which loop-body structure makes the +0 list differ from the +2 list (candidates for
the original: the points read through one pointer per frame, `p = pk[a][b] + i * 3` with p[0..2]; a loop over the
packed arrays' own pointers), judged by pre2.py against the image's three lists before any id work.

## Round 52 (2026-12-15): d3anim_WriteVerts only (the SIB orders proved out of reach of ids; one schedule lever)

Exe and server image=equal; TL byte 8463/8493, drafts 30; no listed item fell. WriteVerts 1067 -> 1053 (dcp, at its
room 4128, size 4127 = the image's); c1ids 262 -> 249 differing instructions (1039 -> 1029 bytes), masked (frame
offsets [esp + X] masked) 37 -> 35. Commit 10efe1a9. Raw image (section bytes compared): headers 0, .text 12633,
.rdata 34, .data 0, .data1 0, .rsrc 0; total 12667, file sizes equal.

**The lever: D3ANIM_N without its outer paren.** A paren around a whole float expression is a no-code x87 node
(op 263) per normal line. c2sched trace: case 2's loop body is scheduled in 81-tuple regions (blocks 579 / 580 /
581 / 582 = 48 / 83 / 83 / 24 nodes) and the cut fell between the nz line's `mov [slot], edx` and its fild, so
the fild opened the last region and its fsub waited three cycles behind the integer reloads. Without the outer
paren (9 nodes fewer, 3 per case) the cut falls behind the fsub (582: 21 nodes): fild; fsub in place, bytes
1039 -> 1029. Left: the fmul (tl:0x42fa3b) one place late; region 582 now starts with the 263 of `((p)[i] -
128.0f)` and its fmul, and the reload `mov ebx, [diff]` (priority 360448) beats the fmul (319488): the cut must
fall two nodes later still, i.e. the original has two no-code nodes fewer in the nx / ny lines. Every other
spelling of the macro (no paren on wa / wb, the weight first, `(float)` casts, the constant first, `/ 127.5f`)
compiles to the same code; the remaining parens are needed by the expression. c2sched's C2DAG_CUT override does
not change this function's region lengths (C2DAG_TUP shows the hook runs; the blocks stay 48 / 83 / 83 / 24 for
every spec), so the cut was read from the traces, not patched.

**The 30 SIB orders: what ids can and cannot do** (proxy C2IDS_IDSHIFT / C2IDS_IDMAP, scratch r52):
- Uniform shifts of all optimizer ids: best masked 15 (k = 399, 403; k = 632..648: 16). A piece per case range
  (initial walk / case 3 / case 2 / case 1 / the final walk): the initial walk matters only mod 4.
- The best shift profile found (coordinate descent over pieces cut at every pair temporary): masked 8, with case
  3 at +419, the case-3 temporary bf0 alone +20 more, cases 2 and 1 at +399: case 3 byte in masked terms (the
  pk01 / pk20 product order included), case 1 byte, left case 2's three SIBs (tl:0x42f908, 0x42f9d9, 0x42f9ea) and
  the schedule. Non-monotone (a step down of 20 ids between case 3 and case 2): no source edit removes entries
  there. Monotone profiles (only entries added, at most 40 over the uniform part): best 14 (from 640: +12 at
  1277, +17 more from 127c).
- With IDMAP on top (single temporaries placed freely, residues kept) masked 5: only the schedule (4) and the
  trailing nop left. It needs L(d42), L(d47) < L(1129) < L(d33), L(d38) (case 2's ny line, the nm diffs against
  the y IV; L = id & 0x3ff after the shift) and exactly one of 11fa / 11ff below 1121 (case 2's z line).
- **Proof that no id shift reaches these three:** the image also needs L(a5e) < L(d42), L(d47) and L(a5e) <
  L(d33), L(d38) (case 3's x / nx lines; flipping them costs their two SIBs, tl:0x42f54a / 0x42f561). The
  temporaries are made in the order a5e, d33, d38 (+730), d42 (+10), d47, 1129 (+1009). L(d42) < L(d38) with d42
  ten ids after d38 needs the 0x400 wrap between them; then L(a5e) = L(d38) - 730 mod 1024 >= 284 > L(d42), so
  a5e < d42 fails, unless ~280 walk entries are added between a5e and d38 (or ~1000 between d38 and d42), inside
  one strength-reduction pass. Likewise 1121 (made 217 before 11fa, 11ff 5 after 11fa, 1264 / 1269 another 101
  after): 11fa < 1121 < 11ff is impossible, 11ff < 1121 < 11fa needs the wrap between 11fa and 11ff, which puts
  1264 / 1269 below 1121 (line 119 flips: tl:0x42fa2a / 0x42fa48). So the image's ids come from a different
  creation order of the difference temporaries (the nm differences d42 / d47 before the pk differences d33 /
  d38 against the case-3 x IV, and one of case 2's z-line differences on the other side of its IV), i.e. from
  another candidate-list order in the strength reducer, not from an id offset. Tested only for the tree's term
  orders; the round-50 per-line orders (r50 hits_v.txt, 183 with the image's base registers) were not re-scored
  under this criterion (next step: for each, the ranks of sub(s24d, X) / sub(s24b, X) against the x line's pk
  differences in `c1ids vn`).
- r51's relation list was partly wrong: its single-flip "wanted" relations for the pairs of one line (two
  differences against one IV) hide that the image wants them split (one IV-first, one difference-first); flip
  pairs of pairs together (scratch r52 pairs52.py / tgt.py).
- Ids can be moved in bulk: every ~5 statements in an `if (0)` block at the top add one 32-id block (5: +32, 15:
  +96, 30: +192); short dead statements without C1 temporaries (`k = k * k + k;`) add none. A `(float)( )` wrap
  of one pk * S product adds 3..11 walk entries spread over the case ranges (1 in the initial walk, more in its
  own case's passes), often with other code. Not used: no profile they give was better than masked 14.

Left (masked 35): the 30 SIBs above (creation order), the nz fmul (two no-code nodes), the trailing nop, and the
frame slots (~225 instructions differing only in [esp + X]; not fitted while the above can still move them).

## Round 51 (2026-12-14): d3anim_WriteVerts only (the SIB orders as residue relations; stopped early)

Stopped on request before any source change: WriteVerts stays at 1067 (c1ids 262 instructions, 1039 bytes, size
4127 = the image's); exe / server image=equal, TL as round 50. Committed: `C2IDS_IDSHIFT=LO:HI:DELTA,..` in
tools/c2dag/c2ids.c (every optimizer temporary id in [LO, HI) moved by DELTA in the sort-key hash only: a uniform
or piecewise shift of the ids, what `if (0)` blocks and walk entries do, without a source change).

**With frame offsets masked only 37 instructions differ** (round 50's 145 counted both sides and the stretches):
30 SIB orders, case 3's x line pk01 / pk20 (2), the normal line's `fsub; fmul` (tl:0x42fa35, 3), a trailing nop.
The SIB orders are the address adds `iv + diff` of phase 27dc5 (keys dump, `op 26e@L U: [k2 temp] [k2 temp]`, 36
pairs), ordered by `id & 0x3ff`. The wanted relations (per-temporary IDMAP flips, masked score): case 3 every
difference above its IV (a5e < d33..d47, bfe < ce6..d08, bf0 < d11..d2a); case 2 as now (1121 < 11fa..1269,
1129 < d33..d47 / 11e1, fe7 > 1272 / 1277 / 127c); case 1 1562 > 17c8, 165c > 171a / 171f, 1666 > 1272 / 1277 /
127c (ids of the current tree).
- A uniform shift of all optimizer ids (>= 0x560) by 640 makes case 3 byte in masked terms, the pk01 / pk20
  product order included (masked 37 -> 16); no uniform shift satisfies all 36 (best 31: case 1's 1666 sits 1012
  ids above 1272, so 1666 > 1272 needs R(1272) in a 12-wide window).
- Two pieces do, in the model: ids < bf0 (the case 3 x IV a5e) +418, the rest +406 (k = 418 only; 418 = 13 * 32
  + 2). Checked through the proxy (`C2IDS_IDSHIFT=560:bf0:1a2,bf0:100000:196`): masked 13, but the pk01 / pk20
  order and three case-1 `fadd [edx + edi]` sums (m->points, other temporaries) then fall the other way, so the
  product sums need their own relations in the model (not done).
- Left for the next round: add the product / points-sum pairs to the constraint set (scratch r51/cons.py, two.py),
  find the piecewise shift that satisfies all, then edits that give it (`if (0)` blocks = +32 uniform, walk
  entries between the temporaries' creations = the piece steps); then the fsub / fmul schedule and the frame slots.

## Round 50 (2026-12-14): d3anim_WriteVerts only (the slot loop settled; the case loops' base registers)

Exe and server image=equal; TL byte 8463/8493, drafts 30; no listed item fell. WriteVerts 3298 -> 1067 (dcp, at
its room 4128, size 4127 = the image's); c1ids 274 -> 262 differing instructions (bytes 3198 -> 1039). Commits
737bae5b, 428c91ac. Raw image (section bytes compared): headers 0, .text 12646, .rdata 34, .data 0, .data1 0,
.rsrc 0; total 12680 (round 47: 15423), file sizes equal.

**The slot loop (round 49's 8 instructions) is right in code; only frame slots differ there.** The image reads the
frame index through the slot register (`lea ecx,[esi-4]; mov eax,[ecx]`), loads n into ebp first and scales the
index in its own register (`lea eax,[eax+eax*2]; shl eax,6; lea ebx,[eax+edx]`). C2's IL (C2TRACE_IL) showed
ours already loads through the slot temporary (temp#553); the scheduler folded it to `[esi-4]` because the
scaled index was built in f1's register (`f1 = lea [x+x*2]`) and the load moved above the lea. The index keeps its
own register when it is a common subexpression of two uses: the first scale product reads the array itself and
the pointer is taken behind it (`sx1 = w * d->frames[sl->frame].scale.x; f1 = &d->frames[sl->frame];`, the same
for f2: with f1 alone f1 / f2 swap ebx / ebp). Marked as a fit in the source. Probes that gave the folded form:
`i = sl->frame`, the exe's `f2 = frames; f1 = &f2[..]`, `f1 = frames; f1 += ..`, int / char casts of the slot,
dead copies / stores, the assignment inside the first product (C1 splits it back); the slot read through
`&s->slots[j]` (index form) or a pointer IV of its own: 288..752. A read of the old f1 at the body's top
separates the index too (probe; no source reason).

**The case loops' base registers.** Case 3 walks the six packed arrays on three registers (x on pk11, y on
pk20 + 1, z on pk01 + 2, tl:0x42f186); ours had x pk21, y pk10, z pk20. c2base: the merge runs rounds y, z, x
(the +1 / +2 candidates in statement order, the +0 ones last); on equal counts each round's second candidate
wins and takes its line (variable differences, the preheader `sub`s) and its own array's other lines. The lists
follow the lines' term orders after C2's sort (through the pk loads' ids, set by the x line), and case 2's loop is
decided by the same ids (its own term order compiles alike). None of the 720 orders written alike gives the
image's three registers; per-line orders do (random sampling over the three lines, 8 hits in 1300, c2base 0.4 s a
compile), and a climb over single swaps restricted to those gave x pk00 pk21 pk01 pk11 pk10 pk20, y pk20 pk01
pk00 pk10 pk11 pk21, z pk21 pk10 pk11 pk20 pk00 pk01: the image's preheader in case 3 and 1039 differing bytes
(3162 with the alike order). Unconstrained climbs over the per-line orders (masked frame offsets as the measure)
reach fewer masked differences (86 against 106) but keep the wrong registers: not taken.

**Left (c1ids --show, frame offsets masked: 145 instruction lines):**
- ~27 SIB operand orders `[diff + iv]` (image) against ours `[iv + diff]`, in all three cases, and 3 `fadd
  [ebx+edx]` alike: the larger hash first (an id decision). The id oracle (`--greedy --joint --passes 2`, 679
  candidates) gets 262 -> 255 only (bfe +2); dead `if (0)` blocks in front (0..47) never flip them and change the
  product orders (size 4131 / 4096 between 4 and 35 blocks). Not solved.
- case 3's x line reads pk01 / pk20 in the other order (`[esi-2]` / `[ecx-1]`) and two preheader `sub`s sit in
  another order: product / evaluation order (ids).
- three normal lines (tl:0x42fa35 and its two siblings): the image computes the first `fild; fsub; fmul` before
  loading the second difference register, ours loads first: list scheduling behind the same register / frame
  choices; and the copy loops' `mov ebx,[ebx]; mov [eax-0x14],ebx` order (3).
- `add esi, 3` (tl:0x42fb09, round 49's item): gone with the new term orders (case 2 now steps esi, ecx, edi as
  the image: the increments follow the survivors' creation order, i.e. the same ids).
- frame slots (~130 instructions differing only in [esp + X]): c2frame lists ~36 slots, many on equal densities
  (2750 x 5, 1500 x 6, 1000 x 8: the unstable sort); the counts still move with every code change above, so no fit
  was tried.

## Round 49 (2026-12-14): d3anim_WriteVerts only (the slot loop's base found; case 3's term order)

Exe and server image=equal; TL byte 8463/8493, drafts 30; no listed item fell. WriteVerts 3818 -> 3298 (dcp,
at its room 4128; c1ids score 372 -> 274 differing instructions, size 4127 = the image's). Commits 55f8ce12,
f84d4652.

**The slot loop's base (round 15 / 42 / 48's ~1600 bytes): a user pointer at nextFrame, not a use count.** Round
48's proof stands (no source gives nextFrame the counts against the weight's 14), but the counts are not the
only way: the slot walk written as d3_InitSurf's (src/tl/d3_engine.c, byte in exe and TL)
`for (j = 0, t = &s->slots[0].nextFrame; j < 3; j++, t += sizeof(D3ANIMSLOT) / sizeof(int))` with every slot
access through `((D3ANIMSLOT *)(t - 1))` (a macro sl, ours) gives esi = t exactly (tl:0x42ee6a, fields at [esi +
0x64] / [esi + 0x3c], the slot `lea [esi - 4]` twice). c2base still shows the weight temporary winning the merge
(t7c8 #3c n=18) and the user variable t deferred (CAND ta n=2, not rewritten: a user variable is never rewritten
onto a temporary); the field temporaries are re-expressed on t later (the same happens to a `D3ANIMSLOT *sl`
stepped with sl++, which is why those forms base at +0). Probes: a slot local `sl = (D3ANIMSLOT *)(t - 1)` for
all accesses gives the weight base back (3816); t without j (`t < &s->slots[3].nextFrame`) 3793 and +32 bytes;
nextFrame read as `*t` with a slot local 3882; the spellings `(t + -1)`, `&t[-1]`, `(char *)t - 4` are one code.
- Probes that do not count: a float copy `wt = sl->weight` (uses drop to 2-3, but wt lives on the x87 stack:
  `fld st(0)` 12 times, not the image's 13 reloads); `if (0) {..nextFrame..}` and `if (x == x)` (folded by C1:
  no uses); `sl->nextFrame = sl->nextFrame` (+1 use, a store). Index and pointer forms of one field ARE separate
  candidates (`s->slots[j].weight` beside `sl->weight`: two temps, the pointer-derived group listed first), but
  with two forms the weight's 13 reads still cannot be split below the other members' total (worked out: nextFrame
  needs >= 3 reads).
- Left in the slot loop (8 instructions, tl:0x42ee97..0x42eebc): the image reads the frame index through the slot
  register (`lea ecx, [esi - 4]; mov eax, [ecx]`, ecx pushed for d3anim_BlendWeights) and loads n into ebp first;
  ours folds the read to `mov ebx, [esi - 4]`. c2base: the frame read and the call argument are one temporary
  (26f t #4, 3 uses) in both; ours re-expresses each use on t (the load folds), the image keeps one value. Not a
  priority (hksweep over 12 locals x {-60,-20,20,60}: all 53), not the k spelling (5 forms), not a slot local for
  the read / call (3 placements: 56).

**Case 3's term order.** All 720 orders of the six pk * S products, written alike in the x / y / z lines, scored
by c1ids (instructions): pk00, pk11, pk21, pk20, pk10, pk01 gives 274 (plain order 372) and the image's size 4127
(the plain order is 4 bytes over, 4144 room-wise); 416 of the 720 give size 4127. The image's products (x: S23,
S10, S00, S03, S20, S13; y: S01, S04, S24, S11, S14, S21; z: S02, S25, S12, S15, S22, S05, tl:0x42f2d3..) are a
C2 sort, so the source order acts only through ids; x line alone (720 more) best 250 at size 4131 or 270 at 4127.
Id oracle (`--greedy --joint --passes 3`, 673 candidates): 372 -> 353 only; `--deltas wide --lines` on the x line:
-1 at best. So the case loops' SIB operand orders ([edi + edx] against [edx + edi], ~40 sites) and the preheader
differences are not single-id decisions: they hang on the IV structure of the case loops (which pk differences the
THIRD path makes; case 3's preheader tl:0x42f186).

**What is left** (c1ids --show, 274 instructions): 136 are frame slots only (the temporaries' and locals' [esp +
X]: c2frame lists ~130 symbols, most counts 2..11, unstable sort; to be done after the code settles, since every
code change moves the counts), the rest: the slot loop's 8 (above), the case 3 / case 2 preheaders (the IV
difference temporaries' order, tl:0x42f1bd..0x42f240, tl:0x42f726), ~40 SIB orders, one fsub / fmul pair
(tl:0x42fa35) and one `add esi, 3` (tl:0x42fb09) placement. Raw image: WriteVerts is back at its room, so the
layout is round 47's.

## Round 48 (2026-12-14): d3anim_WriteVerts only (the slot loop's base, the case loops' term orders)

Exe and server image=equal; TL byte 8463/8493, drafts 30, none off its room (no `grow`); no listed item fell. No
source change was committed: WriteVerts stays at 3818 (dcp try control 3814). The raw image is round 47's
(no TL code changed): headers 0, .text 15389, .rdata 34, .data 0, .data1 0, .rsrc 0; total 15423. Committed:
the c2base probe (`INC-FLAG28` on LEADER lines, env `C2BASE_FORCE=OFF`) and the merge rule's rest in
notes/vc6-matching.md.

**The slot loop's base is worth ~1600 bytes and has no source form found.** The image keeps
esi = s + 0x32c (`&slots[j].nextFrame`) and reads data [esi + 0x64], weight [esi + 0x3c] (13 times), sl as
`lea [esi - 4]` (twice), the frame through sl (`mov eax,[ecx]`). Ours keeps weight (s + 0x368).
- Probe: with `C2BASE_FORCE=32c` (nextFrame wins every compare, no source change) the function goes from 3702 to
  2103 differing bytes (c1ids score; size 4131 against the image's 4127) and the slot loop from 26 to 8
  instructions (masked frame offsets). Left there: the frame index read `mov ebx,[esi - 4]` (ours, folded) against
  `mov eax,[ecx]` through the materialised sl, and n loaded into ebp before it (image). So the current source shape
  is the right one under that base (every other access form tried below is 2111..3684 under the same force).
- Why the walk cannot give it (FUN_107518f3, read this round, see vc6-matching.md): the family is {data #390,
  nextFrame #32c, weight #368, sl #328}, all constant differences (no THIRD path), no member is a user variable
  (no local_2c), no increment carries local_28 (INC-FLAG28 never printed in d2 / d3_anim / d3_fl / d3_io_t), no
  veto fired. So nextFrame must win by counts: uses(nextFrame) >= the leader it meets, with the leader having
  absorbed whatever came before it in the list (forward order of last occurrence). weight is read 13 times in the
  image itself (12 products + the test; float loads are not CSEd, so the source has at least these 13 reads):
  uses 14 with the increment. nextFrame is read once in the image; source reads of it are int loads (CSEd later),
  so every read the source makes counts. The most a plausible source gives it is 13: all twelve f2 reads as
  `fr[sl->nextFrame].f` (6 products, packed, normals, 4 radius reads of the nested max) with the frames pointer
  cached (`fr = sl->data->frames`, data then 3 uses); without the cache every such read is a data use too and data
  (>= nextFrame + 2) wins. 13 < 14, and in every form data's last use (the cache or a frames read) lands it
  between weight and nextFrame in the list, so weight meets nextFrame with 16..19.
- Sweeps (c2base walk per variant): 81 access forms (products / packed+normals / radius / f1 each through the f2
  pointer, `fr[..]` or `sl->data->frames[..]`): final base weight (54) or data (27), never nextFrame; 64 loop
  templates (test order, continue, k by if / else, a frames local, f2 before the f1 products, weight first or
  last in the products): all weight; the stepped `sl++` forms (three): no field candidates at all (base = sl,
  fields at [sl + k]). Weight through `float *wp = &sl->weight` does make nextFrame win (weight's temporary 2 uses:
  WA_rrr_p L32c:17), which confirms the count mechanism, but wp stays a register (`fmul [ebx]`), not the image's
  `fld [esi + 0x3c]`.
- What could still change it (not found): a source with a 14th nextFrame read (or one weight read fewer) that
  leaves no code, with data's last use behind nextFrame's; or a slot struct / loop the TL's headers do not show.

**The case loops (term orders, ids).** pk[a][b] pieces take ids by first use in the case-3 x line; the y / z
lines' orders decide the IV walks. All 720 z-line orders: the image's case-3 preheader loads (edx = [esp + 0x70],
edi = [esp + 0x78], eax = [esp + 0x7c], esi = edx + 2) never. All 720 orders written alike in the three lines: 8 give
the image's three IV bases; the best, pk00, pk10, pk11, pk01, pk20, pk21 in every line: dcp try 3814 -> 3783
(not applied: no reason in the source for that order, and it moves case 2 off). With it, case 3's remaining
differences are the SIB operand orders ([idx + pk] against ours [pk + idx], ids) and one y / z byte-read order;
dead-block id shifts on top (`if (0) { k = k * k + k; }` x 1..40) move case 3 to 23 at 13..21 but case 2 off.

## Round 47 (2026-12-14): d2_LoadBank's frame (sizes[32]); probes and sweeps over the register / scheduling drafts

Exe and server image=equal; TL byte 8463 (no new byte item), drafts 30, none off its room; no listed item fell.
No draft became byte this round. The raw image and the ICF state: see the end of this section.

**Committed:**
- d2_LoadBank 88 -> 78 (frame 0x23c -> 0x238 = the image's): `int sizes[32]` for `sizes[33]`. desc and sizes
  sit at our offsets in the image (tl:0x469fc8 `lea [esp + 0x6c]`, tl:0x469f19 `lea [esp + 0xc8]`) and name
  directly behind 32 dwords (tl:0x46a49e `lea [esp + 0x14c]`; ours had 0x150), so the arrays were 4 bytes too
  large, not a scalar slot too many. Left: the scalar slots' packing (image: maxh shares k's slot, mixed in the
  third slot, b in the seventh; ours maxh with m, mixed with y; c2frame --names gives ours, the image's needs a
  slot mapping with the esp depth tracked through the call pushes).
- tools/search/climb.py: operator `shiftmul` (`x *= 2^k` <-> `x <<= k`, `a * 2^k` <-> `(a << k)`: round 46's
  MakeSurface lever) and `stepjoin` widened to any plain assignment after a braceless if / else (round 46's
  CreditListWindow lever: a second definition in a cross-jumped arm). Run over all 30 drafts (`--ops
  shiftmul,stepjoin,arms --rounds 1`): no improvement (d3fl_BuildLayers 1679 -> 1673 by botharms, not applied).

**Probes and sweeps (none gave a source form):**

| function | probe | result | what it says |
|---|---|---|---|
| d2_CreateWindow | hksweep pairs of 11 names x {-60, -20, 20, 60} | 45 -> 35 at best (`_w:20` + anything) | no pair beyond round 44's single; the rest is i / j |
| d2_CreateWindow | without the OURS-SIZE `&i` block (944) + `--climb` | 49 -> 28 (`_j:-80,_w:80`) | the image's i is ONE split candidate with the scan's j (eax in the scan, the slot [esp + 0x10] in the middle, edi at the end): j's priority must fall by ~80. i separate / unsigned / short, `win = &tbl[i]`, a for-break scan with `i = j < 0x60 ? j : -1`, the last stores' order: 729..744 (fallback measure), none better |
| sv_TabButtonRow | pairs of 13 names (OURS-SIZE form) | 51 -> 28 (`_wmax:-20,_x:20`) | the OURS-SIZE centring hides the image's two arms |
| sv_TabButtonRow | the exe's two-arm centring (+16 bytes) | control 29, pairs 23 (`_row:-20..-40`), climb 23 | the remainder is wmax's entry piece in ecx (round 11), not a priority; eight source forms of the arms / loop all +16 |
| sv_ButtonRow | pairs of 13 names x {-40, 40} | 29, nothing moves it | as TabButtonRow |
| d3s_MeshFromMap | pairs of 14 names x {-40, 40} | 33, nothing moves it | scratch allocator (round 42) |
| d3s_ShadowTriangle, d3s_TerrainShadowMesh, d2_PlanTiles | pairs of 13..14 names x {-40, 40} | 22, 25, 5: nothing moves them | not priorities |
| d3sm_ShadowCB | nine solid forms (hkdiff) | 38; `solid = 1` before an inverted test 35 but another branch | `_solid:20` (32) still has no source form; at 32 the SIB orders (ids) remain |
| d8_CreateDevice | `ad = &d8_Adapters[adapter]` in both arms, the later reads through ad or not (6 forms) | 523..857 (hkdiff 156..227 against 154) | the pointer forms lose the size (992..1024) |

**Hand forms tried (dcp try; all = control or worse):** d2_ReadBmpPixels: 26 casts / spellings of the colour-key
sum, its operand orders (the walk enters p[2], p[1], p[0] whatever the source order: C1 sorts the sum), an int
sum local, `(p + 1)[1]`, ternaries, `!= 0` (18, another branch); the swap loop through `p = buf` (207). Its need
(`need --pairs`): add(p,#1) residue 3 with add(p,#2) not 3, i.e. +2 (mod 4) between p[2]'s first entry and
p[1]'s, where the walk holds only p[2]'s adr / ld / cvt: no source spelling reaches inside it.
d3_GetBoxVerts (the TL's definition is the FIRST in src/d3_vtx.c, under `#ifdef DCP_TARGET_tl`): all 384
orders x parentheses of the e[1] sum: 15 (an id question; oracle --all: none). d3sky_DrawLayer: dx / dy through
int locals, assignments inside the expressions, `(float)` casts, sy before Lock: 10 or much worse.
d3fl_Prepare: 64 combinations of the head's subtractions assigned inside the first products, cam inside its
first use, `n = 0` at four places: 21 or 115+. d2_DrawWindowText: the hit test's three sums in both orders (16):
7 (scratch registers). ai_ShowBldCarts: the button id through a local k (three placements), inside the index:
593+. d3iot_ExpandVerts: cnt and refs one variable (30; through r: 12), declaration orders (no effect: the
frame list is by size and count).

**State at the end:** every draft at its room (no `grow` in `dcp list tl --state draft`), so no layout shift:
**the raw image (section bytes compared) is headers 0, .text 15389, .rdata 34, .data 0, .data1 0, .rsrc 0; total
15423** (round 46: 15433; file sizes equal, 2494464): LoadBank's 10 bytes. No function changed size, so
tl_fit_state.txt (62 / 64) holds unchanged.

## Round 46 (2026-12-14): DrawTextLine, DrawSlider, CreditListWindow, QueueShape, MakeSurface byte; every draft at its room

Exe and server image=equal; TL byte 8458 -> 8463, drafts 35 -> 30; no listed item fell. **No draft is off its room
any more** (`dcp list tl --state draft` shows no `grow`), so the layout shift is gone: **the raw image (section
bytes compared) is headers 0, .text 15399, .rdata 34, .data 0, .data1 0, .rsrc 0; total 15433** (file sizes equal, 2494464) (round 43:
1742323, the shift). That is the drafts' own bytes plus the two library ICF groups ((3, 0) NeighborInfo /
D3DXCOLOR and (5, 1) the cd3dxcodec destructors: .rdata 34, .text ~3198 of round 42's table); the 30 drafts' dcp
differing counts add up to 13361 (dcp's positional count over each room, relocation fields masked; the raw
.text count is not the same measure). tl_fit_state.txt is unchanged (no fold group's member changed size).

**Committed:**
- d2_DrawTextLine byte, size 1536 -> 1488 = room (0a9e93f4): the per-piece resets `skip = 0; glyph = -1;` stand
  BEHIND the start computation. The hint was at the segment loop's head: the image reads text[0] into al and the
  scheduler puts the two stores around the compare (`mov al, [edi + tbl]; mov [esp + 0x58], 0; cmp al, 0x24;
  mov [esp + 0x60], -1`, tl:0x45ee17), ours compared memory (`cmp byte [ecx + tbl], 0x24`) with the stores in
  front. With the stores first, the segment offset j * 0x10c had savings 0 in the 7th allocation pass and lived
  in memory (c2trace: k#338#4 `memory: savings 0 < 1`; `C2SAVQ=178:2` alone gave hkdiff 227 -> 75, `C2HACK=_i:80`
  227 -> 64: both were symptoms). Not id-decided (oracle, temps and `--all`: no move changes anything). The
  segment-pointer form of round 44 (room at 1034) is not needed.
- d2_DrawSlider byte (089a42e4): `(int)((float)(pos1 / spr1->w) + 1.0f)` in the first pos1 arm's tile count and
  `n = (int)((float)(flen / spr1->w) + 1.0f)`. Reasoning over the relations (not need's single sets): any +2 (mod
  4) of the walk between w->x's first entry (rank 41) and spr3->h's (rank 76), or between spr1->h's and w->y's,
  satisfies all six. `(float)(a / b)` adds one conversion entry and no code; `c1ids.py solve --edits` measured 20
  such wraps in 15 s: `hx3 + nx` and `hx4 + nx` byte (one pos1 arm each; the cast on all tile counts is not).
- ai_CreditListWindow byte (55d1b786): the count's text as an else-if chain with `full = 0` in both last arms.
  hksweep (single names, deltas +-20 / 60) found `_full:20` (16 is not enough) as the image's whole skeleton;
  the second definition in another block lifts full's priority (the cross-jump rule of round 30). The exe stays
  equal with it (shared src/lc.c).
- d2_QueueShape byte (43725837): `q->v[1].u = (uw = (double)wf / (float)tw) + s->coords->u + du;` (climb.py, round
  1, operator inexpr): the IL tuple the 81-tuple scheduler region missed (round 41's c2sched finding).
- d2_MakeSurface byte (d1aff014): `th <<= 1` for th's doubling (tw's stays `tw *= 2`). Round 4's tie (tw and th
  at priority 70, th won by the def-walk key); hksweep found `_tw:20` = 0 (the whole skeleton); of 18 forms only
  th's shift spelling breaks the tie for tw (self-assignments and dead blocks change nothing: they do not count).

**The classification of the 31 drafts** (as at the classification; d2_MakeSurface since made byte) (oracle: `c1ids.py oracle --greedy --joint --passes 3`, optimizer temps
moved +1..+3; `--all` (locals, globals) for the eight smallest; priority: `hksweep.py` single names x {-60, -20,
20, 60} on the hkdiff skeleton; the differing count is dcp's):

| function | differing | oracle (diff ins: base -> greedy) | priority probe (hkdiff) | class | what it needs |
|---|---|---|---|---|---|
| d3anim_WriteVerts | 3818 | 395 -> 386 (2 temps, 2 passes) | - | structural | the slot loop's base (nextFrame family, round 15/42) and the S / B slots |
| d3fl_PrepareWater | 2845 | 381 -> 359 (7eb: map + 0xc, r3 -> 0) | 244, no single name moves it | structural + 1 residue | the slot numbering of the first 0xe00 bytes (round 42) |
| d3fl_BuildLayers | 1679 | 68 -> 68 | 45, none | structural | round 41's (the loop step's region) |
| ai_AlchemistCandidates | 1194 | 112 -> 112 | 111, none | structural | the y family's base (c2base, round 42) |
| d2_CreateWindow | 718 | 51 -> 51 | 45 -> 35 (`_w:60` / `_h:-60`) | register priority (partial) | i / j one candidate (round 44); the store order h first also gives 35 (all 120 orders: 35 at best) |
| d8_CreateDevice | 517 | 142 -> 142 | 154, none single | register priority (pair) | `ad` pointer form + `_ad:100,_sel:-30` (round 42) |
| d2_RedrawView | 500 | 94 -> 86 (1fd, bytes worse) | 117, none | structural | the caption's cmode (round 35) |
| d8_EnumAdapters | 388 | 38 -> 38 | 20, none | structural | the D16 keep block laid out before the remove block (round 44) |
| d3s_MeshFromMap | 363 | 31 -> 31 | 33, none | register / scheduling | the prologue's scratch registers (rect[2] a CSE piece) |
| sv_ButtonRow | 296 | 30 -> 30 | 29, none | register (neighbour) | wmax's entry piece in ecx (round 11) |
| sv_TabButtonRow | 244 | 53 -> 53 | 51 -> 39 (`_wmax:-20`, `_step:20`) | register priority (partial) | as sv_ButtonRow; the OURS-SIZE centring |
| init_SetDetailLevel | 154 | 14 -> 14 (also `--all`) | 11, none | structural | round 44's tries |
| d3s_ShadowTriangle | 126 | 22 -> 22 | 22, none | register | the corner arms (round 44) |
| d3sm_ShadowCB | 99 | 31 -> 30 (4bb) | 38 -> 32 (`_solid:20`) | windows + register | round 45: SIB windows, solid's register, two scheduling spots |
| d2_LoadBank | 88 | 79 -> 79 | 2, none | frame | one dword more in the frame (0x23c against 0x238), the slots' packing |
| d3anim_GetMesh | 70 | 8 -> 8 (also `--all`) | 6, none | structural | block layout of the early exits (the je targets differ) |
| d3_CornerCB | 56 | 17 -> 9 (2d4, 30c, 359) | 13, none | ids (partial) | three residues (SIB orders of m + 0x27c / 0x28c and p + 4); no neutral edit among 196 generated |
| d3s_TerrainShadowMesh | 53 | 32 -> 32 | 25, none | register | - |
| d3sm_Build | 24 | 6 -> 6 (also `--all`) | 0, none | operand order (not ids) | `fld [ebp + 0xc]; fadd [local]` for ours `fld [local]; fadd [param]` (three float sums) |
| d2_MakeSurface | 23 | 40 -> 40 | 40 -> 0 (`_tw:20`) | register priority | **byte** (th <<= 1) |
| d3fl_Prepare | 21 | 4 -> 4 (also `--all`) | 4, none | scheduling | `push edi; n = 0` one product later (round 41) |
| ai_ShowBldCarts | 21 | 6 -> 6 (also `--all`) | 6, none | register + scheduling | the global store before the `shl`, the copy in ecx (tl:0x59888d) |
| d3_GetBoxVerts | 15 | 8 -> 8 (also `--all`) | 4, none | scheduling + operand order | a lea one later; a product pair's order |
| d2_ReadBmpPixels | 15 | 3 -> 0 (13d: p + 1, r1 -> 3) | - | **ids** | p + 1's rank +2 against p + 2's (s, t) in {(0, 2), (1, 1), (3, 3)}: no neutral edit (21 hand edits, 140 generated) |
| d2_PlanTiles | 14 | 5 -> 5 (also `--all`) | 5, none | register | the rep movsd count through eax (a CSE kept) |
| d3iot_ExpandVerts | 12 | 12 -> 12 | 0, none | frame slots | the slot numbering ([esp + 0x38] for [esp + 0x24]) |
| d3sky_DrawLayer | 10 | 2 -> 2 (also `--all`) | 2, none | scheduling | the top load one store later (round 45) |
| d2_DrawWindowText | 7 | 50 -> 50 (no move) | - | register / scheduling | round 45 |
| d3anim_CalculateAnimNormals | 6 | 6 -> 6 | 6, none | window | the IV temp 0x807 at 0x800: -7, or +25 with one block less (C1: 30 blocks, `c2ids --acct`) |
| d2_OpenForm | 4 | 4 -> 4 | - | windows | round 12's two exclusive windows |
| cm_RunCouncilSession | 4 | 2 -> 2 (no move) | - | scheduling | a load scheduled earlier (round 45) |

**What carried this round** (notes/vc6-matching.md, round 46): (1) the first differing instruction's
neighbourhood shows the statement order the scheduler had: two stores interleaved with a compare that loads into
a register (DrawTextLine); (2) a single-name priority sweep (hksweep) finds the one name whose priority decides a
whole skeleton (CreditListWindow, MakeSurface); a second definition in a cross-jumped arm gives it; (3) climb.py's round 1
over the small drafts (QueueShape); (4) for id-decided drafts, the relations solved over the walk's segments, and
the `(float)` wrap family (DrawSlider). The oracle confirms that only d2_ReadBmpPixels and d3_CornerCB (partly)
of the small drafts are residue-decided; most are register, scheduling or structural.

**Tools:** c1ids.py `solve` finds a constrained temporary again as the same occurrence of its expression text (a
pointer reassigned gave two `add(p,#4)` entries; the first was taken, every mutant measured -127: d3_CornerCB),
and `extra_mutants` generates the `(float)(a / b)` wraps (`fwrap@LINE`).

## Round 45 (2026-12-14): tools/c1ids, the id oracle; d3iot_LoadBGF byte, d2_DrawSlider back at its room

Exe and server image=equal; TL byte 8457 -> 8458, drafts 36 -> 35; no listed item fell. Off its room still:
d2_DrawTextLine 1536 (room 1488); d2_DrawSlider is back at 4704 = room. icfsim after tl_link.py: predicted 64 =
link.log 64, 62 of 64 groups `same`, survivors wanted 62 / 77, the same two library groups differ ((3, 0)
NeighborInfo / D3DXCOLOR, (5, 1) the cd3dxcodec destructors): tl_fit_state.txt holds.

**The tool** (tools/c1ids/README.md): the c2ids proxy hooks C2's sort-key hash (C2IDS_IDMAP), so a compile shows
the code the function would have with other ids for chosen symbols; `oracle` moves each candidate (+1..+3 for
residues, `wide` for windows), `--greedy --joint` joins the moves; `need --pairs` gives the allowed residues and
pairwise relations; `solve` measures single edits (climb.py's operators, hand edits) by the shift they give the
constrained temporaries and whether they change the code otherwise, and combines the neutral ones. climb.py got
`--c1ids-rel` (the relations as its first score).

**What the oracle says about the drafts:**

| function | before | id-decided? | what it needs | result |
|---|---|---|---|---|
| d2_DrawSlider | 2257 (4688) | all of it: byte under 5 moved residues | relations (tree ids now): 669 = 1, 67d > 702, 715 > 68c, 68c >= 690, 696 <= 6cf, 6cf < 3 | 554 at size 4704 (room) |
| d3iot_LoadBGF | 1 | yes | the offset IV temp 0x81d at 0x800..0x80c | byte |
| d3anim_CalculateAnimNormals | 6 | yes | the IV temp `i * 0xc0` (0x807) at exactly 0x800 (hash 0) | open: every neutral edit shifts up (+1..+154), none down; -7 or +25 with one id block less |
| d2_OpenForm | 4 | partly: 2 of 4 by d2_Objs_ptr's hash (+-352..992, not reachable) | the two temp windows of round 12 (exclusive) | open |
| d3sm_ShadowCB | 99 | 5 bytes (SIB sites; the k6/iv temp 7b6 +128..+480 -3 alone) | the rest is solid's register (cl) and two scheduling spots | open |
| d3sky_DrawLayer | 10 | no (no single / joint move changes it) | a store one instruction later: scheduling | - |
| cm_RunCouncilSession | 4 | no | a load scheduled earlier | - |
| d2_DrawWindowText | 7 | no residue move (wide not run: 6080 bytes, slow) | an ecx / edx pick and a load order | - |
| d3anim_WriteVerts | 3818 | not run (the base / slot causes dominate) | the product order hangs on local ids (S's fields), --all | - |

**Committed:**
- tools/c1ids + DrawSlider (73a0ba7a): `x = w->x;` before the three `w->x` clip / hit tests (first SetClipRect, the
  fill arm's SetClipRect, the arrows' hit test) and `if ((flen = (float)len) - pos1 > 0.0f && ..)` (the exe's has
  `(d = flen - pos1) > 0.0f` there). 2257 -> 554, size 4688 -> 4704 = room: the greyed arm head (+0x942) is the
  image's. Left: B (spr1->w first entry 67d must outrank spr3->w's 702: 67d needs r3, the segment between w->x's and
  spr1->w's first entries needs +2 entries) and the w->y / w->h pair (6cf = 2). No neutral edit found for them:
  the 1109 generated single edits give 18 neutral ones (loop counter names +6 behind rank 140, `x = w->x` at other
  places +2), the hand edits of the segment (double literals, `> 0`, `(float)spr1->w`, `flen = len`, the clip sum's
  order, `range == 0` for `max == min`) are code changes or shift nothing. climb.py --c1ids-rel reaches every
  relation only with code changes (4476 differing).
- d3iot_LoadBGF byte (4f70cc67): the weld renumbering reads `vi = desc.polys[k].v[n]` once (every optimizer id
  -32, measured) and the material assignment loop counts with k (+4 value numbers): the offset temp lands at 0x801.
  23 other byte combinations exist (any +3..+15 edit with the vi read).

## Round 44 (2026-12-14): d2_CreateWindow; the sub-operand order is a residue of the value-numbering walk

Exe and server image=equal; TL byte 8457 (no new byte item), drafts 36; no listed item fell. Off their rooms
still: d2_DrawSlider 4688 (room 4704), d2_DrawTextLine 1536 (room 1488). icfsim after tl_link.py: 62 of 64 groups
`same` (the tl_fit_state.txt state holds).

**Committed:**
- d2_CreateWindow 850 -> 718, size 960 = room (369648f2): the free-slot scan is `i = -1; for (j ..) if (!active)
  { i = j; break; } if (i == -1) return -1;`: on the exhausted path i is the constant -1 and VC6 threads the test
  into the image's direct `return -1` (tl:0x461fad); the index stored at tl:0x461fbb. The OURS-SIZE
  `if (0) d2_GetObjPicSize(0, &i, 0)` now takes &i (without it 944). Left: i and j are one allocator candidate
  (the image has j in eax in the scan and i in its slot / edi from tl:0x462270 on) and the field stores' scratch
  registers. Not applied: the store order x, h, w, y, flags (231 in dcp try, but no reason for that order in the
  source; skeleton hkdiff 35 against 45). Without result: i / j use-site swaps (768), `if (0)` / self-assignments
  of 10 variables at 60 places (1201), i / j types (75), `C2HACK=_i` (i and j are one candidate).

**DrawSlider: the cause measured, no source form found.** A probe confirmed that the operands of a SUBTRACTION are
ordered like a commutative sum's (notes/vc6-matching.md, the hash section): the subtrahend of `(spr3->h -
spr0->h) / 2` is loaded first exactly when its address temporary's `id & 3` is larger. The image needs four such
residue relations at once (c2ids --vn; ids in ours today): A `r(spr0 + 6) > r(spr3 + 6)` (the greyed arm), B
`r(spr1 + 2) > r(spr3 + 2)` (the vertical loops), C `r(w + 0x10) >= 1` (`spr0->w + w->x + len` puts w->x before
len, key 0x101e0), D `r(w + 0x1c) > r(w + 0x14)` (`w->h - spr0->h + w->y`); ours satisfies none. A beam walk
over the climb mutants scored by A..D (scratch vwalk.py, 147 single and 1170 double mutants) found three of four
only with a float local for spr0->w and a counter change (code distance 570+ of the listing), never four; the
2048 loop-counter (k / i) combinations and 504 unused declarations change no residue the right way.

**DrawTextLine: not applied.** A segment pointer `t = &d2_TextSegs_tbl[j]` for every field access gives the room
(1488) and 1034, but the image indexes the table in the segment loop (`xor edi, edi; mov al, [edi +
d2_TextSegs_tbl]`, the head) where the pointer form holds `d2_TextSegs_tbl + 0x108` in edi: not the image's code.
Also size 1488 in the sweep: the saved flags inlined (1391), `start = (signed char)saved & 8 ? 1 : 0` (1003 at
1504).

**Tried, without result:** init_SetDetailLevel (154): `set` defaulted before the size test (three orders),
`int set` (89 but the dword compares, as noted before), the size test's arm written out as its own block, a
switch, a goto into the set-2 arm: one code or worse. d3s_ShadowTriangle (126): 20 orders of the three corner arms'
assignments (`d = l = t` etc.): one code. d8_EnumAdapters (388): the image lays out the D16 keep block BEFORE the
remove block (tl:0x418481 keep, tl:0x41849a remove); the negated condition, `!(..)`, an else-if with `<` / `&&`,
nested ifs, the outer test negated with `continue`: one code (all the same graph); two keep copies 442..478.

## Round 43 (2026-12-14): real causes applied with the sizes off (the new policy); the layout cost

Policy of this round (the user's): a real cause (the image's code at its site) is applied even when the function's
size leaves its room; the OURS-SIZE padding forms are scaffolding and go. Exe and server image=equal; TL byte 8457
(no new byte item), drafts 36; no listed item fell.

**Committed:**
- d2_DrawSlider 2275 -> 2257, size 4704 -> 4688 (8731fae2): the vertical loops' y is `(int)((w->h - pos -
  spr0->h) + (spr1->h * k + w->y))`, the image's `fild; fsub; fisub; fiadd` (tl:0x45c3bb); round 35's OURS-SIZE
  `w = w;` dropped (it no longer changes the code). Left: the image evaluates the SUBTRAHEND of `(spr3->h -
  spr0->h) / 2` (the arrows, both arms) and of `(spr3->w - spr1->w) / 2` (the vertical loops) first: spr0->h is
  loaded by the rover into eax and evicted to ecx when spr3->h needs eax for the division (the greyed arm's `mov
  ecx, eax`, tl:0x45bbfd); the plain arm loads spr0->h into ecx first. So the arms start differently and only the
  `push 0` is head-merged (tl:0x45bbea); ours loads the minuend first, both arms start `xor ecx, ecx; mov cx,
  [ebp + 6]` and VC6 hoists that above the test. c2scr shows it at the tuple level (ours t25a spr3->h pref eax
  before t24d spr0->h). Tried, all one code (2245 in dcp try): 13 spellings of the sum (`w->y + ..`, casts `(int)`,
  `(signed)`, `(unsigned short)`, `(long)`, `+ 0`, `* 1`, `-spr0->h + spr3->h`, parenthesised operands), the 24 x 2
  declaration orders of spr0 / spr1 / spr3 / spr6, `v = v;` / `if (0) v = 0;` for 32 locals before the greyed
  test and at each arm's top (193), 1..32 `k = k * k + k;` / 1..8 `n = ..` in an `if (0)` block at the top, the 18
  orders of the right arrow's `spr0->w + w->x + len`. `-(spr0->h - spr3->h) / 2 + w->y` (not the image's
  arithmetic: it computes the other difference and subtracts) does load spr0->h first and gives 1753 at size 4704:
  the greyed head (push 0, the eviction) is then the image's, which confirms the cause.
- d2_DrawTextLine 1326 -> 1114, size 1488 -> 1536 (a90af832): the text loops read `d2_TextSegs_tbl[j].text[i]`
  and test `i < (int)strlen(..)` each pass, SIGNED (the image's `test ecx, ecx; jle` pre-test, tl:0x45f032, and
  `cmp ebp, ecx; jl`, tl:0x45f0c4; the unsigned form gave `jb` and no pre-test, 1520); draw takes an int glyph
  (`int (*)(int, int, D2SURF *, D2BANK *, int)`, no casts at the assignments): the image zero-extends c for draw
  too (tl:0x45f102 `and esi, 0xff`, tl:0x45f12e `push esi`). Round 35's OURS-SIZE s / sw dropped. Left (hkdiff 227):
  the segment offset j * 0x10c in edi over the segment loop (ours y in edi) and the loops' registers (image: i ebp,
  the zero-extended c esi, g edi in both loops). `C2HACK=_i:80` (both i pieces; 75 does nothing) gives hkdiff 64:
  the offset in edi, y in memory, the plain loop the image's; left then the hl loop's i in esi. No source form
  found for i's +80: `if (0) v = 0;` / `v = v;` for 25 locals at six places (300 variants), the text loops on k /
  start / glyph, the first loop on k / j, eight spellings of the text read: all one code.
- d3s_MeshFromMap 253 -> 363 (df04cb92): the plain `z += cell[2]` (the image's `fxch; fadd [edi + 8]; fxch`,
  tl:0x44d877). Left: the prologue's scratch registers (image rect[0] / rect[2] in edx / ecx, tl:0x44d710; ours
  ecx and ebp: rect[2] is a CSE piece in ours) and the `inc edx` (tl:0x44d94a), one rover step: 120 orders of the
  five head statements (363 at best) and eight spellings of the first triangle's idx lines (all 363).

**Tried, not applied:**
- d8_CreateDevice: a `D8ADAPTER *ad` set after the pick call and in the search arm, used for the mode copy (and
  the caps): 822..899 bytes; the form `(int)sel >= (int)(ad = &d8_Adapters[adapter])->nModes` (the image computes
  edi only in that test, tl:0x41878d) has the best skeleton (hkdiff 154 -> 131) but 885 bytes; with it `C2HACK=
  _ad:100,_sel:-30` gives 95. The image also keeps wnd in ebx, pick in edi and reloads wnd into ebx at the join
  (tl:0x41881e), i in pick's argument slot, triple reloaded at each test.
- d3sm_ShadowCB: `lim = (float)(h->size - 1)` hoisted above `if (solid)` (955), `solid != 0` (99).
- d3anim_WriteVerts (c2base): the slot loop's family is processed data #390, nextFrame #32c, weight #368, frame
  #328, which is the order of their LAST uses (lines 1828, 1828, 1839, 1841; the temporary ids look assigned on a
  backward walk: inferred from this one trace). nextFrame becomes the base only when it is processed after weight
  with at least the accumulated count, or wins against data (>= 4) and then outnumbers data + weight (>= 12).
  Checked: with f2's packed / normals / radius read as `sl->data->frames[sl->nextFrame].x` the order becomes
  weight, data, nextFrame, frame (weight leads with 14, data 10 and nextFrame 8 fold onto it); pk alone 3730 at
  size 4144. A form that makes nextFrame the latest-used member with >= the accumulated count is still missing.

**The sizes off their room** (to be brought back by the next causes; byte means the image's size):

| function | ours | room (image) |
|---|---|---|
| d2_DrawSlider | 4688 | 4704 |
| d2_DrawTextLine | 1536 | 1488 |

**The layout cost.** icfsim (tl_link.py, icfsim.py --target tl --dir build/link/tl): predicted 64 = link.log 64,
survivors wanted 62 / 77, the same two library groups wrong as round 39 ((3, 0) NeighborInfo / D3DXCOLOR, (5, 1)
the cd3dxcodec destructors): the two size changes moved no fold group, so tl_fit_state.txt stands and no refit was
run. The raw image (section bytes compared): headers 2, .text 1741218, .rdata 447, .data 656, .data1 / .rsrc 0;
total 1742323 (round 42: 19244). It is the shift: -16 from DrawSlider's end (tl:0x45c540) to DrawTextLine, +32
from DrawTextLine's end (tl:0x45f240) to the end of .text, and the pointers to the moved code in .rdata / .data.
Once both functions are back at their room the image returns to the drafts' own bytes plus the 3232 of the two
library groups.

## Round 42 (2026-12-14): d3sm_ShadowCB's float operand orders; what the other top drafts need

Raw image 20849 -> 19244 bytes differ (.text 20815 -> 19210, .rdata 34 -> 34, .data / .data1 / .rsrc / headers 0).
Exe and server image=equal; TL byte 8457 (no new byte item), drafts 36. No function changed size (ShadowCB 2048),
so the layout, the imports (229 / 229), the commons and the ICF state of round 39 (tl_fit_state.txt, 62 / 64) stand.

**Committed:**
- d3sm_ShadowCB 1704 -> 99 (c424d79c): the transform loop's point components are the parenthesised first operands
  (`(s->mesh->points[i].z) * obj->material->worldMatrix._31`, the image loads the point first, tl:0x44fbac), and
  the ccw cross terms read `(c->gx) * b->gz` and `(a->gx) * b->gz` (tl:0x44fd6f / tl:0x44fd85). Swapping the
  operands does not give it (1640). Left (99): (1) solid in cl in the image, ours dl: c2trace queues solid#1 at
  priority 0 (avail ecx / edx / ebx) behind h->size's CSE piece k#4a9#2 at 2 (lines 246 / 289, the bounds test and
  the plain arm's lim), which takes ecx; `C2HACK=_solid:5` gives the image's cl / edx (hkdiff 38 -> 32) and the
  solid arm's s in edx. No source form found: dead stores of 18 locals before every statement (1081 variants), self
  assignments (481), solid / ccw declared int / in the loop block / in other orders, `if (solid == 1)`, `solid = 0`
  before the test, ccw folded into the if: 98..1218, nothing below 98. (2) The index loads' SIB order (`[ebx +
  edx]` against `[edx + ebx]`, five sites; c2ids: line 258's three-operand add keeps the expression k6 first, the
  image the iv): a dead block of 1..63 `k = k * k + k;` at the top gives 95 at best. (3) Two scheduling spots
  (an fsubp, an `xor ecx, ecx`).

**Found, not applied (each a real cause, each needs a second one before it lowers the count):**
- d2_DrawSlider: the vertical loops' y `(int)(w->h - pos - spr0->h + (spr1->h * k + w->y))` evaluates the int sum
  first (`fild` it, `faddp`); the image's `fild w->h; fsub; fisub; fiadd` (tl:0x45c3bb) is `(w->h - pos -
  spr0->h) + (spr1->h * k + w->y)` (hkdiff 127 -> 99). The function falls to 4688 against its room 4704 (the image
  has five instructions more: the greyed arm's `mov ecx, eax` copy and the arrows' operand loads), so it would
  move the layout. The greyed arm (tl:0x45bbe2): six spellings of `(spr3->h - spr0->h) / 2 + w->y`, all one code.
- d3s_MeshFromMap: round 18's `z += (cell[2])` (climb.py, marked unproven) is `fld [cell + 8]; faddp st(2), st`;
  the plain `z += cell[2]` is the image's `fxch; fadd [edi + 8]; fxch` (tl:0x44d877). It raises the count (253 ->
  363) because the paren's 2 bytes compensated the `lea edx, [eax + 1]` against the image's `inc edx` (tl:0x44d94a,
  nx + 1 in the first triangle); with the plain form only that and the prologue's scratch registers differ. The
  120 orders of the five head statements, six spellings of the idx lines and a priority sweep of 13 locals
  (hksweep, all 33) do not give the inc: it is the scratch allocator's, not the priority pass's.

**What the top drafts need** (each the precise cause as far as read this round):
- d3anim_WriteVerts 3818: (a) the slot loop's base. c2base (TL): the family's walk is data #390 (4 uses), nextFrame
  #32c (2), weight #368 (14), frame / sl #328 (4); weight survives. The image's base is nextFrame (esi = slot + 0x32c,
  sl = `lea [esi - 4]` twice, tl:0x42ee9f), which under the merge rule needs nextFrame compared last with at least
  the accumulated count (about 20) or a weight family of its own; every form tried keeps weight or data: f1 / f2
  written out (weight 14, data 15..26, nextFrame 13), the weight through a local (the image reloads [esi + 0x3c]
  13 times, so no), `sl` as a stepped pointer IV (`j = 0, sl = s->slots; ..; j++, sl++`: sl stays a separate
  register, 3773), fields read by index against through sl (one code with the base form), mixed (3703..3908, the
  size off). (b) The point sums' product order: the image multiplies S[2][3], S[1][0], S[0][0], S[0][3], S[2][0],
  S[1][3] (fmul [esp + 0x110], 0xec, 0xd4, 0xe0, 0x104, 0xf8), ours S[0][0], S[0][3], S[2][3], S[2][0], S[1][3],
  S[1][0]: the commutative sort of equal-height products, ids. (c) the S / B / temporaries' slots.
- d3fl_PrepareWater 2845: slot numbering in the first 0xe00 bytes (mask / map->size reloads in other slots:
  [ebp - 0x24] / [ebp - 0x28], [ebp - 0x14] / [ebp - 0x10]) and the tile part's allocation around the OURS-SIZE mn
  (hkdiff 244); nothing structural seen.
- d2_DrawSlider 2275: above; the rest is the shift from +0x942 (the greyed arm's hoisted spr0->h / push 0).
- d3fl_BuildLayers 1679: round 41's.
- d2_DrawTextLine 1326: the image's text loops read `d2_TextSegs_tbl[j].text[i]` and call strlen in each test (the
  indexed form: hkdiff 312 -> 220, but 1520 against the room 1488, so the OURS-SIZE s / sw stay); left the
  segment offset's register (round 13) and the block order of the glyph / hl / plain arms.
- ai_AlchemistCandidates 1194: the y family's base. c2base (TL): ten candidates y + c (#18, #1a, #1, #17, #24, #3e,
  #16, #23, #30, #31 = y), #1a (y - 0x17) wins the first tie and no later one reaches its count. In the exe (byte,
  esi = y) only five constants become candidates and #31 has nine uses (the other y + c are adds from y), so y
  wins there; the TL makes a candidate of every y + c. y as a stepped variable (`y = 0x31; ..; y += 0x64`, three
  spellings) and py forms (`py = y - 0x19` for one or both pictures) compile to the same code.
- d8_CreateDevice 517: the image keeps &d8_Adapters[adapter] in edi from both arms of `if (pick)` (recomputed after
  the pick call, tl:0x41878d, and in the search arm, tl:0x4187a8) and reads nModes through it at every loop test
  (`mov edx, [edi + 0x500]`, tl:0x41880d), sel in memory; ours hoists nModes into a slot (frame 0x20 against
  0x1c). A pointer local in both arms 822 (size 992), in the search loop only 523, a mode pointer 801.

**The cause table, round 41 -> round 42** (bytes of the raw image):

| # | cause | round 41 | round 42 |
|---|---|---|---|
| a | the drafts' own bytes (36 drafts) | ~17617 | ~16012 |
| b | the two library ICF groups (.text 3198, .rdata 34) | ~3232 | ~3232 |
| f | anything else | 0 | 0 |

## Round 41 (2026-12-14): d2_DrawWindow byte; d3fl_BuildLayers and d2_QueueShape structural forms

Raw image 24549 -> 20849 bytes differ (.text 24515 -> 20815, .rdata 34 -> 34, .data / .data1 / .rsrc / headers 0).
Exe and server image=equal; TL byte 8456 -> 8457, drafts 37 -> 36. No function changed size (QueueShape 944,
BuildLayers 5424, DrawWindow 1888), so the layout, the imports and the ICF state of round 39 / 40 stand
(tl_fit_state.txt unchanged).

**Committed:**
- d2_QueueShape 723 -> 14 (8c1317e4). (1) The last failure (d2_SetQuad) is written as the `else return 0;` of
  the success arm: every failure then jumps to the first `return 0` (tl:0x46aa66; the SetQuad `je` at
  tl:0x46ac2c). c2tail: the pair of `return 0` blocks never merged because both were inline fall-through blocks
  (the merger deletes only a jump-target copy); `goto`, `return q`, `return q = 0` do not do it. (2) uw / vh as
  `(double)wf / (float)tw`: with two float divisions by tw VC6 makes all of them products of one reciprocal; the
  image has the reciprocal (tl:0x46ac54) for du / dv and real fdivs by the converted slot for uw / vh
  (tl:0x46acb9 / 0x46acf0). float tw, a volatile or address-taken tw, an explicit `r = 1.0f / tw` do not give
  it; the casts are ours. Left (14 bytes): the first scheduler region before the load at tl:0x46ad34 holds one
  IL tuple more in the image; c2sched's cut one tuple earlier (C2DAG_CUT region 22 = 80) gives the image's order
  (d2_SetQuadColour's pushes before `fadd [edx]`). The 1157-variant sweep of `v = v;` / `if (0) v = 0;` at every
  position of the block, statement swaps and operand orders: all 14.
- d3fl_BuildLayers 4667 -> 1679 (35264fb4): the mask search body nested under `if (m == 0)` instead of
  `if (m) continue;`. c2trace --split: the loop step block's first predecessor was the continue block, so the
  step joined the head's region (r2) and mask kept one piece in edi over head and step; nested, the step's first
  predecessor is the cost test (r3), mask is in memory at the step and the head piece takes eax with the
  image's reload on the back edge (tl:0x43531f, the 3-byte shift behind tl:0x43531d gone). `goto next` gives
  the same; `m != 0` in the check loop / `if (m > 0) continue;` 2252; `while` 4596 but size 5440 (off the room).
  Left (1679): slots of m (image [ebp-0x4c]), bestmask (-0x20), two row temporaries (-0x58 / -0x50); the (n + 1)
  temporary of the vertex sums in edx where the image has ecx (tl:0x4359a9 / 0x4360b7, pass 1 among six equal
  priority-1536 candidates; C2HACK temp#92b:+-N does nothing); v10 in a register in the blend pass (ours reloads
  at +0xfe9). Swept with no hit: the overdraw loop's init / step orders (best 1668), bestcost / bestmask order,
  v00 / v10 written as `v00 + map->n + 1` (1673 but size 5408, off), top / end dead stores of every local.
- d2_DrawWindow byte (73435953): `if (0) n = 0;` at the top (the side loop head's load order, tl:0x461b0c).

**Tooling gaps of round 40, closed by hand:**
- dcp try does not find K&R definitions ("no definition by a plain scan"); round 40's sweeps therefore never ran
  on d2_CreateWindow and d2_DrawWindow. Workaround: make the header ANSI in the working tree for the run
  (`git checkout` after), variants in ANSI form. DrawWindow's top dead stores: `n` gives byte. CreateWindow:
  `if (0) v = 0;` before every statement for x, y, w, h, flags, i, j, ob (673 variants) and top `v = v;` /
  `v = v * v + v` blocks: all 850.
- d3_CornerCB: dcp try / gen.py took the exe's definition (the first, under `#ifndef DCP_TARGET_tl`), so round
  40's variants never changed the TL copy. Workaround: rename the exe's copy in the working tree for the run.
  Sweep (every statement x 9 locals, 649 variants, then a second level): `if (0) p = 0;` before `ident._11 = ...`
  56 -> 44, with `if (0) i = 0;` at the top 42; nothing lower. Not applied (no path to byte seen; the rest are
  the base / index orders of the uv reads and two load orders, ids).
- The other drafts with two definitions (init_SetDetailLevel, d3_GetBoxVerts) have the TL copy first; the sweeps
  of round 40 were right for them.

**What the top drafts need** (unchanged unless named): d3anim_WriteVerts 3818 (the slot loop's base: the image's
esi = slot + 0x32c reading [esi + 0x64] / [esi + 0x3c] / [esi - 4], ours slot + 0x368; c2base, round 15),
d3fl_PrepareWater 2845, d2_DrawSlider 2275, d3sm_ShadowCB 1704, d2_DrawTextLine 1326, ai_AlchemistCandidates
1194, d2_CreateWindow 850 (j's first-pass priority, C2HACK `_j:-6`): their round 29..40 causes stand.

**The cause table, round 40 -> round 41** (bytes of the raw image):

| # | cause | round 40 | round 41 |
|---|---|---|---|
| a | the drafts' own bytes (37 -> 36 drafts) | 21317 | ~17617 |
| b | the two library ICF groups (.text 3198, .rdata 34) | ~3232 | ~3232 |
| f | anything else | 0 | 0 |

## Round 40 (2026-12-14): four drafts byte by TL-only dead stores; sweeps over all 41 drafts

Raw image 24638 -> 24549 bytes differ (.text 24604 -> 24515, .rdata 34 -> 34, .data / .data1 / .rsrc / headers 0).
Exe and server image=equal; TL byte 8452 -> 8456, drafts 41 -> 37; no function size changed, so the layout, the
import table and the ICF state stay (tl_link.py + icfsim: predicted 64 = link.log 64, survivors wanted 62 / 77, as
round 39; tl_fit_state.txt unchanged).

**Byte this round** (each an `if (0) v = 0;` at the function's first statement, `#ifdef DCP_TARGET_tl` because the
exe's copy changes with it; comments in the sources): ai_CalcMeisterWache (gx, 10 bytes: gx / gy slots swapped),
ai_CalcMeisterDiebe (bt, 10: its grid walks' slots; measured with Wache's store in place, alone i / bb / v / bestw
did it), ai_ChangeProfessionWindow (cost, 9: the parameter load one instruction early), ai_TutorialInitChapter3
(head, 60). All four are the declaration-set / tie-break functions of notes/vc6-matching.md: an earlier reference
of one local (dead code, no instruction) puts the tie the TL's declaration set decided the image's way. A dead
store AFTER the last statement does nothing; the variable matters (Wache: only gx; `if (0) i = 0;` or a dead
memset / strcpy into buf do not).

**Sweeps run over the drafts** (dcp try, scratch generator: every local / parameter; results = control unless named):
- `if (0) f(&v);` at the top and at the end (all 41): besides the four above, bytes fell only by moving the frame
  or a shift: d3fl_BuildLayers &bestmask 4667 -> 1807 (mask in memory as the image, but bestmask gets its own slot:
  frame 0x64 against 0x60, every slot 4 off), d2_QueueShape 723 -> ~390, d3anim_WriteVerts &i 3310 (size 3552,
  off the room). Not applied: they move the code away from the image's frame.
- `if (0) v = 0;` before every statement for every local (the drafts below 4300 bytes of differing, 37k variants):
  no draft byte; d2_QueueShape 723 -> 387 with any dead store between the if block and `return q` (a tail-alignment
  shift, the return-0 join below unchanged; not applied); everything else <= 8 bytes better.
- `v = v;` before every statement (d3fl_BuildLayers, 1888 variants): all = control.
- A dead block of 1..63 `iv = iv * iv + iv;` at the top (the C1 id-shift lever) for the SIB-order drafts
  (d3iot_LoadBGF, d3anim_CalculateAnimNormals, d2_OpenForm, cm_RunCouncilSession, d2_DrawWindowText,
  d3sky_DrawLayer, d3iot_ExpandVerts, d2_PlanTiles): no hit (LoadBGF's window needs 17..29 value numbers fewer
  or 31 C1 blocks + 3..15 VN, which block steps cannot give; round 12's analyses stand).

**What each remaining draft needs** (new findings this round; the rest as in notes/tl-draft-causes.md):
- d3fl_BuildLayers (4667): mask lives in memory in the image (slot -0x3c, reloaded at the back edge tl:0x43531f and
  at the step tl:0x43554c); ours splits it and gives the head piece edi (c2trace: mask#4, pass 23, prio 12 sav 16).
  C2SAVQ=473:-20 (that piece unprofitable) removes the edi piece (hkdiff 58 -> 47) but not the image's reload at the
  loop top; no dead store / self assignment moves it. Most of the 4667 are the 3-byte shift behind tl:0x43531d.
- d2_QueueShape (723): two causes read from the image: (1) every clip failure and the SetQuad failure jump to the
  first `return 0` (tl:0x46aa66, inside the flush test), ours merges them into a second copy (tl:+0x226); a goto to
  the first one, `return q`, `return q = 0` do not merge; (2) tw: the image stores the int texture width to a slot,
  filds it and stores the float back into the same slot (tl:0x46ac48..0x46ac50), then 1 / tw (fdiv by the slot) for
  du / dv and wf / tw, hf / tw; `float tw` gives the fdivs but loads with `fild [ecx + 4]` directly (727).
- The SIB / commutative-order drafts (LoadBGF 1, AnimNormals 6, OpenForm 4, DrawWindowText 7, cm_RunCouncilSession
  4, d2_DrawWindow 4): ids, not dead-code reachable (above).
- The other large drafts (WriteVerts, PrepareWater, DrawSlider, ShadowCB, DrawTextLine, AlchemistCandidates,
  CreateWindow, ...): no sweep hit; their round 29..35 causes stand.

**The cause table, round 39 -> round 40** (bytes of the raw image):

| # | cause | round 39 | round 40 |
|---|---|---|---|
| a | the drafts' own bytes (41 -> 37 drafts) | 21406 | 21317 |
| b | the two library ICF groups (createmesh NeighborInfo ctors (3, 0), cd3dxcodec destructors (5, 1)): .text 3198, .rdata 34 | ~3232 | ~3232 |
| f | anything else | 0 | 0 |

## Round 39 (2026-12-14): the pivot-preserving solver; the `return 0` group right, 62 / 64

Raw image 522055 -> 24638 bytes differ (.text 521562 -> 24604, .rdata 99 -> 34, .data 394 -> 0, headers 0). Exe and
server image=equal, no TL item fell (8452 / 41 drafts), import table 229 / 229 (iatsim), commons unchanged (no data
added; .data 0 bytes differ), icfsim 64 = link.log 64, survivors wanted 62 / 77, all 7 game groups right.

**The cause table, round 38 -> round 39** (bytes; drafts measured as in round 38, the rest by subtraction):

| # | cause | round 38 | round 39 |
|---|---|---|---|
| a | the 41 drafts' own bytes | 21406 | 21406 |
| b | /OPT:ICF `return 0` group (the image keeps ch_CreateLowPolyBody, 0x402da0) | 496949 | 0 |
| b | the other wrong ICF groups: cd3dxcodec's destructors (30, (5, 1), want D3DX_A16R16G16B16's, ours D3DX_A16L16's) and createmesh's NeighborInfo constructors (4, (3, 0), want NeighborInfo's, ours D3DXCOLOR's); their runs, operands and vtable entries | ~3700 (cd3dxcodec's three) | ~3232 (.text 3198, .rdata 34) |
| f | anything else | 0 | 0 |

**What VC6's qsort does with an inserted COMDAT** (LIBC qsort.c: CUTOFF 8 with the max-to-end shortsort, pivot =
the middle element swapped to lo, `<=` / `>=` scans, the smaller side recursed first via the stack; icfsim's sort is
this one). An insert that lies on its own side of a partition's crossing (key <= pivot left of it, >= right of it;
equal keys anywhere; never at the node's lo) is skipped by both scans: every swap pairs the same elements as
without it, so both children get the same elements in the same order plus the insert where it was. The node keeps
its pivot exactly when its m inserts lie floor(m / 2) before the mid element (even size) or ceil(m / 2) (odd size).
So a set of inserts changes nothing outside a chosen node T when each one ends in T, in a node without group
members (a sink), in an equal-key zone or a one-element child, and every node with members on the way is balanced
in that sense. Checked: T-local prediction (T's segment sorted again with its inserts) = the full sort with the
balancers, in every trial (tools/icf/pivot).

**The solver** (tools/icf/pivot, README there): the base tree of the current state; per gap the route of an insert
(nodes passed with their mid side, key interval, where it ends); the balancers by an ILP (fewest inserts at free
gaps with every touched node with members balanced; scipy milp); per wrong group every node on its path searched
exhaustively with 1 or 2 inserts inside it (lfix.c, the whole score: groups and COSTW bytes), the best candidates
balanced and checked with the full sort (repair.py).

**What it showed:**
- The capacity is the constraint, not the search. On the left chain (root -> [0,6120] -> [0,4436] -> [0,3597] ->
  [0,1335] -> ..., where the (16, 0) run and every library key below 16 sort) all ancestors' mids lie right of the
  target, and the balancers have to cross them: T = [0,1335] takes 1, 2 or 3 inserts (2, 5, 12 balancers), 4 are
  infeasible; T = [0,3597] any number when all lie before 2218 (A2's mid; x - 1 balancers in [3634, 4436]); most
  nodes below [0,1335] cannot take a single insert. So a fix of a deep group cannot be made locally: the round-36..38
  "geometry lock", now with its reason.
- Unconstrained T-local search at [0,1335] (tsa.c) gets 59 / 64 with the `return 0` group right (23 inserts), which
  no balancing can carry; local inserts at [14,521] (where (13, 2) reverses the run) cannot fix it at all: only (16, 0)
  keys fit there, and no 1..3 of them or annealing does.
- The 60 / 64 states of rounds 36..38 were a floor artefact: with tlfit's COSTW = 1000 (1 per byte) and no MINR the
  global search finds states with the `return 0` group right at once (52..58 groups, a few KB), then the repair
  adds groups (58 -> 59 with 4 and 6 balancers), then tlfit ils from it again.
- With ch_CreateLowPolyBody kept, its place showed a source order error: the image has it at 0x402da0, after
  ch_UpdateLowPoly (0x402910); ch.c defined it before. The TL's ch.c now defines it after ch_UpdateLowPoly (#ifdef
  DCP_TARGET_tl; the exe folds it into sv_ReturnZero, its place there unconstrained). That moves one COMDAT in the
  array; the fit was redone on it (60 / 64, then tlfit ils from there 61 / 64: createmesh's GetNumFaces right; then ils with GW on the three left and
  FORBID: 62 / 64, cd3dxcodec's DXT destructors right too).
- A placement casualty: an insert in front of ai_EvaluateProduction (its extern gm_GoodBld and its definition) flips
  ai_CalcAngriff's register order (the declaration-set case of ai_CalcMeisterWache / Diebe); the same sort result
  holds anywhere from ai_SendRemoveEmptyGoods to ai_EndWorkerPose (evalstate.py), so it sits before
  ai_CalcMeisterRaeuber.
- Left: two library groups, both with keys below 16 ((3, 0), (5, 1)), which no insert can share: they
  are decided only by the order in which the nodes above deliver them, deep on the left chain where the capacity
  is near zero. States with all four right exist (tlfit with GW on them: 58 / 64, but then cd3dxbuffer / jpeg /
  createmesh groups g2, g6, g7, g31, g32, g38 fall, 4.4 KB worse); no state with all 64 was found, and no proof that
  none exists (the ILP only bounds local repairs).

- The byte score is only as good as `tlfit.py pos`: library members without an decompanion/addrs/tl.txt name (mangled C++
  names, e.g. jmemnobs's jpeg_mem_init / jpeg_mem_term) take the next named element's address, so their groups
  look cheap. A 62 / 64 state (g2 and g4 wrong: LIBC's _fpclear / _matherr kept instead of jmemnobs's, "6 bytes")
  gave 117984 bytes in the real link. Every state is judged by the real link's raw image before it is applied;
  tlfit.c has FORBID=lo-hi (places a fit must not use, here ai.c in front of ai_CalcMeisterRaeuber) and GW
  weights for such groups.

**Applied** (tools/icf/tl_fit_state.txt, `mid`): 31 minimal functions `icf_UNIT_N` (stores through p and into
f3gm's gm_GoodBld), names, bodies and places ours, no addrs lines; round 38's 14 removed.

## Round 38 (2026-12-14): every differing byte by cause; d2_Quads, the commons and a byte-weighted ICF refit

Raw image 683758 -> 522055 bytes differ (.text 683146 -> 521562, .rdata 96 -> 99, .data 515 -> 394, headers 1 -> 0).
Exe and server image=equal, no TL item fell, the 41 drafts' differing counts unchanged, ICF 60 / 64 (icfsim
predicted 64 = link.log 64), import table 229 / 229.

**How measured** (scratch rawcause.py / ctab.py): each byte of the original's sections against ours at the same
place; the shift of an image address is its decompanion/addrs/tl.txt item's (our map address - the image's). A differing byte is
(a) inside a draft's room and not explained otherwise, (b) in a shifted run (equal after the shift, or a relocated
operand there), (c) at shift 0 but a DIR32 / REL32 whose value differs exactly by its target's shift; the rest (f).

**The cause table, before -> after this round** (bytes):

| # | cause | start of round | end of round |
|---|---|---|---|
| a | the 41 drafts' own bytes (in their rooms, not a shift or a relocated operand) | 21406 | 21406 |
| b | /OPT:ICF `return 0` group (icfsim g22 / tlfit g23): the image keeps ch_CreateLowPolyBody (0x402da0), ours ai_MsgNothingType2d (rmsg) -> ai_UpgradeResidenceExec (amr), so .text 0x402db0..0x4a9c70 -> 0x402db0..0x484150 sits 16 low (486418 at the end); with the operands from outside into that range (.text REL32 / DIR32, 129 of them in drafts' rooms) and the code pointers into it (.data 394: 291 handler-table entries naming the image's survivor; .rdata 10) | 635897 | 496949 |
| b | cd3dxcodec's three groups (icfsim g8 / g9 / g32: destructors, DXT destructors, deleting destructors): runs 0x5e5761..0x5e6ed0, their operands, .rdata vtable entries (89), 6 bytes of the codec code | ~3700 | 3700 |
| c, d, e | the commons: d2_Quads in shp's group (every common from there on 0x2b020 high) the owners and in-group order of six groups, d8_DisplayMode's size; .text operands into .data 22748, .data pointers 6, the header's .data virtual size (+0x20) 1 | 22755 | 0 |
| f | anything else | 0 | 0 |

What is left: 496949 bytes are the `return 0` survivor, 3700 cd3dxcodec's groups, 21406 the drafts. Nothing else.

**d2_Quads** (row 7 of round 26, solved): the image has it after udp's group (udp_Broadcast / udp_Local) and before
the library members' commons; by LINK's rule its owner is bio, bio_rw or bmp (the objects before udp; none has another
common, so all three give the same image). A TL-only tentative definition in src/bmp.c (unit and form ours), shp.c
declares it extern (19fe0406).

**The TL's commons** (9d44b7a8): a scratch simulator of LINK's rule (per object the COFF COMM order = descending C1
bucket, groups in reverse link order, alignment by size, commons no kept code reads dropped; checked: our map's 476
commons exact) against the image gave every remaining step; now all 476 kept commons are at the image's address.
Changes: owners d2_Anims shp -> shp_d3d (the exe's shp group orders d2_wMaskBitHigh / d2_Anims the other way, so the
TL's d2_Anims is in another group), d3if_ParLst d3_interface -> d3_mir and d3fl_Shade d3_interface -> d3_light (each
lies in the image between two other objects' groups; d3_interface keeps the exe's definitions under #ifndef
DCP_TARGET_tl; d3_mir / d3_light are the only objects there with commons; an alternative with the same image: the TL's
d3_interface owning d3_MirDirMatrix / d3_MirPosMatrix / d3l_* too, which needs two names in buckets 662..666); names
into C1's bucket order (the exe's s17 method): d2_TransparentColour -> d2_TransparentCol, d3_MirrorObject ->
d3e_MirObject (both .bss in the exe, so its layout keeps), TL-only d3s_RenderSurf -> d3s_ShadowSurf, d3l_Culled ->
d3l_FirstCull, d3e_Aspect -> d3e_AspectF, d3d_MatAlpha / MatColour / MatFlags -> d3d_MatAlphaVal / MatColourVal /
MaterialBits; d8_DisplayMode is 17..32 bytes (16 bytes nothing refers to follow it, d3_tools' first common at
tl:0x1473780): `D3DDISPLAYMODE d8_DisplayMode[2]`, [0] used (our form).

**What decides the four ICF groups** (task 3):
- The model is exact (icfsim = link.log in all 64 groups), so only the key sequence decides: (raw size, relocations)
  of every loaded code COMDAT in load order.
- The drafts' keys are the image's: a VC6 COMDAT's raw size includes its 0x90 padding to 16 (all 4744 game COMDATs
  are multiples of 16), so a draft at its room has the image's size whatever its code's raw end (the 2..15 byte
  differences of round 35's table are inside the padding). Relocation counts (capstone count of absolute operands,
  external calls and jump tables over both images' rooms): all 41 equal but d2_DrawTextLine (ours 70, image 71);
  with 71 in the array no survivor moves (round 37's and this round's state). No draft is a group member (no group
  shares a draft's key), so a draft's bytes decide nothing here.
- The library's composition: the members that keep code are in the image's order (tl_image's walk); members whose
  code is all discarded leave no trace and cannot be checked.
- So the four groups are decided by the removed COMDATs (count, keys, places) only. Where the `return 0` group goes
  wrong (round 37's state, scratch trace.py): the (16, 0) members stay in order down to the partition of [14, 521]
  (pivot (13, 2), the middle element), which swaps every member left of the crossing to the right in reverse order:
  ch_CreateLowPolyBody, the leftmost (array element 47), lands behind the 13 others. A fit has to change that pivot
  (or the crossing) without changing the pivots above it.
- tlfit.c scores bytes now: POSF / COSTW (a wrong group costs its survivor's distance to the wanted one's place,
  `tlfit.py pos`), GW (bonus per group), MINR (>= N groups). Ends-only ILS / SA with this score from round 37's state
  or random starts (12 x 4M evaluations): nothing better than round 37's state among the >= 60 states. With `mid`
  places (inside units) ILS found a 60 / 64 state whose `return 0` survivor is ai_UpgradeResidenceExec (0x484150,
  154 KB nearer): applied (f1ac06b6; `tlfit.py apply ... mid --write` now removes the old functions and writes mid
  places in front of the next function). 12 more ILS seeds from it and every single extra insert (mid, 2.1 million)
  find nothing better. The 14 functions (tl_fit_state.txt, `mid` indexing): path (128,7) at its end, d3_sm (176,6)
  before d3_GetHeightAt and (16,1) at its end, gzio (48,4) before gzgetc, infcodes (320,30) before inflate_codes,
  inflate (224,1) before inflateSyncPoint, d2 (112,2) before d2_DrawText, amr_b (160,24) before
  ai_DecideMayorTownHall, ls (288,5) before ls_LoadScene and (32,1) at its end, he_b (224,19) before he_AllocNewDepositSearch
  and (112,16) before he_CollectChild, alchwin (144,9) before ai_AlchemistRescheduleWindow, domizmsg (208,12) before
  ai_DomizilMessagePlace. Names, bodies, places ours; no addrs line.
- Left: the `return 0` survivor (497 KB) and cd3dxcodec's groups (3.7 KB). With the minimal-function model no state
  with ch_CreateLowPolyBody kept and >= 60 groups was found (rounds 36..38: the root / node pivots lock it); the next
  levers are the pivot-preserving solver of round 28 aimed at the [14, 521] partition, or more of the TL units' real
  removed functions (their keys) once known.

## Round 37 (2026-12-14): mss32's import order (IAT / INT) 31 / 31, the ICF fit kept at 60 / 64

What decides the order: LINK sorts the whole .idata$5 array (286 contributions in load order, keys = the DLL member
names) with VC6's qsort; all 51 mss32 contributions share one key, so the TL's array fixes a permutation of the
mss32 batch's positions, and the batch's load order (sfx.obj's first references: 31 visible imports in the
.idata$6 pull order, which the image's hint/name strings confirm, plus the 20 imports of sfx's removed wrappers)
decides which import lands where. The exe's placement of the 20 hidden imports gives the TL 12 / 31.
- Option 1 (a TL version of the sound code): no. The TL compiles sfx from src/sfx.c like the exe, and the
  originals' sfx code is the same: tools/tl/exetldiff.py, all 40 surviving functions class (a), equal sizes and
  order. Only sfx imports mss32 (mss32lib's AIL_shutdown is resolved after it); d3_snd has no AIL call.
- Option 2 (other TL objects / the TL's key sequence): no. Pulling imports to the front from an earlier object:
  no hit with up to 4 pulls (scratch pullk.py), and a pulled visible import would change the .idata$6 order. The
  key sequence: every single move of one contribution anywhere (80k) gives mss32 at most 18 / 31 (and those break
  other DLLs); the 3 hidden imports of main_PaintWindow (Import0 x224 kept) in any of the 7 game DLL batches, with
  0..2 of the library's 21 hidden KERNEL32 imports also named by TL game code: at most 16 / 31.
- Applied: a TL-only arrangement of sfx's removed wrappers under DCP_TARGET_tl (src/sfx.c, comment before
  sfx_SetRedistDir), one of the 2700 joint placements of tools/iat/mss32joint.py (both images' mss32 order at
  once; still 2700 on the current arrays), the nearest to the exe's (8 wrappers moved: sfx_SetRedistDir /
  sfx_MsCount after sfx_SetSampleFile, sfx_ActiveSamples after sfx_AllocSample, sfx_GetSampleVolume after
  sfx_SetSamplePan, sfx_SetSampleRate after sfx_SampleStatus, sfx_SetSampleOffset / sfx_GetSampleOffset /
  sfx_GetSampleLoopCount after sfx_GetStreamLoopCount; gap vector `0 0 0 0 0 0 0 0 0 0 0 1 2 0 0 0 0 4 0 1 1 1 0 0
  0 0 2 0 4 0 4 0`). The exe keeps its own places (its /OPT:ICF fit, round 26). Since the originals' sfx is the
  same code, the original had one arrangement; the joint placement agrees with both images' IAT, the exe's with
  only the exe's, so the TL's form is the one the evidence prefers and the exe's the known compromise.
  tools/iat/iatsim.py: TL 229 / 229 at the image's index (mss32 12 -> 31), predicted = our link.
- ICF: the move changes the TL's COMDAT array in two places: sfx's wrappers, and mss32.lib's code member
  (MSS_auto_cleanup / mss_AutoCleanupExit, 16,2 / 16,1) which loads right after AIL_startup's thunk, so with no
  hidden import before AIL_last_error it sorts 2 thunks earlier (every joint placement has that gap 0). With round
  36's 14 functions the link fell to 56 / 64; no wrapper arrangement among the joint placements got back above 56
  (scratch: about 60000 sampled arrangements, the model checked against the real link: 56 = 56). Refit: tlfit ils
  from round 36's state on the new array (`tlfit.py dump`, 7253 COMDATs): 60 / 64 (seed 5), same 4 wrong groups
  (g8, g9, g23, g32). The 14 new functions (state tools/icf/tl_fit_state.txt, `pi a r`): path (128,6), d3_sm
  (176,4) and (16,1), infblock (384,6), inffast (48,6) and (272,25), shp (80,6), amr_b (176,4), f3init (384,28), ls
  (32,1), he_c (320,36), he_b (304,4), domizmsg (384,27), shot (96,8); round 36's functions are removed. Names,
  bodies and places ours (minimal), no addrs lines.
- Real link: icfsim 64 = link.log 64, survivors wanted 60 / 77; tl_image: library groups 57, differing 3, the walk
  ends at 0x006141e9 in both. Raw image 683873 -> 683758 bytes differ (.text 683146, .rdata 96, .data 515, .data1 0,
  .rsrc 0, headers 1). Exe and server stay image=equal; Rich unchanged (no object or import added).

## Round 36 (2026-12-14): the ICF fit redone on the current array, 60 / 64

Round 34 (shp split, surf out of the link) and round 35 changed the COMDAT array under round 28's 10 `icf_*`
functions; the real link kept the image's survivor in 37 of 64 groups (38 of 77 wanted survivors).

- Model: icfsim on our link (tl_link.py) agrees with link.log in all 64 groups: its survivor is LINK's "Selected
  symbol" in each (two groups only differ in member naming: static `.text` of jquant/cd3dximage, trnsctrl's
  `_CallMemberFunction*`; ??_E vs ??_G normalised).
- Fit: round 28's functions removed, `tlfit.py dump` on the clean array (7253 COMDATs, NGAME 4730): base 32 / 64.
  tlfit sa (k 10..14, 3-4M iterations, several seeds, mid and unit-end places), then cd / ils from the best:
  best at unit ends 60 / 64 (seed 21, k 14), applied. Wrong (tlfit group numbers): g8, g9, g23, g32: the `return 0` group,
  cd3dxcodec's destructors and deleting destructors, the same deep groups as round 28. Every one of the 14 is
  needed: dropping any one leaves 29..38. tlfit.py keys now measures bodies up to 100 stores, so keys up to 384 bytes
  with few relocations are available (72 were missing before).
- The 14 functions (state tools/icf/tl_fit_state.txt, `pi a r`): path (80,10), d3_sky (16,1), tex_alias (192,27),
  gzio (256,1), infcodes (336,29), infutil (64,3), d2 (112,1), amt_ai (144,7), io_text (256,24) and (32,1), he_c
  (384,16), he_recipe (128,13), lcmap (352,5), menu (256,20). Names, bodies and places are ours (minimal: stores
  through a parameter and into f3gm's gm_GoodBld); nothing references them, /OPT:REF removes them, no addrs line.
- Real link after the build: icfsim predicted 64 = link.log 64, survivors wanted 60 / 77; tl_image: library groups
  57, differing 3; the walk ends at 0x006141e9 in both. Raw image: 1814764 -> 683873 bytes differ (.text 683213,
  .rdata 144, .data 515, .data1 0, .rsrc 0, headers 1).
- Why not 64: in the clean tree a single fitting insert is never neutral (root, node 15 and node 1254 pivots
  conflict); an insert that does not move changes the sort only through the parity of inserts before / after each
  node's mid. Balanced pairs gain without loss only from the clean state ((16,x) at ~494..573 with (144,x) at
  3627..3688 gain groups 24..27, 51, 54); after one such pair none is left, and from the 59..60 states every pair
  loses 16 or more groups. Groups whose keys lie between insertable sizes (19..29 bytes, below 16) or g64 (704,0)
  are decided only at the root / node 15 pivots, so fixing them scrambles many others (the geometry lock: when the
  child holding the game's places ends before an ancestor's mid, no balanced package exists). A top-down
  lexicographic search (fix the highest wrong node first, balance below) fixed g64 via node 15 and then stuck;
  a run that weights the 7 game groups x20 found no state with all of them right above 58 total.
- Surf: the surf link is the surf-less one plus 12 fixed removed COMDATs at surf's place (after d8_vesa), so it
  blocks nothing in principle. Same search on both arrays: without surf best 60 (ends) / 58 (mid); with surf 58
  (ends) / 61 (mid, g21, g22, g39 wrong). No difference beyond search noise: the fit does not argue for or against
  round 34's shp split / surf removal.

## Round 35 (2026-12-14): every TL draft at its room

The user's order: sizes first (bytes inside a draft may stay different). The 7 off-size drafts are at their room,
each with a single-function form tagged OURS-SIZE in its source (what it is and why; notes/tl-draft-causes.md,
round 35). Raw size = the COMDAT up to its 0x90 padding; relocations = the COMDAT's own relocation records (the
object's count, a constant offset from round 29's image count, unchanged unless said).

| draft | ours / room before | ours / room now | raw ours before -> now (image) | relocations | differing | form |
|---|---|---|---|---|---|---|
| d3fl_PrepareWater | 4560 / 4544 | 4544 / 4544 | 4550 -> 4530 (4535) | = | 3328 -> 2845 | mn = map->n for the strip loop's first uses |
| d2_DrawSlider | 4688 / 4704 | 4704 / 4704 | 4686 -> 4690 (4699) | = | 2259 -> 2275 | `w = w;` behind the horizontal track's clip |
| d2_DrawTextLine | 1536 / 1488 | 1488 / 1488 | 1522 -> 1486 (1483) | -1 | 1109 -> 1326 | s = the text, sw = strlen(s) once before the hl test |
| d2_CreateWindow | 944 / 960 | 960 / 960 | 937 -> 947 (950) | = | 842 -> 850 | `if (0)` block taking &j (the index in a slot, frame 0x60) |
| d2_RedrawView | 1408 / 1440 | 1440 / 1440 | 1401 -> 1433 (1433) | = | 687 -> 500 | the caption's own cmode, `if (0)` block taking &cmode |
| sv_TabButtonRow | 336 / 320 | 320 / 320 | 323 -> 317 (319) | = | 300 -> 244 | TL-only centring through one difference |
| ai_ShowBldCarts | 656 / 640 | 640 / 640 | 644 -> 640 (640) | = | 616 -> 21 | TL-only `i = i;` behind the button store |

d2_LoadBank (round 34) stays at its room (2272). `dcp list tl --state draft` shows no `grow` any more. Game .text
at the game's end: net +32 -> 0 (ours - image is 0 from d2_SetMode5Colour on, apart from the /OPT:ICF survivors:
-16 / -32 between ch_CreateMesh and d3fl_FreeTiles, +16 from ai_PickRandomBuildingChar to ai_UseGoodNoEffect, then 0
to the game's end). Raw image 1864896 -> 1814764 bytes differ (.text 1813483, .rdata 439, .data 840, .data1 / .rsrc
0): what is left is /OPT:ICF layout (the survivors, the library groups behind them) and the drafts' bytes. The ICF
fit is not redone this round (the array changed again: d2_DrawSlider / d2_RedrawView / d2_CreateWindow /
d2_DrawTextLine / d3fl_PrepareWater / sv_TabButtonRow / ai_ShowBldCarts keys, the `if (0)` blocks' labels).

## Round 34 (2026-12-14): shp is two objects, surf out; the ICF fit falls to 37 / 77

The TL's shapes are two objects (src/tl/shp.c, src/tl/shp_d3d.c in shp_asm's place; 74be6873; evidence in
notes/build-reasons.md, Target tl, units, and notes/tl-draft-causes.md, round 34), and surf, the code-less 154th
object, is out of the link so the Rich header's 154 game objects stay (our Rich entries now equal the image's). No item
moved (dcp: unplaced 0, every datum at its address). surf's 12 code COMDATs left LINK's /OPT:ICF array, and round 28's
fit was made with them: icfsim survivors_wanted 60 / 77 -> 37 / 77 (array 7275 -> 7263, predicted 64 = link.log 64);
with surf kept and the split alone it stays 60 / 77, so the drop is surf's COMDATs only. Not refitted (the round's
rule): the layout phase refits with the array as it now is. Raw image 1458249 -> 1864896 bytes differ, all of it the
shifted survivors (the split with surf kept: 1458253). The off-size table of round 32 is unchanged (d2_LoadBank is at
its room). Row 7 (d2_Quads' owner) is still open: d2_Quads stays in src/tl/shp.c (tentative there) though only
shp_d3d reads it; defining it in shp_d3d moves it to that object's common group, no nearer the image's place.

## Round 33 (2026-12-14): the off-size table unchanged

Round 32's block-local lever (a field the image loads once in front of a loop, kept in a register) found no such
value in the seven off-size drafts (notes/tl-draft-causes.md, round 33): no source change, the 7 rows of round 32's
table stand (game .text net +32). Raw image 1458249 bytes differ; /OPT:ICF unchanged (icfsim on tl_link.py's link:
64 groups as link.log, survivors_wanted 60 / 77; nothing refitted).

## Round 32 (2026-12-14): d3sm_ShadowCB at its room

d3sm_ShadowCB 2064 -> 2048 (= room; block local m = s->mesh in the k loops, bf7d6033; notes/tl-draft-causes.md,
round 32). The other 7 rows of round 29's table stand:

| draft | ours / room before | ours / room now | image raw | differing |
|---|---|---|---|---|
| d3fl_PrepareWater | 4560 / 4544 | 4560 / 4544 | 4535 | 3328 |
| d3sm_ShadowCB | 2064 / 2048 | 2048 / 2048 | 2040 | 1685 -> 1704 |
| d2_DrawSlider | 4688 / 4704 | 4688 / 4704 | 4699 | 2259 |
| d2_DrawTextLine | 1536 / 1488 | 1536 / 1488 | 1483 | 1109 |
| d2_CreateWindow | 944 / 960 | 944 / 960 | 950 | 842 |
| d2_RedrawView | 1408 / 1440 | 1408 / 1440 | 1433 | 687 |
| sv_TabButtonRow | 336 / 320 | 336 / 320 | 319 | 300 |
| ai_ShowBldCarts | 656 / 640 | 656 / 640 | 640 | 616 |

Game .text net at the game's end: +48 -> +32. Raw image 1953155 -> 1458249 bytes differ. /OPT:ICF 60 of 64
(unchanged, nothing refitted).

## Round 31 (2026-12-14): the off-size table unchanged

No draft changed size (notes/tl-draft-causes.md, round 31: the probe's exact windows for ai_ShowBldCarts and
d2_CreateWindow, sv_TabButtonRow not reachable by first-pass priorities): the 8 rows of round 29's table stand.

## Round 30 (2026-12-14): the off-size table unchanged

No draft changed size (notes/tl-draft-causes.md, round 30): the 8 rows of round 29's table stand as they are.

## Round 29 (2026-12-13): the off-size drafts (row 2 of round 26)

d3_CornerCB is at its room; the other 8 stay off (allocation; notes/tl-draft-causes.md, round 29). Relocation counts
(absolute operands, calls and jump-table entries over the code range) now equal the image's for all 9; round 10's
d3_CornerCB +1 is fixed and d2_RedrawView's -1 no longer measures.

| draft | ours / room before | ours / room now | image raw | relocations ours / image | differing |
|---|---|---|---|---|---|
| d3fl_PrepareWater | 4560 / 4544 | 4560 / 4544 | 4535 | 71 / 71 | 3328 |
| d3_CornerCB | 1376 / 1392 | 1392 / 1392 | 1379 | 33 / 33 (was 32) | 312 -> 56 |
| d3sm_ShadowCB | 2064 / 2048 | 2064 / 2048 | 2040 | 41 / 41 | 1685 |
| d2_DrawSlider | 4688 / 4704 | 4688 / 4704 | 4699 | 158 / 158 | 2259 |
| d2_DrawTextLine | 1536 / 1488 | 1536 / 1488 | 1483 | 74 / 74 | 1109 |
| d2_CreateWindow | 944 / 960 | 944 / 960 | 950 | 39 / 39 | 842 |
| d2_RedrawView | 1408 / 1440 | 1408 / 1440 | 1433 | 46 / 46 | 687 |
| sv_TabButtonRow | 336 / 320 | 336 / 320 | 319 | 5 / 5 | 300 |
| ai_ShowBldCarts | 656 / 640 | 656 / 640 | 640 | 50 / 50 | 616 |

Game .text net: +32 -> +48 at the game's end (d3_CornerCB's +16 no longer cancels the others). Raw image 1458650 ->
1953155 bytes differ: everything behind tl:0x43cd80 moved by 16 against the remaining drafts; the metric falls only
once all 9 are at their room. The real link keeps 60 of 64 /OPT:ICF groups (icfsim on tl_link.py's link: unchanged,
the round 28 functions not refitted).

## Round 28 (2026-12-13, after ebd9afda): the model validated, a partial /OPT:ICF fit with 10 minimal functions

**Model.** icfsim had two errors, both found against our TL link's link.log: (1) a static relocation target was
compared by (name, section number), so two objects' statics of one name were "the same" (the sse / sse2 copies
that read their own object's `.data`); (2) folds are transitive (cd3dxcodec's deleting destructors fold once the
destructors they call have) and icfsim did not iterate. A third rule came out of the log: a COMDAT with a
relocation against a local symbol folds with nothing (d3dxmath's c_D3DXVec4Normalize / c_D3DXQuaternionNormalize
call the static WithinEpsilon and stay apart; so do cd3dxcodec's Encode_D16_LOCKABLE / Encode_D3DX_L16). Fixed in
tools/icf/icfsim.py (6f0db0f5). Now the model's survivor equals our link's in every one of the 64 fold groups (57
library groups as tl_image.py walks our image, 7 game groups as link.log selects them); the exe's and the
server's predictions are unchanged. Checked again on a modified array: with this round's 10 functions applied the
real link keeps exactly the predicted survivors (60 right, the same 4 wrong).

**Scoring.** The image constrains 64 groups: tl_image.py's 57 library groups (4 of them transitive) and the 7 game
groups; the reference is tools/icf/tl_survivors.json (77 lines: twins the image cannot tell apart are listed with
each member). Round 26's 48 of 66 and round 27's 38 of 66 counted icfsim's 6 false groups (no folds at all) as
right and missed the 4 transitive ones. At ebd9afda the link has 34 of 64 right (library 31 of 57, game 3 of 7);
that is the baseline.

**Fit.** tools/icf/tlfit.c (`tlfit.py dump` writes its array: icfsim's groups without the round's `icf_*`
functions) searches inserted COMDATs that /OPT:REF removes, at unit ends (154 places) or anywhere inside a unit
(`mid`, 4742 places), keys (16 a, r), a <= 24 (r <= 16 a / 6, the range the minimal bodies reach). Runs (12 cores,
several hours): simulated annealing with 3..20 inserts, coordinate descent, iterated local search from the best
states, and an exhaustive single extra insert (every place x key, ends and mid) on the best state. Best: 60 of 64,
reached by several runs with 10, 12 and 20 inserts (ends) and 59 with 8..16 (mid). No run passed 60; from a 60
state no single extra insert anywhere (2.6 million tried) gives more than 60, and every one of its 10 functions is
needed (dropping any one gives 31..41). The 4 groups left are always among the large ones: the `return 0` group
(20 members, the image keeps ch_CreateLowPolyBody), the empty functions (11, d3t_InflateObjectTree), cd3dxcodec's
30 destructors (D3DX_A16R16G16B16's) and their 30 deleting destructors (R8G8B8's); every one of them is right in
some run's best state, never all with the rest. Why the search stops: a group's order is decided deep in the
recursion (the (16, 0) run of 105 COMDATs is peeled off one pivot at a time below a 128-element subarray), and
every insert changes the pivots on its whole path, so no insert fixes one group without moving others. A full fit
needs either a solver that routes inserts down the recursion without changing the pivots above their target
subarray (pivot-preserving places and keys exist: an element equal to a partition's pivot, or one on its own side
of the crossing, is no stop there), or the original's composition.

**Inventory.** Round 27's candidates were not used: their TL keys are unknown (their bodies do not compile in the
TL without invented code, round 27), and at their exe keys they score at chance. The 10 functions are all
minimal and ours.

**Applied** (strict improvement in the real link): 10 functions `void icf_UNIT_N(int *p, int a)`, each at its
unit's end (a shared unit's in `#ifdef DCP_TARGET_tl`), body n stores through p and r stores into f3gm's
gm_GoodBld (keys measured with comdatkey.py: `tlfit.py keys`), state in tools/icf/tl_fit_state.txt
(`tlfit.py apply build/icf/tl_fit.txt tools/icf/tl_fit_state.txt --write` writes them):
d3_snd (208, 29) and (208, 28), unzip (336, 22), gfx (176, 17), am (304, 17), cmlobby (176, 13), f3gmt (352, 20),
he_c (320, 17), townwin (112, 14), lcmap (32, 3). No item fell (dcp build: exe / server image=equal, tl 8452 byte,
check ok). Real link: 60 of 64 groups right (library 55 of 57, game 5 of 7: agi_NextMat, ai_UseGoodNoEffect,
rmsg's pair, bio_wr_f, gm_SumListAmounts; wrong: `return 0` keeps ai_SeanceExec, empty keeps d2_ScrolledNotify,
cd3dxcodec's destructors / deleting destructors). Raw image: 1933682 -> 1458650 bytes differ (.text 1932178 ->
1457420, .rdata 574 -> 534, .data 927 -> 693). With the 9 off-size drafts at their room (and d3_CornerCB +1,
d2_RedrawView -1 relocation) the same functions keep 59 of 64 (scratch tl_room array, `FIT2`), so the fit has to
be redone when they reach it: remove the `icf_*` functions or rerun `tlfit.py dump` (it leaves them out) and search
again.

## Round 27 (2026-12-13, at 4a2349ff): the exe's functions missing from the TL's units, as removed COMDATs

Hypothesis tested: the TL was built from the exe's code base, so functions of the exe's units that the TL image lacks
were in the TL's units and /OPT:REF removed them. Their COMDATs would belong in row 5's array. Result: nothing applied.
The inventory gives no signal in the model (chance level), and the few candidates with evidence for them cannot be
written in the TL's form without inventing bodies and globals. Raw image unchanged (1933682 bytes differ).

Inventory (scratch: icfsim's `build_array` of both links, `tools/icf/tl_link.py` and `tl_link.py exe`; per unit the
exe object's COMDATs whose name the TL object lacks). 127 found. 6 of them are moves, not losses: he_RunDueNow to
he_person, he_AllocDueIsStart to he_grave, he_FreeEventNow to he_b, lobby_ChooseProfession and ai_CreateCityPoint to
main, ai_UseGoodNoEffect to usegood. That leaves 121 candidates in 15 units: d3_d3d 11, d3_engine 13, d3_fl 19,
d3_light 10, d3_mat 4, d3_mir 6, d3s 7, ts_texture 12, d2 3 (d2_AddDirty, d2_DrawPic, d2_DissolveStep), surface 8,
shp 22, d3_interface 3, d3_tools 1 (d3t_FadeInAlpha), d3_io_t 1 (d3io_ScreenMode), main 1 (main_OpenProfessionForm,
whose TL counterpart is main.c's lobby_ChooseProfession). The shared units compiled for the TL already hold every exe
function (surf.obj's 12, sfx's wrappers and the rest are in the array, discarded). Evidence per candidate:
- Against, literals (15). The exe body reads a `__real@` / `??_C@` literal whose first surviving TL reader is a later
  object, so the literal would move into this unit (notes/vc6-data.md, literal order). The 15: d3t_FadeInAlpha,
  d3_ProjectMesh, d3_DrawSortedD3D, d3fl_MakeJitter / TileLod / UpdateTiles / Draw, map_UnderWater, d3if_DrawSprite,
  d3io_ScreenMode, d3_LightApply / LightAddObject / SetVertexColors / RelightObject / RelightObjectFrame.
- Against, link (24). The body names symbols only objects the TL lacks define: dd_vesa's DirectDraw layer (dd_Page,
  dd_DD, dd_StridePixelsVal, dd_LockSurfaceFlags ..), shp_asm's d2_ShpDataOfs / d2_ShpDarken16, the exe's Direct3D 7
  device. The 24: d3_d3d's 8 D3D7 functions, d3_DrawSortedSW, d3_EvictTextures, d3fl_Render / InitCache / Prerender,
  d3s_FillRows / ShadowPoly, ts_FreeCache / CacheStore / CacheRelease, d2_AddDirty, d2_DissolveStep,
  d2_Convert16ToRgb, d2_FillRect, d2_ShpBlit16ClipY / ClipXY.
- For, data the TL image holds that no surviving TL code reads (scratch unread.py: TL-defined, non-common data with no
  relocation from a kept section):
  - d2_AddDirty: d2_DirtyCount is never accessed, d2_rRectDirty is only cleared (memset), d2_Dirty is only
    allocated and freed. But the body needs the exe's dd_Page, which no TL object defines (src/tl/d2.c's note).
  - d3_DrawSorted / DrawSortedD3D / DrawSortedSW: d3_ClipExtraTris (tl:0x661348). Their closure needs the D3D7
    draw (literal-against) or dd_vesa's locks.
  - d3d_CreateDevice: d3d_MinMipSize (tl:0x624eec). It is D3D7 and dd_vesa code.
  - shp's grabbers d2_GrabShape24Runs / 24NoRuns / 8Runs: the marker colours (tl:0x6280f4 / 0x6280f8).
  - shp's blitters d2_ShpBlit16Rows / ClipY / ClipXY: d2_ShpW / d2_ShpH (tl:0x71b910).
  - d2_DrawShapeHalfDark / d2_FillRect / ClipY / ClipXY: d2_SurfPitch (tl:0x628104).
  The shp functions work on the exe's D2SHP / D2BANK, which the TL keeps only as file records (D2FILESHP /
  D2FILEBANK), and on the exe's D2SURF, where the TL has a 0x5c-byte Direct3D 8 one. A TL form of them would be ours
  throughout, its key unknown.
- Neither (80, the 56 whose link closure the TL already satisfies among them): e.g. d3_mat's MatMul43 / Transpose /
  Inverse / Identity (the TL's callers call D3DX; include/d3_vec.h's macros are ours, so their existence is open),
  d3_mir's 6, surface's 7 software helpers, d3_engine's d3_TransformSurf / TransformMeshes / DeflateObject.

Model (scratch model.py / ev.c: icfsim's TL array with each candidate inserted as a discarded COMDAT right after the
nearest preceding exe neighbour the TL object holds, with the exe's key). Metric: groups whose survivor is
tl_survivors.json's, with groups the image does not constrain counted right. At HEAD: 38 of 66 (game 3 of 7, library
35 of 59; the same array as round 26's 48, which counted with icfs's own scoring).
- All 121: 35. The 80 not ruled out: 40. Each unit alone: 32..43.
- All 32768 subsets of the 15 units: median 37..38, best 51 (3 subsets).
- 30000 trials of 60 random game-keyed COMDATs at random game positions: the same distribution (median 37..38,
  best 53). The inventory is at chance.
- Sensitivity: one inserted COMDAT with a key nothing ties with (60000, 0) gives 30..41 depending on its place (41 at
  the front, 30 at the game's end), changing up to 8 groups, library ones included. So every survivor depends on the
  count and places of all removed COMDATs, not only on keys that tie. The library groups follow from the game part's
  composition, but not decomposably: no partial inventory can show a signal. Only the complete composition (every
  removed function of every TL unit, at its place, with its TL-compiled key) could be checked against the 66 groups.
  The exe's composition fits (7/7) because almost all of it is known.
Not applied: no candidate has both evidence for it and a TL form that compiles and links without invented code. A
selection among the 80 by the model would fit invented keys, as rounds 10 and 26 refused. The game survivors stay as
listed in round 26 (row 3).

d2_Quads (row 7): no unit of the inventory defines it. Of the objects before udp, bio / bio_rw / bmp include no d2 /
shp header. surf.c (code-less in the TL, place free) includes only windows.h, ddraw.h, d3.h and surf.h. Still open.

## Round 26 (2026-12-13, at ebc66a43): every difference of the raw image, its cause, what it waits for

Measured with our TL against the original (scratch rawcmp / shift scripts: each decompanion/addrs/tl.txt name's address in our
map minus the image's, printed where the difference changes). PE file: 2494464 bytes both, 1933682 bytes differ
(.text 1932178, .rdata 574, .data 927, headers 3, .data1 / .rsrc 0). Every one of them follows from the rows below.

| # | difference | size | cause | waits for |
|---|---|---|---|---|
| 1 | headers: entry point (+0x40), .text virtual size 0x2136f5 / 0x2136b5 (+0x40), .data virtual size 0xf03344 / 0xf03304 (+0x40) | 3 bytes | rows 2..4 and 7 | them |
| 2 | game .text, the drafts' sizes: d3fl_PrepareWater 4560 / room 4544, d3_CornerCB 1376 / 1392, d3sm_ShadowCB 2064 / 2048, d2_DrawSlider 4688 / 4704, d2_DrawTextLine 1536 / 1488, d2_CreateWindow 944 / 960, d2_RedrawView 1408 / 1440, sv_TabButtonRow 336 / 320, ai_ShowBldCarts 656 / 640 (16-aligned COMDATs; the other 32 drafts are at the image's size) | net +32 at the game's end | the draft bodies | these 9 drafts at their room |
| 3 | game .text, /OPT:ICF game survivors: empty (image d3t_InflateObjectTree, ours d3io_NoopCallback / lobby's), `return 0` (ch_CreateLowPolyBody / evtc's), `return 1` (ai_UseGoodNoEffect / evtc_Dummy), NextMat (agi_NextMat / bgi_NextMat); rmsg's pair, bio_wr_i / f and gm_SumListAmounts are the image's | 16-byte local shifts, net 0 | LINK's sort of the whole COMDAT array (below) | the TL's array (row 5) |
| 4 | library .text: the d3dx8 / LIBCMT survivors of 14 more groups (createmesh's GXTri3Mesh twins, cd3dxcodec's destructors, sse / sse2, jpeg's ignore / output_message and jpeg_mem_term, OnResetDevice, AddRef, zcfree, strncnt) and the alignment behind them | net +32 | the same sort | row 5 |
| 5 | the /OPT:ICF array itself | 48 of 66 model groups right (icfs, unconstrained groups free; icfsim: 32 same, 28 differs, 6 new) | the array's composition: the COMDATs of the TL's own unit versions that /OPT:REF removed are not known | a fit with invented COMDATs, independent of the drafts (below) |
| 6 | (solved in round 37: 31 / 31) .rdata: mss32's IAT / INT, 19 of 31 entries (12/31 at the image's index; every other DLL exact, 210/229) | 38 dwords | the places of sfx's 20 removed wrappers (shared with the exe) | a joint refit with the exe (below) |
| 7 | (solved in round 38) .data: d2_Quads (0x2b000 bytes) in shp's common group (ours 0xfb62e0..) instead of last of the game's commons (image 0x14f6f40, after udp's group); the in-group name order then pads +0x40 | 1 pointer + the commons' extent | the owner of d2_Quads' tentative definition | open (below) |
| 8 | .rdata / .data / .text: code pointers and relocated operands into the shifted .text, the commons' end | the rest | rows 2..4, 7 | them |

Independent of the drafts (checked this round on icfsim's array): setting the 9 off-size drafts to their room, alone or
all together, and d3_CornerCB's +1 / d2_RedrawView's -1 relocation, moves no TL survivor (round 10's sv_TabButtonRow
lever is gone with the array changes since). So rows 3..5 wait only for the array's composition, row 6 for the exe, row 7
for its owner; row 2 alone waits for draft work.

What the drafts must reach for the layout (row 2): the 9 sizes above (16-aligned COMDAT = the room in decompanion/addrs/tl.txt);
their relocation counts do not move any survivor (tested for the two known deltas). With them, the game part ends at
the image's address once the four game survivors (row 3) are right; the library part then needs row 4.

### Row 5: the TL's /OPT:ICF fit, this round

`icfs pads` (8 invented COMDATs before one element, keys 16a / r <= a, hill climb, 15 restarts) at d8_vesa's end
(element 416), d3_fl (827) and shp (1439): best 58, 59, 59 of 66. A fit needs more invented code at more places than
any single TL-only unit plausibly lost, so none is applied (as round 10).

### Row 6: mss32 jointly with the exe, this round

`tools/iat/mss32joint.py`: all mss32 contributions share one sort key, so per target LINK permutes the batch's 51
positions in a fixed way; 2700 placements of the 20 hidden imports give both images' mss32 order (both 31/31), none
with a hidden import before AIL_startup (the exe's has sfx_SetRedistDir and sfx_MsCount there). `tools/iat/sfxfit.c`
then judges the exe's 7 /OPT:ICF groups for arrangements of sfx's wrappers in those placements (array from a /VERBOSE
relink of the exe, `tools/icf/tl_link.py exe`; the model gives the exe link's survivors 7/7):
- the wrappers' current bodies, any of the 2700 placements, random places / key permutations (4.5 million trials): no
  arrangement keeps the exe's survivors; group 4 (rmsg's `return` pair, 16,0) never comes out right;
- only the moves a placement forces (the 19 placements within 8 moves, the 505 within 10), the movers' keys varied
  (16-byte ones to 16..64 x 1..3 relocations, or every mover +-16 / +-1): 5 hits in 6 million trials, each with a
  wrapper at (16, 4), which no 16-byte function reaches (four DIR32 / REL32 operands need 20+ bytes);
- the two wrappers before sfx_Startup kept there without an mss32 call and two new wrappers placed: no hit (group 1,
  sv_ReturnZero's 20 copies, is right in 1 of 100000);
- TL-only levers (the TL's own hidden imports in other DLL batches, Rich Import0 x224 kept): no single or double swap
  of main_PaintWindow's three hidden USER32 imports against an import anywhere in the game's batches gives the TL's
  full table; any single extra import leaves mss32 at 12/31.
Applied and reverted: a placement that kept 7/7 under icfsim's old rule (sfx_SetRedistDir / sfx_MsCount at 32,1,
8 wrappers moved) changed the exe's image (.text 424 bytes): the exe's bio_wr_i / bio_wr_f are not neighbours in
bio_rw.obj (bio_wr_v3 / v4 between them), so the image tells them apart; icfsim marked every same-object pair free.
Fixed: icfsim marks a pair free only when the two COMDATs are neighbours (the exe's gm_SumListAmounts / Money are).
`icfs anneal` over the exe's 9 invented bodies (udp_LocalAddresses, ch_SlowDown, chc_ArgFloat, vfs_RealFileSize,
sfx_GetSamplePos / GetStreamPan / ActiveSamples / SetRedistDir / MsCount; `fix` keys, +16 / +1 steps) on that
8-move arrangement, 3 x 3 restarts: 6 of 7 at best, group 5 (bio_wr_i, 32,1) never. So row 6 needs other levers in the exe as well (the exe's other invented knobs: chc_ArgFloat, udp_LocalAddresses,
ch_SlowDown, vfs_RealFileSize, sfx's sized wrappers), one search over the exe's whole fit with the joint placement as
a constraint.

### Row 7: d2_Quads, this round

LINK experiments (scratch, the toolchain's CL / LINK, /OPT:REF): a common that a later command-line object or a library
member defines larger stays with the object of its first complete tentative definition; `T a[];` (incomplete, no
extern) does not make its object the owner. So the image's place (after udp's group, before the d3dx8 members' .bss)
needs the first owner in link order before udp (bio, bio_rw, bmp: none includes a d2 / shp header) or an object first in
link order whose code is all removed (the place of surf.obj, the TL's code-less 154th object, is free: the image does
not fix it). No source form with evidence found; open.

## /OPT:ICF survivors (measured 2026-12-12, after 67d42d39)

dcp compares a relocation by the name it reaches, and a folded group's names all reach the survivor, so it does not
see which copy our link keeps (every caller of the groups below is byte for dcp and in decompanion/matched/tl.txt). The raw
image does. tools/icf/tl_image.py reads the image's survivors from its bytes (a walk of our link's library
contributions in link order over the original's .text, relocations masked; the game's from decompanion/addrs/tl.txt) and saves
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

Round 37 (top): solved for the TL with a TL-only joint placement of sfx's removed wrappers (31 / 31).

Round 26 (top): the 2700 joint placements and the search of the exe's /OPT:ICF fit over them.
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

Superseded by round 26's table at the top (2026-12-13: .text +0x40, the drafts' net +32 and the library's +32).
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
| ai_TutorialInitChapter3 | 0x567b90 | never byte in the TL: an open declaration-set case (polish pass and round 17, at the current headers: byte with 41, 43, 51 or 59 dummy externs right before it, mod 64; sv_t's known sensitive chapter, vc6-matching.md). Round 17's padding (41 in front, 23 behind under DCP_TARGET_tl) was reverted in round 18: no dummy padding, the set is fitted once at the end with the final headers (tools/tl/declscan.py) | from +0x88b: the registers of the float constants stored into the step records (0x420c0000 in edi in the image, 0x428e0000 in ours) |
| cm_RunCouncilSession | 0x4c7160 | byte since round 87 (a TL-only dead `left = 0`); before: never byte in the TL (4 bytes differing with 6, 7, 10..16 or 21..53 dummy externs right before it, 5569 / 5570 with the others, mod 64; re-measured 2026-12-12, with cm_RandomCitizenModel's local in front) | +0x145e after the holder rows' loop: the image reloads `mov esi, [esp + 0x20]` before `mov ebx, [esp + 0x24]`, ours the other way round, under every set; tried: the shown flag, the nested ifs, the row step, a named count |

Round 23 (2026-12-13, the declaration-set phase begins; the survey, then plausible header forms). Measured at 0103d325
(8450 / 43). Two probes, both report only, never committed: `climb.py NAME --target tl --declset` (N = 0..63 dummy
externs right in front of the function, dcp try) and `tools/tl/declunit.py unit U` (N dummies at the very top of the
unit, the unit compiled alone into build/declunit/, every function of it compared with the image, relocations masked).
The two give different sets for the same function: the code depends on the ordinals of the globals the function
addresses as well as on its literals', and dummies at the top shift the headers' globals, dummies in front of the
function do not. So a count is only meaningful with its position; a lever is judged where it would stand.

Survey of the 43 TL drafts: 35 are not declaration-count sensitive (their bytes are the same for N = 0..63 in front):
d8_EnumAdapters, d8_CreateDevice, d3anim_CalculateAnimNormals, d3anim_WriteVerts, d3anim_GetMesh, d3fl_BuildLayers,
d3fl_PrepareWater, d3fl_Prepare, d3_CornerCB, d3iot_ExpandVerts, d3_GetBoxVerts, d3s_ShadowTriangle,
d3s_TerrainShadowMesh, d3s_MeshFromMap, d3sky_DrawLayer, d3sm_ShadowCB, d3sm_Build, d2_DrawSlider, d2_DrawTextLine,
d2_DrawWindowText, d2_DrawWindow, d2_CreateWindow, d2_OpenForm, d2_RedrawView, d2_ReadBmpPixels, d2_MakeSurface,
d2_PlanTiles, d2_LoadBank, d2_QueueShape, init_SetDetailLevel, sv_ButtonRow, sv_TabButtonRow, ai_AlchemistCandidates,
ai_CreditListWindow, ai_ShowBldCarts. d3iot_LoadBGF is sensitive but at its best now (1 byte for N = 0..49, 57..63; 5
at 50..56). The other 7 (differing at N = 0, best, the N where best; "front" = right before the function, "top" =
before the unit's includes; mod 64):

| draft | unit | N = 0 | front: best at | top: best at |
|---|---|---|---|---|
| d3anim_CreateMorphAnim | d3_anim (TL) | 8 | 0 at 36..38, 41..57, 59 | 0 at 42, 44..57, 59 |
| ai_CalcMeisterWache | ai | 10 | 0 at 15, 18..37, 42, 43 | 0 at 12..15, 18..34 |
| ai_CalcMeisterDiebe | ai | 10 | 0 at 3..5, 29, 30, 50, 51, 56 | 0 at 3..5, 17..24, 36, 42..44, 57 |
| ai_CharInfoPanel | lcamt | 4 | 0 at 1, 4..6, 16, 17, 42, 43 | 0 at 4..6, 10..15, 38, 42, 43, 55 |
| ai_ChangeProfessionWindow | lcamt | 9 | 0 at 33..42 | 0 at 33..53, 55..60 |
| ai_TutorialInitChapter3 | tutchap | 38 | 0 at 10, 12, 26, 41, 49, 57 | 0 at 44, 51, 54, 58 |
| cm_RunCouncilSession | cmscene | 5569 (raw -7, al -16) | 4 at 5, 6, 9..15, 20..52 (at the image's size) | the same |

The byte functions of the same units that are sensitive (top sweep; byte at): ai: ai_CalcAngriff 0, 1, 12..16, 37..42,
54..63; ai_CalcMeisterRaeuber 0..10, 16..18, 37, 38, 41..44, 60..62; ai_CalcMeisterFernhaendler 0..30, 62, 63. lcamt:
ai_FillEnemiesTab all but 27..29. tutchap: ai_TutorialInitChapter2 0, 2, 5..9, 12, 14, 16, 17, 21, 27, 29, 31..37, 39,
40, 42, 45, 47, 49, 51, 52, 55, 57, 58, 62. cmscene: cm_RunTrial 0, 3..9, 11, 13, 15..18, 21, 23, 24, 26..38, 41..43,
46..48, 50..53, 58, 60..62. d3_anim: d3anim_CreatePath 0..7, 29..56, 60..63. Per unit, the shifts that make every
draft best and keep every byte function (top; one lever in front of everything): tutchap 51, 58 (at any of its
includes, tutchap.h .. evtc.h, lines 12..121 of tutchap.c, one profile: 43, 55); lcamt 38, 42, 43, 55; ai none (Wache
/ Diebe 18..24 and Angriff 12..16 do not meet: it would need two levers, one in front of Wache and one between Angriff
and Diebe); cmscene 5, 6, 9, 11, 13, 15, 21, 23, 24, 26..38, 41..43, 46..48, 50..52 (cm_RunCouncilSession to 4 bytes
and the image's size, not byte); d3_anim 42, 44..56. The exe is not in these: every lever considered is TL-only
(`#ifdef DCP_TARGET_tl`) or in a TL-only file. Of the casualties, ai_CalcMeisterWache / Diebe have the exe's code in
the TL image (exetldiff class a: the TL's original counts kept them; ours, after the TL's D3SURF / tex_ReloadAll
declarations, do not), the others differ from the exe (class b).

Shared headers are locked (a TL-only declaration in a header shifts every unit that includes it). Swept with N dummies
under DCP_TARGET_tl, every includer compiled and judged (`tools/tl/declunit.py header H BEFORE`): include/d2.h before
d2_HidePicture (46 units): only N = 0 and 62 keep every byte function; every other N drops 1..7 (cm_RunTrial,
ai_TutorialInitChapter2, he_RunBurglary, ls_ReadSaveHeader, gm_LoadTables, rt_EditPointDialog, ai_TransportWindow ..),
gains only ai_CharInfoPanel (4, 5, 6, 10..15) and Chapter3 (12). include/d3_anim.h at its end (76 units, every
casualty unit through ch.h), N = 1..63: only N = 62 keeps every byte function (and gains nothing); the fewest falls
elsewhere are 2 (N = 1..5, 7, 60, 61: two of ai_CalcAngriff, cm_RunTrial, ai_TutorialInitChapter2, he_RunBurglary,
rt_EditPointDialog); the drafts become byte at ai_CalcMeisterWache 15, 18..37, 42, 43; ai_CalcMeisterDiebe 3..5, 29,
30, 50, 51, 56; ai_CharInfoPanel 4..6, 10..15, 38, 42, 43, 55 (each with 2..9 falls). include/d3.h in front of D3SURF
(114 units), N = 62, 63, 55, 56, 1, 2: each drops 1..6 (62: d3_AddFLChunk). So no header form steers one unit without
moving the sensitive functions of the others, and the TL's TL-only prototypes now declared in callers (main.c's d2 /
d3 reset functions, sv.c's d2_LoadPicData / d2_DecodeShape32 / d2_QueueQuad, d3_engine.c / d3_mir.c / d3s.c's
d3anim_GetMesh ..) stay where they are until a fit can move several headers at once.

Concrete forms tried:
- The TL's public d3_anim declarations in include/d3_anim.h (the D3ANIMVERT record d3_interface.c and d3_anim.c both
  define, d3anim_WriteVerts which d3_interface.c declares, d3anim_GetMesh which d3_engine.c, d3_mir.c and d3s.c
  declare; named parameters as the header's others; k = 10 + 9 + 5 = 24): 9 byte functions fall (ch_GetNewPath,
  d3anim_CreatePath, ai_CalcMeisterRaeuber, gm_LoadTables, main_RoundReport, ai_TutorialInitChapter2,
  ai_ProductionWindow, ai_HelperBook, ai_TransportWindow), ai_CalcMeisterWache byte. Not taken. The other plausible
  counts of the same declarations (D3ANIMVERT alone 10, with WriteVerts 19 / unnamed 15, all three unnamed 18,
  d3anim_GetMesh alone 5 / 3, with all five TL functions 34) each drop 2..7.
- The TL's D3SURF without our keys / tris (the TL's own form, box and pts only): shared exe code still compiled into the
  TL (src/d3_vtx.c, src/tl/d3_engine.c's exe helpers) reads keys / tris; not compilable without changing those.
- tutchap.c without dd_vesa.h (the TL has no dd_vesa; tutchap uses none of it): Chapter3 38 -> 98. With d8_vesa.h
  instead: does not compile beside the exe's <d3d.h> / d3_vec.h (D3DXMatrix* redefined).

Fitted (byte, nothing fell): d3anim_CreateMorphAnim. Its four copies of the morph frames' arrays were a static
__inline function, ours (its comment said the original has no function for it); the TL's d3_anim.c now writes them as
a macro D3ANIM_COPY3 like the unit's other copies (D3_COPY in d3.h, D3PATH_COPY in d3_anim.h, D3ANIM_COPY_TO in the
TL's d3_anim.c): size, source and destination through temps, in that order (the other five orders change the code,
122..2122 bytes). With the function still defined beside the macro nothing moves (8); without it the count in front of
CreateMorphAnim drops and it is byte. The exe's d3_anim.c keeps the function: the same macro there drops the exe's
d3anim_CreateMorphAnim (16 bytes), so the exe's count needs it (ours, as before).

Left (no plausible lever found): ai_CalcMeisterWache / Diebe (ai.c: no TL-only text; two levers needed),
ai_CharInfoPanel / ai_ChangeProfessionWindow (lcamt.c: the TL's changes in it are code only, no declaration; lcamt.h's
one extern is the TL's too: the TL image keeps ai_AmountTabCount's 8 unnamed inside gm_SpecialItemGroups' extent),
ai_TutorialInitChapter3 (tutchap.c: no TL text; its include list is the exe's), cm_RunCouncilSession (not byte at any
count: the +0x145e reload order stays; cmscene.c's TL text is code only). climb's `if (0)` id shift (`--last-resort`,
round 1) moves nothing in ai_CalcMeisterWache, ai_CalcMeisterDiebe or ai_ChangeProfessionWindow: they are count cases
only. They wait for a fit over several headers at once (the final TL headers: the TL-only prototypes and records now
declared in their callers, moved to their owners' headers together), judged with the whole build.

Round 24 (2026-12-13, the TL's final headers fitted as one; report tools: tools/tl/declfit.py, which compiles every
TL unit a combination of header / source edits reaches in a copy of include/ and src/ under build/declfit/ and judges
each function against the image, relocations masked, cached per unit text; and per-unit N-dummy sweeps at each
include line). Inventory of the TL-only declarations local to their callers whose owner header reaches a
count-sensitive unit (other TL locals: in units no sensitive function sees, or on D3D8 types the shared headers
cannot name): d3s.h: d3s_UpdateShadows / d3s_DrawShadows (k 5, d3_engine.c), d3s_ReleaseTargets / FreeAll /
CreateTargets (6, twice in d3_engine.c), d3s_TextureSizeVar / d3s_MaxTextureSz (2); d3_sky.h: d3sky_FreeBuffers /
CreateBuffers (6, d3_engine.c); d3_tools.h: d3t_Release / CreateWeatherBuffers (4, main.c); d2.h: d2_Lost /
ResetScreenSurface (4, main.c), d2_LoadPicData (5 named / 3, sv.c); gfx.h (surface.c's owner header in the exe):
d2_Lost / ResetRenderTarget (4, main.c), d2_Init / ReleaseRenderTarget (4, d2.c); shp.h: d2_QueueQuad /
d2_SetQuadColour (22 / 12, d2.c and sv.c), d2_Init / ExitShapes (4, d2.c), d2_DecodeShape32 (9 / 5, sv.c);
d3_engine.h: d3_ResetDevice (2, main.c), d3_ClipObject (7 / 4, d3_mir.c); d3_fl.h: d3fl_Prepare / DrawTiles /
DrawWaters (11 / 7); mem.h: pool_Clear (3 / 2); d3_light.h: d3_LightCollect (5 / 3), d3_LightSetup (11 / 6),
d3l_Visible (1); d3.h: the TL's five-parameter d3_SetBlendState for the exe's three (+4 / -1, six callers);
d3_anim.h: D3ANIMVERT (10, d3_interface.c and d3_anim.c), d3anim_WriteVerts (9 / 5), d3anim_GetMesh (5 / 3).
d3_d3d.h, d3_mir.h, d3_par.h, ts_texture.h, d8_vesa.h reach no count-sensitive unit.

The model: within a unit only the count in front matters, per regime; the regimes are bounded by the globals the
sensitive functions address. Sweeping N = 0..63 at the include line through which each candidate header enters every
sensitive unit, the keep sets are position-free in most units; the exceptions: ai (ai.h's globals up to ai_Chars:
every candidate header lies after them), lcamt (before L125 keep 0..26, 30..63, after all), f3gmt (in the header
region 0..4, 6..7, 9..13, 48, 50..63, after f3gmt.h 0..4, 6..7, 9..63), d3_anim (before d3_light.h 0, 46..56, 60..63,
after 0, 36..38, 41..43, 46..56, 60..63), main (d2.h's region 0..29, 31..43, 57..63, from gfx.h on 0..18, 32..43,
57..63), d3_int_io (mem.h). The search over every subset and spelling of the inventory (keep sets at the headers'
positions, both regimes required where a unit sees two): 352 combinations keep every byte function, each gains
ai_CharInfoPanel only (lcamt total in 4..6, 10, 11). Applied (judged with the whole build, nothing fell):
d2.h d2_Lost / ResetScreenSurface and d2_LoadPicData(int, char *) (named, lcdom's ai_TransportWindow falls),
d3_tools.h d3t_Release / CreateWeatherBuffers, shp.h d2_QueueQuad, d2_SetQuadColour, d2_Init / ExitShapes and
d2_DecodeShape32 (the shape functions d2.c and sv.c declared; cmscene, which only shp.h separates, keeps cm_RunTrial).
lcamt's total 11. The rest of the inventory stays in its callers.

Why the others stay drafts (each a count constraint between units that share all of the candidate headers):
- ai_ChangeProfessionWindow: needs lcamt's total in 33..42. lc, lcamt, lcdom and trialwin include every candidate
  header (they differ only by lcamt.h / lcdom.h, which hold no TL text), so their totals are equal; lcdom's
  ai_PersonnelBook keeps 0..29, 44..63 and trialwin's ai_AccuseWindow 0..36, 49..63. No total serves both.
- ai_TutorialInitChapter3: needs tutchap's total 43 or 55 (after tutchap.h). svtip includes the same candidate headers
  as tutchap (bmp.h, dd_vesa.h, evtc.h, tutchap.h hold no TL text), and its ai_BookmarkWindow keeps 0..46, 59..63, so
  43. Then the lc group (+ d3_light.h, d3_fl.h) must sit in its keep set and ai, f3gmt, d3_io_fl, main, ls, rt and
  he_c in theirs: the inventory's counts reach this only together with ai's 19..21 (below), and every such
  combination judged with the whole build dropped cm_RunTrial, gm_LoadTables and d3anim_CreateMorphAnim (f3gmt in
  its header regime; d3_anim, where d3_anim.h's D3ANIMVERT / WriteVerts lie before d3_light.h's regime boundary).
  With free counts per header (no evidence) the model finds forms (d3_pose.h 13, d3_light.h 23, gfx.h 15, d3_sky.h
  15): not taken, no TL declarations exist for them.
- ai_CalcMeisterWache / Diebe: after ai.h only the total counts (every include line from L23 on gives the same
  profile): Wache 19..21, Diebe 56, never both; both need a shift in front of ai.h's globals as well (from ai.h's
  top up to ai_Chars: 4..8 with total 56, or 25..30 with total 83..88; a 64 x 64 sweep), where the TL has no text.
  Wache alone needs ai's headers (d3.h, d3_engine.h, d3_fl.h, d3_anim.h, mem.h) at 19..21: the d3_anim.h forms
  (D3ANIMVERT + WriteVerts 19) with d3_light.h 16 make Wache (and Chapter3) byte but drop the three above. The exe's
  ai.c compiled with the TL's flags and the exe's headers (/MT changes the CRT headers' declarations in front of
  everything) gives Wache byte, Diebe 11: the TL original's counts were its own.
  Round 25: /MT is the TL's at compile level (notes/build-reasons.md, Target tl, cflags: gzio's four `call _errno`);
  ai.c without /MT alone moves none of its functions, so that gain came from the exe's headers, not from /MT.
- cm_RunCouncilSession: no count at any candidate header's position in cmscene makes it byte (the +0x145e reload
  order, as before).

Sizes (round 5 of the polish, 2026-12-12; raw = the function's bytes, al = its 16-aligned COMDAT): two of these
casualties change the image's layout as well, so their size is part of the final fit. cm_RunCouncilSession ours 7050
(al 7056) against the image's 7057 (al 7072), raw -7: the voters loop's 1 is the constant in edi in the image (`mov
edi, 1`, the exe's code from the same source) and a 0 in ours, plus the +0x145e reload order. gm_LoadTables is byte
since round 8 (a pointer to the extensions field under DCP_TARGET_tl, f3gmt.c). The other rows are at the image's size
(ai_CharInfoPanel, ai_TutorialInitChapter3, ai_CalcMeisterDiebe, ai_CalcMeisterWache, ai_ChangeProfessionWindow:
raw +0; d3anim_CreateMorphAnim is byte since round 23).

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
With he_RunDueNow and he_AllocDueInTwo at their TL places in he_person (tl:0x5318e0 / 0x5320e0) d3t_InflateObjectTree,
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

## Round 82 (2026-12-15): d3iot_ExpandVerts byte (dcp 12 -> 0)

Exe and server image=equal; TL byte 8485 -> 8486, drafts 8 -> 7; no listed item fell. d3iot_ExpandVerts
(tl:0x440fd0, unit d3_io_t, src/tl/d3_io_t.c, room 1232): dcp 12 -> 0, masked 0 -> 0, size 1232 = room. Raw image:
.text 3736 -> 3724, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (total 3770 -> 3758). Scratch r82 (v1.txt).

- **Re-measured**: 12 on today's base, all `[esp + X]` (six instruction pairs). Frame map (local offset = esp
  offset - pushes - 0x10; c2frame index k at (k - 1) * 4): ours cnt 0x1c (with the first walk's corner pointer
  tmp@469.2), refs 0x18, b 0x08 in both walks; the image cnt and refs 0x08, the first walk's b 0x18, the second
  walk's counter 0x1c (with the corner pointer). A merge (cnt / refs) and a split (b per walk) at once.
- **Packer replay**: refs + cnt as one variable (count 6) lists before tmp@475 and opens index 3; b of the first
  walk (count 3) opens index 7; the second walk's counter (count 3, tied with tmp@469.2, which is earlier in the
  walk) joins index 8 from the backward search. Each change alone: merge 30 (round 47), j alone 24 (round 18).
- **Lever**: one pointer refs for the counts and the rows (`refs = mem_Alloc(..)`, `mem_Free(refs)`, `refs =
  mem_Alloc(..)`) and the second walk counted by j (b only in the first walk's inner loop): byte at the first
  compile (`dcp try`, three variants). Real source (no fit); the round-18 comment "b counts this loop" removed.

## Round 83 (2026-12-15): d3sky_DrawLayer byte (dcp 10 -> 0)

Exe and server image=equal; TL byte 8486 -> 8487, drafts 7 -> 6; no listed item fell. d3sky_DrawLayer (tl:0x44e5c0,
unit d3_sky, src/tl/d3_sky.c, room 592): dcp 10 -> 0, masked 2 -> 0, size 592 = room. Raw image after: .text 3714,
.rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (total 3748). Scratch r83 (want.py, gen1.py, v1.txt, trace0/1.txt).

- **Re-measured**: 10 on today's base, one swap at tl:0x44e6b3: the image `mov [esp + 0x10], edx` (right - left for
  dx's fild) before `mov esi, [ViewportInfo + 4]` (top for dy), ours the other way.
- **Trace** (`c2sched.py trace`, block 9): the store (node 6) h 27, prio 221184; the top load (node 11) h 20 +
  65536 = 229376; both ready in cycle 3, the load wins slot 0. Hacks against the wanted listing (want.py: ours
  with the two lines swapped): `h9:6:8192`, `l9:11:12:-1`, `l9:13:14:-1` MATCH; +1 on dx's fild / fmul / fstp
  edges moves other code. So: dx's chain one higher, or dy's one lower.
- **Lever**: `dx = ((float)(right - left)) * 0.14285715f;` byte at the first compile (variant 18 of 18): the
  paren keeps a live 263 between the fild and the fmul (trace1: node 8, op 263), h(store) 27 -> 28, prio tie
  229376, the store is the earlier node. 15 dy spellings (paren cast, double casts, operand order, neg, / 5.0f)
  stay at 10 or 15. Marked ours in the comment (the image proves only the order).


## Round 84 (2026-12-15): d2_DrawWindowText byte (dcp 7 -> 0)

Exe and server image=equal; TL byte 8487 -> 8488, drafts 6 -> 5; no listed item fell. d2_DrawWindowText
(tl:0x45fc20, unit d2, src/tl/d2.c, room 6080): dcp 7 -> 0, size 6080 = room. Raw image after: .text 3707 (before
3714), .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (total 3748 -> 3741). Scratch r84 (lst.py: the hit test's
listing per variant against the wanted one; rmw2/: a c2rmw proxy with C2NORECOMB / C2DUMP / C2RECLOG; v1..v10.txt).

- **Re-measured**: the 7 dcp bytes are all there is: `dcp diff` (full text) differs only in the object walk's hit
  test, tl:0x460fef..0x461015, three spots: ecx / edx swapped in `width + d2_HelpX > o->x` (the image: width in
  edx, o->x in ecx), `mov edx, [o + 0x18]; add ecx, edx` (ours `mov ecx, [o + 0x18]; add ecx, edx`: the sum into
  the load) and the FontHeight / HelpY loads' registers. One cause: the sum's operand order.
- **The exe's form** `id += o->w` (round 12 had it): every register the image's, but the o->w load folded
  (`add ecx, [eax + 0x18]`, 2 bytes shorter). Read in c2.dll: the RMW split does make `mov edx, [o + 0x18]`, and
  FUN_107164e2 / FUN_10717557 merge it back after scheduling because it is the add's immediate predecessor; with
  the merge switched off (proxy) the exe's form is the image exactly. Nothing can stand between the two inside one
  block (labels end blocks), so the image's load is no split: it is a load tuple of its own.
- **Lever**: `id = o->x + (o->w ? o->w : o->w);` (OURS-FIT, round 62's no-code zero test): the field becomes a
  temporary, o->x (a temporary too) sorts first, the load stays in edx. Byte at the first compile. Also byte here
  but d2_DrawWindow falls (fild / fdivp for its fidiv at tl:0x461875): `v ? v : 0`, the ternary as the first term;
  byte without that: `v != 0 ? v : v`, `!v ? v : v`. ~60 other forms (casts, volatile, locals, labels, self stores,
  dead copies, other variables for id, `id += ..` spellings) stay at 7 or fold (893 after the 16-byte shift).

## Round 85 (2026-12-15): d3anim_CalculateAnimNormals byte (dcp 6 -> 0)

Exe and server image=equal; TL byte 8488 -> 8489, drafts 5 -> 4; no listed item fell. d3anim_CalculateAnimNormals
(tl:0x42e160, unit d3_anim, src/tl/d3_anim.c, room 2064): dcp 6 -> 0, masked 6 -> 0, size 2064 = room. Raw image
after: .text 3701 (before 3707), .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (total 3741 -> 3735). Scratch r85
(shift.py: C2IDS_IDSHIFT scans; scan_m7.txt; meas.py: full-text variants by the box loop iv's id and neutrality;
v1.py / v2.py: loop forms; e1..e3.txt: `c1ids solve --edits` files).

- **Re-measured**: the six SIB swaps of the first box loop, all one cause: `27c(i,#c0)` at 0x807 (rank 1095, 30 C1
  blocks), needs id & 0x3ff = 0 (the oracle: 807:800 and 807:400 byte; moving the a->frames base temp's residue
  instead gives 24 / 30).
- **Shift scan** (`C2IDS_IDSHIFT=0xLO:0x100000:-0x7`, LO 0x3c0..0x808): byte for every LO in 0x3ff..0x807 (behind the
  packed loop's `i * 3`); earlier LO 27 / 3. So any 7 entries fewer behind rank 63, nothing else.
- **Levers** (`c1ids solve --edits`, 0.1 s per edit; meas.py): the three chained initialisations as single stores in
  x, y, z order, -2 each, neutral (other orders change the code; half splits -1); 350 generated mutants only add
  (parens +1 / +7 / +9, counters +7..+154). The seventh: loop forms per loop on the split text (8 forms x 5 loops):
  only the frame loop as `f = 0; if (0 < a->nframes) do { .. } while (++f < a->nframes);` gives -1 neutral (0x800,
  byte at the first dcp try). Committed with the do-while marked OURS-FIT; the splits are plain source.
- Round 45's "every neutral edit shifts up" held for its edit set (casts, alloc spellings, frame pointers); the
  removals are store chains and the loop form, which it had not measured.


## Round 86 (2026-12-15): d2_OpenForm (dcp 4 -> 4; a second index variable; the rest proved to need a walk lever)

Exe and server image=equal; TL byte 8489/8493, drafts 4; no listed item fell. d2_OpenForm (tl:0x463d60, unit d2,
src/tl/d2.c, room 2320): dcp 4 -> 4, masked 7 -> 7 (3 of them mask artifacts at +0x9e / +0x1ea, dcp-equal), size
2307 = image. Raw image unchanged: .text 3701, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (total 3735).
Scratch r86 (map.py / hunks.py: one compile under C2IDS_IDMAP / IDSHIFT; scan.py: uniform shift scans; var.py:
text variants; probe2.py + feas.py: per variant the five deciding ids and the feasible uniform shifts; fq.py: the
feasible ranges per id; mscan.py: climb mutants measured by those ids).

- **Re-measured today**: all four differing stores are `[ecx + edx]` for the image's `[edx + ecx]` at +0x552 /
  +0x560 / +0x581 / +0x58f, one cause: the CSE temporary `o * 0x2f4` (0x4be, hash 0x2f80) sorts before
  d2_Objs_ptr (0x2f, hash 0x5e0). Round 45's "two hang on the global, two on windows" no longer holds.
- **One temporary, two orders in the image**: the text item's stores (tl:0x46439f `[edi + edx + 8]`, tl:0x4643b3)
  use the same temporary 0x4be (`c2ids --keys` at both lines) and the image has the OTHER order there (temp first).
  Mapping 0x4be into the window fixes the four and breaks those two. VC6 makes one CSE temporary per expression
  text, so the original had two index variables. With a second name in either branch (`pic = d2_WinOpenPic(..)`,
  or `idx = d2_CreateWinText(..)`, same code and ids) the map 4be:400 is byte. Committed as `pic` (ours which
  branch). Code-neutral (dcp 4, masked 7).
- **What is left is one id window against two order relations** (now Qp 0x4be = pic * 0x2f4, Qt 0x4ce = o * 0x2f4,
  B 0x408 = view * 0xaf (rank 0x28, the version-0 parent statement), A1 0x85d and A2 0x90e = the version-2 and
  version-0 parent loads re-expressed on the record pointers in the strength reducer's second walk): need
  (Qp & 0x3ff) <= 0x17, (Qt & 0x3ff) >= 0x18, (B & 0x3ff) < (A1 & 0x3ff) and < (A2 & 0x3ff) (tl:0x463fe4 /
  tl:0x463faa + tl:0x464662). With today's distances no uniform shift meets all (fq.py); feasible: a uniform shift
  of -0xab..-0xb6 (or +0x34a..+0x359) together with A2 - A1 smaller by 0x59..0x105 entries (A1 - Qp at most ~0x54
  smaller). Checked on the compiler: pic variant + `C2IDS_IDSHIFT=0x3e0:0x100000:-0xb0` + `C2IDS_IDMAP=90e:7d0` is
  byte (masked 3 = the artifacts); the shift alone or with 90e:800 leaves +0x63f.. / tl:0x463faa.
- **No lever for A2 - A1**: between them lie the use-rewrite pass of the loop's `27c(i,#4)` family (the
  `d2_Views_jzo5[view].wins[i]` reads, ~0x69 entries) and seven version-2 field merges onto the parent's IV (4 each).
  Measured: 30 hand variants (field reads by r / by index per call, the parent store through ww / d2_LastWindow /
  win, the version-read branch order, r assigned per branch, nwins spellings) and ~1400 climb mutants (4 seeds):
  every code-neutral one moves A1 and A2 together (-2..+8; r2idx at tl:0x46401a's call: A1 +8, A2 +0xe); the ones
  that bring A2 near A1 (version-0 fields through r: A2 0x85d..0x861) change the record pointers' IV choice
  (masked 238), the version-2 ones (69). A local for the version-0 parent (the exe's `idx`) is code-neutral but
  turns that sum into (local, B), which needs (B & 0x3ff) < id / 2, i.e. a local id >= 0x6b1: unreachable (locals
  end below 0x3e0). d2_Objs_ptr's id cannot leave its block (21 C1 symbols in the class, 0x20..0x34; the C2
  address constants follow from 0x35 and overflow to 0x360), so the global side gives at most q <= 0x19.
- Open: a code-neutral source form that drops 89+ entries from the second walk between the version-2 parent load
  and the version-0 one (equivalently: the d2_Forms0 family's merges before the wins[i] rewrite), then a dead
  block / entry count for the shift.

## Round 87 (2026-12-15): cm_RunCouncilSession byte (dcp 4 -> 0)

Exe and server image=equal; TL byte 8489 -> 8490, drafts 4 -> 3; no listed item fell. cm_RunCouncilSession
(tl:0x4c7160, unit cmscene, src/cmscene.c, shared with the exe, room 7072): dcp 4 -> 0, masked 3 -> 1 (the
row left at +0x169e is the harness's relocation artifact, equal in dcp), size 7072 = room. Raw image after:
.text 3697 (before 3701), .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (total 3735 -> 3731). Scratch r87
(lib.py: in-process compile + fmasked, ~0.3 s a variant; sw1.py: the dead-assignment sweep; sw2.py: its forms).

- **Re-measured**: one swap after the elections' holder rows loop (tl:0x4c85be): the image reloads esi
  ([esp + 0x20]) before view's ebx ([esp + 0x24]), ours the other way round. The exe's byte copy (0x4da284) has
  ours: the two originals differ here.
- **Lever**: the dead-first-assignment sweep (notes/vc6-matching.md, "Loop-exit reloads swapped, solved by a dead
  first assignment"): `v = 0;` / `v = v;` before `saved = *a;` and `v = v;` after it, for every scalar local.
  left and viewBottom (all three forms, also `left = 0` as a declaration initializer) are byte; loaded / viewLeft
  give 11, k / kind / n / nh / view 13, the rest = control. In the shared text the exe falls (the swap moves there
  too), so it is TL-only: `left = 0;` under DCP_TARGET_tl, marked OURS-FIT. Not traced to the record stack.
- The older verdicts (round 8 "declaration count", 45 / 46 "scheduling", 47 "the reload order") named the symptom;
  none had run this sweep.

## Round 88 (2026-12-15): d3s_TerrainShadowMesh byte (dcp 1 -> 0)

Exe and server image=equal; TL byte 8490 -> 8491, drafts 3 -> 2; no listed item fell. d3s_TerrainShadowMesh
(tl:0x44d3d0, unit d3s, src/tl/d3s.c, room 816): dcp 1 -> 0, size 816 = room. Raw image after: .text 3696
(before 3697), .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0. Scratch r88 (t1.c: the dcp try variants,
sect.py: the per-section byte count).

- **The keys** (`c2ids --keys`, line of `if (row[i] & 0x80)`): the sum row + i is two symbols, row id 0x1d (key
  0x103a0), i id 0x1f (key 0x103e0): i sorts first and is the SIB base, `[eax + ebx]`. The image's `[ebx + eax]`
  (row in ebx) needs id(row) > id(i): i mentioned before row. Not the second sort of a temporary (round 70's
  reading): both operands are plain symbols in every phase; ids by first mention, so declaration order (round 70,
  3 forms) could not move it.
- **Lever**: the vertex loop counts with i instead of a separate xi (`for (i = rect[0]; i <= rect[1]; i +=
  step)`, `g->height[g->size * zi + i]`), as the sibling d3s_MeshFromMap does: i is then first mentioned in the
  vertex loop, before row. Byte at once in `dcp try`, with or without xi declared (xi dropped). A plausible
  reconstruction (the author's own style in the same unit), not a fit.

## Round 89 (2026-12-15): d2_OpenForm byte (dcp 4 -> 0); d3fl_BuildLayers

### d2_OpenForm (tl:0x463d60, unit d2, src/tl/d2.c, room 2320)

dcp 4 -> 0, masked 7 -> 3 (the three left are the mask artifacts at +0x9e / +0x1ea, dcp-equal), size 2307 = image.
Exe and server image=equal; no listed item fell. Scratch r89 (lib.py: variants with the five ids, the distances and
the feasible shifts; selfscan.py; wdiff.py; v1..v12.py the variant files; applyof.py).

- **The bounds as distances** (round 86's five ids; x = Qp & 0x3ff): Qt = Qp + 16 gives 8 <= x <= 23; B below A2
  needs A2 - Qp <= 1023 - x; B below A1 needs A1 - B >= 1025. The tree had A2 - Qp = 1104, A1 - B = 1109, rank(Qp)
  = 222 (& 31 = 30). So: at least 81 + x entries fewer between Qp and A2, at most 84 of them net between B and A1,
  and the base at x - rank(Qp) (mod 0x400).
- **What was wrong in round 86's search**: it looked for an edit that brings A2 nearer to A1 (the family order of
  the merges). That order is fixed (the Forms2 leader is the loop's first statement, so its family merges first
  whatever else is written; c2base lists it), and it was not needed: the bounds ask for fewer entries anywhere
  behind Qp.
- **The 105 entries**: the two block locals `D2FORM2 *r2 = (D2FORM2 *)r;` / `D2FORM0 *r0 = (D2FORM0 *)r;` (ours,
  from the exe's copy, which is a fit itself). Copy propagation re-expresses every expression through them on r:
  55 + 50 walk entries, all between the first walk and the loop's strength reduction, i.e. between Qp and A1. With
  the casts written at the uses (as the slider's `((D2FORM2 *)r)->slen[k]` already was) the code is the same and
  A2 - Qp = 999, A1 - B = 1004.
- **The 21 entries in front**: A1 - B is then 21 short, and rank(Qp) & 31 = 30 needs 10..25 more entries in front of
  Qp anyway. The only lever found that adds entries in front of Qp and none behind is a self-assignment of memory
  (vc6-matching.md, "Id windows as walk distances"): five of them in front of the parent object's store (four
  fields of d2_Objs_ptr[ww->parent], one of ww): Qp - B 182 -> 202, A1 - B 1027, A2 - Qp 1002, x = 18.
- **The base**: 0x720 (57 blocks; the live text has 28 and 25 is below it): the disabled sum at the function's end
  with 82 terms (81..83 do; it had 10).
- All three are OURS-FIT and marked so in the source: the image proves the three operand orders, not the text that
  gave them. Tried and not it (all measured with the distances): the family order of the merges (fixed, above); a
  named index for the parent object's store (forwarded, no entry); `v = v;` of every local in front of every
  statement (1840 variants: only i / view / ww reach the walk, and each adds more behind Qp than in front); zero
  tests; the table form beside the pointer form (pure entries, other code); d2_Objs_ptr's id past 0x3c (which
  would allow x = 30 without entries in front: needs 14 more globals mentioned before it, the function has 21 in
  all).


### d3fl_BuildLayers (tl:0x435210, unit d3_fl, src/tl/d3_fl.c, room 5424): not reached, the cause narrowed

No source change but the comment: dcp 1643, masked 39, size 5424 (image 5419, room 5424), every frame slot the
image's, as before. Scratch r89 (bl.py: variant runner; il.py: the block's IL per variant, now `c2prio.py il`;
b1..b35.py: the variant files; sh.py: unmasked side by side; raw0 / raw_vp / raw_vol / raw_esc.txt: traces).

- **What the image has** (unique pass tl:0x4359a9, blend pass tl:0x4360b4; both blocks side by side with ours):
  `lea ecx, [eax + 1]` (blend: `mov ecx, [esi + 4]; inc ecx`); `mov edx, ecx; imul edx, ebx; add edx, edi; mov
  [v00], edx; lea edx, [ebx + 1]; imul edx, ecx; mov ecx, [v00]; add edx, edi; mov [v10], edx; mov edx, [vmap];
  cmp [edx + ecx * 4], -1`. Ours is the same instruction sequence with ecx and edx exchanged in the two sums (n +
  1 in edx, the sums in ecx), the blend pass with `lea edx, [ecx + 1]` and v10 kept in ecx behind the block.
  v00 is stored and read back from its slot in the image and in ours alike.
- **One fact instead of three decisions**: rounds 58 to 70 read the three probes (n + 1 above the definition
  pieces in each pass, the blend v10 piece unprofitable) as three priorities. With both sums stored through
  `*(volatile int *)&v00 = ..` / `*(volatile int *)&v10 = ..` and every read left as it is, the IL of the block
  is `1 U: w D: s3; c1 U: s3 _y; 2d U: s3 _x; 1 U: s3 D: k2` twice (scratch chains and stores) instead of the
  chains on _v00 / _v10, and all three follow: n + 1 is the only candidate of the block and takes ecx (q137, no
  rival), v10 has no definition piece (so nothing to keep in ecx: the blend reload is the image's), `inc ecx`.
  Result 39 -> 1 at size 5419. Per pass: the blend pass alone with both stores 39 -> 13 at 5419 (the blend pass
  is then the image's, the 13 are the unique block); one store alone does nothing for its pass (v00 only, both
  passes: 62; v10 only: 61; the other mixes 12..50). `volatile int v00, v10;` with the reads cast back gives the same 1; with volatile
  reads 112 (the loads are no longer scheduled).
- **Why it is not the image's text, and not applied**: the instruction left is the first compare of the unique
  pass (tl:0x4359bc / 0x4359c4 / 0x4359c7): image `mov ecx, [v00]` .. `mov edx, [vmap]; cmp [edx + ecx * 4]`, the
  volatile forms `mov ecx, [vmap]` .. `mov edx, [v00]; cmp [ecx + edx * 4]`. Under the queue probes on the plain
  text (`C2AVAILQ=381:2,382:2,431:2;C2SAVQ=297:-1000`, diff 0) v00#9 and vmap#9 are both memory pieces as well
  and the compare is the image's; under every volatile form it is swapped (operand spellings, no-code statements
  between, a volatile read of v00 for the right pair but an unscheduled load: 3). So the image has the candidate
  chains (our text's IL) and its registers come from the allocator's queue, as rounds 58 / 59 said. A volatile
  cast is also no plausible text for two index sums. It stays a probe.
- **What round 89 adds to the proof**: (1) the whole difference of both passes is "the two sums' chains take
  edx and n + 1 takes ecx": one swap per pass, nothing else in 5419 bytes. (2) The block's IL is the same for
  every plain spelling (about 60 more forms on top of round 63's 40; the list by IL class is in vc6-matching.md,
  "Where a statement's value is built decides who is a register candidate"): the definition pieces temp#783 /
  temp#2d1 (5 references, 2560, made in pass 10 where n takes eax) and n + 1 (3 references, 1536, queued in pass
  1 and still waiting then) are fixed by it. (3) The forms that do change the IL are the aggregate ones, and
  they stop half way: an array written through a pointer makes v10 a scratch chain but leaves v00 a candidate
  chain, because v00's value is read again in the block (61 at 5421; slots apart). No kill that costs no code
  ends that forwarding (label, goto, empty blocks, self-assignments through either path).
- **Still open**: the queue order, as after round 63. n + 1 (pass 1, 1536) waits while anything higher is
  queued; the definition pieces (2560) are made in pass 10 by the cut of v00#6 / v10#6 "where temp#929#13 took
  eax" and are served before it. n is in eax in the image too (`mov eax, [esi + 4]` at tl:0x435992, shared with
  the cell test in front of the block), so the cut itself is the image's; what is not known is why its
  definition pieces come out without ecx or behind n + 1. Not a proof of impossibility: every form of the two
  statements is measured, the rest of the function (what else is queued above 1536 when pass 10 starts) is not.

## Round 90 (2026-12-15): d2_PlanTiles without the optimize pragma (byte, dcp 0 -> 0)

Exe and server image=equal; TL byte 8492/8493 as before (the draft d3fl_BuildLayers), no listed item fell.
Round 70's OURS-FIT `#pragma optimize("a", on)` / `#pragma optimize("", on)` around d2_PlanTiles (tl:0x469560) is
gone. Scratch r90 (lib.py: the function compiled without the pragma; v1.py / v4.py: the variants; raw.py: the
raw byte compare with relocations masked).

1. **What the pragma changed**: an alias kill, not a register choice or ids. Without it the listing is the image's
   up to the smaller plan's copy; the recursive call writes the count through &n, and the intrinsic memcpy's
   store through `&sizes[k]` kills n (an address-taken function-scope variable), so `k += n` re-reads it behind
   the rep movsd (`add ebp, [esp + 0x3c]`; n loaded to ecx directly, no `mov ecx, eax`): 5 masked instructions
   (tl:0x4696cb .. 0x4696e7). With "a" the store kills nothing, n stays in eax, `mov ecx, eax` and `add ebp, eax`
   above the rep movsd: the image.
2. **The form**: the count and the plan as locals of the block that makes the smaller plan,
   `{ int nmore, more[8]; d2_PlanTiles(rest, w, h, &nmore, more, 0); if (nmore > 0) { memcpy(&sizes[k], more,
   nmore * 4); k += nmore; } }`: raw byte (416 bytes, the same frame; the block local gets n's dead parameter
   home, `lea ecx, [esp + 0x40]` unchanged). The same with only the count in the block (more at function
   scope). Round 79's rule (he_PatrolStep): a store through a pointer fetched before a block opened (sizes, a
   parameter) does not alias the block's locals.
3. **Measured without the pragma (masked instructions)**: count local at function scope 5 (raw 14 bytes); `i = n`
   copy before the test 4, inside the test 3; the destination pointer first with k += n first 6; `n * sizeof
   (int)`, `sizes + k`, `&more[0]` 5 each; memmove 11 (a call); an element loop 29.

## Round 91 (2026-12-16): every differing byte of the raw image by cause; a third wrong library group; the top of LINK's sort read

Exe and server image=equal; TL byte 8492 / 8493 (d3fl_BuildLayers the only draft, parked, not touched).
Scratch r91 (rng.py: the differing ranges by address and item; attr.py: every differing byte by cause; arr.py /
trace.py / st.py / run.py: the array, a group's way through the partitions, a state's node tree, one key's run;
smalls.py / lay.py / moves.py: the 230 smallest elements after the third partition and every single transposition
/ move of them; tf2.c: tlfit.c with `mov`, `csa`, FORB, now tools/icf/tlfit.c).

**Every differing byte of the raw image at the start of the round** (3726; attr.py: a differing run is inside
one of three address ranges, or it is a REL32 / DIR32 field whose original value points into one):

| cause | .text | .rdata | sum |
|---|---|---|---|
| d3fl_BuildLayers' own bytes (tl:0x4359aa..0x436740; 5 bytes long in its room, nothing behind it moves) | 1643 | 0 | 1643 |
| createmesh's (3, 0) group: ours keeps ??0D3DXCOLOR (first of createmesh's code), the image ??0NeighborInfo<I> / <G>: the run tl:0x5ced47..0x5cf499 lies 16 bytes off | 1823 | 0 | 1823 |
| operands into that run (107 differing runs of REL32 / DIR32 fields in createmesh, cd3dxblt, cd3dxcodec; the two GXTri3Mesh vtables tl:0x619040..0x61910d) | 150 | 34 | 184 |
| cd3dxcodec's (5, 1) group: ours keeps ??1CD3DXCodec_D3DX_A16L16, the image ??1CD3DXCodec_D3DX_A16R16G16B16: the run tl:0x5e65e2..0x5e661f | 61 | 0 | 61 |
| operands into that run (tl:0x5e5765 the deleting destructor's call, tl:0x5e6ddc / 0x5e6dff CD3DXCodec::Create) | 3 | 0 | 3 |
| jmemnobs's two (11, 1) groups (new, see below): the image has jpeg_get_small's code (`call _malloc`) at tl:0x5fadf8 and jpeg_free_small's (`call _free`) at tl:0x5fae03, ours the other way round: the two call fields, 6 calls of them in jmemmgr, inflateInit2_'s pointer | 12 | 0 | 12 |
| anything else | 0 | 0 | 0 |

So the library part is 2083 bytes in three causes, not two: rounds 39..90 counted jmemnobs's 12 bytes with the two
groups.

**The third group (jmemnobs).** jmemnobs.obj's code in section order: jpeg_get_small, jpeg_free_small,
jpeg_get_large, jpeg_free_large, all (11, 1), the same bytes; the get pair calls _malloc, the free pair _free, so
they are two fold groups whose members alternate. The image's order (get's code first) holds for three of the
four survivor pairs; ours was the fourth (jpeg_free_small, jpeg_get_large). tools/icf/tl_image.py's walk masks the
relocated fields, so it saw two interchangeable copies and tl_survivors.json accepts all four members: icfsim's
62 / 64 was in truth 61 of 64. The rule for a fit: jpeg_get_large and jpeg_free_small must not both survive
(tlfit.c FORB=6656:6655, the elements' 0-based indices in this round's `tlfit.py dump`). icfsim.py and
tl_image.py do not know the rule yet: their `same` for these two groups is not proof, the raw image is.

**What decides the smallest keys** (the model is exact, so this is LINK's sort read off icfsim's array; 7284
COMDATs, the game's 4761 first, then mss32, d3dx8, LIBCMT). Every key below (16, 0) is a library COMDAT, and no
game function can have one (cl pads a /Gy function to 16), so no insert ever sits in their runs. Their order is
made by the top of the tree alone. At the start of the round the top was: root pivot (288, 8) (the element at
index 3642), left child [0, 5088] pivot (179, 3), its left child [0, 4179] pivot (7, 0); that third partition
leaves the 230 smallest elements in [0, 229], and below it only library keys meet. VC6's partition pairs the
k-th element from the left that is greater than the pivot (a slot) with the k-th element from the right that is
smaller, so:
- the root sends the library elements behind its crossing (index 5089) into the places of the game functions
  with a key above (288, 8), the last library element into the first such place: library order reversed;
- the second partition does the same from index 5088 down into the places with a key above (179, 3): the head of
  createmesh (the elements right behind the root's crossing, which the root had put between 4180 and 5088) is reversed a second time, and
  what the root left in place (mss32's thunks, d3dxmath, createmesh's first COMDATs up to index 5088, among them
  ??0D3DXCOLOR at 5069) is reversed once;
- the third partition takes every key below (7, 0) from the right in falling position into the first 230 places
  in rising order. Those places are the game's first 230 functions (util, bio, bmp, udp, the head of ch); a place
  the second partition had already filled with a small key (29, 30, 98, 109 at the start of the round) keeps it.
So the 230 elements arrive in library order (cd3dxcodec's destructors at 37..71 in the order of the object), with
createmesh's head in falling order between them, and the nodes below (pivots (6, 1), (4, 0), (5, 1), (5, 0), ...,
all library elements) only peel single elements: a pivot whose node holds a smaller key at its end goes to the
end of the run, the pivot of a node of equal keys goes to its front.
- cd3dxcodec's (5, 1) run: A16L16, R16G16B16, A16R16G16B16, DXT1, DXT2 arrived at 64..68, the last node [63, 72]
  had its middle at 68, so DXT2 came first (right) and A16L16 at 64 was the first plain destructor. Of all 26335
  transpositions and all 52670 single moves of the 230 elements (smalls.py, moves.py: the rest of the sort run on
  each) exactly one move puts A16R16G16B16 first and keeps DXT2, mem_init and the others: A16R16G16B16 in front of
  A16L16. The three come from the same partition in the object's order, so no state with this top can have it:
  with these three pivots the group is wrong whatever the removed functions are.
- createmesh's (3, 0) run: ??0D3DXCOLOR (index 5069, left of the root's crossing 5089) takes the short way and
  lands at 98, the NeighborInfo constructors (5182, 5186) are reversed twice and land at 85 / 83, and the
  partition with pivot (4, 0) takes them from the right in falling position, D3DXCOLOR first. 93 single moves of
  NeighborInfo<G> to the front would do; none is reachable either.
- An insert reaches this only through the top: as a slot of one of the three partitions (it then shifts every
  later pairing of that partition by one: the whole child changes) or as a pivot. **An insert at a node's middle
  index is that node's pivot**: one of the fit's functions moved to index 2090 with the key (96, 1) is the third
  partition's pivot, and the small keys then go down a longer chain ((48, 4), (48, 0), (40, 5), (6, 1)) that
  reverses them differently. Every single move or other key of one of the 31 functions (31 x 4762 places x 699
  keys, the sort pruned to the 11 groups below (16, 0): `tlfit mov`, 30000 sorts a second) gives the 11 small
  groups right in exactly three cases, all of them a pivot: the function at index 2090 with (96, 1), or one at
  index 2544 (the second partition's middle) with (240, 0) or (128, 6). Each costs 15..26 of the other 53 groups.
- So the two groups cannot be repaired on top of round 39's fit: the top has to change, and with it the order in
  which every other run is delivered. The fit has to be made again; that was started and not finished this round.

**The new fit, as far as it got (model only; nothing applied, the sources and round 39's 31 functions unchanged).**
tools/icf/tlfit.c has three new things: `mov` (every single move / other key of one insert, on an array that may
keep only some groups: `awk` the group and want columns of the others to 0, the sort then prunes to their keys),
`csa` (annealing from a state; HARDG groups must stay right and are checked first on the pruned sort; moves: key,
place, both, two places at once, add two, drop two) and FORB (above).
- From the pivot state (function 10 at index 2090 with (96, 1): 49 / 64, the 11 small groups and the 9 above
  (179, 3) right) `csa` with those 20 groups hard is back at 60 / 64 after 40000 steps (10 seconds) and at 61
  after 300000: the many two-member groups are refitted fast. What stays wrong is one of the large groups each
  time: the deleting destructors (28, 2) (30 members, wants R8G8B8's, the first of the object; its run of 85
  lies on both sides of a node whose pivot is a (28, 2) element) or the empty functions (16, 0) (11 members).
- With every large group that is right made hard, `csa` does not move at all (5 states, 1.5 million steps each,
  best = start): a large group is decided by the nodes above it like the small ones, not by a local move.
- Without hard groups and a bonus on the large ones (GW 4000 for the two of 30, 3000 for those of 4..20, 2000 for
  five library pairs; T 1200 or 600 -> 15, KMAX 48, FORB set): two of ten runs reached **63 / 64** within 2.1
  million steps, both with only cd3dxcodec's (5, 1) destructors wrong (A16R16G16B16 at place 27 of its run in
  one), jmemnobs's rule held. The states (`pi a r`, `mid` places, on this round's dump of 7253 COMDATs):
  tools/icf/tl_fit_state_r91_63.txt (25 functions; top pivots (288, 8), (52, 0), (37, 1), (16, 0), (3, 0)).
  The runs were stopped at about 5 of 8 million steps when the round ended.
- Not done: the last group; applying a state (`tlfit.py apply ... mid --write`, then dcp build: an insert with a
  gm_GoodBld store in front of ai_EvaluateProduction is known to cost ai_CalcAngriff, tlfit.c FORBID), the real
  link and the raw compare. A 64 / 64 of the model is only a candidate until the raw image is equal: the
  reference tl_survivors.json has the jmemnobs gap, and other pairs with several accepted members (LockVB / LockIB,
  UYVY / YUY2, ignore_message / init_source) are only as good as tl_image's walk.

**Next steps.** (1) More `csa` runs of the same form from tl_fit_state_r91_63.txt and from random starts (about
25 minutes each for 8 million steps, 10 at once); the (5, 1) group is one of 30 per top, so expect to need some
ten tops with everything else right; a bonus of 6000 on group 8 from the 63 states is the first thing to try.
(2) Apply the first 64 / 64, build, tl_link.py + icfsim, raw compare (rng.py / attr.py); if a pair with two
accepted members turns out wrong in the raw image, add it to FORB and go on from that state. (3) Teach
tl_image.py to compare the relocation targets of interleaved look-alikes so that tl_survivors.json carries the
jmemnobs rule itself.

Raw image unchanged this round: .text 3692, .rdata 34, .data 0, .data1 0, .rsrc 0, headers 0 (3726).

## Round 92 (2026-12-16): the /OPT:ICF fit redone with 11 functions; the raw image differs only inside d3fl_BuildLayers

Exe and server image=equal; TL byte 8492 / 8493 (d3fl_BuildLayers the only draft, not touched); no listed item
fell. Round 39's 31 `icf_*` functions are gone, 11 new ones are in their place (tools/icf/tl_fit_state.txt), and
with them every fold survivor of our link is the image's: icfsim 64 of 64 groups `same`, tl_image.py `library
groups 57, differing 0`.

**Raw image, per section** (bytes that differ from the original; headers equal, file length equal):

| | .text | .rdata | .data | .data1 | .rsrc | sum |
|---|---|---|---|---|---|---|
| before (round 91) | 3692 | 34 | 0 | 0 | 0 | 3726 |
| after | 1643 | 0 | 0 | 0 | 0 | 1643 |

| cause | before | after |
|---|---|---|
| d3fl_BuildLayers' own bytes (tl:0x4359aa..0x436740) | 1643 | 1643 |
| createmesh's (3, 0) group (the run tl:0x5ced47..0x5cf499 16 bytes off) | 1823 | 0 |
| operands into that run (.text 150, .rdata 34) | 184 | 0 |
| cd3dxcodec's (5, 1) group (the run tl:0x5e65e2..0x5e661f) and 3 operand bytes | 64 | 0 |
| jmemnobs's two (11, 1) groups | 12 | 0 |
| anything else | 0 | 0 |

(scratch r91 rng.py / attr.py; a whole-file compare gives the same 1643.)

**The applied fit** (`pi a r` in tl_fit_state.txt, `mid` places on the dump of 7253 COMDATs; key (16 a, r)):

| unit | in front of | key |
|---|---|---|
| src/sfx.c | sfx_NumDrivers | (16, 1) |
| src/tl/d3_io_t.c | d3iot_LoadBGF | (16, 2) |
| src/tl/d2.c | d2_GetPic | (256, 31) |
| src/am.c | ai_SeanceDecide | (112, 14) |
| src/aip.c | ai_DecideNearChar | (32, 3) |
| src/aip.c | ai_DecideCloseChar | (80, 0) |
| src/rt.c | rt_CopyPoints | (224, 15) |
| src/cm.c | cm_SendSkillsChanged | (256, 32) |
| src/amt.c | amt_IsColumnDecided | (208, 14) |
| src/f3gm.c | gm_PartnerStep | (32, 1) |
| src/f3init.c | init_ShowBuildingScene | (144, 16) |

They are minimal functions under CLAUDE.md's removed-code rule (what the units lost is unknown; name, body and
place are ours, the comment at each says so). The top of the sort with them: root pivot (1456, 51)
(he_RunFeastInvitation, crossing 7003), then (128, 13) main_Init, (58, 1), (32, 3), (6, 1); the (5, 1) run starts with
??1CD3DXCodec_DXT2 and ??1CD3DXCodec_D3DX_A16R16G16B16, the (3, 0) run has ??0NeighborInfo<G> in front of
??0D3DXCOLOR.

**How it was found.**
- Round 91's plan first: 10 `csa` runs over all 64 groups from the two 63 / 64 states and four 62 / 64 states with
  a bonus of 6000 on the (5, 1) group. After 3.2 of 8 million steps (T 600 -> 137) every run sat in its start
  state's optimum again; stopped. `tlfit nbh` (new): no single extra function on top of either 63 state makes the
  groups below (16, 0) right, and only 102 of 3.3 million make the (5, 1) group alone right (none with 50 groups).
- The fit in two phases (tools/icf/README.md has the commands). The groups with a key up to (16, 0) (23 groups)
  and cd3dxcodec's two deleting-destructor groups (28, 2) are decided by the top of the tree; the other 39 by
  nodes below. Phase 1: `csa` on an array pruned to those 25 groups (the sort leaves every subarray without one
  of their keys unsorted: 18000 sorts a second), with a slope on the large groups (BW, new: a wrong group costs
  30 per member in front of its wanted one). 34 runs of at most 2 million steps gave 11 states with all 25 right.
  Phase 2: `csa` on the full array from such a state with the 25 groups hard (HARDG): of 20 runs of 400000 to
  1 million steps one ended at 64 / 64 with 11 functions, five at 63, the rest at 55..62. A second 64 / 64 (37 functions)
  came from a 63 by a third run with a bonus on its one wrong pair. Both were applied and linked; both give the
  raw image above. The one with 11 functions is committed (fewer functions of ours).
- A 64 / 64 of the model is the link's 64 / 64 only when the build has every function where the state has it:
  see the three build rules below.

**tl_image.py tells look-alikes apart now** (round 91's step 3). (a) A relocated field is compared when the
target's address in the image is known (an external symbol decompanion/addrs/tl.txt places): jpeg_get_* (`call _malloc`)
and jpeg_free_* (`call _free`) are no longer the same bytes. (b) Two members of different groups that each stand
in some consistent layout but in none together are a pair that must not both survive: the walk finds exactly
three, jpeg_get_large with jpeg_free_small (round 91's), ?LockVB@GXTri3Mesh<G> with ?LockIB@GXTri3Mesh<I>
(createmesh: VB<I>, IB<I>, VB<G>, IB<G> with only removed COMDATs between them) and ??_GCD3DXCodec_YUY2 with
??1CD3DXCodec_UYVY (cd3dxcodec: ??_G UYVY, ??1 UYVY, ??_G YUY2, ??1 YUY2). tl_survivors.json carries them as
`not_with`, icfsim.py calls such a pair `differs`, `tlfit.py dump` prints them as tlfit.c's FORB
(`FORB=5140:5131,6229:6228,6656:6655` on this dump). The other groups with two accepted members are neighbours
with nothing kept between them (ignore_message / init_source: the COMDAT between them folds into jerror's
output_message; NeighborInfo<I> / <G>: three removed COMDATs between; Decode / Encode, _CallMemberFunction0 / 1,
png_set_gray_1_2_4_to_8 / tRNS_to_alpha, the CSimVertexCache destructors, the two Decode of D16 / L16): either
member gives the same image. With the rule in the reference round 91's start counts 60 of 64, as the raw image
said (the two jmemnobs groups, (3, 0), (5, 1)).

**Three things the build did to an applied state** (rules in notes/vc6-matching.md, "Removed functions that
exist only for the link"):
- A function in front of sv_SetPanelEnabled with `extern int gm_GoodBld[732];` cost sv_LoadGroundplan 4 bytes
  (the 37-function state); ten places in a row have the same score (`tlfit nbh` with KEEPKEY=1, PLO / PHI), the
  one behind sv_LoadGroundplan costs nothing.
- he_person.c has two definitions of he_RunFinePayment (the exe's place and the TL's): tlfit.py put the function
  in front of the first, one place off in the TL's object, and the link had 4 wrong groups (GetDevice of
  CD3DXSprite, gm_SumListAmounts, CloneMesh, ResizeDynamicArray; raw image 4791) where the model had 64 / 64.
  find_def now takes the definition nearest below the TL's preceding function. The check that found it: the
  linked array (`icfsim.py --dump`) against the dump plus the state, element by element.
- rt.c: any declaration of gm_GoodBld (file or block scope) costs rt_EditPointDialog 9 bytes (two loads swap at
  tl:0x4ad379); only two places have the score, both in front of it. The function's 15 DIR32 stores go into the
  unit's own rt_EditRoute instead (tlfit.py OWNSYM; same code, same key (224, 15)). f3gm.c, which defines
  gm_GoodBld, gets the `extern` only when the function stands in front of its first declaration.

**tools/icf this round**: tlfit.c `nbh`, BW, hardsetup() shared by `csa` and `nbh`; tlfit.py apply (find_def with
the preceding function, OWNSYM, f3gm's extern, `#` lines of a state file), dump (FORB); tl_image.py (relocation
targets, `not both`); icfsim.py (`not_with`); tl_fit_state.txt is the applied state, tl_fit_state_r91_63.txt is
removed. Scratch r92: p1.sh / p2.sh (the two phases as worker loops), cand1c.txt (the 37-function state),
cand2.txt (the applied one).

**Next steps.** The raw TL image now waits for d3fl_BuildLayers alone (1643 bytes, notes of round 89). Its COMDAT
has the key (5424, 61) in our link, its room's size; a byte version keeps the size, and another relocation count
moves it only among keys of that size (no pivot lies there). Still run `icfsim.py --target tl --dir build/link/tl`
and the raw compare after it: if a survivor moves, phase 2 from tl_fit_state.txt with the groups that stayed
right hard is a matter of minutes.

## Round 93 (2026-12-16): d3fl_BuildLayers not reached; the two priorities are exact ties of a 5-reference piece

State unchanged: `d3fl_BuildLayers` dcp 1643 bytes, 39 masked instructions, 5424 bytes against the image's 5419;
the sources are not touched (comment of the function and notes only). The raw TL image differs only inside it,
as after round 92.

**The probes, narrowed to their edges** (c2prio.compile_trace with the proxy's environment; `#a7` / `#a9` are
the (n + 1) temporary's pieces temp#92b#3 / #5 of the unique and the blend vertex block, both 1536 = 3
references * 2 * P 8 * w 32 from pass 1):

| probe | masked / size |
| --- | --- |
| none | 39 / 5424 |
| `C2HACK=#a7:1023` (2559) | 39 |
| `C2HACK=#a7:1024` (2560, the v00 / v10 def pieces' priority) | 26 (the unique pass is the image's) |
| `C2HACK=#a7:1024,#a9:1664` (3200, the blend v00#3's priority) | 17 / 5422 |
| the same + `C2SAVQ=297:-1000` | 0 / 5419 |
| `#a9` 2064 and above (3600, vmap#7's, and more) | 78 / 5422 |
| `#a7` 2600 and above | 98 / 5422 |
| only `C2SAVQ=297:-1000` | 24 / 5421 |
| `C2AVAILQ=381:2,382:2,431:2;C2SAVQ=297:-1000` (round 58's) | 0 / 5419 |

Queue insert 297 is the blend pass's v10#3 (id f2, priority 2784, savings 192, 7 references: its definition
chain and the uses of lines 824 / 835 of the traced text). So the image needs, on the candidate-chain IL:
(a) n+1 served in front of the two definition pieces in the unique block, (b) the same in the blend block and
behind vmap#7 (3600), (c) v10's blend piece without a register.

**What is new about (a) and (b): both are EXACT ties.** A queue entry of equal priority is served first when
its tie key is larger (FUN_10708a6e), and n+1's key is the largest of its block (unique 0x26a against 0x266 /
0x262, blend 0x469 against 0x465 / 0x461). The smallest working additions are 1024 and 1664: 1536 + 1024 = 2560
= 5 references * 2 * P 8 * 32, the unique definition pieces' priority of pass 10, and 1536 + 1664 = 3200 = 5 * 2 *
P 10 * 32, the blend v00#3's of pass 14 (a piece of 7 references: `c2prio explain` gives the block's 5 at P 10 as
the whole 3200; v10#3, also 7, has 2784). One fact gives both: **an n+1 piece of 5 references that is priced in
the pass that prices the definition pieces** (P 8 there, P 10 in the blend pass) ties with them in both blocks
and wins both ties. With 3 references no P gives a tie in both blocks (2560 / 192 is no integer), with 7
references at pass 1's P 8 (round 59's 3584) the unique block is right only because its window is wide. The
blend block's `mov ecx, [esi + 4]; inc ecx` (tl:0x4360b4) fits a piece that holds the load of n as well (load
D, `12 U D`, two uses: 5 operand references); the unique block's `lea ecx, [eax + 1]` beside n live in eax
does not show where its two other references are. No spelling found that gives such a piece:

- a named stride in a local that is free in the block (`u`, `i`, `m`, `cost`, `mask` `= map->n + 1;` and `= map->n;
  X++;`), with or without the first compare's index through the same local (`X = v00; if (vmap[X] == -1)`, `vmap[X
  = v00]`): all copy-propagated to the temporary's IL, 39 / 5424; in `k` (which has other references in the
  block) 40 / 5430;
- the stride in one of the two sums' own variables: `v10 = map->n + 1; v00 = y * v10 + x; v10 = (y + 1) * v10 + x;`
  39 / 5424 (propagated); `v00 = map->n + 1; v10 = (y + 1) * v00 + x; v00 = y * v00 + x;` 43 / 5419 (the image's
  size, the two sums in the other order: not the image's instruction order); `v10 = v00 + k` 83 / 5419.

**Other forms measured this round** (masked / size):

- the cell test as `continue` (unique, blend, both) 39 / 5424; braces on the `for` 39; `faces += 2` first 232 /
  5437 and 91 / 5426;
- the first compare: `vmap[y * (map->n + 1) + x]` recomputed 76 / 5424; `vmap[v10 - map->n - 1]` 120 / 5419; `*(vmap +
  v00)` 39; `!~vmap[v00]` 81; `vmap[v00] + 1 == 0` 79; `< 0` 42; `0xffffffff` 39; v10's statement behind the `if`
  129 / 5408;
- memory forms of the sums: `*(volatile int *)&` on both 1 / 5419 (round 89's probe), on v10 only 61 / 5421, on
  v00 only 62 / 5424; out of bounds through the neighbour (`(&v00)[1] = ..` 59 / 5392, `(&v10)[-1] = ..` 63 /
  5435, both 23 / 5408 with a `lea edx, [ebp - 0x1c]; sub edx, 4` in the code);
- a dead `if (0) { __asm mov eax, v00 }` and a `goto`-skipped one: 39 / 5424 (no effect); a LIVE `__asm`
  reference of v00 / v10: 41 / 5430, still the candidate chains with a store-back (the escape class of round
  89), not scratch chains;
- the definition pieces made unprofitable by the proxy (`C2SAVQ` -257 .. -1000 on inserts 381 / 382): 71 / 5438,
  with 431 and 297 as well 47 / 5439: the chain is then spilled per instruction, not built in a scratch
  register. -256 (savings exactly 0) changes nothing: a one-block piece of 3 or more references with savings 0
  stays profitable.

**Why the three routes are closed on the candidate-chain IL** (model of notes/vc6-matching.md, the terms read
again from c2.dll this round):

- ORDER: n+1 is priced once, in pass 1, as 3 references * 2 * P 8 * 32; the definition pieces come from the cut
  of pass 10 (n#13, 4096, takes eax: split marks at v00's `c1` and at the compare) and of pass 14 (vmap#7, 3600,
  takes eax) with 5 references each. References are operand occurrences of the block's tuples and P counts the
  block's candidates; both are fixed by the block's instructions, which are the image's.
- PREFERENCE: `c2prio why` at the definition pieces' choice: scores ecx = 0, edx = 0, ecx by the list order.
  The only waiting neighbour is n+1 (preference eax:1 from its `12 U: n` in the unique block, none in the
  blend block); a score comes only from a neighbour's or the piece's own copy partner that already has ecx /
  edx, and the pieces' partners are n+1 itself (waiting) and y / x (ebx / edi).
- AVAIL: a value that holds ecx over the definition pieces would have to be defined inside n+1's range and
  would interfere with n+1 as well.

**The scratch pair of the volatile form, read with c2scr.** The two reloads in front of `cmp [vmap + v00 * 4],
-1` are two scratch temporaries picked by the rover in tuple order (eax busy with n: the first gets ecx, the
second edx). With the candidate chains v00's reload is the first tuple (`mov ecx, [v00]`, the image), with the
volatile stores vmap's is (`mov ecx, [vmap]`). So the one instruction the volatile form leaves is the order of
two reload tuples, not a register choice; it confirms round 89's conclusion that the image has the candidate
chains.

**Not analysed**: the driver's middle branch (FUN_1073122d: flag byte 5 bit 4 clear and FUN_1076fe32 true:
the candidate is skipped) and FUN_10743332's handling of an unprofitable piece of more than one block.

**Next steps.** Find what gives a temporary's piece 5 references in the pass of a cut: the tie arithmetic above
is the first statement of (a) and (b) as one fact with exact numbers. Candidates: the load of n counted in
n+1's piece (the blend block's `inc ecx`), i.e. how C2 forms `t = [n]; t = t + 1` against `12 U: k5 n D: t`
when n has a register piece of its own in the block (unique) or none (blend); and (c) may follow from it (a
blend n+1 that is cut with the others changes the pressure at v10's later uses). Tools of this round: scratch
r93 (lib.py: variants under c2prio.compile_trace with probes; c1ids.compile_text ignores the probe
environment).

## Round 94 (2026-12-16): d3fl_BuildLayers byte; the three images are the originals

Exe and server image=equal as before; **TL image=equal**, byte 8493 / 8493, no draft, nothing fell (`dcp check
--update`: decompanion/matched/tl.txt 8493). `build-cmake/GildeGold_TL.exe` is the original file (sha256 cd40c06e.., `cmp`
equal), so every section of the raw image differs in 0 bytes (before: .text 1643, the rest 0). The function's
size is the image's 5419 again, its COMDAT key changed (5424 -> 5419, the relocations as before) and the link's
folds are the image's with it: no ICF step was needed (tools/icf untouched, round 92's 11 functions stand).

| d3fl_BuildLayers (tl:0x435210, src/tl/d3_fl.c) | dcp bytes | masked instructions | size |
|---|---|---|---|
| before | 1643 | 39 | 5424 |
| after | 0 | 0 | 5419 |

**The source change.** The cell's four vertex indices are four locals, each the whole sum:

    v00 = y * (map->n + 1) + x;
    v01 = y * (map->n + 1) + x + 1;
    v10 = (y + 1) * (map->n + 1) + x;
    v11 = (y + 1) * (map->n + 1) + x + 1;

and `vmap[v01]` / `vmap[v11]` where the text had `vmap[v00 + 1]` / `vmap[v10 + 1]` (10 places each, both passes).
No fit, no pragma, no dead code; v01 / v11 are ours by name only. Either statement order (00 01 10 11 or 00 10 01
11) and `+ (x + 1)` give the same bytes; `v01 = v00 + 1; v11 = v10 + 1;` does not (88 / 5392).

**The cause** (one fact for rounds 58 to 93's three decisions). When a sum stands ONCE (`v00 = y * (map->n + 1) +
x;`) C2's IL is a scratch chain and a copy, `1 U: n+1 D: s3; c1 U: s3 y D: s3; 2d U: s3 x D: s3; 1 U: s3 D: _v00`,
and before the first priority pass the allocator folds the chain into the copy's destination (FUN_107321f0
collects such copies, FUN_1074a332 renames the chain and deletes the copy: `T DEL 1@138 from 4a514 U: s3 D:
_v00` in the trace with C2TRACE_DEL). That is the "candidate chain" of round 89: v00's definition is 5
references, the cut where n takes eax makes it a piece of its own (2560) which is served before n + 1 (1536) and
takes ecx. When the sum stands TWICE in the block (v00 and v01), the optimizer makes it a common subexpression
first: `1 U: n+1 D: s3; c1 U: s3 y D: s3; 12 U: k5 s3 x D: temp#9fa`, v00 is copy-propagated to the temporary, v01
is the temporary + 1 folded into its uses' addresses (`cmp [eax + edx * 4 + 4], -1`, the same instructions as
`vmap[v00 + 1]`). The temporary has ONE definition tuple (a three-address add) behind a scratch product, nothing
is folded, the product stays in a scratch register (edx) and n + 1 is the only register candidate of the block
beside x / y / n: it takes ecx in both passes ((a) and (b)), the blend pass reloads n into ecx and reads `inc
ecx`, and the row-below temporary keeps no register piece in the blend pass ((c); the reason was not traced).
`c2trace` summary of the byte text: temp#92b#3 / #5 (n + 1) 1536 -> ecx, temp#9fa / temp#9fd (the sums) final:
memory.

**How it was found.** (1) Round 89's observation that scratch chains + stores give 1 / 5419 was taken as the
image's IL, not as a probe: the question became "why is the chain not folded into v00", not "why does n + 1
outrank the definition pieces". (2) The fold read from c2.dll: FUN_107321f0 (the backward liveness walk of a
block, color.c) puts a copy on FUN_1074a332's list when its opcode is a move (1, 0x11f, 0x1dd, 0x17f, 0x181, not
the reload 0x264), its one use operand is a scratch symbol (kind 3) without flag +7 bit 0x40, its one definition
operand is a candidate, the size classes fit, and **the destination is not in the block's live-in set (+0x48)**;
FUN_1074a332 then walks back from the copy to the scratch's definition and gives up on a definition that
overlaps the destination, a byte-register mismatch (+5 bit 7), a part symbol (+0x38 / +0x24), opcodes 0x1af ..
0x1b2. (3) Checked on the compiler: a real use of both locals in front of the sums (`nblend += v00 + v10;`, a
probe, costs code) leaves both copies in the IL and the block is the image's instruction for instruction,
including the reload order of the first compare that the volatile probe got wrong; a dead use is removed before
the allocator and does nothing (11 forms). (4) So the image's sums are not folded into a local. The zero-test
ternary `v00 = E ? E : E` (and `E ? E : 0`, `E != 0 ? ..`, `!E ? ..`) gave 0 / 5419 as a fit; its IL showed why:
not a surviving copy but the common subexpression of the three E. (5) The plain way to have the sum twice is the
fourth and second corner written out, which is also what the image's `+ 4` displacements say.

**What round 93's arithmetic was.** The two "exact ties" (1536 + 1024 = 2560, 1536 + 1664 = 3200) were the
priorities of the pieces n + 1 had to pass, nothing more: those pieces do not exist in the image's IL. A probe's
window names rivals of OUR IL; when the rival is a definition piece, first ask whether the definition is built
in the candidate at all (vc6-matching.md, "Where a statement's value is built").

**Measured this round** (masked / size; base = round 93's text): the dead-first-assignment sweep's idea on this
function (dead uses of v00 / v10 in front of the sums: `i = v00 + v10;`, self-assignments, `v00 += 0`, `v ? v :
v` on the local, dead swaps, empty `if`, `switch`, `&&`, comma) 39 / 5424 all; a live use of both 34 / 5440
(the block right, the use's code extra), of one only 93; uses behind the loops, in front of them: no effect
(liveness is exact); block structure (`if {sums} else continue;`, `continue` first, `do {} while (0)`, an inner
block, `goto` to the next statement, the sums inside the cell test's condition): 39 / 5424 all; the ternary on one
sum only 76 (v00) / 61 (v10); `v = E; v = v ? v : v;` 39; `max((unsigned)E, 0)` 84, `max(E, 0)` 32 / 5463, `if (!v)
v = 0;` 96.

**Tools.** tools/c2dag/c2trace.c: `C2TRACE_SCOPY=1` prints, for every function of the compiled unit, the copies
`1 U: scratch D: candidate` that are still in a block when the priority pass walks it (`T SCOPY _func line N dest
_v`): which values the allocator did not fold into their destination; `C2TRACE_OPY=1` (with C2TRACE_IL) adds each
operand's own symbol record (kind, flags +5 / +7, offset +0x24, parent +0x38). Scratch r94 (lib2.py: variants
with the block's first instructions; p2 .. p11.py; raw_*.txt traces).

**Final `dcp build`.**

    exe: image=equal byte=7377/7377 (functions 4666/4666, data 1762/1762, library 949/949) draft=0 missing=0 unplaced=0
    server: image=equal byte=1116/1117 (functions 314/314, data 178/179, library 624/624) draft=0 missing=0 unplaced=1
    tl: image=equal byte=8493/8493 (functions 4590/4590, data 1474/1474, library 2429/2429) draft=0 missing=0 unplaced=0
