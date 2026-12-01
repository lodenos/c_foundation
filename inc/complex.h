#ifndef COMPLEX_H
#define COMPLEX_H

#include "type.h"
#include "vector.h"

typedef struct c32_s c32_t;
typedef struct c64_s c64_t;

typedef struct c32_soa_s c32_soa_t;
typedef struct c64_soa_s c64_soa_t;

typedef struct c32_v2_s c32_v2_t;
typedef struct c64_v2_s c64_v2_t;

struct [[gnu::aligned(8)]] c32_s {
  union {
    struct {
      f32_t r;
      f32_t i;
    };
    struct {
      f32_t re;
      f32_t im;
    };
    struct {
      f32_t real;
      f32_t imaginary;
    };
  };
};

struct [[gnu::aligned(16)]] c64_s {
  union {
    struct {
      f64_t r;
      f64_t i;
    };
    struct {
      f64_t re;
      f64_t im;
    };
    struct {
      f64_t real;
      f64_t imaginary;
    };
  };
};

struct c32_soa_s {
  union {
    struct {
      f32_t* r;
      f32_t* i;
    };
    struct {
      f32_t* re;
      f32_t* im;
    };
    struct {
      f32_t* real;
      f32_t* imaginary;
    };
  };
  u64_t size;
};

struct c64_soa_s {
  union {
    struct {
      f64_t* r;
      f64_t* i;
    };
    struct {
      f64_t* re;
      f64_t* im;
    };
    struct {
      f64_t* real;
      f64_t* imaginary;
    };
  };
  u64_t size;
};

struct [[gnu::aligned(16)]] c32_v2_s {
  union {
    struct {
      c32_t a;
      c32_t b;
    };
    struct {
      c32_t start;
      c32_t stop;
    };
  };
};

struct [[gnu::aligned(32)]] c64_v2_s {
  union {
    struct {
      c64_t a;
      c64_t b;
    };
    struct {
      c64_t start;
      c64_t stop;
    };
  };
};

