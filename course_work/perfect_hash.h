#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
typedef struct PerfectHashBucket{
    uint32_t *slots; // массив ключей 
    size_t slots_count; // длинна массива ключей 
    uint32_t a; // коэфиценты функции этой корзины 
    uint32_t b;  
}PerfectHashBucket;

typedef struct PerfectHashTable{
    PerfectHashBucket * buckets;
    size_t bucket_count;
    uint32_t a, b, p;
}PerfectHashTable;

void perfect_hash_count_buckets(const uint32_t *keys, size_t key_count,
                        uint32_t a, uint32_t b, uint32_t p, size_t *bucket_sizes);

uint64_t perfect_hash_choose_first_level(const uint32_t *keys, size_t key_count,
                        uint32_t *a, uint32_t *b, uint32_t p, size_t *bucket_sizes);

bool perfect_hash_build_bucket(PerfectHashBucket *bucket, const uint32_t *keys, size_t key_count,
                               uint32_t p);

bool perfect_hash_build(PerfectHashTable *table, uint32_t *keys, size_t key_count, 
                            size_t p);
bool perfect_hash_contains(PerfectHashTable *table, uint32_t key);
void perfect_hash_destroy(PerfectHashTable *table);
bool perfect_hash_count_collisions(uint32_t *keys, size_t n, uint32_t p,
                                   size_t *first, size_t *retries);
