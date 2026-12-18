#include "perfect_hash.h"
#include "hash_table.h"
static void perfect_hash_group_keys(uint32_t *keys, size_t key_count, uint32_t a, uint32_t b, uint32_t p, 
                                size_t *bucket_sizes, size_t *offsets, size_t *next,  uint32_t *grouped_keys);
// считает количество ключей для каждой корзины O(n)
void perfect_hash_count_buckets(const uint32_t *keys, size_t key_count,
                        uint32_t a, uint32_t b, uint32_t p, size_t *bucket_sizes) {
    for (size_t i = 0; i < key_count; i++) {
        bucket_sizes[i] = 0;
    }

    for (size_t i = 0; i < key_count; i++) {
        size_t index = universal_hash_index(keys[i], a, b, p, key_count);
        bucket_sizes[index]++;
    }
}

/*Подбирает a, b первого уровня так, чтобы
 сумма квадратов размеров корзин была < 4n; O(n)
*/
uint64_t perfect_hash_choose_first_level(const uint32_t *keys, size_t key_count,
                        uint32_t *a, uint32_t *b, uint32_t p, size_t *bucket_sizes){
    
    while(1){
        hash_choose_parameters(a, b, p);
        perfect_hash_count_buckets(keys, key_count, *a, *b, p, bucket_sizes);
        uint64_t sum = 0;
        for(size_t i = 0; i<key_count; i++){
            sum+=(uint64_t) bucket_sizes[i] * bucket_sizes[i];
        }
        if (sum < 4* (uint64_t)key_count) return sum;
    }
}
/*

1. Пробуем: генерируем случайные a и b и считаем через perfect_hash_count_buckets, сколько ключей попало в каждую корзину.
2. Оцениваем память: складываем квадраты размеров всех корзин (\(\sum n_i^2\)) — именно столько ячеек понадобится на втором уровне.
3. Принимаем или повторяем: если сумма < 4 * n, параметры удачные (памяти уйдёт мало, в среднем срабатывает за 1–2 попытки) — возвращаем эту сумму. Иначе крутим цикл заново.
*/


// Строит вторичную таблицу размера k^2 без коллизий, подбирая a и b; ожидаемое время O(k^2)
bool perfect_hash_build_bucket(PerfectHashBucket *bucket, const uint32_t *keys, size_t key_count,
                               uint32_t p){
    if (key_count == 0 || key_count > SIZE_MAX / key_count) return false;
    size_t slots_count = key_count * key_count;
    if (slots_count > SIZE_MAX / sizeof(uint32_t)) return false;

    uint32_t *slots = malloc(slots_count * sizeof *slots);
    if (slots == NULL) return false;

    while(1){
        for (size_t i = 0; i<slots_count; i++){
            slots[i] = p;
        }

        uint32_t a, b;
        hash_choose_parameters(&a, &b, p);
        bool collision = false;

        for (size_t i = 0; i<key_count; i++){
            size_t index = universal_hash_index(keys[i], a, b, p, slots_count);
            if (slots[index] != p){
                collision = true;
                break;
            }
            slots[index] = keys[i];
        }

        if (collision) continue;

        bucket->slots = slots;
        bucket->slots_count = slots_count;
        bucket->a = a;
        bucket->b = b;
        return true;
    }
}
/*
1. Выделяем массив: проверяем защиту от переполнения и выделяем slots размером \(k^{2}\) (где \(k\) — число ключей в этой корзине).
2. Ставим заглушки: заполняем весь массив числом p (оно работает как маркер «пусто», так как все реальные ключи строго меньше p).
3. Раскладываем ключи: берём случайные a и b и пытаемся разложить ключи по слотам. Если в слоте уже не p — случилась коллизия, прерываемся и пробуем новые a, b (в среднем нужно 1–2 попытки).
4. Сохраняем результат: как только все ключи легли без единой коллизии, записываем массив и параметры в структуру bucket.
*/

static void perfect_hash_group_keys(uint32_t *keys, size_t key_count, uint32_t a, uint32_t b, uint32_t p, 
                                size_t *bucket_sizes, size_t *offsets, size_t *next,  uint32_t *grouped_keys){
    size_t start = 0;
    //резервирует каждой корзине участок в group_keys
    for(size_t i = 0; i<key_count; i++){
        offsets[i] = start;
        next[i] = start;
        start+=bucket_sizes[i];
    }
    // раскладывает ключи
    for (size_t i = 0; i<key_count; i++){
        size_t index = universal_hash_index(keys[i], a, b, p, key_count);
        grouped_keys[next[index]] = keys[i];
        next[index]++;
    }
}

