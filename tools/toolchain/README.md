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
  with its statics `shortsort` and `swap`, linked in at RVA 0x10c0; byte-identical to the member's code apart from
  the relocated call fields) and `time` = `lnkcrt_time` (RVA 0x1000): it returns `%LNKCRT_TIME%` (`0x` hex or
  decimal seconds since 1970) when set, else msvcrt's own `time()`. LINK 6 stamps the file header's TimeDateStamp
  with `time(NULL)`; decompanion runs LINK with `LNKCRT_TIME` set to `[target] link_time` and refuses a LNKCRT.dll
  that forwards `time` (decompanion README, "Link time stamp"). It forwards the other 113 names LINK.EXE imports
  from MSVCRT.dll to `msvcrt.<name>`. The export list is generated from LINK.EXE's import table and includes data exports such as
  `_iob`, `_adjust_fdiv`, `__p__fmode` and `__p__commode`. The DLL is linked `/DLL /NOENTRY /NODEFAULTLIB
  lnkcrt.obj LIBC.LIB kernel32.lib MSVCRT.LIB`: it has no CRT start-up; its only imports are KERNEL32's
  GetEnvironmentVariableA, GetModuleHandleA, LoadLibraryA and GetProcAddress (for `time`). MSVCRT.LIB is only there because
  LINK 6 looks up each forwarder's target name in the libraries. Without it, the 8 names LIBC lacks
  (`_initterm`, `__getmainargs`, ...) fail with LNK2001. Nothing is pulled from it.
* `lnkcrt\` (build directory): `lnkcrt.c`, `LNKCRT.def`, the map files, and `LNKCRT-trace.dll`. The trace DLL
  isn't installed. Its qsort appends `qsort cmp=.. num=.. width=.. ret=..` to the file named by `%LNKCRT_TRACE%`
  and then calls the same LIBC qsort; its `time` is the same as LNKCRT.dll's. To use it, put it next to a copy of the patched LINK.EXE as `LNKCRT.dll`.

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
| `MSVC600-SP5PP-qsort\VC98\Bin\LNKCRT.dll` | 9b8bd4caa73cb4a95428d8ae960d5a862463760cfbd4f123b080efd931877ddc |
| `MSVC600-SP5PP-qsort\lnkcrt\LNKCRT-trace.dll` | c06816ad07a81ab23a5a2057859912aab48f350e684513b7dc0bfaec89e99413 |

## Use

The build uses `C:/Tools/MSVC600-SP5PP-qsort` (cmake/vc6.cmake's `VC6_ROOT`; another machine gives `-DVC6_ROOT=...`). The compilers are
the same files, so object files don't change. Only the link result does: the ICF survivors, the IAT order and the
map's order of symbols that share an address. `Common\MSDev98\Bin` (MSPDB60.DLL) must be on PATH, as for the
stock install. LNKCRT.dll is found because it sits beside LINK.EXE.

# SDK import libraries: Platform SDK 5.2.3672.1 and DirectX 8.1 (`sdk_libs.py`)

The original's Rich header names the libraries it was linked with. These are their Microsoft originals, installed
unchanged. CMakeLists.txt points at them through `PSDK` / `DXSDK81` (decompanion.toml's `[paths]` the same), its
library search path and each target's archives. Setup:

    python tools/toolchain/sdk_libs.py --7z C:/Tools/7za/x64/7za.exe [--dl C:/Tools/_dl] [--dx7 C:/Tools/DXSDK7A]

The script downloads into `--dl/<name>/`, checks each download's size and sha256 and its Authenticode signature
(Valid, CN=Microsoft Corporation; via pwsh / powershell), extracts only the listed libraries with 7-Zip into a
temporary folder, checks their sha256 and copies them out. It never runs a downloaded program. 7-Zip is the
official console build: `7z2606-extra.7z` (sha256 396c180f12d2247c24b0b1fcd482c6fc2a2700f61211ffede1061dd971f5e104),
unpacked with `7zr.exe` (e80db2dad715a6c5adabe292d31ed54e11f4e9b99ca349827b50573b175891bc). Both are linked from
www.7-zip.org/download.html (github.com/ip7z/7zip release 26.06).

## Platform SDK 5.2.3672.1 (August 2002): `C:\Tools\PSDK3672\Lib`

Source: `https://download.microsoft.com/download/platformsdk/sdk/update/win98mexp/en-us/3672.1/FULL/PSDK-FULL.<n>.cab`
(20 parts, every part Authenticode-signed by Microsoft). Parts 1..6 hold `setup\CoreSDK-common.2.0.cab` (signed, sha256
8c679d8953ac2633e42b2a8f021709b8d02620078d0511b2437587ddd3ac0761), which holds the x86 libraries (machine 0x14c).

