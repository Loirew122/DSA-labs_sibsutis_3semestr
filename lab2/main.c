#define WORDS_STEP 10000
#define STEPS_COUNT 10
#define WORDS_MAX (WORDS_STEP * STEPS_COUNT)
#define MAX_LEN 30
#define EXP1_COUNT 100000
void main_exp1();
#include "rttree_funct.h"
#include<time.h>
#include<sys/time.h>


int main(){
    main_exp1();
    return 0;
}

double wtime(){
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec * 1E-6;
}

int getrand(int min, int max){
    return (int)((double)rand() / (RAND_MAX + 1.0) * (max-min) + min);
}

void main_exp1(){
    FILE *f = fopen("words.txt", "r");
    if (f == NULL) { perror("words.txt"); return ;}
    rtree *rttree_root = rttree_create();
    static char arr[WORDS_MAX][MAX_LEN+2];
    for (int i = WORDS_STEP; i<=WORDS_MAX; i+=WORDS_STEP){
        for(int j = i - WORDS_STEP; j<i; j++){
            fgets(arr[j], MAX_LEN+2, f);
            arr[j][strcspn(arr[j], "\n")] = '\0';
            rttree_root = rttree_insert(rttree_root, arr[j], j);
        }
        double t = wtime();
        for (int j = 0; j<EXP1_COUNT; j++)
            rttree_lookup(rttree_root, arr[getrand(0, i)]);
        t = (wtime() - t)/ EXP1_COUNT;
        printf("%d\t%.9f\n", i, t);
    }
    rttree_free(rttree_root);
    fclose(f);
}

