#include "heap.h"
#include "algorithms.h"
#include <time.h>
static int exp1_main(void);


int main(void){
    return exp1_main();
}

static double wtime(void) {
    struct timespec time;
    timespec_get(&time, TIME_UTC);
    return (double)time.tv_sec + (double)time.tv_nsec * 1e-9;
}

static int getrand(int min, int max) {
    return min + rand() % (max - min + 1);
}


// заполняет(соеднияет каджую вершину с другой) матрицу графа O(V^2)
static void fill_complete_graph(matrix_graph *g) {
    for (int u = 1; u < g->vertices; u++) {
        for (int v = u + 1; v <= g->vertices; v++) {
            int weight = getrand(20, 100);
            add_edge_matrix(g, u, v, weight);
        }
    }
}
// заполняет графы на списке и на матрице сеточкой 
static void fill_grid_graphs(graph *list, matrix_graph *matrix,
                             int rows, int cols, bool random_weights) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            int u = row * cols + col + 1;

            if (col + 1 < cols) {
                int right = u + 1;
                int weight = random_weights ? getrand(20, 100) : 1;
                add_edge_graph(list, u, right, weight);
                add_edge_matrix(matrix, u, right, weight);
            }

            if (row + 1 < rows) {
                int down = u + cols;
                int weight = random_weights ? getrand(20, 100) : 1;
                add_edge_graph(list, u, down, weight);
                add_edge_matrix(matrix, u, down, weight);
            }
        }
    }
}

//память списка смежности 
static size_t list_graph_bytes(const graph *g) {
    size_t bytes = sizeof *g + (size_t)g->vertices * sizeof *g->adj_list;

    for (int u = 0; u < g->vertices; u++) {
        for (const adj_node *edge = g->adj_list[u]; edge; edge = edge->next)
            bytes += sizeof *edge;
    }

    return bytes;
}
// память матрицы смежности
static size_t matrix_graph_bytes(const matrix_graph *g) {
    size_t n = g->vertices;
    return sizeof *g + n * n * sizeof *g->weights;
}

// Измеряет время дейкстры на матрице и на списке с случайными весами .
static int measure_weighted_grid(int side) {
    matrix_graph *matrix = create_matrix_graph(side * side, 0);
    graph *list = create_graph(side * side, 0);
    int status = EXIT_FAILURE;

    if (matrix != NULL && list != NULL) {
        fill_grid_graphs(list, matrix, side, side, true);

        double start = wtime();
        dijkstra_result *matrix_result = dijkstra_algorithm_matrix(matrix, 1);
        double matrix_time = (wtime() - start) * 1000.0;

        start = wtime();
        dijkstra_result *list_result = dijkstra_algorithm_heap(list, 1);
        double list_time = (wtime() - start) * 1000.0;

        if (matrix_result != NULL && list_result != NULL) {
            printf("\nЭксперимент 3: решётка со случайными весами [20; 100]\n");
            printf("Матрица смежности: %.3f мс\n", matrix_time);
            printf("Список смежности: %.3f мс\n", list_time);
            status = EXIT_SUCCESS;
        }
        if (matrix_result != NULL)
            dijkstra_algoritm_free(matrix_result);
        if (list_result != NULL)
            dijkstra_algoritm_free(list_result);
    }

    free_matrix_graph(matrix);
    free_graph(list);
    if (status != EXIT_SUCCESS)
        fprintf(stderr, "Не удалось измерить время для взвешенной решётки\n");
    return status;
}

static int exp1_main(void) {
    enum { SIDE = 30, VERTICES = SIDE * SIDE };
    matrix_graph *full = create_matrix_graph(VERTICES, 0);
    matrix_graph *grid_matrix = create_matrix_graph(VERTICES, 0);
    graph *grid_list = create_graph(VERTICES, 0);
    int status = EXIT_FAILURE;
    if (full == NULL || grid_matrix == NULL || grid_list == NULL) {
        fprintf(stderr, "Не удалось создать графы\n");
    } else {
        // замер 3 структур по времени :  полная матрица, сетка на матрице и на списке
        fill_complete_graph(full);
        fill_grid_graphs(grid_list, grid_matrix, SIDE, SIDE, false);
        double start = wtime();
        dijkstra_result *a = dijkstra_algorithm_matrix(full, 1);
        double full_dijkstra_time = (wtime() - start) * 1000.0;
        start = wtime();
        dijkstra_result *b = dijkstra_algorithm_matrix(grid_matrix, 1);
        double grid_matrix_dijkstra_time = (wtime() - start) * 1000.0;
        start = wtime();
        dijkstra_result *c = dijkstra_algorithm_heap(grid_list, 1);
        double grid_list_dijkstra_time = (wtime() - start) * 1000.0;
        if (a && b && c) {
            printf("Exp1 :\nПолный граф, матрица: %.3f мс\n", full_dijkstra_time);
            printf("Решётка, матрица: %.3f мс\n", grid_matrix_dijkstra_time);
            printf("Решётка, список: %.3f мс\n", grid_list_dijkstra_time);
            status = EXIT_SUCCESS;
        } else {
            fprintf(stderr, "Не удалось вычислить кратчайшие пути\n");
        }
        // замер по памяти 
        printf("\nExp2: память решётки\n");
        printf("Матрица смежности: %zu байт\n", matrix_graph_bytes(grid_matrix));
        printf("Список смежности: %zu байт\n", list_graph_bytes(grid_list));
        // демонстрация результатов 
        if (status == EXIT_SUCCESS) {
            printf("\nМаршрут в полном графе\n");
            dijkstra_print_single_path(a, 1, VERTICES);
            printf("\nМаршрут в решётке\n");
            dijkstra_print_single_path(b, 1, VERTICES);
        }

        if (a) dijkstra_algoritm_free(a);
        if (b) dijkstra_algoritm_free(b);
        if (c) dijkstra_algoritm_free(c);
    }

    free_matrix_graph(full);
    free_matrix_graph(grid_matrix);
    free_graph(grid_list);
    // замер со случаными весами
    if (status == EXIT_SUCCESS)
        status = measure_weighted_grid(SIDE);

    return status;
}
/*
1 время полной матрицы зависит от обхода 810000 ячеек
список смежности работает быстрее чем матрица тк матрица просматривает всю 
строку (В матрице смежности строка u хранит веса рёбер из вершины u во все остальные вершины )
а список только соседей 

2
матрица хранит V^2 вершин не зависимо от их наличия но скорость вычисления у нее O(1)
список хранит  массив указателей на V вершин и два узла на каждое не ориентированное ребро
поэтому занимает O(V+E) но скорость вычисления требует прохода по всем вершинам чтобы посчитать вес

3 
В первом эксперименте все рёбра решётки имеют вес 1, поэтому
длина пути равна числу шагов. Дейкстра обрабатывает вершины
по слоям: сначала на расстоянии 1, затем 2 и так далее.
Первое конечное расстояние до вершины уже является кратчайшим.

При случайных весах от 20 до 100 порядок обработки зависит
от суммы весов, а не от числа шагов. Путь с большим числом
рёбер может оказаться дешевле. Поэтому уже найденное конечное
расстояние иногда уменьшается повторно: Дейкстра обновляет
dist, prev и ключ вершины в куче.

Набор рёбер не меняется: матрица по-прежнему проверяет целые
строки, а список перебирает только существующих соседей.

*/