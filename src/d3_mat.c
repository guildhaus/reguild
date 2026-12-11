/* d3_mat: the functions 0x00453d60..0x00454780 of the original, split from d3_vec
   unit 0x00453d60..0x00454780, named by guess; boundaries in decl/text.dcl */
#include <math.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "d3_vec.h"
#include "d3_mat.h"
#include "f3init.h"
#include "d3_engine.h"
#include "d3_fl.h"

/* 0x453d60, ra = a mod 2pi, rb = b mod 2pi, then ra shifted by +-2pi to be the nearest to rb */

void d3_UnwrapAngles(const D3VECTOR *a, const D3VECTOR *b, D3VECTOR *ra,
                     D3VECTOR *rb) {
  int i;
  float x;
  float d;

  for (i = 0; i < 3; i++) {
    ra->e[i] = (float)fmod(a->e[i], 6.2831855f);
    x = (float)fmod(b->e[i], 6.2831855f);
    rb->e[i] = x;
    d = (float)fabs(x - ra->e[i]);
    if (d > fabs(x - (ra->e[i] + 6.2831855f))) {
      ra->e[i] = ra->e[i] + 6.2831855f;
    } else if (d > fabs(x - (ra->e[i] - 6.2831855f))) {
      ra->e[i] = ra->e[i] - 6.2831855f;
    }
  }
}
/* 0x453e20, cubic Hermite spline between p0 and p1 with tangents m0, m1 (missed by Ghidra) */

float d3_Hermite(float p0, float p1, float m0, float m1, float t) {
  float t2 = t * t, t3 = t2 * t;

  float r = p0 * (2.0f * t3 - 3.0f * t2 + 1.0f) + p1 * (3.0f * t2 - 2.0f * t3);

  r += m0 * (t3 - 2.0f * t2 + t);
  r += m1 * (t3 - t2);
  return r;
}
/* 0x453e80, all components within eps */

int d3_VecEqual(const D3VECTOR *a, const D3VECTOR *b, float eps) {
  if (fabs(b->x - a->x) <= eps && fabs(b->y - a->y) <= eps &&
      fabs(b->z - a->z) <= eps)
    return 1;
  return 0;
}
#ifndef DCP_TARGET_tl /* the TL has none of these three: its callers call D3DX8 (include/d3_vec.h) */
/* 0x453ee0, out = a * b for 4x3 affine matrices (row vectors) */

void d3_MatMul43(D3MATRIX *a, D3MATRIX *b, D3MATRIX *out) {
  out->_11 = a->_13 * b->_31 + a->_12 * b->_21 + a->_11 * b->_11;
  out->_12 = b->_32 * a->_13 + b->_12 * a->_11 + a->_12 * b->_22;
  out->_13 = b->_33 * a->_13 + b->_23 * a->_12 + b->_13 * a->_11;
  out->_14 = 0.0f;
  out->_21 = a->_22 * b->_21 + a->_23 * b->_31 + a->_21 * b->_11;
  out->_22 = b->_12 * a->_21 + b->_22 * a->_22 + b->_32 * a->_23;
  out->_23 = b->_33 * a->_23 + b->_23 * a->_22 + b->_13 * a->_21;
  out->_24 = 0.0f;
  out->_31 = a->_32 * b->_21 + a->_33 * b->_31 + a->_31 * b->_11;
  out->_32 = b->_12 * a->_31 + b->_22 * a->_32 + b->_32 * a->_33;
  out->_33 = b->_33 * a->_33 + b->_23 * a->_32 + b->_13 * a->_31;
  out->_34 = 0.0f;
  out->_41 = a->_42 * b->_21 + a->_43 * b->_31 + a->_41 * b->_11 + b->_41;
  out->_42 = b->_12 * a->_41 + b->_22 * a->_42 + b->_32 * a->_43 + b->_42;
  out->_43 = b->_33 * a->_43 + b->_23 * a->_42 + b->_13 * a->_41 + b->_43;
  out->_44 = 1.0f;
}
/* 0x454040, transpose */

