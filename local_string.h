#pragma once
#include <stddef.h>


#ifdef __STDC_HOSTED__

#include <string.h>

static inline void *
local_memset(void *buf_p, unsigned char ch, size_t len) {
    return memset(buf_p, ch, len);
}
static inline void *
local_memcpy(void *dest_p, const void *src_p, size_t len) {
    return memcpy(dest_p, src_p, len);
}
static inline int 
local_memcmp(const void *buf1_p, const void *buf2_p, size_t len) {
    return memcmp(buf1_p, buf2_p, len);
}
static inline size_t 
local_strlen(const char *cstr_p) {
    return strlen(cstr_p);
}


#else

extern void *local_memset(void *buf_p, unsigned char ch, size_t len);
extern void local_memcpy(void *dest_p, const void *src_p, size_t len);
extern int local_memcmp(const void *buf1_p, const void *buf2_p, size_t len);
extern size_t local_strlen(const char *cstr_p);

#endif