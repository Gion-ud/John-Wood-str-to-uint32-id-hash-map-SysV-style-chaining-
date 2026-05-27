#include "hash_table.h"

const char *keytbl[] = {
    "open",
    "read",
    "write",
    "lseek",
    "seek",
    "tell",
    "close",
    "memcpy",
    "memset",
    "memmove",
    "strlen",
    "new",
    "delete",
    "mmap",
    "munmap",
    "key",
    "value",
    "libc.so.6",
    "msvcrt.dll",
    "libgcc_s",
    "libstdc++.dll",
    "vcruntime140.dll",
    "libffmpeg.dll",
    "msvcp.dll",
    "libz.so",
    "libm.so",
    "hash",
    ".text",
    ".data",
    ".rodata",
    "create",
    "destroy"
};
const uint32_t keytbl_len = sizeof(keytbl) / sizeof(*keytbl);

#define HT_NUM_BUCKET   32
#define HT_NUM_SLOT     48
#define STRTAB_ENT_CAP  HT_NUM_BUCKET
#define STRTAB_MEM_SIZE (STRTAB_ENT_CAP * 32u)

static hash_slot_t slot_arr[HT_NUM_SLOT];
static int32_t bucket_arr[HT_NUM_BUCKET];
static uint8_t slot_cntl_arr[HT_NUM_SLOT];

static hash_table_t ht = {
    .slot_arr       = slot_arr,
    .bucket_arr     = bucket_arr,
    .slot_cntl_arr  = slot_cntl_arr,
    .slot_cnt       = 0,
    .bucket_cap     = HT_NUM_BUCKET,
    .slot_cap       = HT_NUM_SLOT,
};

static char strtab_mem[STRTAB_MEM_SIZE];
static strtab_entry_t strtab_ent_tbl[STRTAB_ENT_CAP];
static strtab_t strtab = {
    .base_p     = strtab_mem,
    .cur_p      = strtab_mem,
    .end_p      = strtab_mem + STRTAB_MEM_SIZE,
    .entry_arr  = strtab_ent_tbl,
    .size       = 0,
    .capacity   = STRTAB_ENT_CAP,
};

static uint32_t ctr = 0;

#include <stdio.h>
int main(void) {
    hash_table_init_storage(&ht);

    for (uint32_t i = 0; i < keytbl_len; ++i) {
        const char *key_p = keytbl[i];
        int32_t key_id = strtab_push_cstr(&strtab, keytbl[i]);
        assert(key_id >= 0);
    }
    fwrite(strtab_mem, 1, STRTAB_MEM_SIZE, stdout);
    puts("");

    for (
    __auto_type
        it = strtab_begin(&strtab);
        it != strtab_end(&strtab);
        it = strtab_next(&strtab, it)
    ) {
        printf(
            "[%u] %s\n",
            it - strtab_begin(&strtab),
            strtab_mem + it->off
        );
    }
    puts("");

/*
    strtab_pop(&strtab);
    strtab_pop(&strtab);
    strtab_pop(&strtab);
    strtab_pop(&strtab);
    strtab_pop(&strtab);

    for (uint32_t i = 0; i < strtab.size; ++i) {
        printf(
            "[%u]: %s\n",
            i,
            strtab_mem + strtab.entry_arr[i].off
        );
    }

*/

    for (uint32_t i = 0; i < keytbl_len; ++i) {
        strtab_entry_t *key_ent_p = &strtab.entry_arr[i];
        int32_t slot_idx = 
            hash_table_insert(
                &ht,
                ctr++,
                i,
                hash32(
                    off_to_ptr(strtab.base_p, key_ent_p->off),
                    key_ent_p->len
                )
            );
        assert(slot_idx >= 0);
    }

    for (uint32_t i = 0; i < ht.slot_cnt; ++i) {
        strtab_entry_t *key_ent_p = &strtab.entry_arr[i];
        printf(
            "[%u]: %s\n",
            i,
            off_to_ptr(strtab.base_p, key_ent_p->off)
        );
    }

    for (uint32_t i = 0; i < ht.slot_cnt; ++i) {
        const char *key_p = keytbl[i];
        uint32_t key_len = strlen(keytbl[i]);
        uint32_t key_hash = hash32(key_p, key_len);
        int32_t slot_idx = hash_table_probe_slot(&ht, key_hash);
        assert(slot_idx >= 0);
        slot_idx =
            strtab_find(
                &strtab,
                &ht,
                key_p,
                key_len,
                key_hash,
                slot_idx
            );
        assert(slot_idx >= 0);
        hash_slot_t *slot_p = &ht.slot_arr[slot_idx];
        strtab_entry_t *key_ent_p = &strtab.entry_arr[slot_p->key_idx];
        printf(
            "%s -> %d\n",
            off_to_ptr(strtab.base_p, key_ent_p->off),
            slot_p->id
        );
    }

    return 0;
}