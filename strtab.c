#include "strtab.h"


#define HT_NUM_BUCKET   32
#define HT_NUM_SLOT     48
#define STRTAB_ENT_CAP  HT_NUM_BUCKET
#define STRTAB_MEM_SIZE (STRTAB_ENT_CAP * 32u)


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


