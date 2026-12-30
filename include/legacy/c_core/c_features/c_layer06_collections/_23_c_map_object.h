#ifndef _23_C_MAP_OBJECT_H_
#define _23_C_MAP_OBJECT_H_

#include "_18_c_object_runtime.h"
#include "_11b_c_memory_utils.h"

typedef struct map_entry_t {
    object_t* key;
    object_t* value;
    int used;
} map_entry_t;

typedef struct map_t {
    object_t base;
    map_entry_t* entries;
    size_t capacity;
    size_t size;
} map_t;

/*────────────────────────*/

static void map_destroy(void* self);

static const object_vtable_t MAP_VTABLE = {
    .type_name = "Map",
    .destroy = map_destroy,
    .clone = NULL,
    .compare = NULL,
    .to_string = NULL
};

/*────────────────────────*/

static inline size_t map_hash(object_t* key)
{
    return (size_t)key >> 3;
}

/*────────────────────────*/

static inline error_t map_init(map_t* map, size_t capacity)
{
    if (!map) return ERROR_INVALID_ARGUMENT;

    object_init(&map->base, 0x0303u, &MAP_VTABLE, OBJECT_FLAG_NONE);

    map->capacity = capacity ? capacity : 16;
    map->size = 0;

    map->entries = mem_alloc(map->capacity * sizeof(map_entry_t));
    if (!map->entries)
        return ERROR_NO_MEMORY;

    mem_zero(map->entries, map->capacity * sizeof(map_entry_t));

    return ERROR_OK;
}

/*────────────────────────*/

static void map_destroy(void* self)
{
    map_t* map = (map_t*)self;

    for (size_t i = 0; i < map->capacity; ++i)
    {
        if (map->entries[i].used)
        {
            object_release(map->entries[i].key);
            object_release(map->entries[i].value);
        }
    }

    mem_free(map->entries);

    object_invalidate(&map->base);
}

#endif
