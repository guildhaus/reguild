/* d3_vec.c -- angle / vector / matrix helpers and the engine's axes: 0x4539b0..0x454780 (0x454780 is d3_mir.c's
   by codegen; 0x4539b0: d3_ShadeInit's literals end d3_light.c's .rdata, the axes start this unit's).
   Original file name unknown; the name is a guess. Names are ours.
   unit of rea 8cef7d5b (src/game/d3_vec.c); boundaries in decl/text.dcl */
#include <math.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "d3_vec.h"
#include "f3init.h"
#include "d3_engine.h"
#include "d3_fl.h"

/* 0x4539b0, out = a + (b - a) * t */

void d3_Lerp3(const D3VECTOR *a, const D3VECTOR *b, float t, D3VECTOR *out) {
  out->x = (b->x - a->x) * t + a->x;
  out->y = (b->y - a->y) * t + a->y;
  out->z = (b->z - a->z) * t + a->z;
}
/* 0x4539f0, signed angle around the y axis from a to b (xz plane) */

float d3_VecAngle(const D3VECTOR *a, D3VECTOR *b) {
  D3VECTOR4 va, vb, nb;
  float c[3];

  va.x = a->x;
  va.z = a->z;
  va.y =
      0.0f; /* dead store: ranks va.y before vb.y for VC6's operand order in the acos dot product (matching trick) */
  vb.y = 0.0f;
  va.y = 0.0f;
  vb.x = b->x;
  vb.z = b->z;
  d3_Normalize(&va.v);
  d3_Normalize(&vb.v);
  if (d3_VecEqual(&va.v, &vb.v, 1e-7f))
    return 0.0f;
  nb.x = -vb.x;
  nb.y = -vb.y;
  nb.z = -vb.z;
  if (d3_VecEqual(&va.v, &nb.v, 1e-7f))
    return -3.1415927f;
  c[0] = vb.z * va.y - va.z * vb.y;
  c[1] = vb.x * va.z - vb.z * va.x;
  c[2] = vb.y * va.x - va.y * vb.x;
  if (d3_YAxis.x * c[0] + d3_YAxis.y * c[1] + d3_YAxis.z * c[2] > 0.0f)
    /* the (float) cast on the first product orders the three products like the original (matching trick) */
    return -acos((float)(vb.z * va.z) + vb.y * va.y + vb.x * va.x);
  return acos((float)(vb.z * va.z) + vb.y * va.y + vb.x * va.x) - 6.2831855f;
}
/* 0x453b40, d3_VecAngle wrapped to [-pi, pi) */

float d3_VecAngle2(const D3VECTOR *a, D3VECTOR *b) {
  float r = d3_VecAngle(a, b);

  if (r < -3.1415927f)
    r += 6.2831855f;
  return r;
}
/* 0x453b70, rows 0..2 of m: right, up, forward (forward = normalized dir, up = (0,1,0) rolled by roll) */

void d3_MakeBasis(D3VECTOR *dir, float roll, D3MATRIX *m) {
  D3VECTOR4 u;
  float s, c, d, t;

  s = (float)sin(roll);
  u.z = d3_YAxis.z;
  c = (float)cos(roll);
  u.x = d3_YAxis.x * c - d3_YAxis.y * s;
  u.y = d3_YAxis.y * c + d3_YAxis.x * s;
  m->_31 = dir->x;
  m->_32 = dir->y;
  m->_33 = dir->z;
  d3_Normalize((D3VECTOR *)&m->_31);
  d = -(u.x * m->_31 + u.z * m->_33 + u.y * m->_32);
  m->_21 = d * m->_31 + u.x;
  m->_22 = d * m->_32 + u.y;
  m->_23 = d * m->_33 + u.z;
  if ((float)sqrt(m->_21 * m->_21 + m->_22 * m->_22 + m->_23 * m->_23) <
      1e-7f) {
    t = -m->_32;
    m->_21 = t * m->_31 + d3_YAxis.x;
    m->_22 = t * m->_32 + d3_YAxis.y;
    m->_23 = t * m->_33 + d3_YAxis.z;
    if ((float)sqrt(m->_22 * m->_22 + m->_21 * m->_21 + m->_23 * m->_23) <
        1e-7f) {
      t = -m->_33;
      m->_21 = t * m->_31 + d3_ZAxis.x;
      m->_22 = t * m->_32 + d3_ZAxis.y;
      m->_23 = t * m->_33 + d3_ZAxis.z;
      if ((float)sqrt(m->_22 * m->_22 + m->_21 * m->_21 + m->_23 * m->_23) <
          1e-7f) {
        d3_MatIdentity(m);
        return;
      }
    }
  }
  d3_Normalize((D3VECTOR *)&m->_21);
  m->_34 = 0.0f;
  m->_24 = 0.0f;
  m->_14 = 0.0f;
  m->_44 = 1.0f;
  m->_11 = (m->_22) * m->_33 - (m->_32) * m->_23;
  m->_12 = m->_31 * m->_23 - (m->_21) * m->_33;
  m->_13 = m->_21 * m->_32 - m->_31 * m->_22;
}

/* the engine's axes and origin, read-only (.rdata): 4-float vectors (D3VECTOR4, w = 0), 16 bytes each as the
   original's slots (0x5ebb74..0x5ebbb4, every fourth float 0); the code reads x, y, z only */
const D3VECTOR4 d3_ZAxis = {0.0f, 0.0f, 1.0f, 0.0f};  /* 0x5ebb74, (0, 0, 1) */
const D3VECTOR4 d3_XAxis = {1.0f, 0.0f, 0.0f, 0.0f};  /* 0x5ebb84, (1, 0, 0) */
const D3VECTOR4 d3_YAxis = {0.0f, 1.0f, 0.0f, 0.0f};  /* 0x5ebb94, (0, 1, 0) */
const D3VECTOR4 d3_Origin = {0.0f, 0.0f, 0.0f, 0.0f}; /* 0x5ebba4, (0, 0, 0) */
/* the zero rotation d3_CreateObject gets from gv.c / sv_t.c: 12 bytes (d3_MatToAngles' double literal follows at
   0x5ebbc0) */
const D3VECTOR d3_ZeroRot = {0.0f, 0.0f, 0.0f}; /* 0x5ebbb4, (0, 0, 0) */
