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

## Remaining drafts (895) by cause

| cause | items | differing bytes | units |
|---|---|---|---|
| function-specific | 324 | 188662 | 62 |
| library: literal / data reference by raw address (dcp) | 193 | 1809 | 68 |
| library alias name (dcp) | 99 | 512 | 44 |
| library: unplaced library callee | 77 | 843 | 21 |
| function-specific (with struct field offsets) | 60 | 44683 | 19 |
| D3OBJECT flag bits (-2 bit shift, open) | 39 | 16753 | 20 |
| small: unplaced callee / global or taken address | 38 | 197 | 25 |
| small: constant / other | 33 | 197 | 21 |
| small: struct field offset | 15 | 87 | 8 |
| link layout (ICF survivor), deferred | 9 | 40 | 9 |
| d3_Mat* -> D3DX API (open) | 8 | 6036 | 6 |

- library alias name (dcp): our call or reference names one alias of a library function (strupr, stricmp,
  itoa, _chkstk, mkdir, getcwd ..) and tl.txt the other (_strupr, _strcmpi, _itoa, _alloca_probe, _mkdir,
  _getcwd); dcp resolves only the relocation's own name, so it compares the raw address. Equal code: a dcp feature,
  not a source cause.
- library: literal / data reference by raw address (dcp): library members' references to `__real@..` literals and
  library data that no item covers (the COMDAT's first definition is a d3dx8 / CRT member). Equal bytes in most;
  a dcp feature.
- library: unplaced library callee: library-internal calls to static helpers that have no item (cd3dxcodec,
  dxtn, jmemmgr, x3d_*, jdphuff; a_sincos / a_cos is again an alias). dcp feature or library item placement.
- D3OBJECT flag bits: the TL's four flag bytes tl:0x214..0x217 (state, objectFlags, stateFlags, flags) are one
  run of bits two places lower than the exe's from objectFlags on (every exe bit index i >= 8 is i - 2 in
  the TL: objectFlags 1 / 2 -> state 0x40 / 0x80, objectFlags 4 / 8 / 0x20 -> objectFlags 1 / 2 / 8, stateFlags 2
  -> objectFlags 0x80, stateFlags 0xc / 0x40 / 0x80 -> 3 / 0x10 / 0x20, flags 4 -> flags 1; d3_MarkDirtyCB
  tl:0x431c60 is the matched example), so the TL's state has six bits. The sources use byte masks
  (`obj->objectFlags & 4`, about 190 sites in d3_*, ch, cm*, he*, f3*, sv, gv, lc) and the bitfield views
  D3OBJFLAGBITS / D3OBJSTATEBITS; a TL fix needs the TL's bitfield struct over the four bytes and every use site
  written through it (or through masks per target). Open: not done in this sweep (39 drafts, 20 units; many also
  have function-specific differences).
- d3_Mat* -> D3DX API: the TL's callers use D3DXMatrixMultiply / Transpose / Inverse (placed in addrs/tl.txt at
  the dispatchers' init stubs + 0xd) where the exe calls d3_MatMul43 / d3_MatTranspose / d3_MatInverse, which the
  TL does not have. Needs D3DX prototypes under DCP_TARGET_tl (and a declaration-count check). Open.
