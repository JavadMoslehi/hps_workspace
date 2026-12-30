#ifndef _22_C_LIST_OBJECT_H_
#define _22_C_LIST_OBJECT_H_

#include "_18_c_object_runtime.h"
#include "_11b_c_memory_utils.h"

typedef struct list_node_t {
    object_t* value;
    struct list_node_t* next;
    struct list_node_t* prev;
} list_node_t;

typedef struct list_t {
    object_t base;
    list_node_t* head;
    list_node_t* tail;
    size_t size;
} list_t;

/*────────────────────────*/

static void list_destroy(void* self);

static const object_vtable_t LIST_VTABLE = {
    .type_name = "List",
    .destroy = list_destroy,
    .clone = NULL,
    .compare = NULL,
    .to_string = NULL
};

/*────────────────────────*/

static inline error_t list_init(list_t* list)
{
    if (!list) return ERROR_INVALID_ARGUMENT;

    object_init(&list->base, 0x0302u, &LIST_VTABLE, OBJECT_FLAG_NONE);

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return ERROR_OK;
}

/*────────────────────────*/

static inline error_t list_push_back(list_t* list, object_t* obj)
{
    if (!list || !obj)
        return ERROR_INVALID_ARGUMENT;

    list_node_t* node = mem_alloc(sizeof(list_node_t));
    if (!node)
        return ERROR_NO_MEMORY;

    node->value = object_retain(obj);
    node->next = NULL;
    node->prev = list->tail;

    if (list->tail)
        list->tail->next = node;
    else
        list->head = node;

    list->tail = node;
    list->size++;

    return ERROR_OK;
}

/*────────────────────────*/

static void list_destroy(void* self)
{
    list_t* list = (list_t*)self;

    list_node_t* n = list->head;

    while (n)
    {
        list_node_t* next = n->next;

        object_release(n->value);
        mem_free(n);

        n = next;
    }

    object_invalidate(&list->base);
}

#endif
