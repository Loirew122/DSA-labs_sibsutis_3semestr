#include "funct_main.h"

int main(int argc, char **argv){
    if (argc != 2) {
        printf("Error\n");
        return 1;
    }
    int comand = atoi(argv[1]);
    
    switch (comand){
        case 1:
        main_experemental_lookup();
        break;
        case 2:
        main_experemental_max();
        break;
        default : printf("Error\n");
        break;
    }
    
    return 0;
}


