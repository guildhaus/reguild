# Build settings: the evidence for each

The build settings were declared in decompanion.toml until dcp's Phase B (dcp 3d66b22). Since then they live in
CMakeLists.txt, and dcp reads the build from build-cmake/. These are the declarations' reasons, word for word as they
stood in decompanion.toml at b36b41f1, with the value each one justified. CMakeLists.txt points here.

## Target exe

### compiler

Value: `cl 12.00.9044`

157 game objects carry C2 9044 (only MSVC600-SP5PP makes it), linker 8447 x53; rea byte-matched zlib 1.1.3 and 2664 functions with /O2 /Gy under this install (SP6 c2 9782 does not match)

### linker

Value: `link 6.00.8447`

157 game objects carry C2 9044 (only MSVC600-SP5PP makes it), linker 8447 x53; rea byte-matched zlib 1.1.3 and 2664 functions with /O2 /Gy under this install (SP6 c2 9782 does not match)

### cflags

Value: `['/O2', '/Gy']`

157 game objects carry C2 9044 (only MSVC600-SP5PP makes it), linker 8447 x53; rea byte-matched zlib 1.1.3 and 2664 functions with /O2 /Gy under this install (SP6 c2 9782 does not match)

### archives

Value: `['{dxsdk7}/lib/dinput.lib', '{dxsdk81}/lib/dxguid.lib', '{dxsdk81}/lib/strmiids.lib', '{toolchain.root}/VC98/Lib/LIBC.LIB']`

no MSVCRT import, single-threaded CRT: LIBC.LIB places 157 members against LIBCMT's 109; {dxsdk7}/lib/dinput.lib is the original's (DirectX 7.0a SDK, archive.org dx7adxf, Microsoft-signed; tools/toolchain/sdk_libs.py --dx7): Rich 19.9049 x3 (its long-format DirectInputCreateA + descriptor + null thunk) and 0.0 x2 (dilib2.obj / dilib1.obj without a comp id, at 0x5dd3e0..0x5de3e0 / ..0x5de450) exactly, VC98's 19.8034 x2 gone; its thunk COMDAT joins LINK's /OPT:ICF array, the survivor fit is refitted for it (notes/vc6-data.md s27, s29); the GUIDs come from the DirectX 8.1 SDK (archive.org dx81sdk_full, Microsoft-signed dx81sdk_full.exe, tools/toolchain/sdk_libs.py), the original's own (Rich 29.9178 dxguid, 28.9178 strmiids): its dxguid.lib reproduces the 9 DirectX GUIDs at 0x5eee50..0x5eeee0, its strmiids.lib the 7 GUIDs at 0x5eeee0..0x5eef50: both link unchanged, LINK places a member's COMDAT data in the member's section order, and strmiids.obj's is the image's when src/mov.c names CLSID_FilterGraph (the same bytes as CLSID_FilgraphManager, whose section comes later; dcp's link note 'data of strmiids.lib': the image's 7 at the image's addresses; DX 6.1's dxguid holds all 391 in one section, VC98's STRMIIDS.LIB another order). The GUID block lands before LIBC as at 0x5eee50; library_order puts dxguid.lib before ddraw.lib (improvement-reports/library-order-thunk-pass.md: the image-derived order is cyclic because LIBC pulls the KERNEL32 RtlUnwind thunk).

### library_order

Value: `['kernel32.lib', 'user32.lib', 'gdi32.lib', 'advapi32.lib', 'ole32.lib', 'winmm.lib', 'ws2_32.lib', 'dinput.lib', 'mss32.lib', 'dxguid.lib', 'ddraw.lib', 'strmiids.lib', 'LIBC.LIB']`

every library of the link, searched in this order (dcp orders unnamed libraries by file name). The import libraries follow the image's import directory: LINK pulls the descriptors in the order it searches the import libraries, and the directory holds kernel32 < user32 < gdi32 < advapi32 < ole32 < winmm < ws2_32 < dinput < mss32 < ddraw. The archives follow the sections: .rdata holds dxguid.lib < strmiids.lib < libc.lib, and .text holds ddraw.lib < libc.lib. The image's Rich header, read backwards as LINK's load order, lists 29.9178 (dxguid.lib) after 25.9210 (ddraw.lib), so the original searched dxguid.lib before ddraw.lib. Nothing else in the image decides that pair: dxguid.lib holds GUID data only, ddraw.lib imports only, and a link with the two swapped changes no byte of the sections (notes/vc6-data.md s29, s30)

### link_time

Value: `0x3f7a867a`

the original's file header TimeDateStamp 0x3f7a867a (2003-10-01 07:47:06 UTC); LINK 6 stamps time(NULL), the toolchain's LNKCRT.dll returns %LNKCRT_TIME% for it (tools/toolchain/lnkcrt, built by tools/bootstrap.ps1; formerly build_lnkcrt.py)

### kind

Value: `gui`

the original's optional header Subsystem is 2 (IMAGE_SUBSYSTEM_WINDOWS_GUI) and its entry is LIBC's WinMainCRTStartup, which calls the sources' WinMain; declared so the link line does not depend on LINK picking the subsystem from the entry it finds. Its ImageBase 0x400000 is LINK's default, so no base is declared; it exports nothing, so no exports_def

### resources

Value: `['res/exe.rc']`

the image's .rsrc holds one icon group, GROUP_ICON 101 (ICON 1 32x32 and ICON 2 16x16, 16 colours), language 1031, resource directory time stamp 0; VC6 RC (Common/MSDev98/Bin) and the CVTRES LINK runs rebuild the 1288-byte block byte for byte, with the original's Rich CVTRES entry (tool 6, build 1735)

## Target server

### compiler

Value: `cl 12.00.9044`

