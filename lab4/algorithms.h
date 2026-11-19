#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "graph.h"
#include "heap.h"
#include <limits.h>
#include <stdbool.h>
#include <string.h>
#define INF INT_MAX
// Aлгоритм дейктсры
// вспомогательная структура алгоритма дейкстры которая хранит :
typedef struct {
    int *dist; // dist[i]  = длина кратчайшего пути от src до i
    int *prev; // prev[i]  = предшественник вершины i в кратчайшем пути
    int count; // количество вершин (для удобства освобождения)

} dijkstra_result;
dijkstra_result *dijkstra_algorithm(graph *g, int src);
dijkstra_result *dijkstra_algorithm_heap(graph *g, int src);
int min_distance(int *dist, int *visited, int vertices);
void dijkstra_algoritm_print(dijkstra_result *result, int src);
void dijkstra_algoritm_free(dijkstra_result *result);
void dijkstra_print_single_path(dijkstra_result *result, int src, int end);
dijkstra_result *dijkstra_algorithm_matrix(const matrix_graph *g, int src);

#endif
