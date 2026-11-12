#pragma once
#include <stdlib.h>
#include <limits.h>
typedef struct fibheap{
    int key;
    char *value;
    struct fibheap *parent;
    struct fibheap *left;
    struct fibheap *right;
    struct fibheap *child;
    int degree; // количество дочерних узлов 
    int mark; // индикатор, были ли потери узлом его дочерних узлов
    struct fibheap *min; // указатель на корень с минимальным ключом
    size_t nnodes; // количество узлов в куче
} fibheap;

fibheap *fibheap_insert( fibheap *heap, int key, char *value);
fibheap *fibheap_min( fibheap *heap);
fibheap *fibheap_union( fibheap *heap1, fibheap *heap2);
fibheap *fibheap_extractmin( fibheap *heap);
fibheap *fibheap_decrease_key( fibheap *heap, fibheap *node, int newkey);
fibheap *fibheap_delete(fibheap *heap, int key);
void fibheap_free(fibheap **heap);
fibheap *fibheap_find_node(fibheap *root, int key);