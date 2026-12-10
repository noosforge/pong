#ifndef PADDLE_H
#define PADDLE_H

#include "arena.h"
#include "ball.h"
#include "network.h"
#include "world.h"

struct Ball;

struct Paddle {
    int x;
    int y;
    int height;
};

void clamp_paddles(struct Field *field, struct Paddle *paddle);

void heuristic_move_paddle(struct Paddle *paddle2, struct Ball *ball);

void nn_move_paddle(struct Field *field, struct Paddle *paddle2, struct Ball *ball, Network *net, Arena *scratch_arena, float *out_up,
                    float *out_stay, float *out_down);

void user_move_paddle(struct Paddle *paddle1, int *running, int c, int n);

#endif // !PADDLE_H
