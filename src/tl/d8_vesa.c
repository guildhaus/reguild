/* d8_vesa.c -- the TL's display layer (GildeGold_TL.exe), the Direct3D 8 counterpart of dd_vesa.c. The name is the
   image's own: "Too many lines in dd_Line(): Increase dd_MAX_LINES in d8_vesa.c!" (tl:0x622778) and the module
   tag "d8_vesa" (tl:0x6226f4) beside "d8_resource.dll", "d8_Mode", "d8_Guid" in the place of dd_vesa's .data
   (after d3_snd's, before err's). Its code is tl:0x4176d0..0x419970 (between d3_snd and qnt); it calls
   Direct3DCreate8 (tl:0x4180d4, through the d3d8 thunk 0x5cb2f6) and keeps dd_vesa's dd_GuidToString unchanged
   (tl:0x418f20).

   STUB, to be matched: this file is not a reconstruction yet. So that the TL links, it compiles dd_vesa.c as it
   is (the symbols the other units call) and adds d8_LibraryRefs, a table that keeps the library functions the
   TL's game code calls (Direct3DCreate8 and D3DX8, each found at its call in the image below) in the link, so
   that LINK loads the D3DX8 and CRT members the TL holds and our map names them. Both go when d8_vesa is
   matched: the table's declarations are not the SDK's prototypes, only their decorated names. */
#include "../dd_vesa.c"

/* stub declarations: the argument bytes give the __stdcall names (_name@N) the image's calls resolve to */
#define D8_REF(name, args) extern void __stdcall name args;
#define D8_REFS(X)                                                                                                    \
  X(Direct3DCreate8, (int))                                       /* tl:0x4180d4 -> thunk 0x5cb2f6 */                 \
  X(D3DXMatrixPerspectiveFovLH, (int, int, int, int, int))        /* -> 0x5ccd63 */                                   \
  X(D3DXMatrixOrthoOffCenterLH, (int, int, int, int, int, int, int)) /* -> 0x5ccdf7 */                                \
  X(D3DXCreateRenderToSurface, (int, int, int, int, int, int, int)) /* -> 0x5ceb8f */                                 \
  X(D3DXCreateFont, (int, int, int))                              /* -> 0x5cec0b */                                   \
  X(D3DXWeldVertices, (int, int, int, int, int, int))             /* -> 0x5d0ddf */                                   \
  X(D3DXCreateMeshFVF, (int, int, int, int, int, int))            /* -> 0x5d6f62 */                                   \
  X(D3DXCreateTexture, (int, int, int, int, int, int, int, int))  /* -> 0x5d9136 */                                   \
  X(D3DXLoadSurfaceFromSurface, (int, int, int, int, int, int, int, int)) /* -> 0x5d919c */                           \
  X(D3DXFilterTexture, (int, int, int, int))                      /* -> 0x5d93c8 */                                   \
  X(D3DXCreateTextureFromFileInMemoryEx, (int, int, int, int, int, int, int, int, int, int, int, int, int, int, int)) \
  X(D3DXSaveSurfaceToFileA, (int, int, int, int, int))            /* -> 0x5d8cf1 (or D3DXSaveVolumeToFileA) */        \
  X(D3DXVec3TransformCoord, (int, int, int))                      /* the fast-table thunks: g_D3DXFastTable 0x657140 */ \
  X(D3DXVec3TransformNormal, (int, int, int))                                                                         \
  X(D3DXVec3Project, (int, int, int, int, int, int))                                                                  \
  X(D3DXMatrixMultiply, (int, int, int))                                                                              \
  X(D3DXMatrixTranspose, (int, int))                                                                                  \
  X(D3DXMatrixInverse, (int, int, int))                                                                               \
  X(D3DXMatrixTranslation, (int, int, int, int))                                                                      \
  X(D3DXMatrixRotationX, (int, int))                                                                                  \
  X(D3DXMatrixShadow, (int, int, int))                                                                                \
  X(D3DXMatrixReflect, (int, int))                                                                                    \
  X(D3DXPlaneNormalize, (int, int))                                                                                   \
  X(D3DXPlaneFromPointNormal, (int, int, int))                                                                        \
  X(D3DXPlaneFromPoints, (int, int, int, int))                                                                        \
  X(D3DXPlaneTransform, (int, int, int))
D8_REFS(D8_REF)
#define D8_PTR(name, args) (void *)name,
void *d8_LibraryRefs[] = {D8_REFS(D8_PTR) 0}; /* STUB (see above): not in the image */
