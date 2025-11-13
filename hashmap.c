#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stddef.h>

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

HashMap* create_map();
void put(HashMap*, char*, void*, size_t);
void get(HashMap*, char*);
void pop(HashMap*, char*);
unsigned long hash(const char*);

HashMap* create_map() {
    HashMap* map = malloc(sizeof(HashMap));
    if(!map) return NULL;

    for(int i = 0; i < MAP_SIZE; i++){
        map->buckets[i] = NULL;
    }
    return map;
}

void put(HashMap* map, char* key, void* data, size_t size) {
    
    int pos = hash(key);
    Node* curr = map->buckets[pos];

    while(curr) {
        if(strcmp(curr->key, key) == 0) {
            free(curr->data);
            curr->data = malloc(size);
            memcpy(curr->data, data, size);
            return;
        }
        curr = curr->next;
    }

    Node* new_node = malloc(sizeof(Node));
    new_node->key = strdup(key);
    new_node->data = malloc(size);
    memcpy(new_node->data, data, size);
    new_node->size = size;
    new_node->next = map->buckets[pos];
    map->buckets[pos] = new_node;
}

void get(HashMap* map, char* key) {

    int pos = hash(key);
    Node* curr = map->buckets[pos];

    while(curr){
        if(strcmp(curr->key, key) == 0) {
            printf("%d\n", *(int*)curr->data);
            return;
        }
        curr = curr->next;
    }
    printf("Key not found\n");
}

void pop(HashMap* map, char* key) {
    
    int pos = hash(key);
    Node* prev = NULL;
    Node* curr = map->buckets[pos];

    while(curr) {
        if (strcmp(curr->key, key) == 0) {
            if (prev) {
                prev->next = curr->next;
            } else {
                map->buckets[pos] = curr->next;
            }

            free(curr->key);
            if (curr->data) free(curr->data);
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("\nKey not found.");
}

unsigned long hash(const char* str) {
    unsigned long h = 5381;
    int c;
    while ((c = *str++)) {
        h = ((h << 5) + h) + c;
    }
    return h % MAP_SIZE;
}
