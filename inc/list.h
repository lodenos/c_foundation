#ifndef LIST_H
#define LIST_H

#include "type.h"
#include <stdlib.h>

typedef struct list_s list_t;
typedef struct list_init_s list_init_t;

struct list_s {
  list_t* next;
  void* payload;
};

struct list_init_s {
  void* payload;
};

// INFO: constructor

[[gnu::nonnull]]
static inline list_t* list_new(list_t** ctx) {
  *ctx = (list_t*)malloc(sizeof(list_t));
  if (!*ctx) {
    return nullptr;
  }
  **ctx = (list_t){
    .next = nullptr,
    .payload = nullptr,
  };
  return *ctx;
}

[[gnu::nonnull]]
static inline list_t* list_new_init(list_t** ctx, list_init_t* init) {
  *ctx = (list_t*)malloc(sizeof(list_t));
  if (!*ctx) {
    return nullptr;
  }
  **ctx = (list_t){
    .next = nullptr,
    .payload = init->payload,
  };
  return *ctx;
}

// INFO: destructor

[[gnu::nonnull]]
static inline void list_delete(void* ctx) {
  list_t* node = nullptr;

  do {
    node = (list_t*)ctx;
    ctx = node->next;
    free(node);
  } while (ctx);
}

[[gnu::nonnull]]
static inline void list_delete_fn(void* ctx, void (*fn)(void*)) {
  list_t* node = nullptr;

  do {
    node = (list_t*)ctx;
    ctx = node->next;
    fn(node->payload);
    free(node);
  } while (ctx);
}

// INFO: -> insertion

[[gnu::nonnull]]
static inline list_t* list_push_at(list_t** ctx, list_t* node, u64_t index) {
  while (index--) {
    ctx = &(*ctx)->next;
  }
  node->next = *ctx;
  *ctx = node;
  return node;
}

[[gnu::nonnull]]
static inline list_t* list_push_head(list_t** ctx, list_t* node) {
  node->next = *ctx;
  *ctx = node;
  return node;
}

[[gnu::nonnull]]
static inline list_t* list_push_tail(list_t** ctx, list_t* node) {
  while (*ctx) {
    ctx = &(*ctx)->next;
  }
  node->next = nullptr;
  *ctx = node;
  return node;
}

// INFO: -> iterator

#define list_each(list, node)                                                  \
  for ((node) = (list); (node); (node) = (node)->next)

// INFO: -> query

[[gnu::nonnull]]
static inline list_t* list_index(list_t* ctx, u64_t index) {
  while (index--) {
    ctx = ctx->next;
  }
  return ctx;
}

[[gnu::nonnull]]
static inline u64_t list_size(list_t const* ctx) {
  u64_t count = 0;

  do {
    ++count;
    ctx = ctx->next;
  } while (ctx);
  return count;
}

// INFO: -> removal

[[gnu::nonnull]]
static inline list_t* list_pop_at(list_t** ctx, u64_t index) {
  list_t* node = nullptr;

  while (index--) {
    ctx = &(*ctx)->next;
  }
  node = *ctx;
  *ctx = node->next;
  node->next = nullptr;
  return node;
}

[[gnu::nonnull]]
static inline list_t* list_pop_head(list_t** ctx) {
  list_t* node = nullptr;

  node = *ctx;
  *ctx = node->next;
  node->next = nullptr;
  return node;
}

[[gnu::nonnull]]
static inline list_t* list_pop_tail(list_t** ctx) {
  list_t* node = nullptr;

  while ((*ctx)->next) {
    ctx = &(*ctx)->next;
  }
  node = *ctx;
  *ctx = nullptr;
  return node;
}

// INFO: -> transform

[[gnu::nonnull]]
static inline list_t* list_concat(list_t** ctx, list_t* other) {
  while (*ctx) {
    ctx = &(*ctx)->next;
  }
  *ctx = other;
  return other;
}

[[gnu::nonnull]]
static inline list_t* list_reverse(list_t** ctx) {
  list_t* prev = nullptr;
  list_t* node = nullptr;
  list_t* next = *ctx;

  do {
    node = next;
    next = node->next;
    node->next = prev;
    prev = node;
  } while (next);
  *ctx = prev;
  return prev;
}

[[gnu::nonnull]]
static inline list_t* list_split(list_t** ctx, u64_t index) {
  list_t* rest = nullptr;

  while (index--) {
    ctx = &(*ctx)->next;
  }
  rest = *ctx;
  *ctx = nullptr;
  return rest;
}

#endif