| part | size | sha256 |
|---|---:|---|
| PSDK-FULL.1.cab | 26221140 | e32654e5b3d217df897a23d631cb6917356575e212139f296b3e6fa77d13d46e |
| PSDK-FULL.2.cab | 26221140 | c17bddff306c61a654d0d5db7d25d129f382fbb7497af6e3ac475ab29fcfc67d |
| PSDK-FULL.3.cab | 26221140 | 60d4a5bf45e5d8d7fc92f77fe322906cb6221324bd0bcaa64cf8b3690a95bc58 |
| PSDK-FULL.4.cab | 26221140 | c7b89559e40f0ad6287a380acd2b7474230ba24965cf2a4bba32b7cc67dfbb57 |
| PSDK-FULL.5.cab | 26221140 | 088289bad48d39472d0017e19647c123c1821ee128e978fec2aa7596c1950e34 |
| PSDK-FULL.6.cab | 26221140 | b8ba1e9f89a5e6fb3e1f9e38d62fd0105871f3a47f13c64d89372fe7d5bab7c9 |

| installed | cab member | size | sha256 | Rich (descriptor, null descriptor, thunk) |
|---|---|---:|---|---|
| Kernel32.Lib | Kernel32_Lib.1D186BB7_0E01_4EF7_A17F_6F37CEEEE822 | 191866 | 4c6f8667c02e990c496b1054429e01f3d7d1160323ac46b7771013ceaa4cb389 | 93.2179 |
| User32.Lib | User32_Lib.95CE7DF8_A68D_11D2_A852_00C04FC2A854 | 141666 | 8096fb794ee3a86d690f400d9ac7a043a3a047421e46b45bc069efc325473593 | 93.2067 |
| Gdi32.Lib | Gdi32_Lib.EE6D822F_F27C_44A2_8A2F_707E2C2210B7 | 80910 | 52afc34ebfb1ee7b699cf3f36da11b963db1a754a725437c48c4c1f082b5041b | 93.2179 |
| AdvAPI32.Lib | AdvAPI32_Lib.5671A8BE_0CD8_42AB_9777_E3AEA0E078CD | 150732 | faf95352b1d6070d22334384f7b3be9c5499d8095e00fa9dd9c956f6e019ae6d | 93.2179 |
| Ole32.Lib | Ole32_Lib.E720EA89_D136_4D53_90D8_CBD30115B841 | 73416 | 83795e2baf174b00420286efeed81cc775f0305dabbf51f591c43ebcdd420301 | 93.2179 |
| WinMM.Lib | WinMM_Lib.95CE7E01_A68D_11D2_A852_00C04FC2A854 | 46562 | fcee69d2bdcb20e77a88ad30fb73eeda4c08982ca8b3ba857313ec77a1000044 | 93.2179 |
| WS2_32.Lib | WS2_32_Lib.95CE7E07_A68D_11D2_A852_00C04FC2A854 | 40366 | cc8b3c9a60650011c037a38fdafed1d42e52d87e6bf7b53e7ffb78ac6bb77650 | 93.2179 |
| Uuid.Lib | Uuid_Lib.95CE7DFA_A68D_11D2_A852_00C04FC2A854 | 1389824 | ba80f212696d4cc4db453b02e64ff31c38fa8cf3b622833e7b1ee91657afa0cb | 95.2179 (Utc1310_C; the TL's IID_IUnknown member, x1) |

Why this release: the image's 178 imports of these 7 DLLs carry exactly these libraries' hints (WS2_32 imports by
ordinal), and the Rich entries are the original's: 93.2179 x13 (6 libraries x 2 + kernel32's
`__NULL_IMPORT_DESCRIPTOR`) and 93.2067 x2 (User32.Lib alone is LIB 7.10.2067). The later releases on the same
server, 3718.1 (Nov 2002) and 3790.0 (Feb 2003, the Windows Server 2003 PSDK), are all LIB 2179. Their kernel32 adds
NeedCurrentDirectoryForExePathA/W and Wow64EnableWow64FsRedirection, and their user32 lacks one export, so 23
kernel32 and 20 user32 hints are 1..3 off.

