#include "fibheap.h"
static void fibheap_add_node_to_root_list(fibheap *node, fibheap  *root);
static void fibheap_link_list(fibheap *heap1, fibheap *heap2);
static fibheap *fibheap_remove_node_from_root_list(fibheap *node, fibheap *root);
static void fibheap_consolidate(fibheap *heap);
static void fibheap_link(fibheap *heap,fibheap *child,fibheap *parent);
static size_t fibheap_degree_table_size(size_t node_count);
static void fibheap_cascading_cut(fibheap *heap, fibheap *node);
static void fibheap_cut(fibheap *heap, fibheap *node, fibheap *parent);

// добавление узла в кучу О(1)
fibheap *fibheap_insert(fibheap *heap, int key, char *value){
    fibheap *node = malloc(sizeof(fibheap));  
    if (node == NULL) return heap;
    node->key = key;
    node->value = value;
    node->degree = 0;
    node->mark = 0;
    node->parent = NULL;
    node->child = NULL;
    node->left = node;
    node->right = node;
    node->min = NULL;
    node->nnodes = 0;
    if (heap == NULL){
        heap = calloc (1, sizeof(*heap));
        if (heap == NULL){
            free(node);
            return NULL;
        }
    }
    fibheap_add_node_to_root_list(node, heap->min);
    if (heap->min == NULL || node->key < heap->min->key){
        heap->min = node;
    }
    heap->nnodes++;
    return heap;

}
// добавление узла в список корней O(1)
static void fibheap_add_node_to_root_list(fibheap *node, fibheap  *root){
    if( root == NULL) return ;
    // 1 случай когда рут содержит 1 корень
    if (root->left == root){
        root->left = node;
        root->right = node;
        node->right = root;
        node->left = root;
    }
    // 2 случай когда список рута содержит более одного корня 
    else{
        fibheap *lnode = root->left;
        root->left = node;
        node->right = root;
        node->left = lnode;
        lnode->right = node; 
    }
}
// удаление узла из циклического двусвязного списка O(1)
static fibheap *fibheap_remove_node_from_root_list(fibheap *node, fibheap *root){
    if (node == NULL || root == NULL) return root;
    if (node->right == node){
        node->left = node;
        node->right = node;
        return NULL;
    }
    node->left->right = node->right;
    node->right->left = node->left;
    if (root == node){
        root = node->right;
    }
    node->left = node;
    node->right = node;
    return root;
}
// поиск минимального узла O(1) 
fibheap *fibheap_min(fibheap *heap){
    if (heap == NULL) {
        return NULL;
    }
    return heap->min;
}
// слияние куч O(1)
fibheap *fibheap_union(fibheap *heap1, fibheap *heap2){
    if(heap1 == NULL || heap2 == NULL) return NULL;
    fibheap *heap = calloc(1, sizeof(*heap));
    if (heap == NULL) return NULL;

    heap->min = heap1->min;
    fibheap_link_list(heap1->min, heap2->min);
    if (heap1->min == NULL || (heap2->min !=NULL && heap2->min->key < heap->min->key)){
        heap->min = heap2->min;
    }
    heap->nnodes = heap1->nnodes + heap2->nnodes;
    free(heap1);
    free(heap2);
    return heap;
}
// слияние пары списков корней O(1)
static void fibheap_link_list(fibheap *heap1, fibheap *heap2){
    if (heap1 == NULL || heap2 == NULL) return;
    fibheap *right1 = heap1->right;
    fibheap *left1 = heap2->left;
    heap1->right = heap2;
    heap2->left = heap1;
    right1->left = left1;
    left1->right = right1;
     
}
// удаление минимального узла O(logn)
fibheap *fibheap_extractmin( fibheap *heap){
    if (heap == NULL || heap->min == NULL) return NULL;
    fibheap *minimum_node = heap->min;
    fibheap *child_node = minimum_node->child;
    int child_count = minimum_node->degree;
    if (child_node != NULL){
        for (int i = 0; i<child_count; i++){
            fibheap *next_child = child_node->right;
            minimum_node->child = fibheap_remove_node_from_root_list(child_node, minimum_node->child);
            fibheap_add_node_to_root_list(child_node, heap->min);
            child_node->parent = NULL;
            child_node = next_child;
        }
    }
    minimum_node->child = NULL;
    minimum_node->degree = 0;
    heap->min = fibheap_remove_node_from_root_list(minimum_node, heap->min);
    if (heap->min != NULL){
        fibheap_consolidate(heap);
    }
    heap->nnodes--;
    return minimum_node;
}

/*
fibheap_remove_node_from_root_list : 
Если список или узел отсутствует — ничего не меняем.
Если узел единственный, после удаления список становится пустым.
Иначе левый и правый соседи соединяются между собой.
Если root указывал на удаляемый узел, переносим его на правого соседа.
Удалённый узел замыкается сам на себя.
Возвращается новый указатель на список.
*/

/*
fibheap_consolidate:
Создаёт таблицу, где индекс соответствует степени дерева.
degree_table[d] хранит единственный найденный корень степени d.
Сначала подсчитывается исходное количество корней, потому что
во время уплотнения корневой список изменяется.

Для каждого исходного корня проверяется, существует ли в таблице
другое дерево такой же степени. Если существует, корень с большим
ключом становится ребёнком корня с меньшим ключом. Степень нового
дерева увеличивается, после чего проверяется следующая ячейка.

 После обработки всех исходных корней в таблице остаётся не более
 одного дерева каждой степени. Старый список корней перестраивается
из этих деревьев, а heap->min устанавливается на корень с минимальным ключом.

*/

