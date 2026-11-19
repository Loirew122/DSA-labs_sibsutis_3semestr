#include "graph.h"

graph *create_graph(int vertices, int directed)
{
    graph *g = malloc(sizeof(graph));
    if (g == NULL)
        return NULL;
    g->vertices = vertices;
    g->directed = directed;
    g->adj_list = calloc(
        vertices, sizeof(adj_node *)); // выделения пямяти для списка что ->
    if (g->adj_list == NULL) { // -> каждая вершина пока ни с чем не связана
        free(g);
        return NULL;
    }
    return g;
}
// добавление ребра
/* вершины графа начинаются с единицы*/
void add_edge_graph(graph *g, int node_to, int node_from, int weight)
{
    node_to--;
    node_from--;
    if (g == NULL || weight <= 0)
        return;
    if (node_to >= g->vertices || node_from >= g->vertices || node_to < 0 ||
        node_from < 0)
        return;

    adj_node *new_node_to = malloc(sizeof(adj_node));
    if (new_node_to == NULL)
        return;
    new_node_to->node = node_from;
    new_node_to->weight = weight;
    new_node_to->next = g->adj_list[node_to];
    g->adj_list[node_to] = new_node_to;
    if (g->directed == 0) {
        adj_node *new_node_from = malloc(sizeof(adj_node));
        if (new_node_from == NULL) {
            g->adj_list[node_to] = new_node_to->next;
            free(new_node_to);
            return;
        }
        new_node_from->node = node_to;
        new_node_from->weight = weight;
        new_node_from->next = g->adj_list[node_from];
        g->adj_list[node_from] = new_node_from;
    }
}

void free_graph(graph *g)
{
    if (g == NULL)
        return;
    for (int i = 0; i < g->vertices; i++) {
        adj_node *cur_node = g->adj_list[i];
        adj_node *prev_node = NULL;
        while (cur_node != NULL) {
            prev_node = cur_node;
            cur_node = prev_node->next;
            free(prev_node);
        }
    }
    free(g->adj_list);
    free(g);
}

void print_graph(graph *g)
{
    if (g == NULL)
        return;
    for (int i = 0; i < g->vertices; i++) {
        printf("Вершина %d : ", i + 1);
        adj_node *cur_node = g->adj_list[i];
        while (cur_node != NULL) {
            printf("(to = %d, w = %d) -> ", cur_node->node + 1,
                   cur_node->weight);
            cur_node = cur_node->next;
        }
        printf("NULL\n");
    }
}

// создаёт пустой граф на матричной основе O(V^2) 
matrix_graph *create_matrix_graph(int vertices, int directed) {
    if (vertices <= 0)
        return NULL;

    matrix_graph *g = malloc(sizeof *g);
    if (g == NULL)
        return NULL;

    g->vertices = vertices;
    g->directed = directed;
    g->weights = calloc((size_t)vertices * vertices, sizeof *g->weights);
    if (g->weights == NULL) {
        free(g);
        return NULL;
    }

    return g;
}
//  освобождает матричный граф 
void free_matrix_graph(matrix_graph *g) {
    if (g == NULL)
        return;

    free(g->weights);
    free(g);
}

void add_edge_matrix(matrix_graph *g, int from, int to, int weight) {
    if (g == NULL || weight <= 0 || from < 1 || from > g->vertices ||
     to < 1 || to > g->vertices) return;
    int u = from - 1;
    int v = to - 1;
    size_t n = g->vertices;
    g->weights[(size_t)u * n + v] = weight;
    if (!g->directed)
        g->weights[(size_t)v * n + u] = weight;
}

void print_matrix_graph(const matrix_graph *g) {
    if (g == NULL) return;

    size_t n = g->vertices;

    for (size_t u = 0; u < n; u++) {
        for (size_t v = 0; v < n; v++) {
            if (v > 0)
                putchar(' ');

            printf("%d", g->weights[u * n + v]);
        }
        putchar('\n');
    }
}
