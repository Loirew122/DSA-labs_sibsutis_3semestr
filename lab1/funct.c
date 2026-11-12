#include "funct.h"
rbtree *rbtree_add(rbtree *root, int key, char *value){
    rbtree *tree = root,  *parent = NULL;
    while (tree != NULL){
        if (key > tree->key){
            parent  = tree;
            tree = parent->right;
        } else if (key < tree->key){
            parent  = tree;
            tree = parent->left;
        } else return root;
    } // после цикла три это нулл а перент изветсен осталось только определить куда ставить узел

    rbtree *node = rbtree_create_node(key, value, parent);
    if (!root){
        root = node;
        root->color = 0;
        return root;
    }else{
        if (key > parent->key){
            parent->right = node;
        } else{
            parent->left = node;
        }
    }
    root = rbtree_fixup(root, node);
    return root;
}
rbtree *rbtree_create_node(int key, char *value, rbtree *parent){
    rbtree *node = malloc(sizeof(rbtree));
    if (!node) return NULL;
    node->value = malloc(strlen(value)+1);
    if(!node->value) {
        free(node);
        return NULL;
    }
    node->key = key;
    strcpy(node->value, value);
    node->left = NULL;
    node->right = NULL;
    node->color = 1;
    node->parent = parent;
    return node;
}
rbtree *rbtree_fixup(rbtree *root, rbtree *node){
    // пока у узла есть родитель и этот родитель красный (нарушение не устраненно)
    while (node->parent !=NULL && node->parent->color == 1){ 
        if (node->parent->parent!= NULL && node->parent == node->parent->parent->left){
            rbtree *uncle = node->parent->parent->right;
            if (uncle!=NULL &&  uncle->color == 1){
                node->parent->color = 0;
                uncle->color = 0;
                node->parent->parent->color = 1;
                node = node->parent->parent;
            } else{
                if (node == node->parent->right){
                    node = node->parent;
                    root = rbtree_left_rotate(root, node);
                }
                node->parent->color = 0;
                node->parent->parent->color = 1;
                root = rbtree_right_rotate(root, node->parent->parent);
            }
        } else if(node->parent->parent !=NULL){
            rbtree *uncle = node->parent->parent->left;
            // case 1 где дядя красный
            if (uncle != NULL && uncle->color == 1){
                node->parent->color = 0;
                uncle->color = 0;
                node->parent->parent->color = 1;
                node = node->parent->parent;
            } else {
                // case 2 зигзаг где узел слева от родителя
                if (node == node->parent->left){
                    node = node->parent;
                    root = rbtree_right_rotate(root, node);
                }
                // case 3 линия где узел справа от родителя 
                node->parent->color = 0;
                node->parent->parent->color = 1;
                root = rbtree_left_rotate(root, node->parent->parent);
            }
        }
    }
    root->color = 0;
    return root;
}
/*три случая фикс ап остальные симметричны
1. дядя красный решение : перекрасить отца и дяду в черный  а глав узел в красный и сдвинутся на глав узел
2 дядя черный или пустой(Нулл) и родитель слева от дедушки но ребенок - правый ребенок родителя то есть зигзаг
3. дядя черный или пустой и родитель слева от дедушки и ребенок тоже левый ребенок родителя то есть линия
зеркальные случаи все тоже самое но лево и право меняются местоами
дерево с n узлами имеет высоту 2log 2 (n+1)
*/

rbtree *rbtree_left_rotate(rbtree *root, rbtree *x){
    rbtree *y = x->right;
    x->right = y->left;
    if (y->left !=NULL){
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent != NULL){
        if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
    }else root = y;
    y ->left = x;
    x->parent = y;
    return root;
}
rbtree * rbtree_right_rotate(rbtree *root, rbtree *x){
    rbtree * y = x->left;
    x->left = y->right;
    if (y->right!=NULL){
        y->right->parent = x;
    }
    y->parent = x->parent;
    if(x->parent!=NULL){
        if (x== x->parent->left) x->parent->left = y;
        else x->parent->right = y;
    }else root = y;
    y->right = x;
    x->parent = y;
    return root;   
}

