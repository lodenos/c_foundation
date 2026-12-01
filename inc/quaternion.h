#ifndef QUATERNION_H
#define QUATERNION_H

#include "type.h"

typedef struct h32_s h32_t;
typedef struct h64_s h64_t;

struct [[gnu::aligned(16)]] h32_s {
  f32_t r;
  f32_t i;
  f32_t j;
  f32_t k;
};

struct [[gnu::aligned(32)]] h64_s {
  f64_t r;
  f64_t i;
  f64_t j;
  f64_t k;
};

// INFO: -> absolute value | modulus

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f32_t h32_abs(h32_t const q) {
  f32_t abs_2 = q.k * q.k;
  abs_2 = __builtin_fmaf(q.j, q.j, abs_2);
  abs_2 = __builtin_fmaf(q.i, q.i, abs_2);
  abs_2 = __builtin_fmaf(q.r, q.r, abs_2);

  return __builtin_sqrt(abs_2);
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f64_t h64_abs(h64_t const q) {
  f64_t abs_2 = q.k * q.k;
  abs_2 = __builtin_fma(q.j, q.j, abs_2);
  abs_2 = __builtin_fma(q.i, q.i, abs_2);
  abs_2 = __builtin_fma(q.r, q.r, abs_2);

  return __builtin_sqrt(abs_2);
}

// INFO: ->

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline f32_t h32_im_abs(h32_t const q) {
  f32_t acc = q.k * q.k;
  acc = __builtin_fmaf(q.j, q.j, acc);
  acc = __builtin_fmaf(q.i, q.i, acc);

  return __builtin_sqrtf(acc);
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline f64_t h64_im_abs(h64_t const q) {
  f64_t acc = q.k * q.k;
  acc = __builtin_fma(q.j, q.j, acc);
  acc = __builtin_fma(q.i, q.i, acc);

  return __builtin_sqrt(acc);
}

// INFO: -> absolute squared | squared modulus

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f32_t h32_abs_2(h32_t const q) {
  f32_t abs_2 = q.k * q.k;
  abs_2 = __builtin_fmaf(q.j, q.j, abs_2);
  abs_2 = __builtin_fmaf(q.i, q.i, abs_2);
  abs_2 = __builtin_fmaf(q.r, q.r, abs_2);

  return abs_2;
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f64_t h64_abs_2(h64_t const q) {
  f64_t abs_2 = q.k * q.k;
  abs_2 = __builtin_fma(q.j, q.j, abs_2);
  abs_2 = __builtin_fma(q.i, q.i, abs_2);
  abs_2 = __builtin_fma(q.r, q.r, abs_2);

  return abs_2;
}

// INFO: ->

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f32_t h32_im_abs_2(h32_t const q) {
  f32_t acc = q.k * q.k;
  acc = __builtin_fmaf(q.j, q.j, acc);
  acc = __builtin_fmaf(q.i, q.i, acc);

  return acc;
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f64_t h64_im_abs_2(h64_t const q) {
  f64_t acc = q.k * q.k;
  acc = __builtin_fma(q.j, q.j, acc);
  acc = __builtin_fma(q.i, q.i, acc);

  return acc;
}

// INFO: -> argument

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline f32_t h32_arg(h32_t const q) {
  f32_t abs_2 = q.k * q.k;
  abs_2 = __builtin_fmaf(q.j, q.j, abs_2);
  abs_2 = __builtin_fmaf(q.i, q.i, abs_2);

  return __builtin_atan2f(__builtin_sqrtf(abs_2), q.r);
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline f64_t h64_arg(h64_t const q) {
  f64_t abs_2 = q.k * q.k;
  abs_2 = __builtin_fma(q.j, q.j, abs_2);
  abs_2 = __builtin_fma(q.i, q.i, abs_2);

  return __builtin_atan2(__builtin_sqrt(abs_2), q.r);
}

// INFO: -> addition with a quaternion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_add(h32_t const q, h32_t const p) {
  return (h32_t){
    .r = q.r + p.r,
    .i = q.i + p.i,
    .j = q.j + p.j,
    .k = q.k + p.k,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_add(h64_t const q, h64_t const p) {
  return (h64_t){
    .r = q.r + p.r,
    .i = q.i + p.i,
    .j = q.j + p.j,
    .k = q.k + p.k,
  };
}

// INFO: -> addition with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_add_s(h32_t const q, f32_t const s) {
  return (h32_t){
    .r = q.r + s,
    .i = q.i,
    .j = q.j,
    .k = q.k,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_add_s(h64_t const q, f64_t const s) {
  return (h64_t){
    .r = q.r + s,
    .i = q.i,
    .j = q.j,
    .k = q.k,
  };
}

// INFO: -> conjugate

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_conj(h32_t const q) {
  return (h32_t){
    .r = q.r,
    .i = -q.i,
    .j = -q.j,
    .k = -q.k,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_conj(h64_t const q) {
  return (h64_t){
    .r = q.r,
    .i = -q.i,
    .j = -q.j,
    .k = -q.k,
  };
}

// INFO: -> division with a quaternion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_ldiv(h32_t const q, h32_t const p) {
  f32_t n = p.k * p.k;
  n = __builtin_fmaf(p.j, p.j, n);
  n = __builtin_fmaf(p.i, p.i, n);
  n = __builtin_fmaf(p.r, p.r, n);
  f32_t r = q.k * p.k;
  r = __builtin_fmaf(q.j, p.j, r);
  r = __builtin_fmaf(q.i, p.i, r);
  r = __builtin_fmaf(q.r, p.r, r);
  f32_t i = -(q.k * p.j);
  i = __builtin_fmaf(q.j, p.k, i);
  i = __builtin_fmaf(q.i, p.r, i);
  i = __builtin_fmaf(-q.r, p.i, i);
  f32_t j = q.k * p.i;
  j = __builtin_fmaf(q.j, p.r, j);
  j = __builtin_fmaf(-q.i, p.k, j);
  j = __builtin_fmaf(-q.r, p.j, j);
  f32_t k = q.k * p.r;
  k = __builtin_fmaf(-q.j, p.i, k);
  k = __builtin_fmaf(q.i, p.j, k);
  k = __builtin_fmaf(-q.r, p.k, k);
  f32_t const inv = 1.0f / n;

  return (h32_t){
    .r = r * inv,
    .i = i * inv,
    .j = j * inv,
    .k = k * inv,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_rdiv(h32_t const q, h32_t const p) {
  f32_t n = p.k * p.k;
  n = __builtin_fmaf(p.j, p.j, n);
  n = __builtin_fmaf(p.i, p.i, n);
  n = __builtin_fmaf(p.r, p.r, n);
  f32_t r = q.k * p.k;
  r = __builtin_fmaf(q.j, p.j, r);
  r = __builtin_fmaf(q.i, p.i, r);
  r = __builtin_fmaf(q.r, p.r, r);
  f32_t i = q.k * p.j;
  i = __builtin_fmaf(-q.j, p.k, i);
  i = __builtin_fmaf(q.i, p.r, i);
  i = __builtin_fmaf(-q.r, p.i, i);
  f32_t j = -(q.k * p.i);
  j = __builtin_fmaf(q.j, p.r, j);
  j = __builtin_fmaf(q.i, p.k, j);
  j = __builtin_fmaf(-q.r, p.j, j);
  f32_t k = q.k * p.r;
  k = __builtin_fmaf(q.j, p.i, k);
  k = __builtin_fmaf(-q.i, p.j, k);
  k = __builtin_fmaf(-q.r, p.k, k);
  f32_t const inv = 1.0f / n;

  return (h32_t){
    .r = r * inv,
    .i = i * inv,
    .j = j * inv,
    .k = k * inv,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_ldiv(h64_t const q, h64_t const p) {
  f64_t n = p.k * p.k;
  n = __builtin_fma(p.j, p.j, n);
  n = __builtin_fma(p.i, p.i, n);
  n = __builtin_fma(p.r, p.r, n);
  f64_t r = q.k * p.k;
  r = __builtin_fma(q.j, p.j, r);
  r = __builtin_fma(q.i, p.i, r);
  r = __builtin_fma(q.r, p.r, r);
  f64_t i = -(q.k * p.j);
  i = __builtin_fma(q.j, p.k, i);
  i = __builtin_fma(q.i, p.r, i);
  i = __builtin_fma(-q.r, p.i, i);
  f64_t j = q.k * p.i;
  j = __builtin_fma(q.j, p.r, j);
  j = __builtin_fma(-q.i, p.k, j);
  j = __builtin_fma(-q.r, p.j, j);
  f64_t k = q.k * p.r;
  k = __builtin_fma(-q.j, p.i, k);
  k = __builtin_fma(q.i, p.j, k);
  k = __builtin_fma(-q.r, p.k, k);
  f64_t const inv = 1.0 / n;

  return (h64_t){
    .r = r * inv,
    .i = i * inv,
    .j = j * inv,
    .k = k * inv,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_rdiv(h64_t const q, h64_t const p) {
  f64_t n = p.k * p.k;
  n = __builtin_fma(p.j, p.j, n);
  n = __builtin_fma(p.i, p.i, n);
  n = __builtin_fma(p.r, p.r, n);
  f64_t r = q.k * p.k;
  r = __builtin_fma(q.j, p.j, r);
  r = __builtin_fma(q.i, p.i, r);
  r = __builtin_fma(q.r, p.r, r);
  f64_t i = q.k * p.j;
  i = __builtin_fma(-q.j, p.k, i);
  i = __builtin_fma(q.i, p.r, i);
  i = __builtin_fma(-q.r, p.i, i);
  f64_t j = -(q.k * p.i);
  j = __builtin_fma(q.j, p.r, j);
  j = __builtin_fma(q.i, p.k, j);
  j = __builtin_fma(-q.r, p.j, j);
  f64_t k = q.k * p.r;
  k = __builtin_fma(q.j, p.i, k);
  k = __builtin_fma(-q.i, p.j, k);
  k = __builtin_fma(-q.r, p.k, k);
  f64_t const inv = 1.0 / n;

  return (h64_t){
    .r = r * inv,
    .i = i * inv,
    .j = j * inv,
    .k = k * inv,
  };
}

// INFO: -> exponential

// INFO: -> multiplication with a quaternion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_mul(h32_t const q, h32_t const p) {
  f32_t const r0 = __builtin_fmaf(q.r, p.r, -(q.i * p.i));
  f32_t const r1 = __builtin_fmaf(q.j, p.j, q.k * p.k);
  f32_t const i0 = __builtin_fmaf(q.r, p.i, q.i * p.r);
  f32_t const i1 = __builtin_fmaf(q.j, p.k, -(q.k * p.j));
  f32_t const j0 = __builtin_fmaf(q.r, p.j, -(q.i * p.k));
  f32_t const j1 = __builtin_fmaf(q.j, p.r, q.k * p.i);
  f32_t const k0 = __builtin_fmaf(q.r, p.k, q.i * p.j);
  f32_t const k1 = __builtin_fmaf(q.j, p.i, -(q.k * p.r));

  return (h32_t){
    .r = r0 - r1,
    .i = i0 + i1,
    .j = j0 + j1,
    .k = k0 - k1,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_mul(h64_t const q, h64_t const p) {
  f64_t const r0 = __builtin_fma(q.r, p.r, -(q.i * p.i));
  f64_t const r1 = __builtin_fma(q.j, p.j, q.k * p.k);
  f64_t const i0 = __builtin_fma(q.r, p.i, q.i * p.r);
  f64_t const i1 = __builtin_fma(q.j, p.k, -(q.k * p.j));
  f64_t const j0 = __builtin_fma(q.r, p.j, -(q.i * p.k));
  f64_t const j1 = __builtin_fma(q.j, p.r, q.k * p.i);
  f64_t const k0 = __builtin_fma(q.r, p.k, q.i * p.j);
  f64_t const k1 = __builtin_fma(q.j, p.i, -(q.k * p.r));

  return (h64_t){
    .r = r0 - r1,
    .i = i0 + i1,
    .j = j0 + j1,
    .k = k0 - k1,
  };
}

// INFO: -> multiplication with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_mul_s(h32_t const q, f32_t const s) {
  return (h32_t){
    .r = q.r * s,
    .i = q.i * s,
    .j = q.j * s,
    .k = q.k * s,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_mul_s(h64_t const q, f64_t const s) {
  return (h64_t){
    .r = q.r * s,
    .i = q.i * s,
    .j = q.j * s,
    .k = q.k * s,
  };
}

// INFO: -> subtraction with a quaternion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_sub(h32_t const q, h32_t const p) {
  return (h32_t){
    .r = q.r - p.r,
    .i = q.i - p.i,
    .j = q.j - p.j,
    .k = q.k - p.k,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_sub(h64_t const q, h64_t const p) {
  return (h64_t){
    .r = q.r - p.r,
    .i = q.i - p.i,
    .j = q.j - p.j,
    .k = q.k - p.k,
  };
}

// INFO: -> subtraction with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h32_t h32_sub_s(h32_t const q, f32_t const s) {
  return (h32_t){
    .r = q.r - s,
    .i = q.i,
    .j = q.j,
    .k = q.k,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline h64_t h64_sub_s(h64_t const q, f64_t const s) {
  return (h64_t){
    .r = q.r - s,
    .i = q.i,
    .j = q.j,
    .k = q.k,
  };
}

// INFO: -> trigonometric function: cosine

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline h32_t h32_cos(h32_t const q) {
  f32_t const abs_2 = q.i * q.i + q.j * q.j + q.k * q.k;

  f32_t const abs = __builtin_sqrtf(abs_2);

  f32_t const sinc_h = v_abs > 0.0f ? __builtin_sinhf(v_abs) / v_abs : 1.0f;
  f32_t const scale = -(__builtin_sinf(q.r) * sinc_h);

  return (h32_t){
    .r = __builtin_cosf(q.r) * __builtin_coshf(v_abs),
    .i = scale * q.i,
    .j = scale * q.j,
    .k = scale * q.k,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline h32_t h32_cos(h32_t const q) {
  f32_t const v_abs_2 = q.i * q.i + q.j * q.j + q.k * q.k;
  f32_t const v_abs = __builtin_sqrtf(v_abs_2);
  f32_t const sinc_h = v_abs > 0.0f ? __builtin_sinhf(v_abs) / v_abs : 1.0f;
  f32_t const scale = -(__builtin_sinf(q.r) * sinc_h);

  return (h32_t){
    .r = __builtin_cosf(q.r) * __builtin_coshf(v_abs),
    .i = scale * q.i,
    .j = scale * q.j,
    .k = scale * q.k,
  };
}

#endif
