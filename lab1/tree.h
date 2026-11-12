#ifndef TREE_H
#define TREE_H
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
typedef struct bstree{
int key;
int value;
struct bstree *left;
struct bstree *right;
}bstree;
bstree *bstree_create(int key, int value);
void bstree_add(bstree *tree, int key, int value);
bstree *bstree_lookup(bstree *tree, int key);
bstree *bstree_delet(bstree *tree, int key);
void bstree_clean(bstree *tree);
bstree *bstree_lookup_optimized(bstree *tree, int key);
void bstree_add_optimized(bstree **tree, int key, int value);
bstree *bstree_min(bstree *tree);
bstree *bstree_max(bstree *tree);

#endif