void d3_MatTranspose(D3MATRIX *src, D3MATRIX *dst) {
  int i, j;

  for (i = 0; i < 4; i++)
    for (j = 0; j < 4; j++)
      ((float *)dst)[i * 4 + j] = ((float *)src)[j * 4 + i];
}
/* 0x454070, inverse of a 4x4 matrix (cofactor expansion; falls back to the transpose when |det| < 1e-7).
   Each m[k] is spelled either m[k] or src->_ij: the spelling changes VC6's operand order of the products
   (matching trick, found by search; no meaning). */

void d3_MatInverse(D3MATRIX *src, D3MATRIX *dst) {
#define E(i, j) (src->_##i##j)
#define DET2(a, b, c, d) ((a) * (d) - (b) * (c))
#define DET3(a1, a2, a3, b1, b2, b3, c1, c2, c3)                               \
  (a1 * DET2(b2, b3, c2, c3) - b1 * DET2(a2, a3, c2, c3) +                     \
   c1 * DET2(a2, a3, b2, b3))
  float det;

  det = E(1, 1) * DET3(E(2, 2), E(2, 3), E(2, 4), E(3, 2), E(3, 3), E(3, 4),
                       E(4, 2), E(4, 3), E(4, 4)) -
        E(2, 1) * DET3(E(1, 2), E(1, 3), E(1, 4), E(3, 2), E(3, 3), E(3, 4),
                       E(4, 2), E(4, 3), E(4, 4)) +
        E(3, 1) * DET3(E(1, 2), E(1, 3), E(1, 4), E(2, 2), E(2, 3), E(2, 4),
                       E(4, 2), E(4, 3), E(4, 4)) -
        E(4, 1) * DET3(E(1, 2), E(1, 3), E(1, 4), E(2, 2), E(2, 3), E(2, 4),
                       E(3, 2), E(3, 3), E(3, 4));
  if (fabs(det) < 1e-07f) {
    d3_MatTranspose(src, dst);
    return;
  }
  det = 1.0f / det;
  dst->_11 = DET3(E(2, 2), E(2, 3), E(2, 4), E(3, 2), E(3, 3), E(3, 4), E(4, 2),
                  E(4, 3), E(4, 4)) *
             det;
  dst->_12 = -DET3(E(1, 2), E(1, 3), E(1, 4), E(3, 2), E(3, 3), E(3, 4),
                   E(4, 2), E(4, 3), E(4, 4)) *
             det;
  dst->_13 = DET3(E(1, 2), E(1, 3), E(1, 4), E(2, 2), E(2, 3), E(2, 4), E(4, 2),
                  E(4, 3), E(4, 4)) *
             det;
  dst->_14 = -DET3(E(1, 2), E(1, 3), E(1, 4), E(2, 2), E(2, 3), E(2, 4),
                   E(3, 2), E(3, 3), E(3, 4)) *
             det;
  dst->_21 = -DET3(E(2, 1), E(2, 3), E(2, 4), E(3, 1), E(3, 3), E(3, 4),
                   E(4, 1), E(4, 3), E(4, 4)) *
             det;
  dst->_22 = DET3(E(1, 1), E(1, 3), E(1, 4), E(3, 1), E(3, 3), E(3, 4), E(4, 1),
                  E(4, 3), E(4, 4)) *
             det;
  dst->_23 = -DET3(E(1, 1), E(1, 3), E(1, 4), E(2, 1), E(2, 3), E(2, 4),
                   E(4, 1), E(4, 3), E(4, 4)) *
             det;
  dst->_24 = DET3(E(1, 1), E(1, 3), E(1, 4), E(2, 1), E(2, 3), E(2, 4), E(3, 1),
                  E(3, 3), E(3, 4)) *
             det;
  dst->_31 = DET3(E(2, 1), E(2, 2), E(2, 4), E(3, 1), E(3, 2), E(3, 4), E(4, 1),
                  E(4, 2), E(4, 4)) *
             det;
  dst->_32 = -DET3(E(1, 1), E(1, 2), E(1, 4), E(3, 1), E(3, 2), E(3, 4),
                   E(4, 1), E(4, 2), E(4, 4)) *
             det;
  dst->_33 = DET3(E(1, 1), E(1, 2), E(1, 4), E(2, 1), E(2, 2), E(2, 4), E(4, 1),
                  E(4, 2), E(4, 4)) *
             det;
  dst->_34 = -DET3(E(1, 1), E(1, 2), E(1, 4), E(2, 1), E(2, 2), E(2, 4),
                   E(3, 1), E(3, 2), E(3, 4)) *
             det;
  dst->_41 = -DET3(E(2, 1), E(2, 2), E(2, 3), E(3, 1), E(3, 2), E(3, 3),
                   E(4, 1), E(4, 2), E(4, 3)) *
             det;
  dst->_42 = DET3(E(1, 1), E(1, 2), E(1, 3), E(3, 1), E(3, 2), E(3, 3), E(4, 1),
                  E(4, 2), E(4, 3)) *
             det;
  dst->_43 = -DET3(E(1, 1), E(1, 2), E(1, 3), E(2, 1), E(2, 2), E(2, 3),
                   E(4, 1), E(4, 2), E(4, 3)) *
             det;
  dst->_44 = DET3(E(1, 1), E(1, 2), E(1, 3), E(2, 1), E(2, 2), E(2, 3), E(3, 1),
                  E(3, 2), E(3, 3)) *
             det;
#undef E
#undef DET2
#undef DET3
}
#endif
/* 0x454510, identity */