// построение идеальной хеш таблицы
bool perfect_hash_build(PerfectHashTable *table, uint32_t *keys, size_t key_count, 
                            size_t p){
    if (key_count == 0) return false;

    PerfectHashBucket *buckets = calloc(key_count, sizeof(*buckets));

    // временные массивы чтобы заполинть ведра, сколько ключей попадет в каждую корзину 
    size_t *bucket_sizes = calloc(key_count, sizeof(*bucket_sizes)); 
     // c какой позиции в grouped_keys начинается группа каждой корзины 
    size_t *offsets = calloc(key_count, sizeof(*offsets));
    size_t *next = calloc(key_count, sizeof(*next));
    // массив самих ключей разложенных по группам
    uint32_t *grouped_keys = calloc(key_count, sizeof(*grouped_keys));

    uint32_t a, b;
    size_t i = 0;
    if (buckets && bucket_sizes && offsets && next && grouped_keys){
        perfect_hash_choose_first_level(keys, key_count, &a, &b, p, bucket_sizes);
        perfect_hash_group_keys(keys, key_count, a, b, p, bucket_sizes, offsets, next, grouped_keys);

        for (; i<key_count; i++){
            if (bucket_sizes[i] == 0) continue;
            if (!perfect_hash_build_bucket(&buckets[i], grouped_keys + offsets[i], bucket_sizes[i], p)){
                break;
            }
        }
    }
    free(grouped_keys);
    free(next);
    free(offsets);
    free(bucket_sizes);

    if (i!=key_count){
        for (size_t j = 0; j<i; j++){
            free(buckets[j].slots);
        }
        free(buckets);
        return false;
    }

    table->buckets = buckets;
    table->bucket_count = key_count;
    table->a = a;
    table->b = b;
    table->p = p;
    return true;
}
// проверяет наличие ключа в таблице О(1)
bool perfect_hash_contains(PerfectHashTable *table, uint32_t key){
    if (table->bucket_count == 0 || key >= table->p) return false;
    size_t index = universal_hash_index(key, table->a, table->b, table->p, table->bucket_count);
    PerfectHashBucket *bucket = &table->buckets[index];
    if (bucket->slots_count == 0) return false;
    size_t slot = universal_hash_index(key, bucket->a, bucket->b, table->p, bucket->slots_count);
    if (bucket->slots[slot] == key) return true;
    return false;

}

// отчистка(сбрасывание полей)
void perfect_hash_destroy(PerfectHashTable *table){
    for (size_t i = 0; i<table->bucket_count; i++){
        free(table->buckets[i].slots);
    }
    free(table->buckets);
    *table = (PerfectHashTable){0};
}
// Повторяет размещение во вторичной таблице до первой успешной попытки.
static void count_bucket_retries(const uint32_t *keys, size_t k, uint32_t p,
                                 bool *used, size_t *retries){
    size_t count = k * k;
    while (1){
        for (size_t i = 0; i<count; i++) used[i] = false;
        uint32_t a, b;
        hash_choose_parameters(&a, &b, p);
        size_t i = 0;
        for (; i<k; i++){
            size_t slot = universal_hash_index(keys[i], a, b, p, count);
            if (used[slot]) break;
            used[slot] = true;
        }
        if (i == k) return;
        (*retries)++;
    }
}

// Для различных ключей из [0, p) моделирует построение без хранения готовой таблицы.
bool perfect_hash_count_collisions(uint32_t *keys, size_t n, uint32_t p,
                                   size_t *first, size_t *retries){
    if (n == 0 || n > p || n > SIZE_MAX / 4) return false;
    size_t *sizes = calloc(n, sizeof *sizes);
    size_t *offsets = calloc(n, sizeof *offsets);
    size_t *next = calloc(n, sizeof *next);
    uint32_t *grouped = calloc(n, sizeof *grouped);
    bool *used = calloc(4 * n, sizeof *used);
    bool ok = sizes && offsets && next && grouped && used;
    if (ok){
        uint32_t a, b;
        perfect_hash_choose_first_level(keys, n, &a, &b, p, sizes);
        perfect_hash_group_keys(keys, n, a, b, p, sizes, offsets, next, grouped);
        *first = *retries = 0;
        for (size_t i = 0; i<n; i++){
            if (sizes[i] == 0) continue;
            *first += sizes[i] - 1;
            count_bucket_retries(grouped + offsets[i], sizes[i], p, used, retries);
        }
    }
    free(used);
    free(grouped);
    free(next);
    free(offsets);
    free(sizes);
    return ok;
}
