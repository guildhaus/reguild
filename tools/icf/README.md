# tools/icf: LINK's /OPT:ICF fold survivors

LINK 6.00.8447 (`/OPT:ICF`) puts every executable COMDAT with raw data into one array in load order (the
command-line objects in section order, then the library members in LINK's first pass), sorts it by (raw size,
relocation count) with VC6 LIBC's qsort (the patched toolchain's LINK) and folds each identical copy into the first
of its sorted run. Which member survives is a function of the whole key sequence: adding, removing or resizing any
function can move a survivor. notes/vc6-data.md ("Whole-exe: ICF survivors (s18)", s27-s29) has the model's history.

| file | what |
|---|---|
| `icfsim.py` | the model: the array from build/link/<target>/link.rsp + link.log, the groups, each predicted survivor against the wanted one (`same` / `differs` / `new`); `--dump FILE` writes the array for icfs.c, `--save FILE` a reference of the groups and survivors |
| `server_survivors.json` | the server image's survivors, the reference `icfsim.py --target server` compares with: `icfsim.py --target server --save tools/icf/server_survivors.json` at commit 75c84a92, where every function and the code around each survivor are the image's. The exe's wanted survivors come from ledger/grades.tsv (the folded copies have no address) |
| `icfs.c` | the same sort in C for searches over a dumped array: `base`, `rand`, `ins1` (one inserted COMDAT), `ins2` (two), `mod2` / `modk` / `scan1` (other keys of named functions); modes in its head comment |
| `build.py` | builds icfs.c with the toolchain's VC6 CL into build/icf/icfs.exe |
| `comdatkey.py` | the ICF key (raw size, relocations) of each COMDAT of a C file compiled as the target's units are: sizes a candidate body for a key icfs found |

A server session:

    uv run python tools/icf/icfsim.py --target server                 # all groups `same`?
    uv run python tools/icf/icfsim.py --target server --dump build/icf/server.txt
    uv run python tools/icf/build.py
    build/icf/icfs.exe build/icf/server.txt base
    build/icf/icfs.exe build/icf/server.txt scan1 -4 4 -2 2 srv_NetShares gm_SrvCountKinds gm_QueryReset
    build/icf/icfs.exe build/icf/server.txt ins1 256 0 1             # one more removed function: where, which key
    uv run python tools/icf/comdatkey.py --target server candidate.c

The server has 7 fold groups (cm's four handler groups, LIBCMT's init_collate / init_dummy, strncnt of a_map /
a_cmp, fix_grouping of initmon / initnum). An earlier scratch model also folded tr_static_init (static, trees)
with gm_FreeObjectExtra (external, f3gmt): LINK does not (both have their own address in the image and in our
link); icfsim keeps a static and an external function apart.

Merged from a worker's scratch tools (2026-12): icf2.py / icfexport.py (the server's array and reference) into
icfsim.py; icfpos.c (one inserted COMDAT in a position range) is icfs `ins1`, icfpos2.c (two) is `ins2`; icfc.c (a
grid over named functions' keys) and icfrand.c (random keys of named functions plus inserted ones) are covered by
`mod2` / `scan1` / `modk` and `rand`; meas.py / meas.ps1 are comdatkey.py.
