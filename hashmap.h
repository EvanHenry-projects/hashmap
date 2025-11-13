#ifndef HASHMAP_H
#define HASHMAP_H

#include <stddef.h>  // for size_t

#define MAP_SIZE 100

typedef struct Node {
    char* key;
    void* data;
    size_t size;
    struct Node* next;
} Node;

typedef struct HashMap {
    Node* buckets[MAP_SIZE];
} HashMap;

// Creates a new hash map
HashMap* create_map();

// Inserts or updates a key-value pair
void put(HashMap* map, char* key, void* data, size_t size);

// Retrieves and prints value by key (prints "Key not found" if missing)
void get(HashMap* map, char* key);

// Removes a key from the map
void pop(HashMap* map, char* key);

// Hash function for string keys
unsigned long hash(const char* str);

#endif // HASHMAP_H

