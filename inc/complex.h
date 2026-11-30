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

typedef struct h32_s h32_t;
typedef struct h64_s h64_t;

typedef struct o32_s o32_t;
typedef struct o64_s o64_t;

typedef struct s32_s s32_t;
typedef struct s64_s s64_t;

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

// INFO: Section -> Complex

// INFO: -> absolute value | modulus

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline f32_t c32_abs(c32_t const z) {
  return __builtin_hypotf(z.r, z.i);
}

[[nodiscard, gnu::pure, gnu::always_inline]]
static inline f64_t c64_abs(c64_t const z) {
  return __builtin_hypot(z.r, z.i);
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

// INFO: Section -> Quaternion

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

//  p^-1 * q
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

// q * p^-1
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

// p^-1 * q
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

// q * p^-1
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

// INFO: Section -> Octonion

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

// INFO: Section -> Sedenion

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

#endif
