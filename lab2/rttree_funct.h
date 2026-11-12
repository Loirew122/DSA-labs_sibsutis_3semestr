#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// struct rtree *rtree_create()
// struct rtree *rtree_insert(struct rtree *root,
// char *key, char value)
// struct rtree *rtree_lookup(struct rtree *root, char *key)
// struct rtree *rtree_delete(struct rtree *root, char *key)
// void rtree_print(struct rtree *root, int level)

typedef struct rtree {
    char *key;
    uint32_t value;
    int has_value;  // 1 если здесь заканчивается вставленный ключ если 0 продолжается
    struct rtree *child;
    struct rtree *next;
} rtree ;

rtree *rttree_create();
rtree *rttree_insert(rtree *root, char *key, uint32_t value);
rtree * rttree_node_new(const char *key, int key_len);
rtree *rttree_lookup(rtree *root, char *key);
rtree *rttree_delete(rtree *root, char *key);
void rttree_print(rtree *root, int level);
void rttree_free(rtree *root);