- small: drafts of at most 16 differing bytes. "unplaced callee / global or taken address": a target dcp compares
  by raw address because no item covers ours (ICF members, unplaced static functions, taken addresses of
  callbacks such as d3t_InflateObjectTree, d3s_FreeShadows+0x270, the par_* emitter callbacks). "constant / other":
  one constant or an instruction choice (cm_CreateDummyFlag's bits are the D3OBJECT shift above).
- link layout (ICF survivor), deferred: notes/tl-layout-deferred.md.

Struct field clusters still visible in the function-specific drafts (TL offset = ours + delta):

| struct / unit | ours -> TL | units |
|---|---|---|
| ts_texture record | 0x50 -> 0x48, 0x68..0x72 -> 0x54..0x5e | ts_texture, d3_wr_io |
| d3_par emitter | 0xd0 -> 0xd8, 0xcd -> 0xd5, 0xdc -> 0x2c, 0xe0 -> 0x30, list step 0x2c -> 0x34 | d3_par, d3_tools, ecmd |
| d3_sky | 0x28 -> 0x20, 0xac0 -> 0x24, 0x25 / 0x26 -> 0x29 / 0x2a, 0xaa4 -> 8 | d3_sky, sv, d3_interface |
| d3_anim | 0x40 -> 0x27c, 0x48 -> 0x280, 0x208 -> 0x2a0 | d3_anim |
| D3SCENE array step | 0x3e0 -> 0x3dc (d3t_FindFreeScene, d3_Animate, d3t_SceneIndex's reciprocal) | d3_tools, d3_anim |
| d2 local records | 6 -> 2, 0x2e -> 8, 0x2c -> 6 | d2 |
| pokerwin | 0x60 -> 0x3c | pokerwin |
| d3_engine / d3_wr_io | 0x1a0 -> 0x19c, 0x19c -> 0x198 | d3_engine, d3_wr_io |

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

### d3 (132)

- function-specific: 56
- D3OBJECT flag bits (-2 bit shift, open): 20
- function-specific (with struct field offsets): 16
- library alias name (dcp): 10
- small: struct field offset: 9
- small: constant / other: 8
- small: unplaced callee / global or taken address: 8
- d3_Mat* -> D3DX API (open): 5

| unit | drafts | causes |
|---|---|---|
| d3_tools | 24 | function-specific 7, D3OBJECT flag bits (-2 bit shift, open) 6, small: struct field offset 4, library alias name (dcp) 3, small: constant / other 2, small: unplaced callee / global or taken address 2 |
| d3_engine | 23 | function-specific 11, D3OBJECT flag bits (-2 bit shift, open) 6, small: unplaced callee / global or taken address 3, small: constant / other 1, library alias name (dcp) 1, small: struct field offset 1 |
| d3_interface | 16 | function-specific 8, D3OBJECT flag bits (-2 bit shift, open) 2, function-specific (with struct field offsets) 2, small: constant / other 1, small: unplaced callee / global or taken address 1, library alias name (dcp) 1, d3_Mat* -> D3DX API (open) 1 |
| d3_fl | 15 | function-specific 9, function-specific (with struct field offsets) 2, small: struct field offset 2, small: constant / other 1, small: unplaced callee / global or taken address 1 |
| d3_sky | 7 | function-specific (with struct field offsets) 6, small: struct field offset 1 |
| d3_anim | 6 | function-specific 3, function-specific (with struct field offsets) 2, library alias name (dcp) 1 |
| d3_io_t | 6 | function-specific 4, library alias name (dcp) 1, function-specific (with struct field offsets) 1 |
| d3_sm | 5 | function-specific 3, small: unplaced callee / global or taken address 1, d3_Mat* -> D3DX API (open) 1 |
| d3_par | 4 | function-specific (with struct field offsets) 2, small: constant / other 1, small: struct field offset 1 |
| d3_quad | 4 | D3OBJECT flag bits (-2 bit shift, open) 2, small: constant / other 2 |
| d3_wr_io | 3 | D3OBJECT flag bits (-2 bit shift, open) 1, function-specific (with struct field offsets) 1, function-specific 1 |
| d3_int_io | 3 | D3OBJECT flag bits (-2 bit shift, open) 2, function-specific 1 |
| d3_pose | 3 | d3_Mat* -> D3DX API (open) 2, function-specific 1 |
| d3s | 3 | function-specific 2, D3OBJECT flag bits (-2 bit shift, open) 1 |
| rdroad | 3 | library alias name (dcp) 2, function-specific 1 |
| d3_snd | 2 | function-specific 1, d3_Mat* -> D3DX API (open) 1 |
| d3_event | 1 | library alias name (dcp) 1 |
| d3_io_fl | 1 | function-specific 1 |
| d3_light | 1 | function-specific 1 |
| d3_vtx | 1 | function-specific 1 |
| rd | 1 | function-specific 1 |

### data-section items, library data included (29)

- library: literal / data reference by raw address (dcp): 24
- small: unplaced callee / global or taken address: 4
- function-specific: 1

| unit | drafts | causes |
|---|---|---|
| cd3dxcodec | 13 | library: literal / data reference by raw address (dcp) 13 |
| sv_t | 2 | small: unplaced callee / global or taken address 2 |
| createmesh | 2 | library: literal / data reference by raw address (dcp) 2 |
| dxguid | 2 | library: literal / data reference by raw address (dcp) 2 |
| output | 2 | library: literal / data reference by raw address (dcp) 2 |
| d3_light | 2 | small: unplaced callee / global or taken address 2 |
| dilib2 | 1 | library: literal / data reference by raw address (dcp) 1 |
| dilib1 | 1 | library: literal / data reference by raw address (dcp) 1 |
| zutil | 1 | function-specific 1 |
| _file | 1 | library: literal / data reference by raw address (dcp) 1 |
| nlsdata1 | 1 | library: literal / data reference by raw address (dcp) 1 |
| <common> | 1 | library: literal / data reference by raw address (dcp) 1 |

### game logic (139)

- function-specific: 67
- library alias name (dcp): 27
- D3OBJECT flag bits (-2 bit shift, open): 13
- small: unplaced callee / global or taken address: 13
- small: constant / other: 12
- link layout (ICF survivor), deferred: 5
- small: struct field offset: 1
- function-specific (with struct field offsets): 1

| unit | drafts | causes |
|---|---|---|
| ch | 19 | function-specific 12, library alias name (dcp) 3, D3OBJECT flag bits (-2 bit shift, open) 3, link layout (ICF survivor), deferred 1 |
| cmfight | 14 | function-specific 5, small: constant / other 3, D3OBJECT flag bits (-2 bit shift, open) 3, library alias name (dcp) 2, small: unplaced callee / global or taken address 1 |
| f3init | 14 | function-specific 6, library alias name (dcp) 3, small: constant / other 2, small: unplaced callee / global or taken address 2, D3OBJECT flag bits (-2 bit shift, open) 1 |
| cmscene | 13 | function-specific 8, library alias name (dcp) 2, small: constant / other 1, function-specific (with struct field offsets) 1, small: unplaced callee / global or taken address 1 |
| he_person | 11 | function-specific 9, D3OBJECT flag bits (-2 bit shift, open) 1, small: constant / other 1 |
| f3gmt | 10 | library alias name (dcp) 4, function-specific 3, D3OBJECT flag bits (-2 bit shift, open) 1, small: unplaced callee / global or taken address 1, link layout (ICF survivor), deferred 1 |
| he_c | 8 | function-specific 7, library alias name (dcp) 1 |
| he | 7 | function-specific 4, library alias name (dcp) 2, D3OBJECT flag bits (-2 bit shift, open) 1 |
| cm | 6 | function-specific 3, library alias name (dcp) 2, D3OBJECT flag bits (-2 bit shift, open) 1 |
| ai | 4 | small: constant / other 3, function-specific 1 |
| f3gm | 3 | library alias name (dcp) 3 |
| he_b | 3 | function-specific 1, D3OBJECT flag bits (-2 bit shift, open) 1, small: unplaced callee / global or taken address 1 |
| chwalk | 2 | small: unplaced callee / global or taken address 2 |
| ecmd | 2 | small: struct field offset 1, function-specific 1 |
| sblib | 2 | small: constant / other 1, library alias name (dcp) 1 |
| amt_ai | 2 | library alias name (dcp) 2 |
| rt | 2 | small: constant / other 1, function-specific 1 |
| he_grave | 2 | function-specific 2 |
| inflate | 2 | small: unplaced callee / global or taken address 2 |
| inftrees | 2 | small: unplaced callee / global or taken address 1, function-specific 1 |
| trees | 1 | link layout (ICF survivor), deferred 1 |
| am_grave | 1 | link layout (ICF survivor), deferred 1 |
| amr_b | 1 | function-specific 1 |
| aip | 1 | link layout (ICF survivor), deferred 1 |
| amt | 1 | library alias name (dcp) 1 |
| gv | 1 | D3OBJECT flag bits (-2 bit shift, open) 1 |
| gs | 1 | library alias name (dcp) 1 |
| crc32 | 1 | function-specific 1 |
| infblock | 1 | function-specific 1 |
| infcodes | 1 | small: unplaced callee / global or taken address 1 |
| inffast | 1 | small: unplaced callee / global or taken address 1 |

### lc UI (100)

- function-specific: 70
- library alias name (dcp): 10
- small: unplaced callee / global or taken address: 7
- small: constant / other: 5
- function-specific (with struct field offsets): 5
- D3OBJECT flag bits (-2 bit shift, open): 1
- d3_Mat* -> D3DX API (open): 1
- link layout (ICF survivor), deferred: 1

| unit | drafts | causes |
|---|---|---|
| lc | 43 | function-specific 23, library alias name (dcp) 8, function-specific (with struct field offsets) 5, small: unplaced callee / global or taken address 4, small: constant / other 2, D3OBJECT flag bits (-2 bit shift, open) 1 |
| lcdom | 31 | function-specific 27, small: unplaced callee / global or taken address 2, library alias name (dcp) 1, d3_Mat* -> D3DX API (open) 1 |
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

### main / menus / windows (70)

- function-specific: 39
- library alias name (dcp): 16
- function-specific (with struct field offsets): 5
- small: constant / other: 4
- small: unplaced callee / global or taken address: 3
- link layout (ICF survivor), deferred: 2
- D3OBJECT flag bits (-2 bit shift, open): 1

| unit | drafts | causes |
|---|---|---|
| main | 25 | function-specific 16, function-specific (with struct field offsets) 3, library alias name (dcp) 2, small: constant / other 1, small: unplaced callee / global or taken address 1, link layout (ICF survivor), deferred 1, D3OBJECT flag bits (-2 bit shift, open) 1 |
| menu | 9 | library alias name (dcp) 7, function-specific 2 |
| options | 8 | function-specific 7, library alias name (dcp) 1 |
| ls | 6 | library alias name (dcp) 4, function-specific 1, small: constant / other 1 |
| mission | 4 | function-specific 2, small: constant / other 2 |
| lobby | 4 | function-specific 2, small: unplaced callee / global or taken address 1, library alias name (dcp) 1 |
| townwin | 4 | function-specific 2, link layout (ICF survivor), deferred 1, small: unplaced callee / global or taken address 1 |
| alchwin | 3 | function-specific 3 |
| tutchap | 2 | function-specific 2 |
| trialwin | 2 | function-specific 1, function-specific (with struct field offsets) 1 |
| cmdump | 1 | library alias name (dcp) 1 |
| crimewin | 1 | function-specific 1 |
| pokerwin | 1 | function-specific (with struct field offsets) 1 |

### sv UI (59)

- function-specific: 38
- function-specific (with struct field offsets): 7
- D3OBJECT flag bits (-2 bit shift, open): 4
- library alias name (dcp): 4
- small: constant / other: 2
- d3_Mat* -> D3DX API (open): 2
- small: unplaced callee / global or taken address: 1
- small: struct field offset: 1

| unit | drafts | causes |
|---|---|---|
| sv | 42 | function-specific 26, function-specific (with struct field offsets) 4, D3OBJECT flag bits (-2 bit shift, open) 3, library alias name (dcp) 3, small: constant / other 2, d3_Mat* -> D3DX API (open) 2, small: unplaced callee / global or taken address 1, small: struct field offset 1 |
| svtip | 8 | function-specific 7, library alias name (dcp) 1 |
| svgrave | 6 | function-specific 4, function-specific (with struct field offsets) 2 |
| svcannon | 3 | D3OBJECT flag bits (-2 bit shift, open) 1, function-specific 1, function-specific (with struct field offsets) 1 |
