#include "algorithms.h"

// Aлгоритм дейкстры
dijkstra_result *dijkstra_algorithm(graph *g, int src)
{
    src--; // переводим в 0-based
    if (g == NULL || src < 0 || src >= g->vertices)
        return NULL;
    dijkstra_result *result = malloc(sizeof(dijkstra_result));
    if (result == NULL)
        return NULL;

    int vertices_count = g->vertices;
    result->count = vertices_count;
    result->dist = malloc(vertices_count * sizeof(int));
    result->prev = malloc(vertices_count * sizeof(int));
    if (result->dist == NULL || result->prev == NULL) {
        free(result->dist);
        free(result->prev);
        free(result);
        return NULL;
    }

    int *visited = calloc(vertices_count, sizeof(int));
    if (visited == NULL) {
        free(result->dist);
        free(result->prev);
        free(result);
        return NULL;
    }

    for (int i = 0; i < vertices_count; i++) {
        result->dist[i] = INF;
        result->prev[i] = -1;
    }
    result->dist[src] = 0;
    
    // вершина = u, её сосед = v
    for (int i = 0; i < vertices_count; i++) {
        int u = min_distance(result->dist, visited, vertices_count);
        if (u == -1)
            // Не осталось необработанных вершин с конечным расстоянием.
            break;
        visited[u] = 1;

        adj_node *cur_node = g->adj_list[u];
        while (cur_node != NULL) {
            int v = cur_node->node;
            int w = cur_node->weight;
            /*!visited[v] — сосед ещё не закрыт
            dist[u] != INT_MAX — вершина u вообще достижима
            dist[u] + w < dist[v] — новый путь через u короче того что знали*/
            if (!visited[v] && result->dist[u] != INF //
                && result->dist[u] + w < result->dist[v]) {
                result->dist[v] = result->dist[u] + w;
                result->prev[v] = u;
            }
            cur_node = cur_node->next;
        }
    }
    free(visited);
    return result;
}

// Возвращает индекс вершины с минимальным dist[] среди unvisited
// Возвращает -1, если не осталось необработанных вершин с конечным расстоянием.
int min_distance(int *dist, int *visited, int vertices)
{
    int min_val = INF;
    int min_idx = -1;
    for (int i = 0; i < vertices; i++) {
        if (dist[i] < min_val && visited[i] == 0) {
            min_val = dist[i];
            min_idx = i;
        }
    }
    return min_idx;
}
// Вывод алгоримта дейкстры
void dijkstra_algoritm_print(dijkstra_result *result, int src){
    if (result == NULL)
        return;
    src--; // в 0-based для prev[]
    for (int i = 0; i < result->count; i++) {
        if (result->dist[i] == INF) {
            printf("Вершина %d недостижима\n", i + 1);
            continue;
        } else {
            printf("Кратчайший путь: из %d в %d, длина: %d\nПуть : ",
                   src + 1, i + 1, result->dist[i]);
            int cur = i;
            int len = 0;
            int road[result->count];
            while (cur != -1) {
                road[len++] = cur;
                cur = result->prev[cur];
            }
            for (int j = len - 1; j >= 0; j--) {
                printf("%d", road[j] + 1);
                if (j > 0)
                    printf("->");
            }
            putchar('\n');
        }
    }
}
void dijkstra_print_single_path(dijkstra_result *result, int src, int end){
    if (result == NULL)
        return;

    end--;
    src--;

    if (result->dist[end] == INF) {
        printf("Shortest path: No path\n");
        return;
    }

    int cur = end;
    int len = 0;
    int road[result->count];
    while (cur != -1) {
        road[len++] = cur;
        cur = result->prev[cur];
    }

    printf("Shortest path from %d to %d with weight %d:\n", src + 1, end + 1,
           result->dist[end]);
    for (int j = len - 1; j >= 0; j--) {
        printf("%d", road[j] + 1);
        if (j > 0)
            printf(" -> ");
    }
    putchar('\n');
}

// отчистка вспомогательной структуры для алгоритма дейкстры
void dijkstra_algoritm_free(dijkstra_result *result)
{
    free(result->dist);
    free(result->prev);
    free(result);
}

// алгритм декйстра на бинарной куче o(logV) 
dijkstra_result *dijkstra_algorithm_heap(graph *g, int src){
    src--; // переводим в 0-based
    if (g == NULL || src < 0 || src >= g->vertices)
        return NULL;
    dijkstra_result *result = malloc(sizeof(dijkstra_result));
    if (result == NULL)
        return NULL;

    int vertices_count = g->vertices;
    result->count = vertices_count;
    result->dist = malloc(vertices_count * sizeof(int));
    result->prev = malloc(vertices_count * sizeof(int));
    if (result->dist == NULL || result->prev == NULL) {
        free(result->dist);
        free(result->prev);
        free(result);
        return NULL;
    }


    for (int i = 0; i < vertices_count; i++) {
        result->dist[i] = INF;
        result->prev[i] = -1;
    }
    result->dist[src] = 0;

    minheap *heap = create_minheap(vertices_count);
    if (heap == NULL) {
        dijkstra_algoritm_free(result);
        return NULL;
    }
    for (int v = 0; v < vertices_count; v++) minheap_insert(heap, result->dist[v], v);

    while (heap->nnodes > 0) {
        int u = minheap_extractmin(heap);
        if (result->dist[u] == INF)
            break;

        for (adj_node *edge = g->adj_list[u]; edge != NULL; edge = edge->next) {
            int v = edge->node;
            int w = edge->weight;

            if (heap->pos[v] == -1 || w >= INF - result->dist[u])
                continue;

            int newdist = result->dist[u] + w;
            if (newdist < result->dist[v]) {
                result->dist[v] = newdist;
                result->prev[v] = u;
                minheap_decrease_key(heap, v, newdist);
            }
        }
    }

    free_minheap(heap);
    return result;
}

dijkstra_result *dijkstra_algorithm_matrix(const matrix_graph *g, int src){
    src--; // переводим в 0-based
    if (g == NULL || src < 0 || src >= g->vertices)
        return NULL;
    dijkstra_result *result = malloc(sizeof(dijkstra_result));
    if (result == NULL)
        return NULL;

    int vertices_count = g->vertices;
    result->count = vertices_count;
    result->dist = malloc(vertices_count * sizeof(int));
    result->prev = malloc(vertices_count * sizeof(int));
    if (result->dist == NULL || result->prev == NULL) {
        free(result->dist);
        free(result->prev);
        free(result);
        return NULL;
    }


    for (int i = 0; i < vertices_count; i++) {
        result->dist[i] = INF;
        result->prev[i] = -1;
    }
    result->dist[src] = 0;

    minheap *heap = create_minheap(vertices_count);
    if (heap == NULL) {
        dijkstra_algoritm_free(result);
        return NULL;
    }
    for (int v = 0; v < vertices_count; v++) minheap_insert(heap, result->dist[v], v);

    while (heap->nnodes > 0) {
        int u = minheap_extractmin(heap);
        if (result->dist[u] == INF)
            break;

        const int *row = g->weights + (size_t)u * vertices_count;

        for (int v = 0; v < vertices_count; v++) {
            int w = row[v];

            if (w == 0 || heap->pos[v] == -1 ||
                w >= INF - result->dist[u])
                continue;

            int newdist = result->dist[u] + w;
            if (newdist < result->dist[v]) {
                result->dist[v] = newdist;
                result->prev[v] = u;
                minheap_decrease_key(heap, v, newdist);
            }
        }
    }

    free_minheap(heap);
    return result;
}