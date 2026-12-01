#ifndef OCTONION_H
#define OCTONION_H

#include "type.h"

typedef struct o32_s o32_t;
typedef struct o64_s o64_t;

struct [[gnu::aligned(32)]] o32_s {
  f32_t e0;
  f32_t e1;
  f32_t e2;
  f32_t e3;
  f32_t e4;
  f32_t e5;
  f32_t e6;
  f32_t e7;
};

struct [[gnu::aligned(64)]] o64_s {
  f64_t e0;
  f64_t e1;
  f64_t e2;
  f64_t e3;
  f64_t e4;
  f64_t e5;
  f64_t e6;
  f64_t e7;
};

// INFO: -> absolute value | modulus

// INFO: -> absolute square | squared modulus

// INFO: -> addition with a octonion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_add(o32_t const q, o32_t const p) {
  return (o32_t){
    .e0 = q.e0 + p.e0,
    .e1 = q.e1 + p.e1,
    .e2 = q.e2 + p.e2,
    .e3 = q.e3 + p.e3,
    .e4 = q.e4 + p.e4,
    .e5 = q.e5 + p.e5,
    .e6 = q.e6 + p.e6,
    .e7 = q.e7 + p.e7,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_add(o64_t const q, o64_t const p) {
  return (o64_t){
    .e0 = q.e0 + p.e0,
    .e1 = q.e1 + p.e1,
    .e2 = q.e2 + p.e2,
    .e3 = q.e3 + p.e3,
    .e4 = q.e4 + p.e4,
    .e5 = q.e5 + p.e5,
    .e6 = q.e6 + p.e6,
    .e7 = q.e7 + p.e7,
  };
}

// INFO: -> addition with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_add_s(o32_t const q, f32_t const s) {
  return (o32_t){
    .e0 = q.e0 + s,
    .e1 = q.e1,
    .e2 = q.e2,
    .e3 = q.e3,
    .e4 = q.e4,
    .e5 = q.e5,
    .e6 = q.e6,
    .e7 = q.e7,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_add_s(o64_t const q, f64_t const s) {
  return (o64_t){
    .e0 = q.e0 + s,
    .e1 = q.e1,
    .e2 = q.e2,
    .e3 = q.e3,
    .e4 = q.e4,
    .e5 = q.e5,
    .e6 = q.e6,
    .e7 = q.e7,
  };
}

// INFO: -> argument

// INFO: -> conjugate

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_conj(o32_t const q) {
  return (o32_t){
    .e0 = q.e0,
    .e1 = -q.e1,
    .e2 = -q.e2,
    .e3 = -q.e3,
    .e4 = -q.e4,
    .e5 = -q.e5,
    .e6 = -q.e6,
    .e7 = -q.e7,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_conj(o64_t const q) {
  return (o64_t){
    .e0 = q.e0,
    .e1 = -q.e1,
    .e2 = -q.e2,
    .e3 = -q.e3,
    .e4 = -q.e4,
    .e5 = -q.e5,
    .e6 = -q.e6,
    .e7 = -q.e7,
  };
}

// INFO: -> inverse | reciprocal

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_inv(o32_t const p) {
  f32_t abs_2 = p.e0 * p.e0;
  abs_2 = __builtin_fmaf(p.e1, p.e1, abs_2);
  abs_2 = __builtin_fmaf(p.e2, p.e2, abs_2);
  abs_2 = __builtin_fmaf(p.e3, p.e3, abs_2);
  abs_2 = __builtin_fmaf(p.e4, p.e4, abs_2);
  abs_2 = __builtin_fmaf(p.e5, p.e5, abs_2);
  abs_2 = __builtin_fmaf(p.e6, p.e6, abs_2);
  abs_2 = __builtin_fmaf(p.e7, p.e7, abs_2);
  f32_t const scale = 1.0f / abs_2;
  return (o32_t){
    .e0 = p.e0 * scale,
    .e1 = -(p.e1 * scale),
    .e2 = -(p.e2 * scale),
    .e3 = -(p.e3 * scale),
    .e4 = -(p.e4 * scale),
    .e5 = -(p.e5 * scale),
    .e6 = -(p.e6 * scale),
    .e7 = -(p.e7 * scale),
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_inv(o64_t const p) {
  f64_t abs_2 = p.e0 * p.e0;
  abs_2 = __builtin_fma(p.e1, p.e1, abs_2);
  abs_2 = __builtin_fma(p.e2, p.e2, abs_2);
  abs_2 = __builtin_fma(p.e3, p.e3, abs_2);
  abs_2 = __builtin_fma(p.e4, p.e4, abs_2);
  abs_2 = __builtin_fma(p.e5, p.e5, abs_2);
  abs_2 = __builtin_fma(p.e6, p.e6, abs_2);
  abs_2 = __builtin_fma(p.e7, p.e7, abs_2);
  f64_t const scale = 1.0 / abs_2;

  return (o64_t){
    .e0 = p.e0 * scale,
    .e1 = -(p.e1 * scale),
    .e2 = -(p.e2 * scale),
    .e3 = -(p.e3 * scale),
    .e4 = -(p.e4 * scale),
    .e5 = -(p.e5 * scale),
    .e6 = -(p.e6 * scale),
    .e7 = -(p.e7 * scale),
  };
}

// INFO: -> multiplication with a octonion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_mul(o32_t const q, o32_t const p) {
  f32_t a0 = -(q.e3 * p.e3);
  a0 = __builtin_fmaf(-q.e2, p.e2, a0);
  a0 = __builtin_fmaf(-q.e1, p.e1, a0);
  a0 = __builtin_fmaf(q.e0, p.e0, a0);
  f32_t b0 = q.e7 * p.e7;
  b0 = __builtin_fmaf(q.e6, p.e6, b0);
  b0 = __builtin_fmaf(q.e5, p.e5, b0);
  b0 = __builtin_fmaf(q.e4, p.e4, b0);
  f32_t a1 = -(q.e3 * p.e2);
  a1 = __builtin_fmaf(q.e2, p.e3, a1);
  a1 = __builtin_fmaf(q.e1, p.e0, a1);
  a1 = __builtin_fmaf(q.e0, p.e1, a1);
  f32_t b1 = -(q.e6 * p.e7);
  b1 = __builtin_fmaf(-q.e5, p.e4, b1);
  b1 = __builtin_fmaf(q.e7, p.e6, b1);
  b1 = __builtin_fmaf(q.e4, p.e5, b1);
  f32_t a2 = -(q.e1 * p.e3);
  a2 = __builtin_fmaf(q.e3, p.e1, a2);
  a2 = __builtin_fmaf(q.e2, p.e0, a2);
  a2 = __builtin_fmaf(q.e0, p.e2, a2);
  f32_t b2 = -(q.e7 * p.e5);
  b2 = __builtin_fmaf(-q.e6, p.e4, b2);
  b2 = __builtin_fmaf(q.e5, p.e7, b2);
  b2 = __builtin_fmaf(q.e4, p.e6, b2);
  f32_t a3 = -(q.e2 * p.e1);
  a3 = __builtin_fmaf(q.e3, p.e0, a3);
  a3 = __builtin_fmaf(q.e1, p.e2, a3);
  a3 = __builtin_fmaf(q.e0, p.e3, a3);
  f32_t b3 = -(q.e7 * p.e4);
  b3 = __builtin_fmaf(-q.e5, p.e6, b3);
  b3 = __builtin_fmaf(q.e6, p.e5, b3);
  b3 = __builtin_fmaf(q.e4, p.e7, b3);
  f32_t a4 = -(q.e1 * p.e5);
  a4 = __builtin_fmaf(q.e6, p.e2, a4);
  a4 = __builtin_fmaf(q.e5, p.e1, a4);
  a4 = __builtin_fmaf(q.e0, p.e4, a4);
  f32_t b4 = -(q.e3 * p.e7);
  b4 = __builtin_fmaf(-q.e2, p.e6, b4);
  b4 = __builtin_fmaf(q.e7, p.e3, b4);
  b4 = __builtin_fmaf(q.e4, p.e0, b4);
  f32_t a5 = -(q.e2 * p.e7);
  a5 = __builtin_fmaf(q.e3, p.e6, a5);
  a5 = __builtin_fmaf(q.e1, p.e4, a5);
  a5 = __builtin_fmaf(q.e0, p.e5, a5);
  f32_t b5 = -(q.e6 * p.e3);
  b5 = __builtin_fmaf(-q.e4, p.e1, b5);
  b5 = __builtin_fmaf(q.e7, p.e2, b5);
  b5 = __builtin_fmaf(q.e5, p.e0, b5);
  f32_t a6 = -(q.e3 * p.e5);
  a6 = __builtin_fmaf(q.e2, p.e4, a6);
  a6 = __builtin_fmaf(q.e1, p.e7, a6);
  a6 = __builtin_fmaf(q.e0, p.e6, a6);
  f32_t b6 = -(q.e7 * p.e1);
  b6 = __builtin_fmaf(-q.e4, p.e2, b6);
  b6 = __builtin_fmaf(q.e5, p.e3, b6);
  b6 = __builtin_fmaf(q.e6, p.e0, b6);
  f32_t a7 = -(q.e1 * p.e6);
  a7 = __builtin_fmaf(q.e3, p.e4, a7);
  a7 = __builtin_fmaf(q.e2, p.e5, a7);
  a7 = __builtin_fmaf(q.e0, p.e7, a7);
  f32_t b7 = -(q.e5 * p.e2);
  b7 = __builtin_fmaf(-q.e4, p.e3, b7);
  b7 = __builtin_fmaf(q.e6, p.e1, b7);
  b7 = __builtin_fmaf(q.e7, p.e0, b7);

  return (o32_t){
    .e0 = a0 - b0,
    .e1 = a1 + b1,
    .e2 = a2 + b2,
    .e3 = a3 + b3,
    .e4 = a4 + b4,
    .e5 = a5 + b5,
    .e6 = a6 + b6,
    .e7 = a7 + b7,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_mul(o64_t const q, o64_t const p) {
  f64_t a0 = -(q.e3 * p.e3);
  a0 = __builtin_fma(-q.e2, p.e2, a0);
  a0 = __builtin_fma(-q.e1, p.e1, a0);
  a0 = __builtin_fma(q.e0, p.e0, a0);
  f64_t b0 = q.e7 * p.e7;
  b0 = __builtin_fma(q.e6, p.e6, b0);
  b0 = __builtin_fma(q.e5, p.e5, b0);
  b0 = __builtin_fma(q.e4, p.e4, b0);
  f64_t a1 = -(q.e3 * p.e2);
  a1 = __builtin_fma(q.e2, p.e3, a1);
  a1 = __builtin_fma(q.e1, p.e0, a1);
  a1 = __builtin_fma(q.e0, p.e1, a1);
  f64_t b1 = -(q.e6 * p.e7);
  b1 = __builtin_fma(-q.e5, p.e4, b1);
  b1 = __builtin_fma(q.e7, p.e6, b1);
  b1 = __builtin_fma(q.e4, p.e5, b1);
  f64_t a2 = -(q.e1 * p.e3);
  a2 = __builtin_fma(q.e3, p.e1, a2);
  a2 = __builtin_fma(q.e2, p.e0, a2);
  a2 = __builtin_fma(q.e0, p.e2, a2);
  f64_t b2 = -(q.e7 * p.e5);
  b2 = __builtin_fma(-q.e6, p.e4, b2);
  b2 = __builtin_fma(q.e5, p.e7, b2);
  b2 = __builtin_fma(q.e4, p.e6, b2);
  f64_t a3 = -(q.e2 * p.e1);
  a3 = __builtin_fma(q.e3, p.e0, a3);
  a3 = __builtin_fma(q.e1, p.e2, a3);
  a3 = __builtin_fma(q.e0, p.e3, a3);
  f64_t b3 = -(q.e7 * p.e4);
  b3 = __builtin_fma(-q.e5, p.e6, b3);
  b3 = __builtin_fma(q.e6, p.e5, b3);
  b3 = __builtin_fma(q.e4, p.e7, b3);
  f64_t a4 = -(q.e1 * p.e5);
  a4 = __builtin_fma(q.e6, p.e2, a4);
  a4 = __builtin_fma(q.e5, p.e1, a4);
  a4 = __builtin_fma(q.e0, p.e4, a4);
  f64_t b4 = -(q.e3 * p.e7);
  b4 = __builtin_fma(-q.e2, p.e6, b4);
  b4 = __builtin_fma(q.e7, p.e3, b4);
  b4 = __builtin_fma(q.e4, p.e0, b4);
  f64_t a5 = -(q.e2 * p.e7);
  a5 = __builtin_fma(q.e3, p.e6, a5);
  a5 = __builtin_fma(q.e1, p.e4, a5);
  a5 = __builtin_fma(q.e0, p.e5, a5);
  f64_t b5 = -(q.e6 * p.e3);
  b5 = __builtin_fma(-q.e4, p.e1, b5);
  b5 = __builtin_fma(q.e7, p.e2, b5);
  b5 = __builtin_fma(q.e5, p.e0, b5);
  f64_t a6 = -(q.e3 * p.e5);
  a6 = __builtin_fma(q.e2, p.e4, a6);
  a6 = __builtin_fma(q.e1, p.e7, a6);
  a6 = __builtin_fma(q.e0, p.e6, a6);
  f64_t b6 = -(q.e7 * p.e1);
  b6 = __builtin_fma(-q.e4, p.e2, b6);
  b6 = __builtin_fma(q.e5, p.e3, b6);
  b6 = __builtin_fma(q.e6, p.e0, b6);
  f64_t a7 = -(q.e1 * p.e6);
  a7 = __builtin_fma(q.e3, p.e4, a7);
  a7 = __builtin_fma(q.e2, p.e5, a7);
  a7 = __builtin_fma(q.e0, p.e7, a7);
  f64_t b7 = -(q.e5 * p.e2);
  b7 = __builtin_fma(-q.e4, p.e3, b7);
  b7 = __builtin_fma(q.e6, p.e1, b7);
  b7 = __builtin_fma(q.e7, p.e0, b7);

  return (o64_t){
    .e0 = a0 - b0,
    .e1 = a1 + b1,
    .e2 = a2 + b2,
    .e3 = a3 + b3,
    .e4 = a4 + b4,
    .e5 = a5 + b5,
    .e6 = a6 + b6,
    .e7 = a7 + b7,
  };
}

// INFO: -> multiplication with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_mul_s(o32_t const q, f32_t const s) {
  return (o32_t){
    .e0 = q.e0 * s,
    .e1 = q.e1 * s,
    .e2 = q.e2 * s,
    .e3 = q.e3 * s,
    .e4 = q.e4 * s,
    .e5 = q.e5 * s,
    .e6 = q.e6 * s,
    .e7 = q.e7 * s,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_mul_s(o64_t const q, f64_t const s) {
  return (o64_t){
    .e0 = q.e0 * s,
    .e1 = q.e1 * s,
    .e2 = q.e2 * s,
    .e3 = q.e3 * s,
    .e4 = q.e4 * s,
    .e5 = q.e5 * s,
    .e6 = q.e6 * s,
    .e7 = q.e7 * s,
  };
}

// INFO: -> division with a octonion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_rdiv(o32_t const q, o32_t const p) {
  return o32_mul(q, o32_inv(p));
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_ldiv(o32_t const q, o32_t const p) {
  return o32_mul(o32_inv(p), q);
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_rdiv(o64_t const q, o64_t const p) {
  return o64_mul(q, o64_inv(p));
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_ldiv(o64_t const q, o64_t const p) {
  return o64_mul(o64_inv(p), q);
}

// INFO: division with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_div_s(o32_t const q, f32_t const s) {
  f32_t const inv = 1.0f / s;
  return (o32_t){
    .e0 = q.e0 * inv,
    .e1 = q.e1 * inv,
    .e2 = q.e2 * inv,
    .e3 = q.e3 * inv,
    .e4 = q.e4 * inv,
    .e5 = q.e5 * inv,
    .e6 = q.e6 * inv,
    .e7 = q.e7 * inv,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_div_s(o64_t const q, f64_t const s) {
  f64_t const inv = 1.0 / s;

  return (o64_t){
    .e0 = q.e0 * inv,
    .e1 = q.e1 * inv,
    .e2 = q.e2 * inv,
    .e3 = q.e3 * inv,
    .e4 = q.e4 * inv,
    .e5 = q.e5 * inv,
    .e6 = q.e6 * inv,
    .e7 = q.e7 * inv,
  };
}

// INFO: -> subtraction with a octonion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_sub(o32_t const q, o32_t const p) {
  return (o32_t){
    .e0 = q.e0 - p.e0,
    .e1 = q.e1 - p.e1,
    .e2 = q.e2 - p.e2,
    .e3 = q.e3 - p.e3,
    .e4 = q.e4 - p.e4,
    .e5 = q.e5 - p.e5,
    .e6 = q.e6 - p.e6,
    .e7 = q.e7 - p.e7,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_sub(o64_t const q, o64_t const p) {
  return (o64_t){
    .e0 = q.e0 - p.e0,
    .e1 = q.e1 - p.e1,
    .e2 = q.e2 - p.e2,
    .e3 = q.e3 - p.e3,
    .e4 = q.e4 - p.e4,
    .e5 = q.e5 - p.e5,
    .e6 = q.e6 - p.e6,
    .e7 = q.e7 - p.e7,
  };
}

// INFO: -> subtraction with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o32_t o32_sub_s(o32_t const q, f32_t const s) {
  return (o32_t){
    .e0 = q.e0 - s,
    .e1 = q.e1,
    .e2 = q.e2,
    .e3 = q.e3,
    .e4 = q.e4,
    .e5 = q.e5,
    .e6 = q.e6,
    .e7 = q.e7,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline o64_t o64_sub_s(o64_t const q, f64_t const s) {
  return (o64_t){
    .e0 = q.e0 - s,
    .e1 = q.e1,
    .e2 = q.e2,
    .e3 = q.e3,
    .e4 = q.e4,
    .e5 = q.e5,
    .e6 = q.e6,
    .e7 = q.e7,
  };
}

#endif
