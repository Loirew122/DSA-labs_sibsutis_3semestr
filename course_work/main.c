#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "hash_table.h"
#include "perfect_hash.h"
void exp1();
static int exp2_main(void);
static int exp2_build(uint32_t key_count);

int main(void) {
    exp1();
    return exp2_main();
}

void exp1(){
    uint32_t keys[] = {0, 2, 4, 6};
    const uint32_t p = 17;
    const uint32_t key_count = 4;

    srand(1);
    uint32_t a, b;
    hash_choose_parameters(&a, &b, p);

    HashTable universal_table;
    if (!hash_table_init(&universal_table, key_count, a, b, p)){
        fputs("Не удалось создать универсальную хеш-таблицу\n", stderr);
        return;
    }
    for (size_t i = 0; i<key_count; i++){
        if (!hash_table_insert(&universal_table, keys[i])){
            fputs("Не удалось вставить ключ\n", stderr);
            hash_table_destroy(&universal_table);
            return;
        }
    }

    PerfectHashTable perfect_table;
    if (!perfect_hash_build(&perfect_table, keys, key_count, p)){
        fputs("Не удалось построить FKS\n", stderr);
        hash_table_destroy(&universal_table);
        return ;
    }

    const uint32_t queries[] = {0, 2, 4, 6, 1, 3, 5, 7};
    for (size_t i = 0; i < sizeof queries / sizeof queries[0]; i++) {
        uint32_t key = queries[i];
        bool in_universal = hash_table_contains(&universal_table, key);
        bool in_perfect = perfect_hash_contains(&perfect_table, key);

        fprintf(stderr, "Ключ %" PRIu32 ": универсальная — %s, FKS — %s\n", key,
               in_universal ? "найден" : "не найден",
               in_perfect ? "найден" : "не найден");
    }

    perfect_hash_destroy(&perfect_table);
    hash_table_destroy(&universal_table);
    return ;
}

static double wtime(void) {
    struct timespec time;
    timespec_get(&time, TIME_UTC);
    return (double)time.tv_sec + (double)time.tv_nsec * 1e-9;
}

static bool exp_search(const HashTable *universal_table, PerfectHashTable *perfect_table,
                       const uint32_t *queries, size_t count, bool expected_found,
                       double *universal_ns, double *fks_ns){
    size_t universal_found = 0;
    double start = wtime();
    for (size_t i = 0; i<count; i++){
        universal_found += hash_table_contains(universal_table, queries[i]);
    }
    *universal_ns = (wtime() - start) * 1e9 / (double)count;

    size_t fks_found = 0;
    start = wtime();
    for (size_t i = 0; i<count; i++){
        fks_found += perfect_hash_contains(perfect_table, queries[i]);
    }
    *fks_ns = (wtime() - start) * 1e9 / (double)count;

    size_t expected_count = expected_found ? count : 0;
    return universal_found == expected_count && fks_found == expected_count;
}

static void exp_memory(const HashTable *universal_table, const PerfectHashTable *perfect_table,
                       size_t key_count, size_t *universal_bytes, size_t *fks_bytes){
    *universal_bytes = sizeof *universal_table
                       + universal_table->bucket_count * sizeof *universal_table->buckets
                       + key_count * sizeof(HashNode);

    *fks_bytes = sizeof *perfect_table
                 + perfect_table->bucket_count * sizeof *perfect_table->buckets;
    for (size_t i = 0; i<perfect_table->bucket_count; i++){
        const PerfectHashBucket *bucket = &perfect_table->buckets[i];
        *fks_bytes += bucket->slots_count * sizeof *bucket->slots;
    }
}

static int exp2_main(void){
    printf(" %8s    %18s    %14s    %18s    %12s    %18s    %12s    %15s    %9s\n",
           "n", "universal_build_ms", "fks_build_ms",
           "universal_hit_ns", "fks_found_ns", "universal_miss_ns", "fks_miss_ns",
           "universal_bytes", "fks_bytes");
    for (uint32_t key_count = 10000; key_count<=100000; key_count+=10000){
        if (exp2_build(key_count) != 0) return 1;
    }
    return 0;
}

static int exp2_build(uint32_t key_count){
    const uint32_t p = 200003;
    uint32_t *keys = malloc(key_count * sizeof *keys);
    if (keys == NULL){
        fputs("Не удалось выделить массив ключей\n", stderr);
        return 1;
    }

    for (uint32_t i = 0; i<key_count; i++){
        keys[i] = i;
    }

    srand(1);
    HashTable universal_table = {0};
    PerfectHashTable perfect_table = {0};
    uint32_t a, b;

    double start = wtime();
    hash_choose_parameters(&a, &b, p);
    if (!hash_table_init(&universal_table, key_count, a, b, p)){
        fputs("Не удалось создать универсальную хеш-таблицу\n", stderr);
        free(keys);
        return 1;
    }
    for (size_t i = 0; i<key_count; i++){
        if (!hash_table_insert(&universal_table, keys[i])){
            fputs("Не удалось вставить ключ\n", stderr);
            hash_table_destroy(&universal_table);
            free(keys);
            return 1;
        }
    }
    double universal_ms = (wtime() - start) * 1000.0;

    start = wtime();
    if (!perfect_hash_build(&perfect_table, keys, key_count, p)){
        fputs("Не удалось построить FKS\n", stderr);
        hash_table_destroy(&universal_table);
        free(keys);
        return 1;
    }
    double perfect_ms = (wtime() - start) * 1000.0;

    double universal_hit_ns, fks_found_ns;
    bool found_ok = exp_search(&universal_table, &perfect_table, keys, key_count,
                              true, &universal_hit_ns, &fks_found_ns);

    for (uint32_t i = 0; i<key_count; i++){
        keys[i] = key_count + i;
    }

    double universal_miss_ns, fks_miss_ns;
    bool misses_ok = exp_search(&universal_table, &perfect_table, keys, key_count,
                                false, &universal_miss_ns, &fks_miss_ns);

    if (found_ok && misses_ok){
        size_t universal_bytes, fks_bytes;
        exp_memory(&universal_table, &perfect_table, key_count, &universal_bytes, &fks_bytes);

        printf("%9" PRIu32 "    %18.6f    %14.6f    %18.3f    %12.3f    %18.3f    %12.3f    %15zu    %9zu\n",
               key_count, universal_ms, perfect_ms,
               universal_hit_ns, fks_found_ns, universal_miss_ns, fks_miss_ns,
               universal_bytes, fks_bytes);
    } else {
        fputs("Неожиданный результат поиска\n", stderr);
    }

    perfect_hash_destroy(&perfect_table);
    hash_table_destroy(&universal_table);
    free(keys);
    return found_ok && misses_ok ? 0 : 1;
}
