#include "paddle.h"
#include <stdio.h>

int record_frame(FILE *f, struct Field *field, struct Paddle *paddle, struct Ball *ball) {
    // state
    float state[7];
    state[0] = (float)ball->x / field->width;
    state[1] = (float)ball->y / field->height;
    state[2] = (float)ball->vx;
    state[3] = (float)ball->vy;

    // paddle center: the network learns:
    // if distance is negative, move up
    // if distance is positive, move down
    int paddle_center = paddle->y + paddle->height / 2;
    state[4] = (float)ball->y - paddle_center;

    state[5] = (float)paddle_center / field->height;

    state[6] = (float)ball->speed;

    // get the action from the heuristic
    int before = paddle->y;
    heuristic_move_paddle(paddle, ball);
    int after = paddle->y;
    int diff = after - before;

    int action = 0;
    if (diff < 0) { // moved up
        action = 0;
    } else if (diff > 0) { // moved down
        action = 2;
    } else { // stayed
        action = 1;
    }

    // No restor the paddle moves

    // Write the csv
    fprintf(f, "%f,%f,%f,%f,%f,%f,%f,%d\n", state[0], state[1], state[2], state[3], state[4], state[5], state[6], action);

    return action;
}
