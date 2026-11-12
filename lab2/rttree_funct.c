#include "rttree_funct.h"

rtree *rttree_create(){
    return rttree_node_new("", 0);
}

rtree *rttree_insert(rtree *root, char *key, uint32_t value){
    rtree *node = root;
    char*rest = key;
    if (root == NULL) return NULL;
    if (key == NULL) return NULL;
    while(1){
        if (*rest == '\0'){
            node->value = value;
            node->has_value = 1;
            return root;
        }
        // ищем ребенка у которого ключ начинается с того же символа 
        rtree *node_child = node->child;
        while(node_child != NULL && node_child->key[0]!= rest[0])
            node_child = node_child->next;
        // если такого нет добавляем новый лист 
        if (node_child == NULL){
            rtree *node_leaf = rttree_node_new(rest, strlen(rest));
            node_leaf->value = value;
            node_leaf->has_value = 1;
            node_leaf->next = node->child;
            node->child = node_leaf;
            return root;
        }
        // если нашли то сравниваем на сколько совпало по символам 
        size_t match_len = 0;
        while (node_child->key[match_len] !='\0' && node_child->key[match_len] == rest[match_len])
            match_len++;
        // разделяем узел если не совпал целиком
        if (node_child->key[match_len]!='\0'){
            // то что не совпало уходит в другой узел
            rtree *node_tail = rttree_node_new(node_child->key + match_len,
                strlen(node_child->key + match_len));
            node_tail->value = node_child->value;
            node_tail->has_value = node_child->has_value;
            node_tail->child = node_child->child;

            node_child->key[match_len] = '\0';
            node_child->has_value = 0;
            node_child->value = 0;
            node_child->child = node_tail;
        }
        node = node_child;
        rest+=match_len;

    }
}
/*сложность инсерта 
лучший - ключ уже есть копирований нет потолько поиск и сравнение О(к)
худший - когда в каждом узле на пути макмимум детей а и нудный ребенок стоит в конце О(а*к)
где к это длинна ключа (от 6 до 30)
где а это размер алвавита */
rtree * rttree_node_new(const char *key, int key_len){
    rtree *node_new = calloc(1, sizeof(rtree));
    if (node_new == NULL) return NULL;
    node_new->key = malloc(key_len + 1);
    if (node_new->key == NULL){
        free(node_new);
        return NULL;
    }
    memcpy(node_new->key, key, key_len);
    node_new->key[key_len] = '\0';
    return node_new;
}

rtree *rttree_lookup(rtree *root, char *key){
  if (root == NULL || key == NULL) return NULL;
  rtree *node = root;
  char *rest = key;
  while(*rest!='\0'){
    // ищем ребенка который начинается на символ ключа
    rtree *node_child = node->child;
    while(node_child !=NULL && node_child->key[0] != rest[0]) 
        node_child = node_child->next;
    // не нашли 
    if (node_child ==NULL) return NULL;
    // ключ ребенка должен совпасть с началом рест целиком 
    size_t child_len = strlen(node_child->key);
    if (strncmp(node_child->key, rest, child_len) != 0) return NULL;
    // спуск в ребенка и поедание фрагмента ключа
    node = node_child;
    rest+=child_len;
  }
  // ключ закончлся   
  if (node->has_value) return node;
  return NULL;
}
/*сложность лукапа 
 Сумма
Поиск ребёнка: не больше a на проход, проходов не больше k, итого не больше k * a.
strlen и strncmp: длины фрагментов вдоль пути складываются в длину пройденной части ключа, которая не превышает k. Каждый символ ключа сравнивается один раз. Итого k на обе функции вместе (то есть 2k, в записи сложности это тот же порядок).
Остальное: константа на проход, итого k.
лучший О(а)
средний О(к)
худший О(а*к)
где k — длина искомого ключа, n — количество ключей в дереве, a — размер алфавита
*/

static int delete_rec(rtree *node, char *rest){
    // ключ закончился 
    if (*rest == '\0'){
        if (!node->has_value) return 0;
        node->has_value = 0;
        node->value = 0;
        return 1;
    }
    // найти ребенка по первому символу рест 
    rtree *node_prev = NULL;
    rtree *node_child = node->child;
    while(node_child != NULL && node_child->key[0] != rest[0]){
        node_prev = node_child;
        node_child = node_child->next;
    }
    if (node_child == NULL) return 0;
    // фрагмент ребенка должен совпасть с началом рест 
    size_t child_len = strlen(node_child->key);
    if (strncmp(node_child->key, rest, child_len) !=0) return 0;
    // рекурсивно удалаем в поддереве ребенка 
    if (!delete_rec(node_child, rest+child_len)) return 0;
    // у ребенка нет значения и нет детей ->убираем его из списка 
    if (!node_child->has_value && node_child->child == NULL){
        if (node_prev ==NULL) node->child = node_child->next;
        else node_prev->next = node_child->next;
        free(node_child->key);
        free(node_child);
    }
    // нет значения один ребенок ->склеиваем с ним 
    else if (!node_child->has_value && node_child->child->next == NULL){
        rtree *node_grandchild = node_child->child;
        size_t len_a = strlen(node_child->key);
        size_t len_b = strlen(node_grandchild->key);
        node_child->key =realloc(node_child->key, len_a + len_b + 1);
        memcpy(node_child->key + len_a, node_grandchild->key, len_b+1);
        node_child->value = node_grandchild->value;
        node_child->has_value = node_grandchild->has_value;
        node_child->child = node_grandchild->child;
        free(node_grandchild->key);
        free(node_grandchild);
    }
    return 1;
}

rtree *rttree_delete(rtree *root, char *key){
    if (root == NULL || key == NULL) return root;
    delete_rec(root, key);
    return root;
}

void rttree_print(rtree *root, int level){
    if (root == NULL) return;
    // 1. отступ: на каждый уровень по 4 пробела
    for (int i = 0; i < level; i++)
        printf("    ");
    // 2. сам узел
    if (root->has_value)
        printf("\"%s\" = %u\n", root->key, root->value);
    else
        printf("\"%s\"\n", root->key);
    // 3. дети: для каждого брата в списке вызываем печать на уровень глубже
    for (rtree *c = root->child; c != NULL; c = c->next)
        rttree_print(c, level + 1);
}
void rttree_free(rtree *root){
    if (root == NULL) return;
    rtree *node_child = root->child;
    while(node_child!=NULL){
        rtree *node_next = node_child->next;
        rttree_free(node_child);
        node_child = node_next;
    }
    free(root->key);
    free(root);
}