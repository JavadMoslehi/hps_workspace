#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Memory Tags Subsystem
 * ============================================================ */

typedef enum {
    C_CORE_TAG_UNKNOWN = 0,
    C_CORE_TAG_RENDER,
    C_CORE_TAG_AUDIO,
    C_CORE_TAG_NETWORK,
    C_CORE_TAG_PHYSICS,
    C_CORE_TAG_UI,
    C_CORE_TAG_SCRIPT,
    C_CORE_TAG_TEMP,
    C_CORE_TAG_MAX
} c_core_memory_tag_t;

typedef struct {
    size_t current_bytes;
    size_t peak_bytes;
    size_t total_allocs;
    size_t total_frees;
} c_core_memory_tag_stats_t;

/* global state */
typedef struct {
    c_core_memory_tag_t current;
    c_core_memory_tag_stats_t stats[C_CORE_TAG_MAX];
} c_core_memory_tags_ctx_t;

static c_core_memory_tags_ctx_t c_core_memtags;

/* ------------------------------------------------------------
 * push / pop
 * ------------------------------------------------------------ */
static inline void
c_core_memory_tag_push(c_core_memory_tag_t t)
{
    c_core_memtags.current = t;
}

static inline void
c_core_memory_tag_pop(void)
{
    c_core_memtags.current = C_CORE_TAG_UNKNOWN;
}

/* ------------------------------------------------------------
 * query
 * ------------------------------------------------------------ */
static inline void
c_core_memory_tag_get_stats(c_core_memory_tag_t tag,
                            c_core_memory_tag_stats_t* out)
{
    if (!out) return;
    *out = c_core_memtags.stats[tag];
}

#ifdef __cplusplus
}
#endif
