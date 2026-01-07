#pragma once
#ifndef __FELIX_VECTOR_TYPE_GEN_H__
#define __FELIX_VECTOR_TYPE_GEN_H__

#include "vector.h" // IWYU pragma: keep
#include <stdlib.h> // IWYU pragma: keep

#define VECTOR_TYPE(name)       vector_##name##_t
#define VECTOR_DEREF(type, ptr) (*(type*)(ptr))

#define VECTOR_CREATE(type, name)                                                                                      \
    static inline VECTOR_TYPE(name) * vector_create_##name(void)                                                       \
    {                                                                                                                  \
        VECTOR_TYPE(name)* wrapper = (VECTOR_TYPE(name)*)malloc(sizeof(VECTOR_TYPE(name)));                            \
        if (!wrapper)                                                                                                  \
            return NULL;                                                                                               \
        wrapper->__internal = vector_create(sizeof(type));                                                             \
        if (!wrapper->__internal) {                                                                                    \
            free(wrapper);                                                                                             \
            return NULL;                                                                                               \
        }                                                                                                              \
        return wrapper;                                                                                                \
    }

#define VECTOR_DESTROY(type, name)                                                                                     \
    static inline void vector_destroy_##name(VECTOR_TYPE(name) * vec)                                                  \
    {                                                                                                                  \
        if (vec) {                                                                                                     \
            vector_destroy(vec->__internal);                                                                           \
            free(vec);                                                                                                 \
        }                                                                                                              \
    }

#define VECTOR_AT(type, name)                                                                                          \
    static inline type vector_at_##name(VECTOR_TYPE(name) * vec, size_t index)                                         \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return (type) { 0 };                                                                                       \
        return VECTOR_DEREF(type, vector_at(vec->__internal, index));                                                  \
    }

#define VECTOR_EMPTY(type, name)                                                                                       \
    static inline bool vector_empty_##name(VECTOR_TYPE(name) * vec)                                                    \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return true;                                                                                               \
        return vector_empty(vec->__internal);                                                                          \
    }

#define VECTOR_SIZE(type, name)                                                                                        \
    static inline size_t vector_size_##name(VECTOR_TYPE(name) * vec)                                                   \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return 0;                                                                                                  \
        return vector_size(vec->__internal);                                                                           \
    }

#define VECTOR_CAPACITY(type, name)                                                                                    \
    static inline size_t vector_capacity_##name(VECTOR_TYPE(name) * vec)                                               \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return 0;                                                                                                  \
        return vector_capacity(vec->__internal);                                                                       \
    }

#define VECTOR_RESIZE(type, name)                                                                                      \
    static inline int vector_resize_##name(VECTOR_TYPE(name) * vec, size_t new_size)                                   \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return -1;                                                                                                 \
        return vector_resize(vec->__internal, new_size);                                                               \
    }

#define VECTOR_RESERVE(type, name)                                                                                     \
    static inline int vector_reserve_##name(VECTOR_TYPE(name) * vec, size_t new_capacity)                              \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return -1;                                                                                                 \
        return vector_reserve(vec->__internal, new_capacity);                                                          \
    }

#define VECTOR_SHRINK_TO_FIT(type, name)                                                                               \
    static inline int vector_shrink_to_fit_##name(VECTOR_TYPE(name) * vec)                                             \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return -1;                                                                                                 \
        return vector_shrink_to_fit(vec->__internal);                                                                  \
    }

#define VECTOR_PUSH_BACK(type, name)                                                                                   \
    static inline int vector_push_back_##name(VECTOR_TYPE(name) * vec, type item)                                      \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return -1;                                                                                                 \
        return vector_push_back(vec->__internal, &item);                                                               \
    }

#define VECTOR_PUSH_FRONT(type, name)                                                                                  \
    static inline int vector_push_front_##name(VECTOR_TYPE(name) * vec, type item)                                     \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return -1;                                                                                                 \
        return vector_push_front(vec->__internal, &item);                                                              \
    }

#define VECTOR_POP_BACK(type, name)                                                                                    \
    static inline type vector_pop_back_##name(VECTOR_TYPE(name) * vec)                                                 \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return (type) { 0 };                                                                                       \
        void* ret = vector_pop_back(vec->__internal);                                                                  \
        if (!ret)                                                                                                      \
            return (type) { 0 };                                                                                       \
        type item = VECTOR_DEREF(type, ret);                                                                           \
        free(ret);                                                                                                     \
        return item;                                                                                                   \
    }

#define VECTOR_POP_FRONT(type, name)                                                                                   \
    static inline type vector_pop_front_##name(VECTOR_TYPE(name) * vec)                                                \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return (type) { 0 };                                                                                       \
        void* ret = vector_pop_front(vec->__internal);                                                                 \
        if (!ret)                                                                                                      \
            return (type) { 0 };                                                                                       \
        type item = VECTOR_DEREF(type, ret);                                                                           \
        free(ret);                                                                                                     \
        return item;                                                                                                   \
    }

#define VECTOR_INSERT(type, name)                                                                                      \
    static inline int vector_insert_##name(VECTOR_TYPE(name) * vec, size_t index, type item)                           \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return -1;                                                                                                 \
        return vector_insert(vec->__internal, index, &item);                                                           \
    }

#define VECTOR_ERASE(type, name)                                                                                       \
    static inline int vector_erase_##name(VECTOR_TYPE(name) * vec, size_t index)                                       \
    {                                                                                                                  \
        if (!vec)                                                                                                      \
            return -1;                                                                                                 \
        return vector_erase(vec->__internal, index);                                                                   \
    }

#define VECTOR_DEFINE_TYPE(type, name)                                                                                 \
    typedef struct VECTOR_TYPE(name) {                                                                                 \
        vector_t* __internal;                                                                                          \
    } VECTOR_TYPE(name);                                                                                               \
    VECTOR_CREATE(type, name)                                                                                          \
    VECTOR_DESTROY(type, name)                                                                                         \
    VECTOR_AT(type, name)                                                                                              \
    VECTOR_EMPTY(type, name)                                                                                           \
    VECTOR_SIZE(type, name)                                                                                            \
    VECTOR_CAPACITY(type, name)                                                                                        \
    VECTOR_RESIZE(type, name)                                                                                          \
    VECTOR_RESERVE(type, name)                                                                                         \
    VECTOR_SHRINK_TO_FIT(type, name)                                                                                   \
    VECTOR_PUSH_BACK(type, name)                                                                                       \
    VECTOR_PUSH_FRONT(type, name)                                                                                      \
    VECTOR_POP_BACK(type, name)                                                                                        \
    VECTOR_POP_FRONT(type, name)                                                                                       \
    VECTOR_INSERT(type, name)                                                                                          \
    VECTOR_ERASE(type, name)

#endif // __FELIX_VECTOR_TYPE_GEN_H__
