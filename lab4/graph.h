#ifndef GRAPH_H
#define GRAPH_H
#include <stdio.h>
#include <stdlib.h>

typedef struct adj_node {
    int node;              // вершина     (его соседи)
    int weight;            // длинна ребра
    struct adj_node *next; // список с какими узлами связяно
} adj_node;

typedef struct graph {
    int vertices;        // количество вершин
    int directed;        // 1 = ориентированный, 0 = неориентированный
    adj_node **adj_list; // массив списков смежности
} graph;
graph *create_graph(int vertices, int directed);
void add_edge_graph(graph *g, int node_to, int node_from, int weight);
void free_graph(graph *g);
void print_graph(graph *g);

typedef struct matrix_graph {
    int vertices;
    int directed;
    int *weights;
} matrix_graph;

matrix_graph *create_matrix_graph(int vertices, int directed);
void add_edge_matrix(matrix_graph *g, int from, int to, int weight);
void free_matrix_graph(matrix_graph *g);
void print_matrix_graph(const matrix_graph *g);


#endif
