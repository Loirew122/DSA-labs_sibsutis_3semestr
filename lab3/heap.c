
#include "heap.h"
minheap *create_minheap(int maxsize){
    minheap *heap =  malloc(sizeof(minheap));
    if(heap == NULL) return NULL;
   heap->maxsize = maxsize;
   heap->nnodes = 0;
   heap->nodes = malloc(sizeof(*heap->nodes) * (maxsize+1));
   if ( heap->nodes == NULL ){
    free(heap);
    return NULL;
   }
   return heap;
}
void free_minheap(minheap* heap){
    free(heap->nodes);
    free(heap);
}
void swap(heapnode *node1, heapnode *node2){
    heapnode temp;
    temp = *node1;
    *node1 = *node2;
    *node2 = temp;
}
void swap_int(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}
// O(log n) 
minheap *minheap_insert(minheap *heap, int key, char *value){
    if (heap == NULL) return NULL;
    if (heap->nnodes >= heap->maxsize) return heap;
    heap->nnodes++;
    heap->nodes[heap->nnodes].key = key;
    heap->nodes[heap->nnodes].value = value;
    // heapifyUp (движение вверх от нижнего узла по родителям)
    for (int i = heap->nnodes;
        i>1 && heap->nodes[i].key < heap->nodes[i/2].key;
        i = i/2){
            swap(&heap->nodes[i], &heap->nodes[i/2]); // смена родителя и ребенка при соблюдениии коректного условия кучи 
    }
    return heap;
}
void heapify_down(int *arr, int n, int i){
    while (i<n){
        int left = 2*i + 1;
        int right = 2*i + 2;
        int smallest = i; // индекс наименьшего среди родителя и потомков
        if (left < n && arr[left] < arr[smallest]){
            smallest = left;
        }
        if (right < n && arr[right] < arr[smallest]){
            smallest = right;
        }
        if (smallest != i){
            swap_int(&arr[smallest], &arr[i]);
            i = smallest;
        } else break;
    }
}
void *build_minheap(int *arr, int n){
    /*minheap *heap  = create_minheap(n);
    for (int i = 0; i<n; i++){
        heap = minheap_insert(heap, arr[i], i);
    }
    return heap; */ // O(nlogn)
    for (int i = floor(n/2)-1; i>-1; i--){
        heapify_down(arr, n, i);
    } // O(n)
    return arr;
} 

minheap *minheap_min(minheap *heap){
    if (heap == NULL)  return NULL;
    if (heap->nnodes == 0) return NULL;
    //int min = &heap->nodes[1];
    return heap;
}
// восстановление кучи с индекса O(logn)
minheap *heapify_minheap(minheap *heap, int index){
    while(1){
        int left = index * 2;
        int right = index *2 + 1;
        int smallest = index;
        if (left <= heap->nnodes
            && heap->nodes[left].key < heap->nodes[smallest].key){
                smallest = left;
        }
    if (heap->nnodes == 0) return heap;
    //heapnode max = heap->nodes[1];
        if(right <= heap->nnodes
            && heap->nodes[right].key < heap->nodes[smallest].key){
                smallest = right;
        }
        if (smallest == index) break;
        swap(&heap->nodes[index], &heap->nodes[smallest]);
        index = smallest;
    }
    return heap;
}
minheap * minheap_extractmin(minheap *heap){
    if (heap == NULL) return NULL;
    if (heap->nnodes == 0) return heap;
    //heapnode max = heap->nodes[1];
    heap->nodes[1] = heap->nodes[heap->nnodes--];
    heapify_minheap(heap, 1);    
    return heap;
}

minheap* minheap_union(minheap *heap1, minheap *heap2){
    
    minheap *new_heap = create_minheap(heap1->maxsize + heap2->maxsize);
    
    for(int i = 0; i<heap1->nnodes; i++){
        new_heap->nnodes++;
        new_heap->nodes[new_heap->nnodes] = heap1->nodes[i+1];
    }
    for (int i = 0; i<heap2->nnodes; i++){
        new_heap->nnodes++;
        new_heap->nodes[new_heap->nnodes] = heap2->nodes[i+1];
    }
    for (int i = new_heap->nnodes / 2; i >= 1; i--){
        heapify_minheap(new_heap, i);
    }
    //free_minheap(heap1);
    //free_minheap(heap2);
    return new_heap;
} 
// 
minheap *minheap_decrease_key(minheap *heap, int key, int newkey){
    if (heap == NULL) return NULL;
    if (key < newkey) { printf("1\n");return heap;}
    int index = 0;
    for(int i = 1; i<=heap->nnodes; i++){
        if (key == heap->nodes[i].key){
            index = i;
            break;
        }
    }
    if (index == 0) return heap;
    heap->nodes[index].key = newkey;
    //heapifyUP
    for (int i = index;
        i>1 && heap->nodes[i].key < heap->nodes[i/2].key;
        i = i/2){
            swap(&heap->nodes[i], &heap->nodes[i/2]); // смена родителя и ребенка при соблюдениии коректного условия кучи 
    }
    return heap;
}

// Уменьшает ключ по известному индексу без линейного поиска O(log n).
minheap *minheap_decrease_at(minheap *heap, int index, int newkey){
    if (heap == NULL) return NULL;
    if (index < 1 || index > heap->nnodes) return heap;
    if (newkey > heap->nodes[index].key) return heap;

    heap->nodes[index].key = newkey;
    while (index > 1
           && heap->nodes[index].key < heap->nodes[index / 2].key){
        swap(&heap->nodes[index], &heap->nodes[index / 2]);
        index /= 2;
    }
    return heap;
}

minheap *minheap_delete(minheap *heap, int key){
    if (heap == NULL) return NULL;
    int index = 0;
    for (int i = 1; i<=heap->nnodes; i++){
        if (heap->nodes[i].key == key){
            index = i;
            break;
        }
    }
    if (index == 0) return heap;
    heap->nodes[index] = heap->nodes[heap->nnodes--];
    //heapifyUP
    for (int i = index;
        i>1 && heap->nodes[i].key < heap->nodes[i/2].key;
        i = i/2){
            swap(&heap->nodes[i], &heap->nodes[i/2]); // смена родителя и ребенка при соблюдениии коректного условия кучи 
    }
    heapify_minheap(heap, index);
    return heap;
}





