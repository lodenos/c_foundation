#ifndef SEDENION_H
#define SEDENION_H

#include "type.h"

typedef struct s32_s s32_t;
typedef struct s64_s s64_t;

struct [[gnu::aligned(64)]] s32_s {
  f32_t e0;
  f32_t e1;
  f32_t e2;
  f32_t e3;
  f32_t e4;
  f32_t e5;
  f32_t e6;
  f32_t e7;
  f32_t e8;
  f32_t e9;
  f32_t e10;
  f32_t e11;
  f32_t e12;
  f32_t e13;
  f32_t e14;
  f32_t e15;
};

struct [[gnu::aligned(128)]] s64_s {
  f64_t e0;
  f64_t e1;
  f64_t e2;
  f64_t e3;
  f64_t e4;
  f64_t e5;
  f64_t e6;
  f64_t e7;
  f64_t e8;
  f64_t e9;
  f64_t e10;
  f64_t e11;
  f64_t e12;
  f64_t e13;
  f64_t e14;
  f64_t e15;
};

// INFO: -> absolute value | modulus

// INFO: -> absolute square | squared modulus

// INFO: -> addition with a sedenion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s32_t s32_add(s32_t const q, s32_t const p) {
  return (s32_t){
    .e0 = q.e0 + p.e0,
    .e1 = q.e1 + p.e1,
    .e2 = q.e2 + p.e2,
    .e3 = q.e3 + p.e3,
    .e4 = q.e4 + p.e4,
    .e5 = q.e5 + p.e5,
    .e6 = q.e6 + p.e6,
    .e7 = q.e7 + p.e7,
    .e8 = q.e8 + p.e8,
    .e9 = q.e9 + p.e9,
    .e10 = q.e10 + p.e10,
    .e11 = q.e11 + p.e11,
    .e12 = q.e12 + p.e12,
    .e13 = q.e13 + p.e13,
    .e14 = q.e14 + p.e14,
    .e15 = q.e15 + p.e15,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s64_t s64_add(s64_t const q, s64_t const p) {
  return (s64_t){
    .e0 = q.e0 + p.e0,
    .e1 = q.e1 + p.e1,
    .e2 = q.e2 + p.e2,
    .e3 = q.e3 + p.e3,
    .e4 = q.e4 + p.e4,
    .e5 = q.e5 + p.e5,
    .e6 = q.e6 + p.e6,
    .e7 = q.e7 + p.e7,
    .e8 = q.e8 + p.e8,
    .e9 = q.e9 + p.e9,
    .e10 = q.e10 + p.e10,
    .e11 = q.e11 + p.e11,
    .e12 = q.e12 + p.e12,
    .e13 = q.e13 + p.e13,
    .e14 = q.e14 + p.e14,
    .e15 = q.e15 + p.e15,
  };
}

// INFO: -> argument

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline f32_t s32_arg(s32_t const q) {
  f32_t abs_2 = q.e15 * q.e15;
  abs_2 = __builtin_fmaf(q.e14, q.e14, abs_2);
  abs_2 = __builtin_fmaf(q.e13, q.e13, abs_2);
  abs_2 = __builtin_fmaf(q.e12, q.e12, abs_2);
  abs_2 = __builtin_fmaf(q.e11, q.e11, abs_2);
  abs_2 = __builtin_fmaf(q.e10, q.e10, abs_2);
  abs_2 = __builtin_fmaf(q.e9, q.e9, abs_2);
  abs_2 = __builtin_fmaf(q.e8, q.e8, abs_2);
  abs_2 = __builtin_fmaf(q.e7, q.e7, abs_2);
  abs_2 = __builtin_fmaf(q.e6, q.e6, abs_2);
  abs_2 = __builtin_fmaf(q.e5, q.e5, abs_2);
  abs_2 = __builtin_fmaf(q.e4, q.e4, abs_2);
  abs_2 = __builtin_fmaf(q.e3, q.e3, abs_2);
  abs_2 = __builtin_fmaf(q.e2, q.e2, abs_2);
  abs_2 = __builtin_fmaf(q.e1, q.e1, abs_2);

  return __builtin_atan2f(__builtin_sqrtf(abs_2), q.e0);
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline f64_t s64_arg(s64_t const q) {
  f64_t abs_2 = q.e15 * q.e15;
  abs_2 = __builtin_fma(q.e14, q.e14, abs_2);
  abs_2 = __builtin_fma(q.e13, q.e13, abs_2);
  abs_2 = __builtin_fma(q.e12, q.e12, abs_2);
  abs_2 = __builtin_fma(q.e11, q.e11, abs_2);
  abs_2 = __builtin_fma(q.e10, q.e10, abs_2);
  abs_2 = __builtin_fma(q.e9, q.e9, abs_2);
  abs_2 = __builtin_fma(q.e8, q.e8, abs_2);
  abs_2 = __builtin_fma(q.e7, q.e7, abs_2);
  abs_2 = __builtin_fma(q.e6, q.e6, abs_2);
  abs_2 = __builtin_fma(q.e5, q.e5, abs_2);
  abs_2 = __builtin_fma(q.e4, q.e4, abs_2);
  abs_2 = __builtin_fma(q.e3, q.e3, abs_2);
  abs_2 = __builtin_fma(q.e2, q.e2, abs_2);
  abs_2 = __builtin_fma(q.e1, q.e1, abs_2);

  return __builtin_atan2(__builtin_sqrt(abs_2), q.e0);
}

// INFO: -> conjugate

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s32_t s32_conj(s32_t const q) {
  return (s32_t){
    .e0 = q.e0,
    .e1 = -q.e1,
    .e2 = -q.e2,
    .e3 = -q.e3,
    .e4 = -q.e4,
    .e5 = -q.e5,
    .e6 = -q.e6,
    .e7 = -q.e7,
    .e8 = -q.e8,
    .e9 = -q.e9,
    .e10 = -q.e10,
    .e11 = -q.e11,
    .e12 = -q.e12,
    .e13 = -q.e13,
    .e14 = -q.e14,
    .e15 = -q.e15,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s64_t s64_conj(s64_t const q) {
  return (s64_t){
    .e0 = q.e0,
    .e1 = -q.e1,
    .e2 = -q.e2,
    .e3 = -q.e3,
    .e4 = -q.e4,
    .e5 = -q.e5,
    .e6 = -q.e6,
    .e7 = -q.e7,
    .e8 = -q.e8,
    .e9 = -q.e9,
    .e10 = -q.e10,
    .e11 = -q.e11,
    .e12 = -q.e12,
    .e13 = -q.e13,
    .e14 = -q.e14,
    .e15 = -q.e15,
  };
}

// INFO: -> exponential

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline s32_t s32_e(s32_t const q) {
  f32_t v_abs_2 = q.e1 * q.e1;
  v_abs_2 = __builtin_fmaf(q.e2, q.e2, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e3, q.e3, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e4, q.e4, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e5, q.e5, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e6, q.e6, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e7, q.e7, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e8, q.e8, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e9, q.e9, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e10, q.e10, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e11, q.e11, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e12, q.e12, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e13, q.e13, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e14, q.e14, v_abs_2);
  v_abs_2 = __builtin_fmaf(q.e15, q.e15, v_abs_2);
  f32_t const v_abs = __builtin_sqrtf(v_abs_2);
  f32_t const e_r = __builtin_expf(q.e0);
  f32_t const sin_v = __builtin_sinf(v_abs);
  f32_t const cos_v = __builtin_cosf(v_abs);
  f32_t const scale = (v_abs > 0.0f) ? e_r * sin_v / v_abs : e_r;

  return (s32_t){
    .e0 = e_r * cos_v,
    .e1 = q.e1 * scale,
    .e2 = q.e2 * scale,
    .e3 = q.e3 * scale,
    .e4 = q.e4 * scale,
    .e5 = q.e5 * scale,
    .e6 = q.e6 * scale,
    .e7 = q.e7 * scale,
    .e8 = q.e8 * scale,
    .e9 = q.e9 * scale,
    .e10 = q.e10 * scale,
    .e11 = q.e11 * scale,
    .e12 = q.e12 * scale,
    .e13 = q.e13 * scale,
    .e14 = q.e14 * scale,
    .e15 = q.e15 * scale,
  };
}

// INFO: -> inverse | reciprocal

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s32_t s32_inv(s32_t const q) {
  f32_t abs_2 = q.e0 * q.e0;
  abs_2 = __builtin_fmaf(q.e1, q.e1, abs_2);
  abs_2 = __builtin_fmaf(q.e2, q.e2, abs_2);
  abs_2 = __builtin_fmaf(q.e3, q.e3, abs_2);
  abs_2 = __builtin_fmaf(q.e4, q.e4, abs_2);
  abs_2 = __builtin_fmaf(q.e5, q.e5, abs_2);
  abs_2 = __builtin_fmaf(q.e6, q.e6, abs_2);
  abs_2 = __builtin_fmaf(q.e7, q.e7, abs_2);
  abs_2 = __builtin_fmaf(q.e8, q.e8, abs_2);
  abs_2 = __builtin_fmaf(q.e9, q.e9, abs_2);
  abs_2 = __builtin_fmaf(q.e10, q.e10, abs_2);
  abs_2 = __builtin_fmaf(q.e11, q.e11, abs_2);
  abs_2 = __builtin_fmaf(q.e12, q.e12, abs_2);
  abs_2 = __builtin_fmaf(q.e13, q.e13, abs_2);
  abs_2 = __builtin_fmaf(q.e14, q.e14, abs_2);
  abs_2 = __builtin_fmaf(q.e15, q.e15, abs_2);
  f32_t const scale = 1.0f / abs_2;

  return (s32_t){
    .e0 = q.e0 * scale,
    .e1 = -(q.e1 * scale),
    .e2 = -(q.e2 * scale),
    .e3 = -(q.e3 * scale),
    .e4 = -(q.e4 * scale),
    .e5 = -(q.e5 * scale),
    .e6 = -(q.e6 * scale),
    .e7 = -(q.e7 * scale),
    .e8 = -(q.e8 * scale),
    .e9 = -(q.e9 * scale),
    .e10 = -(q.e10 * scale),
    .e11 = -(q.e11 * scale),
    .e12 = -(q.e12 * scale),
    .e13 = -(q.e13 * scale),
    .e14 = -(q.e14 * scale),
    .e15 = -(q.e15 * scale),
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s64_t s64_inv(s64_t const q) {
  f64_t abs_2 = q.e0 * q.e0;
  abs_2 = __builtin_fma(q.e1, q.e1, abs_2);
  abs_2 = __builtin_fma(q.e2, q.e2, abs_2);
  abs_2 = __builtin_fma(q.e3, q.e3, abs_2);
  abs_2 = __builtin_fma(q.e4, q.e4, abs_2);
  abs_2 = __builtin_fma(q.e5, q.e5, abs_2);
  abs_2 = __builtin_fma(q.e6, q.e6, abs_2);
  abs_2 = __builtin_fma(q.e7, q.e7, abs_2);
  abs_2 = __builtin_fma(q.e8, q.e8, abs_2);
  abs_2 = __builtin_fma(q.e9, q.e9, abs_2);
  abs_2 = __builtin_fma(q.e10, q.e10, abs_2);
  abs_2 = __builtin_fma(q.e11, q.e11, abs_2);
  abs_2 = __builtin_fma(q.e12, q.e12, abs_2);
  abs_2 = __builtin_fma(q.e13, q.e13, abs_2);
  abs_2 = __builtin_fma(q.e14, q.e14, abs_2);
  abs_2 = __builtin_fma(q.e15, q.e15, abs_2);
  f64_t const scale = 1.0 / abs_2;

  return (s64_t){
    .e0 = q.e0 * scale,
    .e1 = -(q.e1 * scale),
    .e2 = -(q.e2 * scale),
    .e3 = -(q.e3 * scale),
    .e4 = -(q.e4 * scale),
    .e5 = -(q.e5 * scale),
    .e6 = -(q.e6 * scale),
    .e7 = -(q.e7 * scale),
    .e8 = -(q.e8 * scale),
    .e9 = -(q.e9 * scale),
    .e10 = -(q.e10 * scale),
    .e11 = -(q.e11 * scale),
    .e12 = -(q.e12 * scale),
    .e13 = -(q.e13 * scale),
    .e14 = -(q.e14 * scale),
    .e15 = -(q.e15 * scale),
  };
}

// INFO: -> multiplication with a sedenion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s32_t s32_mul(s32_t const q, s32_t const p) {
  f32_t a0 = -(q.e7 * p.e7);
  a0 = __builtin_fmaf(-q.e6, p.e6, a0);
  a0 = __builtin_fmaf(-q.e5, p.e5, a0);
  a0 = __builtin_fmaf(-q.e4, p.e4, a0);
  a0 = __builtin_fmaf(-q.e3, p.e3, a0);
  a0 = __builtin_fmaf(-q.e2, p.e2, a0);
  a0 = __builtin_fmaf(-q.e1, p.e1, a0);
  a0 = __builtin_fmaf(q.e0, p.e0, a0);
  f32_t b0 = q.e15 * p.e15;
  b0 = __builtin_fmaf(q.e14, p.e14, b0);
  b0 = __builtin_fmaf(q.e13, p.e13, b0);
  b0 = __builtin_fmaf(q.e12, p.e12, b0);
  b0 = __builtin_fmaf(q.e11, p.e11, b0);
  b0 = __builtin_fmaf(q.e10, p.e10, b0);
  b0 = __builtin_fmaf(q.e9, p.e9, b0);
  b0 = __builtin_fmaf(q.e8, p.e8, b0);
  f32_t a1 = -(q.e6 * p.e7);
  a1 = __builtin_fmaf(-q.e5, p.e4, a1);
  a1 = __builtin_fmaf(-q.e3, p.e2, a1);
  a1 = __builtin_fmaf(q.e7, p.e6, a1);
  a1 = __builtin_fmaf(q.e4, p.e5, a1);
  a1 = __builtin_fmaf(q.e2, p.e3, a1);
  a1 = __builtin_fmaf(q.e1, p.e0, a1);
  a1 = __builtin_fmaf(q.e0, p.e1, a1);
  f32_t b1 = -(q.e15 * p.e14);
  b1 = __builtin_fmaf(-q.e12, p.e13, b1);
  b1 = __builtin_fmaf(-q.e10, p.e11, b1);
  b1 = __builtin_fmaf(-q.e9, p.e8, b1);
  b1 = __builtin_fmaf(q.e14, p.e15, b1);
  b1 = __builtin_fmaf(q.e13, p.e12, b1);
  b1 = __builtin_fmaf(q.e11, p.e10, b1);
  b1 = __builtin_fmaf(q.e8, p.e9, b1);
  f32_t a2 = -(q.e7 * p.e5);
  a2 = __builtin_fmaf(-q.e6, p.e4, a2);
  a2 = __builtin_fmaf(-q.e1, p.e3, a2);
  a2 = __builtin_fmaf(q.e5, p.e7, a2);
  a2 = __builtin_fmaf(q.e4, p.e6, a2);
  a2 = __builtin_fmaf(q.e3, p.e1, a2);
  a2 = __builtin_fmaf(q.e2, p.e0, a2);
  a2 = __builtin_fmaf(q.e0, p.e2, a2);
  f32_t b2 = -(q.e13 * p.e15);
  b2 = __builtin_fmaf(-q.e12, p.e14, b2);
  b2 = __builtin_fmaf(-q.e11, p.e9, b2);
  b2 = __builtin_fmaf(-q.e10, p.e8, b2);
  b2 = __builtin_fmaf(q.e15, p.e13, b2);
  b2 = __builtin_fmaf(q.e14, p.e12, b2);
  b2 = __builtin_fmaf(q.e9, p.e11, b2);
  b2 = __builtin_fmaf(q.e8, p.e10, b2);
  f32_t a3 = -(q.e7 * p.e4);
  a3 = __builtin_fmaf(-q.e5, p.e6, a3);
  a3 = __builtin_fmaf(-q.e2, p.e1, a3);
  a3 = __builtin_fmaf(q.e6, p.e5, a3);
  a3 = __builtin_fmaf(q.e4, p.e7, a3);
  a3 = __builtin_fmaf(q.e3, p.e0, a3);
  a3 = __builtin_fmaf(q.e1, p.e2, a3);
  a3 = __builtin_fmaf(q.e0, p.e3, a3);
  f32_t b3 = -(q.e14 * p.e13);
  b3 = __builtin_fmaf(-q.e12, p.e15, b3);
  b3 = __builtin_fmaf(-q.e11, p.e8, b3);
  b3 = __builtin_fmaf(-q.e9, p.e10, b3);
  b3 = __builtin_fmaf(q.e15, p.e12, b3);
  b3 = __builtin_fmaf(q.e13, p.e14, b3);
  b3 = __builtin_fmaf(q.e10, p.e9, b3);
  b3 = __builtin_fmaf(q.e8, p.e11, b3);
  f32_t a4 = -(q.e3 * p.e7);
  a4 = __builtin_fmaf(-q.e2, p.e6, a4);
  a4 = __builtin_fmaf(-q.e1, p.e5, a4);
  a4 = __builtin_fmaf(q.e7, p.e3, a4);
  a4 = __builtin_fmaf(q.e6, p.e2, a4);
  a4 = __builtin_fmaf(q.e5, p.e1, a4);
  a4 = __builtin_fmaf(q.e4, p.e0, a4);
  a4 = __builtin_fmaf(q.e0, p.e4, a4);
  f32_t b4 = -(q.e15 * p.e11);
  b4 = __builtin_fmaf(-q.e14, p.e10, b4);
  b4 = __builtin_fmaf(-q.e13, p.e9, b4);
  b4 = __builtin_fmaf(-q.e12, p.e8, b4);
  b4 = __builtin_fmaf(q.e11, p.e15, b4);
  b4 = __builtin_fmaf(q.e10, p.e14, b4);
  b4 = __builtin_fmaf(q.e9, p.e13, b4);
  b4 = __builtin_fmaf(q.e8, p.e12, b4);
  f32_t a5 = -(q.e6 * p.e3);
  a5 = __builtin_fmaf(-q.e4, p.e1, a5);
  a5 = __builtin_fmaf(-q.e2, p.e7, a5);
  a5 = __builtin_fmaf(q.e7, p.e2, a5);
  a5 = __builtin_fmaf(q.e5, p.e0, a5);
  a5 = __builtin_fmaf(q.e3, p.e6, a5);
  a5 = __builtin_fmaf(q.e1, p.e4, a5);
  a5 = __builtin_fmaf(q.e0, p.e5, a5);
  f32_t b5 = -(q.e15 * p.e10);
  b5 = __builtin_fmaf(-q.e13, p.e8, b5);
  b5 = __builtin_fmaf(-q.e11, p.e14, b5);
  b5 = __builtin_fmaf(-q.e9, p.e12, b5);
  b5 = __builtin_fmaf(q.e14, p.e11, b5);
  b5 = __builtin_fmaf(q.e12, p.e9, b5);
  b5 = __builtin_fmaf(q.e10, p.e15, b5);
  b5 = __builtin_fmaf(q.e8, p.e13, b5);
  f32_t a6 = -(q.e7 * p.e1);
  a6 = __builtin_fmaf(-q.e4, p.e2, a6);
  a6 = __builtin_fmaf(-q.e3, p.e5, a6);
  a6 = __builtin_fmaf(q.e6, p.e0, a6);
  a6 = __builtin_fmaf(q.e5, p.e3, a6);
  a6 = __builtin_fmaf(q.e2, p.e4, a6);
  a6 = __builtin_fmaf(q.e1, p.e7, a6);
  a6 = __builtin_fmaf(q.e0, p.e6, a6);
  f32_t b6 = -(q.e14 * p.e8);
  b6 = __builtin_fmaf(-q.e13, p.e11, b6);
  b6 = __builtin_fmaf(-q.e10, p.e12, b6);
  b6 = __builtin_fmaf(-q.e9, p.e15, b6);
  b6 = __builtin_fmaf(q.e15, p.e9, b6);
  b6 = __builtin_fmaf(q.e12, p.e10, b6);
  b6 = __builtin_fmaf(q.e11, p.e13, b6);
  b6 = __builtin_fmaf(q.e8, p.e14, b6);
  f32_t a7 = -(q.e5 * p.e2);
  a7 = __builtin_fmaf(-q.e4, p.e3, a7);
  a7 = __builtin_fmaf(-q.e1, p.e6, a7);
  a7 = __builtin_fmaf(q.e7, p.e0, a7);
  a7 = __builtin_fmaf(q.e6, p.e1, a7);
  a7 = __builtin_fmaf(q.e3, p.e4, a7);
  a7 = __builtin_fmaf(q.e2, p.e5, a7);
  a7 = __builtin_fmaf(q.e0, p.e7, a7);
  f32_t b7 = -(q.e15 * p.e8);
  b7 = __builtin_fmaf(-q.e14, p.e9, b7);
  b7 = __builtin_fmaf(-q.e11, p.e12, b7);
  b7 = __builtin_fmaf(-q.e10, p.e13, b7);
  b7 = __builtin_fmaf(q.e13, p.e10, b7);
  b7 = __builtin_fmaf(q.e12, p.e11, b7);
  b7 = __builtin_fmaf(q.e9, p.e14, b7);
  b7 = __builtin_fmaf(q.e8, p.e15, b7);
  f32_t a8 = -(q.e0 * p.e8);
  a8 = __builtin_fmaf(q.e7, p.e15, a8);
  a8 = __builtin_fmaf(q.e6, p.e14, a8);
  a8 = __builtin_fmaf(q.e5, p.e13, a8);
  a8 = __builtin_fmaf(q.e4, p.e12, a8);
  a8 = __builtin_fmaf(q.e3, p.e11, a8);
  a8 = __builtin_fmaf(q.e2, p.e10, a8);
  a8 = __builtin_fmaf(q.e1, p.e9, a8);
  f32_t b8 = q.e15 * p.e7;
  b8 = __builtin_fmaf(q.e14, p.e6, b8);
  b8 = __builtin_fmaf(q.e13, p.e5, b8);
  b8 = __builtin_fmaf(q.e12, p.e4, b8);
  b8 = __builtin_fmaf(q.e11, p.e3, b8);
  b8 = __builtin_fmaf(q.e10, p.e2, b8);
  b8 = __builtin_fmaf(q.e9, p.e1, b8);
  b8 = __builtin_fmaf(q.e8, p.e0, b8);
  f32_t a9 = -(q.e7 * p.e14);
  a9 = __builtin_fmaf(-q.e4, p.e13, a9);
  a9 = __builtin_fmaf(-q.e2, p.e11, a9);
  a9 = __builtin_fmaf(q.e6, p.e15, a9);
  a9 = __builtin_fmaf(q.e5, p.e12, a9);
  a9 = __builtin_fmaf(q.e3, p.e10, a9);
  a9 = __builtin_fmaf(q.e1, p.e8, a9);
  a9 = __builtin_fmaf(q.e0, p.e9, a9);
  f32_t b9 = -(q.e15 * p.e6);
  b9 = __builtin_fmaf(-q.e12, p.e5, b9);
  b9 = __builtin_fmaf(-q.e10, p.e3, b9);
  b9 = __builtin_fmaf(-q.e8, p.e1, b9);
  b9 = __builtin_fmaf(q.e14, p.e7, b9);
  b9 = __builtin_fmaf(q.e13, p.e4, b9);
  b9 = __builtin_fmaf(q.e11, p.e2, b9);
  b9 = __builtin_fmaf(q.e9, p.e0, b9);
  f32_t a10 = -(q.e5 * p.e15);
  a10 = __builtin_fmaf(-q.e4, p.e14, a10);
  a10 = __builtin_fmaf(-q.e3, p.e9, a10);
  a10 = __builtin_fmaf(q.e7, p.e13, a10);
  a10 = __builtin_fmaf(q.e6, p.e12, a10);
  a10 = __builtin_fmaf(q.e2, p.e8, a10);
  a10 = __builtin_fmaf(q.e1, p.e11, a10);
  a10 = __builtin_fmaf(q.e0, p.e10, a10);
  f32_t b10 = -(q.e13 * p.e7);
  b10 = __builtin_fmaf(-q.e12, p.e6, b10);
  b10 = __builtin_fmaf(-q.e11, p.e1, b10);
  b10 = __builtin_fmaf(-q.e8, p.e2, b10);
  b10 = __builtin_fmaf(q.e15, p.e5, b10);
  b10 = __builtin_fmaf(q.e14, p.e4, b10);
  b10 = __builtin_fmaf(q.e10, p.e0, b10);
  b10 = __builtin_fmaf(q.e9, p.e3, b10);
  f32_t a11 = -(q.e6 * p.e13);
  a11 = __builtin_fmaf(-q.e4, p.e15, a11);
  a11 = __builtin_fmaf(-q.e1, p.e10, a11);
  a11 = __builtin_fmaf(q.e7, p.e12, a11);
  a11 = __builtin_fmaf(q.e5, p.e14, a11);
  a11 = __builtin_fmaf(q.e3, p.e8, a11);
  a11 = __builtin_fmaf(q.e2, p.e9, a11);
  a11 = __builtin_fmaf(q.e0, p.e11, a11);
  f32_t b11 = -(q.e14 * p.e5);
  b11 = __builtin_fmaf(-q.e12, p.e7, b11);
  b11 = __builtin_fmaf(-q.e9, p.e2, b11);
  b11 = __builtin_fmaf(-q.e8, p.e3, b11);
  b11 = __builtin_fmaf(q.e15, p.e4, b11);
  b11 = __builtin_fmaf(q.e13, p.e6, b11);
  b11 = __builtin_fmaf(q.e11, p.e0, b11);
  b11 = __builtin_fmaf(q.e10, p.e1, b11);
  f32_t a12 = -(q.e7 * p.e11);
  a12 = __builtin_fmaf(-q.e6, p.e10, a12);
  a12 = __builtin_fmaf(-q.e5, p.e9, a12);
  a12 = __builtin_fmaf(q.e4, p.e8, a12);
  a12 = __builtin_fmaf(q.e3, p.e15, a12);
  a12 = __builtin_fmaf(q.e2, p.e14, a12);
  a12 = __builtin_fmaf(q.e1, p.e13, a12);
  a12 = __builtin_fmaf(q.e0, p.e12, a12);
  f32_t b12 = -(q.e15 * p.e3);
  b12 = __builtin_fmaf(-q.e14, p.e2, b12);
  b12 = __builtin_fmaf(-q.e13, p.e1, b12);
  b12 = __builtin_fmaf(-q.e8, p.e4, b12);
  b12 = __builtin_fmaf(q.e12, p.e0, b12);
  b12 = __builtin_fmaf(q.e11, p.e7, b12);
  b12 = __builtin_fmaf(q.e10, p.e6, b12);
  b12 = __builtin_fmaf(q.e9, p.e5, b12);
  f32_t a13 = -(q.e7 * p.e10);
  a13 = __builtin_fmaf(-q.e3, p.e14, a13);
  a13 = __builtin_fmaf(-q.e1, p.e12, a13);
  a13 = __builtin_fmaf(q.e6, p.e11, a13);
  a13 = __builtin_fmaf(q.e5, p.e8, a13);
  a13 = __builtin_fmaf(q.e4, p.e9, a13);
  a13 = __builtin_fmaf(q.e2, p.e15, a13);
  a13 = __builtin_fmaf(q.e0, p.e13, a13);
  f32_t b13 = -(q.e15 * p.e2);
  b13 = __builtin_fmaf(-q.e11, p.e6, b13);
  b13 = __builtin_fmaf(-q.e9, p.e4, b13);
  b13 = __builtin_fmaf(-q.e8, p.e5, b13);
  b13 = __builtin_fmaf(q.e14, p.e3, b13);
  b13 = __builtin_fmaf(q.e13, p.e0, b13);
  b13 = __builtin_fmaf(q.e12, p.e1, b13);
  b13 = __builtin_fmaf(q.e10, p.e7, b13);
  f32_t a14 = -(q.e5 * p.e11);
  a14 = __builtin_fmaf(-q.e2, p.e12, a14);
  a14 = __builtin_fmaf(-q.e1, p.e15, a14);
  a14 = __builtin_fmaf(q.e7, p.e9, a14);
  a14 = __builtin_fmaf(q.e6, p.e8, a14);
  a14 = __builtin_fmaf(q.e4, p.e10, a14);
  a14 = __builtin_fmaf(q.e3, p.e13, a14);
  a14 = __builtin_fmaf(q.e0, p.e14, a14);
  f32_t b14 = -(q.e13 * p.e3);
  b14 = __builtin_fmaf(-q.e10, p.e4, b14);
  b14 = __builtin_fmaf(-q.e9, p.e7, b14);
  b14 = __builtin_fmaf(-q.e8, p.e6, b14);
  b14 = __builtin_fmaf(q.e15, p.e1, b14);
  b14 = __builtin_fmaf(q.e14, p.e0, b14);
  b14 = __builtin_fmaf(q.e12, p.e2, b14);
  b14 = __builtin_fmaf(q.e11, p.e5, b14);
  f32_t a15 = -(q.e6 * p.e9);
  a15 = __builtin_fmaf(-q.e3, p.e12, a15);
  a15 = __builtin_fmaf(-q.e2, p.e13, a15);
  a15 = __builtin_fmaf(q.e7, p.e8, a15);
  a15 = __builtin_fmaf(q.e5, p.e10, a15);
  a15 = __builtin_fmaf(q.e4, p.e11, a15);
  a15 = __builtin_fmaf(q.e1, p.e14, a15);
  a15 = __builtin_fmaf(q.e0, p.e15, a15);
  f32_t b15 = -(q.e14 * p.e1);
  b15 = __builtin_fmaf(-q.e11, p.e4, b15);
  b15 = __builtin_fmaf(-q.e10, p.e5, b15);
  b15 = __builtin_fmaf(-q.e8, p.e7, b15);
  b15 = __builtin_fmaf(q.e15, p.e0, b15);
  b15 = __builtin_fmaf(q.e13, p.e2, b15);
  b15 = __builtin_fmaf(q.e12, p.e3, b15);
  b15 = __builtin_fmaf(q.e9, p.e6, b15);

  return (s32_t){
    .e0 = a0 - b0,
    .e1 = a1 + b1,
    .e2 = a2 + b2,
    .e3 = a3 + b3,
    .e4 = a4 + b4,
    .e5 = a5 + b5,
    .e6 = a6 + b6,
    .e7 = a7 + b7,
    .e8 = b8 - a8,
    .e9 = a9 + b9,
    .e10 = a10 + b10,
    .e11 = a11 + b11,
    .e12 = a12 + b12,
    .e13 = a13 + b13,
    .e14 = a14 + b14,
    .e15 = a15 + b15,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s64_t s64_mul(s64_t const q, s64_t const p) {
  f64_t a0 = -(q.e7 * p.e7);
  a0 = __builtin_fma(-q.e6, p.e6, a0);
  a0 = __builtin_fma(-q.e5, p.e5, a0);
  a0 = __builtin_fma(-q.e4, p.e4, a0);
  a0 = __builtin_fma(-q.e3, p.e3, a0);
  a0 = __builtin_fma(-q.e2, p.e2, a0);
  a0 = __builtin_fma(-q.e1, p.e1, a0);
  a0 = __builtin_fma(q.e0, p.e0, a0);
  f64_t b0 = q.e15 * p.e15;
  b0 = __builtin_fma(q.e14, p.e14, b0);
  b0 = __builtin_fma(q.e13, p.e13, b0);
  b0 = __builtin_fma(q.e12, p.e12, b0);
  b0 = __builtin_fma(q.e11, p.e11, b0);
  b0 = __builtin_fma(q.e10, p.e10, b0);
  b0 = __builtin_fma(q.e9, p.e9, b0);
  b0 = __builtin_fma(q.e8, p.e8, b0);
  f64_t a1 = -(q.e6 * p.e7);
  a1 = __builtin_fma(-q.e5, p.e4, a1);
  a1 = __builtin_fma(-q.e3, p.e2, a1);
  a1 = __builtin_fma(q.e7, p.e6, a1);
  a1 = __builtin_fma(q.e4, p.e5, a1);
  a1 = __builtin_fma(q.e2, p.e3, a1);
  a1 = __builtin_fma(q.e1, p.e0, a1);
  a1 = __builtin_fma(q.e0, p.e1, a1);
  f64_t b1 = -(q.e15 * p.e14);
  b1 = __builtin_fma(-q.e12, p.e13, b1);
  b1 = __builtin_fma(-q.e10, p.e11, b1);
  b1 = __builtin_fma(-q.e9, p.e8, b1);
  b1 = __builtin_fma(q.e14, p.e15, b1);
  b1 = __builtin_fma(q.e13, p.e12, b1);
  b1 = __builtin_fma(q.e11, p.e10, b1);
  b1 = __builtin_fma(q.e8, p.e9, b1);
  f64_t a2 = -(q.e7 * p.e5);
  a2 = __builtin_fma(-q.e6, p.e4, a2);
  a2 = __builtin_fma(-q.e1, p.e3, a2);
  a2 = __builtin_fma(q.e5, p.e7, a2);
  a2 = __builtin_fma(q.e4, p.e6, a2);
  a2 = __builtin_fma(q.e3, p.e1, a2);
  a2 = __builtin_fma(q.e2, p.e0, a2);
  a2 = __builtin_fma(q.e0, p.e2, a2);
  f64_t b2 = -(q.e13 * p.e15);
  b2 = __builtin_fma(-q.e12, p.e14, b2);
  b2 = __builtin_fma(-q.e11, p.e9, b2);
  b2 = __builtin_fma(-q.e10, p.e8, b2);
  b2 = __builtin_fma(q.e15, p.e13, b2);
  b2 = __builtin_fma(q.e14, p.e12, b2);
  b2 = __builtin_fma(q.e9, p.e11, b2);
  b2 = __builtin_fma(q.e8, p.e10, b2);
  f64_t a3 = -(q.e7 * p.e4);
  a3 = __builtin_fma(-q.e5, p.e6, a3);
  a3 = __builtin_fma(-q.e2, p.e1, a3);
  a3 = __builtin_fma(q.e6, p.e5, a3);
  a3 = __builtin_fma(q.e4, p.e7, a3);
  a3 = __builtin_fma(q.e3, p.e0, a3);
  a3 = __builtin_fma(q.e1, p.e2, a3);
  a3 = __builtin_fma(q.e0, p.e3, a3);
  f64_t b3 = -(q.e14 * p.e13);
  b3 = __builtin_fma(-q.e12, p.e15, b3);
  b3 = __builtin_fma(-q.e11, p.e8, b3);
  b3 = __builtin_fma(-q.e9, p.e10, b3);
  b3 = __builtin_fma(q.e15, p.e12, b3);
  b3 = __builtin_fma(q.e13, p.e14, b3);
  b3 = __builtin_fma(q.e10, p.e9, b3);
  b3 = __builtin_fma(q.e8, p.e11, b3);
  f64_t a4 = -(q.e3 * p.e7);
  a4 = __builtin_fma(-q.e2, p.e6, a4);
  a4 = __builtin_fma(-q.e1, p.e5, a4);
  a4 = __builtin_fma(q.e7, p.e3, a4);
  a4 = __builtin_fma(q.e6, p.e2, a4);
  a4 = __builtin_fma(q.e5, p.e1, a4);
  a4 = __builtin_fma(q.e4, p.e0, a4);
  a4 = __builtin_fma(q.e0, p.e4, a4);
  f64_t b4 = -(q.e15 * p.e11);
  b4 = __builtin_fma(-q.e14, p.e10, b4);
  b4 = __builtin_fma(-q.e13, p.e9, b4);
  b4 = __builtin_fma(-q.e12, p.e8, b4);
  b4 = __builtin_fma(q.e11, p.e15, b4);
  b4 = __builtin_fma(q.e10, p.e14, b4);
  b4 = __builtin_fma(q.e9, p.e13, b4);
  b4 = __builtin_fma(q.e8, p.e12, b4);
  f64_t a5 = -(q.e6 * p.e3);
  a5 = __builtin_fma(-q.e4, p.e1, a5);
  a5 = __builtin_fma(-q.e2, p.e7, a5);
  a5 = __builtin_fma(q.e7, p.e2, a5);
  a5 = __builtin_fma(q.e5, p.e0, a5);
  a5 = __builtin_fma(q.e3, p.e6, a5);
  a5 = __builtin_fma(q.e1, p.e4, a5);
  a5 = __builtin_fma(q.e0, p.e5, a5);
  f64_t b5 = -(q.e15 * p.e10);
  b5 = __builtin_fma(-q.e13, p.e8, b5);
  b5 = __builtin_fma(-q.e11, p.e14, b5);
  b5 = __builtin_fma(-q.e9, p.e12, b5);
  b5 = __builtin_fma(q.e14, p.e11, b5);
  b5 = __builtin_fma(q.e12, p.e9, b5);
  b5 = __builtin_fma(q.e10, p.e15, b5);
  b5 = __builtin_fma(q.e8, p.e13, b5);
  f64_t a6 = -(q.e7 * p.e1);
  a6 = __builtin_fma(-q.e4, p.e2, a6);
  a6 = __builtin_fma(-q.e3, p.e5, a6);
  a6 = __builtin_fma(q.e6, p.e0, a6);
  a6 = __builtin_fma(q.e5, p.e3, a6);
  a6 = __builtin_fma(q.e2, p.e4, a6);
  a6 = __builtin_fma(q.e1, p.e7, a6);
  a6 = __builtin_fma(q.e0, p.e6, a6);
  f64_t b6 = -(q.e14 * p.e8);
  b6 = __builtin_fma(-q.e13, p.e11, b6);
  b6 = __builtin_fma(-q.e10, p.e12, b6);
  b6 = __builtin_fma(-q.e9, p.e15, b6);
  b6 = __builtin_fma(q.e15, p.e9, b6);
  b6 = __builtin_fma(q.e12, p.e10, b6);
  b6 = __builtin_fma(q.e11, p.e13, b6);
  b6 = __builtin_fma(q.e8, p.e14, b6);
  f64_t a7 = -(q.e5 * p.e2);
  a7 = __builtin_fma(-q.e4, p.e3, a7);
  a7 = __builtin_fma(-q.e1, p.e6, a7);
  a7 = __builtin_fma(q.e7, p.e0, a7);
  a7 = __builtin_fma(q.e6, p.e1, a7);
  a7 = __builtin_fma(q.e3, p.e4, a7);
  a7 = __builtin_fma(q.e2, p.e5, a7);
  a7 = __builtin_fma(q.e0, p.e7, a7);
  f64_t b7 = -(q.e15 * p.e8);
  b7 = __builtin_fma(-q.e14, p.e9, b7);
  b7 = __builtin_fma(-q.e11, p.e12, b7);
  b7 = __builtin_fma(-q.e10, p.e13, b7);
  b7 = __builtin_fma(q.e13, p.e10, b7);
  b7 = __builtin_fma(q.e12, p.e11, b7);
  b7 = __builtin_fma(q.e9, p.e14, b7);
  b7 = __builtin_fma(q.e8, p.e15, b7);
  f64_t a8 = -(q.e0 * p.e8);
  a8 = __builtin_fma(q.e7, p.e15, a8);
  a8 = __builtin_fma(q.e6, p.e14, a8);
  a8 = __builtin_fma(q.e5, p.e13, a8);
  a8 = __builtin_fma(q.e4, p.e12, a8);
  a8 = __builtin_fma(q.e3, p.e11, a8);
  a8 = __builtin_fma(q.e2, p.e10, a8);
  a8 = __builtin_fma(q.e1, p.e9, a8);
  f64_t b8 = q.e15 * p.e7;
  b8 = __builtin_fma(q.e14, p.e6, b8);
  b8 = __builtin_fma(q.e13, p.e5, b8);
  b8 = __builtin_fma(q.e12, p.e4, b8);
  b8 = __builtin_fma(q.e11, p.e3, b8);
  b8 = __builtin_fma(q.e10, p.e2, b8);
  b8 = __builtin_fma(q.e9, p.e1, b8);
  b8 = __builtin_fma(q.e8, p.e0, b8);
  f64_t a9 = -(q.e7 * p.e14);
  a9 = __builtin_fma(-q.e4, p.e13, a9);
  a9 = __builtin_fma(-q.e2, p.e11, a9);
  a9 = __builtin_fma(q.e6, p.e15, a9);
  a9 = __builtin_fma(q.e5, p.e12, a9);
  a9 = __builtin_fma(q.e3, p.e10, a9);
  a9 = __builtin_fma(q.e1, p.e8, a9);
  a9 = __builtin_fma(q.e0, p.e9, a9);
  f64_t b9 = -(q.e15 * p.e6);
  b9 = __builtin_fma(-q.e12, p.e5, b9);
  b9 = __builtin_fma(-q.e10, p.e3, b9);
  b9 = __builtin_fma(-q.e8, p.e1, b9);
  b9 = __builtin_fma(q.e14, p.e7, b9);
  b9 = __builtin_fma(q.e13, p.e4, b9);
  b9 = __builtin_fma(q.e11, p.e2, b9);
  b9 = __builtin_fma(q.e9, p.e0, b9);
  f64_t a10 = -(q.e5 * p.e15);
  a10 = __builtin_fma(-q.e4, p.e14, a10);
  a10 = __builtin_fma(-q.e3, p.e9, a10);
  a10 = __builtin_fma(q.e7, p.e13, a10);
  a10 = __builtin_fma(q.e6, p.e12, a10);
  a10 = __builtin_fma(q.e2, p.e8, a10);
  a10 = __builtin_fma(q.e1, p.e11, a10);
  a10 = __builtin_fma(q.e0, p.e10, a10);
  f64_t b10 = -(q.e13 * p.e7);
  b10 = __builtin_fma(-q.e12, p.e6, b10);
  b10 = __builtin_fma(-q.e11, p.e1, b10);
  b10 = __builtin_fma(-q.e8, p.e2, b10);
  b10 = __builtin_fma(q.e15, p.e5, b10);
  b10 = __builtin_fma(q.e14, p.e4, b10);
  b10 = __builtin_fma(q.e10, p.e0, b10);
  b10 = __builtin_fma(q.e9, p.e3, b10);
  f64_t a11 = -(q.e6 * p.e13);
  a11 = __builtin_fma(-q.e4, p.e15, a11);
  a11 = __builtin_fma(-q.e1, p.e10, a11);
  a11 = __builtin_fma(q.e7, p.e12, a11);
  a11 = __builtin_fma(q.e5, p.e14, a11);
  a11 = __builtin_fma(q.e3, p.e8, a11);
  a11 = __builtin_fma(q.e2, p.e9, a11);
  a11 = __builtin_fma(q.e0, p.e11, a11);
  f64_t b11 = -(q.e14 * p.e5);
  b11 = __builtin_fma(-q.e12, p.e7, b11);
  b11 = __builtin_fma(-q.e9, p.e2, b11);
  b11 = __builtin_fma(-q.e8, p.e3, b11);
  b11 = __builtin_fma(q.e15, p.e4, b11);
  b11 = __builtin_fma(q.e13, p.e6, b11);
  b11 = __builtin_fma(q.e11, p.e0, b11);
  b11 = __builtin_fma(q.e10, p.e1, b11);
  f64_t a12 = -(q.e7 * p.e11);
  a12 = __builtin_fma(-q.e6, p.e10, a12);
  a12 = __builtin_fma(-q.e5, p.e9, a12);
  a12 = __builtin_fma(q.e4, p.e8, a12);
  a12 = __builtin_fma(q.e3, p.e15, a12);
  a12 = __builtin_fma(q.e2, p.e14, a12);
  a12 = __builtin_fma(q.e1, p.e13, a12);
  a12 = __builtin_fma(q.e0, p.e12, a12);
  f64_t b12 = -(q.e15 * p.e3);
  b12 = __builtin_fma(-q.e14, p.e2, b12);
  b12 = __builtin_fma(-q.e13, p.e1, b12);
  b12 = __builtin_fma(-q.e8, p.e4, b12);
  b12 = __builtin_fma(q.e12, p.e0, b12);
  b12 = __builtin_fma(q.e11, p.e7, b12);
  b12 = __builtin_fma(q.e10, p.e6, b12);
  b12 = __builtin_fma(q.e9, p.e5, b12);
  f64_t a13 = -(q.e7 * p.e10);
  a13 = __builtin_fma(-q.e3, p.e14, a13);
  a13 = __builtin_fma(-q.e1, p.e12, a13);
  a13 = __builtin_fma(q.e6, p.e11, a13);
  a13 = __builtin_fma(q.e5, p.e8, a13);
  a13 = __builtin_fma(q.e4, p.e9, a13);
  a13 = __builtin_fma(q.e2, p.e15, a13);
  a13 = __builtin_fma(q.e0, p.e13, a13);
  f64_t b13 = -(q.e15 * p.e2);
  b13 = __builtin_fma(-q.e11, p.e6, b13);
  b13 = __builtin_fma(-q.e9, p.e4, b13);
  b13 = __builtin_fma(-q.e8, p.e5, b13);
  b13 = __builtin_fma(q.e14, p.e3, b13);
  b13 = __builtin_fma(q.e13, p.e0, b13);
  b13 = __builtin_fma(q.e12, p.e1, b13);
  b13 = __builtin_fma(q.e10, p.e7, b13);
  f64_t a14 = -(q.e5 * p.e11);
  a14 = __builtin_fma(-q.e2, p.e12, a14);
  a14 = __builtin_fma(-q.e1, p.e15, a14);
  a14 = __builtin_fma(q.e7, p.e9, a14);
  a14 = __builtin_fma(q.e6, p.e8, a14);
  a14 = __builtin_fma(q.e4, p.e10, a14);
  a14 = __builtin_fma(q.e3, p.e13, a14);
  a14 = __builtin_fma(q.e0, p.e14, a14);
  f64_t b14 = -(q.e13 * p.e3);
  b14 = __builtin_fma(-q.e10, p.e4, b14);
  b14 = __builtin_fma(-q.e9, p.e7, b14);
  b14 = __builtin_fma(-q.e8, p.e6, b14);
  b14 = __builtin_fma(q.e15, p.e1, b14);
  b14 = __builtin_fma(q.e14, p.e0, b14);
  b14 = __builtin_fma(q.e12, p.e2, b14);
  b14 = __builtin_fma(q.e11, p.e5, b14);
  f64_t a15 = -(q.e6 * p.e9);
  a15 = __builtin_fma(-q.e3, p.e12, a15);
  a15 = __builtin_fma(-q.e2, p.e13, a15);
  a15 = __builtin_fma(q.e7, p.e8, a15);
  a15 = __builtin_fma(q.e5, p.e10, a15);
  a15 = __builtin_fma(q.e4, p.e11, a15);
  a15 = __builtin_fma(q.e1, p.e14, a15);
  a15 = __builtin_fma(q.e0, p.e15, a15);
  f64_t b15 = -(q.e14 * p.e1);
  b15 = __builtin_fma(-q.e11, p.e4, b15);
  b15 = __builtin_fma(-q.e10, p.e5, b15);
  b15 = __builtin_fma(-q.e8, p.e7, b15);
  b15 = __builtin_fma(q.e15, p.e0, b15);
  b15 = __builtin_fma(q.e13, p.e2, b15);
  b15 = __builtin_fma(q.e12, p.e3, b15);
  b15 = __builtin_fma(q.e9, p.e6, b15);

  return (s64_t){
    .e0 = a0 - b0,
    .e1 = a1 + b1,
    .e2 = a2 + b2,
    .e3 = a3 + b3,
    .e4 = a4 + b4,
    .e5 = a5 + b5,
    .e6 = a6 + b6,
    .e7 = a7 + b7,
    .e8 = b8 - a8,
    .e9 = a9 + b9,
    .e10 = a10 + b10,
    .e11 = a11 + b11,
    .e12 = a12 + b12,
    .e13 = a13 + b13,
    .e14 = a14 + b14,
    .e15 = a15 + b15,
  };
}

// INFO: -> subtraction with a sedenion

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s32_t s32_sub(s32_t const q, s32_t const p) {
  return (s32_t){
    .e0 = q.e0 - p.e0,
    .e1 = q.e1 - p.e1,
    .e2 = q.e2 - p.e2,
    .e3 = q.e3 - p.e3,
    .e4 = q.e4 - p.e4,
    .e5 = q.e5 - p.e5,
    .e6 = q.e6 - p.e6,
    .e7 = q.e7 - p.e7,
    .e8 = q.e8 - p.e8,
    .e9 = q.e9 - p.e9,
    .e10 = q.e10 - p.e10,
    .e11 = q.e11 - p.e11,
    .e12 = q.e12 - p.e12,
    .e13 = q.e13 - p.e13,
    .e14 = q.e14 - p.e14,
    .e15 = q.e15 - p.e15,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline s64_t s64_sub(s64_t const q, s64_t const p) {
  return (s64_t){
    .e0 = q.e0 - p.e0,
    .e1 = q.e1 - p.e1,
    .e2 = q.e2 - p.e2,
    .e3 = q.e3 - p.e3,
    .e4 = q.e4 - p.e4,
    .e5 = q.e5 - p.e5,
    .e6 = q.e6 - p.e6,
    .e7 = q.e7 - p.e7,
    .e8 = q.e8 - p.e8,
    .e9 = q.e9 - p.e9,
    .e10 = q.e10 - p.e10,
    .e11 = q.e11 - p.e11,
    .e12 = q.e12 - p.e12,
    .e13 = q.e13 - p.e13,
    .e14 = q.e14 - p.e14,
    .e15 = q.e15 - p.e15,
  };
}

// INFO: -> subtraction with a scalar

// INFO: -> trigonometric function: cosine
// INFO: -> trigonometric function: cotangent
// INFO: -> trigonometric function: cosecant
// INFO: -> trigonometric function: secant
// INFO: -> trigonometric function: sine
// INFO: -> trigonometric function: tangent

// INFO: -> trigonometric function: inverse cosine
// INFO: -> trigonometric function: inverse cotangent
// INFO: -> trigonometric function: inverse cosecant
// INFO: -> trigonometric function: inverse secant
// INFO: -> trigonometric function: inverse sine
// INFO: -> trigonometric function: inverse tangent

// INFO: -> trigonometric function: hyperbolic cosine
// INFO: -> trigonometric function: hyperbolic cotangent
// INFO: -> trigonometric function: hyperbolic cosecant
// INFO: -> trigonometric function: hyperbolic secant
// INFO: -> trigonometric function: hyperbolic sine
// INFO: -> trigonometric function: hyperbolic tangent

// INFO: -> trigonometric function: inverse hyperbolic cosine
// INFO: -> trigonometric function: inverse hyperbolic cotangent
// INFO: -> trigonometric function: inverse hyperbolic cosecant
// INFO: -> trigonometric function: inverse hyperbolic secant
// INFO: -> trigonometric function: inverse hyperbolic sine
// INFO: -> trigonometric function: inverse hyperbolic tangent

#endif