the Rich header carries the exe's toolchain: Utc12_2_C 9044 x37 (the game's objects; only MSVC600-SP5PP makes it), Linker600 8447 x1, Utc12_C 8047 x125 (VC6's shipped CRT objects); built 2003-10-01 with the exe (0x3f7a8411); /O2 /Gy as the exe's, which byte-matches every function of it under this install

### linker

Value: `link 6.00.8447`

the Rich header carries the exe's toolchain: Utc12_2_C 9044 x37 (the game's objects; only MSVC600-SP5PP makes it), Linker600 8447 x1, Utc12_C 8047 x125 (VC6's shipped CRT objects); built 2003-10-01 with the exe (0x3f7a8411); /O2 /Gy as the exe's, which byte-matches every function of it under this install

### cflags

Value: `['/O2', '/Gy', '/MT']`

/O2 /Gy as the exe's, which byte-matches every function of it under this install (201 of the DLL's functions byte with them: dcp layout shared); /MT because the image links LIBCMT (TlsAlloc imported, no MSVCRT): without it the objects' /DEFAULTLIB:LIBC pulls LIBC beside LIBCMT and the link fails with LNK2005

_MT at compile level as well (round 25): the server's gzio calls LIBCMT's _errno (0x10018d74) where the exe's writes
the global errno: get_byte `call _errno` at 0x100035f8, destroy at 0x100036bd, gzread at 0x10003792 (the exe's
get_byte `mov dword ptr [errno], 0` at 0x462ff8); gzio sorts among err, mem, net, tr and vfs in the server's object
order, one project. server_main's Init calls _beginthread, which VC6's process.h declares only under _MT

### archives

Value: `['{vc6sp5crt}/LIBCMT.LIB']`

the multithreaded static CRT: the image imports TlsAlloc / TlsFree / TlsGetValue / TlsSetValue and no MSVCRT; LIBCMT.LIB places 109 members (32896 bytes) against LIBC's 76. {vc6sp5crt}/LIBCMT.LIB is Visual C++ 6.0 SP5's (vc98\lib\libcmt.lib of VS6sp51.cab in vs6sp5.exe, archive.org item vs6sp5: 136410832 bytes, sha256 10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604, Authenticode Valid, signed by Microsoft Corporation; tools/toolchain/sdk_libs.py --vc6sp5crt): 936402 bytes, sha256 28b9f04962378ec4668072f37d7fd2835cd6cacc17b40cf22002c57bd8e76714, @comp.id 10.8047 x503 / 11.8047 x22 (12.7291 x40, 14.7299 x73), the same 638 members in the same order as the toolchain's. The toolchain's own LIBCMT.LIB is SP6's rebuild (10.9782 x503 / 11.9782 x22), but the image's Rich header carries Utc12_C 8047 x125 and Utc12_CPP 8047 x1 and no 9782: the original was linked with a pre-SP6 LIBCMT, as the exe with SP5's LIBC.LIB (the same cab, the same 8047 build)

### library_order

Value: `['kernel32.lib', 'user32.lib', 'ws2_32.lib', 'winmm.lib', 'LIBCMT.LIB']`

every library of the link: the import libraries in the image's import directory order (kernel32 < user32 < ws2_32 < winmm; the same PSDK 3672 libraries as the exe: Rich Implib710 2179 x7 and 2067 x2), then the CRT archive. The .text chain ws2_32 < libcmt < kernel32 contradicts the import directory; as for the exe, the import directory decides until the link shows otherwise

### link_time

Value: `0x3f7a8411`

the original's file header TimeDateStamp 0x3f7a8411 (2003-10-01 07:36:49 UTC, eleven minutes before the exe's); LINK 6 stamps time(NULL), the toolchain's LNKCRT.dll returns %LNKCRT_TIME% for it (tools/toolchain/lnkcrt, built by tools/bootstrap.ps1; formerly build_lnkcrt.py)

### kind

Value: `dll`

the original's file header Characteristics 0x210e carry IMAGE_FILE_DLL, its entry 0x1001a0b0 is LIBCMT's _DllMainCRTStartup: LINK /DLL. Its ImageBase 0x10000000 is LINK's /DLL default, so no base is declared

### exports_def

Value: `src/server.def`

the image's export table: Exit @1 (0x10008cf0) and Init @2 (0x10008cc0), both by name, export directory name server.dll (dcp exports def)

### units

Value: `['src/adler32.c', 'src/srv/udp.c', 'src/srv/compress.c', 'src/crc32.c', 'src/deflate.c', 'src/err.c', 'src/gzio.c', 'src/infblock.c', 'src/infcodes.c', 'src/inffast.c', 'src/inflate.c', 'src/inftrees.c', 'src/infutil.c', 'src/mem.c', 'src/net.c', 'src/trees.c', 'src/unzip.c', 'src/tr.c', 'src/vfs.c', 'src/zutil.c', 'src/server_main.c', 'src/srv/srv_net.c', 'src/srv/amt.c', 'src/srv/ai.c', 'src/srv/ahm.c', 'src/ahm_net.c', 'src/srv/gv.c', 'src/srv/cmfight.c', 'src/srv/cm.c', 'src/srv/grave.c', 'src/srv/gs.c', 'src/srv/hmt.c', 'src/srv/ls.c', 'src/lb.c', 'src/rd.c', 'src/srv/f3gm.c', 'src/srv/f3gmt.c']`

