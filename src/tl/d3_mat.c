/* d3_mat.c (GildeGold_TL.exe) -- the TL's d3_mat (the matrices, on D3DX): src/d3_mat.c's TL form (notes/build-reasons.md, Target tl, units).
   The description below is the exe file's; addresses are the exe's unless marked tl:. */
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
/* the TL has none of these three: its callers call D3DX8 (include/d3_vec.h) */
/* 0x454510, identity */

/* the TL's d3_MatIdentity is inline (include/d3_vec.h) */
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
