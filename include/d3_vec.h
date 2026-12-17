struct D3VECTOR;
struct D3VECTOR4;
/* d3_vec.h -- vector / angle helpers and the light budget (0x453920..0x454890), see d3_vec.c.
   Names are ours. */
#ifndef UNK_453920_H
#define UNK_453920_H
#include "d3.h" /* the D3 records and typedefs this header names */

extern const D3VECTOR4 d3_ZAxis;  /* 0x5ebb74, (0, 0, 1) */
extern const D3VECTOR4 d3_XAxis;  /* 0x5ebb84, (1, 0, 0) */
extern const D3VECTOR4 d3_YAxis;  /* 0x5ebb94, (0, 1, 0) */
extern const D3VECTOR4 d3_Origin; /* 0x5ebba4, (0, 0, 0) */
extern const D3VECTOR d3_ZeroRot; /* 0x5ebbb4, (0, 0, 0), the zero rotation */

void d3_ShadeInit(unsigned int visible_budget,
                  unsigned int culled_budget); /* 0x453920 */
void d3_ShadeReset(void);                      /* 0x453990 */
void d3_Lerp3(const D3VECTOR *a, const D3VECTOR *b, float t,
              D3VECTOR *out);                              /* 0x4539b0 */
float d3_VecAngle(const D3VECTOR *a, D3VECTOR *b);         /* 0x4539f0 */
float d3_VecAngle2(const D3VECTOR *a, D3VECTOR *b);        /* 0x453b40 */
void d3_MakeBasis(D3VECTOR *dir, float roll, D3MATRIX *m); /* 0x453b70 */
void d3_UnwrapAngles(const D3VECTOR *a, const D3VECTOR *b, D3VECTOR *ra,
                     D3VECTOR *rb); /* 0x453d60 */
float d3_Hermite(float p0, float p1, float m0, float m1,
                 float t); /* 0x453e20 */
int d3_VecEqual(const struct D3VECTOR *a, const struct D3VECTOR *b,
                float eps);                                /* 0x453e80 */
#ifndef REGUILD_TARGET_tl
void d3_MatMul43(D3MATRIX *a, D3MATRIX *b, D3MATRIX *out); /* 0x453ee0 */

void d3_MatTranspose(D3MATRIX *src, D3MATRIX *dst); /* 0x454040, transpose */
void d3_MatInverse(D3MATRIX *src, D3MATRIX *dst);   /* 0x454070, inverse */
#else
/* The TL has no d3_MatMul43 / d3_MatTranspose / d3_MatInverse (d3_mat's code tl:0x4473c0..0x4476a0): its callers
   call D3DX8's D3DXMatrixMultiply / Transpose / Inverse (d3_WorldToParent tl: Inverse with a null determinant, then
   Transpose and Multiply; their dispatchers are named so in the TL's address table). The prototypes as the DirectX 8.1 SDK's d3dx8math.h
   has them, with D3MATRIX for D3DXMATRIX (the SDK header does not compile beside the DX 6.1 d3d.h, see
   d3_MatIdentity below). Ours: the exe's names stay at the call sites as macros with the exe's argument order.
   Declarations: these three stand for the exe's three (17 each way, k = 0: D3DXMatrixTranspose's parameters are
   unnamed for that; declscan here held everything byte only at k = 0 of -6 .. +11, he_ReleaseEvents aside, an ICF
   item); d3_pose.h drops its redeclaration of d3_MatMul43. */
#ifndef __D3DX8MATH_H__ /* a unit on <d3dx8.h> has the SDK's */
D3MATRIX *__stdcall D3DXMatrixMultiply(D3MATRIX *pOut, const D3MATRIX *pM1, const D3MATRIX *pM2);
D3MATRIX *__stdcall D3DXMatrixTranspose(D3MATRIX *, const D3MATRIX *);
D3MATRIX *__stdcall D3DXMatrixInverse(D3MATRIX *pOut, float *pDeterminant, const D3MATRIX *pM);
#define d3_MatMul43(a, b, out) D3DXMatrixMultiply(out, a, b)
#define d3_MatTranspose(src, dst) D3DXMatrixTranspose(dst, src)
#define d3_MatInverse(src, dst) D3DXMatrixInverse(dst, 0, src)
#else
#define d3_MatMul43(a, b, out) D3DXMatrixMultiply((D3DXMATRIX *)(out), (D3DXMATRIX *)(a), (D3DXMATRIX *)(b))
#define d3_MatTranspose(src, dst) D3DXMatrixTranspose((D3DXMATRIX *)(dst), (D3DXMATRIX *)(src))
#define d3_MatInverse(src, dst) D3DXMatrixInverse((D3DXMATRIX *)(dst), 0, (D3DXMATRIX *)(src))
#endif
#endif
#ifndef REGUILD_TARGET_tl
void d3_MatIdentity(D3MATRIX *m);                   /* 0x454510, identity */
#else
/* The TL has no d3_MatIdentity function (d3_mat's code tl:0x4473c0..0x4476a0 lacks it, as d3_MatMul43,
   d3_MatTranspose and d3_MatInverse): its callers write the identity inline in D3DXMatrixIdentity's order
   (d3_MakeBasis tl:0x4470e0 +0x187: _43 .. _12 = 0 right to left, then _44, _33, _22, _11 = 1), the DirectX 8.1
   SDK's d3dx8math.inl inline. The SDK header does not compile beside the DX 6.1 d3d.h, hence its body here. */
static __inline D3MATRIX *d3_MatIdentity(D3MATRIX *pOut) {
  pOut->_12 = pOut->_13 = pOut->_14 = pOut->_21 = pOut->_23 = pOut->_24 = pOut->_31 = pOut->_32 = pOut->_34 =
      pOut->_41 = pOut->_42 = pOut->_43 = 0.0f;
  pOut->_11 = pOut->_22 = pOut->_33 = pOut->_44 = 1.0f;
  return pOut;
}
#endif
void d3_MatFromAngles(const D3VECTOR *v,
                      D3MATRIX *m); /* 0x4545c0, angles to matrix */
void d3_MatToAngles(const D3MATRIX *m,
                    D3VECTOR *angles); /* 0x454690, matrix rows to angles */
void d3_TriNormal(const struct D3VECTOR *a, const struct D3VECTOR *b,
                  const struct D3VECTOR *c,
                  struct D3VECTOR *n); /* 0x454700, face normal */
#endif
