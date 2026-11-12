#include "fibheap.h"
#include "heap.h"

#define COUNT_ELEMENTS 50000
#define REPEATS 4
#define MIN_KEY 10000
#define MAX_KEY 200000
#define EXP_COUNT 100
#define EXP1_DATA_FILE "lab3/experiment1.dat"
#define EXP2_DATA_FILE "lab3/experiment2.dat"

static double wtime(void);
static int getrand(int min, int max);
static void fill_heaps(fibheap **fib_heap, minheap *bin_heap, const int *keys, int count);
static fibheap *find_fib_node(fibheap *root, int key);
static size_t collect_fib_roots(fibheap *heap, fibheap **nodes);
static void exp1_main(void);
static void exp2_main(void);

int main(void)
{
    exp1_main();
    exp2_main();
    return 0;
}

static double wtime(void){
    struct timespec time;
    timespec_get(&time, TIME_UTC);
    return (double)time.tv_sec + (double)time.tv_nsec * 1e-9;
}

static int getrand(int min, int max){
    return min + rand() % (max - min + 1);
}

static void fill_heaps(fibheap **fib_heap, minheap *bin_heap, const int *keys, int count){
    for (int i = 0; i < count; i++) {
        *fib_heap = fibheap_insert(*fib_heap, keys[i], "0");
        minheap_insert(bin_heap, keys[i], "0");
    }
}

static fibheap *find_fib_node(fibheap *root, int key){
    if (root == NULL) return NULL;
    fibheap *node = root;
    do {
        if (node->key == key) return node;
        fibheap *found = find_fib_node(node->child, key);
        if (found != NULL) return found;
        node = node->right;
    } while (node != root);
    return NULL;
}

// Сохраняет указатели на корни сразу после последовательности вставок.
static size_t collect_fib_roots(fibheap *heap, fibheap **nodes){
    if (heap == NULL || heap->min == NULL) return 0;
    size_t count = 0;
    fibheap *node = heap->min;
    do {
        nodes[count++] = node;
        node = node->right;
    } while (node != heap->min);
    return count;
}


