#include <stdio.h>
#include <float.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "perceptron.h"

double activate(double input){
    return tanh(input);
}

void p_init_t(p_model_t *model, uint32_t layer_count, uint32_t layer_sizes[]){
    model->layer_count = layer_count;
    model->layers = malloc(sizeof(p_layer_t) * layer_count);
    
    //give connections for the input layer, initialize hidden layers, ignore output layer
    for(int i = 0; i < layer_count; i++){
        if(i < layer_count - 1){
            model->layers[i].connections = malloc(sizeof(double) * layer_sizes[i + 1] * layer_sizes[i]);
            for(int j = 0; j < (layer_sizes[i + 1] * layer_sizes[i]); j++){
                double scaled = (double)rand() / (double)RAND_MAX * 2 - 1;
                model->layers[i].connections[j] = scaled;
            }
        }
        
        model->layers[i].neurons = malloc(sizeof(double) * layer_sizes[i]);
        model->layers[i].neuron_count = layer_sizes[i];
        for (int j = 0; j < layer_sizes[i]; j++){
            double scaled = (double)rand() / (double)RAND_MAX * 2 - 1;
            model->layers[i].neurons[j] = scaled;
        }
    }
}

double **p_disc_tf_gen_dataset(uint32_t count){
    //two values
    double **dataset = malloc(sizeof(double *) * 2);
    dataset[0] = malloc(sizeof(double) * count);
    dataset[1] = malloc(sizeof(double) * count);
    for(uint32_t i = 0; i < count; i++){
        double scaled = (double)rand() / (double)RAND_MAX * 1;
        dataset[0][i] = scaled;
    }
    for(uint32_t i = 0; i < count; i++){
        double scaled = (double)rand() / (double)RAND_MAX * 1;
        dataset[1][i] = scaled;
    }
}

//Perceptron discrimination true/false
void p_disc_tf(uint32_t parallels, uint32_t count){
    srand(time(0));
    
    printf("Perceptron with true/false discrimination\n");
    printf("Scenario: Villagers have found this new fruit. It's the best thing they've ever tasted. But some of them contain a toxin potent enough to kill.\n");
    printf("So the villagers have created a model to tell if the fruit's toxin is too potent to eat.\n");
    printf("The Test: Model must discriminate between toxic and non-toxic fruits. Fruits are toxic when Size is < 1/3 sqrt(purpleness)\n");
    printf("Creating %d models\n2 Inputs, 1 Hidden layer (8 neurons), 1 output. Running %d at one time, per iteration\n", count, parallels);
    
    p_model_t *models = malloc(sizeof(p_model_t) * count);
    for(int i = 0; i < count; i++){
        p_init_t(&models[i], 3, (uint32_t[]){2, 8, 1});
    }
    
    double **dataset = p_disc_tf_gen_dataset(4096);
}