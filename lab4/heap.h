
#ifndef HEAP_H
#define HEAP_H
#include<stdlib.h>
#include<time.h>
#include<stdio.h>
#include<sys/time.h>
#include<math.h>
#include<stdbool.h>
typedef struct heapnode{
    int key;
    int vertex;
}heapnode;

typedef struct minheap{
    int maxsize; 
    int nnodes; // число узлов 
    heapnode *nodes; // массив узлов
    int *pos; // массив позиций
}minheap;

minheap *create_minheap(int maxsize);
void free_minheap(minheap* heap);
void swap(heapnode *node1, heapnode *node2);
bool minheap_insert(minheap *heap, int key, int vertex);
void heapify_down(int *arr, int n, int i);
void *build_minheap(int *arr, int n);
minheap *minheap_min(struct minheap *heap);
minheap *heapify_minheap(minheap *heap, int index);
int minheap_extractmin(minheap *heap) ;

void swap_int(int *a, int *b);
bool minheap_decrease_key(minheap *heap, int vertex, int newkey);



#endif 
