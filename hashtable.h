#pragma once
#include "common.h"

void* reallocate(void* pointer, size_t oldSize, size_t newSize);

bool tableGet(Table* table, char* key, Var* var);

bool tableSet(Table* table, char* key, Var var);

#define ALLOCATE(type, count) \
    (type*)reallocate(NULL, 0, sizeof(type) * (count))

#define GROW_CAPACITY(capacity) \
    ((capacity) < 8 ? 8 : (capacity) * 2)

#define FREE_ARRAY(type, pointer, oldCount) \
    reallocate(pointer, sizeof(type) * (oldCount), 0)
