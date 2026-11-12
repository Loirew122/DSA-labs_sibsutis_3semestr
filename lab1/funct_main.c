#include "funct_main.h"
int getrand(int min, int max){
    return (int)((double)rand() / (RAND_MAX + 1.0) * (max-min) + min);
}
double wtime(){
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec * 1E-6;
}

// диапазон от 10к до 1кк
// худший случай в порядке возрастания 




void main_experemental_lookup(){
    printf("%-10s %-14s %-14s %-14s %-14s %-14s\n",
       "size", "bstree", "rbtree", "bs_worst", "rb_worst", "LOOK_UP"); 
      
    rbtree *rbtree_root = NULL;
    rbtree_root = rbtree_add(rbtree_root, getrand(MIN, MAX), "0") ; 
    bstree *bstree_root  = bstree_create(getrand(MIN, MAX), 0);
    rbtree *rbtree_root_worst = NULL;
    rbtree_root_worst = rbtree_add(rbtree_root_worst, -1, "0");
    bstree *bstree_root_worst = bstree_create(-1, 0);
    int *arr = malloc(sizeof(int)* ITERATION_COUNT_MAX);
    for (int i  = ITERATION_COUNT; i<=ITERATION_COUNT_MAX; i+=ITERATION_COUNT){
        for (int j = i - ITERATION_COUNT; j<i; j++){
            arr[j] = getrand(MIN, MAX);
            rbtree_root = rbtree_add(rbtree_root, arr[j], "0");
            bstree_add(bstree_root, arr[j], 0);
            rbtree_root_worst = rbtree_add(rbtree_root_worst, j, "0");
            bstree_add(bstree_root_worst, j, 0);
        }

        double time_rbtree = 0, time_bstree = 0, 
        time_rbtree_worst = 0, time_bstree_worst = 0, t;
    /*
        for (int j = 0; j<EXP_NUM; j++){
            
            t = wtime();
            rbtree_lookup(rbtree_root, arr[getrand(0, i)]);
            time_rbtree += wtime() - t;
            t = wtime();
            bstree_lookup(bstree_root, arr[getrand(0, i)]);
            time_bstree += wtime() - t;
            t = wtime();
            rbtree_lookup(rbtree_root_worst, i-1);
            time_rbtree_worst += wtime() - t;
            t = wtime();
            bstree_lookup(bstree_root_worst, i-1);
            time_bstree_worst += wtime() - t;
             
            t = wtime();
            rbtree_lookup(rbtree_root, arr[i-1]);
            time_rbtree += wtime() - t;
            t = wtime();
            bstree_lookup(bstree_root, arr[i-1]);
            time_bstree += wtime() - t;
            t = wtime();
            rbtree_lookup(rbtree_root_worst, i-1);
            time_rbtree_worst += wtime() - t;
            t = wtime();
            bstree_lookup(bstree_root_worst, i-1);
            time_bstree_worst += wtime() - t;
        }*/
        t = wtime();
        for (int j = 0; j < EXP_NUM; j++) rbtree_lookup(rbtree_root, arr[i-1]);
        time_rbtree = wtime() - t;

        t = wtime();
        for (int j = 0; j < EXP_NUM; j++) bstree_lookup(bstree_root, arr[i-1]);
        time_bstree = wtime() - t;

        t = wtime();
        for (int j = 0; j < EXP_NUM; j++) rbtree_lookup(rbtree_root_worst, i-1);
        time_rbtree_worst = wtime() - t;

        t = wtime();
        for (int j = 0; j < EXP_NUM; j++) bstree_lookup(bstree_root_worst, i-1);
        time_bstree_worst = wtime() - t;

        printf("%-10d %-14.9f %-14.9f %-14.9f %-14.9f\n",
       i, time_bstree / EXP_NUM, time_rbtree / EXP_NUM,
       time_bstree_worst / EXP_NUM, time_rbtree_worst / EXP_NUM);
    }
    free(arr);
    rbtree_free(rbtree_root);
    rbtree_free(rbtree_root_worst);
    bstree_clean(bstree_root);
    bstree_clean(bstree_root_worst); 
}

void main_experemental_max(){
    printf("%-10s %-14s %-14s %-14s %-14s\n",
           "size", "bstree", "rbtree", "bs_worst", "rb_worst");
    rbtree *rbtree_root = NULL;
    rbtree_root = rbtree_add(rbtree_root, getrand(MIN, MAX), "0");
    bstree *bstree_root = bstree_create(getrand(MIN, MAX), 0);
    rbtree *rbtree_root_worst = NULL;
    rbtree_root_worst = rbtree_add(rbtree_root_worst, -1, "0");
    bstree *bstree_root_worst = bstree_create(-1, 0);
    for (int i = ITERATION_COUNT; i <= ITERATION_COUNT_MAX; i += ITERATION_COUNT){
        for (int j = i - ITERATION_COUNT; j < i; j++){
            int key = getrand(MIN, MAX);
            rbtree_root = rbtree_add(rbtree_root, key, "0");
            bstree_add(bstree_root, key, 0);
            rbtree_root_worst = rbtree_add(rbtree_root_worst, j, "0");
            bstree_add(bstree_root_worst, j, 0);
        }

        double time_rbtree, time_bstree, time_rbtree_worst, time_bstree_worst, t;

        t = wtime();
        for (int j = 0; j < EXP_NUM; j++) rbtree_max(rbtree_root);
        time_rbtree = wtime() - t;

        t = wtime();
        for (int j = 0; j < EXP_NUM; j++) bstree_max(bstree_root);
        time_bstree = wtime() - t;

        t = wtime();
        for (int j = 0; j < EXP_NUM; j++) rbtree_max(rbtree_root_worst);
        time_rbtree_worst = wtime() - t;

        t = wtime();
        for (int j = 0; j < EXP_NUM; j++) bstree_max(bstree_root_worst);
        time_bstree_worst = wtime() - t;

        printf("%-10d %-14.9f %-14.9f %-14.9f %-14.9f\n",
               i, time_bstree / EXP_NUM, time_rbtree / EXP_NUM,
               time_bstree_worst / EXP_NUM, time_rbtree_worst / EXP_NUM);
    }
    rbtree_free(rbtree_root);
    rbtree_free(rbtree_root_worst);
    bstree_clean(bstree_root);
    bstree_clean(bstree_root_worst);
}
