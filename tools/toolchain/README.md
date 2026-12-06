# MSVC600-SP5PP-qsort: LINK 6.00.8447 with VC6 LIBC.LIB's qsort

`C:\Tools\MSVC600-SP5PP-qsort` is a copy of `C:\Tools\MSVC600-SP5PP` (the original install isn't changed). In the
copy, LINK.EXE sorts with the VC6 CRT's static qsort instead of the system msvcrt.dll's. Rebuild it with:

    python tools/toolchain/build_lnkcrt.py [--src C:/Tools/MSVC600-SP5PP] [--dst C:/Tools/MSVC600-SP5PP-qsort]

The script copies `--src` to `--dst` if `--dst` doesn't exist yet. Then it builds the DLL with the source install's
own cl/link, patches LINK.EXE and prints the hashes. The build is byte-reproducible because the DLL time stamps are
zeroed.

## Why

LINK 6.00.8447 imports `qsort` from `MSVCRT.dll` and uses it for four sorts in a /OPT:REF /OPT:ICF /MAP link of
GildeGold.exe (seen with the trace DLL, see below):

| comparator | called from | n (our link) | what |
|---|---|---|---|
| 0x40f630 | 0x40f5dc (0x40f580) | 225, twice | `.idata$4` / `.idata$5` (INT / IAT) by DLL name |
| 0x4337f0 | 0x4336d1 (0x433690) | 5074 | /OPT:ICF COMDAT array by (size, relocation count) |
| 0x464ce0 | 0x464d68 (0x464d00) | 12760 | LINK's generic sorted-symbol array, key = symbol +0x18 (map / symbol index) |

qsort isn't stable, so the IAT order within each DLL and the ICF survivors depend on the algorithm. Windows 11's
msvcrt.dll qsort is a different algorithm from the 2000-era one the original exe was most likely linked with (see
notes/vc6-data.md, "Whole-exe: LINK with VC6 LIBC qsort"). `msvcrt.dll` is a KnownDLL, so a copy placed beside
link.exe is ignored. The import has to be redirected instead.

## What was patched

* `VC98\Bin\LINK.EXE`: the import descriptor's DLL name (descriptor at file offset 0x6855c, name RVA = file
  offset **0x68cac**) is changed from `MSVCRT.dll` to `LNKCRT.dll`. That is the same length, written in place,
  and only 3 bytes change (0x68cac..0x68cae `MSV` -> `LNK`). The PE checksum of LINK.EXE is 0 (not checked), so
  nothing else changes. LINK.EXE has no bound imports. The other two `msvcrt` strings in LINK.EXE (file 0x3004
  `msvcrtd.dll`, 0x3010 `msvcrt.dll`) are data, not imports, and stay unchanged.
* `VC98\Bin\LNKCRT.dll` (new): exports `qsort` = LIBC.LIB's member `build\intel\st_obj\qsort.obj` (`_qsort`
  with its statics `shortsort` and `swap`, linked in at RVA 0x1000; byte-identical to the member's code apart from
  the relocated call fields). It forwards the other 114 names LINK.EXE imports from MSVCRT.dll to
  `msvcrt.<name>`. The export list is generated from LINK.EXE's import table and includes data exports such as
  `_iob`, `_adjust_fdiv`, `__p__fmode` and `__p__commode`. The DLL is linked `/DLL /NOENTRY /NODEFAULTLIB
  lnkcrt.obj LIBC.LIB MSVCRT.LIB`: it has no CRT start-up and no imports. MSVCRT.LIB is only there because
  LINK 6 looks up each forwarder's target name in the libraries. Without it, the 8 names LIBC lacks
  (`_initterm`, `__getmainargs`, ...) fail with LNK2001. Nothing is pulled from it.
* `lnkcrt\` (build directory): `lnkcrt.c`, `LNKCRT.def`, the map files, and `LNKCRT-trace.dll`. The trace DLL
  isn't installed. Its qsort appends `qsort cmp=.. num=.. width=.. ret=..` to the file named by `%LNKCRT_TRACE%`
  and then calls the same LIBC qsort. To use it, put it next to a copy of the patched LINK.EXE as `LNKCRT.dll`.

LIB.EXE, DUMPBIN.EXE and EDITBIN.EXE are VC6's 16 KB stubs that run the LINK.EXE in the same directory, so in the
copy they use LNKCRT.dll too. `lib /DEF:mss32.def` sorts symbol names, which are unique, and gives the same
library as the stock tools. CL.EXE, C1, C1XX and C2 are byte-identical to the original install. Every other file
in the copy is identical to the original install (`diff -rq`).

Other DLLs that LINK loads use their own `MSVCRT.dll` import, which isn't redirected. MSPDB60.DLL imports qsort
(PDB writing; the GildeGold link has no /DEBUG). MSDIS110.DLL doesn't import qsort.

## Hashes (sha256)

| file | sha256 |
|---|---|
| original `MSVC600-SP5PP\VC98\Bin\LINK.EXE` | 9672e578fdfaa43bdb8e9c16071682988665cb90bba2904bf02f6a5576d8ffbc |
| patched `MSVC600-SP5PP-qsort\VC98\Bin\LINK.EXE` | 4c5dc2478c91ce8e7f8fd34f38967e63a58ba459394a53e1f8ba8a80fde659f3 |
| `MSVC600-SP5PP-qsort\VC98\Bin\LNKCRT.dll` | 959e87f4315ad859b8acb0bf05099aa89a0a4a310ae3e67fa90553c1d9098c0f |
| `MSVC600-SP5PP-qsort\lnkcrt\LNKCRT-trace.dll` | 5ebc8c94ba85b5bdf3a30731ddde4aeda47df8d7257097d992ee6bee8de556a1 |

## Use

Point `msvc6` in decompanion.toml (or decompanion.local.toml) at `C:/Tools/MSVC600-SP5PP-qsort`. The compilers are
the same files, so object files don't change. Only the link result does: the ICF survivors, the IAT order and the
map's order of symbols that share an address. `Common\MSDev98\Bin` (MSPDB60.DLL) must be on PATH, as for the
stock install. LNKCRT.dll is found because it sits beside LINK.EXE.
