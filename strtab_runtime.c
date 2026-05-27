#include "strtab.h"

int32_t strtab_push(
    strtab_t       *strtab_p,
    const char     *buf_p,
    unsigned int    buf_len
) {
    if (
        !strtab_p ||
        !strtab_p->base_p ||
        !strtab_p->cur_p ||
        !strtab_p->end_p ||
        !buf_p ||
        !buf_len ||
        strtab_p->size >= strtab_p->capacity
    )
        return -1;

    char *_buf_p = strtab_p->cur_p;
    char *_buf_end_p = strtab_p->cur_p + buf_len + 1;
    if (_buf_end_p > strtab_p->end_p + 1) return -1;

    strtab_p->cur_p = _buf_end_p;
    local_memcpy(_buf_p, buf_p, buf_len);
    _buf_p[buf_len] = '\0';

    uint32_t ent_idx = strtab_p->size;
    strtab_p->entry_arr[ent_idx].len = buf_len;
    strtab_p->entry_arr[ent_idx].off = (uint32_t)(_buf_p - strtab_p->base_p);
    ++strtab_p->size;

    return ent_idx;
}

int32_t strtab_pop(
    strtab_t   *strtab_p
) {
    if (
        !strtab_p ||
        !strtab_p->base_p ||
        !strtab_p->cur_p ||
        !strtab_p->end_p ||
        !strtab_p->size
    )
        return -1;

    uint32_t str_idx = strtab_p->size - 1;
    char *_buf_p = strtab_p->base_p + strtab_p->entry_arr[str_idx].off;
    char *new_cur_p = _buf_p - strtab_p->entry_arr[str_idx].len - 1;
    if (new_cur_p < strtab_p->base_p) return -1;
    strtab_p->cur_p = new_cur_p;

    --strtab_p->size;
    return str_idx;
}
