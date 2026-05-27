#pragma once

#include <stdint.h>
#include <stddef.h>
#include <assert.h>
#include "local_string.h"

#ifndef NULL_IDX
#define NULL_IDX -1
#endif

typedef struct _strtab_entry {
    uint32_t    len;
    uint32_t    off;
} strtab_entry_t;

typedef struct _strtab {
    char           *base_p;     // [0]
    char           *cur_p;      // [1]
    char           *end_p;      // [2]
    strtab_entry_t *entry_arr;  // [3]
    uint32_t        size;       // [4]
    uint32_t        capacity;   // [5]
} strtab_t;

extern int32_t strtab_push(
    strtab_t       *strtab_p,
    const char     *buf_p,
    unsigned int    buf_len
);
extern int32_t strtab_pop(
    strtab_t   *strtab_p
);

#define strtab_push_cstr(strtab_p, cstr_p) \
    strtab_push(strtab_p, cstr_p, local_strlen(cstr_p))

#define strtab_push_buf(strtab_p, buf_p, buf_len) \
    strtab_push(strtab_p, buf_p, buf_len)

#define off_to_ptr(base_p, off) (void*)((uintptr_t)(base_p) + off)

#define strtab_begin(strtab_p) ((strtab_p)->entry_arr)
#define strtab_end(strtab_p) ((strtab_p)->entry_arr + (strtab_p)->size)
#define strtab_next(strtab_p, ent_p) (ent_p + 1)