the server's 37 objects (Rich Utc12_2_C 9044 x37) in link order: each unit at its first function in .text (adler32 0x10001000 .. f3gmt 0x10014020); the units without surviving code placed by their data: net (src/net.c whole, all code removed by /OPT:REF) between mem and trees: its literal 'Unknown winsock error %u!!!' 0x10027950 between mem's and trees' .data, its .bss 0x10031234..0x10031258 (the exe's 0x24-byte block) between mem's and vfs's; compress (src/srv/compress.c, zlib 1.1.3's file, its code removed) between udp and crc32: deflateInit's literal '1.1.3' 0x10026034 follows udp's udp_Socket and precedes deflate's my_version pointer to it (0x1002603c), so an object between udp and deflate defined it first, and compress sorts there by name; gs between gv and rd by .bss (ai_NextCrimeId 0x10031ff8 right after gv's .bss block, before rd's veg_NextId 0x10031ffc), after grave as in the exe (grave < gs; cmfight, cm, grave hold no .bss, nothing else orders it). The server's net_Error copy at 0x1000a3c0 is srv_net's srv_NetError (follows server_main in .text; net.obj defines net_Error). unzip is src/unzip.c whole: the image holds unz_copyright (0x10024300) and unzOpen's 'rb' (0x100279a8 between trees' and vfs's .data). .bss is each object's block in this order (vfs_Root / vfs_EntryPool, gv's 0xd50 bytes, an unread 0x30 after server_main, f3gm's unread 0x1c), then LIBCMT's, then the commons in reverse link order (f3gmt .. amt, server_main up to 0x11760c78 with ai_EventId, mem, err). Mixed by ratio of server functions to the file's: where the server uses little of a file, its unit is a trimmed copy src/srv/<unit>.c holding only the server's functions and data and what they need, in the file's order, with server addresses (udp 1/4, amt 11/64 with its named constants amt_TabA .. amt_Pay (.rdata 0x10024368, no reader), ai 1/55, ahm 1/31, gv 1/20, cmfight 2/103, cm 70/240, grave 19/50, hmt 1/30, ls 9/48, f3gm 5/63, f3gmt 65/207, gs data only); where it uses most of a file, the game's file compiled with DCP_TARGET_server keeps what the server lacks under #ifndef DCP_TARGET_server (err 9/10 with err_Log compiled for net.obj and removed by /OPT:REF, tr 5/8, ahm_net 8/15, rd 5/11, mem 7/11 with mem_IsValid out (its pool functions compiled for vfs.c and removed)); zlib's other files with gzio (8/14: gz_open / gzopen / gzwrite / gzseek .. compiled and removed by /OPT:REF), net (0/8), unzip (3/18), vfs (3/33, but for vfs_RealFileSize: the Rich header's AliasObj60 x6 = strnicmp (rd) + stricmp / strupr / mkdir / getcwd (vfs's code) + one, strlwr (vfs_LowerCase); vfs.c whole also gives Import0 125 of the image's 127 against 115 with the trimmed copy, and its .bss vfs_Root / vfs_EntryPool sit in the image), server_main and lb whole; srv_net is a server object of its own (name ours); server_main's plain .data opens with the readerless srv_TalkText 'This is Gilde talking, can you hear me?' (0x10027ab0, the block 8-aligned by its path buffers). dcp's L3 still reports net's literal against srv_net's code (bug report l3-literal-slot-apart-from-code): it does not see net.obj, which has no code, as the literal's first definer

## Target tl

GildeGold_TL.exe, the Direct3D 8 ("TL", transform and lighting) build of the game: sha256
cd40c06ee82db8e240a32d50f24481dfa980594a6faebd5c55989ef08cb2f6d0, 2494464 bytes. These reasons were written with
the target (not carried over from decompanion.toml). The Rich header of our link equals the original's entry for
entry and in the same order (Import0 1.0 x224 with the TL's main_PaintWindow, units, below); every library entry
below is confirmed by it.

### compiler, linker

Value: `cl 12.00.9044`, `link 6.00.8447`

the exe's toolchain: Rich Utc12_C 48.9044 x154 (the game's objects; only MSVC600-SP5PP makes it), Linker600 8447
x53 (mss32.lib's long-format members, as the exe), Cvtres 6.1735 x1; linked 2003-10-01 five minutes after the exe.
3405 of the exe's 4664 game functions are in the TL byte for byte but for their relocated fields (tools/tl/tl_addrs.py)

### cflags

Value: `['/O2', '/Gy', '/MT']`

/O2 /Gy as the exe's (the shared functions are the exe's code byte for byte); /MT because the image links the
multithreaded CRT: its WinMainCRTStartup (0x6082a3) calls _mtinit between _heap_init and _ioinit (`call 0x609dfb`,
failing with _RT_THREAD 0x10), it imports TlsAlloc / TlsGetValue / TlsSetValue, and the Rich header counts the
CRT objects of LIBCMT (below). As for the server, the objects' /DEFAULTLIB:LIBC would otherwise pull LIBC beside it

_MT at compile level as well (round 25, 2026-12-13), not only the link: VC6's errno.h / stdlib.h / stddef.h define
errno as `(*_errno())` under _MT (or _DLL, which the image's missing MSVCRT import rules out) and as the global
`errno` otherwise. zlib's gzio, compiled in the game's link order between tex_alias and d2 (one project with the
game's units, not a library appended after them), reads errno in four functions, and all four call LIBCMT's _errno
(0x605ae8) in the image: get_byte `call _errno` at 0x453cc8, gzread at 0x453e62, gz_open at 0x453ae0, destroy at
0x453d8d; the exe's same functions (no /MT) write the global instead (get_byte `mov dword ptr [errno], 0` at
0x462ff8, errno 0x6f2fa4). Every TL unit compiled with the build's command line minus /MT and judged per function
against the image (relocations masked; a scratch probe on declunit.py's compile / judge): those four fall (114, 76,
66, 415 bytes), and of the game's units three byte functions fall (d3_AddFLChunk 4, ai_TutorialInitChapter2 6,
ai_CharInfoPanel 4) and ai_TutorialInitChapter3 moves away (60 -> 88); nothing becomes equal (4545 equal with /MT,
4538 without). No unit is better without /MT, so no per-unit flags. Round 24's ai.c that made ai_CalcMeisterWache
byte took the exe's headers as well: /MT alone moves no function of ai.c

### archives

Value: `['{vc6sp5crt}/LIBCMT.LIB', '{dxsdk81}/lib/d3dx8.lib', '{dxsdk81}/lib/dxguid.lib', '{dxsdk81}/lib/strmiids.lib']`

LIBCMT.LIB is the server's, Visual C++ 6.0 SP5's (Utc12_C 8047): Rich Utc12_C 10.8047 x158, Utc12_CPP 11.8047 x10
(D3DX8's C++ runtime: new / delete, EH, RTTI), Masm613 14.7299 x39, 12.7291 x10, all equal with our link.
d3dx8.lib is the DirectX 8.1 SDK's (dx81sdk_full.exe, archive.org, Microsoft-signed; tools/bootstrap.ps1, formerly tools/toolchain/sdk_libs.py):
the image holds D3DX8 (strings of the X file templates, IJG libjpeg, libpng, DXTn), and the SDK's d3dx8.lib alone
carries the image's library entries: Utc13_CPP 29.9178 x81 (80 C++ members and dxguid's), Masm614 18.8444 x1 (its
`.\Release\math.obj`, AMD's math, the only 18.8444 member anywhere in the toolchain), 0.0 x8 (its eight
`objf\i386\*sse*.obj` members, Intel's SSE / SSE2 math, without a comp id), Utc13_C 28.9178 x4 (its init.obj,
dinput8.lib's c_dfDIMouse / c_dfDIKeyboard members, strmiids.lib); 1272 of its and LIBCMT's functions are found
once each in the image's .text with their relocated fields wildcarded (D3DX8 0x5cb300..0x604514 and
0x614293..0x6146b5, LIBCMT 0x6055a0..0x6141e9). dxguid.lib and strmiids.lib are the exe's (IID_IDirectInput8A is
dxguid's)

### library_order

Value: `['kernel32.lib', 'user32.lib', 'gdi32.lib', 'advapi32.lib', 'ole32.lib', 'winmm.lib', 'ws2_32.lib', 'uuid.lib', 'mss32.lib', 'd3d8.lib', 'd3dx8.lib', 'dxguid.lib', 'ddraw.lib', 'strmiids.lib', 'dinput8.lib', 'LIBCMT.LIB']`

d3dx8.lib before dxguid.lib, dinput8.lib after strmiids.lib: the image's .rdata holds the D3DX / Direct3D 8 IIDs
inside D3DX8's data (IID_ID3DXMesh .. IID_IDirect3DBaseTexture8 at 0x619938..0x6199c8, d3dx8's init.obj's section
order) and dxguid's block after it holding the DirectInput GUIDs alone (0x61cbf0..0x61cc60), then strmiids'
(0x61cc60..0x61ccd0), then dinput8's c_dfDIKeyboard / c_dfDIMouse (0x61cebc / 0x61d0c4), then LIBCMT. The IIDs are
selectany COMDATs both init.obj and dxguid.obj define, and the first object loaded keeps them: with dxguid.lib
searched first ours were dxguid's, whose IID_ID3DXMesh / IID_ID3DXBaseMesh are the DirectX 8.0 values
({9D84AC46-..}, in the 8.0 and 8.1 SDKs' dxguid.lib alike) while the 8.1 SDK's d3dx8mesh.h and d3dx8.lib's init.obj
carry the image's ({CCAE5C3B-4DD1-4D0F-997E-4684CA64557F} at 0x619938). So the original is the DirectX 8.1 SDK's
throughout (d3d8.h D3D_SDK_VERSION 220, d3dx8.lib's Rich 29.9178 / 28.9178 / 18.8444 entries) and only the search
order differed. With this order both IIDs are byte (library 2427 -> 2429), the GUID, strmiids and dinput8 blocks
follow each other as in the image, and the Rich header and the import directory are unchanged (ddraw.lib loads
nothing, d3dx8.lib, dxguid.lib and strmiids.lib import nothing, so d3d8 < DINPUT8 stays).

the import libraries in the image's import directory order (KERNEL32 < USER32 < GDI32 < ADVAPI32 < ole32 < WINMM <
WS2_32 < mss32 < d3d8 < DINPUT8), the exe's archives in the exe's order (dxguid before ddraw), the CRT last. The
Rich header read backwards as LINK's load order puts Utc1310_C 95.2179 (uuid.lib) right after the Platform SDK's
import libraries and before mss32.lib's Linker600 8447: uuid.lib is named on the command line (VC6's default
project libraries name it) and searched after ws2_32.lib; with this order our link's Rich header has the
original's order. It is the Platform SDK 3672's Uuid.Lib (its members are Utc1310_C 2179; VC98's UUID.LIB members
carry no comp id): one member is loaded (IID_IUnknown's unknwn_i.obj, for D3DX8). ddraw.lib stays in the link
though the image imports nothing from DDRAW.dll: Implib700 25.9210 x6 counts the descriptor and thunk members of
three DirectX import libraries (d3d8, dinput8 and ddraw, two each, as the exe's ddraw.lib x2), so the TL's code still
names a DirectDraw function in code /OPT:REF removed. The TL's own code calls none (tl:0x417fe0..0x419969, d8_vesa, is
Direct3D 8 throughout; d8_vesa keeps dd_vesa's dd_GuidToString / dd_StringToGuid at 0x418f20 / 0x4190e0). Our link
without a DirectDraw reference loads Implib700 x4; src/tl/d8_vesa.c's dd_EnumDrivers (unlinked, ours) names
DirectDrawEnumerateA and makes it x6 (LINK warns LNK4089: DDRAW.dll discarded, as the image has no DDRAW import).
Import0 is then the image's 224 (units, below). d3d8.lib and dinput8.lib are the DirectX 8.1 SDK's (Implib700 9210; Direct3DCreate8 and
DirectInput8Create by name, hint 0 as the image's)

### link_time

Value: `0x3f7a87ac`

the original's file header TimeDateStamp 0x3f7a87ac (2003-10-01 07:52:12 UTC, five minutes after the exe's);
LINK 6 stamps time(NULL), the toolchain's LNKCRT.dll returns %LNKCRT_TIME% for it (tools/toolchain/lnkcrt, built by tools/bootstrap.ps1; formerly build_lnkcrt.py)

### kind

Value: `gui`

the original's optional header Subsystem is 2 (IMAGE_SUBSYSTEM_WINDOWS_GUI), ImageBase 0x400000 (LINK's default),
no exports; its entry 0x6082a3 is LIBCMT's WinMainCRTStartup

### resources

Value: `['res/exe.rc']`

the image's .rsrc is the exe's 1288 bytes but for the three data entries' RVAs (the section's address differs):
GROUP_ICON 101 with the same two icons; the icon is extracted from the TL's own original (sha256 checked)