#ifndef DCP_TARGET_tl /* the TL's d3_MatIdentity is inline (include/d3_vec.h) */
void d3_MatIdentity(D3MATRIX *m) {
  D3_ZERO_AT(m, sizeof(D3MATRIX));
  m->_44 = 1.0f;
  m->_33 = 1.0f;
  m->_22 = 1.0f;
  m->_11 = 1.0f;
}
#endif
/* 0x454560, scales v to unit length in place; a zero vector is left as the zero vector */

void d3_Normalize(D3VECTOR *v) {
  float l = (float)sqrt(v->z * v->z + v->y * v->y + v->x * v->x);

  if (l != 0.0f) {
    l = 1.0f / l;
    v->x = l * v->x;
    v->y = l * v->y;
    v->z = l * v->z;
  } else {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
  }
}
/* 0x4545c0, angles to matrix */

void d3_MatFromAngles(const D3VECTOR *v, D3MATRIX *m) {
  double sx = sin(v->x), sy = sin(v->y), sz = sin(v->z);
  float cx = (float)cos(v->x), cy = (float)cos(v->y), t;
  double cz = cos(v->z), a;

  a = cz * sy;
  t = (float)(sz * sy);
  m->_34 = 0.0f;
  m->_24 = 0.0f;
  m->_14 = 0.0f;
  m->_43 = 0.0f;
  m->_42 = 0.0f;
  m->_41 = 0.0f;
  m->_44 = 1.0f;
  /* the (float) casts on cz here and on a in _13 set VC6's operand order of the mixed products (matching trick) */
  m->_11 = (float)((float)cz * cy);
  m->_12 = (float)(a * sx - cx * sz);
  m->_13 = (float)((float)a * cx + sz * sx);
  m->_21 = (float)(cy * sz);
  m->_22 = (float)(t * sx + cx * cz);
  m->_23 = (float)(t * cx - cz * sx);
  m->_31 = (float)-sy;
  m->_32 = (float)(cy * sx);
  m->_33 = cy * cx;
}
/* 0x454690, matrix rows to angles */

void d3_MatToAngles(const D3MATRIX *m, D3VECTOR *angles) {
  double l = sqrt((double)m->_21 * m->_21 + (double)m->_11 * m->_11);

  if (l > 1.9073486328125e-06) {
    angles->x = (float)atan2(m->_32, m->_33);
    angles->y = (float)atan2(-m->_31, l);
    angles->z = (float)atan2(m->_21, m->_11);
  } else {
    angles->x = (float)atan2(-m->_23, m->_22);
    angles->y = (float)atan2(-m->_31, l);
    angles->z = 0.0f;
  }
}
/* 0x454700, normal of the triangle a, b, c */

void d3_TriNormal(const D3VECTOR *a, const D3VECTOR *b, const D3VECTOR *c,
                  D3VECTOR *n) {
  D3VECTOR4 u, v;

  u.x = b->x - a->x;
  u.y = b->y - a->y;
  u.z = b->z - a->z;
  v.x = c->x - a->x;
  v.y = c->y - a->y;
  v.z = c->z - a->z;
  n->x = v.z * u.y - v.y * u.z;
  n->y = v.x * u.z - v.z * u.x;
  n->z = v.y * u.x - v.x * u.y;
  d3_Normalize(n);
}
