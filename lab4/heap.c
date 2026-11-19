
#include "heap.h"
static void sift_up(minheap *heap, int index) ;
static void sift_down(minheap *heap, int index) ;
// создание кучи О(V) где V число вершин
minheap *create_minheap(int maxsize){
    if (maxsize<=0) return NULL;

    minheap *heap =  malloc(sizeof(minheap));
    if(heap == NULL) return NULL;
    heap->maxsize = maxsize;
    heap->nnodes = 0;
    heap->nodes = malloc(sizeof(*heap->nodes) * (maxsize+1));
    heap->pos = malloc(maxsize * sizeof(*heap->pos));
    
    if (heap->nodes == NULL || heap->pos == NULL ){
        free_minheap(heap);
        return NULL;
    }
    for (int v =0; v<maxsize; v++) heap->pos[v] = -1;

    return heap;
}
void free_minheap(minheap* heap){
    free(heap->pos);
    free(heap->nodes);
    free(heap);
}
// меняет 2 угла местами и исправляет 2 записи в пос 
void swap_nodes(minheap *heap, int a, int b) {
    heapnode temp = heap->nodes[a];
    heap->nodes[a] = heap->nodes[b];
    heap->nodes[b] = temp;

    heap->pos[heap->nodes[a].vertex] = a;
    heap->pos[heap->nodes[b].vertex] = b;
}
// поднимает узел пока его ключ меньше родителя O(log n)
static void sift_up(minheap *heap, int index) {
    while (index > 1) {
        int parent = index / 2;
        if (heap->nodes[parent].key <= heap->nodes[index].key)
            break;

        swap_nodes(heap, index, parent);
        index = parent;
    }
}

void swap_int(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}
// добавляет узел в конец и просеивает в верх O(log n) 
bool minheap_insert(minheap *heap, int key, int vertex){
    if (heap == NULL || vertex < 0 || vertex >= heap->maxsize) return false;
    if (heap->nnodes == heap->maxsize || heap->pos[vertex] !=-1) return false;
    int index = ++heap->nnodes;
    heap->nodes[index].key = key;
    heap->nodes[index].vertex = vertex;
    heap->pos[vertex] = index;
    sift_up(heap, index);
    return true;
}


minheap *minheap_min(minheap *heap){
    if (heap == NULL)  return NULL;
    if (heap->nnodes == 0) return NULL;
    //int min = &heap->nodes[1];
    return heap;
}


// вовзращает вершину из корня переносит последний узел и восстанавливает кучу O(logn)
int minheap_extractmin(minheap *heap) {
    if (heap == NULL || heap->nnodes == 0) return -1;
    int vertex = heap->nodes[1].vertex;
    heapnode last = heap->nodes[heap->nnodes];
    heap->nnodes--;
    heap->pos[vertex] = -1;
    if (heap->nnodes > 0) {
        heap->nodes[1] = last;
        heap->pos[last.vertex] = 1;
        sift_down(heap, 1);
    }
    return vertex;
}


// находит вершину через pos[] уменьшает ключ и просеивает вверх O(log n)
bool minheap_decrease_key(minheap *heap, int vertex, int newkey){
    if (heap == NULL || vertex < 0 || vertex >=heap->maxsize) return false;
    int index = heap->pos[vertex];
    if (index == -1 || newkey > heap->nodes[index].key) return false;
    heap->nodes[index].key = newkey;
    sift_up(heap, index);
    return true;    
}

// опускает ключ меняя его местами с ребенком с меньшим ключом O(log n)
static void sift_down(minheap *heap, int index) {
    while (index <= heap->nnodes / 2) {
        int left = index * 2;
        int right = left + 1;
        int smallest = left;

        if (right <= heap->nnodes &&
            heap->nodes[right].key < heap->nodes[left].key)
            smallest = right;

        if (heap->nodes[index].key <= heap->nodes[smallest].key)
            break;

        swap_nodes(heap, index, smallest);
        index = smallest;
    }
}


