#include "ball.h"
#include "data.h"
#include "paddle.h"
#include "render.h"
#include "terminal.h"
#include "world.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

struct termios origin_termios;

int file_exists(const char *path) {
    struct stat buffer;
    return stat(path, &buffer) == 0;
}

int file_is_empty(const char *path) {
    struct stat buffer;
    if (stat(path, &buffer) != 0)
        return 1; // does not exist -> treat as empty
    return buffer.st_size == 0;
}

// MAIN FUNC
int main(void) {
    struct Field field = {.width = 40, .height = 12};
    struct Ball ball = {.x = 0, .y = 2, .vx = 1, .vy = 1};
    struct Paddle paddle1 = {.x = 1, .y = 5, .height = 12};
    struct Paddle paddle2 = {.x = field.width - 2, .y = 5, .height = 3};

    int score1 = 0;
    int score2 = 0;
    int pause_frames = 0;

    srand(time(NULL));

    // Network arenas
    Arena *net_arena = arena_init(1024 * 1024);          // weights, long-lived
    Arena *scratch_arena = arena_init(1024 * 1024 * 10); // forward pass, reset every frame

    Network *net = NULL;
    int recording_mode = 0; // TODO: Later add toggle_mode, press r to toggle
    if (!recording_mode) {
        net = network_load(net_arena, "pong_weights.bin");
        if (!net) {
            fprintf(stderr, "Could not load pong_weights.bin\n");
            return 1;
        }
    }

    enable_raw_mode();
    enable_non_blocking();

    printf("\x1b[2J");   // clear screen once
    printf("\x1b[?25l"); // hide cursor

    FILE *f = fopen("pong_data.csv", "a");
    if (!f) {
        fprintf(stderr, "Cannot open pong_data.csv\n");
        return 1;
    }
    // print header
    if (file_is_empty("pong_data.csv")) {
        fprintf(f, "ball_x,ball_y,ball_vx,ball_vy,ball_paddle_dist,paddle_center,ball_speed,action\n");
    }

    int running = 1;
    while (running) {
        // Read the input (Non-Blocking)
        char c;
        ssize_t n = read(STDIN_FILENO, &c, 1);

        // Move the paddles
        user_move_paddle(&paddle1, &running, c, n);

        float up = 0.0f, stay = 0.0f, down = 0.0f;
        if (recording_mode) {
            // Heuristic plays, record the frame.
            // heuristic_move_paddle is called within the function
            record_frame(f, &field, &paddle2, &ball);
        } else {
            nn_move_paddle(&field, &paddle2, &ball, net, scratch_arena, &up, &stay, &down);
        }

        clamp_paddles(&field, &paddle1);
        clamp_paddles(&field, &paddle2);

        if (pause_frames > 0) {
            pause_frames -= 1;
        } else {

            // Update the game.
            move_ball(&ball);
            bounce_off_horizontal_walls(&ball, &field);
            bounce_off_paddles(&ball, &paddle1, &paddle2);

            // check scoring
            if (ball.x < paddle1.x) {
                score2 += 1;
                reset_game(&ball, &field, 1); // serve towards player 1
                pause_frames = 20;
            } else if (ball.x > paddle2.x) {
                score1 += 1;
                reset_game(&ball, &field, -1); // serve towards player 2
                pause_frames = 20;
            }
        }

        // move cursor home
        printf("\x1b[H");

        // Draw the score.
        current_game_score(score1, score2, &field);
        printf("\n");

        // Draw
        draw_field(field, ball, paddle1, paddle2);
        if (!recording_mode) {
            draw_ai_belief(up, stay, down);
        }

        usleep(100000); // 1 millisecond
    }

    fclose(f);

    disable_raw_mode();

    printf("\x1b[?25h"); // show cursor again
    printf("\x1b[2J");   // clear screen so the shell starts clean
    printf("\x1b[H");    // cursor home

    return 0;
}