### include_dirs

Value: `['{dxsdk81}/include', '{dxsdk6}/include']`

the TL calls Direct3DCreate8, D3DX8 and DirectInput8Create (DIRECTINPUT_VERSION 0x800 at 0x4104a4,
IID_IDirectInput8A), which only the DirectX 8.1 SDK's d3d8.h / d3dx8*.h / dinput.h declare; tools/bootstrap.ps1 (formerly tools/toolchain/sdk_libs.py)
installs those headers alone into {dxsdk81}/include, so ddraw.h and d3d.h stay the DirectX 6.1 SDK's as for the
exe. The image settles it: d3d8.h is the 8.1 SDK's (D3D_SDK_VERSION 220, push 0xdc at tl:0x4180cc; the 8.0 SDK's is
120), its D3DADAPTER_IDENTIFIER8 0x42c and D3DCAPS8 0xd4 give d8_vesa's adapter record of 0x508 bytes (the image's
stride, tl:0x418000..); dinput.h is DirectInput 8's: di_PollKeyboard passes cbObjectData 0x14 to GetDeviceData
(tl:0x411027), the DIDEVICEOBJECTDATA with uAppData (DirectInput 7's is 0x10), and all 35 di_input items are byte with
it. The units that include ddraw.h (DX 6.1) and not d3d8.h compile as in the exe

### units

Value: the exe's units in the exe's order, src/dd_vesa.c replaced by src/tl/d8_vesa.c, without src/dd_color.c,
src/d3_shade.c and src/surf.c, src/shp.c as two objects: src/tl/shp.c and src/tl/shp_d3d.c in shp_asm's place
(round 34, below)

the game code of the image keeps the exe's unit order (tools/tl/tl_addrs.py: 3506 of the exe's functions placed
by exact or contextual match lie in the exe's order, bio at 0x401000 .. shot ending 0x5cb2c7, followed directly by
mss32.lib's code member at 0x5cb2d0 as in the exe), and the .data order with it. dd_vesa is d8_vesa in the TL (the
image's own name, its strings where dd_vesa's were, its code between d3_snd and qnt). The Rich header counts 154
game objects (Utc12_C 48.9044) against the exe's 157 (mss32lib among them in both): three of the exe's objects are not
in the TL (d3_shade, below; dd_color and shp_asm), and with these three gone our link's count is the image's:
- src/dd_color.c is our split of Dd_vesa.c (notes/vc6-data.md), and its dd_RGB, dd_SplitRGB and dd_Line are
  d8_vesa's in the TL (tl:0x419760, 0x419810, 0x419290; dd_Line's message names "d8_vesa.c");
