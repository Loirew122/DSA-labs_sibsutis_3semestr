#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
//
typedef struct HashNode{
    uint32_t key;
    struct HashNode *next;
} HashNode;

// 
typedef struct HashTable{
    HashNode **buckets; // массив указателей на начала цепочек
    size_t bucket_count; // его длинна 
    // параметры выбранной хеш функции (a, b, p)
    uint32_t a; 
    uint32_t b;
    uint32_t p;
}HashTable;

size_t universal_hash_index(uint32_t key, uint32_t a, uint32_t b, uint32_t p,
                            size_t bucket_count);

bool hash_table_init(HashTable *hash_table, uint32_t bucket_count, uint32_t a, 
                        uint32_t b, uint32_t p);

bool hash_table_insert(HashTable *table, uint32_t key);

bool hash_table_contains(const HashTable *table, uint32_t key);

void hash_table_destroy(HashTable *table);

void hash_choose_parameters(uint32_t *a, uint32_t *b, uint32_t p);