// INFO: -> absolute value | modulus | norm

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline f32_t c32_abs(c32_t const z) {
  return __builtin_hypotf(z.r, z.i);
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline f64_t c64_abs(c64_t const z) {
  return __builtin_hypot(z.r, z.i);
}

// INFO: ->

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f32_t c32_im_abs(c32_t const z) {
  return __builtin_fabsf(z.i);
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f64_t c64_im_abs(c64_t const z) {
  return __builtin_fabs(z.i);
}

// INFO: -> absolute square | squared modulus

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f32_t c32_abs_2(c32_t const z) {
  return __builtin_fmaf(z.r, z.r, z.i * z.i);
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f64_t c64_abs_2(c64_t const z) {
  return __builtin_fma(z.r, z.r, z.i * z.i);
}

// INFO: ->

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f32_t c32_im_abs_2(c32_t const q) {
  return q.i * q.i;
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline f64_t c64_im_abs_2(c64_t const q) {
  return q.i * q.i;
}

// INFO: -> addition with a complex

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_add(c32_t const z, c32_t const w) {
  return (c32_t){
    .r = z.r + w.r,
    .i = z.i + w.i,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_add(c64_t const z, c64_t const w) {
  return (c64_t){
    .r = z.r + w.r,
    .i = z.i + w.i,
  };
}

// INFO: -> addition with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_add_s(c32_t const z, f32_t const s) {
  return (c32_t){
    .r = z.r + s,
    .i = z.i,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_add_s(c64_t const z, f64_t const s) {
  return (c64_t){
    .r = z.r + s,
    .i = z.i,
  };
}

// INFO: -> argument

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline f32_t c32_arg(c32_t const z) {
  return __builtin_atan2f(z.i, z.r);
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline f64_t c64_arg(c64_t const z) {
  return __builtin_atan2(z.i, z.r);
}

// INFO: -> conjugate

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_conj(c32_t const z) {
  return (c32_t){
    .r = z.r,
    .i = -z.i,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_conj(c64_t const z) {
  return (c64_t){
    .r = z.r,
    .i = -z.i,
  };
}

// INFO: -> division with a complex

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_div(c32_t const z, c32_t const w) {
  f32_t const inv = 1.0f / __builtin_fmaf(w.r, w.r, w.i * w.i);

  return (c32_t){
    .r = __builtin_fmaf(z.r, w.r, z.i * w.i) * inv,
    .i = __builtin_fmaf(z.i, w.r, -(z.r * w.i)) * inv,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_div(c64_t const z, c64_t const w) {
  f64_t const inv = 1.0 / __builtin_fma(w.r, w.r, w.i * w.i);

  return (c64_t){
    .r = __builtin_fma(z.r, w.r, z.i * w.i) * inv,
    .i = __builtin_fma(z.i, w.r, -(z.r * w.i)) * inv,
  };
}

// INFO: -> division with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_div_s(c32_t const z, f32_t const s) {
  f32_t const inv = 1.0f / s;

  return (c32_t){
    .r = z.r * inv,
    .i = z.i * inv,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_div_s(c64_t const z, f64_t const s) {
  f64_t const inv = 1.0 / s;

  return (c64_t){
    .r = z.r * inv,
    .i = z.i * inv,
  };
}

// INFO: -> exponential

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_e(c32_t const z) {
  f32_t const r = __builtin_expf(z.r);

  return (c32_t){
    .r = r * __builtin_cosf(z.i),
    .i = r * __builtin_sinf(z.i),
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_e(c64_t const z) {
  f64_t const r = __builtin_exp(z.r);

  return (c64_t){
    .r = r * __builtin_cos(z.i),
    .i = r * __builtin_sin(z.i),
  };
}

// INFO: -> natural logarithm

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_ln(c32_t const z) {
  f32_t const abs_2 = __builtin_fmaf(z.r, z.r, z.i * z.i);

  return (c32_t){
    .r = 0.5f * __builtin_logf(abs_2),
    .i = __builtin_atan2f(z.i, z.r),
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_ln(c64_t const z) {
  f64_t const abs_2 = __builtin_fma(z.r, z.r, z.i * z.i);

  return (c64_t){
    .r = 0.5 * __builtin_log(abs_2),
    .i = __builtin_atan2(z.i, z.r),
  };
}

// INFO: -> multiplication with a complex

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_mul(c32_t const z, c32_t const w) {
  return (c32_t){
    .r = __builtin_fmaf(z.r, w.r, -(z.i * w.i)),
    .i = __builtin_fmaf(z.r, w.i, z.i * w.r),
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_mul(c64_t const z, c64_t const w) {
  return (c64_t){
    .r = __builtin_fma(z.r, w.r, -(z.i * w.i)),
    .i = __builtin_fma(z.r, w.i, z.i * w.r),
  };
}

// INFO: -> multiplication with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_mul_s(c32_t const z, f32_t const s) {
  return (c32_t){
    .r = z.r * s,
    .i = z.i * s,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_mul_s(c64_t const z, f64_t const s) {
  return (c64_t){
    .r = z.r * s,
    .i = z.i * s,
  };
}

// INFO: -> power with a complex

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_pow(c32_t const z, c32_t const w) {
  return c32_e(c32_mul(w, c32_ln(z)));
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_pow(c64_t const z, c64_t const w) {
  return c64_e(c64_mul(w, c64_ln(z)));
}

// INFO: -> power with a scalar

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_pow_s(c32_t const z, f32_t const s) {
  f32_t const abs_2 = __builtin_fmaf(z.r, z.r, z.i * z.i);
  f32_t const r = __builtin_expf(0.5f * s * __builtin_logf(abs_2));
  f32_t const phi = s * __builtin_atan2f(z.i, z.r);

  return (c32_t){
    .r = r * __builtin_cosf(phi),
    .i = r * __builtin_sinf(phi),
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_pow_s(c64_t const z, f64_t const s) {
  f64_t const abs_2 = __builtin_fma(z.r, z.r, z.i * z.i);
  f64_t const r = __builtin_exp(0.5 * s * __builtin_log(abs_2));
  f64_t const phi = s * __builtin_atan2(z.i, z.r);

  return (c64_t){
    .r = r * __builtin_cos(phi),
    .i = r * __builtin_sin(phi),
  };
}

// INFO: -> subtraction with a complex

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_sub(c32_t const z, c32_t const w) {
  return (c32_t){
    .r = z.r - w.r,
    .i = z.i - w.i,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_sub(c64_t const z, c64_t const w) {
  return (c64_t){
    .r = z.r - w.r,
    .i = z.i - w.i,
  };
}

// INFO: -> subtraction with a scalar

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c32_t c32_sub_s(c32_t const z, f32_t const s) {
  return (c32_t){
    .r = z.r - s,
    .i = z.i,
  };
}

[[nodiscard, gnu::const, gnu::hot, gnu::always_inline]]
static inline c64_t c64_sub_s(c64_t const z, f64_t const s) {
  return (c64_t){
    .r = z.r - s,
    .i = z.i,
  };
}

// INFO: -> square root

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_sqrt(c32_t const z) {
  f32_t const abs = __builtin_hypotf(z.r, z.i);
  f32_t const t = __builtin_sqrtf(0.5f * (abs + __builtin_fabsf(z.r)));
  f32_t const s = (t > 0.0f) ? (0.5f * z.i) / t : 0.0f;

  return (c32_t){
    .r = (z.r >= 0.0f) ? t : __builtin_fabsf(s),
    .i = (z.r >= 0.0f) ? s : __builtin_copysignf(t, z.i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_sqrt(c64_t const z) {
  f64_t const abs = __builtin_hypot(z.r, z.i);
  f64_t const t = __builtin_sqrt(0.5 * (abs + __builtin_fabs(z.r)));
  f64_t const s = (t > 0.0) ? (0.5 * z.i) / t : 0.0;

  return (c64_t){
    .r = (z.r >= 0.0) ? t : __builtin_fabs(s),
    .i = (z.r >= 0.0) ? s : __builtin_copysign(t, z.i),
  };
}

// INFO: -> trigonometric function: cosine

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_cos(c32_t const z) {
  f32_t const em = __builtin_expm1f(z.i);
  f32_t const e = em + 1.0f;
  f32_t const e_inv = 1.0f / e;
  f32_t const sin_h = 0.5f * (em + em * e_inv);
  f32_t const cos_h = 0.5f * (e + e_inv);

  return (c32_t){
    .r = __builtin_cosf(z.r) * cos_h,
    .i = -(__builtin_sinf(z.r) * sin_h),
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_cos(c64_t const z) {
  f64_t const em = __builtin_expm1(z.i);
  f64_t const e = em + 1.0;
  f64_t const e_inv = 1.0 / e;
  f64_t const sin_h = 0.5 * (em + em * e_inv);
  f64_t const cos_h = 0.5 * (e + e_inv);

  return (c64_t){
    .r = __builtin_cos(z.r) * cos_h,
    .i = -(__builtin_sin(z.r) * sin_h),
  };
}

// INFO: -> trigonometric function: cotangent

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_cot(c32_t const z) {
  f32_t const s = __builtin_sinf(z.r);
  f32_t const c = __builtin_cosf(z.r);
  f32_t const sh = __builtin_sinhf(z.i);
  f32_t const ch = __builtin_coshf(z.i);
  f32_t const inv = 1.0f / __builtin_fmaf(s, s, sh * sh);

  return (c32_t){
    .r = s * c * inv,
    .i = -(sh * ch) * inv,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_cot(c64_t const z) {
  f64_t const s = __builtin_sin(z.r);
  f64_t const c = __builtin_cos(z.r);
  f64_t const sh = __builtin_sinh(z.i);
  f64_t const ch = __builtin_cosh(z.i);
  f64_t const inv = 1.0 / __builtin_fma(s, s, sh * sh);

  return (c64_t){
    .r = s * c * inv,
    .i = -(sh * ch) * inv,
  };
}

// INFO: -> trigonometric function: cosecant

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_csc(c32_t const z) {
  f32_t const s = __builtin_sinf(z.r);
  f32_t const c = __builtin_cosf(z.r);
  f32_t const sh = __builtin_sinhf(z.i);
  f32_t const ch = __builtin_coshf(z.i);
  f32_t const inv = 1.0f / __builtin_fmaf(s, s, sh * sh);

  return (c32_t){
    .r = s * ch * inv,
    .i = -(c * sh) * inv,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_csc(c64_t const z) {
  f64_t const s = __builtin_sin(z.r);
  f64_t const c = __builtin_cos(z.r);
  f64_t const sh = __builtin_sinh(z.i);
  f64_t const ch = __builtin_cosh(z.i);
  f64_t const inv = 1.0 / __builtin_fma(s, s, sh * sh);

  return (c64_t){
    .r = s * ch * inv,
    .i = -(c * sh) * inv,
  };
}

// INFO: -> trigonometric function: secant

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_sec(c32_t const z) {
  f32_t const s = __builtin_sinf(z.r);
  f32_t const c = __builtin_cosf(z.r);
  f32_t const sh = __builtin_sinhf(z.i);
  f32_t const ch = __builtin_coshf(z.i);
  f32_t const inv = 1.0f / __builtin_fmaf(c, c, sh * sh);

  return (c32_t){
    .r = c * ch * inv,
    .i = s * sh * inv,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_sec(c64_t const z) {
  f64_t const s = __builtin_sin(z.r);
  f64_t const c = __builtin_cos(z.r);
  f64_t const sh = __builtin_sinh(z.i);
  f64_t const ch = __builtin_cosh(z.i);
  f64_t const inv = 1.0 / __builtin_fma(c, c, sh * sh);

  return (c64_t){
    .r = c * ch * inv,
    .i = s * sh * inv,
  };
}

// INFO: -> trigonometric function: sine

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_sin(c32_t const z) {
  return (c32_t){
    .r = __builtin_sinf(z.r) * __builtin_coshf(z.i),
    .i = __builtin_cosf(z.r) * __builtin_sinhf(z.i),
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_sin(c64_t const z) {
  return (c64_t){
    .r = __builtin_sin(z.r) * __builtin_cosh(z.i),
    .i = __builtin_cos(z.r) * __builtin_sinh(z.i),
  };
}

// INFO: -> trigonometric function: tangent

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_tan(c32_t const z) {
  f32_t const s = __builtin_sinf(z.r);
  f32_t const c = __builtin_cosf(z.r);
  f32_t const sh = __builtin_sinhf(z.i);
  f32_t const ch = __builtin_coshf(z.i);
  f32_t const inv = 1.0f / __builtin_fmaf(c, c, sh * sh);

  return (c32_t){
    .r = s * c * inv,
    .i = sh * ch * inv,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_tan(c64_t const z) {
  f64_t const s = __builtin_sin(z.r);
  f64_t const c = __builtin_cos(z.r);
  f64_t const sh = __builtin_sinh(z.i);
  f64_t const ch = __builtin_cosh(z.i);
  f64_t const inv = 1.0 / __builtin_fma(c, c, sh * sh);

  return (c64_t){
    .r = s * c * inv,
    .i = sh * ch * inv,
  };
}

// INFO: -> trigonometric function: hyperbolic cosine

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_cosh(c32_t const z) {
  return (c32_t){
    .r = __builtin_coshf(z.r) * __builtin_cosf(z.i),
    .i = __builtin_sinhf(z.r) * __builtin_sinf(z.i),
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_cosh(c64_t const z) {
  return (c64_t){
    .r = __builtin_cosh(z.r) * __builtin_cos(z.i),
    .i = __builtin_sinh(z.r) * __builtin_sin(z.i),
  };
}

// INFO: -> trigonometric function: hyperbolic cotangent

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_coth(c32_t const z) {
  f32_t const sh = __builtin_sinhf(z.r);
  f32_t const ch = __builtin_coshf(z.r);
  f32_t const s = __builtin_sinf(z.i);
  f32_t const c = __builtin_cosf(z.i);
  f32_t const inv = 1.0f / __builtin_fmaf(sh, sh, s * s);

  return (c32_t){
    .r = sh * ch * inv,
    .i = -(s * c) * inv,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_coth(c64_t const z) {
  f64_t const sh = __builtin_sinh(z.r);
  f64_t const ch = __builtin_cosh(z.r);
  f64_t const s = __builtin_sin(z.i);
  f64_t const c = __builtin_cos(z.i);
  f64_t const inv = 1.0 / __builtin_fma(sh, sh, s * s);

  return (c64_t){
    .r = sh * ch * inv,
    .i = -(s * c) * inv,
  };
}

// INFO: -> trigonometric function: hyperbolic cosecant

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_csch(c32_t const z) {
  f32_t const sh = __builtin_sinhf(z.r);
  f32_t const ch = __builtin_coshf(z.r);
  f32_t const s = __builtin_sinf(z.i);
  f32_t const c = __builtin_cosf(z.i);
  f32_t const inv = 1.0f / __builtin_fmaf(sh, sh, s * s);

  return (c32_t){
    .r = sh * c * inv,
    .i = -(ch * s) * inv,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_csch(c64_t const z) {
  f64_t const sh = __builtin_sinh(z.r);
  f64_t const ch = __builtin_cosh(z.r);
  f64_t const s = __builtin_sin(z.i);
  f64_t const c = __builtin_cos(z.i);
  f64_t const inv = 1.0 / __builtin_fma(sh, sh, s * s);

  return (c64_t){
    .r = sh * c * inv,
    .i = -(ch * s) * inv,
  };
}

// INFO: -> trigonometric function: hyperbolic secant

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_sech(c32_t const z) {
  f32_t const sh = __builtin_sinhf(z.r);
  f32_t const ch = __builtin_coshf(z.r);
  f32_t const s = __builtin_sinf(z.i);
  f32_t const c = __builtin_cosf(z.i);
  f32_t const inv = 1.0f / __builtin_fmaf(sh, sh, c * c);

  return (c32_t){
    .r = ch * c * inv,
    .i = -(sh * s) * inv,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_sech(c64_t const z) {
  f64_t const sh = __builtin_sinh(z.r);
  f64_t const ch = __builtin_cosh(z.r);
  f64_t const s = __builtin_sin(z.i);
  f64_t const c = __builtin_cos(z.i);
  f64_t const inv = 1.0 / __builtin_fma(sh, sh, c * c);

  return (c64_t){
    .r = ch * c * inv,
    .i = -(sh * s) * inv,
  };
}

// INFO: -> hyperbolic trigonometric function: sinus

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_sinh(c32_t const z) {
  return (c32_t){
    .r = __builtin_sinhf(z.r) * __builtin_cosf(z.i),
    .i = __builtin_coshf(z.r) * __builtin_sinf(z.i),
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_sinh(c64_t const z) {
  return (c64_t){
    .r = __builtin_sinh(z.r) * __builtin_cos(z.i),
    .i = __builtin_cosh(z.r) * __builtin_sin(z.i),
  };
}

// INFO: -> hyperbolic trigonometric function: tangent

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c32_t c32_tanh(c32_t const z) {
  f32_t const sh = __builtin_sinhf(z.r);
  f32_t const ch = __builtin_coshf(z.r);
  f32_t const s = __builtin_sinf(z.i);
  f32_t const c = __builtin_cosf(z.i);
  f32_t const inv = 1.0f / __builtin_fmaf(sh, sh, c * c);

  return (c32_t){
    .r = sh * ch * inv,
    .i = s * c * inv,
  };
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline c64_t c64_tanh(c64_t const z) {
  f64_t const sh = __builtin_sinh(z.r);
  f64_t const ch = __builtin_cosh(z.r);
  f64_t const s = __builtin_sin(z.i);
  f64_t const c = __builtin_cos(z.i);
  f64_t const inv = 1.0 / __builtin_fma(sh, sh, c * c);

  return (c64_t){
    .r = sh * ch * inv,
    .i = s * c * inv,
  };
}

// INFO: -> trigonometric function: inverse cosine

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_cos(c32_t const z) {
  c32_t const s_m = c32_sqrt((c32_t){.r = 1.0f - z.r, .i = -z.i});
  c32_t const s_p = c32_sqrt((c32_t){.r = 1.0f + z.r, .i = z.i});
  f32_t const d_i = __builtin_fmaf(s_p.r, s_m.i, -(s_p.i * s_m.r));

  return (c32_t){
    .r = 2.0f * __builtin_atan2f(s_m.r, s_p.r),
    .i = __builtin_asinhf(d_i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_cos(c64_t const z) {
  c64_t const s_m = c64_sqrt((c64_t){.r = 1.0 - z.r, .i = -z.i});
  c64_t const s_p = c64_sqrt((c64_t){.r = 1.0 + z.r, .i = z.i});
  f64_t const d_i = __builtin_fma(s_p.r, s_m.i, -(s_p.i * s_m.r));

  return (c64_t){
    .r = 2.0 * __builtin_atan2(s_m.r, s_p.r),
    .i = __builtin_asinh(d_i),
  };
}

// INFO: -> trigonometric function: inverse cotangent

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_cot(c32_t const z) {
  f32_t const y_abs = __builtin_fabsf(z.i);
  f32_t const den_r = __builtin_fmaf(z.r, z.r, (z.i - 1.0f) * (z.i + 1.0f));
  f32_t const den_i = __builtin_fmaf(z.r, z.r, (1.0f - y_abs) * (1.0f - y_abs));
  f32_t const im = 0.25f * __builtin_log1pf((4.0f * y_abs) / den_i);

  return (c32_t){
    .r = 0.5f * __builtin_atan2f(2.0f * z.r, den_r),
    .i = -__builtin_copysignf(im, z.i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_cot(c64_t const z) {
  f64_t const y_abs = __builtin_fabs(z.i);
  f64_t const den_r = __builtin_fma(z.r, z.r, (z.i - 1.0) * (z.i + 1.0));
  f64_t const den_i = __builtin_fma(z.r, z.r, (1.0 - y_abs) * (1.0 - y_abs));
  f64_t const im = 0.25 * __builtin_log1p((4.0 * y_abs) / den_i);

  return (c64_t){
    .r = 0.5 * __builtin_atan2(2.0 * z.r, den_r),
    .i = -__builtin_copysign(im, z.i),
  };
}

// INFO: -> trigonometric function: inverse cosecant

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_csc(c32_t const z) {
  f32_t const inv = 1.0f / __builtin_fmaf(z.r, z.r, z.i * z.i);
  c32_t const w = {.r = z.r * inv, .i = -z.i * inv};
  c32_t const s_m = c32_sqrt((c32_t){.r = 1.0f - w.r, .i = -w.i});
  c32_t const s_p = c32_sqrt((c32_t){.r = 1.0f + w.r, .i = w.i});
  f32_t const d_r = __builtin_fmaf(s_m.r, s_p.r, -(s_m.i * s_p.i));
  f32_t const d_i = __builtin_fmaf(s_m.r, s_p.i, -(s_m.i * s_p.r));

  return (c32_t){
    .r = __builtin_atan2f(w.r, d_r),
    .i = __builtin_asinhf(d_i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_csc(c64_t const z) {
  f64_t const inv = 1.0 / __builtin_fma(z.r, z.r, z.i * z.i);
  c64_t const w = {.r = z.r * inv, .i = -z.i * inv};
  c64_t const s_m = c64_sqrt((c64_t){.r = 1.0 - w.r, .i = -w.i});
  c64_t const s_p = c64_sqrt((c64_t){.r = 1.0 + w.r, .i = w.i});
  f64_t const d_r = __builtin_fma(s_m.r, s_p.r, -(s_m.i * s_p.i));
  f64_t const d_i = __builtin_fma(s_m.r, s_p.i, -(s_m.i * s_p.r));

  return (c64_t){
    .r = __builtin_atan2(w.r, d_r),
    .i = __builtin_asinh(d_i),
  };
}

// INFO: -> trigonometric function: inverse secant

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_sec(c32_t const z) {
  f32_t const inv = 1.0f / __builtin_fmaf(z.r, z.r, z.i * z.i);
  c32_t const w = {.r = z.r * inv, .i = -z.i * inv};
  c32_t const s_m = c32_sqrt((c32_t){.r = 1.0f - w.r, .i = -w.i});
  c32_t const s_p = c32_sqrt((c32_t){.r = 1.0f + w.r, .i = w.i});
  f32_t const d_i = __builtin_fmaf(s_p.r, s_m.i, -(s_p.i * s_m.r));

  return (c32_t){
    .r = 2.0f * __builtin_atan2f(s_m.r, s_p.r),
    .i = __builtin_asinhf(d_i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_sec(c64_t const z) {
  f64_t const inv = 1.0 / __builtin_fma(z.r, z.r, z.i * z.i);
  c64_t const w = {.r = z.r * inv, .i = -z.i * inv};
  c64_t const s_m = c64_sqrt((c64_t){.r = 1.0 - w.r, .i = -w.i});
  c64_t const s_p = c64_sqrt((c64_t){.r = 1.0 + w.r, .i = w.i});
  f64_t const d_i = __builtin_fma(s_p.r, s_m.i, -(s_p.i * s_m.r));

  return (c64_t){
    .r = 2.0 * __builtin_atan2(s_m.r, s_p.r),
    .i = __builtin_asinh(d_i),
  };
}

// INFO: -> trigonometric function: inverse sine

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_sin(c32_t const z) {
  c32_t const s_m = c32_sqrt((c32_t){.r = 1.0f - z.r, .i = -z.i});
  c32_t const s_p = c32_sqrt((c32_t){.r = 1.0f + z.r, .i = z.i});
  f32_t const d_r = __builtin_fmaf(s_m.r, s_p.r, -(s_m.i * s_p.i));
  f32_t const d_i = __builtin_fmaf(s_m.r, s_p.i, -(s_m.i * s_p.r));

  return (c32_t){
    .r = __builtin_atan2f(z.r, d_r),
    .i = __builtin_asinhf(d_i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_sin(c64_t const z) {
  c64_t const s_m = c64_sqrt((c64_t){.r = 1.0 - z.r, .i = -z.i});
  c64_t const s_p = c64_sqrt((c64_t){.r = 1.0 + z.r, .i = z.i});
  f64_t const d_r = __builtin_fma(s_m.r, s_p.r, -(s_m.i * s_p.i));
  f64_t const d_i = __builtin_fma(s_m.r, s_p.i, -(s_m.i * s_p.r));

  return (c64_t){
    .r = __builtin_atan2(z.r, d_r),
    .i = __builtin_asinh(d_i),
  };
}

// INFO: -> trigonometric function: inverse tangent

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_tan(c32_t const z) {
  f32_t const y_abs = __builtin_fabsf(z.i);
  f32_t const den_r = __builtin_fmaf(-z.r, z.r, (1.0f - z.i) * (1.0f + z.i));
  f32_t const den_i = __builtin_fmaf(z.r, z.r, (1.0f - y_abs) * (1.0f - y_abs));
  f32_t const im = 0.25f * __builtin_log1pf((4.0f * y_abs) / den_i);

  return (c32_t){
    .r = 0.5f * __builtin_atan2f(2.0f * z.r, den_r),
    .i = __builtin_copysignf(im, z.i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_tan(c64_t const z) {
  f64_t const y_abs = __builtin_fabs(z.i);
  f64_t const den_r = __builtin_fma(-z.r, z.r, (1.0 - z.i) * (1.0 + z.i));
  f64_t const den_i = __builtin_fma(z.r, z.r, (1.0 - y_abs) * (1.0 - y_abs));
  f64_t const im = 0.25 * __builtin_log1p((4.0 * y_abs) / den_i);

  return (c64_t){
    .r = 0.5 * __builtin_atan2(2.0 * z.r, den_r),
    .i = __builtin_copysign(im, z.i),
  };
}

// INFO: -> trigonometric function: inverse hyperbolic cosine

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_cosh(c32_t const z) {
  c32_t const s_m = c32_sqrt((c32_t){.r = z.r - 1.0f, .i = z.i});
  c32_t const s_p = c32_sqrt((c32_t){.r = z.r + 1.0f, .i = z.i});
  f32_t const d_r = __builtin_fmaf(s_m.r, s_p.r, s_m.i * s_p.i);

  return (c32_t){
    .r = __builtin_asinhf(d_r),
    .i = 2.0f * __builtin_atan2f(s_m.i, s_p.r),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_cosh(c64_t const z) {
  c64_t const s_m = c64_sqrt((c64_t){.r = z.r - 1.0, .i = z.i});
  c64_t const s_p = c64_sqrt((c64_t){.r = z.r + 1.0, .i = z.i});
  f64_t const d_r = __builtin_fma(s_m.r, s_p.r, s_m.i * s_p.i);

  return (c64_t){
    .r = __builtin_asinh(d_r),
    .i = 2.0 * __builtin_atan2(s_m.i, s_p.r),
  };
}

// INFO: -> trigonometric function: inverse hyperbolic cotangent

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_coth(c32_t const z) {
  f32_t const x_abs = __builtin_fabsf(z.r);
  f32_t const den_r = __builtin_fmaf(z.i, z.i, (1.0f - x_abs) * (1.0f - x_abs));
  f32_t const den_i = __builtin_fmaf(z.i, z.i, (z.r - 1.0f) * (z.r + 1.0f));
  f32_t const re = 0.25f * __builtin_log1pf((4.0f * x_abs) / den_r);

  return (c32_t){
    .r = __builtin_copysignf(re, z.r),
    .i = 0.5f * __builtin_atan2f(-2.0f * z.i, den_i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_coth(c64_t const z) {
  f64_t const x_abs = __builtin_fabs(z.r);
  f64_t const den_r = __builtin_fma(z.i, z.i, (1.0 - x_abs) * (1.0 - x_abs));
  f64_t const den_i = __builtin_fma(z.i, z.i, (z.r - 1.0) * (z.r + 1.0));
  f64_t const re = 0.25 * __builtin_log1p((4.0 * x_abs) / den_r);

  return (c64_t){
    .r = __builtin_copysign(re, z.r),
    .i = 0.5 * __builtin_atan2(-2.0 * z.i, den_i),
  };
}

// INFO: -> trigonometric function: inverse hyperbolic cosecant

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_csch(c32_t const z) {
  f32_t const inv = 1.0f / __builtin_fmaf(z.r, z.r, z.i * z.i);
  c32_t const w = {.r = z.r * inv, .i = -z.i * inv};
  c32_t const s_m = c32_sqrt((c32_t){.r = 1.0f + w.i, .i = -w.r});
  c32_t const s_p = c32_sqrt((c32_t){.r = 1.0f - w.i, .i = w.r});
  f32_t const d_r = __builtin_fmaf(s_m.r, s_p.r, -(s_m.i * s_p.i));
  f32_t const d_i = __builtin_fmaf(s_m.r, s_p.i, -(s_m.i * s_p.r));

  return (c32_t){
    .r = __builtin_asinhf(d_i),
    .i = __builtin_atan2f(w.i, d_r),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_csch(c64_t const z) {
  f64_t const inv = 1.0 / __builtin_fma(z.r, z.r, z.i * z.i);
  c64_t const w = {.r = z.r * inv, .i = -z.i * inv};
  c64_t const s_m = c64_sqrt((c64_t){.r = 1.0 + w.i, .i = -w.r});
  c64_t const s_p = c64_sqrt((c64_t){.r = 1.0 - w.i, .i = w.r});
  f64_t const d_r = __builtin_fma(s_m.r, s_p.r, -(s_m.i * s_p.i));
  f64_t const d_i = __builtin_fma(s_m.r, s_p.i, -(s_m.i * s_p.r));

  return (c64_t){
    .r = __builtin_asinh(d_i),
    .i = __builtin_atan2(w.i, d_r),
  };
}

// INFO: -> trigonometric function: inverse hyperbolic secant

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_sech(c32_t const z) {
  f32_t const inv = 1.0f / __builtin_fmaf(z.r, z.r, z.i * z.i);
  c32_t const w = {.r = z.r * inv, .i = -z.i * inv};
  c32_t const s_m = c32_sqrt((c32_t){.r = w.r - 1.0f, .i = w.i});
  c32_t const s_p = c32_sqrt((c32_t){.r = w.r + 1.0f, .i = w.i});
  f32_t const d_r = __builtin_fmaf(s_m.r, s_p.r, s_m.i * s_p.i);

  return (c32_t){
    .r = __builtin_asinhf(d_r),
    .i = 2.0f * __builtin_atan2f(s_m.i, s_p.r),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_sech(c64_t const z) {
  f64_t const inv = 1.0 / __builtin_fma(z.r, z.r, z.i * z.i);
  c64_t const w = {
    .r = z.r * inv,
    .i = -z.i * inv,
  };
  c64_t const s_m = c64_sqrt((c64_t){.r = w.r - 1.0, .i = w.i});
  c64_t const s_p = c64_sqrt((c64_t){.r = w.r + 1.0, .i = w.i});
  f64_t const d_r = __builtin_fma(s_m.r, s_p.r, s_m.i * s_p.i);

  return (c64_t){
    .r = __builtin_asinh(d_r),
    .i = 2.0 * __builtin_atan2(s_m.i, s_p.r),
  };
}

// INFO: -> trigonometric function: inverse hyperbolic sine

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_sinh(c32_t const z) {
  c32_t const s_m = c32_sqrt((c32_t){.r = 1.0f + z.i, .i = -z.r});
  c32_t const s_p = c32_sqrt((c32_t){.r = 1.0f - z.i, .i = z.r});
  f32_t const d_r = __builtin_fmaf(s_m.r, s_p.r, -(s_m.i * s_p.i));
  f32_t const d_i = __builtin_fmaf(s_m.r, s_p.i, -(s_m.i * s_p.r));

  return (c32_t){
    .r = __builtin_asinhf(d_i),
    .i = __builtin_atan2f(z.i, d_r),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_sinh(c64_t const z) {
  c64_t const s_m = c64_sqrt((c64_t){.r = 1.0 + z.i, .i = -z.r});
  c64_t const s_p = c64_sqrt((c64_t){.r = 1.0 - z.i, .i = z.r});
  f64_t const d_r = __builtin_fma(s_m.r, s_p.r, -(s_m.i * s_p.i));
  f64_t const d_i = __builtin_fma(s_m.r, s_p.i, -(s_m.i * s_p.r));

  return (c64_t){
    .r = __builtin_asinh(d_i),
    .i = __builtin_atan2(z.i, d_r),
  };
}

// INFO: -> trigonometric function: inverse hyperbolic tangent

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c32_t c32_arc_tanh(c32_t const z) {
  f32_t const x_abs = __builtin_fabsf(z.r);
  f32_t const den_r = __builtin_fmaf(z.i, z.i, (1.0f - x_abs) * (1.0f - x_abs));
  f32_t const den_i = __builtin_fmaf(-z.i, z.i, (1.0f - z.r) * (1.0f + z.r));
  f32_t const re = 0.25f * __builtin_log1pf((4.0f * x_abs) / den_r);

  return (c32_t){
    .r = __builtin_copysignf(re, z.r),
    .i = 0.5f * __builtin_atan2f(2.0f * z.i, den_i),
  };
}

[[nodiscard, gnu::pure, gnu::hot, gnu::always_inline]]
static inline c64_t c64_arc_tanh(c64_t const z) {
  f64_t const x_abs = __builtin_fabs(z.r);
  f64_t const den_r = __builtin_fma(z.i, z.i, (1.0 - x_abs) * (1.0 - x_abs));
  f64_t const den_i = __builtin_fma(-z.i, z.i, (1.0 - z.r) * (1.0 + z.r));
  f64_t const re = 0.25 * __builtin_log1p((4.0 * x_abs) / den_r);

  return (c64_t){
    .r = __builtin_copysign(re, z.r),
    .i = 0.5 * __builtin_atan2(2.0 * z.i, den_i),
  };
}

// INFO: -> grid

[[gnu::nonnull, gnu::returns_nonnull, gnu::hot]]
static inline c32_t* c32_grid(c32_t* restrict const ctx, u32_v2_t const frame,
                              c32_v2_t const bound) {
  c32_t* restrict head = ctx;
  c32_t const step = (c32_t){
    .r = (bound.b.r - bound.a.r) / (f32_t)(frame.width - 1),
    .i = (bound.b.i - bound.a.i) / (f32_t)(frame.height - 1),
  };
  f32_t im = 0.0f;

  for (u32_t itr_y = 0; itr_y < frame.height; ++itr_y) {
    im = __builtin_fmaf((f32_t)itr_y, step.i, bound.a.i);
    for (u32_t itr_x = 0; itr_x < frame.width; ++itr_x) {
      *head++ = (c32_t){
        .r = __builtin_fmaf((f32_t)itr_x, step.r, bound.a.r),
        .i = im,
      };
    }
  }
  return ctx;
}

[[gnu::nonnull, gnu::returns_nonnull, gnu::hot]]
static inline c64_t* c64_grid(c64_t* restrict const ctx, u32_v2_t const frame,
                              c64_v2_t const bound) {
  c64_t* restrict head = ctx;
  c64_t const step = (c64_t){
    .r = (bound.b.r - bound.a.r) / (f64_t)(frame.width - 1),
    .i = (bound.b.i - bound.a.i) / (f64_t)(frame.height - 1),
  };
  f64_t im = 0.0;

  for (u32_t itr_y = 0; itr_y < frame.height; ++itr_y) {
    im = __builtin_fma((f64_t)itr_y, step.i, bound.a.i);
    for (u32_t itr_x = 0; itr_x < frame.width; ++itr_x) {
      *head++ = (c64_t){
        .r = __builtin_fma((f64_t)itr_x, step.r, bound.a.r),
        .i = im,
      };
    }
  }
  return ctx;
}

#endif
