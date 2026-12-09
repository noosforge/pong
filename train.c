#include "arena.h"
#include "network.h"
#include "optimizer.h"
#include "tensor.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    float state[7];
    int action;
} Samples;

int load_csv(const char *path, Samples **out, int *count) {
    // open the file in readmode
    FILE *f = fopen(path, "r");
    if (!f) {
        return -1;
    }

    // skip the header_line -> there is a comment there
    char line[256]; // a line just has 7 inputs floats, max_len < 256 bytes
    if (!fgets(line, sizeof(line), f)) {
        fclose(f);
        return -1;
    }

    // start counting the header rows
    int n = 0;
    while (fgets(line, sizeof(line), f)) {
        n++;
    }

    // the line at the end of the file. Rewind back to the top.
    rewind(f);

    // skip the header again, because we are at byte 0
    fgets(line, sizeof(line), f);

    // Allocate space/an array for n sample structs
    Samples *samples = malloc(sizeof(Samples) * n);

    // parse each data row, into a Sample.
    // sscanf reads 7 inputs (6 floats, 1 int(action))
    int i = 0;
    while (fgets(line, sizeof(line), f) && i < n) {
        sscanf(line, "%f,%f,%f,%f,%f,%f,%f,%d", &samples[i].state[0], &samples[i].state[1], &samples[i].state[2], &samples[i].state[3],
               &samples[i].state[4], &samples[i].state[5], &samples[i].state[6], &samples[i].action);
        i++;
    }

    fclose(f);

    // Update the results through the pointers
    *out = samples;
    *count = i;
    return 0;
}

int main(void) {
    Samples *samples = NULL;
    int n = 0;
    // load a csv file, update n and samples
    if (load_csv("pong_data.csv", &samples, &n) != 0) {
        fprintf(stderr, "Couldn't load pong_data.csv file\n");
        return 1;
    }

    printf("Loaded samples: %d", n);

    Arena *param_arena = arena_init(1024 * 1024);
    Arena *scratch_arena = arena_init(1024 * 1024 * 10);

    // Create the network
    // D = 7  inputs => state vector
    // H = 16 hidden_neurons => even to match alignments, not big, not small
    // C = 3  outputs => (up, stay, down) (-1, 0, 1);
    Network *net = network_create(param_arena, 7, 16, 3);

    // 1 / (sqrt(n_in) => (7, 16))
    tensor_xavier(net->weights_hidden, 7);
    tensor_xavier(net->weights_output, 16);

    tensor_zero(net->bias_hidden);
    tensor_zero(net->bias_output);

    int epochs = 100;
    float learning_rate = 0.01f;

    for (int epoch = 0; epoch < epochs; epoch++) {
        float total_loss = 0.0f;

        // Loop through every single frame, forward, backward, updating the weights
        for (int i = 0; i < n; i++) {
            // create a 1*7 input vector
            Tensor *input = tensor_create(scratch_arena, 1, 7);
            for (int k = 0; k < 7; k++) {
                input->data[k] = samples[i].state[k];
            }

            // Forward Pass => target is state[i].action(0, 1, 2);
            NetworkCache forward_cache = network_forward(scratch_arena, net, input, samples[i].action);

            // Backward pass to compute the gradients
            NetworkGradients gradients = network_backward(scratch_arena, net, input, &forward_cache, samples[i].action);

            // update the weights
            network_update(net, &gradients, learning_rate);

            total_loss += forward_cache.loss;

            arena_reset(scratch_arena);
        }

        printf("Epoch: %d, Avg_Loss: %.9f\n", epoch, total_loss / n);
    }

    // save the trained weights
    network_save(net, "pong_weights.bin");
    printf("Saved pong_weights.bin");

    // Free everything
    arena_free(param_arena);
    arena_free(scratch_arena);
    free(samples);

    return 0;
}