- shp_asm (the inline-assembly 8-bit shape blitters d2_ShpBlit8 / d2_ShpBlit8To16 / d2_ShpDarken16 and their
  d2_ShpDataOfs): no function found, d2_ShpDataOfs (exe 0x5fef00) gets no vote from the TL's code, and its callers
  d2_ShpBlit / d2_FillRect and the 16-bit blitters of shp around them are not in the TL (only d2_SetClipRect and
  shp's data are; the TL draws shapes through Direct3D: the 42 TL functions between shp and ai); its one datum
  `d2_ShpDataOfs = 50` is not in the TL's .data either (shp's d2_ShapeMaxTile tl:0x628110 is followed by shp's
  strings and ai's ai_DifficultyValue tl:0x6281a0, no 50 between them), so shp_asm.obj was not linked;
- surf (DirectDraw surface scaling and format conversion on DDSURFACEDESC2) stays in the TL's link at its place
  (after d8_vesa, before qnt) though nothing of it survives: in the exe its code follows Dd_vesa.c
  (0x41ebc0..0x4206d0, before qnt); in the TL d8_vesa ends at tl:0x419969 and qnt_Quantize starts at tl:0x419970,
  no function of it is found, its callers (d3_d3d's texture loader, d3t_CreateSnowMipmaps, ai_Screenshot) are not in
  the TL (D3DX8 loads, filters and saves the TL's surfaces). It has no data, no literal and no import, so its object
  leaves no byte; it is the 154th object the Rich header counts (Utc12_C x154; with surf, shp_asm and dd_color all
  removed our link had x153). Of the exe's four objects the TL could lack, surf is the one that can still be linked:
  dd_color's functions are d8_vesa's in the TL (a second definition), shp_asm's datum is not in the image, and
  d3_shade's two functions sit inside the TL's d3_light (below). Its code COMDATs enter LINK's /OPT:ICF array.
  Round 34: surf is out of the link again, because the TL's shapes are two objects (next bullet) and the count
  stays 154 only with one object less; of the candidates surf is the one without any byte (its place was free, the
  image does not show it). Its 12 code COMDATs left LINK's /OPT:ICF array with it: round 28's ICF fit was made with
  them (icfsim: survivors_wanted 60 / 77 -> 37 / 77, the layout phase's to refit; notes/tl-layout-deferred.md).
- src/shp.c is two TL objects, src/tl/shp.c (tl:0x469280..0x469560: d2_SetColourFormat .. d2_FreeAnim, the exe's
  shp functions in the exe's order, d2_GetFileShape in d2_GetFrame's place) and src/tl/shp_d3d.c (tl:0x469560..
  0x46be40: d2_PlanTiles .. d2_ResetShapes, the Direct3D 8 shape code; the name is ours), linked where the exe has
  shp and shp_asm. Evidence (round 34): d2_LoadBank (tl:0x469ce0) compiles to the image only with d2_GetFileShape
  (tl:0x469320) unknown to it: VC6 keeps no callee summary or register set for a function of another object, so the
  min / max loop reloads f->n after each call (tl:0x469de6) and keeps nothing in edx across it (dcp: 2042 -> 174
  differing bytes; a dead write in d2_GetFileShape, round 22's stand-in, gave the reload only; no summary part alone
  gives the rest), while d2_PlanTiles (tl:0x469560) must stay known to it (opaque: worse). So the boundary lies in
  tl:0x469320..0x469560, and shp's data put it after d2_FreeAnim: .data holds the exe's shp data (marker colours,
  clip right / bottom, d2_SurfPitch, tl:0x6280f4..0x628108) before the Direct3D shape data and literals (d2_ShapeFormat
  tl:0x628108 .. "plyshpbank"), the zero-initialised block the same (d2_ShpW .. d2_LastAnimTick tl:0x71b910..0x71b924,
  then d2_QuadCount .. d2_ShapesBegun), each object's block contiguous in link order. No byte of either object
  moved (dcp: 0 items fell, every datum at its address).
src/ts_texture.c is src/tl/ts_texture.c in the TL (the units' place unchanged, tl:0x450e60..0x452190 between d3_sm and tex_alias): the TL's texture manager keeps one Direct3D 8 texture per slot (TSTEXTURE of 0x70 bytes, tex_Init tl:0x450f90 allocates count * 0x70), has no surface cache, no colour tables and no software loader (none of the exe's ts_InitCache .. ts_CacheFetch, ts_GetHiColTab, ts_LoadSoft is in the image), and tex_Load / tex_Reload / tex_Free / tex_Create are rewritten; most of the unit changed, so a copy (the src/tl/d3_engine.c rule) rather than guards.
src/surface.c is src/tl/surface.c in the TL (tl:0x467fd0..0x469280, between gfx and shp): the TL's surface is a Direct3D 8 texture or image surface (D2SURF of 0x5c bytes, d2_MakeSurface tl:0x468e70 allocates 0x5c, "gfx:gfx_CreateSurface:s"), locked by LockRect and blitted by CopyRects or through D3DX's render-to-surface (d2_BlitPartD3D tl:0x4684d0); eight of the exe's functions (d2_SetColour, d2_ConvertRgbTo16, d2_Convert16ToRgb, d2_BlitPartToDD, d2_CopySurface, d2_PutPixel, d2_PutPixelClipped, d2_DrawRectOutline) are not in the image, the rest is rewritten but for d2_CompareColour / d2_GetBmpSize, d2_MakeSurface follows d2_SetSurfaceClip, and nine TL-only functions sit among them: a copy. src/shp.c is src/tl/shp.c (tl:0x469280..0x46be40, between surface and ai): the TL draws shapes as textured quads (d2_SetQuad tl:0x46a8a0, the vertex buffer d2_ShapeVB tl:0x71b934) and its banks keep a count at +4 and a frame table at +0x18 (tl:0x46a610); d2_LoadBank (tl:0x469ce0) turns a shape file's bank into textures; of the exe's functions only d2_SetClipRect, d2_StartAnim, d2_FreeAnim and some of shp's data are unchanged, the other kept ones are rewritten and the run-length grabbers, blitters, converters and the light table are gone: the TL's own file (include/shp.h names the file records D2FILESHP / D2FILEBANK in the TL and gives it its own D2SHP / D2BANK).
src/d3_sky.c is src/tl/d3_sky.c in the TL (tl:0x44e5c0..0x44f3a0, between d3s and d3_sm): the TL's sky keeps its vertices and indices in a Direct3D 8 vertex / index buffer (D3SKY of 0x390 bytes, d3sky_Create tl:0x44f2a0; d3sky_CreateBuffers tl:0x44f1d0 / d3sky_FreeBuffers tl:0x44f250 sit before d3sky_Create), d3sky_DrawLayer / d3sky_Build / d3sky_Draw / d3sky_Init / d3sky_Create / d3sky_Destroy are rewritten, the unit includes <d3d8.h> (d8_vesa.h), not <d3d.h>: a copy.
src/d3_light.c is src/tl/d3_light.c in the TL and src/d3_shade.c is not a TL unit (tl:0x4464c0..0x446f20, between d3_io_fl and d3_vec): the TL lights through the Direct3D 8 device's lights (d3_LightSetup tl:0x446a70, d3_LightSet tl:0x446d30: SetLight / LightEnable), keeps none of the exe's software lighting (vertex records, relighting, d3_SetVertexColors), and has d3_ShadeInit / d3_ShadeReset (allocating its light lists, "d3l:ActiveLights" / "d3l:LightList" at tl:0x6264e0..) followed by d3_SetMaterial (tl:0x446740) in one object with d3_LightInvalidate: a copy holding the whole unit (the exe's split of d3_shade has no TL counterpart); src/tl/d8_vesa.c stubs what the exe's other units still name of the exe's lighting.
src/d3_anim.c is src/tl/d3_anim.c in the TL (tl:0x42a8b0..0x42ffc0, before d3_d3d): the image orders the cache functions differently (d3anim_Purge tl:0x42deb0 after d3anim_Release, d3anim_StartAnim and d3anim_CalculateAnimNormals before d3anim_MaxRadius) and has four functions of its own between them: tl:0x42e9d0 (D3DXCreateMeshFVF of an animated stock object's expanded points, called by d3anim_StartAnim tl:0x42e119 and d3anim_GetMesh), tl:0x42ecd0 (d3_vtx's blend weights), tl:0x42ee30 (the animated points into the locked vertex buffer, one loop per count of running slots) and d3anim_GetMesh tl:0x42fe50 (d3_DrawObject, d3_MirDrawObject, d3s_Project). The rest is the exe's: a copy in the image's order.

src/d3_fl.c is src/tl/d3_fl.c in the TL (tl:0x4346a0..0x43ad60, between d3_event and d3_interface): none of the exe's texture cache, blenders (d3fl_BlendC / d3fl_BlendMMX, "d3_fl:TextureCache") or tile rasterizer (d3fl_Draw, d3fl_UpdateTiles, d3fl_Prerender) is in the image; the TL draws each tile as D3DX meshes, one pair per tile type, built by tl:0x435210 ("d3fl:MaterialSubMap" .. "d3fl:BlendAttributes" at tl:0x625274 .. 0x6251c0) and created by d3fl_Inflate (tl:0x434740, D3DXCreateMeshFVF), lit into their vertex buffers by d3fl_MakeLight (tl:0x437af0), culled by d3fl_Prepare (tl:0x439a10) and drawn by d3fl_DrawTiles (tl:0x439dc0); the water is a vertex and an index buffer per tile (d3fl_PrepareWater tl:0x436740 "d3fl:TileRegions", d3fl_DrawWater tl:0x439230); the map keeps the types' textures at tl:0x30 (d3fl_LoadTexture tl:0x438390, tex_Load of "<name>_high") and texture coordinates per point ("d3fl:TexUVs"). Loading, the divide and light maps, the water regions, map_Pick / map_Region and d3fl_FarDist are the exe's: a copy in the image's order.
src/d3_mir.c is src/tl/d3_mir.c in the TL (tl:0x4476a0..0x447b30, between d3_mat and d3_par): the TL mirrors by drawing the meshes again with their world matrices reflected at the mirror's plane (d3_MirRender tl:0x4476a0: D3DXMatrixReflect, the cull mode turned, d3d_Mirrored set; d3_MirDrawObject tl:0x447830, d3_DrawObject's mirror copy), and none of the exe's functions (outline edges, clipping planes, mirrored point copies) or "d3_mir:" tags is in the image: a copy holding the two functions and their two matrices (tl:0xfe60c0 / 0xfe6100).
src/d3_par.c is src/tl/d3_par.c in the TL (tl:0x447b30..0x449e10, between d3_mir and d3_quad): the TL draws particles as Direct3D 8 point lists from a dynamic vertex buffer (tl:0xfe5d9c, created by par_Init tl:0x447b30 with the vertex format tl:0x661a30, the point size where the FVF caps allow it; released and created again by tl:0x447bf0 / 0x447c10), par_Create allocates "d3_par:TexIndices" / "d3_par:PartIndices" (tl:0x62651c / 0x626508) in place of the exe's point and triangle arrays, par_Draw (tl:0x447ff0) fills the buffer per texture and par_DrawAll (tl:0x448470, d3_Render's) draws the list; the emitters are the exe's. A copy with these forms, the emitters unchanged.
src/d3s.c is src/tl/d3s.c in the TL (tl:0x44bcf0..0x44e5c0, between d3_quad and d3_sky): none of the exe's span and triangle rasterizer is in the image; the TL renders the D3DX mesh flattened by D3DXMatrixShadow into the cached shadow texture through ID3DXRenderToSurface objects (d3s_CreateTargets tl:0x44c440, D3DXCreateRenderToSurface), picks the texture format by CheckDeviceFormat (d3_InitShadows tl:0x44bf10) and keeps a vertex and index buffer per shadow slot (d3s_AddShadow tl:0x44cdf0, d3s_DrawObject tl:0x44e4e0): a copy with the TL's functions in the image's order. src/tl/d3_sm.c's d3sm_Build does not call the rasterizer (tl:0x450350).
src/d2.c, gfx.c, d3_tools.c, d3_io_t.c, d3_sm.c and d3_mat.c are src/tl/d2.c, gfx.c, d3_tools.c, d3_io_t.c, d3_sm.c and d3_mat.c in the TL (each at the exe unit's place). The exe names these library units by path in its D3DCHECK texts (`D:\develop\Units\d2.v1\GFX.C`, `Units\d3_tools\d3_tools.c`): outside the game, and the d2 unit versioned by directory (`d2.v1`). The TL holds none of those texts, and its shape code still writes its debug dump to "d:\develop\d2_test\textures\surf%02i.bmp" (src/tl/shp.c): its Direct3D 8 2D layer is a new version of the d2 unit developed in a test project of its own, as d8_vesa is a copy of Dd_vesa.c under a new name. Every one of these units was switched throughout (d2 129 blocks, gfx 18, d3_tools 28, d3_io_t 10, d3_sm 11, d3_mat 2: changed lines against the exe's file, + / -: d2 1011 / 985, gfx 64 / 77, d3_tools 229 / 535, d3_io_t 300 / 94, d3_sm 110 / 132, d3_mat 2 / 113), so copies holding the TL's form only (made by resolving the switch, each side's token stream unchanged; notes/tl-structure-evaluation.md, B). The game's units stay shared.
The other units without an unchanged function are present: d3_d3d and d3_scene (Direct3D 8 render states, viewport
and texture loading at tl:0x42ffc0..0x430b0c between d3_anim and d3_engine, "d3d:LoadTexture"; d3_BeginScene /
d3_EndScene / d3_SetBlendState at tl:0x430660 / 0x430770 / 0x4307d0 by their IDirect3DDevice8 BeginScene / EndScene
calls; src/d3_d3d.c and src/d3_scene.c are src/tl/d3_d3d.c and src/tl/d3_scene.c in the TL: none of the exe's Direct3D 6 functions is in the image, the nine TL functions set Direct3D 8 states, viewport / projection (D3DXMatrixPerspectiveFovLH) and textures (D3DXCreateTexture, D3DXCreateTextureFromFileInMemoryEx), so copies holding only them, and src/tl/d8_vesa.c stubs what the exe's other units still name of the exe's), d3_mir (its two TL functions at tl:0x4476a0 / 0x447830 between d3_mat and d3_par: clip planes and the
mirrored draw, D3DXMatrixTranslation; the exe's outline code and its "d3_mir:" tags are gone), d3_vtx (between d3_pose
and d3s), tex_alias (between ts_texture and adler32). src/tl/d8_vesa.c is the image's d8_vesa
(tl:0x417fe0..0x419969), followed by stubs, not in the image, for what the exe's other units still name of dd_vesa,
surf and shp_asm. Import0 x224 as the image's: the TL's main_PaintWindow (unlinked, ours, src/main.c) names BeginPaint,
FillRect and EndPaint but not SetBkMode, SetTextColor and TextOutA, because the image's hint/name strings (.idata$6,
LINK's pull order) put SetTextColor and SetBkMode after LIBCMT's imports (pulled by D3DX8's font code), not in the
game's GDI32 batch after GetStockObject; without TextOutA our link counts the image's x224 (was x225). With it, the
TL's sv_OpenBook calling stricmp (OLDNAMES, as the exe's sv code) and the TL's perror call moved from d3_io_t to d2
(src/tl/d2.c d2_FileReadable: the image's LIBCMT code has commit.obj before osfinfo.obj, so perror is named after
gzio's fflush), the image's hint/name strings equal ours in order and the import address table is 210/229 at the
image's index, all DLLs but mss32 exact (notes/tl-layout-deferred.md, IAT).
Also gone from src/tl/d8_vesa.c: the stub table d8_LibraryRefs (D3DX8 functions kept in the link before their callers'
sources named them): every caller names them now, and the table's relocations put its D3DX8 symbols first in
d8_vesa's symbol table, so LINK loaded d3dx8tex.obj before d3dx8core.obj (the image: d3dxmath, d3dx8core by
d8_RestoreObjects' D3DXCreateFont, createmesh, d3dx8tex), which moved WideCharToMultiByte and GetModuleHandleA in
KERNEL32's second batch.

## Toolchain

### root

Value: `{msvc6}`

157 game objects carry C2 9044 (only MSVC600-SP5PP makes it), linker 8447 x53; rea byte-matched zlib 1.1.3 and 2664 functions with /O2 /Gy under this install (SP6 c2 9782 does not match)

### include_dirs

Value: `['{dxsdk6}/include']`

the game includes ddraw.h / dinput.h of the DirectX 6.1 SDK (rea config/build.toml dxsdk_root; dinput.lib tables at 0x5dd3e0 byte-equal its lib)

### lib_dirs

Value: `['{psdk}/Lib', '{dxsdk81}/lib', '{mss}/lib-long']`

the import libraries are the original's, found by name: {psdk}/Lib = the Platform SDK 5.2.3672.1 (Aug 2002, download.microsoft.com, Microsoft-signed cabs) x86 libs kernel32 user32 gdi32 advapi32 ole32 winmm ws2_32: the image's 178 imports of these 7 DLLs carry exactly the libraries' hints (WS2_32: ordinals), and they carry the original's Rich entries exactly (LIB 7.10.2179 x13, user32 alone 7.10.2067 x2; the Feb 2003 PSDK 3790.0 and Nov 2002 3718.1 are all 2179 and miss 43 kernel32/user32 hints by 1..3); {dxsdk81}/lib = the DirectX 8.1 SDK's ddraw.lib (short, LIB 7.00.9210 x2 as the original, hints 7 / 11). They replace VC98's import libraries (19.8034 x17) and the hint-patched copies; LIB lists them first, so LIBC's /DEFAULTLIB:kernel32.lib opens the same file. tools/bootstrap.ps1 fetches and checks them (README.md, Toolchain; formerly tools/toolchain/sdk_libs.py); {mss}/lib = mss32.lib built again from the game's own Mss32.dll (Miles 6.1c, 351 exports; tools/bootstrap.ps1, formerly tools/toolchain/mss_lib.py: a stub DLL with the same export table linked by VC6 LINK /IMPLIB, so the hints are the DLL's = the image's 31): the 20 AIL_ imports of the functions /OPT:REF removed (the import address table's order, notes/vc6-data.md s28) are not in the image, so a library made from the image's import directory cannot resolve them; {mss}/lib-long is that library after VC6 `LIB /CONVERT` (long-format members, @comp.id 4.8447): the original's format, Rich 4.8447 x53 and 1.0 x191 exactly with it (s29), the IAT stays 212/212 (LINK sorts .idata$5 by member name in either format); not import_defs: VC6 LIB /DEF writes short members only (1.0, no 4.8447), and for a decorated export it cannot make the symbol _AIL_x@4 importing _AIL_x@4 (an entry _AIL_x@4 gives the symbol __AIL_x@4, AIL_x@4 imports AIL_x@4: dcp libs def's draft resolves none of the 31, s30); the stub DLL's LINK /IMPLIB (name type NAME) and LIB /CONVERT are VC6's way to the original's library

### the libraries' paths on the link line

Value: the archives as copies in build-cmake/lib/ (`${L}/kernel32.lib` ...), `/LIBPATH:..\.toolchain\...`

the same libraries in the same order, only spelt shorter: CMake's Ninja generator writes a link statement whose
build line and variables exceed 8191 - 1000 characters with a response file (@CMakeFiles\<target>.rsp;
cmNinjaNormalTargetGenerator / cmGlobalNinjaGenerator::WriteBuild, CMake 4.4.3; the link rule's own length does not
count, it is written after the statement), and dcp reads the link line only. Each archive stands twice in the
statement (input and LINK_LIBRARIES), so with absolute paths its length grows with the checkout's path: the TL's was
7100 with C:/Tools and 8212 with .toolchain under C:/Users/.../gildegold. Paths under the build dir are written
relative, so the archives are copied there (configure_file COPYONLY: the same bytes) and /LIBPATH is relative to the
build dir (LINK runs there): GildeGold.exe 6509, GildeGold_TL.exe 6406 characters wherever the repository lies. The
three images stay equal (dcp build).
