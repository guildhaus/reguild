# GildeGold_TL.exe: the game code not placed yet

Written by tools/tl/tl_inventory.py from tools/tl/tl_addrs.py's findings (see both docs). Each row is a function of the TL's game code (0x401000..0x5cb2d0) that no entry of decompanion/addrs/tl.txt covers: its address and size, its unit guessed from the placed neighbours (`a|b` at a unit boundary), and what its bytes show (calls to library code and imports, strings it pushes, COM calls `call [reg+n]`). `≈ name` names the likely counterpart, changed for the TL: the function of our link (the exe's sources) not found in the TL, between the placed neighbours in our link's order or of their units, that shares the most call targets and strings with it (a string counts twice), else one within 10% of its size. No name here is in decompanion/addrs/tl.txt: a function gets its entry when a source defines it.

| area | functions | bytes | counterpart by shared calls/strings | by size only | none (TL-only) |
|---|---:|---:|---:|---:|---:|
| renderer | 537 | 213778 | 239 (156346 bytes) | 264 (46516 bytes) | 34 (10916 bytes) |
| input | 0 | 0 | 0 (0 bytes) | 0 (0 bytes) | 0 (0 bytes) |
| other | 440 | 330869 | 368 (322182 bytes) | 41 (6826 bytes) | 31 (1861 bytes) |
| all | 977 | 544647 | 607 (478528 bytes) | 305 (53342 bytes) | 65 (12777 bytes) |

Units of our link (the exe's) without a trace in the TL, no function placed and none the counterpart of a row by shared calls or strings: d3_d3d (18 functions, 11184 bytes in our link), d3_mir (7 functions, 3760 bytes in our link), d3_scene (3 functions, 1680 bytes in our link), d3_vtx (6 functions, 3856 bytes in our link), dd_color (9 functions, 1360 bytes in our link), shp_asm (3 functions, 985 bytes in our link), surf (12 functions, 6928 bytes in our link), tex_alias (3 functions, 480 bytes in our link). The Rich header counts three game objects fewer than the exe's (Utc12_C x154 / x157): three of these are the candidates for the units the TL does not link.

Not listed: 9 fragments under 8 bytes that nothing calls (22 bytes: the tails of placed functions longer in the TL, padding).

## renderer

| unit | functions | bytes |
|---|---:|---:|
| d3_tools | 34 | 12571 |
| d3_tools|d3_snd | 4 | 721 |
| d3_snd | 2 | 229 |
| d3_snd|d8_vesa | 10 | 6166 |
| d8_vesa|qnt | 17 | 2439 |
| d3_anim | 14 | 10089 |
| d3_anim|d3_engine | 11 | 2844 |
| d3_engine | 41 | 10324 |
| d3_engine|d3_event | 6 | 1958 |
| d3_event|d3_fl | 6 | 1356 |
| d3_fl|d3_interface | 24 | 24828 |
| d3_interface | 18 | 6325 |
| d3_interface|d3_wr_io | 3 | 1804 |
| d3_wr_io|d3_int_io | 8 | 6482 |
| d3_io_t | 15 | 8789 |
| d3_io_a | 1 | 8 |
| d3_io_fl | 1 | 33 |
| d3_io_fl|d3_vec | 13 | 5888 |
| d3_vec|d3_mat | 1 | 34 |
| d3_mat|d3_par | 9 | 2212 |
| d3_par|d3_quad | 7 | 7653 |
| d3_quad | 2 | 1303 |
| d3_quad|d3_pose | 5 | 991 |
| d3_pose|d3s | 11 | 3571 |
| d3s|d3_sky | 25 | 12609 |
| d3_sky | 7 | 515 |
| d3_sky|d3_sm | 5 | 3795 |
| d3_sm | 3 | 1341 |
| d3_sm|ts_texture | 4 | 870 |
| ts_texture | 12 | 3212 |
| ts_texture|adler32 | 9 | 1434 |
| zutil|d2 | 2 | 234 |
| d2 | 128 | 49577 |
| gfx | 11 | 6215 |
| gfx|surface | 2 | 126 |
| surface | 9 | 2325 |
| surface|shp | 15 | 2198 |
| shp|ai | 42 | 10709 |

### d3_tools

| address | size | what the bytes show |
|---|---:|---|
| 0x00411820 | 97 | ≈ d3t_ReleaseObjectTexture (1 shared calls/strings, 112 bytes in our link); calls _strcmpi |
| 0x00411890 | 63 | ≈ d3t_ReleaseObjectTextures (size, 64 bytes in our link) |
| 0x004118d0 | 38 | ≈ d3t_FindFreeScene (size, 48 bytes in our link) |
| 0x00411900 | 39 | ≈ d3t_FindFreeScene (size, 48 bytes in our link) |
| 0x00411930 | 94 | ≈ d3t_UpdateCamera (1 shared calls/strings, 96 bytes in our link) |
| 0x00411a30 | 504 | ≈ d3t_GetFootprint (1 shared calls/strings, 416 bytes in our link) |
| 0x00411c30 | 337 | ≈ d3t_GetBoundingSphere (size, 336 bytes in our link); 1 COM calls |
| 0x004123b0 | 425 | ≈ d3t_GetFootprint (size, 416 bytes in our link) |
| 0x00412560 | 1022 | ≈ d3t_CreateSnow (2 shared calls/strings, 608 bytes in our link); 1 COM calls; strings "!d3t:Vertices" |
| 0x00412960 | 1141 | ≈ d3t_DropObject (4 shared calls/strings, 1488 bytes in our link) |
| 0x00412de0 | 296 | ≈ d3t_GetBounds (size, 272 bytes in our link); 1 COM calls |
| 0x00412f10 | 332 | ≈ d3t_GetBoundingSphere (size, 336 bytes in our link); 1 COM calls |
| 0x00413060 | 299 | ≈ d3t_GetBounds (size, 272 bytes in our link); 1 COM calls |
| 0x00413190 | 71 | ≈ d3t_ReleaseObjectTextures (size, 64 bytes in our link) |
| 0x004131e0 | 57 | ≈ d3t_ReleaseObjectTextures (size, 64 bytes in our link) |
| 0x00413240 | 131 | ≈ d3t_SetTreeColor (size, 144 bytes in our link) |
| 0x004132d0 | 651 | ≈ d3t_MoveCameraPath (3 shared calls/strings, 656 bytes in our link); calls _alloca_probe; 2 COM calls |
| 0x00413700 | 1 | - |
| 0x00414170 | 739 | ≈ d3t_DrawRain (2 shared calls/strings, 864 bytes in our link); calls _ftol x2; 6 COM calls |
| 0x00414460 | 605 | ≈ d3t_CreateSnow (9 shared calls/strings, 608 bytes in our link); calls rand x6; strings "d3t:SnowInfo"; "d3t:SnowFlakeList"; "Schneeflocke" |
| 0x004146c0 | 58 | ≈ d3t_FreeSnowMipmaps (1 shared calls/strings, 144 bytes in our link) |
| 0x00414e20 | 815 | ≈ d3t_DrawSnow (1 shared calls/strings, 800 bytes in our link); 8 COM calls |
| 0x00415150 | 1065 | ≈ d3t_EmitterCB (3 shared calls/strings, 1072 bytes in our link); calls rand x5, _ftol |
| 0x00415580 | 228 | ≈ d3t_CreateEmitter (1 shared calls/strings, 224 bytes in our link) |
| 0x00415670 | 723 | ≈ d3t_BloodCB (2 shared calls/strings, 736 bytes in our link); calls rand x6, _ftol x2 |
| 0x00415950 | 152 | ≈ d3t_CreateBlood (2 shared calls/strings, 160 bytes in our link); strings "Blut" |
| 0x004159f0 | 266 | ≈ d3t_ExplosionCB (1 shared calls/strings, 272 bytes in our link); calls _ftol |
| 0x00415b00 | 509 | ≈ d3t_CreateExplosion (4 shared calls/strings, 512 bytes in our link); calls rand x4; strings "Explosion" |
| 0x00415d00 | 252 | ≈ d3t_SmokeCB (1 shared calls/strings, 256 bytes in our link); calls _ftol x2 |
| 0x00415e00 | 527 | ≈ d3t_CreateSmoke (4 shared calls/strings, 528 bytes in our link); calls rand x7; strings "Rauch" |
| 0x00416010 | 904 | ≈ d3t_EarthCB (2 shared calls/strings, 912 bytes in our link); calls rand x12, _ftol |
| 0x00416440 | 61 | ≈ d3t_ReleaseObjectTextures (size, 64 bytes in our link); 2 COM calls |
| 0x00416480 | 64 | ≈ d3t_ReleaseObjectTextures (size, 64 bytes in our link); 1 COM calls |
| 0x004164c0 | 5 | - |

### d3_tools|d3_snd

| address | size | what the bytes show |
|---|---:|---|
| 0x00416660 | 32 | ≈ d3t_FindFreeScene (size, 48 bytes in our link) |
| 0x00416680 | 594 | ≈ d3t_UpdateSunRays (9 shared calls/strings, 640 bytes in our link); calls _CIfmod x4, _ftol; strings "pLicht" |
| 0x004168e0 | 90 | ≈ d3t_RemoveSunRays (1 shared calls/strings, 96 bytes in our link) |
| 0x00416940 | 5 | - |

### d3_snd

| address | size | what the bytes show |
|---|---:|---|
| 0x00416a10 | 150 | ≈ d3snd_Attach (5 shared calls/strings, 160 bytes in our link); calls strncpy |
| 0x00416ab0 | 79 | ≈ d3snd_Detach (2 shared calls/strings, 80 bytes in our link) |

### d3_snd|d8_vesa

| address | size | what the bytes show |
|---|---:|---|
| 0x004176d0 | 2307 | ≈ d3sndw_Update (11 shared calls/strings, 2320 bytes in our link); calls _ftol x6 |
| 0x00417fe0 | 29 | - |
| 0x00418000 | 184 | ≈ dd_Exit (1 shared calls/strings, 384 bytes in our link) |
| 0x004180c0 | 1359 | ≈ dd_SetMode (1 shared calls/strings, 2768 bytes in our link); calls Direct3DCreate8; 13 COM calls; strings "dd:AdapterInfo"; "dd:ModeInfo" |
| 0x00418610 | 127 | ≈ dd_EnumVideoModesCallback@8 (size, 112 bytes in our link) |
| 0x00418690 | 25 | - |
| 0x004186b0 | 1031 | ≈ d3d_GetDeviceInfo (size, 928 bytes in our link); 6 COM calls |
| 0x00418ac0 | 63 | ≈ dd_Restore (size, 48 bytes in our link); calls LoadLibraryA, DialogBoxParamA, FreeLibrary; strings "d8_resource.dll" |
| 0x00418b00 | 1012 | ≈ dd_DlgProc@16 (4 shared calls/strings, 1840 bytes in our link); calls sprintf x2, PostMessageA x2, SetWindowTextA, EnableWindow, BringWindowToTop, EndDialog; strings "%i x %i x %i (%s)"; "%s (%s %i.%i.%i.%i)"; "d8_vesa" |
| 0x00418f00 | 29 | - |

### d8_vesa|qnt

| address | size | what the bytes show |
|---|---:|---|
| 0x00418f90 | 52 | ≈ dd_Restore (size, 48 bytes in our link); calls sprintf; strings "%ux%ux%ux%u" |
| 0x00418fd0 | 272 | ≈ dd_Init (3 shared calls/strings, 480 bytes in our link); strings "d8_vesa"; "d8_Guid"; "d8_Mode" |
| 0x004190e0 | 199 | ≈ dd_StringToGuid (3 shared calls/strings, 208 bytes in our link); calls sscanf; strings "%08x-%04x-%04x-%02x%02x%02x%02x%02x%02x%02x%02x" |
| 0x004191b0 | 63 | ≈ dd_StringToGuid (1 shared calls/strings, 208 bytes in our link); calls sscanf; strings "%ux%ux%ux%u" |
| 0x004191f0 | 96 | ≈ dd_DeviceDialog (size, 80 bytes in our link); 3 COM calls |
| 0x00419250 | 58 | ≈ dd_Init (1 shared calls/strings, 480 bytes in our link); strings "Missing dd_EndLines!" |
| 0x00419290 | 269 | ≈ dd_Init (1 shared calls/strings, 480 bytes in our link); strings "dd_Line called w/o dd_BeginLines!"; "Too many lines in dd_Line(): Increase dd_MAX_LIN" |
| 0x004193a0 | 190 | ≈ dd_Init (1 shared calls/strings, 480 bytes in our link); 6 COM calls; strings "dd_EndLines called w/o dd_BeginLines!"; not called directly |
| 0x00419460 | 46 | ≈ dd_Restore (size, 48 bytes in our link); 2 COM calls |
| 0x00419490 | 36 | ≈ dd_Restore (size, 48 bytes in our link); 1 COM calls |
| 0x004194c0 | 78 | ≈ dd_BppToDDBD (size, 64 bytes in our link) |
| 0x00419510 | 457 | ≈ d3_InitKeyCodes (size, 432 bytes in our link); calls _ftol x3; 1 COM calls; not called directly |
| 0x004196e0 | 84 | ≈ dd_DeviceDialog (size, 80 bytes in our link); calls GetStockObject; 2 COM calls |
| 0x00419740 | 22 | ≈ dd_ReleaseSurface (size, 32 bytes in our link) |
| 0x00419760 | 175 | ≈ dd_CheckModes (size, 176 bytes in our link) |
| 0x00419810 | 317 | - |
| 0x00419950 | 25 | ≈ dd_ReleaseSurface (size, 32 bytes in our link) |

### d3_anim

| address | size | what the bytes show |
|---|---:|---|
| 0x0042acd0 | 250 | ≈ d3anim_MapBones (size, 256 bytes in our link) |
| 0x0042add0 | 1697 | ≈ d3anim_PoseBones (5 shared calls/strings, 1712 bytes in our link); 3 COM calls |
| 0x0042dca0 | 8 | not called directly |
| 0x0042deb0 | 115 | ≈ d3anim_Purge (2 shared calls/strings, 128 bytes in our link) |
| 0x0042df30 | 553 | ≈ d3anim_StartAnim (2 shared calls/strings, 496 bytes in our link); 1 COM calls |
| 0x0042e160 | 2053 | ≈ d3anim_CalculateAnimNormals (14 shared calls/strings, 2032 bytes in our link); calls _ftol x3; strings "d3_anim:CalculateAnimNormals(points)"; "d3_anim:CalculateAnimNormals(normals)"; "d3_anim:CalculateAnimNormals" |
| 0x0042e9d0 | 226 | ≈ d3_ReleaseTexture (size, 208 bytes in our link); calls D3DXCreateMeshFVF; 4 COM calls |
| 0x0042eac0 | 206 | ≈ d3_ReleaseTexture (1 shared calls/strings, 208 bytes in our link) |
| 0x0042eb90 | 95 | ≈ d3anim_PauseAnim (size, 96 bytes in our link) |
| 0x0042ebf0 | 141 | ≈ d3anim_Purge (size, 128 bytes in our link) |
| 0x0042ec80 | 69 | ≈ d3anim_GetMainSlot (size, 80 bytes in our link) |
| 0x0042ecd0 | 342 | - |
| 0x0042ee30 | 4127 | - |
| 0x0042fe50 | 207 | ≈ d3_ReleaseTexture (size, 208 bytes in our link); 2 COM calls |

### d3_anim|d3_engine

| address | size | what the bytes show |
|---|---:|---|
| 0x0042ffc0 | 64 | ≈ d3anim_GetMainSlot (size, 80 bytes in our link); 2 COM calls |
| 0x00430000 | 779 | ≈ d3_RadixSort (size, 768 bytes in our link); 27 COM calls |
| 0x00430310 | 376 | ≈ d3_SelectSurf (1 shared calls/strings, 352 bytes in our link); calls _ftol x4, D3DXMatrixPerspectiveFovLH; 2 COM calls |
| 0x00430490 | 64 | ≈ d3anim_GetMainSlot (size, 80 bytes in our link); 1 COM calls |
| 0x004304d0 | 17 | ≈ d3d_GetVertexBuffer (size, 32 bytes in our link) |
| 0x004304f0 | 286 | ≈ d3_AllocObjectPolys (2 shared calls/strings, 128 bytes in our link); calls sprintf; 1 COM calls; strings "d3d:LoadTexture"; "Memory size estimate for "%s" is too small!" |
| 0x00430610 | 78 | ≈ d3anim_GetMainSlot (size, 80 bytes in our link); 1 COM calls |
| 0x00430660 | 261 | ≈ d3anim_MapBones (size, 256 bytes in our link); 7 COM calls |
| 0x00430770 | 96 | ≈ d3anim_PauseAnim (size, 96 bytes in our link); 5 COM calls |
| 0x004307d0 | 778 | ≈ d3_RadixSort (size, 768 bytes in our link); 20 COM calls |
| 0x00430ae0 | 45 | ≈ d3d_GetVertexBuffer (size, 32 bytes in our link) |

### d3_engine

| address | size | what the bytes show |
|---|---:|---|
| 0x00430bf0 | 16 | ≈ d3_TransformMeshes (size, 32 bytes in our link) |
| 0x00430c00 | 272 | ≈ d3_ForEachObject (1 shared calls/strings, 288 bytes in our link) |
| 0x00430d10 | 244 | ≈ d3_ForEachObject2 (1 shared calls/strings, 256 bytes in our link) |
| 0x00430e10 | 796 | ≈ d3_SetupFrustum (1 shared calls/strings, 1152 bytes in our link) |
| 0x00431350 | 240 | ≈ d3_ForEachObject2 (size, 256 bytes in our link) |
| 0x00431440 | 124 | ≈ d3_ClipObject (size, 128 bytes in our link) |
| 0x004314c0 | 106 | ≈ d3_DrawSorted (size, 112 bytes in our link); 1 COM calls |
| 0x00431530 | 355 | ≈ d3_SelectSurf (1 shared calls/strings, 352 bytes in our link); calls _ftol x2 |
| 0x004316a0 | 391 | ≈ d3_UpdateWorldMatrix (size, 368 bytes in our link) |
| 0x00431830 | 600 | ≈ d3_ProjectMesh (size, 624 bytes in our link); 3 COM calls |
| 0x00431b70 | 234 | ≈ d3_SetFog (1 shared calls/strings, 224 bytes in our link); 2 COM calls |
| 0x00431c60 | 52 | ≈ d3_NextGroup (size, 48 bytes in our link) |
| 0x00431cd0 | 74 | ≈ d3_MarkDirtyCB (size, 64 bytes in our link) |
| 0x00431ee0 | 544 | ≈ d3_SetViewport (1 shared calls/strings, 544 bytes in our link); calls _ftol x4 |
| 0x00432100 | 662 | ≈ d3_ProjectMesh (size, 624 bytes in our link) |
| 0x004323a0 | 505 | ≈ d3_Shutdown (3 shared calls/strings, 672 bytes in our link); 1 COM calls |
| 0x004325a0 | 183 | ≈ d3_UpdateAll (size, 176 bytes in our link) |
| 0x00432660 | 262 | ≈ d3_SpawnObject (6 shared calls/strings, 256 bytes in our link); calls strncpy; strings "d3:SpawnObject"; "d3:SpawnObject(lightinfo)" |
| 0x00432770 | 100 | ≈ d3_DrawSorted (size, 112 bytes in our link) |
| 0x004327e0 | 450 | ≈ d3_DisposeObject (6 shared calls/strings, 640 bytes in our link); calls sprintf; 1 COM calls; strings "d3_DisposeObject(): invalid universe by object %" |
| 0x004329b0 | 136 | ≈ d3_LinkTop (2 shared calls/strings, 144 bytes in our link) |
| 0x00432a40 | 96 | ≈ d3_DrawSorted (size, 112 bytes in our link) |
| 0x00432aa0 | 16 | ≈ d3_TransformMeshes (size, 32 bytes in our link) |
| 0x00432ab0 | 87 | ≈ d3_AppendSibling (size, 96 bytes in our link) |
| 0x00432b10 | 94 | ≈ d3_AppendSibling (size, 96 bytes in our link) |
| 0x00432ba0 | 228 | ≈ d3_FreeSurf (2 shared calls/strings, 240 bytes in our link); 1 COM calls |
| 0x00432c90 | 137 | ≈ d3_FreeMesh (1 shared calls/strings, 144 bytes in our link) |
| 0x00432d20 | 88 | ≈ d3_AppendSibling (size, 96 bytes in our link) |
| 0x00432d80 | 302 | ≈ d3_InitObject (2 shared calls/strings, 336 bytes in our link); 1 COM calls |
| 0x00432eb0 | 244 | ≈ d3_AddObjectDrawData (3 shared calls/strings, 304 bytes in our link); strings "d3:AddObjectDrawData" |
| 0x00432fb0 | 154 | ≈ d3_ApplyGraphicsOptions (size, 144 bytes in our link) |
| 0x00433050 | 688 | ≈ d3_CloneObject (7 shared calls/strings, 688 bytes in our link); strings "d3:CloneObject"; "d3:CloneObject(lightinfo)" |
| 0x00433300 | 329 | ≈ d3_SelectSurf (size, 352 bytes in our link) |
| 0x00433450 | 89 | ≈ d3_AppendSibling (size, 96 bytes in our link) |
| 0x004334e0 | 248 | ≈ d3_ForEachObject2 (size, 256 bytes in our link); 1 COM calls |
| 0x004335e0 | 411 | ≈ d3_GetBounds (size, 416 bytes in our link); 1 COM calls |
| 0x00433780 | 112 | ≈ d3_DeflateScene (3 shared calls/strings, 144 bytes in our link); calls sprintf; strings "du %i %s (%i df: %i) -> %i" |
| 0x004337f0 | 150 | ≈ d3_InflateScene (3 shared calls/strings, 176 bytes in our link); calls sprintf; strings "iu %i %s (%i df: %i) -> %i" |
| 0x00433890 | 292 | ≈ d3_ReloadMeshCB (2 shared calls/strings, 304 bytes in our link); calls _strcmpi |
| 0x004339c0 | 123 | ≈ d3_ClipObject (size, 128 bytes in our link); 1 COM calls |
| 0x00433a40 | 90 | ≈ d3_ToggleRLightCB (1 shared calls/strings, 112 bytes in our link) |

### d3_engine|d3_event

| address | size | what the bytes show |
|---|---:|---|
| 0x00433ad0 | 15 | - |
| 0x00433ae0 | 544 | ≈ d3_Render (1 shared calls/strings, 720 bytes in our link); 5 COM calls |
| 0x00433d00 | 545 | ≈ d3_ClipMesh (size, 560 bytes in our link); 6 COM calls |
| 0x00433f30 | 424 | ≈ d3_Animate (1 shared calls/strings, 432 bytes in our link) |
| 0x004340e0 | 59 | ≈ d3_NextGroup (size, 48 bytes in our link) |
| 0x00434120 | 371 | ≈ d3_UpdateWorldMatrix (size, 368 bytes in our link); 2 COM calls |

### d3_event|d3_fl

| address | size | what the bytes show |
|---|---:|---|
| 0x004346a0 | 151 | ≈ d3fl_FreeCache (size, 144 bytes in our link); 3 COM calls |
| 0x00434740 | 567 | ≈ d3fl_LightCB (size, 512 bytes in our link); calls D3DXCreateMeshFVF x2; 9 COM calls |
| 0x00434980 | 10 | ≈ d3fl_Exit (size, 16 bytes in our link) |
| 0x00434990 | 20 | ≈ d3fl_ReloadMap (size, 32 bytes in our link) |
| 0x004349b0 | 559 | ≈ d3fl_FreeMap (1 shared calls/strings, 432 bytes in our link); 4 COM calls |
| 0x00434be0 | 49 | ≈ d3fl_Invalidate (size, 48 bytes in our link) |

### d3_fl|d3_interface

| address | size | what the bytes show |
|---|---:|---|
| 0x00434e90 | 889 | ≈ d3fl_MakeDivide (1 shared calls/strings, 864 bytes in our link) |
| 0x00435210 | 5419 | ≈ d3fl_PrepareWater (2 shared calls/strings, 3856 bytes in our link); calls rand x16; strings "d3fl:MaterialSubMap"; "d3fl:OverDrawSubMap"; "d3fl:BestOverDrawSubMap" |
| 0x00436740 | 4530 | ≈ d3fl_PrepareWater (23 shared calls/strings, 3856 bytes in our link); calls _strupr, strstr, sprintf; 8 COM calls; strings "WASSER"; "d3_fl:Water(water_mask)"; "d3_fl:Water(height)" |
| 0x00437900 | 128 | ≈ d3fl_FreeCache (size, 144 bytes in our link) |
| 0x00437980 | 367 | ≈ d3fl_LightCB (1 shared calls/strings, 512 bytes in our link); calls _ftol x2 |
| 0x00437af0 | 1814 | ≈ d3fl_DrawWater (1 shared calls/strings, 1840 bytes in our link); calls _ftol; 4 COM calls |
| 0x00438210 | 66 | ≈ d3fl_SetShift (size, 80 bytes in our link) |
| 0x00438260 | 297 | ≈ d3fl_InitMap (9 shared calls/strings, 304 bytes in our link); strings "d3_fl:Divide0"; "d3_fl:Divide1"; "d3_fl:Divide2" |
| 0x00438390 | 418 | ≈ d3fl_LoadTexture (7 shared calls/strings, 400 bytes in our link); calls strncpy, sprintf; strings " not found (FloorTexture)!"; "Floor-Texture "%s" not found!" |
| 0x00438540 | 63 | ≈ d3fl_Invalidate (size, 48 bytes in our link) |
| 0x00438580 | 1695 | ≈ d3fl_LoadMap (19 shared calls/strings, 1840 bytes in our link); calls sprintf x3; 11 COM calls; strings "d3_fl:Floor"; "d3_fl:Height"; "Could not open HeightMap-File %s or HeightMap ha" |
| 0x00438c20 | 1034 | ≈ d3fl_MakeLight (size, 1008 bytes in our link) |
| 0x00439030 | 508 | ≈ d3fl_UpdateWater (1 shared calls/strings, 496 bytes in our link); calls _CIfmod x3 |
| 0x00439230 | 1789 | ≈ d3fl_DrawWater (2 shared calls/strings, 1840 bytes in our link); calls _ftol x2; 8 COM calls |
| 0x00439930 | 223 | ≈ d3fl_InitCache (size, 240 bytes in our link); calls D3DXMatrixTranslation; 2 COM calls |
| 0x00439a10 | 931 | ≈ d3fl_UpdateTiles (1 shared calls/strings, 496 bytes in our link); 9 COM calls |
| 0x00439dc0 | 725 | ≈ d3fl_BlendC (size, 704 bytes in our link); calls D3DXMatrixTranslation; 18 COM calls |
| 0x0043a0a0 | 902 | ≈ map_Pick (1 shared calls/strings, 928 bytes in our link); calls _ftol x2 |
| 0x0043a430 | 1116 | ≈ d3fl_MakeLight (size, 1008 bytes in our link); calls D3DXMatrixTranslation |
| 0x0043a890 | 117 | ≈ d3fl_SetDetail (size, 112 bytes in our link) |
| 0x0043a910 | 1031 | ≈ d3fl_MakeLight (size, 1008 bytes in our link) |
| 0x0043ad20 | 58 | ≈ d3fl_Invalidate (size, 48 bytes in our link) |
| 0x0043ad60 | 278 | ≈ d3_CreateObject (3 shared calls/strings, 288 bytes in our link) |
| 0x0043ae80 | 430 | ≈ d3if_SelectTextureSet (3 shared calls/strings, 608 bytes in our link); calls sprintf; strings "SelectTextureSet: cannot replace %s with %s (new" |

### d3_interface

| address | size | what the bytes show |
|---|---:|---|
| 0x0043b1e0 | 152 | ≈ d3if_Reload (1 shared calls/strings, 176 bytes in our link); 1 COM calls |
| 0x0043b280 | 497 | ≈ d3if_Reset (1 shared calls/strings, 512 bytes in our link) |
| 0x0043b480 | 503 | ≈ d3if_InitScene (4 shared calls/strings, 528 bytes in our link); strings "MegaCam" |
| 0x0043b680 | 62 | - |
| 0x0043b6c0 | 89 | ≈ d3if_PrecacheCB (size, 96 bytes in our link); 1 COM calls |
| 0x0043b720 | 256 | ≈ d3if_ClearScene (size, 272 bytes in our link) |
| 0x0043b820 | 967 | ≈ d3if_SelectScene (3 shared calls/strings, 1408 bytes in our link) |
| 0x0043bbf0 | 269 | ≈ d3if_ClearScene (1 shared calls/strings, 272 bytes in our link) |
| 0x0043bd00 | 74 | - |
| 0x0043bd50 | 176 | ≈ d3if_Reload (size, 176 bytes in our link) |
| 0x0043be00 | 331 | ≈ d3if_CreateCameras (size, 320 bytes in our link) |
| 0x0043bf50 | 238 | ≈ d3if_PickCB (size, 240 bytes in our link) |
| 0x0043c0f0 | 553 | ≈ d3if_ScreenBox (1 shared calls/strings, 560 bytes in our link); calls _ftol x6; 1 COM calls |
| 0x0043c320 | 310 | ≈ d3if_CreateCameras (10 shared calls/strings, 320 bytes in our link); strings "MegaCam"; "Oben"; "Vorne" |
| 0x0043c460 | 33 | ≈ d3if_FreeSprite (size, 32 bytes in our link) |
| 0x0043cd80 | 1379 | ≈ d3if_SelectScene (1 shared calls/strings, 1408 bytes in our link); calls _ftol x2; 1 COM calls; strings "!d3:TransformedPoints"; "!d3int:GetTextureBBoxVertices"; "!d3int:GetTextureBBoxRepeat" |
| 0x0043d470 | 127 | ≈ d3if_Prerender (size, 128 bytes in our link) |
| 0x0043d4f0 | 309 | ≈ d3_WorldToParent (1 shared calls/strings, 304 bytes in our link) |

### d3_interface|d3_wr_io

| address | size | what the bytes show |
|---|---:|---|
| 0x0043dfa0 | 1136 | ≈ d3_WriteObject (9 shared calls/strings, 1200 bytes in our link); calls strrchr, _isctype; 2 COM calls; strings "Unknown Object-Type in wr_object()!" |
| 0x0043e410 | 36 | ≈ d3if_FreeSprite (size, 32 bytes in our link) |
| 0x0043e440 | 632 | ≈ d3_WriteMap (5 shared calls/strings, 624 bytes in our link); 1 COM calls; strings "!d3:LOfs" |

### d3_wr_io|d3_int_io

| address | size | what the bytes show |
|---|---:|---|
| 0x0043e6f0 | 272 | ≈ d3_SaveScene (3 shared calls/strings, 416 bytes in our link); 1 COM calls |
| 0x0043e800 | 137 | ≈ d3_SaveScene (3 shared calls/strings, 416 bytes in our link); 1 COM calls |
| 0x0043e890 | 1296 | ≈ rd_object (8 shared calls/strings, 3440 bytes in our link); calls sprintf; 1 COM calls; strings "Missing LOD for Object "%s": ["%s.bgf"]." |
| 0x0043eda0 | 2016 | ≈ rd_object (14 shared calls/strings, 3440 bytes in our link); 2 COM calls; strings "Unkown Object-Type in rd_object()!"; "STRANGEFUCK" |
| 0x0043f580 | 36 | - |
| 0x0043f5b0 | 1319 | ≈ d3io_ReadFloor (13 shared calls/strings, 1344 bytes in our link); 15 COM calls; strings "d3_int_io:FloorWaterRegions"; "Incompatible Floor-Versions... Sorry!" |
| 0x0043fae0 | 1312 | ≈ d3_LoadScene (14 shared calls/strings, 1424 bytes in our link); calls _strcmpi; strings "Scene too old... Sorry!" |
| 0x00440000 | 94 | ≈ d3_LoadScene (2 shared calls/strings, 1424 bytes in our link); calls strncpy |

### d3_io_t

| address | size | what the bytes show |
|---|---:|---|
| 0x00440240 | 60 | ≈ d3io_FindStock (size, 64 bytes in our link); calls _strnicmp |
| 0x00440280 | 528 | ≈ d3io_AttachStock (7 shared calls/strings, 960 bytes in our link); strings "d3_io:CurTexSet"; "Error attaching Stock-Object ""; "": Not all Textures used/found!" |
| 0x00440670 | 387 | ≈ d3_AttachMesh (1 shared calls/strings, 400 bytes in our link) |
| 0x00440800 | 361 | ≈ d3io_LoadObjectFile (1 shared calls/strings, 320 bytes in our link); 2 COM calls |
| 0x00440970 | 656 | - |
| 0x00440c00 | 329 | ≈ d3io_LoadObjectFile (size, 320 bytes in our link) |
| 0x00440d50 | 639 | ≈ d3iot_DeleteStockObject (2 shared calls/strings, 256 bytes in our link); 1 COM calls; strings "d3io:StockObjectTextures"; "d3io:StockObjectMaterials"; "d3io:StockObjectUVs" |
| 0x00440fd0 | 1136 | ≈ d3iot_DeleteStockObject (2 shared calls/strings, 256 bytes in our link); strings "d3io:GenerateVertexExpandedMesh(PointRef)"; "d3io:StockObjectIndices"; "d3io:StockObjectUV" |
| 0x00441440 | 91 | - |
| 0x004414a0 | 827 | ≈ d3iot_DeleteStockObject (2 shared calls/strings, 256 bytes in our link); calls D3DXCreateMeshFVF, D3DXWeldVertices; 9 COM calls; strings "d3io:StockObjectVertices"; "d3io:Indices"; "d3io:Adjacency" |
| 0x00441920 | 3131 | ≈ d3iot_LoadBGF (30 shared calls/strings, 3056 bytes in our link); calls strncpy x2, _strupr, strstr; 9 COM calls; strings ".BGF"; "d3_io:LoadAGI(obj)"; "d3_io:LoadAGF(poi)" |
| 0x00442560 | 32 | ≈ d3iot_Finish (size, 48 bytes in our link) |
| 0x00442580 | 287 | ≈ d3io_LoadObjectFile (5 shared calls/strings, 320 bytes in our link); strings ".bgf" |
| 0x004427b0 | 297 | ≈ d3io_LoadObjectRef (1 shared calls/strings, 304 bytes in our link); 1 COM calls |
| 0x004428e0 | 28 | ≈ d3iot_GetRadius (size, 32 bytes in our link) |

### d3_io_a

| address | size | what the bytes show |
|---|---:|---|
| 0x00442d10 | 8 | - |

### d3_io_fl

| address | size | what the bytes show |
|---|---:|---|
| 0x004453d0 | 33 | ≈ d3_AddFLChunk (1 shared calls/strings, 3120 bytes in our link); not called directly |

### d3_io_fl|d3_vec

| address | size | what the bytes show |
|---|---:|---|
| 0x004457c0 | 203 | ≈ d3_FLChunkSize (size, 208 bytes in our link) |
| 0x00445890 | 3117 | ≈ d3_AddFLChunk (29 shared calls/strings, 3120 bytes in our link); 14 COM calls; strings "d3_io_fl:AddFLChunk(obj)"; "d3_io_fs:AddFLChunk(poi)"; "d3_io_fs:RemoveDoubleMaterials" |
| 0x004464c0 | 274 | ≈ d3_LightFlicker (1 shared calls/strings, 928 bytes in our link); calls rand x2 |
| 0x004465e0 | 56 | ≈ d3_LightUpdate (size, 48 bytes in our link) |
| 0x00446620 | 38 | ≈ d3_LightUpdate (size, 48 bytes in our link) |
| 0x00446650 | 153 | ≈ d3_ShadeInit (1 shared calls/strings, 112 bytes in our link); calls _CIacos; strings "d3l:ActiveLights"; "d3l:LightList" |
| 0x004466f0 | 73 | ≈ d3_LightRemoveRecords (1 shared calls/strings, 176 bytes in our link) |
| 0x00446740 | 326 | 1 COM calls |
| 0x00446890 | 139 | ≈ d3_LightResetVertexColors (size, 144 bytes in our link) |
| 0x00446920 | 321 | - |
| 0x00446a70 | 652 | 2 COM calls |
| 0x00446d00 | 47 | ≈ d3_LightUpdate (size, 48 bytes in our link) |
| 0x00446d30 | 489 | 1 COM calls |

### d3_vec|d3_mat

| address | size | what the bytes show |
|---|---:|---|
| 0x004472d0 | 34 | ≈ d3_MatTranspose (size, 48 bytes in our link); not called directly |

### d3_mat|d3_par

| address | size | what the bytes show |
|---|---:|---|
| 0x004476a0 | 385 | ≈ d3_MatMul43 (size, 352 bytes in our link); 2 COM calls |
| 0x00447830 | 760 | ≈ d3_MirCreatePlanes (size, 736 bytes in our link); calls D3DXMatrixTranslation; 3 COM calls |
| 0x00447b30 | 127 | ≈ par_Init (size, 128 bytes in our link); 1 COM calls |
| 0x00447bb0 | 60 | ≈ d3_MatTranspose (size, 48 bytes in our link); 1 COM calls |
| 0x00447bf0 | 27 | 1 COM calls |
| 0x00447c10 | 55 | ≈ d3_MatTranspose (size, 48 bytes in our link); 1 COM calls |
| 0x00447c50 | 119 | ≈ par_Init (size, 128 bytes in our link) |
| 0x00447cd0 | 188 | ≈ par_Delete (1 shared calls/strings, 208 bytes in our link); 1 COM calls |
| 0x00447d90 | 491 | ≈ par_Create (5 shared calls/strings, 496 bytes in our link); strings "d3_par:ParticleSystem"; "d3_par:Particles"; "d3_par:TexIndices" |

### d3_par|d3_quad

| address | size | what the bytes show |
|---|---:|---|
| 0x00447ff0 | 1139 | 7 COM calls |
| 0x00448470 | 153 | 5 COM calls |
| 0x00448510 | 2060 | ≈ par_EmitterCB0 (4 shared calls/strings, 2064 bytes in our link); calls rand x15, _ftol x7, _CIfmod x5 |
| 0x00448d20 | 160 | ≈ par_EmitterCB2 (1 shared calls/strings, 1744 bytes in our link); calls _ftol |
| 0x00448dc0 | 2148 | ≈ par_EmitterCB0 (4 shared calls/strings, 2064 bytes in our link); calls rand x18, _ftol x6, _CIfmod x5 |
| 0x00449630 | 1745 | ≈ par_EmitterCB2 (3 shared calls/strings, 1744 bytes in our link); calls rand x15, _ftol x7, _CIfmod x5 |
| 0x00449d10 | 248 | ≈ par_CreateEmitter (2 shared calls/strings, 256 bytes in our link) |

### d3_quad

| address | size | what the bytes show |
|---|---:|---|
| 0x00449f90 | 363 | ≈ d3q_GetBounds (size, 368 bytes in our link) |
| 0x0044a100 | 940 | ≈ d3q_Build (2 shared calls/strings, 944 bytes in our link) |

### d3_quad|d3_pose

| address | size | what the bytes show |
|---|---:|---|
| 0x0044a9f0 | 247 | ≈ d3_DirToWorld (size, 256 bytes in our link) |
| 0x0044aaf0 | 63 | ≈ d3_WorldAngles (1 shared calls/strings, 64 bytes in our link) |
| 0x0044ab30 | 197 | ≈ d3_DirToRef (size, 208 bytes in our link) |
| 0x0044ac00 | 254 | ≈ d3_DirToWorld (size, 256 bytes in our link) |
| 0x0044ad00 | 230 | ≈ d3_DirToRef (size, 208 bytes in our link) |

### d3_pose|d3s

| address | size | what the bytes show |
|---|---:|---|
| 0x0044aec0 | 187 | ≈ d3_MatToWorld (size, 192 bytes in our link) |
| 0x0044af80 | 336 | ≈ d3_AnimBlendWeights (size, 352 bytes in our link); 1 COM calls |
| 0x0044b0d0 | 892 | ≈ d3_EnvMapCoords (size, 816 bytes in our link) |
| 0x0044b450 | 157 | ≈ d3s_FreeShadows (size, 144 bytes in our link); calls _alldiv |
| 0x0044b4f0 | 290 | ≈ d3_FrameNormals (size, 304 bytes in our link) |
| 0x0044b620 | 248 | ≈ d3_DirToWorld (size, 256 bytes in our link) |
| 0x0044b720 | 32 | ≈ d3s_MarkSpan (size, 32 bytes in our link) |
| 0x0044b740 | 246 | ≈ d3_DirToWorld (size, 256 bytes in our link) |
| 0x0044b840 | 448 | ≈ d3s_ShadowPoly (1 shared calls/strings, 736 bytes in our link); calls _ftol x4 |
| 0x0044ba00 | 441 | - |
| 0x0044bbc0 | 294 | ≈ d3_FrameNormals (size, 304 bytes in our link); calls _alldiv x2 |

### d3s|d3_sky

| address | size | what the bytes show |
|---|---:|---|
| 0x0044bf10 | 960 | ≈ d3_InitShadows (1 shared calls/strings, 352 bytes in our link); 13 COM calls |
| 0x0044c2d0 | 112 | ≈ d3_ExitShadows (size, 112 bytes in our link); 2 COM calls |
| 0x0044c340 | 133 | ≈ d3s_FreeShadows (size, 144 bytes in our link) |
| 0x0044c3d0 | 72 | ≈ d3s_UpdateObject (size, 64 bytes in our link); 1 COM calls |
| 0x0044c420 | 27 | ≈ d3s_MarkSpan (size, 32 bytes in our link) |
| 0x0044c440 | 109 | ≈ d3_ExitShadows (size, 112 bytes in our link) |
| 0x0044c4b0 | 95 | ≈ d3_ExitShadows (1 shared calls/strings, 112 bytes in our link); 1 COM calls |
| 0x0044c510 | 154 | ≈ d3s_FreeShadows (size, 144 bytes in our link) |
| 0x0044c5b0 | 90 | ≈ d3s_ResetShadows (size, 96 bytes in our link) |
| 0x0044c610 | 148 | ≈ d3s_FreeShadows (size, 144 bytes in our link); 3 COM calls |
| 0x0044c6b0 | 581 | ≈ d3s_UpdateObjectAt (1 shared calls/strings, 560 bytes in our link); 2 COM calls |
| 0x0044c900 | 323 | ≈ d3s_LeftEdgeColor (size, 320 bytes in our link); 1 COM calls |
| 0x0044ca50 | 914 | ≈ d3s_Update (4 shared calls/strings, 928 bytes in our link); strings "Schatten" |
| 0x0044cdf0 | 1504 | ≈ d3sky_Build (1 shared calls/strings, 1232 bytes in our link); calls _ftol x7; 12 COM calls |
| 0x0044d3d0 | 809 | ≈ d3s_DrawSpans (size, 816 bytes in our link); 6 COM calls |
| 0x0044d700 | 906 | ≈ d3s_ShadowTriangle (1 shared calls/strings, 912 bytes in our link); calls _ftol; 6 COM calls |
| 0x0044da90 | 2324 | ≈ d3s_Project (1 shared calls/strings, 2064 bytes in our link); calls _ftol x9, D3DXMatrixTranslation, D3DXMatrixRotationX, D3DXMatrixOrthoOffCenterLH; 9 COM calls |
| 0x0044e3b0 | 303 | ≈ d3s_LeftEdgeColor (size, 320 bytes in our link); calls D3DXMatrixTranslation; 6 COM calls |
| 0x0044e4e0 | 215 | ≈ d3s_RightEdge (size, 208 bytes in our link); 4 COM calls |
| 0x0044e5c0 | 580 | ≈ d3s_UpdateObjectAt (size, 560 bytes in our link); 3 COM calls |
| 0x0044e810 | 1246 | ≈ d3sky_Build (5 shared calls/strings, 1232 bytes in our link); calls _CIfmod, _ftol; 3 COM calls |
| 0x0044ecf0 | 467 | ≈ d3sky_Draw (2 shared calls/strings, 400 bytes in our link); calls _ftol, _CIfmod; 7 COM calls |
| 0x0044eed0 | 212 | ≈ d3sky_Init (2 shared calls/strings, 368 bytes in our link) |
| 0x0044efb0 | 118 | ≈ d3_ExitShadows (1 shared calls/strings, 112 bytes in our link) |
| 0x0044f030 | 207 | ≈ d3sky_CreateLayer (3 shared calls/strings, 224 bytes in our link); strings "d3_sky:CreateLayer" |

### d3_sky

| address | size | what the bytes show |
|---|---:|---|
| 0x0044f140 | 79 | ≈ d3sky_FadeLayer (size, 80 bytes in our link) |
| 0x0044f190 | 51 | ≈ d3sky_SetLayerTex (size, 64 bytes in our link) |
| 0x0044f1d0 | 125 | ≈ d3sky_DeleteLayer (size, 128 bytes in our link); 4 COM calls |
| 0x0044f250 | 66 | ≈ d3sky_FadeLayer (size, 80 bytes in our link); 2 COM calls |
| 0x0044f2a0 | 91 | ≈ d3sky_Create (3 shared calls/strings, 112 bytes in our link); strings "d3_sky:Create" |
| 0x0044f300 | 50 | ≈ d3sky_Destroy (1 shared calls/strings, 64 bytes in our link); 1 COM calls |
| 0x0044f340 | 53 | ≈ d3sky_SetLayerTex (size, 64 bytes in our link) |

### d3_sky|d3_sm

| address | size | what the bytes show |
|---|---:|---|
| 0x0044f3a0 | 177 | ≈ d3sm_GetGround (3 shared calls/strings, 192 bytes in our link); calls _strupr, strstr; strings "_ill*" |
| 0x0044f460 | 1388 | ≈ d3sm_Sample (1 shared calls/strings, 1408 bytes in our link); calls _ftol x2 |
| 0x0044f9d0 | 190 | ≈ d3sm_GetGround (size, 192 bytes in our link); 1 COM calls |
| 0x0044fa90 | 1392 | ≈ d3sm_ShadowCB (2 shared calls/strings, 848 bytes in our link); calls _ftol x2; strings "d3sm:Points" |
| 0x00450000 | 648 | ≈ d3sky_DeleteLayer (1 shared calls/strings, 128 bytes in our link); 1 COM calls |

### d3_sm

| address | size | what the bytes show |
|---|---:|---|
| 0x00450350 | 1136 | ≈ d3sm_Build (1 shared calls/strings, 2192 bytes in our link) |
| 0x004507c0 | 139 | ≈ d3sm_Create (7 shared calls/strings, 176 bytes in our link); strings "d3_sm:Create"; "d3_sm:CreateHeight"; "d3_sm:CreateEntries" |
| 0x00450850 | 66 | ≈ d3sm_Destroy (1 shared calls/strings, 96 bytes in our link) |

### d3_sm|ts_texture

| address | size | what the bytes show |
|---|---:|---|
| 0x00450b90 | 112 | ≈ d3sm_Destroy (size, 96 bytes in our link) |
| 0x00450c00 | 599 | ≈ d3sm_ShadowCB (1 shared calls/strings, 848 bytes in our link); calls _ftol x6 |
| 0x00450e60 | 63 | ≈ ts_InitCache (size, 64 bytes in our link) |
| 0x00450ea0 | 96 | ≈ d3sm_Destroy (size, 96 bytes in our link); calls _strcmpi |

### ts_texture

| address | size | what the bytes show |
|---|---:|---|
| 0x00450f90 | 114 | ≈ tex_Init (3 shared calls/strings, 176 bytes in our link); strings "d3_ts:InitTextures(tex)" |
| 0x00451030 | 62 | ≈ ts_InitCache (size, 64 bytes in our link); 2 COM calls |
| 0x00451070 | 337 | ≈ tex_Release (size, 320 bytes in our link) |
| 0x004511d0 | 98 | ≈ tex_Free (1 shared calls/strings, 112 bytes in our link) |
| 0x00451240 | 128 | ≈ ts_FreeCache (size, 128 bytes in our link) |
| 0x004512c0 | 101 | ≈ ts_CreateSurface (size, 112 bytes in our link) |
| 0x00451330 | 272 | ≈ ts_LoadAnim (2 shared calls/strings, 576 bytes in our link); calls _strupr, _isctype, atoi |
| 0x00451440 | 288 | ≈ ts_LoadAnim (9 shared calls/strings, 576 bytes in our link); calls sprintf x2, strrchr, strstr; strings "%s/%s%i.bmp"; "%s%i" |
| 0x00451560 | 1276 | ≈ tex_Load (8 shared calls/strings, 1248 bytes in our link); calls strncpy x2, strstr x2, _strupr; strings "_NM"; "_NS" |
| 0x00451a60 | 82 | ≈ tex_GetParams (size, 96 bytes in our link) |
| 0x00451ac0 | 194 | ≈ ts_CacheStore (size, 192 bytes in our link) |
| 0x00451b90 | 260 | ≈ tex_Animate (1 shared calls/strings, 288 bytes in our link) |

### ts_texture|adler32

| address | size | what the bytes show |
|---|---:|---|
| 0x00451dd0 | 112 | ≈ ts_FreeCache (size, 128 bytes in our link) |
| 0x00451e40 | 264 | ≈ ts_LoadAnim (1 shared calls/strings, 576 bytes in our link) |
| 0x00451f50 | 156 | ≈ tex_GetFrame (size, 144 bytes in our link) |
| 0x00451ff0 | 65 | ≈ ts_InitCache (size, 64 bytes in our link); 1 COM calls |
| 0x00452040 | 63 | ≈ ts_InitCache (size, 64 bytes in our link) |
| 0x00452080 | 257 | ≈ tex_CreateHi (1 shared calls/strings, 272 bytes in our link); calls strncpy |
| 0x00452190 | 320 | ≈ tex_Release (size, 320 bytes in our link) |
| 0x004522d0 | 137 | ≈ ts_FreeCache (size, 128 bytes in our link); 1 COM calls |
| 0x00452360 | 60 | ≈ ts_InitCache (size, 64 bytes in our link) |

### zutil|d2

| address | size | what the bytes show |
|---|---:|---|
| 0x00459480 | 200 | ≈ d2_FreeOldest (1 shared calls/strings, 192 bytes in our link); 1 COM calls |
| 0x00459550 | 34 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |

### d2

| address | size | what the bytes show |
|---|---:|---|
| 0x004595f0 | 470 | ≈ d2_LoadPic (10 shared calls/strings, 400 bytes in our link); calls sprintf, fopen, fseek, fread, _strcmpi, fclose; strings "d2:d2_LoadObj"; "d2_Show: Memory could not be allocated for objec" |
| 0x004597d0 | 180 | ≈ d2_LoadPic (7 shared calls/strings, 400 bytes in our link); calls fopen, fseek, fread, fclose; strings "d2:d2_LoadObj" |
| 0x00459890 | 500 | ≈ d2_Exit (3 shared calls/strings, 480 bytes in our link); calls fclose; 2 COM calls |
| 0x00459a90 | 68 | ≈ d2_WinCreateSlider (size, 80 bytes in our link) |
| 0x00459ae0 | 293 | ≈ d2_AddToWin (3 shared calls/strings, 320 bytes in our link); strings "Too many objects on window!" |
| 0x00459c10 | 245 | ≈ d2_AddDirty (size, 256 bytes in our link) |
| 0x00459de0 | 206 | ≈ d2_FreeOldest (size, 192 bytes in our link) |
| 0x00459eb0 | 176 | ≈ d2_SetObjPic (3 shared calls/strings, 192 bytes in our link) |
| 0x00459f60 | 368 | ≈ d2_DrawFrame (3 shared calls/strings, 432 bytes in our link); calls _itoa |
| 0x0045a0d0 | 1876 | ≈ d2_DrawInput (14 shared calls/strings, 2016 bytes in our link); calls sprintf x6, _ftol x2; strings "%li g"; "%.1f kg"; "%.1f t" |
| 0x0045a830 | 550 | ≈ d2_OpenInputIcon (11 shared calls/strings, 576 bytes in our link); calls sprintf x2; strings "d2_OpenInputIcon(): Too many inputs on screen..."; "_FONT"; "%%0%ii" |
| 0x0045aa60 | 249 | ≈ d2_WinOpenInputIcon (3 shared calls/strings, 256 bytes in our link); strings "Too many objects on window!" |
| 0x0045ab60 | 280 | ≈ d2_AddDirty (size, 256 bytes in our link) |
| 0x0045ac80 | 575 | ≈ d2_OpenInputIcon (10 shared calls/strings, 576 bytes in our link); calls sprintf x2; strings "d2_OpenInputIcon(): Too many inputs on screen..."; "_FONT"; "%%0%ii" |
| 0x0045aec0 | 342 | ≈ d2_WinOpenInput (3 shared calls/strings, 352 bytes in our link); strings "Too many objects on window!" |
| 0x0045b020 | 491 | ≈ d2_CreateSlider (2 shared calls/strings, 272 bytes in our link) |
| 0x0045b210 | 144 | ≈ d2_WinOpenSlider (3 shared calls/strings, 160 bytes in our link); strings "Too many objects on window!" |
| 0x0045b2a0 | 1632 | ≈ d2_DrawWindow (2 shared calls/strings, 1872 bytes in our link); calls _ftol x7 |
| 0x0045b900 | 1536 | ≈ d2_DrawWindow (2 shared calls/strings, 1872 bytes in our link); calls _ftol x10 |
| 0x0045bf00 | 1531 | ≈ d2_DrawSlider (6 shared calls/strings, 4720 bytes in our link); calls _ftol x8, sprintf x3, _itoa; strings "%i%%" |
| 0x0045c500 | 44 | ≈ d2_SetLabel (1 shared calls/strings, 48 bytes in our link); calls strncpy |
| 0x0045c530 | 128 | ≈ d2_RestoreShapes (size, 128 bytes in our link) |
| 0x0045c5b0 | 145 | ≈ d2_ListCopyItem (1 shared calls/strings, 160 bytes in our link); calls strchr x2 |
| 0x0045c650 | 32 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x0045c670 | 144 | ≈ d2_OpenRaw (1 shared calls/strings, 256 bytes in our link) |
| 0x0045c700 | 16 | ≈ d2_CreatePicObj (size, 32 bytes in our link) |
| 0x0045c710 | 90 | ≈ d2_SetObjPic (2 shared calls/strings, 192 bytes in our link) |
| 0x0045c770 | 76 | ≈ d2_WinCreateSlider (size, 80 bytes in our link) |
| 0x0045c7c0 | 590 | ≈ d2_DrawButton (1 shared calls/strings, 624 bytes in our link) |
| 0x0045ca10 | 126 | ≈ d2_RestoreShapes (size, 128 bytes in our link) |
| 0x0045ca90 | 40 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x0045cac0 | 378 | ≈ d2_CreateWinCaption (1 shared calls/strings, 432 bytes in our link) |
| 0x0045cc40 | 81 | ≈ d2_WinCreateSlider (size, 80 bytes in our link) |
| 0x0045cca0 | 140 | ≈ d2_RestoreShapes (size, 128 bytes in our link) |
| 0x0045cd30 | 192 | ≈ d2_CreateRadioGroup (3 shared calls/strings, 208 bytes in our link); strings "d2_CreateRadioGroup: Too many objecthandles..." |
| 0x0045cdf0 | 146 | ≈ d2_WinOpenSlider (size, 160 bytes in our link) |
| 0x0045d2e0 | 272 | ≈ d2_CreateSlider (2 shared calls/strings, 272 bytes in our link); not called directly |
| 0x0045d3f0 | 320 | ≈ d2_AddToWin (size, 320 bytes in our link) |
| 0x0045d530 | 17 | ≈ d2_CreatePicObj (size, 32 bytes in our link) |
| 0x0045d550 | 5 | - |
| 0x0045d560 | 489 | ≈ d2_Exit (size, 480 bytes in our link) |
| 0x0045d750 | 52 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x0045d790 | 40 | ≈ d2_SetObjPic (1 shared calls/strings, 192 bytes in our link) |
| 0x0045d7c0 | 64 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x0045d800 | 243 | ≈ d2_AddDirty (size, 256 bytes in our link) |
| 0x0045d900 | 32 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x0045d920 | 592 | ≈ d2_DrawButton (1 shared calls/strings, 624 bytes in our link); 2 COM calls |
| 0x0045db70 | 2219 | ≈ d2_DrawObjects (9 shared calls/strings, 3456 bytes in our link); calls _ftol x2, sprintf; 1 COM calls; strings "%i%%"; "_FONT" |
| 0x0045e420 | 15 | - |
| 0x0045e430 | 167 | ≈ d2_WinOpenSlider (size, 160 bytes in our link) |
| 0x0045e4e0 | 487 | ≈ d2_HitTestViews (2 shared calls/strings, 512 bytes in our link); calls _ftol x2 |
| 0x0045e6d0 | 384 | ≈ d2_LoadPic (size, 400 bytes in our link) |
| 0x0045e850 | 221 | ≈ d2_GetPicEx (size, 208 bytes in our link); 1 COM calls |
| 0x0045e930 | 96 | ≈ d2_ReleaseFade (1 shared calls/strings, 64 bytes in our link) |
| 0x0045e990 | 476 | ≈ d2_RemoveObj (1 shared calls/strings, 640 bytes in our link) |
| 0x0045eb70 | 44 | ≈ d2_FindFreeObj (size, 48 bytes in our link); 1 COM calls |
| 0x0045eba0 | 195 | ≈ d2_SetObjPic (1 shared calls/strings, 192 bytes in our link) |
| 0x0045ec70 | 480 | ≈ d2_Exit (size, 480 bytes in our link) |
| 0x0045ee50 | 1002 | ≈ d2_DrawObjects (2 shared calls/strings, 3456 bytes in our link) |
| 0x0045f240 | 312 | ≈ d2_DrawText (4 shared calls/strings, 384 bytes in our link); 1 COM calls; strings "_FONT" |
| 0x0045f3a0 | 1518 | ≈ d2_DrawTextBox (5 shared calls/strings, 1696 bytes in our link); calls strchr x2; 1 COM calls; strings "_FONT" |
| 0x0045f990 | 452 | ≈ d2_Exit (size, 480 bytes in our link) |
| 0x0045fb60 | 184 | ≈ d2_FreeOldest (size, 192 bytes in our link) |
| 0x0045fc20 | 992 | ≈ d2_DrawWindowText (4 shared calls/strings, 6176 bytes in our link); calls _isctype; 1 COM calls; strings "_FONT" |
| 0x00460000 | 2240 | ≈ d2_DrawWindowText (8 shared calls/strings, 6176 bytes in our link); calls strchr x2, sprintf x2, strncpy x2; 3 COM calls; strings "Missing ']'"; "_BUTTON_RED" |
| 0x004608c0 | 832 | ≈ d2_DrawWindowText (4 shared calls/strings, 6176 bytes in our link); calls sprintf, strchr; 1 COM calls; strings "Unknown textparameter: %%%c" |
| 0x00460c00 | 1840 | ≈ d2_DrawWindowText (3 shared calls/strings, 6176 bytes in our link); calls strchr x2; 3 COM calls |
| 0x00461330 | 164 | ≈ d2_WinOpenSlider (size, 160 bytes in our link) |
| 0x004613e0 | 646 | ≈ d2_DrawFrame (2 shared calls/strings, 432 bytes in our link) |
| 0x00461670 | 1876 | ≈ d2_DrawWindow (4 shared calls/strings, 1872 bytes in our link); calls _ftol, _itoa |
| 0x00461dd0 | 140 | ≈ d2_SetBackgroundTexture (4 shared calls/strings, 144 bytes in our link); calls sprintf; strings "d2_SetBackgroundTexture(): Could not open %s.BMP" |
| 0x00461e60 | 262 | ≈ d2_AddDirty (size, 256 bytes in our link) |
| 0x00461f70 | 950 | ≈ d2_CreateWindow (6 shared calls/strings, 976 bytes in our link); strings "d2:win_obj"; "d2_t:w->txt" |
| 0x00462330 | 149 | ≈ d2_WinOpenSlider (size, 160 bytes in our link) |
| 0x004623d0 | 701 | ≈ d2_ResizeWindow (2 shared calls/strings, 608 bytes in our link) |
| 0x00462690 | 377 | ≈ d2_LoadPic (size, 400 bytes in our link) |
| 0x00462810 | 50 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x00462850 | 201 | ≈ d2_FreeOldest (size, 192 bytes in our link) |
| 0x00462920 | 247 | ≈ d2_RemoveObj (2 shared calls/strings, 640 bytes in our link) |
| 0x00462a20 | 117 | ≈ d2_RestoreShapes (size, 128 bytes in our link) |
| 0x00462aa0 | 263 | ≈ d2_AddDirty (size, 256 bytes in our link) |
| 0x00462bb0 | 225 | ≈ d2_AddToDrawOrder (3 shared calls/strings, 240 bytes in our link); strings "Toby, wir haben ein Problem..." |
| 0x00462ca0 | 152 | ≈ d2_WinOpenSlider (3 shared calls/strings, 160 bytes in our link); strings "Too many objects on window!" |
| 0x00462d40 | 338 | ≈ d2_WinOpenInput (3 shared calls/strings, 352 bytes in our link); strings "Too many objects on window!" |
| 0x00462ea0 | 98 | ≈ d2_WinOpenRaw (size, 96 bytes in our link) |
| 0x00462f10 | 265 | ≈ d2_SetCaption (1 shared calls/strings, 272 bytes in our link); calls strncpy x2 |
| 0x00463020 | 518 | ≈ d2_CreateWinText (7 shared calls/strings, 528 bytes in our link); strings "Too many objects on window!"; "d2:ShowTxt" |
| 0x00463230 | 279 | ≈ d2_CreateScreenText (4 shared calls/strings, 288 bytes in our link); strings "d2:ShowTxt" |
| 0x00463350 | 411 | ≈ d2_CreateWinCaption (4 shared calls/strings, 432 bytes in our link); strings "Too many objects on window!" |
| 0x004634f0 | 233 | ≈ d2_AddDirty (size, 256 bytes in our link) |
| 0x004635e0 | 1828 | ≈ d2_Open (49 shared calls/strings, 1424 bytes in our link); calls strchr x4, sprintf x3, fclose x3, fopen x2, fread x2, fseek x2; 3 COM calls; strings "d2:zorder"; "d2:obj"; "d2:fileobj" |
| 0x00463d10 | 72 | ≈ d2_WinCreateSlider (size, 80 bytes in our link) |
| 0x00463d60 | 2307 | ≈ d2_OpenForm (12 shared calls/strings, 2368 bytes in our link); calls sprintf; 5 COM calls; strings "Konnte die Form
 %s
nicht laden..."; "_FONT" |
| 0x00464670 | 341 | ≈ d2_AddToWin (size, 320 bytes in our link) |
| 0x004647d0 | 106 | ≈ d2_WinOpenRaw (size, 96 bytes in our link) |
| 0x00464840 | 98 | ≈ d2_WinOpenRaw (size, 96 bytes in our link) |
| 0x004648b0 | 216 | ≈ d2_GetPicEx (size, 208 bytes in our link) |
| 0x00464990 | 1360 | ≈ d2_Open (2 shared calls/strings, 1424 bytes in our link); strings "Invalid form surface flags nicht da.... blah" |
| 0x00464ee0 | 69 | ≈ d2_WinCreateSlider (size, 80 bytes in our link) |
| 0x00464f30 | 182 | ≈ d2_FreeOldest (size, 192 bytes in our link) |
| 0x00464ff0 | 103 | ≈ d2_WinOpenRaw (size, 96 bytes in our link) |
| 0x00465060 | 155 | ≈ d2_WinOpenSlider (size, 160 bytes in our link) |
| 0x00465100 | 117 | ≈ d2_RestoreShapes (size, 128 bytes in our link) |
| 0x00465180 | 246 | ≈ d2_PlaceWindowScaled (1 shared calls/strings, 288 bytes in our link); calls _ftol x2 |
| 0x00465280 | 35 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x004652b0 | 120 | ≈ d2_RestoreShapes (size, 128 bytes in our link) |
| 0x00465330 | 169 | ≈ d2_WinOpenSlider (size, 160 bytes in our link) |
| 0x004653e0 | 105 | ≈ d2_WinOpenRaw (size, 96 bytes in our link) |
| 0x00465450 | 163 | ≈ d2_GetObjPicSize (1 shared calls/strings, 176 bytes in our link) |
| 0x00465500 | 111 | ≈ d2_WinOpenRaw (size, 96 bytes in our link) |
| 0x00465570 | 97 | ≈ d2_WinOpenRaw (size, 96 bytes in our link) |
| 0x004656a0 | 389 | ≈ d2_SetObjValue (2 shared calls/strings, 400 bytes in our link); calls _itoa; 1 COM calls |
| 0x00465830 | 54 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x00465870 | 184 | ≈ d2_FreeOldest (size, 192 bytes in our link) |
| 0x00465930 | 47 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x00465960 | 130 | ≈ d2_SetForm (3 shared calls/strings, 128 bytes in our link); strings "d2_SetForm(): invalid win number" |
| 0x004659f0 | 69 | ≈ d2_WinCreateSlider (size, 80 bytes in our link) |
| 0x00465a40 | 115 | ≈ d2_SetFont (1 shared calls/strings, 128 bytes in our link) |
| 0x00465ac0 | 89 | ≈ d2_WinCreateSlider (size, 80 bytes in our link) |
| 0x00465b20 | 705 | ≈ d2_Plot (3 shared calls/strings, 720 bytes in our link); 2 COM calls; strings "d2_Plot:Window is not a paintbox!" |
| 0x00466010 | 75 | ≈ d2_ClearPaintbox (5 shared calls/strings, 80 bytes in our link); strings "d2_ClearPaintbox:Invalidate window!"; "d2_ClearPaintbox:Window has no paintbox!" |
| 0x00466060 | 97 | ≈ d2_FillPaintbox (5 shared calls/strings, 112 bytes in our link); strings "d2_ClearPaintbox:Invalidate window!"; "d2_ClearPaintbox:Window has no paintbox!" |
| 0x004660d0 | 137 | ≈ d2_StartFade (3 shared calls/strings, 144 bytes in our link); strings "d2:fadeinfo" |
| 0x00466160 | 62 | ≈ d2_ReleaseFade (1 shared calls/strings, 64 bytes in our link) |
| 0x004661a0 | 289 | ≈ d2_InputSetString (size, 304 bytes in our link) |
| 0x00466330 | 52 | ≈ d2_FindFreeObj (size, 48 bytes in our link) |
| 0x00466370 | 33 | ≈ d2_FindFreeObj (size, 48 bytes in our link); 1 COM calls |
| 0x004663a0 | 26 | ≈ d2_CreatePicObj (size, 32 bytes in our link) |

### gfx

| address | size | what the bytes show |
|---|---:|---|
| 0x00466500 | 525 | ≈ d2_DrawPointer (3 shared calls/strings, 592 bytes in our link); calls sprintf |
| 0x00466710 | 119 | ≈ d2_DrawMousePointer (4 shared calls/strings, 128 bytes in our link); 1 COM calls; strings "_MOUSE_CURSOR" |
| 0x00466810 | 733 | ≈ d2_UpdateHoverScroll (1 shared calls/strings, 800 bytes in our link) |
| 0x00466af0 | 222 | - |
| 0x00466ce0 | 84 | ≈ d2_EndInputEdit (size, 96 bytes in our link) |
| 0x00466d40 | 694 | ≈ d2_SliderInput (1 shared calls/strings, 816 bytes in our link); calls _ftol x2; 1 COM calls |
| 0x00467000 | 1152 | ≈ d2_InputKey (3 shared calls/strings, 1248 bytes in our link); calls atoi, _itoa; 1 COM calls |
| 0x00467480 | 301 | ≈ d2_DragInput (2 shared calls/strings, 304 bytes in our link) |
| 0x004675b0 | 1076 | ≈ d2_UpdateInput (4 shared calls/strings, 1104 bytes in our link) |
| 0x004679f0 | 392 | ≈ d2_FocusInput (1 shared calls/strings, 416 bytes in our link) |
| 0x00467b80 | 917 | ≈ d2_MouseUpdate (5 shared calls/strings, 944 bytes in our link); strings "MausclickLinks_s_01"; "MausclickRechts_s_01" |

### gfx|surface

| address | size | what the bytes show |
|---|---:|---|
| 0x00467f40 | 76 | ≈ d2_RemoveHitRect (size, 64 bytes in our link) |
| 0x00467f90 | 50 | ≈ d2_RemoveHitRect (size, 64 bytes in our link) |

### surface

| address | size | what the bytes show |
|---|---:|---|
| 0x00468080 | 521 | ≈ d2_ReadBmpPixels (4 shared calls/strings, 336 bytes in our link); calls fseek x3, fread x2, fclose x2, fopen; strings "tmp" |
| 0x00468290 | 154 | ≈ d2_LoadBmpSurface (1 shared calls/strings, 128 bytes in our link); 1 COM calls |
| 0x00468330 | 78 | ≈ d2_FreeSurface (1 shared calls/strings, 96 bytes in our link); 2 COM calls |
| 0x00468380 | 143 | ≈ d2_LoadBmpSurface (size, 128 bytes in our link); 2 COM calls |
| 0x00468410 | 85 | ≈ d2_FreeSurface (size, 96 bytes in our link); 2 COM calls |
| 0x00468470 | 31 | ≈ d2_SetColour (size, 32 bytes in our link); 1 COM calls |
| 0x00468490 | 53 | ≈ d2_UnlockSurface (size, 64 bytes in our link) |
| 0x004684d0 | 690 | 15 COM calls |
| 0x00468790 | 570 | - |

### surface|shp

| address | size | what the bytes show |
|---|---:|---|
| 0x00468a10 | 369 | ≈ d2_ReadBmpPixels (size, 336 bytes in our link); 1 COM calls |
| 0x00468b90 | 141 | ≈ d2_LoadBmpSurface (size, 128 bytes in our link) |
| 0x00468c20 | 186 | ≈ d2_LockSurface (size, 192 bytes in our link) |
| 0x00468ce0 | 304 | ≈ d2_ClearRect (size, 288 bytes in our link) |
| 0x00468e10 | 45 | ≈ d2_SetColour (size, 32 bytes in our link) |
| 0x00468e40 | 43 | ≈ d2_SetColour (size, 32 bytes in our link) |
| 0x00468e70 | 565 | ≈ d2_MakeSurface (4 shared calls/strings, 768 bytes in our link); 3 COM calls; strings "gfx:gfx_CreateSurface:s" |
| 0x004690b0 | 302 | ≈ d2_ClearRect (size, 288 bytes in our link) |
| 0x004691e0 | 34 | ≈ d2_SetColour (size, 32 bytes in our link) |
| 0x00469210 | 43 | ≈ d2_SetColour (size, 32 bytes in our link) |
| 0x00469240 | 31 | ≈ d2_SetColour (size, 32 bytes in our link); 1 COM calls; not called directly |
| 0x00469260 | 16 | ≈ d2_SetColour (size, 32 bytes in our link) |
| 0x00469270 | 16 | ≈ d2_SetColour (size, 32 bytes in our link) |
| 0x00469280 | 39 | ≈ d2_SetColour (size, 32 bytes in our link) |
| 0x004692b0 | 64 | ≈ d2_UnlockSurface (size, 64 bytes in our link) |

### shp|ai

| address | size | what the bytes show |
|---|---:|---|
| 0x00469320 | 22 | ≈ d2_GetFrame (size, 32 bytes in our link) |
| 0x00469340 | 360 | ≈ d2_ShpBlit16HalfDark (size, 352 bytes in our link) |
| 0x004694b0 | 123 | ≈ d2_DrawShape (size, 128 bytes in our link) |
| 0x00469530 | 36 | ≈ d2_FreeLightTable (size, 48 bytes in our link) |
| 0x00469560 | 410 | ≈ d2_ShpBlit16HalfDark (1 shared calls/strings, 352 bytes in our link); calls _ftol x3 |
| 0x00469700 | 636 | ≈ d2_ShpConvert8To16 (1 shared calls/strings, 544 bytes in our link); calls _ftol x3, _alloca_probe |
| 0x00469980 | 563 | ≈ d2_GrabShape16NoRuns (size, 528 bytes in our link); 1 COM calls |
| 0x00469bc0 | 73 | ≈ d2_MakeLightTable (1 shared calls/strings, 240 bytes in our link); strings "shape"; "shape_surf"; "shape_u_coords" |
| 0x00469c10 | 59 | ≈ d2_FreeLightTable (size, 48 bytes in our link) |
| 0x00469c50 | 134 | ≈ d2_FreeLightTable (1 shared calls/strings, 48 bytes in our link); 1 COM calls |
| 0x00469ce0 | 2268 | ≈ d2_GrabShape24Runs (2 shared calls/strings, 1312 bytes in our link); calls _ftol x2, sprintf; 5 COM calls; strings "plyshpbank"; "plyshpshapes"; "d:\develop\d2_test\textures\surf%02i.bmp" |
| 0x0046a5c0 | 69 | ≈ d2_FreeLightTable (1 shared calls/strings, 48 bytes in our link); 1 COM calls |
| 0x0046a610 | 28 | ≈ d2_GetFrame (size, 32 bytes in our link) |
| 0x0046a630 | 613 | ≈ d2_ShpBlit16HalfDark (1 shared calls/strings, 352 bytes in our link); calls _ftol x2; 1 COM calls |
| 0x0046a8a0 | 227 | ≈ d2_MakeLightTable (size, 240 bytes in our link) |
| 0x0046a990 | 65 | ≈ d2_ShpConvertTo16 (size, 64 bytes in our link) |
| 0x0046a9e0 | 44 | ≈ d2_FreeLightTable (size, 48 bytes in our link) |
| 0x0046aa10 | 944 | ≈ d2_ShpBlit16HalfDark (1 shared calls/strings, 352 bytes in our link); calls _ftol x5 |
| 0x0046adc0 | 423 | ≈ d2_ShpBlit16HalfDark (1 shared calls/strings, 352 bytes in our link); calls _ftol x2 |
| 0x0046af70 | 612 | ≈ d2_ShpBlit16HalfDark (1 shared calls/strings, 352 bytes in our link); calls _ftol x2 |
| 0x0046b1e0 | 607 | ≈ d2_ShpBlit16HalfDark (1 shared calls/strings, 352 bytes in our link); calls _ftol x2 |
| 0x0046b440 | 43 | ≈ d2_FreeLightTable (size, 48 bytes in our link); 1 COM calls |
| 0x0046b470 | 17 | ≈ d2_GetFrame (size, 32 bytes in our link); 1 COM calls; not called directly |
| 0x0046b490 | 11 | - |
| 0x0046b4a0 | 5 | - |
| 0x0046b4b0 | 64 | ≈ d2_FreeLightTable (size, 48 bytes in our link); 2 COM calls |
| 0x0046b4f0 | 58 | ≈ d2_FreeLightTable (size, 48 bytes in our link); 2 COM calls |
| 0x0046b530 | 582 | ≈ d2_GrabShape16NoRuns (size, 528 bytes in our link); 14 COM calls |
| 0x0046b780 | 522 | ≈ d2_ShpBlit16HalfDark (1 shared calls/strings, 352 bytes in our link); calls _ftol; 10 COM calls |
| 0x0046b990 | 402 | ≈ d2_ShpBlit16HalfDark (1 shared calls/strings, 352 bytes in our link); calls _ftol; 10 COM calls |
| 0x0046bb30 | 50 | ≈ d2_FreeLightTable (size, 48 bytes in our link) |
| 0x0046bb70 | 65 | ≈ d2_ShpConvertTo16 (size, 64 bytes in our link) |
| 0x0046bbc0 | 65 | ≈ d2_ShpConvertTo16 (size, 64 bytes in our link) |
| 0x0046bc10 | 59 | ≈ d2_FreeLightTable (size, 48 bytes in our link) |
| 0x0046bc50 | 76 | ≈ d2_ShpConvertTo16 (size, 64 bytes in our link) |
| 0x0046bca0 | 65 | ≈ d2_ShpConvertTo16 (size, 64 bytes in our link) |
| 0x0046bcf0 | 68 | ≈ d2_ShpConvertTo16 (size, 64 bytes in our link) |
| 0x0046bd40 | 125 | ≈ d2_DrawShape (size, 128 bytes in our link) |
| 0x0046bdc0 | 15 | - |
| 0x0046bdd0 | 78 | ≈ d2_ShpConvertTo16 (size, 64 bytes in our link) |
| 0x0046be20 | 18 | ≈ d2_GetFrame (size, 32 bytes in our link) |
| 0x0046be40 | 5 | - |

## input

| unit | functions | bytes |
|---|---:|---:|

## other

| unit | functions | bytes |
|---|---:|---:|
| bio_rw | 1 | 23 |
| ch | 12 | 3216 |
| chwalk | 3 | 4580 |
| evtc | 1 | 106 |
| chc | 9 | 1364 |
| ecmd | 23 | 2258 |
| mem|mov | 1 | 69 |
| sfx | 10 | 563 |
| ai | 3 | 6037 |
| amr | 2 | 268 |
| mission | 4 | 1903 |
| rmsg | 1 | 1 |
| rt | 4 | 3019 |
| rt|rt_cargo | 2 | 1434 |
| cmfight | 14 | 15946 |
| cmscene | 12 | 9597 |
| f3gm | 2 | 1148 |
| f3init | 16 | 3315 |
| ls | 5 | 553 |
| sv | 55 | 40852 |
| main | 25 | 19508 |
| main|he | 4 | 2385 |
| he | 3 | 679 |
| he_person | 10 | 3195 |
| he_c | 2 | 1271 |
| he_b | 5 | 4453 |
| he_grave | 1 | 35 |
| tutchap | 3 | 7281 |
| tutchap|alchwin | 2 | 2133 |
| alchwin | 1 | 24 |
| svcannon | 3 | 4890 |
| cabinet | 3 | 3434 |
| cabinet|svgrave | 3 | 2412 |
| svtip | 5 | 4170 |
| svtip|lobby | 2 | 2716 |
| lobby | 2 | 713 |
| lobby|lc | 3 | 3044 |
| lc | 45 | 47204 |
| lc|townwin | 10 | 6056 |
| townwin | 6 | 3766 |
| lcmap | 6 | 5805 |
| lcdom | 47 | 53168 |
| lcdom|lcamt | 2 | 1657 |
| lcamt | 37 | 30735 |
| lcamt|trialwin | 2 | 1483 |
| trialwin | 3 | 2263 |
| trialwin|usegood | 2 | 1439 |
| usegood | 1 | 6 |
| menu | 9 | 5731 |
| options | 7 | 3622 |
| pokerwin|shot | 4 | 6703 |
| shot | 2 | 2636 |

### bio_rw

| address | size | what the bytes show |
|---|---:|---|
| 0x00401320 | 23 | ≈ bio_wr_i (1 shared calls/strings, 32 bytes in our link) |

### ch

| address | size | what the bytes show |
|---|---:|---|
| 0x004022c0 | 146 | ≈ ch_SetVisible (5 shared calls/strings, 192 bytes in our link); strings "ch_SetVisible(): invalid character" |
| 0x00402360 | 72 | ≈ ch_SetPos (3 shared calls/strings, 128 bytes in our link) |
| 0x00402430 | 88 | ≈ ch_Count (size, 96 bytes in our link) |
| 0x00402490 | 136 | ≈ ch_CountAt (1 shared calls/strings, 144 bytes in our link) |
| 0x00402910 | 784 | ≈ ch_UpdateLowPoly (16 shared calls/strings, 1232 bytes in our link); calls strstr x2, sprintf x2; strings "gehen"; "karren_ziehen"; "lowpolycharacter/%s/%s_%s_LOW.baf" |
| 0x00402c20 | 372 | ≈ ch_UpdateLowPoly (5 shared calls/strings, 1232 bytes in our link); calls sprintf; strings "ch_Updatelowpoly(): Could not attach ani: %s" |
| 0x00402da0 | 3 | - |
| 0x00402db0 | 777 | ≈ ch_CreateMesh (23 shared calls/strings, 800 bytes in our link); calls strstr x6, strrchr x2, sprintf; strings "ch_CreateMesh(): Could not load 3D-Character: %s"; "RATTE"; "HUND" |
| 0x004030f0 | 284 | ≈ ch_MoveToScene (4 shared calls/strings, 288 bytes in our link); calls sprintf; strings "ch_MoveCharacter2Universe(): character deflated," |
| 0x00403210 | 258 | ≈ ch_AttachTransport (5 shared calls/strings, 272 bytes in our link); strings "ch:ch_AttachTransport" |
| 0x00405bb0 | 148 | ≈ ch_TakeObject (2 shared calls/strings, 160 bytes in our link) |
| 0x00405c50 | 148 | ≈ ch_TakeObject (2 shared calls/strings, 160 bytes in our link) |

### chwalk

| address | size | what the bytes show |
|---|---:|---|
| 0x00409500 | 1022 | ≈ ch_ActWalk (19 shared calls/strings, 1024 bytes in our link); calls sprintf; strings "bewegung/gehen"; "%s_%s" |
| 0x00409900 | 3370 | ≈ ch_ActWalkCells (31 shared calls/strings, 3376 bytes in our link); calls sprintf x4, _CIfmod x2; 1 COM calls; strings "morph_%i"; "ch_t:waypoints"; "bewegung/karren_ziehen" |
| 0x0040a630 | 188 | ≈ ch_WalkToObject (3 shared calls/strings, 192 bytes in our link); 1 COM calls |

### evtc

| address | size | what the bytes show |
|---|---:|---|
| 0x0040b3b0 | 106 | ≈ evtc_RunScript2 (2 shared calls/strings, 112 bytes in our link) |

### chc

| address | size | what the bytes show |
|---|---:|---|
| 0x0040b8f0 | 16 | - |
| 0x0040b900 | 169 | ≈ chc_WalkToDummy (4 shared calls/strings, 192 bytes in our link); strings "WalkToDummy(): invalid character or dummy" |
| 0x0040b9b0 | 80 | - |
| 0x0040ba00 | 105 | ≈ chc_WalkToDummyRotate (5 shared calls/strings, 192 bytes in our link); strings "WalkToDummyRotate(): invalid character or dummy" |
| 0x0040ba70 | 181 | ≈ chc_WalkToDummyRotateVerified (7 shared calls/strings, 192 bytes in our link); strings "WalkToDummyRotateVerified(): dummy blocked"; "WalkToDummyRotateVerified(): invalid character o" |
| 0x0040bb30 | 181 | ≈ chc_WalkToDummyVerified (6 shared calls/strings, 192 bytes in our link); strings "WalkToDummyVerified(): dummy blocked"; "WalkToDummyVerified(): invalid character or dumm" |
| 0x0040c0c0 | 163 | ≈ chc_TakeObject (5 shared calls/strings, 176 bytes in our link); strings "TakeObject(): Invalid character"; "TakeObject(): Invalid dummy" |
| 0x0040c170 | 163 | ≈ chc_TakeObjectLeft (5 shared calls/strings, 176 bytes in our link); strings "TakeObjectLeft(): Invalid character"; "TakeObjectLeft(): Invalid dummy" |
| 0x0040c220 | 306 | ≈ chc_TakeObjectScript (6 shared calls/strings, 320 bytes in our link); strings "TakeObjectScript(): Invalid character"; "TakeObjectScript(): Invalid dummy" |

### ecmd

| address | size | what the bytes show |
|---|---:|---|
| 0x0040d600 | 85 | ≈ ocmd_CreateObjectAtDummy (size, 96 bytes in our link) |
| 0x0040d660 | 70 | ≈ ocmd_SetBlocked (size, 80 bytes in our link) |
| 0x0040d6b0 | 99 | ≈ ocmd_CreateObjectGroupAtDummy (3 shared calls/strings, 112 bytes in our link) |
| 0x0040ec00 | 73 | ≈ ocmd_SetBlocked (3 shared calls/strings, 80 bytes in our link); strings "SetBlocked: Illegal object..." |
| 0x0040ec50 | 70 | ≈ ocmd_SetTransient (3 shared calls/strings, 80 bytes in our link); strings "SetTransient: Illegal object..." |
| 0x0040ee20 | 150 | ≈ ocmd_SetEmitterAmplitude (4 shared calls/strings, 160 bytes in our link); strings "SetEmitterAmplitude: invalid handle..." |
| 0x0040eec0 | 150 | ≈ ocmd_SetEmitterPhasespeed (4 shared calls/strings, 160 bytes in our link); strings "SetEmitterPhasespeed: invalid handle..." |
| 0x0040ef60 | 101 | ≈ ocmd_SetEmitterDirection (4 shared calls/strings, 112 bytes in our link); strings "SetEmitterDirection: invalid handle..." |
| 0x0040efd0 | 81 | ≈ ocmd_SetEmitterSize (4 shared calls/strings, 96 bytes in our link); strings "SetEmitterSize: invalid handle..." |
| 0x0040f030 | 110 | ≈ ocmd_SetEmitterVelocity (4 shared calls/strings, 112 bytes in our link); strings "SetEmitterVelocity: invalid handle..." |
| 0x0040f0a0 | 110 | ≈ ocmd_SetEmitterAcceleration (4 shared calls/strings, 112 bytes in our link); strings "SetEmitterAcceleration: invalid handle..." |
| 0x0040f110 | 110 | ≈ ocmd_SetEmitterRndVelocity (4 shared calls/strings, 112 bytes in our link); strings "SetEmitterRndVelocity: invalid handle..." |
| 0x0040f180 | 122 | ≈ ocmd_SetEmitterPlane (4 shared calls/strings, 128 bytes in our link); strings "SetEmitterPlane: invalid handle..." |
| 0x0040f200 | 102 | ≈ ocmd_SetEmitterTimeAndAlpha (4 shared calls/strings, 112 bytes in our link); strings "SetEmitterTimeAndAlpha: invalid handle..." |
| 0x0040f270 | 102 | ≈ ocmd_SetEmitterColor (4 shared calls/strings, 112 bytes in our link); strings "SetEmitterColor: invalid handle..." |
| 0x0040f2e0 | 185 | ≈ ocmd_SetEmitterFlags (4 shared calls/strings, 192 bytes in our link); strings "SetEmitterFlags: invalid handle..." |
| 0x0040f3a0 | 82 | ≈ ocmd_SetEmitterInitFill (4 shared calls/strings, 96 bytes in our link); strings "SetEmitterInitFill: invalid handle..." |
| 0x0040f400 | 82 | ≈ ocmd_SetEmitterRebirthFill (4 shared calls/strings, 96 bytes in our link); strings "SetEmitterRebirthFill: invalid handle..." |
| 0x0040f460 | 79 | ≈ ocmd_SetEmitterTextureMode (4 shared calls/strings, 80 bytes in our link); strings "SetEmitterTextureMode: invalid handle..." |
| 0x0040f4b0 | 82 | ≈ ocmd_SetEmitterIsTrigger (4 shared calls/strings, 96 bytes in our link); strings "SetEmitterIsTrigger: invalid handle..." |
| 0x0040f510 | 79 | ≈ ocmd_SetEmitterTriggerOnce (4 shared calls/strings, 80 bytes in our link); strings "SetEmitterTriggerOnce: invalid handle..." |
| 0x0040f560 | 66 | ≈ ocmd_SetEmitterMaxTrigger (4 shared calls/strings, 80 bytes in our link); strings "SetEmitterMaxTrigger: invalid handle..." |
| 0x0040f5b0 | 68 | ≈ ocmd_TriggerEmitter (4 shared calls/strings, 80 bytes in our link); strings "TriggerEmitter: invalid handle..." |

### mem|mov

| address | size | what the bytes show |
|---|---:|---|
| 0x0041bf30 | 69 | - |

### sfx

| address | size | what the bytes show |
|---|---:|---|
| 0x00424ff0 | 48 | ≈ sfx_InitSample (1 shared calls/strings, 48 bytes in our link); calls AIL_init_sample |
| 0x00425020 | 96 | ≈ sfx_SetSampleVolume (1 shared calls/strings, 64 bytes in our link); calls AIL_start_sample, AIL_resume_sample |
| 0x00425080 | 48 | ≈ sfx_InitSample (1 shared calls/strings, 48 bytes in our link); calls AIL_end_sample |
| 0x004250b0 | 53 | ≈ sfx_InitSample (1 shared calls/strings, 48 bytes in our link); calls AIL_set_sample_volume |
| 0x004250f0 | 53 | ≈ sfx_InitSample (1 shared calls/strings, 48 bytes in our link); calls AIL_set_sample_pan |
| 0x00425130 | 53 | ≈ sfx_InitSample (1 shared calls/strings, 48 bytes in our link); calls AIL_set_sample_loop_count |
| 0x00425300 | 53 | ≈ sfx_PauseStream (1 shared calls/strings, 64 bytes in our link); calls AIL_pause_stream |
| 0x00425340 | 53 | ≈ sfx_PauseStream (1 shared calls/strings, 64 bytes in our link); calls AIL_set_stream_volume |
| 0x00425380 | 53 | ≈ sfx_PauseStream (1 shared calls/strings, 64 bytes in our link); calls AIL_set_stream_loop_count |
| 0x004253c0 | 53 | ≈ sfx_PauseStream (1 shared calls/strings, 64 bytes in our link); calls AIL_set_stream_ms_position |

### ai

| address | size | what the bytes show |
|---|---:|---|
| 0x00470360 | 2208 | ≈ ai_CalcMeisterDiebe (33 shared calls/strings, 4112 bytes in our link); calls sprintf x4; strings "ai_CalcMeisterDiebe(): Meister %s hat gerade kei"; "ai_CalcMeisterDiebe(): Meister %s möchte entführ"; "ai_CalcMeisterDiebe(): Meister %s möchte einbrec" |
| 0x00470c00 | 1892 | ≈ ai_CalcMeisterDiebe (18 shared calls/strings, 4112 bytes in our link); calls sprintf x5; strings "ai_CalcMeisterDiebe(): Meister %s spioniert bei "; "ai_CalcMeisterDiebe(): Meister %s hat schon eine"; "ai_CalcMeisterDiebe(): Meister %s entführt %s au" |
| 0x00471370 | 1937 | ≈ ai_CalcMeisterRaeuber (32 shared calls/strings, 1952 bytes in our link); calls sprintf x5; strings "ai_CalcMeisterRäuber(): Meister %s hat gerade ke"; "ai_CalcMeisterRäuber(): Meister %s möchte Geld s"; "ai_CalcMeisterRäuber(): Meister %s schützt Geld " |

### amr

| address | size | what the bytes show |
|---|---:|---|
| 0x00482c10 | 134 | ≈ ai_WealthRating (3 shared calls/strings, 144 bytes in our link); calls _ftol |
| 0x00482ca0 | 134 | ≈ ai_WealthRating (3 shared calls/strings, 144 bytes in our link); calls _ftol |

### mission

| address | size | what the bytes show |
|---|---:|---|
| 0x004a21b0 | 274 | ≈ ai_MissionOfferDialog (10 shared calls/strings, 288 bytes in our link); calls sprintf; 1 COM calls; strings "special\mission"; "_AUFTRAEGE_VERGABE_HS_%.2d" |
| 0x004a22d0 | 450 | ≈ ai_ChooseMissionType (8 shared calls/strings, 464 bytes in our link); 2 COM calls; strings "special\CHOOSE_MISSION"; "%ia[%s]$N" |
| 0x004a24a0 | 576 | ≈ ai_ChooseMission (8 shared calls/strings, 576 bytes in our link); 3 COM calls; strings "Menu\CHOOSEHISTORY"; "%it[%s]" |
| 0x004a26e0 | 603 | ≈ ai_ChooseMissionFrom (6 shared calls/strings, 608 bytes in our link); 1 COM calls; strings "Menu\CHOOSEHISTORY" |

### rmsg

| address | size | what the bytes show |
|---|---:|---|
| 0x004a5550 | 1 | - |

### rt

| address | size | what the bytes show |
|---|---:|---|
| 0x004ac0e0 | 1173 | ≈ rt_ChooseGoodsDialog (8 shared calls/strings, 1200 bytes in our link); calls sprintf; strings "misc\routing_choose_good_enhanced" |
| 0x004ac580 | 543 | ≈ rt_ChooseRouteGood (4 shared calls/strings, 560 bytes in our link); strings "misc\routing_choose_good_enhanced" |
| 0x004ac7a0 | 977 | ≈ rt_ChooseTabGood (11 shared calls/strings, 992 bytes in our link); 1 COM calls; strings "misc\routing_choose_good_enhanced"; "$Z%2N3$A%1G" |
| 0x004acb80 | 326 | ≈ rt_OpenSlotControls (2 shared calls/strings, 336 bytes in our link); calls sprintf |

### rt|rt_cargo

| address | size | what the bytes show |
|---|---:|---|
| 0x004ad820 | 346 | ≈ rt_OpenSlotControls (size, 336 bytes in our link) |
| 0x004ad980 | 1088 | ≈ rt_EditCartRoute (18 shared calls/strings, 1168 bytes in our link); calls _alloca_probe; 1 COM calls |

### cmfight

| address | size | what the bytes show |
|---|---:|---|
| 0x004bd360 | 877 | ≈ cm_UpdateSceneChars (14 shared calls/strings, 880 bytes in our link); calls _ftol x2 |
| 0x004bd6d0 | 750 | ≈ cm_DrawScrollArrows (4 shared calls/strings, 768 bytes in our link); calls _ftol x2 |
| 0x004bd9c0 | 848 | ≈ cm_UpdatePointer (12 shared calls/strings, 848 bytes in our link); calls strncmp x2; strings "sp_ESCAPE"; "sp_CONQUER"; "WARE" |
| 0x004bdd10 | 577 | ≈ cm_UpdatePortraits (10 shared calls/strings, 592 bytes in our link); calls _ftol, sprintf; strings "%1N1 %i%" |
| 0x004bdf60 | 581 | ≈ cm_BuildPortraits (4 shared calls/strings, 608 bytes in our link); calls _ftol; 1 COM calls; not called directly |
| 0x004be8b0 | 454 | ≈ cm_OrderClick (15 shared calls/strings, 464 bytes in our link); calls strncmp x2; strings "sp_ESCAPE"; "sp_CONQUER"; "WARE" |
| 0x004bea80 | 377 | ≈ cm_FightMouse (6 shared calls/strings, 384 bytes in our link); strings "_K_C2C_BEFEHL_ERHALTEN" |
| 0x004bec00 | 85 | ≈ cm_ClearMarks (2 shared calls/strings, 96 bytes in our link) |
| 0x004bf2e0 | 2671 | ≈ cm_SetupFightScene (108 shared calls/strings, 2672 bytes in our link); calls sprintf x4; 24 COM calls; strings "Kampfszenario_STADT.ed3"; "Kampfszenario_BERGPASS.ed3"; "Kampfszenario_RAEUBERLAGER.ed3" |
| 0x004bfd50 | 531 | ≈ cm_EndFightScene (7 shared calls/strings, 528 bytes in our link); 1 COM calls |
| 0x004c23e0 | 678 | ≈ cm_LootList (8 shared calls/strings, 688 bytes in our link); calls _ftol x2, sprintf; strings "%i " |
| 0x004c2690 | 507 | ≈ cm_FightPortraits (8 shared calls/strings, 512 bytes in our link); calls _ftol x3; 1 COM calls; strings "%1N1 %i%" |
| 0x004c2890 | 2087 | ≈ cm_FightStartDialog (17 shared calls/strings, 2096 bytes in our link); calls _ftol x6; 1 COM calls; strings "cutscenes\combat_start" |
| 0x004c30c0 | 4923 | ≈ cm_FightEndDialog (43 shared calls/strings, 4928 bytes in our link); calls _ftol x7, sprintf x2, _alloca_probe; 4 COM calls; strings "cutscenes\combat_end"; "$7A"; "$Z%T$A" |

### cmscene

| address | size | what the bytes show |
|---|---:|---|
| 0x004c6fa0 | 57 | ≈ cm_StackPicture (size, 64 bytes in our link) |
| 0x004c6fe0 | 374 | ≈ cm_TallyStack (1 shared calls/strings, 368 bytes in our link) |
| 0x004c7160 | 592 | ≈ cm_RunCouncilSession (8 shared calls/strings, 7088 bytes in our link); strings "Sitzung_Wohnsitz.ed3"; "sitzungen_flug_wohnsitz.esc"; "sitzungen_flug_kirche.esc" |
| 0x004c73b0 | 6465 | ≈ cm_RunCouncilSession (82 shared calls/strings, 7088 bytes in our link); calls sprintf x6; 2 COM calls; strings "sitzungen_flug_diebe.esc"; "sitzungen_flug_wache.esc"; "sitzungen_flug_zunft.esc" |
| 0x004c8d00 | 192 | ≈ cm_AskDeposeVote (4 shared calls/strings, 368 bytes in our link); strings "cutscenes\sitzungen" |
| 0x004c8dc0 | 162 | ≈ cm_AskDeposeVote (2 shared calls/strings, 368 bytes in our link) |
| 0x004c8e70 | 587 | ≈ cm_AskElectVote (11 shared calls/strings, 592 bytes in our link); 1 COM calls; strings "cutscenes\sitzungen"; "%ia[%1N3]$A" |
| 0x004cc660 | 8 | not called directly |
| 0x004cdfe0 | 278 | ≈ cm_DuelRoundDialog (4 shared calls/strings, 288 bytes in our link); strings "cutscenes\duell" |
| 0x004ce100 | 420 | ≈ cm_DuelChooseRound (6 shared calls/strings, 432 bytes in our link); strings "cutscenes\duell" |
| 0x004d10d0 | 376 | ≈ cm_LoadEventScene (7 shared calls/strings, 512 bytes in our link); calls sprintf; strings "scenes/*%s"; "BLACK" |
| 0x004d1250 | 86 | ≈ cm_FadeToBlack (2 shared calls/strings, 96 bytes in our link); strings "BLACK" |

### f3gm

| address | size | what the bytes show |
|---|---:|---|
| 0x004e9a60 | 753 | ≈ gm_ChooseHeadIcon (20 shared calls/strings, 752 bytes in our link); calls strstr x5, sprintf x3, _strcmpi x2, strrchr; strings "kopf"; "KOPF"; "HEAD" |
| 0x004e9d60 | 395 | ≈ gm_CreateCharModel (8 shared calls/strings, 400 bytes in our link); calls sprintf; 1 COM calls; strings "sp_%i" |

### f3init

| address | size | what the bytes show |
|---|---:|---|
| 0x004fb600 | 182 | ≈ init_FreeScenes (1 shared calls/strings, 192 bytes in our link) |
| 0x004fb6c0 | 336 | ≈ init_AllocSceneBuilding (6 shared calls/strings, 336 bytes in our link); calls strrchr, _strcmpi, sprintf; 2 COM calls; strings "f3_init:Gebäude des Typs %s allokiert" |
| 0x004fb810 | 47 | ≈ init_InheritOwner (size, 48 bytes in our link) |
| 0x004fec40 | 127 | ≈ init_PrepareTownScene (size, 128 bytes in our link); not called directly |
| 0x004ff8f0 | 141 | ≈ init_TownBuildingHook (6 shared calls/strings, 144 bytes in our link); calls strncmp, strstr; strings "gb_"; "_TOR_" |
| 0x004ff980 | 120 | ≈ init_PrepareTownScene (5 shared calls/strings, 128 bytes in our link) |
| 0x004ffa00 | 37 | ≈ init_InheritOwner (size, 48 bytes in our link) |
| 0x004fffb0 | 80 | ≈ init_ObjectSceneUniverse (1 shared calls/strings, 160 bytes in our link) |
| 0x00500000 | 71 | ≈ init_GateObjectHook (size, 64 bytes in our link) |
| 0x00500050 | 182 | ≈ init_BuildingSceneUniverse (1 shared calls/strings, 192 bytes in our link) |
| 0x00500110 | 1432 | ≈ init_SyncSceneObjects (18 shared calls/strings, 1456 bytes in our link); calls _ftol x5, strncmp x3; strings "Effekte/upgrade2.esc"; "no_"; "pfl_" |
| 0x00500960 | 61 | ≈ init_GateObjectHook (3 shared calls/strings, 64 bytes in our link); calls strstr; strings "gate" |
| 0x005009a0 | 47 | ≈ init_SoundObjectFreeHook (3 shared calls/strings, 48 bytes in our link); calls strncmp; strings "sfx_" |
| 0x005015e0 | 111 | - |
| 0x00501650 | 111 | - |
| 0x00501850 | 230 | - |

### ls

| address | size | what the bytes show |
|---|---:|---|
| 0x00507ca0 | 151 | ≈ ls_RefsToIds (size, 160 bytes in our link) |
| 0x00507d40 | 169 | ≈ ls_IdsToRefs (4 shared calls/strings, 176 bytes in our link) |
| 0x00507df0 | 147 | ≈ ls_RefsToIds (size, 160 bytes in our link) |
| 0x0050b780 | 64 | ≈ ls_HookBuildingCB (1 shared calls/strings, 64 bytes in our link) |
| 0x0050b7c0 | 22 | ≈ ls_ClearObjectFlag (size, 32 bytes in our link) |

### sv

| address | size | what the bytes show |
|---|---:|---|
| 0x0050f3e0 | 683 | ≈ sv_MessageBox (14 shared calls/strings, 704 bytes in our link); 2 COM calls; strings "misc\Messagebox_Autosize"; "misc\Messagebox_BIG"; "misc\Messagebox_VERY_BIG" |
| 0x0050f690 | 652 | ≈ sv_MessageBoxGreen (6 shared calls/strings, 656 bytes in our link); 2 COM calls; strings "misc\MessageBoxGreen" |
| 0x0050f920 | 601 | ≈ sv_MessageBoxYesNo (12 shared calls/strings, 608 bytes in our link); 1 COM calls; strings "misc\Messagebox_Autosize"; "misc\Messagebox_BIG"; "misc\Messagebox_VERY_BIG" |
| 0x0050fbe0 | 569 | ≈ sv_SelectPanelObject (5 shared calls/strings, 576 bytes in our link) |
| 0x0050fe20 | 117 | ≈ sv_DrawPanelPointer (size, 112 bytes in our link) |
| 0x0050fea0 | 352 | ≈ sv_RedrawScreen (2 shared calls/strings, 240 bytes in our link); 1 COM calls; strings "BLACK" |
| 0x00510000 | 83 | ≈ sv_AddPanelButton (size, 96 bytes in our link) |
| 0x00510060 | 591 | ≈ sv_BuildScreenLayout (2 shared calls/strings, 464 bytes in our link); 2 COM calls |
| 0x00510630 | 273 | ≈ sv_DestroyScreen (2 shared calls/strings, 224 bytes in our link) |
| 0x00510750 | 1187 | ≈ sv_LoadGroundplan (31 shared calls/strings, 1296 bytes in our link); calls sprintf x4, strrchr; 2 COM calls; strings "%sbmp\groundplans\riss_%s.bmp"; "%sbmp\groundplans\riss_wirtshaus.bmp"; "%sbmp\groundplans\riss_parfuemerie.bmp" |
| 0x00510c00 | 1305 | ≈ sv_UpdateGroundplan (14 shared calls/strings, 1296 bytes in our link); calls _strupr, sprintf; strings "_STADTWAPPEN_%s"; "_STADTWAPPEN_BERLIN" |
| 0x00511170 | 4198 | ≈ sv_UpdateCityPanel (22 shared calls/strings, 4352 bytes in our link); calls sprintf x5, _ftol x4, _CIfmod, _strupr; 3 COM calls; strings "%s A.D.%i"; "%02i:%02i"; "_STADTWAPPEN_%s" |
| 0x005121e0 | 48 | - |
| 0x00512aa0 | 2095 | ≈ sv_UpdateMemberList (13 shared calls/strings, 2192 bytes in our link); calls _ftol, sprintf; strings "%s %i%%" |
| 0x005132d0 | 513 | ≈ sv_OpenPlayerBar (4 shared calls/strings, 544 bytes in our link); strings "Misc\PlayerBar"; "Misc\PlayerBar_1" |
| 0x00513530 | 128 | ≈ sv_DrawPanelPointer (size, 112 bytes in our link) |
| 0x005135b0 | 1061 | ≈ sv_SetupWeather (19 shared calls/strings, 1072 bytes in our link); calls rand; 2 COM calls; strings "Sky_Schoen_01"; "Sky_Schoen_02"; "sky_dunkel_01" |
| 0x00514440 | 2367 | ≈ sv_ScrollCamera (3 shared calls/strings, 2384 bytes in our link) |
| 0x00514d80 | 2376 | ≈ sv_MouseCamera (8 shared calls/strings, 2384 bytes in our link); calls _ftol x2 |
| 0x005156d0 | 508 | ≈ sv_UpdateCamera (3 shared calls/strings, 512 bytes in our link) |
| 0x005158d0 | 875 | ≈ sv_FlyCameraToObject (6 shared calls/strings, 880 bytes in our link); calls _ftol |
| 0x00515c40 | 714 | ≈ sv_CameraToObject (6 shared calls/strings, 736 bytes in our link) |
| 0x00515f10 | 672 | ≈ sv_FlyCameraToModel (5 shared calls/strings, 688 bytes in our link); calls _ftol |
| 0x00516870 | 84 | ≈ sv_AddPanelButton (size, 96 bytes in our link) |
| 0x005168d0 | 780 | ≈ sv_OpenBuildingPanel (13 shared calls/strings, 800 bytes in our link); 1 COM calls; strings "panel\infopanel_gebaeude"; "$Z%s$A%s$A>%s<"; "$Z%s$A%s" |
| 0x00516be0 | 505 | ≈ sv_OpenItemPanel (12 shared calls/strings, 528 bytes in our link); 1 COM calls; strings "panel\infopanel_gebaeude"; "$Z%s$A>%s<$A%s"; "$Z%s$A%s" |
| 0x00516de0 | 322 | ≈ sv_OpenCartPanel (6 shared calls/strings, 336 bytes in our link); 1 COM calls; strings "panel\infopanel_transporter"; "$Z%2N1$A%s" |
| 0x00516f30 | 513 | ≈ sv_OpenDefaultPanel (9 shared calls/strings, 528 bytes in our link); 1 COM calls; strings "panel\infopanel_standard"; "panel\infopanel_gebaeude"; "$Z%s$A%s$A%s" |
| 0x00517140 | 640 | ≈ sv_OpenPersonPanel (13 shared calls/strings, 656 bytes in our link); calls _ftol, sprintf; 1 COM calls; strings "panel\infopanel_personen"; "%s %i%%"; "%i %s" |
| 0x005173c0 | 1216 | ≈ sv_RefreshPanel (10 shared calls/strings, 3120 bytes in our link); 1 COM calls; strings "$Z%s$A%s$A>%s<"; "$Z%s$A%s" |
| 0x00517880 | 2073 | ≈ sv_RefreshPanel (17 shared calls/strings, 3120 bytes in our link); calls _ftol, sprintf; 2 COM calls; strings "$C%s %i%%"; "ÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿÿ"; "$Y$Z%s" |
| 0x0051afd0 | 250 | ≈ sv_RedrawScreen (size, 240 bytes in our link) |
| 0x0051b0d0 | 426 | ≈ sv_DrawGateName (8 shared calls/strings, 464 bytes in our link); calls strstr, _strcmpi, sprintf; strings "gate"; "%s %s" |
| 0x0051b280 | 157 | ≈ sv_SetScreenCenter (size, 160 bytes in our link) |
| 0x0051b320 | 414 | ≈ sv_DrawGateName (2 shared calls/strings, 464 bytes in our link) |
| 0x0051b4c0 | 791 | ≈ sv_DrawBorderArrows (4 shared calls/strings, 800 bytes in our link); 1 COM calls |
| 0x0051b980 | 1798 | ≈ sv_HandleRightClick (25 shared calls/strings, 1808 bytes in our link); strings "MausclickRechts_s_01"; "RaumWechseln_s" |
| 0x0051c090 | 77 | - |
| 0x0051c0e0 | 137 | ≈ sv_SetScreenCenter (1 shared calls/strings, 160 bytes in our link); calls _ftol |
| 0x0051c350 | 328 | ≈ sv_OpenCartPanel (size, 336 bytes in our link) |
| 0x0051c4a0 | 319 | ≈ sv_OpenCartPanel (size, 336 bytes in our link) |
| 0x0051c5e0 | 203 | ≈ sv_DrawNamePlates (size, 192 bytes in our link) |
| 0x0051c6b0 | 383 | ≈ sv_ButtonRow (size, 352 bytes in our link); 3 COM calls |
| 0x0051c830 | 424 | ≈ sv_BuildScreenLayout (size, 464 bytes in our link) |
| 0x0051c9e0 | 100 | ≈ sv_DrawPanelPointer (size, 112 bytes in our link) |
| 0x0051ca50 | 167 | ≈ sv_SetScreenCenter (1 shared calls/strings, 160 bytes in our link); calls _ftol |
| 0x0051cb00 | 779 | ≈ sv_DrawBalanceBar (2 shared calls/strings, 768 bytes in our link); calls _ftol x5 |
| 0x0051cea0 | 749 | ≈ sv_OpenBuildingPanel (1 shared calls/strings, 800 bytes in our link); 1 COM calls |
| 0x0051d190 | 745 | ≈ sv_UpdateBandLed (1 shared calls/strings, 496 bytes in our link); 1 COM calls |
| 0x0051d480 | 134 | ≈ sv_SetSkyLightColors (size, 128 bytes in our link); 4 COM calls |
| 0x0051d530 | 741 | ≈ sv_OpenBook (14 shared calls/strings, 464 bytes in our link); calls sprintf x2, _strcmpi x2; strings "f3_sv:OpenBook:b"; "Buch_Seite%i_oben_ns_nm"; "Buch_Seite%i_unten_ns_nm" |
| 0x0051d820 | 404 | ≈ sv_CloseBook (6 shared calls/strings, 208 bytes in our link); strings "Zuklappen_s" |
| 0x0051e4c0 | 10 | not called directly |
| 0x0051ecd0 | 144 | ≈ sv_SetScreenCenter (1 shared calls/strings, 160 bytes in our link); calls _ftol x3 |
| 0x0051ed60 | 3071 | ≈ sv_RunFrame (61 shared calls/strings, 3104 bytes in our link); calls _ftol x4, sprintf; 2 COM calls; strings "MASTER(): Function already registrated!"; "GILDE_SAVEGAME_%i" |

### main

| address | size | what the bytes show |
|---|---:|---|
| 0x0051fef0 | 32 | calls SystemParametersInfoA |
| 0x0051ffc0 | 64 | - |
| 0x00520000 | 70 | - |
| 0x00520050 | 1190 | ≈ main_OpenScreen (21 shared calls/strings, 1296 bytes in our link); calls GetWindowLongA x2, sprintf x2, SystemParametersInfoA, AdjustWindowRectEx, SetWindowPos; 2 COM calls; strings "D3D8.1 failed!"; "textures/"; "objects/" |
| 0x00520500 | 905 | ≈ main_OpenEngine (63 shared calls/strings, 912 bytes in our link); calls sprintf x6; 11 COM calls; strings "die_gilde_add_on_text.def"; "\project\game\"; "%s%s" |
| 0x00520890 | 520 | ≈ main_CreateWindow (6 shared calls/strings, 528 bytes in our link); calls LoadIconA, LoadCursorA, GetStockObject, RegisterClassA, sprintf, SystemParametersInfoA; 1 COM calls; strings " %s"; "Die Gilde" |
| 0x00520b80 | 128 | ≈ main_PlayerCountDialog (4 shared calls/strings, 272 bytes in our link); 1 COM calls; strings "Menu\CHOOSE_PLAYERCOUNT" |
| 0x00520c00 | 130 | ≈ main_CharacterIntro (1 shared calls/strings, 256 bytes in our link) |
| 0x00520c90 | 367 | ≈ main_HostNetworkGame (5 shared calls/strings, 384 bytes in our link); calls sprintf; strings "gamedata/cities"; "%s/%s.net" |
| 0x00521800 | 27 | not called directly |
| 0x00521ba0 | 86 | ≈ main_MenuButton (size, 96 bytes in our link) |
| 0x00521c00 | 2014 | ≈ main_Menue (64 shared calls/strings, 2032 bytes in our link); calls sprintf x2, rand, Sleep; 16 COM calls; strings "BLACK"; "scenes/*ChooseCity.ed3"; "scenes/*ChooseCity_Europa.ed3" |
| 0x00522890 | 273 | ≈ main_PlaceFamilyModel (10 shared calls/strings, 288 bytes in our link); strings "bewegung/gehen" |
| 0x005229b0 | 1280 | ≈ main_ChooseTalents (8 shared calls/strings, 1312 bytes in our link); calls _ftol x5; 1 COM calls; strings "menu\choosecharacter_talent"; "$C$A"; "%s:$N" |
| 0x00522eb0 | 3664 | ≈ main_ChooseModel (20 shared calls/strings, 3776 bytes in our link); calls _ftol x9; strings "raeubermeister_SOLDAT"; "zigeunermeister_MANN3"; "feldarbeiterin_FRAU" |
| 0x00523d00 | 95 | ≈ main_ChooseModel (2 shared calls/strings, 3776 bytes in our link); 1 COM calls |
| 0x00523d60 | 2012 | ≈ main_ChooseFamily (64 shared calls/strings, 2016 bytes in our link); 1 COM calls; strings "dummy_GROSSVATER_VAETERLICH"; "dummy_GROSSMUTTER_VAETERLICH"; "dummy_GROSSVATER_MUETTERLICH" |
| 0x00524540 | 493 | ≈ main_ChooseDifficulty (3 shared calls/strings, 448 bytes in our link); 1 COM calls; strings "Menu\CHOOSEPROFESSION" |
| 0x00524730 | 1936 | ≈ main_ChoosePlayer (25 shared calls/strings, 1968 bytes in our link); calls _itoa x3; 7 COM calls; strings "Vorname"; "Name"; "Network" |
| 0x00524ec0 | 1016 | ≈ main_ChooseHistory (19 shared calls/strings, 1024 bytes in our link); 5 COM calls; strings "Menu\CHOOSEHISTORY"; "Startmenu/B_Persoenliches.esc"; "Startmenu/A_Stadtwahl.esc" |
| 0x005252c0 | 247 | ≈ main_ChooseCity (2 shared calls/strings, 1792 bytes in our link); calls _strupr, sprintf; strings "dummy_%s"; "sp_STADTPUNKT_K"; "sonstiges\STADTPUNKT_ANM_K.baf" |
| 0x005253c0 | 250 | ≈ main_CharacterIntro (5 shared calls/strings, 256 bytes in our link); 1 COM calls; strings "menu\choosecharacter_intro" |
| 0x005254c0 | 434 | ≈ main_ChooseDifficulty (6 shared calls/strings, 448 bytes in our link); 1 COM calls; strings "menu\choosecharacter_intro" |
| 0x00525680 | 497 | ≈ main_ChooseOpponents (7 shared calls/strings, 496 bytes in our link); calls _ftol, sprintf; 1 COM calls; strings "menu\choose_opponents"; "%s %c" |
| 0x00525880 | 1778 | ≈ main_ChooseCity (48 shared calls/strings, 1792 bytes in our link); calls sprintf x3, _strupr x2, _alloca_probe, strncmp; 3 COM calls; strings ".CTY"; ".NET"; "gamedata/cities" |

### main|he

| address | size | what the bytes show |
|---|---:|---|
| 0x0052b170 | 420 | ≈ main_PlayOutro (15 shared calls/strings, 432 bytes in our link); calls sprintf, SetFocus; 2 COM calls; strings "BLACK"; "\project\movie\"; "%soutro.mpg" |
| 0x0052b320 | 1845 | ≈ WinMain@16 (89 shared calls/strings, 1856 bytes in our link); calls strstr x7, strchr x4, strrchr x3, _strupr x2, GetVersionExA, GetModuleFileNameA; 2 COM calls; strings "Server\Server.dll"; "Server"; "Network" |
| 0x0052ba60 | 60 | ≈ he_AllocNone (3 shared calls/strings, 64 bytes in our link); calls sprintf; strings "he_AllocNone(): Invalid HE-Type : %i, von Spiele" |
| 0x0052baa0 | 60 | ≈ he_RunNone (3 shared calls/strings, 64 bytes in our link); calls sprintf; strings "he_RunNone(): Invalid HE-Type : %i, von Spieler " |

### he

| address | size | what the bytes show |
|---|---:|---|
| 0x0052bd20 | 269 | ≈ he_OpenEventSlot (1 shared calls/strings, 272 bytes in our link) |
| 0x0052be30 | 295 | ≈ he_OpenEventSlot (size, 272 bytes in our link) |
| 0x0052bf60 | 115 | ≈ he_CreateEventBar (2 shared calls/strings, 128 bytes in our link); strings "Panel\Event_Leiste" |

### he_person

| address | size | what the bytes show |
|---|---:|---|
| 0x00531c90 | 37 | ≈ he_AllocRandomHalf (1 shared calls/strings, 64 bytes in our link); not called directly |
| 0x00532690 | 80 | ≈ he_AllocDueInTwo (1 shared calls/strings, 80 bytes in our link); strings "_NACHRICHTEN_HS_28"; not called directly |
| 0x00536fd0 | 62 | ≈ he_AllocNextDay (1 shared calls/strings, 64 bytes in our link) |
| 0x00537400 | 61 | ≈ he_AllocRandomHalf (2 shared calls/strings, 64 bytes in our link) |
| 0x00537640 | 159 | ≈ he_RunFinePayment (3 shared calls/strings, 160 bytes in our link) |
| 0x0053e6d0 | 781 | ≈ he_CreateReaper (7 shared calls/strings, 768 bytes in our link); strings "Sensenmann"; "*sensenmann.baf" |
| 0x0053e9e0 | 845 | ≈ he_MoveReaper (5 shared calls/strings, 848 bytes in our link) |
| 0x0053ed30 | 402 | ≈ he_AimReaper (2 shared calls/strings, 400 bytes in our link) |
| 0x0053eed0 | 410 | ≈ he_TurnReaper (3 shared calls/strings, 416 bytes in our link) |
| 0x005406c0 | 358 | ≈ he_RunExamQuestion (6 shared calls/strings, 368 bytes in our link); 4 COM calls; strings "Berufe\Messagebox_Meisterpruefung" |

### he_c

| address | size | what the bytes show |
|---|---:|---|
| 0x00542990 | 1247 | ≈ he_RunHireWorker (26 shared calls/strings, 1280 bytes in our link); calls _ftol x2; 2 COM calls; strings "$2AEinwohnerlimit erreicht!"; "dummy_EINGANG"; "_NACHRICHTEN_HS_00" |
| 0x00542e70 | 24 | - |

### he_b

| address | size | what the bytes show |
|---|---:|---|
| 0x0055a260 | 473 | ≈ he_CreateConstruction (10 shared calls/strings, 480 bytes in our link); calls sprintf; 2 COM calls; strings "he_%i" |
| 0x0055a440 | 1536 | ≈ he_RunConstruction (22 shared calls/strings, 4000 bytes in our link); 3 COM calls; strings "dummy_TUER"; "SpecialEvents\Hausbau.esc" |
| 0x0055aa40 | 2399 | ≈ he_RunConstruction (48 shared calls/strings, 4000 bytes in our link); calls _ftol x5, sprintf; 3 COM calls; strings "he_%i"; "dummy_TUER"; "SpecialEvents\Hausbau_2.esc" |
| 0x0055b3a0 | 40 | - |
| 0x0055b650 | 5 | - |

### he_grave

| address | size | what the bytes show |
|---|---:|---|
| 0x005615d0 | 35 | - |

### tutchap

| address | size | what the bytes show |
|---|---:|---|
| 0x00567460 | 1839 | ≈ ai_TutorialInitChapter2 (23 shared calls/strings, 1840 bytes in our link); strings "FTInitChapter2Intro"; "FTInitChapter2Step1"; "FTInitChapter2Step2" |
| 0x00567b90 | 5386 | ≈ ai_TutorialInitChapter3 (39 shared calls/strings, 5392 bytes in our link); strings "FTInitChapter2Intro"; "FTInitChapter3Step1"; "FTInitScriptChapter3Step1" |
| 0x0056a260 | 56 | not called directly |

### tutchap|alchwin

| address | size | what the bytes show |
|---|---:|---|
| 0x0056a350 | 532 | ≈ ai_TutorialWindow (7 shared calls/strings, 544 bytes in our link); 3 COM calls; strings "tutorial\CHOOSE_tutorial"; "$Z%s"; "%ia[%s]$N" |
| 0x0056a570 | 1601 | ≈ ai_AlchemistCandidates (12 shared calls/strings, 1632 bytes in our link); 5 COM calls; strings "Locations\Domizil\Alchemistry1"; "%s %s" |

### alchwin

| address | size | what the bytes show |
|---|---:|---|
| 0x0056c290 | 24 | not called directly |

### svcannon

| address | size | what the bytes show |
|---|---:|---|
| 0x0056c8d0 | 2476 | ≈ ai_CannonScene (38 shared calls/strings, 2512 bytes in our link); 3 COM calls; strings "BLACK"; "KANONE_UNTERBAU_Aa"; "KANONE_ROHR_Aa" |
| 0x0056d280 | 1161 | ≈ ai_CannonAim (1 shared calls/strings, 1184 bytes in our link); calls _CIfmod |
| 0x0056d710 | 1253 | ≈ ai_CannonCamera (6 shared calls/strings, 1264 bytes in our link) |

### cabinet

| address | size | what the bytes show |
|---|---:|---|
| 0x0056f5f0 | 974 | ≈ ai_CabinetSpyWindow (16 shared calls/strings, 992 bytes in our link); calls _ftol x3; 3 COM calls; strings "Locations\Domizil\kabinett_spy"; "KOMMENTARE" |
| 0x0056f9c0 | 1350 | ≈ ai_CabinetSpyOnCharacter (19 shared calls/strings, 1360 bytes in our link); calls _ftol x6; 3 COM calls; strings "Locations\Domizil\kabinett_spy"; "KOMMENTARE" |
| 0x0056ff10 | 1110 | ≈ ai_CabinetSpyByMoney (14 shared calls/strings, 1120 bytes in our link); 2 COM calls; strings "Locations\Domizil\kabinett_spy"; "KOMMENTARE" |

### cabinet|svgrave

| address | size | what the bytes show |
|---|---:|---|
| 0x00570cf0 | 433 | ≈ ai_GraveSizeButtons (1 shared calls/strings, 400 bytes in our link) |
| 0x00570eb0 | 584 | ≈ ai_GraveList (4 shared calls/strings, 640 bytes in our link) |
| 0x00571100 | 1395 | ≈ ai_GraveDetail (18 shared calls/strings, 1456 bytes in our link); calls _ftol; strings "%s:"; "$Z%s"; "%1N3" |

### svtip

| address | size | what the bytes show |
|---|---:|---|
| 0x00576830 | 1550 | ≈ ai_OpenItemTooltip (16 shared calls/strings, 1600 bytes in our link); calls _ftol x3; 1 COM calls; strings "ToolTip\ToolTip_Objekte_Waffen"; "ToolTip\ToolTip_Objekte_Handelsgut"; "%i %s$N" |
| 0x00576e40 | 587 | ≈ ai_OpenUpgradeTooltip (11 shared calls/strings, 608 bytes in our link); calls _ftol; strings "ToolTip\ToolTip_Objekte_Upgrades"; "+%a %s$N"; "+%i %s$N" |
| 0x00577140 | 1105 | ≈ ai_OpenCharTooltip (21 shared calls/strings, 1120 bytes in our link); calls _ftol; 2 COM calls; strings "ToolTip\ToolTip_Personen"; "$Z$[%1N3$]"; "$3>%s$A" |
| 0x005775a0 | 817 | ≈ ai_CharInfoWindow (21 shared calls/strings, 832 bytes in our link); calls _ftol; 3 COM calls; strings "ToolTip\ToolTip_Personen"; "$Z$[%1N3$]"; "$3>%s$A" |
| 0x005780b0 | 111 | ≈ ai_SaveScreenshot (2 shared calls/strings, 208 bytes in our link); calls sprintf; strings "\project\gfx\"; "%sgamedata/screenshots/gilde%04i.bmp" |

### svtip|lobby

| address | size | what the bytes show |
|---|---:|---|
| 0x005783a0 | 2584 | ≈ lobby_Screen (42 shared calls/strings, 2608 bytes in our link); calls sprintf x4; 10 COM calls; strings "misc\Messagebox_NONE_PERGA"; "Vorname"; "Name" |
| 0x00578dc0 | 132 | ≈ lobby_AddButtons (4 shared calls/strings, 144 bytes in our link); strings "ÿÿÿÿ"; "ÿÿÿÿÿÿÿÿmenu\netlobby" |

### lobby

| address | size | what the bytes show |
|---|---:|---|
| 0x00578eb0 | 345 | ≈ lobby_ShowCity (9 shared calls/strings, 368 bytes in our link); calls sprintf x2, _strupr; strings "_STADTWAPPEN_%s"; "_STADTWAPPEN_BERLIN"; "%s: %d" |
| 0x00579010 | 368 | ≈ lobby_ShowMyPlayer (7 shared calls/strings, 384 bytes in our link); calls sprintf x3; strings "%s %s %s"; "%s: %s" |

### lobby|lc

| address | size | what the bytes show |
|---|---:|---|
| 0x00579200 | 415 | ≈ lobby_ShowPlayers (5 shared calls/strings, 432 bytes in our link); calls sprintf; strings "%s %s %s " |
| 0x005793a0 | 2289 | ≈ lobby_ChoosePlayer (30 shared calls/strings, 2352 bytes in our link); calls _itoa x3; 6 COM calls; strings "Vorname"; "Name"; "Network" |
| 0x00579ca0 | 340 | ≈ lobby_ShowChat (9 shared calls/strings, 352 bytes in our link); calls sprintf x2; strings "$%dFF%s (%s): %s$A"; "$%dFF%s: %s$A" |

### lc

| address | size | what the bytes show |
|---|---:|---|
| 0x00579f90 | 2311 | ≈ ai_ProductionWindow (23 shared calls/strings, 2336 bytes in our link); calls _itoa; 1 COM calls; strings "Handel\Handel_PRODUKTION" |
| 0x0057a8a0 | 1353 | ≈ ai_UpdateResourceColumns (5 shared calls/strings, 1424 bytes in our link); 1 COM calls |
| 0x0057adf0 | 2795 | ≈ ai_UpdateProdColumns (14 shared calls/strings, 2832 bytes in our link); calls _itoa; strings "$C %i %ii %1s$A %1S"; "$C %i %ii %1s$A %1S ab"; "$C %i %ii %s zu$A %1S" |
| 0x0057b8e0 | 1484 | ≈ ai_UpdateProdGoodsList (9 shared calls/strings, 1504 bytes in our link) |
| 0x0057beb0 | 1043 | ≈ ai_LayoutProdGoodsList (2 shared calls/strings, 1072 bytes in our link) |
| 0x0057c2d0 | 767 | ≈ ai_UpdateMarketGoodsList (4 shared calls/strings, 784 bytes in our link) |
| 0x0057c5d0 | 593 | ≈ ai_LayoutMarketGoodsList (2 shared calls/strings, 608 bytes in our link) |
| 0x0057c830 | 1891 | ≈ ai_ShowProdSlot (8 shared calls/strings, 1936 bytes in our link); calls _ftol x2, sprintf; strings "%s~ %li %s" |
| 0x0057cfa0 | 1113 | ≈ ai_UpdateStoreGoods (9 shared calls/strings, 1120 bytes in our link) |
| 0x0057d400 | 622 | ≈ ai_LayoutMarketGoodsList (2 shared calls/strings, 608 bytes in our link) |
| 0x0057d900 | 369 | ≈ ai_FindBauplaetze (6 shared calls/strings, 384 bytes in our link); calls strncmp; strings "bk_" |
| 0x0057da80 | 86 | ≈ ai_VgFilter (3 shared calls/strings, 96 bytes in our link); calls strstr; strings "vg_" |
| 0x0057e060 | 2718 | ≈ lc_GebaeudeAusrichten (33 shared calls/strings, 2720 bytes in our link); calls sprintf x5, _alloca_probe, _strupr, _ftol; 2 COM calls; strings "%sgebaeude/*%s_%c.ogr"; "%sgebaeude/*%s.ogr"; "%s*sp_BAU_WIMPEL.ogr" |
| 0x0057eb00 | 1955 | ≈ ai_ConstructionWindow (15 shared calls/strings, 2000 bytes in our link); calls strncpy; 2 COM calls; strings "BAUEN\GEB_BAUEN" |
| 0x00580500 | 1792 | ≈ ai_SearchResourceWindow (17 shared calls/strings, 2000 bytes in our link); 3 COM calls; strings "Handel\Handel_PRODUKTION" |
| 0x00580c00 | 214 | ≈ ai_ExtractResourceWindow (4 shared calls/strings, 1472 bytes in our link); calls _itoa; 3 COM calls |
| 0x00580ce0 | 1462 | ≈ ai_ExtractResourceWindow (18 shared calls/strings, 1472 bytes in our link); calls _itoa; 5 COM calls; strings "Handel\Handel_PRODUKTION" |
| 0x005812a0 | 416 | ≈ ai_ExtractResourceWindow (6 shared calls/strings, 1472 bytes in our link); strings "Handel\Handel_PRODUKTION" |
| 0x00581440 | 1470 | ≈ ai_ProductionGoodsWindow (13 shared calls/strings, 1904 bytes in our link); calls _itoa; 4 COM calls |
| 0x005835c0 | 1405 | ≈ ai_TradeSearchWindow (16 shared calls/strings, 1408 bytes in our link); 4 COM calls; strings "HANDEL\HANDEL_SUCHEN" |
| 0x00583b40 | 1224 | ≈ ai_AquariumSearchWindow (16 shared calls/strings, 1232 bytes in our link); 4 COM calls; strings "HANDEL\HANDEL_SUCHEN" |
| 0x005862b0 | 976 | ≈ ai_TavernDiceWindow (10 shared calls/strings, 2576 bytes in our link); 10 COM calls; strings "locations\wirtshaus\WSIntro" |
| 0x00586680 | 1591 | ≈ ai_TavernDiceWindow (12 shared calls/strings, 2576 bytes in our link); 3 COM calls; strings "locations\wirtshaus\WS" |
| 0x00586cc0 | 562 | ≈ ai_StammtischWindow (6 shared calls/strings, 576 bytes in our link); strings "locations\Wirtshaus\Stammtisch" |
| 0x00586f00 | 1152 | ≈ ai_StammtischJoinWindow (16 shared calls/strings, 1152 bytes in our link); 3 COM calls; strings "locations\Wirtshaus\Stammtisch"; "stammtisch join H-Plr" |
| 0x00587400 | 1007 | ≈ ai_DarkCornerMenu (10 shared calls/strings, 1008 bytes in our link); 5 COM calls; strings "locations\Wirtshaus\DUNKLEECKE" |
| 0x005877f0 | 1007 | ≈ ai_DarkCornerBuy (17 shared calls/strings, 1008 bytes in our link); 3 COM calls; strings "locations\Wirtshaus\DUNKLEECKE"; "buy dunkle ecke"; "$Z$NDiese Information steht nicht mehr zum verka" |
| 0x00587f40 | 236 | ≈ ai_DrawGoodsCell (3 shared calls/strings, 240 bytes in our link); calls _ftol |
| 0x00588030 | 963 | ≈ ai_CityInfoWindow (15 shared calls/strings, 976 bytes in our link); calls sprintf; strings "dummy_Kartentisch_RECHTS_UNTEN"; "ob_KARTENTISCH"; "Handel\Handel_Stadtinfo" |
| 0x00588840 | 734 | ≈ ai_MarketStandListener (30 shared calls/strings, 736 bytes in our link); strings "ob_MARKTSTAND_TISCHLER_SCHMIEDE"; "ob_MARKTSTAND_STEINMETZ_WIRT"; "ob_MARKTSTAND_PARFUM_KRAEUTER" |
| 0x00588b20 | 536 | ≈ ai_WineCellarWindow (8 shared calls/strings, 544 bytes in our link); 1 COM calls; strings "locations\wohnsitz\weinkeller" |
| 0x005891a0 | 1225 | ≈ ai_CreditListWindow (8 shared calls/strings, 1232 bytes in our link); strings "locations\geldleihe\geldleihe_kreditaufnehmen" |
| 0x00589670 | 585 | ≈ ai_BorrowerLoansWindow (5 shared calls/strings, 592 bytes in our link); 2 COM calls; strings "locations\geldleihe\geldleihe_kreditaufnehmen" |
| 0x005898c0 | 588 | ≈ ai_CreditReleaseWindow (12 shared calls/strings, 592 bytes in our link); 1 COM calls; strings "locations\geldleihe\geldleihe_KreditFreigabe" |
| 0x00589b10 | 948 | ≈ ai_CreditGiverWindow (7 shared calls/strings, 960 bytes in our link); 2 COM calls; strings "locations\geldleihe\geldleihe_KreditGeber" |
| 0x00589ed0 | 634 | ≈ ai_LayoutMarketGoodsList (size, 608 bytes in our link) |
| 0x0058a150 | 788 | ≈ ai_FillExchangeRows (7 shared calls/strings, 816 bytes in our link); 2 COM calls; strings "%I %s" |
| 0x0058a470 | 539 | ≈ ai_ShowExchangeRows (1 shared calls/strings, 608 bytes in our link) |
| 0x0058a6e0 | 2962 | ≈ ai_ExchangeWindow (20 shared calls/strings, 3024 bytes in our link); calls _ftol x5, _itoa x2; 5 COM calls; strings "locations\geldleihe\geldleihe_Wechsel"; "kredit" |
| 0x0058b280 | 311 | ≈ ai_ExchangeFeesWindow (6 shared calls/strings, 320 bytes in our link); 2 COM calls; strings "locations\geldleihe\geldleihe_WechselGebuehren" |
| 0x0058b3c0 | 463 | ≈ ai_MoneyMessengerWindow (7 shared calls/strings, 464 bytes in our link); calls _ftol; strings "locations\geldleihe\geldleihe_WechselGeldbote" |
| 0x0058b590 | 624 | ≈ ai_MoneyExchangeWindow (3 shared calls/strings, 1568 bytes in our link); 2 COM calls; strings "locations\geldleihe\geldleihe_Wechsel" |
| 0x0058b800 | 768 | ≈ ai_MoneyExchangeWindow (7 shared calls/strings, 1568 bytes in our link); calls _itoa x2 |
| 0x0058bb00 | 154 | ≈ ai_LayoutMarketGoodsList (1 shared calls/strings, 608 bytes in our link); 1 COM calls |
| 0x0058bba0 | 768 | ≈ ai_MoneyLenderInfoWindow (5 shared calls/strings, 784 bytes in our link); 4 COM calls; strings "locations\geldleihe\geldleihe_info" |

### lc|townwin

| address | size | what the bytes show |
|---|---:|---|
| 0x0058c3b0 | 1152 | ≈ ai_EnterBuilding (29 shared calls/strings, 2592 bytes in our link); 3 COM calls; strings "EigenesGebaeudeBetreten_s"; "FremdesGeschaeftBetreten_s" |
| 0x0058c830 | 1392 | ≈ ai_EnterBuilding (46 shared calls/strings, 2592 bytes in our link); strings "GebaeudeVerlassen_s" |
| 0x0058cda0 | 40 | - |
| 0x0058cdd0 | 1391 | ≈ ai_EnterOwnBuilding (27 shared calls/strings, 1488 bytes in our link) |
| 0x0058d340 | 32 | ≈ ai_PickNothing (size, 16 bytes in our link) |
| 0x0058d360 | 51 | - |
| 0x0058d3a0 | 1024 | ≈ ai_RunObjectRoom (24 shared calls/strings, 1424 bytes in our link) |
| 0x0058d7a0 | 272 | ≈ ai_CreateCityPoint (size, 256 bytes in our link) |
| 0x0058d8b0 | 122 | - |
| 0x0058d930 | 580 | ≈ ai_BuyBuildingWindow (10 shared calls/strings, 592 bytes in our link); 3 COM calls; strings "locations\Rathaus\Rathaus_Geb_Info" |

### townwin

| address | size | what the bytes show |
|---|---:|---|
| 0x0058ddd0 | 979 | ≈ ai_CitizenRightWindow (16 shared calls/strings, 992 bytes in our link); 6 COM calls; strings "Locations\Rathaus\Buergerrecht" |
| 0x0058e1b0 | 869 | ≈ ai_OfficeApplicantsWindow (13 shared calls/strings, 880 bytes in our link); strings "locations\rathaus\amtsbewerbung2" |
| 0x0058ef90 | 982 | ≈ ai_GuildLevel1Window (7 shared calls/strings, 1008 bytes in our link); 1 COM calls; strings "LOCATIONS\ZUNFTHAUS\LEVEL1" |
| 0x0058f370 | 314 | ≈ ai_GuildLevel3RequestCB (5 shared calls/strings, 320 bytes in our link); 2 COM calls; strings "LOCATIONS\ZUNFTHAUS\LEVEL3" |
| 0x0058f4b0 | 311 | ≈ ai_GuildLevel3RequestCB (5 shared calls/strings, 320 bytes in our link); strings "LOCATIONS\ZUNFTHAUS\LEVEL3" |
| 0x0058f5f0 | 311 | ≈ ai_GuildLevel3RequestCB (5 shared calls/strings, 320 bytes in our link); strings "LOCATIONS\ZUNFTHAUS\LEVEL3" |

### lcmap

| address | size | what the bytes show |
|---|---:|---|
| 0x00594c30 | 2962 | ≈ ai_BuildTownMap (8 shared calls/strings, 3056 bytes in our link); calls _ftol x11 |
| 0x005957d0 | 299 | ≈ ai_OpenTownMap (4 shared calls/strings, 320 bytes in our link); 1 COM calls; strings "Misc\Landkarte2" |
| 0x00595900 | 471 | ≈ ai_DragTownMap (2 shared calls/strings, 480 bytes in our link); calls _ftol x2 |
| 0x00595ae0 | 272 | ≈ ai_ScrollTownMap (size, 272 bytes in our link) |
| 0x00595bf0 | 1734 | ≈ ai_UpdateTownMap (2 shared calls/strings, 1568 bytes in our link); calls _ftol x2 |
| 0x005962c0 | 67 | ≈ ai_CloseMapWindow (size, 80 bytes in our link) |

### lcdom

| address | size | what the bytes show |
|---|---:|---|
| 0x00597f50 | 324 | ≈ ai_AskBonusAmount (5 shared calls/strings, 336 bytes in our link); 4 COM calls; strings "misc\Messagebox" |
| 0x005980a0 | 273 | ≈ ai_CreatePersonnelRow (size, 288 bytes in our link) |
| 0x005981c0 | 680 | ≈ ai_FillPersonnelRow (6 shared calls/strings, 704 bytes in our link); calls _ftol; strings "%i %s" |
| 0x005984e0 | 453 | ≈ ai_FillVacantPersonnelRow (3 shared calls/strings, 480 bytes in our link) |
| 0x005986b0 | 640 | ≈ ai_ShowBldCarts (14 shared calls/strings, 672 bytes in our link); strings "arbeiter_MANN"; "handwerker_MANN"; "handwerker2_MANN" |
| 0x00598930 | 459 | ≈ ai_UpdateBldCarts (3 shared calls/strings, 480 bytes in our link) |
| 0x00598b00 | 5499 | ≈ ai_PersonnelBook (54 shared calls/strings, 5520 bytes in our link); calls _ftol x4, _alloca_probe; 16 COM calls; strings "Buch\Personalbuch_4"; "Buch\Personalbuch_3"; "Buch\Personalbuch_2" |
| 0x0059a080 | 1088 | ≈ ai_MercenaryBook (23 shared calls/strings, 3824 bytes in our link); calls _alloca_probe; 1 COM calls; strings "Buch\Personalbuch_4"; "Buch\Personalbuch_3"; "Buch\Personalbuch_2" |
| 0x0059a4c0 | 2706 | ≈ ai_MercenaryBook (20 shared calls/strings, 3824 bytes in our link); calls _ftol x2; 5 COM calls; strings "pay_worker" |
| 0x0059af60 | 324 | ≈ ai_AskBonusAmount (5 shared calls/strings, 336 bytes in our link); 4 COM calls; strings "misc\Messagebox" |
| 0x0059b0b0 | 4297 | ≈ ai_HelperBook (45 shared calls/strings, 4336 bytes in our link); calls _ftol x2, _alloca_probe; 7 COM calls; strings "Buch\Personalbuch_4"; "Buch\Personalbuch_3"; "Buch\Personalbuch_2" |
| 0x0059c180 | 809 | ≈ ai_BuyCartWindow (14 shared calls/strings, 816 bytes in our link); calls _ftol x2; 4 COM calls; strings "Handel\Handel_Transport_neuer_Karren" |
| 0x0059d110 | 5952 | ≈ ai_TransportWindow (36 shared calls/strings, 11968 bytes in our link); calls _alloca_probe, sprintf; 2 COM calls; strings "panel\infopanel_marktstand"; "Handel\Handel_Transport"; "$Z%s" |
| 0x0059e850 | 160 | ≈ ai_InventoryPanel (1 shared calls/strings, 512 bytes in our link) |
| 0x0059e8f0 | 5836 | ≈ ai_TransportWindow (34 shared calls/strings, 11968 bytes in our link); calls _ftol x9; 3 COM calls; strings "RollenKurz_s_01" |
| 0x0059ffc0 | 64 | - |
| 0x005a0000 | 130 | ≈ ai_LoadTownMap (3 shared calls/strings, 240 bytes in our link); calls sprintf; strings "%sbmp\maps\%s.bmp" |
| 0x005a0090 | 904 | ≈ ai_MapPick (3 shared calls/strings, 944 bytes in our link); calls _alloca_probe |
| 0x005a05a0 | 1632 | ≈ ai_StorageWindow (16 shared calls/strings, 2688 bytes in our link); 2 COM calls; strings "Handel\Handel_Lageroptionen" |
| 0x005a0c00 | 1044 | ≈ ai_StorageWindow (11 shared calls/strings, 2688 bytes in our link); 1 COM calls |
| 0x005a1020 | 1056 | ≈ ai_TalentWindow (10 shared calls/strings, 1280 bytes in our link); calls _ftol; strings "Special\Talente" |
| 0x005a1440 | 197 | ≈ ai_TalentWindow (4 shared calls/strings, 1280 bytes in our link); 1 COM calls |
| 0x005a1510 | 1185 | ≈ ai_SabotageCallback (21 shared calls/strings, 1184 bytes in our link); calls _ftol; 1 COM calls; strings "misc\perga_rolle"; "sabotage" |
| 0x005a19c0 | 1110 | ≈ ai_EspionageAmountCB (17 shared calls/strings, 1120 bytes in our link); calls _ftol x2; 1 COM calls; strings "locations\wohnsitz\spy"; "spionage" |
| 0x005a1e20 | 1036 | ≈ ai_BeatingCallback (20 shared calls/strings, 1040 bytes in our link); calls _ftol; 2 COM calls; strings "misc\perga_rolle"; "beatup" |
| 0x005a2230 | 548 | ≈ ai_EvidenceDetailsWindow (8 shared calls/strings, 592 bytes in our link); strings "privillegien\Beweise_Details" |
| 0x005a2460 | 638 | ≈ ai_EvidenceBookWindow (10 shared calls/strings, 656 bytes in our link); strings "privillegien\Beweise_Sichten"; "%i (%i) %s" |
| 0x005a3550 | 890 | ≈ ai_NoticeBoardWindow (11 shared calls/strings, 912 bytes in our link); 4 COM calls; strings "misc\pamphlet_brett" |
| 0x005a38d0 | 1072 | ≈ ai_BardWindow (17 shared calls/strings, 1120 bytes in our link); calls sprintf x2; 2 COM calls; strings "special\barde"; "Gedichte_Announcement\%s.mp3"; "special\barde2" |
| 0x005a3d00 | 31 | ≈ ai_FreePicture (size, 32 bytes in our link) |
| 0x005a4d50 | 291 | ≈ ai_WithdrawSaleWindow (9 shared calls/strings, 304 bytes in our link); 2 COM calls; strings "Panel\Gebaeude_Verkaufen_pergament" |
| 0x005a4e80 | 1683 | ≈ ai_RoomUpgradeWindow (21 shared calls/strings, 1712 bytes in our link); calls _ftol x2; strings "Panel\Gebaeude_Raum_Erweitern"; "room_upgrade" |
| 0x005a5a10 | 586 | ≈ ai_BuyBuildingOfferWindow (13 shared calls/strings, 592 bytes in our link); calls _ftol x2; 1 COM calls; strings "Panel\Gebaeude_Verkaufen_pergament" |
| 0x005a5c60 | 1181 | ≈ ai_TechEffectsWindow (13 shared calls/strings, 1232 bytes in our link); calls _ftol; 3 COM calls; strings "techtree\auswirkungen"; "%s:"; "$Z$[%s$]$N%s" |
| 0x005a6100 | 591 | ≈ ai_FireFightingWindow (11 shared calls/strings, 592 bytes in our link); 2 COM calls; strings "Panel\Gebaeude_Brand_loeschen" |
| 0x005a7d90 | 240 | ≈ ai_GelageWindow (5 shared calls/strings, 656 bytes in our link); strings "special\gelage" |
| 0x005a7e80 | 414 | ≈ ai_GelageWindow (10 shared calls/strings, 656 bytes in our link); strings "party" |
| 0x005a8020 | 195 | ≈ ai_OpenInventoryWindow (1 shared calls/strings, 208 bytes in our link); 1 COM calls |
| 0x005a80f0 | 844 | ≈ ai_UpdateInventoryWindow (9 shared calls/strings, 880 bytes in our link); calls sprintf x2; strings "%s~ %li %s"; "%s~ %li Stück" |
| 0x005a87c0 | 647 | ≈ ai_UseGoodWindow (11 shared calls/strings, 656 bytes in our link); 2 COM calls; strings "panel\useobj" |
| 0x005a8a50 | 505 | ≈ ai_InventoryPanel (9 shared calls/strings, 512 bytes in our link); 2 COM calls; strings "panel\inventory_2" |
| 0x005a9190 | 1533 | ≈ ai_EquipWindow (21 shared calls/strings, 1536 bytes in our link); calls _itoa; 2 COM calls; strings "locations\diebesgilde\diebesgilde_equipment" |
| 0x005a9790 | 163 | ≈ ai_OpenTrainingRow (size, 176 bytes in our link) |
| 0x005a9840 | 1772 | ≈ ai_TrainingWindow (23 shared calls/strings, 1776 bytes in our link); 2 COM calls; strings "special\training"; "Training_SOLDAT"; "Training_DIEB" |
| 0x005a9f30 | 31 | ≈ ai_FreePicture (size, 32 bytes in our link) |
| 0x005a9f50 | 780 | ≈ ai_ChooseCoatOfArms (11 shared calls/strings, 784 bytes in our link); 4 COM calls; strings "misc\choosewappen" |
| 0x005aa260 | 675 | ≈ ai_OpenMoneyInfoPage (5 shared calls/strings, 688 bytes in our link); 1 COM calls; strings "Panel\geld_info_2" |

### lcdom|lcamt

| address | size | what the bytes show |
|---|---:|---|
| 0x005aa800 | 659 | ≈ ai_OpenMasterListPage (10 shared calls/strings, 688 bytes in our link); 1 COM calls; strings "panel\meister_liste_2"; "%s~ %s" |
| 0x005aaaa0 | 998 | ≈ ai_PlayerStatsPanel (14 shared calls/strings, 1008 bytes in our link); 3 COM calls; strings "Panel\player_stats" |

### lcamt

| address | size | what the bytes show |
|---|---:|---|
| 0x005aaef0 | 201 | ≈ ai_CentredText (size, 208 bytes in our link) |
| 0x005aafc0 | 86 | ≈ ai_RightAlignedText (size, 96 bytes in our link) |
| 0x005ab020 | 84 | ≈ ai_RightAlignedText (size, 96 bytes in our link) |
| 0x005ab080 | 226 | ≈ ai_ShowWindowRow (4 shared calls/strings, 224 bytes in our link); strings "$C$Z%s" |
| 0x005ab170 | 316 | ≈ ai_ShowLoanRows (3 shared calls/strings, 320 bytes in our link) |
| 0x005ab2b0 | 372 | ≈ ai_ShowBuildingRows (4 shared calls/strings, 368 bytes in our link); 2 COM calls |
| 0x005ab430 | 1384 | ≈ ai_ShowAmountRows (8 shared calls/strings, 1408 bytes in our link); calls _ftol; strings "%s %1N7"; "%1N5" |
| 0x005ab9a0 | 1610 | ≈ ai_ShowOfficeRows (10 shared calls/strings, 1648 bytes in our link); calls _ftol; strings "%s %1N7"; "%1N5"; "%1N7" |
| 0x005ac1d0 | 850 | ≈ ai_AmountRow (9 shared calls/strings, 880 bytes in our link); calls _ftol; 1 COM calls; strings "%s %1N7"; "%1N7"; "%1N5" |
| 0x005ac530 | 715 | ≈ ai_DrawAmountRow (2 shared calls/strings, 736 bytes in our link); calls _ftol |
| 0x005addb0 | 245 | ≈ ai_ShowFamilyTab (2 shared calls/strings, 256 bytes in our link) |
| 0x005adeb0 | 251 | ≈ ai_ShowFamilyTab (2 shared calls/strings, 256 bytes in our link) |
| 0x005adfb0 | 251 | ≈ ai_ShowFamilyTab (2 shared calls/strings, 256 bytes in our link) |
| 0x005ae0b0 | 251 | ≈ ai_ShowFamilyTab (2 shared calls/strings, 256 bytes in our link) |
| 0x005ae1b0 | 363 | ≈ ai_ShowWeddingTab (5 shared calls/strings, 368 bytes in our link); strings "%1N3" |
| 0x005ae320 | 245 | ≈ ai_ShowFamilyTab (2 shared calls/strings, 256 bytes in our link) |
| 0x005ae420 | 305 | ≈ ai_ShowCandidacyTab (3 shared calls/strings, 320 bytes in our link) |
| 0x005ae560 | 270 | ≈ ai_ShowFriendsTab (2 shared calls/strings, 272 bytes in our link) |
| 0x005ae730 | 1952 | ≈ ai_SpecialAmountWindow (6 shared calls/strings, 1984 bytes in our link); 5 COM calls; strings "special\amt3"; "ÿÿÿÿÐÎZ" |
| 0x005aeed0 | 964 | ≈ ai_AmountMenu (6 shared calls/strings, 976 bytes in our link); 3 COM calls; strings "special\amt1" |
| 0x005b07a0 | 356 | ≈ ai_ShowSettingGoods (1 shared calls/strings, 384 bytes in our link) |
| 0x005b0910 | 752 | ≈ ai_MasterLetterSettings (10 shared calls/strings, 1648 bytes in our link); 1 COM calls; strings "berufe\_meisterbrief_2" |
| 0x005b0c00 | 888 | ≈ ai_MasterLetterSettings (7 shared calls/strings, 1648 bytes in our link) |
| 0x005b1ec0 | 4389 | ≈ ai_FamilyTreeWindow (11 shared calls/strings, 4544 bytes in our link); 1 COM calls; strings "Special\Stammbaum"; "%1N7" |
| 0x005b2ff0 | 3295 | ≈ ai_CharInfoPanel (42 shared calls/strings, 3392 bytes in our link); calls _ftol; 8 COM calls; strings "panel\info_spieler"; "*%i.%i.%i"; "$3>$L%s$A$0>" |
| 0x005b4590 | 398 | ≈ ai_CourtshipConfirm (8 shared calls/strings, 400 bytes in our link); 2 COM calls; strings "privillegien\werbung2" |
| 0x005b4720 | 603 | ≈ ai_CourtshipListWindow (8 shared calls/strings, 608 bytes in our link); 2 COM calls; strings "privillegien\werbung1" |
| 0x005b55f0 | 1353 | ≈ ai_DrawStatisticsCharts (11 shared calls/strings, 1424 bytes in our link); calls _ftol x2; 5 COM calls; strings "%i%" |
| 0x005b5b40 | 998 | ≈ ai_CityStatsPanel (10 shared calls/strings, 1008 bytes in our link); calls _ftol x5; 1 COM calls; strings "panel\statistik_stadt" |
| 0x005b5f30 | 834 | ≈ ai_PlayerComparePanel (13 shared calls/strings, 848 bytes in our link); calls _ftol; 1 COM calls; strings "panel\pcompare4plus6"; "panel\pcompare8"; "%1N3" |
| 0x005b6280 | 1400 | ≈ ai_PrivilegesPanel (11 shared calls/strings, 1408 bytes in our link); 7 COM calls; strings "panel\privilegien" |
| 0x005b6b30 | 928 | ≈ ai_DivorceDialog (18 shared calls/strings, 928 bytes in our link); calls _ftol x3; 4 COM calls; strings "privillegien\scheidung" |
| 0x005b6ed0 | 696 | ≈ ai_BlackmailWindow (14 shared calls/strings, 704 bytes in our link); 2 COM calls; strings "privillegien\erpressung2" |
| 0x005b7190 | 1079 | ≈ ai_BlackmailBuildingListener (15 shared calls/strings, 1088 bytes in our link); 1 COM calls; strings "privillegien\erpressung"; "%i (%i) %s" |
| 0x005b75d0 | 696 | ≈ ai_BlackmailContactWindow (11 shared calls/strings, 704 bytes in our link); 3 COM calls; strings "misc\perga_rolle" |
| 0x005b84b0 | 590 | ≈ ai_MisappropriationWindow (14 shared calls/strings, 592 bytes in our link); calls _ftol; 5 COM calls; strings "privillegien\unterschlagung" |
| 0x005b8700 | 539 | ≈ ai_BewitchWindow (9 shared calls/strings, 544 bytes in our link); 2 COM calls; strings "privillegien\becircen" |

### lcamt|trialwin

| address | size | what the bytes show |
|---|---:|---|
| 0x005baf30 | 283 | ≈ ai_MiracleWindow (8 shared calls/strings, 288 bytes in our link); 2 COM calls; strings "privillegien\wunder" |
| 0x005bb050 | 1200 | ≈ ai_ChangeProfessionWindow (13 shared calls/strings, 1216 bytes in our link); calls sprintf; strings "privillegien\CHOOSEPROFESSION2" |

### trialwin

| address | size | what the bytes show |
|---|---:|---|
| 0x005bb7d0 | 723 | ≈ ai_AccuseWindow (9 shared calls/strings, 768 bytes in our link); 1 COM calls; strings "privillegien\Beweise_Details" |
| 0x005bbab0 | 770 | ≈ ai_AccusationWindow (12 shared calls/strings, 784 bytes in our link); strings "privillegien\Beweise_Sichten"; "%i (%i) %s" |
| 0x005bbdc0 | 770 | ≈ ai_AccusationWindow (12 shared calls/strings, 784 bytes in our link); strings "privillegien\Beweise_Sichten"; "%i (%i) %s" |

### trialwin|usegood

| address | size | what the bytes show |
|---|---:|---|
| 0x005bce80 | 637 | ≈ ai_ChooseProfessionWindow (7 shared calls/strings, 656 bytes in our link); calls _ftol; 1 COM calls; strings "privillegien\CHOOSEPROFESSION2" |
| 0x005bd100 | 802 | ≈ ai_UniversityWindow (8 shared calls/strings, 816 bytes in our link); 2 COM calls; strings "special\uni" |

### usegood

| address | size | what the bytes show |
|---|---:|---|
| 0x005be140 | 6 | - |

### menu

| address | size | what the bytes show |
|---|---:|---|
| 0x005c10d0 | 825 | ≈ ai_FilePickWindow (10 shared calls/strings, 864 bytes in our link); calls sprintf x2, _alloca_probe, _itoa; 1 COM calls; strings "menu\fileselector"; "%s\%s%s" |
| 0x005c1410 | 48 | - |
| 0x005c1440 | 430 | ≈ ai_MessageBox (13 shared calls/strings, 496 bytes in our link); 1 COM calls; strings "misc\Messagebox_Autosize"; "misc\Messagebox_BIG"; "misc\Messagebox_VERY_BIG" |
| 0x005c16a0 | 1462 | ≈ ai_FillSaveSlots (11 shared calls/strings, 1488 bytes in our link); calls sprintf x2; strings ".SAV"; "%i%c" |
| 0x005c1c60 | 551 | ≈ ai_LoadGameWindow (10 shared calls/strings, 560 bytes in our link); calls _alloca_probe, sprintf; 1 COM calls; strings "menu\loadgame_new"; "gamedata/saves"; "Gamedata\Saves\%s.SAV" |
| 0x005c1e90 | 513 | ≈ ai_JoinGameWindow (7 shared calls/strings, 528 bytes in our link); calls _alloca_probe; 1 COM calls; strings "menu\loadgame_new"; "gamedata/network" |
| 0x005c20a0 | 259 | ≈ ai_EditText (size, 272 bytes in our link); 2 COM calls |
| 0x005c21b0 | 823 | ≈ ai_SaveOptionWindow (15 shared calls/strings, 848 bytes in our link); calls sprintf x2, _alloca_probe; 1 COM calls; strings "menu\loadgame_new"; "gamedata/saves"; "Gamedata\Saves\%s.SAV" |
| 0x005c24f0 | 820 | ≈ ai_SaveNameWindow (14 shared calls/strings, 848 bytes in our link); calls _alloca_probe, sprintf; strings "menu\loadgame_new"; "gamedata/network"; "Gamedata\network\%s.SAV" |

### options

| address | size | what the bytes show |
|---|---:|---|
| 0x005c3a50 | 29 | not called directly |
| 0x005c3bb0 | 1265 | ≈ ai_OptionsGfxScreen (4 shared calls/strings, 1456 bytes in our link); calls _ftol x6; 4 COM calls; strings "menu\options_advance_gfx"; "$Z$[" |
| 0x005c40b0 | 1517 | ≈ ai_OptionsGfxScreen (7 shared calls/strings, 1456 bytes in our link); 4 COM calls; strings "menu\options_gfx"; "Gamma" |
| 0x005c5060 | 82 | ≈ ai_MenuButton (size, 96 bytes in our link) |
| 0x005c50c0 | 203 | ≈ ai_LeaveGameScreen (3 shared calls/strings, 224 bytes in our link); 1 COM calls; strings "BLACK" |
| 0x005c5190 | 210 | ≈ ai_LeaveGameScreen (3 shared calls/strings, 224 bytes in our link); 2 COM calls; strings "BLACK" |
| 0x005c5270 | 316 | 2 COM calls |

### pokerwin|shot

| address | size | what the bytes show |
|---|---:|---|
| 0x005c80b0 | 3391 | ≈ ai_PokerGame (17 shared calls/strings, 3520 bytes in our link); calls sprintf x5; strings "Misc\Messagebox" |
| 0x005c8df0 | 44 | - |
| 0x005c8e20 | 691 | ≈ ai_PokerSeatPanel (4 shared calls/strings, 800 bytes in our link); calls sprintf; strings "%s %s %s" |
| 0x005c90e0 | 2577 | ≈ ai_PokerWindow2 (4 shared calls/strings, 2816 bytes in our link); 1 COM calls; strings "Locations\zigeuner\poker2" |

### shot

| address | size | what the bytes show |
|---|---:|---|
| 0x005ca390 | 1318 | ≈ ai_StepShot (2 shared calls/strings, 1328 bytes in our link) |
| 0x005ca8c0 | 1318 | ≈ ai_StepShot (2 shared calls/strings, 1328 bytes in our link) |

