#include "hashtable.h"

void *reallocate(void* pointer, size_t oldSize, size_t newSize) {
    if (newSize == 0) {
        free(pointer);
        return NULL;
    }

    void* result = realloc(pointer, newSize);
    if (result == NULL) exit(1);
    return result;
}

static u_int32_t hash(const char *key) {
    u_int32_t hash = 2166136261u;
    int i = 0;
    while (key[i] != '\0') {
        hash ^= (u_int8_t)key[i];
        hash *= 16777619;
        i+=1;
    }
    return hash;
}

bool is_equal(char*a, char* b) {
    int i = 0;
    while (true) {
        if (a[i] != b[i]) {
            return false;
        }
        if (a[i] == '\0') {
            break;
        }
        i += 1;
    }
    return true;
}

static Entry* findEntry(Entry* entries, int capacity, char* key) {
    u_int32_t index = hash(key) % capacity;
    for (;;) {
        Entry* entry = &entries[index];
        if (entry->key == NULL || is_equal(entry->key, key)) {
            return entry;
        }
        index = (index + 1) % capacity;
    }
}

bool tableGet(Table* table, char* key, Var* var) {
    if (table->count == 0) return false;

    Entry* entry = findEntry(table->entries, table->capacity, key);
    if (entry->key == NULL) return false;

    *var = entry->var;
    return true;
}

static void adjustCapacity(Table* table, int capacity) {
    Entry* entries = ALLOCATE(Entry, capacity);

    for (int i = 0; i < capacity; i++) {
        entries[i].key = NULL;
//        entries[i].var = NULL;
    }

    for (int i = 0; i < table->capacity; i++) {
        Entry* entry = &table->entries[i];
        if (entry->key == NULL) continue;

        Entry* dest = findEntry(entries, capacity, entry->key);
        dest->key = entry->key;
        dest->var = entry->var;
    }

    FREE_ARRAY(Entry, table->entries, table->capacity);
    table->entries = entries;
    table->capacity = capacity;
}

bool tableSet(Table* table, char* key, Var var) {
    if (table->count + 1 > table->capacity * 0.75) {
        int capacity = GROW_CAPACITY(table->capacity);
        adjustCapacity(table, capacity);
    }

    Entry* entry = findEntry(table->entries, table->capacity, key);
    bool isNewKey = entry->key == NULL;
    if (isNewKey) table->count++;

    entry->key = key;
    entry->var = var;
    return isNewKey;
}
