#include "hash_table.h"

#define FNV_OFFSET_BASIS_UINT32 0x811C9DC5u
#define FNV_PRIME_UINT32        0x01000193u
uint32_t fnv_1a_hash32(const void* key_p, size_t len) {
    uint32_t h = FNV_OFFSET_BASIS_UINT32;
    const unsigned char *cur_p = key_p;
    const unsigned char *end_p = (const unsigned char *)key_p + len;
    while (cur_p < end_p) {
        h ^= *cur_p++;
        h *= FNV_PRIME_UINT32;
    }
    return h;
}

#define assert_hash_table_valid_storage(htbl_p) \
    do {\
        assert(htbl_p);\
        assert(htbl_p->slot_arr);\
        assert(htbl_p->bucket_arr);\
        assert(htbl_p->slot_cntl_arr);\
        assert(htbl_p->bucket_cap);\
        assert(htbl_p->slot_cap);\
    } while(0)

void hash_table_init_storage(
    hash_table_t   *ht_p
) {
    assert_hash_table_valid_storage(ht_p);
    for (uint32_t i = 0; i < ht_p->bucket_cap; ++i) {
        ht_p->bucket_arr[i] = NULL_IDX;
    }
    for (uint32_t i = 0; i < ht_p->slot_cap; ++i) {
        ht_p->slot_arr[i].id        = 0;
        ht_p->slot_arr[i].key_hash  = 0;
        ht_p->slot_arr[i].key_idx   = 0;
        ht_p->slot_arr[i].next_idx  = NULL_IDX;
        ht_p->slot_cntl_arr[i]      = ENTRY_INUSE;
    }
}

int32_t hash_table_insert(
    hash_table_t   *ht_p,
    uint32_t        id,
    uint32_t        key_idx,
    uint32_t        key_hash
) {
    assert_hash_table_valid_storage(ht_p);
    uint32_t bucket_idx = key_hash % ht_p->bucket_cap;
    uint32_t slot_idx = ht_p->slot_cnt + 1;
    if (slot_idx >= ht_p->slot_cap) return NULL_IDX;

    hash_slot_t *slot_p = &ht_p->slot_arr[slot_idx];

    slot_p->id          = id;
    slot_p->key_hash    = key_hash;
    slot_p->key_idx     = key_idx;
    slot_p->next_idx    = ht_p->bucket_arr[bucket_idx];
    ht_p->bucket_arr[bucket_idx] = (int32_t)slot_idx;

    ht_p->slot_cntl_arr[slot_idx] = ENTRY_INUSE;
    ++ht_p->slot_cnt;

    return slot_idx;
}

int32_t hash_table_probe_slot(
    hash_table_t   *ht_p,
    uint32_t        key_hash
) {
    if (!ht_p) return -1;
    assert_hash_table_valid_storage(ht_p);

    int32_t slot_idx = ht_p->bucket_arr[key_hash % ht_p->bucket_cap];

    uint32_t probc = 0;
    while (slot_idx != NULL_IDX && probc < ht_p->slot_cap) {
        hash_slot_t *slot_p = &ht_p->slot_arr[slot_idx];
        if (
            slot_p->key_hash == key_hash &&
            ht_p->slot_cntl_arr[slot_idx] == ENTRY_INUSE
        )
            return slot_idx;
        slot_idx = slot_p->next_idx;
        ++probc;
    }
    return NULL_IDX;
}

int32_t strtab_find(
    strtab_t       *strtab_p,
    hash_table_t   *ht_p,
    const void     *key_p,
    uint32_t        key_len,
    uint32_t        key_hash,
    uint32_t        slot_idx
) {
    if (!ht_p || !key_p || !key_len || !strtab_p)
        return -1;
    assert_hash_table_valid_storage(ht_p);
    assert(key_p);
    assert(key_len);
    assert(strtab_p);

    uint32_t probc = 0;
    while (slot_idx != NULL_IDX && probc < ht_p->slot_cap) {
        hash_slot_t *slot_p = &ht_p->slot_arr[slot_idx];
        if (
            slot_p->key_hash != key_hash ||
            ht_p->slot_cntl_arr[slot_idx] != ENTRY_INUSE
        ) goto lookup_next_slot;
        strtab_entry_t *key_ent_p = &strtab_p->entry_arr[slot_p->key_idx];
        if (
            key_ent_p->len == key_len &&
            local_memcmp(
                key_p,
                off_to_ptr(strtab_p->base_p, key_ent_p->off),
                key_len
            ) == 0
        )
            return slot_idx;
    lookup_next_slot:
        slot_idx = slot_p->next_idx;
        ++probc;
    }
    return NULL_IDX;
}


int32_t hash_table_lookup(
    hash_table_t   *ht_p,
    const void     *key_p,
    uint32_t        key_len,
    uint32_t        key_hash,
    strtab_t       *strtab_p
) {
    if (!ht_p || !key_p || !key_len || !strtab_p)
        return -1;
    assert_hash_table_valid_storage(ht_p);
    assert(key_p);
    assert(key_len);
    assert(strtab_p);

    int32_t slot_idx = ht_p->bucket_arr[key_hash % ht_p->bucket_cap];

    uint32_t probc = 0;
    while (slot_idx != NULL_IDX && probc < ht_p->slot_cap) {
        hash_slot_t *slot_p = &ht_p->slot_arr[slot_idx];
        if (
            slot_p->key_hash != key_hash ||
            ht_p->slot_cntl_arr[slot_idx] != ENTRY_INUSE
        ) goto lookup_next_slot;
        strtab_entry_t *key_ent_p = &strtab_p->entry_arr[slot_p->key_idx];
        if (
            key_ent_p->len == key_len &&
            local_memcmp(
                key_p,
                off_to_ptr(strtab_p->base_p, key_ent_p->off),
                key_len
            ) == 0
        )
            return slot_idx;
    lookup_next_slot:
        slot_idx = slot_p->next_idx;
        ++probc;
    }
    return NULL_IDX;
}
