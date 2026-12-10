#include "paddle.h"
#include "arena.h"
#include "ball.h"
#include "network.h"
#include "tensor.h"
#include "world.h"
#include <stdio.h>

void clamp_paddles(struct Field *field, struct Paddle *paddle) {
    // clamp the paddles
    if (paddle->y <= 0) {
        paddle->y = 0;
    }
    if (paddle->y + paddle->height >= field->height) {
        paddle->y = field->height - paddle->height;
    }
}

void heuristic_move_paddle(struct Paddle *paddle2, struct Ball *ball) {
    // TODO: Uncomment once training is over
    // if (ball->vx <= 0 || ball->x < (field->width) / 2) {
    //     // ball moving away from the ai
    //     return;
    // }

    int paddle_center = paddle2->y + paddle2->height / 2;

    if (ball->y < paddle_center) {
        paddle2->y -= 1;
    } else if (ball->y > paddle_center) {
        paddle2->y += 1;
    } // else stay
}

void nn_move_paddle(struct Field *field, struct Paddle *paddle2, struct Ball *ball, Network *net, Arena *scratch_arena, float *out_up,
                    float *out_stay, float *out_down) {
    // Build the state vector. Must exactly match `record_frame`
    float state[7];
    state[0] = (float)ball->x / field->width;
    state[1] = (float)ball->y / field->height;
    state[2] = (float)ball->vx;
    state[3] = (float)ball->vy;

    int paddle_center = paddle2->y + paddle2->height / 2;

    state[4] = (float)ball->y - paddle_center;
    state[5] = (float)paddle_center / field->height;
    state[6] = (float)ball->speed;

    // create the 1*7 input tensor.
    Tensor *input = tensor_create(scratch_arena, 1, 7);
    for (int i = 0; i < 7; i++) {
        input->data[i] = state[i];
    }

    // With the current weights that the nn, has, we perform a forward pass to get the predictions
    // Here we only care about the predcition, not the loss, so the target_index being 0, does not
    // really affect anything, changes the loss, but then we never make any updates.
    NetworkCache forward_cache = network_forward(scratch_arena, net, input, 0);

    // argmax of predictions, e.g P = [0.02, 0.5, 0.3];
    int action = 0;
    float best = forward_cache.predictions->data[0];
    for (int i = 1; i < forward_cache.predictions->size; i++) {
        if (forward_cache.predictions->data[i] > best) {
            best = forward_cache.predictions->data[i];
            action = i;
        }
    }

    // Apply the action
    if (action == 0) {
        paddle2->y -= 1;
    } else if (action == 2) {
        paddle2->y += 1;
    } // else stay

    // used by `draw_ai_belief`
    *out_up = forward_cache.predictions->data[0];
    *out_stay = forward_cache.predictions->data[1];
    *out_down = forward_cache.predictions->data[2];

    // reset the scratch_arena
    arena_reset(scratch_arena);
}

void user_move_paddle(struct Paddle *paddle1, int *running, int c, int n) {
    if (n == 1) {
        if (c == 'w')
            paddle1->y -= 1;
        if (c == 's')
            paddle1->y += 1;
        if (c == 'q')
            *running = 0;
    }
}
