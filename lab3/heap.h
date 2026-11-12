
#ifndef HEAP_H
#define HEAP_H
#include<stdlib.h>
#include<time.h>
#include<stdio.h>
#include<sys/time.h>
#include<math.h>
typedef struct heapnode{
    int key;
    char *value;
}heapnode;

typedef struct minheap{
    int maxsize; 
    int nnodes; // число узлов 
    heapnode *nodes; // массив узлов
}minheap;
minheap *create_minheap(int maxsize);
void free_minheap(minheap* heap);
void swap(heapnode *node1, heapnode *node2);
minheap *minheap_insert(struct minheap *heap,
int key, char *value);
void heapify_down(int *arr, int n, int i);
void *build_minheap(int *arr, int n);
minheap *minheap_min(struct minheap *heap);
minheap *heapify_minheap(minheap *heap, int index);
minheap *minheap_extractmin(struct minheap *heap);
minheap *minheap_union(struct minheap *heap1,
minheap *heap2);
void swap_int(int *a, int *b);
minheap *minheap_decrease_key(struct minheap *heap,
int key, int newkey);
minheap *minheap_decrease_at(minheap *heap, int index, int newkey);
minheap *minheap_delete(struct minheap *heap, int key);


#endif 