## DirectX 8.1 SDK: `C:\Tools\DXSDK81\lib`

Source: `https://archive.org/download/dx81sdk_full/dx81sdk_full.exe`, 173778784 bytes, sha256
73f6791e0ae7f8a1d74f71d8ebe517a79c0cbf03fd344424696fd7a3816d2d02 (md5 28533018267fa278bb1c603a67d86d2f and sha1
61b5733209205e942f37431ee40da712e1f50e6a, as archive.org lists them). Authenticode Valid, signed by Microsoft Corporation (2001).

| installed | member | sha256 | Rich |
|---|---|---|---|
| ddraw.lib | DXF\DXSDK\lib\ddraw.lib | 6e9e94271645a16f5dee111cf380eaea1dd03bafcfab676d4198cfd7900de036 | 25.9210 (short; hints DirectDrawCreate 7, DirectDrawEnumerateExA 11 = the image's) |
| dxguid.lib | DXF\DXSDK\lib\dxguid.lib | 73a147b9ff6e4527e543e9a436cb244adcdae4ad89b89df51a0634f9a8c13682 | 29.9178 |
| strmiids.lib | DXF\DXSDK\lib\strmiids.lib | 7026a267078cf2a4b98f6b0abaff33cb9a0f2a65a65f98dcbc829dcd2dc74e55 | 28.9178 |
| d3d8.lib | DXF\DXSDK\lib\d3d8.lib | 5f410143bdc4fd43a2de62f03837aae135009952c08a1dfef19dcf2d898e75f7 | 25.9210 (the TL's; Direct3DCreate8, hint 0 = the image's) |
| dinput8.lib | DXF\DXSDK\lib\dinput8.lib | 1aefd62d9df8a26aa312817bd98b2fc3340477b238c918fc9edc04f7498a5b34 | 25.9210, dilib1..5 28.9178 (the TL's; DirectInput8Create, hint 0) |
| d3dx8.lib | DXF\DXSDK\lib\d3dx8.lib | 39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28 | 29.9178 x134, 28.9178, 18.8444 (math.obj), 8 SSE members without comp id (the TL's) |

The TL's headers go to `C:\Tools\DXSDK81\include` (`DXF\DXSDK\include\<name>`, each checked by sha256 in
`DX81_INCLUDE`): d3d8.h, d3d8caps.h, d3d8types.h, d3dx8.h, d3dx8core.h, d3dx8effect.h, d3dx8math.h, d3dx8math.inl,
d3dx8mesh.h, d3dx8shape.h, d3dx8tex.h, dinput.h, dxfile.h. Only these: ddraw.h and d3d.h stay the DirectX 6.1
SDK's for every target. Why these libraries are the TL's: notes/build-reasons.md, Target tl (our link's Rich header
equals the image's library entries with them).

## DirectX 7.0a SDK dinput.lib (`--dx7`; `[paths] dxsdk7`)

Source: `https://archive.org/download/dx7adxf/dx7adxf.exe`, 128089312 bytes, sha256
c0b2bb400322a12e66d0c724825be7146583315fc08e54f3a287cfb30c363540 (md5 e55086ddcef274fbfe47fc3199ae4386 as listed),
Authenticode Valid, signed by Microsoft. `DXF\lib\dinput.lib` sha256 ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332
(the same bytes as `DXF/lib/dinput.lib` on the DirectX 7.0 SDK disc, archive.org ms-dx70-sdk). It is the original's
dinput.lib: long-format members with 19.9049 (x3 in a link: DirectInputCreateA, descriptor and thunk) and data
objects without a comp id (0.0 x2). Linked, its DirectInputCreateA thunk COMDAT joins LINK's /OPT:ICF qsort array and
moves survivors; since s29 it is linked (CMakeLists.txt, the exe's archives: `${DXSDK7}/lib/dinput.lib`) and the removed
functions are refitted for it (notes/vc6-data.md s27, s29).

## Visual C++ 6.0 SP5 LIBCMT.LIB (`--vc6sp5crt`; `[paths] vc6sp5crt`): `C:\Tools\VC6SP5CRT\LIBCMT.LIB`

The server target's CRT (CMakeLists.txt, the server's link: `${VC6SP5CRT}/LIBCMT.LIB`).

    python tools/toolchain/sdk_libs.py --7z C:/Tools/7za/x64/7za.exe --vc6sp5crt C:/Tools/VC6SP5CRT

Source: `https://archive.org/download/vs6sp5/vs6sp5.exe` (archive.org item vs6sp5, "Visual Studio 6.0 Service Pack 5",
uploaded 2020-04-17), 136410832 bytes, sha256 10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604 (md5
971e5b1791ee90e6f397ec7fae520ba9 and sha1 6af12fb3e2c7c271be67c9c9833c63b82bb7b9bf, as archive.org lists them; the
same package MSVC600-SP5PP's LIBC.LIB and compilers come from). Authenticode Valid, signed by Microsoft Corporation
(VeriSign "Microsoft Software Validation v2" certificate 2000-04-04..2001-04-18, thumbprint
B159A52E3DD8CECD3A9A4A7A7392AA8DA7E7D67F, VeriSign time stamp). The package holds one multi-volume cab chain,
VS6sp51.cab .. VS6sp510.cab (not signed themselves; VS6sp51.cab 11065344 bytes, sha256
75d61a63d38334e3a212c18e80928d03c8119924a36ae08b52826ffeddf579da); `vc98\lib\libcmt.lib` (2000-08-23) spans volumes,
so all ten are extracted and 7-Zip opens the chain from the first.

| installed | member | size | sha256 | @comp.id |
|---|---|---:|---|---|
| LIBCMT.LIB | vc98\lib\libcmt.lib | 936402 | 28b9f04962378ec4668072f37d7fd2835cd6cacc17b40cf22002c57bd8e76714 | 10.8047 x503, 11.8047 x22, 12.7291 x40, 14.7299 x73 |

Why this release: server.dll's Rich header lists Utc12_C 8047 x125 and Utc12_CPP 8047 x1 for its CRT objects and no
9782. The toolchain's own `VC98\Lib\LIBCMT.LIB` (934378 bytes, sha256 a541c95e5ffdd6d5...; the MSVC600 base is SP6)
is SP6's rebuild: 10.9782 x503, 11.9782 x22. SP5's LIBCMT.LIB is still 8047, as SP5's LIBC.LIB (the exe's CRT, same
cab, 886594 bytes, sha256 9bfe3af117de0d67..., 10.8047 x503 / 11.8047 x22), so SP6 is the service pack that moved
the static CRTs to 9782. Both LIBCMT.LIBs hold the same 638 members in the same order. Linked, the server's Rich
entries become the original's apart from Utc12_C 8047 126 / 125 and Import0 125 / 127 (`dcp --target server rich`).

# mss32.lib made again from the game's Mss32.dll (`mss_lib.py`)

The original's mss32.lib is not on any SDK we have; the Rich header says what it was: 4.8447 x53 = members written
by LINK / LIB 6.00.8447 in the long format (31 visible imports + 20 that /OPT:REF dropped + descriptor + null
thunk; notes/vc6-data.md s28). `mss_lib.py` builds the library from the DLL the game ships (Miles 6.1c, 351 exports):

    python tools/toolchain/mss_lib.py [--dll <game>/Mss32.dll] [--msvc6 C:/Tools/MSVC600-SP5PP-qsort] [--out C:/Tools/MSS61C]

It writes a stub C file with one empty function per export (`_x@N` as __stdcall, `@x@N` as __fastcall, the rest
__cdecl), compiles it (`cl /c /O2`), links it as `mss32.dll` with `LINK /DLL /NOENTRY /IMPLIB` and checks that the
stub's export table (names, order, ordinals) equals the game DLL's, so the import library's hints are the DLL's.
Outputs:

* `<out>/lib/mss32.lib`: short-format members (Rich 1.0 per import, 4.8447 x3 for descriptor, null descriptor and
  null thunk). Used until s28, while dcp took no long-format import libraries.
* `<out>/lib-long/mss32.lib`: the same library after `LIB /CONVERT` (LINK /LIB /CONVERT): every import member becomes
  a long-format COFF object with @comp.id 4.8447, a 6-byte `.text` COMDAT thunk and `.idata$5/$4/$6`. This is the
  format of the original's library; CMakeLists.txt's library search path names `${MSS}/lib-long` (s29: Rich 4.8447 x53).

The members carry LINK's time stamps, so the libraries' hashes differ from run to run; the image does not depend on them.
