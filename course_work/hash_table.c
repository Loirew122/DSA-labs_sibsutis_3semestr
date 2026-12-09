#include <stdlib.h>

#include "hash_table.h"


/*
 * Вычисляет индекс корзины для выбранной функции универсального семейства O(1)
 * key — неотрицательный ключ, меньший p.
 * a — множитель: от 1 до p - 1.
 * b — слагаемое: от 0 до p - 1.
 * p — простое число, большее любого допустимого ключа.
 * bucket_count — количество корзин, больше нуля.
 */
size_t universal_hash_index(uint32_t key, uint32_t a, uint32_t b, uint32_t p,
                            size_t bucket_count) {
    return (((uint64_t)a * key + b) % p) % bucket_count;
}

//Выделяет массив из m пустых корзин и сохраняет параметры хеша за O(m)
bool hash_table_init(HashTable *hash_table, uint32_t bucket_count, uint32_t a, 
                        uint32_t b, uint32_t p){
    if (bucket_count == 0) return false;
    HashNode **buckets = calloc(bucket_count, sizeof *buckets);
    if (buckets == NULL) return false;
    
    hash_table->buckets = buckets;
    hash_table->bucket_count = bucket_count;
    hash_table->a = a;
    hash_table->b = b;
    hash_table->p = p;
    return true;
}

//Вставляет новый узел в голову нужной цепочки за O(1)
bool hash_table_insert(HashTable *table, uint32_t key){
    if (key>=table->p) return false;
    size_t index = universal_hash_index(key, table->a, table->b, table->p, table->bucket_count);
    HashNode *node = malloc(sizeof *node);
    if (node == NULL) return false;
    node->key = key;
    node->next = table->buckets[index];
    table->buckets[index] = node;
    return true;
}

// Ищет ключ в цепочке его корзины без изменения таблицы; O(1 + k)
bool hash_table_contains(const HashTable *table, uint32_t key){
    if (key >= table->p) return false;
    size_t index = universal_hash_index(key, table->a, table->b, table->p, table->bucket_count);
    for (HashNode *node = table->buckets[index]; node!=NULL; node = node->next){
        if (node->key == key) return true;
    }
    return false;
}

//освобождает таблицу и ее корзины O(m+n) m корзин n узлов
void hash_table_destroy(HashTable *table){
    for (size_t i = 0; i < table->bucket_count; i++) {
        HashNode *node = table->buckets[i];
        while (node != NULL) {
            HashNode *next = node->next;
            free(node);
            node = next;
        }
    }
    free(table->buckets);
    *table = (HashTable){0};
}
// Возвращает равномерное случайное число в диапазоне без перекоса от %; ожидаемое время O(1)
static uint32_t random_below(uint32_t bound) {
    const uint64_t range = (uint64_t)RAND_MAX + 1;
    const uint64_t limit = range - range % bound;
    uint32_t value;

    do {
        value = (uint32_t)rand();
    } while (value >= limit);

    return value % bound;
}
// Выбирает случайные a и b для хеш-функции O(1)
void hash_choose_parameters(uint32_t *a, uint32_t *b, uint32_t p) {
    *a = 1 + random_below(p - 1);
    *b = random_below(p);
}
