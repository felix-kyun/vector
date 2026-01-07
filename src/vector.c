#include "vector.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct vector_t {
    size_t capacity;
    size_t size;
    size_t item_size;
    void*  data;
} vector_t;

inline void*
get_item_at_index(vector_t* vec, size_t index)
{
    return (char*)vec->data + (index * vec->item_size);
}

inline void
copy_item_to_index(vector_t* vec, void* item, size_t index)
{
    memcpy(get_item_at_index(vec, index), item, vec->item_size);
}

static inline int
vector_grow_if_needed(vector_t* vec)
{
    if (vec->size >= vec->capacity) {
        if (vec->capacity < SIZE_MAX / VECTOR_GROWTH_FACTOR)
            return -1;

        size_t new_capacity = vec->capacity * VECTOR_GROWTH_FACTOR;
        return vector_reserve(vec, new_capacity);
    }

    return 0;
}

vector_t*
vector_create(size_t item_size)
{
    vector_t* vec = (vector_t*)malloc(sizeof(vector_t));
    if (!vec)
        return NULL;

    vec->capacity  = INITIAL_CAPACITY;
    vec->size      = 0;
    vec->item_size = item_size;
    vec->data      = malloc(INITIAL_CAPACITY * vec->item_size);
    if (!vec->data) {
        free(vec);
        return NULL;
    }

    return vec;
}

void
vector_destroy(vector_t* vec)
{
    if (vec) {
        free(vec->data);
        free(vec);
    }
}

inline void*
vector_at(vector_t* vec, size_t index)
{
    if (index >= vec->size)
        return NULL;
    return get_item_at_index(vec, index);
}

inline bool
vector_empty(vector_t* vec)
{
    return vec->size == 0;
}

inline size_t
vector_size(vector_t* vec)
{
    return vec->size;
}

inline size_t
vector_capacity(vector_t* vec)
{
    return vec->capacity;
}

inline int
vector_resize(vector_t* vec, size_t new_size)
{
    if (!vec)
        return -1;

    if (new_size > vec->capacity) {
        if (vector_reserve(vec, new_size) != 0)
            return -1;
        vec->size = new_size;
    } else {
        vec->size = new_size;
    }
    return 0;
}

inline int
vector_reserve(vector_t* vec, size_t new_capacity)
{
    if (!vec)
        return -1;

    if (new_capacity > vec->capacity) {
        void* new_data = realloc(vec->data, new_capacity * vec->item_size);
        if (!new_data)
            return -1;
        vec->data     = new_data;
        vec->capacity = new_capacity;
    }

    return 0;
}

inline int
vector_shrink_to_fit(vector_t* vec)
{
    if (!vec)
        return -1;

    if (vec->size == 0)
        return 0;

    if (vec->size < vec->capacity) {
        void* new_data = realloc(vec->data, vec->size * vec->item_size);
        if (!new_data)
            return -1;
        vec->data     = new_data;
        vec->capacity = vec->size;
    }

    return 0;
}

int
vector_push_back(vector_t* vec, void* item)
{
    if (!vec || !item)
        return -1;

    if (vector_grow_if_needed(vec) != 0)
        return -1;

    copy_item_to_index(vec, item, vec->size);

    vec->size++;
    return 0;
}

int
vector_push_front(vector_t* vec, void* item)
{
    if (!vec || !item)
        return -1;

    if (vector_grow_if_needed(vec) != 0)
        return -1;

    memmove(get_item_at_index(vec, 1), get_item_at_index(vec, 0), vec->size * vec->item_size);
    copy_item_to_index(vec, item, 0);
    vec->size++;

    return 0;
}

void*
vector_pop_back(vector_t* vec)
{
    if (!vec)
        return NULL;

    if (vec->size == 0)
        return NULL;

    void* item = malloc(vec->item_size);
    if (!item)
        return NULL;

    memcpy(item, get_item_at_index(vec, vec->size - 1), vec->item_size);
    vec->size--;

    return item;
}

void*
vector_pop_front(vector_t* vec)
{
    if (!vec)
        return NULL;

    if (vec->size == 0)
        return NULL;

    void* item = malloc(vec->item_size);
    if (!item)
        return NULL;

    memcpy(item, get_item_at_index(vec, 0), vec->item_size);
    memmove(get_item_at_index(vec, 0), get_item_at_index(vec, 1), (vec->size - 1) * vec->item_size);
    vec->size--;

    return item;
}

int
vector_insert(vector_t* vec, size_t index, void* item)
{
    if (!vec || !item)
        return -1;

    if (index > vec->size)
        return -1;

    if (vector_grow_if_needed(vec) != 0)
        return -1;

    memmove(get_item_at_index(vec, index + 1), get_item_at_index(vec, index), (vec->size - index) * vec->item_size);
    copy_item_to_index(vec, item, index);
    vec->size++;

    return 0;
}

int
vector_erase(vector_t* vec, size_t index)
{
    if (!vec)
        return -1;

    if (index > vec->size)
        return -1;

    memmove(get_item_at_index(vec, index), get_item_at_index(vec, index + 1), (vec->size - index - 1) * vec->item_size);
    vec->size--;

    return 0;
}
