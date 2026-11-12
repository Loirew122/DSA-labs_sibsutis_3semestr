#include "funct.h"
#include "tree.h"
#include<time.h>
#include<sys/time.h>
double wtime();
int getrand(int min, int max);
void shuffle(int *array, int n);
void main_experemental_lookup();
void main_experemental_max();

#define MAX 1000000
#define MIN 10000

#define EXP_NUM 1000

#define ITERATION_COUNT 20000
#define ITERATION_COUNT_MAX 20000*10