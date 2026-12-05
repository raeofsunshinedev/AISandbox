#pragma once
#include <stdint.h>

void p_disc_tf(uint32_t parallels, uint32_t count);

typedef struct perceptron_layer_s{
    struct perceptron_layer_s *last_link;
    double *neurons;
    double *connections;
    uint32_t neuron_count; 
    struct perceptron_layer_s *next_link;
}p_layer_t;

typedef struct perceptron_model_s{
    p_layer_t *layers;
    uint32_t layer_count;
    
}p_model_t;