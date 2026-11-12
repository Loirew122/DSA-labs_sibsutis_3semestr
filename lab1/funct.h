#pragma once
#include<stdlib.h>
#include<stdio.h>
#include <string.h>
typedef struct rbtree{
    int key;
    char *value;
    // red = 1 black = 0 
    int color;
    struct rbtree *left;
    struct rbtree *right;
    struct rbtree *parent;
}  rbtree;

rbtree *rbtree_add(rbtree *root, int key, char *value);
rbtree *rbtree_create_node(int key, char *value, rbtree *parent);
rbtree *rbtree_fixup(rbtree *root, rbtree *node);
rbtree *rbtree_left_rotate(rbtree *root, rbtree *x);
rbtree * rbtree_right_rotate(rbtree *root, rbtree *x);
rbtree *rbtree_delete(rbtree *root, int key);
rbtree *rbtree_min(rbtree* root);
rbtree *rbtree_max(rbtree *root);
void rbtree_free(rbtree *root);
rbtree *rbtree_lookup(rbtree *root, int key);
rbtree *delete_fixup(rbtree *root, rbtree *x, rbtree *x_parent, int x_left);

