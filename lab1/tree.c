#include "tree.h"
//средний случай каждой функции о(лог н) худший о(н)
bstree *bstree_create(int key, int value){
    bstree *node;
    node = malloc(sizeof(bstree));
    if(node == NULL){
        printf("Error\n");
        return NULL;
    }
    node->key = key;
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;

}

void bstree_add(bstree *tree, int key, int value){
    bstree *cur_node = tree;
    bstree *parent = NULL;
    if (tree == NULL){
        printf("Error, no head\n");
        return;
    };
    
    while(cur_node!=NULL){
        parent = cur_node;
        if (cur_node->key > key){
            cur_node = cur_node->left;
        }else if (cur_node->key < key){
            cur_node = cur_node->right;
        } else {
            //printf("Error, same keys, %d \n", key);
            return;
        }
    }
    if (parent->key > key) parent->left = bstree_create(key, value);
    else parent->right = bstree_create(key, value);
}

void bstree_add_optimized(bstree **tree, int key, int value)
{
    if (tree == NULL)
        return;

    if (*tree == NULL)
    {
        *tree = bstree_create(key, value);
        return;
    }

    bstree *cur = *tree;
    bstree *parent = NULL;

    while (cur != NULL)
    {
        parent = cur;

        if (cur->key > key)
            cur = cur->left;
        else if (cur->key < key)
            cur = cur->right;
        else
            return;                    // ключ уже существует
    }

    if (parent->key > key)
        parent->left = bstree_create(key, value);
    else
        parent->right = bstree_create(key, value);
}

bstree *bstree_lookup(bstree *tree, int key){
    if (tree == NULL){
        printf("Error, no head\n");
        return NULL;
    };
    bstree *cur_node = tree;
    while (cur_node!=NULL){
        if (cur_node->key > key) cur_node = cur_node->left;
        else if(cur_node->key < key)cur_node = cur_node->right;
        else{
            return cur_node;            
        }
    }
    return cur_node;
}
bstree *bstree_lookup_optimized(bstree *tree, int key){
    /*if (tree == NULL){
        printf("Error, no head\n");
        return NULL;
    };*/
    int deep = 0;
    bstree *cur_node = tree;
    while (cur_node!=NULL){
        if (cur_node->key > key){ cur_node = cur_node->left; deep++;}
        else if(cur_node->key < key){cur_node = cur_node->right; deep++;} 
        else{
            printf("deep %d  key - %d, value %d\n", deep, cur_node->key, cur_node->value);
            return cur_node;            
        }
    }
    return NULL;
}

bstree *bstree_delet(bstree *tree, int key){
    bstree *cur_node = tree;
    bstree *parent = NULL;
    if (tree == NULL){
        printf("Error, no head\n");
        return NULL;
    };
    
    while(cur_node!=NULL){
        if (cur_node->key == key){
            break;
        }
        else{
            parent = cur_node;
            if (cur_node->key > key){
                cur_node = cur_node->left;
            }else{
                cur_node = cur_node->right;
            }
        }
    }
    //1 случай
    if (cur_node->left == NULL && cur_node->right ==NULL){ 
        if(parent->left == cur_node) parent->left = NULL;
        else parent->right = NULL;
        free(cur_node);
    // 2 случай дробленый на 2
    } else if (cur_node->left != NULL && cur_node->right == NULL){        
        if(parent->left == cur_node) parent->left = cur_node->left;
        else parent->right = cur_node->left;
        free(cur_node);
    }   else if (cur_node->left == NULL && cur_node->right != NULL){        
        if(parent->left == cur_node) parent->left = cur_node->right;
        else parent->right = cur_node->right;
        free(cur_node);
    // 3 случай когда 2 узла существуют
    }else{
        bstree *suc = cur_node->right;
        bstree *suc_parent = cur_node;
        while(suc->left!=NULL){
            suc_parent = suc;
            suc = suc->left;
        }
        cur_node->key = suc->key;
        cur_node->value = suc->value;
        if (suc_parent->left == suc) suc_parent->left = suc->right;
        else suc_parent->right = suc->right;
        free(suc);
        
    }
    if (parent == NULL) return tree;
    return tree;
}

bstree *bstree_min(bstree *tree){
    if (tree == NULL){
        printf("Error, no head\n");
        return NULL;
    };
    bstree *cur_node = tree;
    while(cur_node->left != NULL){
        cur_node = cur_node->left;
    }
    return cur_node;
}
bstree *bstree_max(bstree *tree){
    if (tree == NULL){
        printf("Error, no head\n");
        return NULL;
    };
    bstree *cur_node = tree;
    while(cur_node->right != NULL){
        cur_node = cur_node->right;
    }
    return cur_node;
}


void bstree_clean(bstree *tree){
    if (tree == NULL) return;
    bstree_clean(tree->left);
    bstree_clean(tree->right);
    free(tree);
}