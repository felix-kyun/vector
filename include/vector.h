#pragma once
#ifndef __VECTOR_MAIN_H__
#define __VECTOR_MAIN_H__

#include <stdbool.h>
#include <stddef.h>

// forward declaration
typedef struct vector_t vector_t;

#define INITIAL_CAPACITY     8
#define VECTOR_GROWTH_FACTOR 2
#define SIZE_MAX             ((size_t)-1)

vector_t* vector_create(size_t item_size);
void      vector_destroy(vector_t* vec);

// helpers
inline void*  vector_at(vector_t* vec, size_t index);
inline bool   vector_empty(vector_t* vec);
inline size_t vector_size(vector_t* vec);
inline size_t vector_capacity(vector_t* vec);
inline int    vector_resize(vector_t* vec, size_t new_size);
inline int    vector_reserve(vector_t* vec, size_t new_capacity);
inline int    vector_shrink_to_fit(vector_t* vec);

int vector_push_back(vector_t* vec, void* item);
int vector_push_front(vector_t* vec, void* item);

void* vector_pop_back(vector_t* vec);
void* vector_pop_front(vector_t* vec);

int vector_insert(vector_t* vec, size_t index, void* item);
int vector_erase(vector_t* vec, size_t index);

#endif // __VECTOR_MAIN_H__
