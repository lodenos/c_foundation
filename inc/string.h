#ifndef STRING_H
#define STRING_H

#include "type.h"

typedef struct string_s string_t;
typedef struct string_view_s string_view_t;

struct string_s {
  u8_t* start;
  u8_t* stop;
  u64_t capacity;
};

struct string_view_s {
  u8_t* start;
  u8_t* stop;
};

// INFO: -> skip

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u8_t const*
str_skip_digit(u8_t const* cursor, u8_t const* const stop) {
  while ((cursor < stop) && ((u8_t)(*cursor - '0') < 10)) {
    ++cursor;
  }
  return cursor;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u8_t const*
str_skip_lower(u8_t const* cursor, u8_t const* const stop) {
  while ((cursor < stop) && ((u8_t)(*cursor - 'a') < 26)) {
    ++cursor;
  }
  return cursor;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u8_t const*
str_skip_lut(u8_t const* cursor, u8_t const* const stop,
             u8_t const lut[static const 256]) {
  while ((cursor < stop) && lut[*cursor]) {
    ++cursor;
  }
  return cursor;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u8_t const*
str_skip_print(u8_t const* cursor, u8_t const* const stop) {
  while ((cursor < stop) && ((u8_t)(*cursor - ' ') < 95)) {
    ++cursor;
  }
  return cursor;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u8_t const*
str_skip_space(u8_t const* cursor, u8_t const* const stop) {
  while ((cursor < stop) &&
         (((u8_t)(*cursor - '\t') < 5) || (*cursor == ' '))) {
    ++cursor;
  }
  return cursor;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u8_t const*
str_skip_upper(u8_t const* cursor, u8_t const* const stop) {
  while ((cursor < stop) && ((u8_t)(*cursor - 'A') < 26)) {
    ++cursor;
  }
  return cursor;
}

// INFO: -> to integer

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline i8_t str_to_i8(u8_t const* cursor, u8_t const* const stop) {
  i8_t value = 0;
  u8_t const sign = *cursor;

  cursor += (sign == '-' || sign == '+');
  while (cursor < stop) {
    value = (value * 10) + (i8_t)(*cursor - '0');
    ++cursor;
  }
  return (sign == '-') ? (i8_t)(0 - value) : (i8_t)value;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline i16_t str_to_i16(u8_t const* cursor, u8_t const* const stop) {
  i16_t value = 0;
  u8_t const sign = *cursor;

  cursor += (sign == '-' || sign == '+');
  while (cursor < stop) {
    value = (value * 10) + (i16_t)(*cursor - '0');
    ++cursor;
  }
  return (sign == '-') ? (i16_t)(0 - value) : (i16_t)value;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline i32_t str_to_i32(u8_t const* cursor, u8_t const* const stop) {
  i32_t value = 0;
  u8_t const sign = *cursor;

  cursor += (sign == '-' || sign == '+');
  while (cursor < stop) {
    value = (value * 10) + (i32_t)(*cursor - '0');
    ++cursor;
  }
  return (sign == '-') ? (i32_t)(0 - value) : (i32_t)value;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline i64_t str_to_i64(u8_t const* cursor, u8_t const* const stop) {
  i64_t value = 0;
  u8_t const sign = *cursor;

  cursor += (sign == '-' || sign == '+');
  while (cursor < stop) {
    value = (value * 10) + (i64_t)(*cursor - '0');
    ++cursor;
  }
  return (sign == '-') ? (i64_t)(0 - value) : (i64_t)value;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u8_t str_to_u8(u8_t const* cursor, u8_t const* const stop) {
  u8_t value = 0;

  while (cursor < stop) {
    value = (value * 10) + (u8_t)(*cursor - '0');
    ++cursor;
  }
  return value;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u16_t str_to_u16(u8_t const* cursor, u8_t const* const stop) {
  u16_t value = 0;

  while (cursor < stop) {
    value = (value * 10) + (u16_t)(*cursor - '0');
    ++cursor;
  }
  return value;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u32_t str_to_u32(u8_t const* cursor, u8_t const* const stop) {
  u32_t value = 0;

  while (cursor < stop) {
    value = (value * 10) + (u32_t)(*cursor - '0');
    ++cursor;
  }
  return value;
}

[[nodiscard, gnu::nonnull, gnu::pure]]
static inline u64_t str_to_u64(u8_t const* cursor, u8_t const* const stop) {
  u64_t value = 0;

  while (cursor < stop) {
    value = (value * 10) + (u64_t)(*cursor - '0');
    ++cursor;
  }
  return value;
}

// INFO: -> to float

// INFO: ->

static inline u8_t const*
str_digit_inc(u8_t const* cursor, u8_t const* const stop) {
  return cursor;
}

static inline u8_t const*
str_digit_dec(u8_t const* cursor, u8_t const* const stop) {
  return cursor;
}

#endif