// уплотнения списка корней O(log n)
static void fibheap_consolidate(fibheap *heap){
    if(heap == NULL || heap->min == NULL) return ;
    size_t table_size = fibheap_degree_table_size(heap->nnodes);
    fibheap *degree_table[table_size];
    for (size_t i = 0;  i<table_size; i++){
        degree_table[i] = NULL;
    }
    size_t root_count = 1;
    fibheap *root_node = heap->min->right;
    while (root_node!=heap->min){
        root_count++;
        root_node = root_node->right;
    }
    root_node = heap->min;
    for (size_t i = 0; i<root_count; i++){
        fibheap *next_root = root_node->right;
        fibheap *tree_root = root_node;
        size_t degree = tree_root->degree;
        while(degree_table[degree] !=NULL){
            fibheap *same_degree_root = degree_table[degree];
            if (tree_root->key > same_degree_root->key){
                fibheap *temporary = tree_root;
                tree_root = same_degree_root;
                same_degree_root = temporary;
            }
            fibheap_link(heap, same_degree_root, tree_root);
            degree_table[degree] = NULL;
            degree++;
        }            
        degree_table[degree] = tree_root;
        root_node = next_root;
    }
        heap->min = NULL;
        for (size_t i = 0; i<table_size; i++){
            fibheap *tree_root = degree_table[i];
            if (tree_root == NULL) continue;
            tree_root->left = tree_root;
            tree_root->right = tree_root;
            if (heap->min == NULL){
                heap->min = tree_root;
            } else {
                fibheap_add_node_to_root_list(tree_root, heap->min);
                            if (tree_root->key < heap->min->key) {
                heap->min = tree_root;
            }

            }
        }
 }

// Делает child дочерним узлом parent.
static void fibheap_link(fibheap *heap,fibheap *child,fibheap *parent){
    heap->min = fibheap_remove_node_from_root_list(child,heap->min);
    child->parent = parent;
    child->mark = 0;

    if (parent->child == NULL) {
        parent->child = child;
    } else {
        fibheap_add_node_to_root_list(
            child,
            parent->child);
    }

    parent->degree++;
}

static size_t fibheap_degree_table_size(size_t node_count){
    size_t table_size = 2;

    while (node_count > 1) {
        node_count /= 2;
        table_size += 2;
    }

    return table_size;
}
// понижение ключа 
fibheap *fibheap_decrease_key( fibheap *heap, fibheap *node, int newkey){
    if (heap == NULL || node == NULL) return heap;
    if (newkey > node->key) return heap;
    node->key = newkey;
    fibheap *parent = node->parent;
    if (parent!=NULL && node->key < parent->key){
        fibheap_cut(heap, node, parent);
        fibheap_cascading_cut(heap, parent);
    }
    if (heap->min == NULL ||  node->key < heap->min->key){
        heap->min = node;
    } 
    return heap;
}

/*
корень не вырезается;
после первой потери ребёнка узел помечается;
после второй потери узел вырезается;
проверка продолжается для его родителя.
*/
// выполняет касканое вырезание предков узла 
static void fibheap_cascading_cut(fibheap *heap, fibheap *node){
    fibheap *parent = node->parent;
    if (parent == NULL) return;
    if (node->mark == 0){
        node->mark = 1;
        return ;
    }
    fibheap_cut(heap, node, parent);
    fibheap_cascading_cut(heap, parent);

}

/*
Удаляет node из циклического списка детей parent.
Обновляет parent->child.
Уменьшает parent->degree.
Добавляет node в список корней.
Убирает связь с родителем.
Сбрасывает отметку узла. 
*/
// переносит узел из списка детей в список корней 
static void fibheap_cut(fibheap *heap, fibheap *node, fibheap *parent){
    parent->child = fibheap_remove_node_from_root_list(node, parent->child);
    parent->degree--;
    if (heap->min == NULL) heap->min = node;
    else {
        fibheap_add_node_to_root_list(node, heap->min);
    }
    node->parent = NULL;
    node->mark = 0;
}   
// удаление узла O(n) так как поиск занимает О(n)
fibheap *fibheap_delete(fibheap *heap, int key){
    if (heap == NULL || heap->min == NULL) {
        return heap;
    }

    fibheap *deleted_node =
        fibheap_find_node(heap->min, key);

    if (deleted_node == NULL) {
        return heap;
    }

    heap = fibheap_decrease_key(
        heap,
        deleted_node,
        INT_MIN);

    // Узел должен стать корнем перед extractmin.
    if (deleted_node->parent != NULL) {
        fibheap *parent = deleted_node->parent;

        fibheap_cut(heap, deleted_node, parent);
        fibheap_cascading_cut( heap, parent);
    }
    // Гарантирует удаление нужного узла при равных INT_MIN.
    heap->min = deleted_node;
    fibheap *extracted_node = fibheap_extractmin(heap);
    free(extracted_node);
    return heap;
}

// Ищет первый узел с заданным ключом
fibheap *fibheap_find_node(fibheap *root, int key){
    if (root == NULL) {
        return NULL;
    }
    fibheap *current = root;
    do {
        if (current->key == key) {
            return current;
        }

        fibheap *found = fibheap_find_node(current->child, key);

        if (found != NULL) {
            return found;
        }
        current = current->right;
    } while (current != root);
    return NULL;
}

void fibheap_free(fibheap **heap){
    if (heap == NULL || *heap == NULL) {
        return;
    }

    fibheap *node;

    while ((node = fibheap_extractmin(*heap)) != NULL) {
        free(node);
    }

    free(*heap);
    *heap = NULL;
}