rbtree *rbtree_lookup(rbtree *root, int key){
    if (root == NULL) return NULL;
    rbtree *cur_node = root;
    while(cur_node != NULL){
        if (cur_node->key < key) cur_node  = cur_node->right;
        else if (cur_node->key > key ) cur_node = cur_node->left;
        else return cur_node;
    }
    return cur_node;
}
rbtree *rbtree_delete(rbtree *root, int key){
    if (root == NULL) return NULL;
    rbtree *cur_node = root;
    // для восстановления свойств нет nil, поэтому x и его родителя храним отдельно
    rbtree *x = NULL, *x_parent = NULL;
    int x_left = 0;
    int removed_color;
    while(cur_node != NULL){
        if (cur_node->key == key) break;
        else{
            if (cur_node->key < key) cur_node  = cur_node->right;
            else cur_node = cur_node->left;
        }
    }
    if (cur_node == NULL) return root; // ключа нет, дерево не меняется
    removed_color = cur_node->color;
    // когда нет детей 
    if (cur_node->left == NULL && cur_node->right == NULL){
        if (cur_node==root){
            free(cur_node->value);
            free(cur_node);
            return NULL;
        } 
        x = NULL;
        x_parent = cur_node->parent;
        x_left = (cur_node == cur_node->parent->left);
        if (x_left) cur_node->parent->left = NULL;
        else cur_node->parent->right = NULL;
    // когда существует один ребенок
    } else if (cur_node->left !=NULL && cur_node->right== NULL){ // если слева
        x = cur_node->left;
        x_parent = cur_node->parent;
        if (cur_node == root){ 
            root = cur_node->left;
            root->parent = NULL;
        }
        else{ 
            if (cur_node->parent->left == cur_node){
                x_left = 1;
                cur_node->parent->left = cur_node->left;
                cur_node->left->parent = cur_node->parent;
            }else{
                x_left = 0;
                cur_node->parent->right = cur_node->left;
                cur_node->left->parent = cur_node->parent;
            }
        }
    } else if (cur_node->left ==NULL && cur_node->right!= NULL){ // если справа
        x = cur_node->right;
        x_parent = cur_node->parent;
        if (cur_node == root){
            root = cur_node->right;
            root->parent = NULL;
        }
        else{
            if (cur_node->parent->left == cur_node){
                x_left = 1;
                cur_node->parent->left = cur_node->right;
                cur_node->right->parent = cur_node->parent;
            }else{
                x_left = 0;
                cur_node->parent->right = cur_node->right;
                cur_node->right->parent = cur_node->parent;
            }
        }
    } else { // два ребенка сущесвтуют
        rbtree *successor = cur_node->right;
        while(successor->left !=NULL) successor = successor->left;
        // реально из дерева выпадает successor, его цвет определяет, нужна ли починка
        removed_color = successor->color;
        x = successor->right;
        if (successor == cur_node->right){ x_parent = successor; x_left = 0; }
        else { x_parent = successor->parent; x_left = 1; }
        successor->left = cur_node->left;
        successor->left->parent = successor;
        if (successor == cur_node->right){ // succ.  сразу справа или нет
            if (cur_node != root){
                if (cur_node->parent->left == cur_node){
                    cur_node->parent->left = successor;
                } else cur_node->parent->right = successor;
                successor->parent = cur_node->parent;
            }else{
                root = successor;
                root->parent = NULL;
            }
        }else {
            if(successor->right == NULL)successor->parent->left = NULL ;
            else {
                successor->parent->left = successor->right;
                successor->right->parent = successor->parent; 
            }
            successor->right = cur_node->right;
            successor->right->parent = successor;
            if (cur_node == root){
                root = successor;
                root->parent = NULL;
            } else {
                if (cur_node->parent->left == cur_node) cur_node->parent->left = successor;
                else cur_node->parent->right = successor;
                successor->parent = cur_node->parent;
            }   
        }
        successor->color = cur_node->color; // successor наследует цвет удаляемого узла
    }
    // восстанавливаем свойства, только если выпал чёрный узел
    if (removed_color == 0)
        root = delete_fixup(root, x, x_parent, x_left);
    free(cur_node->value);
    free(cur_node);
    return root;
}

