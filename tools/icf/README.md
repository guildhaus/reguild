# tools/icf: LINK's /OPT:ICF fold survivors

LINK 6.00.8447 (`/OPT:ICF`) puts every executable COMDAT with raw data into one array in load order (the
command-line objects in section order, then the library members in LINK's first pass), sorts it by (raw size,
relocation count) with VC6 LIBC's qsort (the patched toolchain's LINK) and folds each identical copy into the first
of its sorted run; identical means equal bytes and relocations reaching the same external symbol or the same fold
class (the folds are transitive: cd3dxcodec's deleting destructors fold once their destructors have), and a COMDAT
with a relocation against a local symbol folds with nothing (round 28, notes/tl-layout-deferred.md: with these two
rules icfsim's survivors equal our TL link's in all 64 groups). Which member survives is a function of the whole key sequence: adding, removing or resizing any
function can move a survivor. notes/vc6-data.md ("Whole-exe: ICF survivors (s18)", s27-s29) has the model's history.

| file | what |
|---|---|
| `icfsim.py` | the model: the array from build/link/<target>/link.cmd (dcp's replay of the build's link) + link.log, the groups, each predicted survivor against the wanted one (`same` / `differs` / `new`); `--dump FILE` writes the array for icfs.c, `--save FILE` a reference of the groups and survivors |
| `server_survivors.json` | the server image's survivors, the reference `icfsim.py --target server` compares with: `icfsim.py --target server --save tools/icf/server_survivors.json` at commit 75c84a92, group 2 (cm's 38 `return 0` handlers) corrected later from `_cm_ExUpdateSmoke` to `_cm_ExDecisionValue`: the ledger has cm_ExDecisionValue at 0x1000e7e0, and the image's 16-byte `xor eax,eax; ret` lies there, after cm_ExApplication and cm_ExOfficeMessage (a link with ExUpdateSmoke surviving puts it before them: 0x46 .text bytes and 135 cm_Handlers pointers differ). The exe's wanted survivors come from ledger/grades.tsv (the folded copies have no address) |
| `icfs.c` | the same sort in C for searches over a dumped array: `base`, `rand`, `ins1` (one inserted COMDAT), `ins2` (two), `mod2` / `modk` / `scan1` (other keys of named functions), `anneal` (simulated annealing over the keys and places of named removed functions, a DIR32 pool's sum kept); modes in its head comment |
| `build.py` | builds icfs.c with the toolchain's VC6 CL into build/icf/icfs.exe |
| `minfn.py` | writes the server's 12 minimal removed functions of the .reloc gap (`*GoodBldSum`, one per trimmed file: N reads of gm_GoodBld, key (16 * ceil(8 N / 16), N)) with the counts and places an `icfs anneal` fit gave; `--show` prints the sources' counts and places as the command line that writes them |
| `tl_survivors.json` | the original TL image's survivors (`tl_image.py --save`): the reference `icfsim.py --target tl --dir build/link/tl` compares with; a group whose members the image's bytes cannot tell apart lists each of them, with `not_with` (round 92) the survivors of another group the image never has that member together with (icfsim: `differs`) |
| `tl_image.py` | the original TL image's survivors read from its bytes: a walk over our link's library contributions in link order against the original's .text (every member some consistent layout holds), the game's from decompanion/addrs/tl.txt; prints each group's image / our survivor. Round 92: a relocated field is compared when the target's address in the image is known (an external symbol of decompanion/addrs/tl.txt: `call _malloc` against `call _free`), and two members of different groups that no consistent layout holds together are printed as `not both` (jpeg_get_large with jpeg_free_small, LockVB<G> with LockIB<I>, ??_GCD3DXCodec_YUY2 with ??1CD3DXCodec_UYVY: two groups whose members alternate in one object, the image shows only the order of the two codes) |
| `tl_link.py` | the TL's link again with /VERBOSE into build/link/tl (link.cmd, link.log) for `icfsim.py --target tl --dir build/link/tl` |
| `tlfit.c` / `tlfit.py` | the TL's fit with minimal removed functions (round 28, refitted in rounds 36, 37 and 38): `tlfit.py dump` writes the array (icfsim's groups, the `icf_*` functions left out), `tlfit.c` searches inserted keys and places (`sa`, `ils`, `cd`, `add`; `mid` = any place inside a unit), `tlfit.py keys` measures the minimal bodies' keys, `tlfit.py apply ARRAY STATE [mid] --write` removes the units' `icf_*` functions and writes a state; `tl_fit_state.txt` is the applied state (round 92: 11 functions, `mid` places, on the dump of 7253 COMDATs; with it every fold survivor is the image's and the raw image differs only inside d3fl_BuildLayers; notes/tl-layout-deferred.md). Round 91: `mov` (every single move of one insert), `csa` (annealing under hard groups, HARDG) and FORB (two members that must not both survive; `tlfit.py dump` prints the FORB of the reference's `not_with` pairs). Round 92: `nbh` (a state's whole neighbourhood under the hard groups; KEEPKEY / PLO / PHI: the other places of one function), BW (a slope for a large group), and the fit in two phases (below). Scoring options (environment): `GW=g:w,..` a bonus per group, `POSF=FILE COSTW=W` (FILE from `tlfit.py pos ARRAY FILE`) charges a wrong group W per KB between its survivor's and the wanted member's image place (the code the wrong survivor shifts), `MINR=N` 50000 per group right below N |
| `comdatkey.py` | the ICF key (raw size, relocations) of each COMDAT of a C file compiled as the target's units are: sizes a candidate body for a key icfs found |

A server session:

    uv run python tools/icf/icfsim.py --target server                 # all groups `same`?
    uv run python tools/icf/icfsim.py --target server --dump build/icf/server.txt
    uv run python tools/icf/build.py
    build/icf/icfs.exe build/icf/server.txt base
    build/icf/icfs.exe build/icf/server.txt scan1 -4 4 -2 2 srv_NetShares gm_SrvCountKinds gm_QueryReset
    build/icf/icfs.exe build/icf/server.txt ins1 256 0 1             # one more removed function: where, which key
    uv run python tools/icf/comdatkey.py --target server candidate.c

The final fit (anneal over the 12 GoodBldSum functions, sum of reads 474, places within their files):

    build/icf/icfs.exe build/icf/server.txt anneal tools/icf/server_anneal.spec 3000000 52 300 1 1   # on dc4e04a5's array
    uv run python tools/icf/minfn.py ai=147 cmfight=101@cm_CharWeaponAny f3gmt=51 f3gm=32 ahm=25 gs=24 ls=25 cm=22 \
        amt=19 hmt=18 gv=2 grave=8                              # the committed fit: server.dll byte-identical

server_anneal.spec (format in the head of the anneal code in icfs.c): `cost 10`, `cmax 0`, `pmax 0` and one line
`NAME pool move` per GoodBldSum function; seed 52 on the array of dc4e04a5 prints the committed fit as its last `hit`. `cost W` charges W per read moved and 8 W per new place, so among the 7/7 fits the search
keeps the nearest to the proportional shares; `cmax` / `pmax` allow REL32 calls / pad units (16 bytes of
non-relocating code), which minfn.py does not write. Without places (`pool` alone) or without moving reads (`fix
move`) our runs stopped at 6/7: group 2's survivor needed both.

LINK's log names 5 fold groups for the server (cm's four handler groups, strncnt of a_map / a_cmp). LIBCMT's
init_collate / init_dummy and the two fix_grouping copies (initmon / initnum), which an earlier model folded, are
discarded by /OPT:REF (`Discarded ..` in link.log, logged before the folds): icfsim keeps a discarded COMDAT in the
sorted array but out of the fold groups (the TL's lobby_Nothing sorts before d3t_InflateObjectTree in the empty
functions' run, and LINK keeps the latter), and server_survivors.json no longer lists those two. An earlier scratch
model also folded tr_static_init (static, trees) with gm_FreeObjectExtra (external, f3gmt): LINK does not (both
have their own address in the image and in our link); icfsim keeps a static and an external function apart.

Merged from a worker's scratch tools (2026-12): icf2.py / icfexport.py (the server's array and reference) into
icfsim.py; icfpos.c (one inserted COMDAT in a position range) is icfs `ins1`, icfpos2.c (two) is `ins2`; icfc.c (a
grid over named functions' keys) and icfrand.c (random keys of named functions plus inserted ones) are covered by
`mod2` / `scan1` / `modk` and `rand`; meas.py / meas.ps1 are comdatkey.py.

The TL (GildeGold_TL.exe): its link loads d3dx8.lib's C++ members, which define inline functions in many members;
LINK keeps the first definition of a COMDAT symbol and drops the others before the sort (icfsim.py drops them too).
The TL's survivors are fitted since round 92 (notes/tl-layout-deferred.md; 11 minimal removed functions):
`tl_image.py` measures the image's, icfsim the link's prediction against them (it agrees with LINK's log wherever both name the group; transitive folds, e.g.
cd3dxcodec's deleting destructors that call folded destructors, are LINK's groups, not icfsim's):

    python tools/icf/tl_link.py
    python tools/icf/tl_image.py [--save tools/icf/tl_survivors.json]
    python tools/icf/icfsim.py --target tl --dir build/link/tl [--dump build/icf/tl.txt]

The TL's fit in two phases (round 92; what found the applied state in a few minutes after annealing over all 64
groups had stayed at 63): the groups with a key up to (16, 0) and cd3dxcodec's two deleting-destructor groups (28, 2)
are decided by the top of the sort alone, the other 39 (pairs, mostly) by nodes further down. Phase 1 anneals only
the first kind on an array pruned to them (18000 sorts a second, a hit every minute or two), phase 2 anneals the
rest on the full array with those groups hard (most moves fail the pruned check and cost little):

    python tools/icf/tlfit.py dump tl.txt                 # prints FORB=5140:5131,6229:6228,6656:6655
    awk '{g=$4; n=(g>=1&&g<=23)?g:(g==32)?24:(g==33)?25:0; if(n==0){$4=0;$5=0}else $4=n; print}' tl.txt > tlP.txt
    FORB=6656:6655 KMAX=40 BW=8:30,24:30,21:30,23:30 OUT=hit.txt tlfit tlP.txt csa START 2000000 SEED 1000 60 mid
    FORB=5140:5131,6229:6228,6656:6655 HARDG=1-23,32-33 KMAX=48 OUT=best.txt tlfit tl.txt csa hit.txt 1000000 SEED 300 8 mid
    FORB=... HARDG=1-23,32-33 GW=29:3000 tlfit tl.txt csa best.txt 1500000 SEED 200 8 mid   # a 63: bonus on the wrong pair
    python tools/icf/tlfit.py apply tl.txt STATE mid --write; dcp build; python tools/icf/tl_link.py
    python tools/icf/icfsim.py --target tl --dir build/link/tl; python tools/icf/tl_image.py

(the group numbers are those of the dump; START any state, e.g. tl_fit_state.txt). After an apply compare the
linked array (`icfsim.py --dump`) with the dump plus the state: a function the build has one place off is wrong
groups the model does not show.

## pivot/: the pivot-preserving solver (round 39)

VC6 qsort's partition leaves an inserted COMDAT where it is when it lies on its own side of the crossing (not at the
node's `lo`, not at the crossing), and then every swap pairs the same elements as without it; a node keeps its pivot
when the inserts inside it split around its mid element as floor(m / 2) before it (even size) or ceil(m / 2) (odd
size). So inserts that end in a node without group members (a sink), in an equal-key zone or in a chosen target node
T change nothing outside T's subtree when every node with group members on their paths is balanced
(notes/tl-layout-deferred.md, round 39; checked against the full sort). The files (scratch-grade, kept for the
final layout phase; `ilp.py` needs scipy: `uv run --with scipy python ...`):

| file | what |
|---|---|
| `sim.py`, `tree.py` | VC6 qsort with the node tree (lo, hi, mid, pivot, crossing, equal zone) over a materialized array |
| `mat.py` | `mat.py ARRAY STATE OUT`: tlfit's array plus a state as the materialized array (key id group want) |
| `bal.py` | the route of an insert at a gap: the nodes it passes with its side of each mid, its key interval, where it ends |
| `ilp.py` | the balancers: the fewest inserts at free gaps that balance every node with members (scipy milp) |
| `lfix.c` | every 1 or 2 inserts inside one node, the node's segment sorted again, the whole score (groups, COSTW bytes) |
| `tsa.c` | annealing inside one node (MIDS= ancestors' mids to keep balanced) |
| `repair.py`, `rep_run.py` | the greedy repair: per wrong group, `lfix` at every node on its path, the best candidates balanced by `ilp.py`, verified by the full sort; `rep_run.py IN OUT MAXSIZE M2MAX STEPS` |
| `tostate.py`, `evalstate.py` | a materialized array back to a `pi a r` state; the places of one insert that give the same score |

Build `lfix.c` to build/icf/lfix.exe (`gcc -O2 -o build/icf/lfix.exe tools/icf/pivot/lfix.c -lm`); `repair.py` reads
build/icf/tl.txt and build/icf/tl_pos.txt (`tlfit.py dump` / `tlfit.py pos`; TLARR / TLPOS override).
