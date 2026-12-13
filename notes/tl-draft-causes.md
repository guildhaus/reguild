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
| f5fd4212 | callees not in addrs/tl.txt, compared by raw address (411 game functions, 15 D3DX dispatchers, 18 library functions) | 6123 / 1009 |
| dff445d6 | D3BGF layout (0x2a4 bytes, three callbacks) | 6132 / 1002 |
| 4777a5d6 | D2OBJ / D2WIN layout; the d2 tables and 35 globals in addrs/tl.txt; the D3BGF gap cut at its field starts | 6372 / 894 |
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

tools/tl/tl_pair.py placed the library items that addrs/tl.txt lacked (run with `--all --max-diff 100000 --fields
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
