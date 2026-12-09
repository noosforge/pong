#include "ball.h"
#include "paddle.h"
#include "world.h"
#include <stdio.h>
#include <stdlib.h>

void move_ball(struct Ball *ball) {
    // update the ball position
    (ball->x) += ball->vx * ball->speed;
    (ball->y) += ball->vy * ball->speed;
}

void bounce_off_horizontal_walls(struct Ball *ball, struct Field *field) {
    // bounce vertical
    if (ball->y < 0) {
        (ball->y) = 0;
        (ball->vy) = -ball->vy;
    } else if (ball->y > field->height - 1) {
        (ball->y) = field->height - 1;
        (ball->vy) = -ball->vy;
    }
}

int get_paddle_center(struct Paddle *paddle) {
    int paddle_center = paddle->y + paddle->height / 2;
    return paddle_center;
}

void bounce_off_paddles(struct Ball *ball, struct Paddle *paddle1, struct Paddle *paddle2) {

    int hit = 0;

    // bounce on the left paddle
    if (((ball->x) == paddle1->x && (ball->y) >= paddle1->y) && (ball->y < paddle1->y + paddle1->height)) {
        // TODO: Uncomment this once you move to RL and start training it on user's data.
        // int p1_offset = ball->y - get_paddle_center(paddle1);

        (ball->x) = paddle1->x + 1;
        (ball->vx) = abs(ball->vx);

        (ball->vy) = (rand() % 5) - 2; // -1, 0, 1

        // TODO: Uncomment this once you move to RL and start training it on user's data.
        // if (ball->vy > 1) {
        //     ball->vy = 1;
        // }
        // if (ball->vy < -1) {
        //     ball->vy = -1;
        // }
        if (ball->vy == 0) {
            ball->vy = ((rand() % 2) ? 1 : -1);
        }

        hit = 1;
        // bounce on the right paddle
    } else if (((ball->x) == paddle2->x && (ball->y) >= paddle2->y) && (ball->y < paddle2->y + paddle2->height)) {
        int p2_offset = ball->y - get_paddle_center(paddle2);

        (ball->x) = paddle2->x - 1;
        (ball->vx) = -abs(ball->vx);
        (ball->vy) = p2_offset;
        if (ball->vy == 0) {
            ball->vy = ((rand() % 2) ? 1 : -1);
        }

        hit = 1;
    }

    if (hit && ball->speed < MAX_SPEED) {
        ball->speed += 1;
    }
}

// Reset the game
void reset_game(struct Ball *ball, struct Field *field, int direction) {
    // Update the serve to predictable once the RL is introduced
    (void)direction; // unused, serve randomly
    ball->x = field->width / 2;
    ball->y = rand() % field->height;
    ball->vx = (rand() % 2) ? 1 : -1;
    ball->vy = (rand() % 2) ? 1 : -1;
    ball->speed = 1;
}

// Show the game score
void current_game_score(int s1, int s2, struct Field *field) {
    printf("Player 1: %d", s1);
    for (int j = 0; j < field->width; j += 2) {
        printf(" ");
    }
    printf("Player 2: %d", s2);
}
