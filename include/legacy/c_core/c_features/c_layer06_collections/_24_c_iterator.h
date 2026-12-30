#ifndef _24_C_ITERATOR_H_
#define _24_C_ITERATOR_H_

#include "_21_c_array_object.h"
#include "_22_c_list_object.h"

typedef struct iterator_t {
    void* container;
    size_t index;
    list_node_t* node;
} iterator_t;

/*────────────────────────*/

static inline void iterator_array_begin(iterator_t* it, array_t* arr)
{
    it->container = arr;
    it->index = 0;
    it->node = NULL;
}

static inline object_t* iterator_array_next(iterator_t* it)
{
    array_t* arr = it->container;

    if (it->index >= arr->size)
        return NULL;

    return arr->items[it->index++];
}

/*────────────────────────*/

static inline void iterator_list_begin(iterator_t* it, list_t* list)
{
    it->container = list;
    it->node = list->head;
}

static inline object_t* iterator_list_next(iterator_t* it)
{
    if (!it->node)
        return NULL;

    object_t* val = it->node->value;
    it->node = it->node->next;
    return val;
}

#endif