static void exp1_main(void){
    printf("%-9s %-18s %-18s %-18s %-18s\n",
           "N", "bin extract x100", "fib extract x100",
           "bin decrease x100", "fib decrease x100");

    for (int count = COUNT_ELEMENTS; count <= COUNT_ELEMENTS * REPEATS; count += COUNT_ELEMENTS) {
        int *keys = malloc(sizeof(*keys) * (size_t)count);
        if (keys == NULL) return;
        for (int i = 0; i < count; i++)
            keys[i] = getrand(MIN_KEY, MAX_KEY);

        fibheap *fib_heap = NULL;
        minheap *bin_heap = create_minheap(count);
        if (bin_heap == NULL) {
            free(keys);
            return;
        }
        fill_heaps(&fib_heap, bin_heap, keys, count);

        double bin_extract_time = 0.0;
        double fib_extract_time = 0.0;
        for (int i = 0; i < EXP_COUNT; i++) {
            double begin = wtime();
            minheap_extractmin(bin_heap);
            bin_extract_time += wtime() - begin;
        }
        for (int i = 0; i < EXP_COUNT; i++) {
            double begin = wtime();
            fibheap *node = fibheap_extractmin(fib_heap);
            fib_extract_time += wtime() - begin;
            free(node);
        }

        free_minheap(bin_heap);
        fibheap_free(&fib_heap);

        fib_heap = NULL;
        bin_heap = create_minheap(count);
        if (bin_heap == NULL) {
            free(keys);
            return;
        }
        fill_heaps(&fib_heap, bin_heap, keys, count);

        double bin_decrease_time = 0.0;
        double fib_decrease_time = 0.0;
        for (int i = 0; i < EXP_COUNT; i++) {
            int new_key = MIN_KEY - i - 1;
            double begin = wtime();
            minheap_decrease_key(bin_heap, keys[i], new_key);
            bin_decrease_time += wtime() - begin;
        }
        for (int i = 0; i < EXP_COUNT; i++) {
            fibheap *node = find_fib_node(fib_heap->min, keys[i]);
            if (node == NULL) continue;
            int new_key = MIN_KEY - i - 1;
            double begin = wtime();
            fibheap_decrease_key(fib_heap, node, new_key);
            fib_decrease_time += wtime() - begin;
        }

        printf("%-9d %-18.9f %-18.9f %-18.9f %-18.9f\n",
               count, bin_extract_time, fib_extract_time,
               bin_decrease_time, fib_decrease_time);
        
        free_minheap(bin_heap);
        fibheap_free(&fib_heap);
        free(keys);
    }
    /*
    Несмотря на амортизированную сложность fibheap_extractmin O(log⁡n),
    в эксперименте она работает медленнее бинарной кучи.
    Причина заключается в отложенном уплотнении Fibonacci heap:
    после последовательности вставок куча содержит большое количество
    отдельных корней, и первый вызов extract-min выполняет их консолидацию.
    Один такой вызов может иметь фактическую сложность O(n).
    Бинарная куча выполняет extract-min за O(log⁡n) в худшем случае и благодаря 
    представлению в виде массива имеет меньшие накладные расходы и лучшую локальность памяти. 
    Fibonacci heap показывает преимущество на операции decrease-key, имеющей амортизированную 
    сложность O(1).
     */
}
static void exp2_main(void)
{

    printf("\nТаблица 2: суммарное время всех операций\n");

    printf("%-9s %-18s %-18s %-18s %-18s\n",
           "N",
           "bin extract all",
           "fib extract all",
           "bin decrease all",
           "fib decrease all");

    for (int count = COUNT_ELEMENTS;
         count <= COUNT_ELEMENTS * REPEATS;
         count += COUNT_ELEMENTS) {
        int *keys = malloc(sizeof(*keys) * (size_t)count);
        fibheap **fib_nodes = malloc(sizeof(*fib_nodes) * (size_t)count);
        fibheap **extracted = malloc(sizeof(*extracted) * (size_t)count);
        if (keys == NULL || fib_nodes == NULL || extracted == NULL) {
            free(keys);
            free(fib_nodes);
            free(extracted);
            return;
        }
        for (int i = 0; i < count; i++)
            keys[i] = getrand(MIN_KEY, MAX_KEY);

        fibheap *fib_heap = NULL;
        minheap *bin_heap = create_minheap(count);
        if (bin_heap == NULL) {
            free(keys);
            free(fib_nodes);
            free(extracted);
            return;
        }
        fill_heaps(&fib_heap, bin_heap, keys, count);

        double begin = wtime();
        while (bin_heap->nnodes > 0)
            minheap_extractmin(bin_heap);
        double bin_extract_all_time = wtime() - begin;

        begin = wtime();
        for (int i = 0; i < count; i++)
            extracted[i] = fibheap_extractmin(fib_heap);
        double fib_extract_all_time = wtime() - begin;

        for (int i = 0; i < count; i++) free(extracted[i]);
        free_minheap(bin_heap);
        fibheap_free(&fib_heap);

        fib_heap = NULL;
        bin_heap = create_minheap(count);
        if (bin_heap == NULL) {
            free(keys);
            free(fib_nodes);
            free(extracted);
            return;
        }
        fill_heaps(&fib_heap, bin_heap, keys, count);

        size_t fib_count = collect_fib_roots(fib_heap, fib_nodes);
        if (fib_count != (size_t)count) {
            free_minheap(bin_heap);
            fibheap_free(&fib_heap);
            free(keys);
            free(fib_nodes);
            free(extracted);
            return;
        }

        begin = wtime();
        // Обход слева направо не затрагивает узлы в ещё не пройденных индексах.
        for (int i = 1; i <= count; i++)
            minheap_decrease_at(bin_heap, i, -i);
        double bin_decrease_all_time = wtime() - begin;

        begin = wtime();
        for (int i = 0; i < count; i++)
            fibheap_decrease_key(fib_heap, fib_nodes[i], -i - 1);
        double fib_decrease_all_time = wtime() - begin;

        printf("%-9d %-18.9f %-18.9f %-18.9f %-18.9f\n",
               count,
               bin_extract_all_time,
               fib_extract_all_time,
               bin_decrease_all_time,
               fib_decrease_all_time);
        

        free_minheap(bin_heap);
        fibheap_free(&fib_heap);
        free(keys);
        free(fib_nodes);
        free(extracted);
    }
    /*
    При последовательном извлечении всех элементов бинарная куча
    выполняет n операций extract-min сложностью O(log n), поэтому
    суммарная сложность составляет O(n log n). Для Fibonacci heap
    амортизированная сложность одного extract-min также равна O(log n),
    а суммарная сложность извлечения всех элементов — O(n log n).
    На практике Fibonacci heap работает медленнее из-за консолидации,
    переходов по указателям и худшей локальности памяти по сравнению
    с массивом бинарной кучи.

    При уменьшении всех ключей оптимизированная бинарная куча получает
    индекс элемента без линейного поиска. Один вызов decrease-key
    выполняет подъём элемента за O(log n), поэтому уменьшение всех
    ключей занимает O(n log n). В Fibonacci heap decrease-key имеет
    амортизированную сложность O(1), поэтому обработка всех элементов
    занимает O(n). Сразу после вставок все Fibonacci-узлы являются
    корнями, поэтому вырезание и каскадное вырезание не выполняются.
    Это объясняет преимущество Fibonacci heap в данном эксперименте.
    */
}
