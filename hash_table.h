#pragma once

#include <stdint.h>
#include <stddef.h>
#include <assert.h>
#include "local_string.h"
#include "strtab.h"

#ifndef NULL_IDX
#define NULL_IDX -1
#endif

#ifndef ENTRY_EMPTY
#define ENTRY_EMPTY 0
#endif

#ifndef ENTRY_INUSE
#define ENTRY_INUSE 1
#endif

#ifndef ENTRY_DELETED
#define ENTRY_DELETED 2
#endif

typedef struct _hash_slot {
    uint32_t    id;
    uint32_t    key_hash;
    uint32_t    key_idx;
    int32_t     next_idx;
} hash_slot_t;

typedef struct _hash_table {
    hash_slot_t    *slot_arr;       /*[0]*/
    int32_t        *bucket_arr;     /*[1]*/
    uint8_t        *slot_cntl_arr;  /*[2]*/
    uint32_t        slot_cnt;       /*[3]*/
    uint32_t        bucket_cap;     /*[4]*/
    uint32_t        slot_cap;       /*[5]*/
} hash_table_t;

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

#define hash_table_next_slot(ht_p, slot_idx) \
    ((ht_p)->slot_arr[slot_idx].next_idx)

extern void hash_table_init_storage(
    hash_table_t   *ht_p
);

extern uint32_t fnv_1a_hash32(const void* key, size_t len);
#define hash32(data, len) fnv_1a_hash32(data, len)


extern int32_t hash_table_insert(
    hash_table_t   *ht_p,
    uint32_t        id,
    uint32_t        key_idx,
    uint32_t        key_hash
);

extern int32_t hash_table_lookup(
    hash_table_t   *ht_p,
    const void     *key_p,
    uint32_t        key_len,
    uint32_t        key_hash,
    strtab_t       *strtab_p
);

extern int32_t hash_table_probe_slot(
    hash_table_t   *ht_p,
    uint32_t        key_hash
);

extern int32_t strtab_find(
    strtab_t       *strtab_p,
    hash_table_t   *ht_p,
    const void     *key_p,
    uint32_t        key_len,
    uint32_t        key_hash,
    uint32_t        slot_idx
);

#define strtab_find_cstr(\
    strtab_p, ht_p, key_cstr, key_hash, slot_idx\
) strtab_find(\
    strtab_p, ht_p, key_cstr,\
    local_strlen(key_cstr), key_hash,\
    slot_idx\
)