rbtree *delete_fixup(rbtree *root, rbtree *x, rbtree *x_parent, int x_left){
    while (x != root && (x == NULL || x->color == 0)){
        if (x_left){
            rbtree *w = x_parent->right;
            // брат красный
            if (w != NULL && w->color == 1){
                w->color = 0;
                x_parent->color = 1;
                root = rbtree_left_rotate(root, x_parent);
                w = x_parent->right;
            }
            //оба ребёнка брата чёрные
            if (w == NULL || ((w->left == NULL || w->left->color == 0) && (w->right == NULL || w->right->color == 0))){
                if (w != NULL) w->color = 1;
                x = x_parent;
                x_parent = x->parent;
                if (x_parent != NULL) x_left = (x == x_parent->left);
            } else {
                // левый ребёнок брата красный, правый чёрный
                if (w->right == NULL || w->right->color == 0){
                    w->left->color = 0;
                    w->color = 1;
                    root = rbtree_right_rotate(root, w);
                    w = x_parent->right;
                }
                // дальний ребёнок красный
                w->color = x_parent->color;
                x_parent->color = 0;
                w->right->color = 0;
                root = rbtree_left_rotate(root, x_parent);
                x = root;
                x_parent = NULL;
            }
        }
        // зеркальный случай: право и лево меняются местами
        else {
            rbtree *w = x_parent->left;
            // брат красный
            if (w != NULL && w->color == 1){
                w->color = 0;
                x_parent->color = 1;
                root = rbtree_right_rotate(root, x_parent);
                w = x_parent->left;
            }
            //оба ребёнка брата чёрные
            if (w == NULL || ((w->left == NULL || w->left->color == 0) && (w->right == NULL || w->right->color == 0))){
                if (w != NULL) w->color = 1;
                x = x_parent;
                x_parent = x->parent;
                if (x_parent != NULL) x_left = (x == x_parent->left);
            } else {
                //правый ребёнок брата красный, левый чёрный
                if (w->left == NULL || w->left->color == 0){
                    w->right->color = 0;
                    w->color = 1;
                    root = rbtree_left_rotate(root, w);
                    w = x_parent->left;
                }
                //дальний ребёнок красный
                w->color = x_parent->color;
                x_parent->color = 0;
                w->left->color = 0;
                root = rbtree_right_rotate(root, x_parent);
                x = root;
                x_parent = NULL;
            }
        }
    }
    if (x != NULL) x->color = 0;
    return root;
}

rbtree *rbtree_min(rbtree* root){
    if (root== NULL) return NULL;
    rbtree *node = root;
    while(node->left!=NULL){
        node = node->left;
    }
    return node;
}
rbtree *rbtree_max(rbtree *root){
    if (root == NULL) return NULL;
    rbtree* node = root;
    while (node->right !=NULL){
        node = node->right;
    } 
    return node;
}

void rbtree_free(rbtree *root){
    if (root == NULL) return ;
    free(root->value);
    rbtree_free(root->left);
    rbtree_free(root->right);
    free(root);
}

void rbtree_print_dfs(struct rbtree *root, int level){
    if(root == NULL)
        return;

    rbtree_print_dfs(root->left, level + 1);
    for(int i = 0; i < level; i++)
        printf("\t");
    printf("%d(%c)\n", root->key, root->color ? 'R' : 'B');
    rbtree_print_dfs(root->right, level + 1);
}