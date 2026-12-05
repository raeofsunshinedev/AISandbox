#include <stdio.h>
#include <float.h>
#include <stdint.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "error.h"
#include "perceptron.h"

void none(uint32_t parallels, uint32_t count){
    printf("No test selected\n");
    printf("-a: Perceptron w/ simple discrimination\n");
    printf("\t3-layer model, 2 inputs, 1 output, true/false discrimination\n");
    printf("Selected %d paralells and a count of %d agents\n", parallels, count);
    exit(ERR_NONE);
}

void (*tests[])(uint32_t parallels, uint32_t count) = {
    none,
    p_disc_tf,
};

int main(int argc, char **argv){
    int opt = 0;
    int runtype = 0;
    int parallels = 1;
    int count = 1024;
    
    while((opt = getopt(argc, argv, "abcdefghijklmnopqrstuvwxyzHP:C:")) != -1){
        if(opt >= 'a' && opt <= 'z'){
            runtype = opt - 'a' + 1;
        }
        switch(opt){
            case 'H':
                none(0, 0);
                break;
            case 'P':
                parallels = strtol(optarg, 0, 0);
                printf("Selected %d parallels\n", parallels);
                break;
            case 'C':
                count = strtol(optarg, 0, 0);
                printf("Selected %d agents\n", count);
                break;
            }
    }
    
    if(count <= 0){
        printf("Error: Must run at least 1 agent. Selected: %d. Nothing to do.\n", count);
        exit(ERR_NONE);
    }
    if(parallels <= 0){
        printf("Error: Must run at least one agent at a time! Selected: %d. Nothing to do.\n", parallels);
        exit(ERR_NONE);
    }
    
    if(parallels > count){
        printf("More paralles than agents. Discarding unwanted parallels. %d -> %d\n", parallels, count);
        parallels = count;
    }
    
    if(runtype > (int)(sizeof(tests) / sizeof(void (*)) - 1)){
        printf("Invalid test selected\nSelected %c\nMax:%c\n", 'a' + runtype - 1, 'a' + (char)(sizeof(tests) / sizeof(void (*)) - 2));
        exit(0);
    }
    
    tests[runtype](parallels, count);
    
    exit(0);
}