#include "ball.h"
#include "paddle.h"
#include "world.h"
#include <stdio.h>

// Show the game score.
void current_game_score(int s1, int s2, struct Field *field) {
    printf("Player 1: %d", s1);
    for (int j = 0; j < field->width; j += 2) {
        printf(" ");
    }
    printf("Player 2: %d\n", s2);
}

// Draw the field.
// The board is exactly as before. No changes.
void draw_field(struct Field f, struct Ball b, struct Paddle p1, struct Paddle p2) {
    // top row
    printf("+");
    for (int i = 0; i < f.width; i++) {
        printf("-");
    }
    printf("+\n");

    // body
    for (int y = 0; y < f.height; y++) {
        printf("|");
        for (int x = 0; x < f.width; x++) {
            if (x == b.x && y == b.y) {
                printf("O");
            } else if (x == p1.x && y >= p1.y && y < p1.y + p1.height) {
                printf("|");
            } else if (x == p2.x && y >= p2.y && y < p2.y + p2.height) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }

    // bottom row
    printf("+");
    for (int j = 0; j < f.width; j++) {
        printf("-");
    }
    printf("+\n");
}

// Shows the three probabilities as a simple bar chart.
// Called after draw_field, once per frame.
void draw_ai_belief(float up, float stay, float down) {
    int bar_up = (int)(up * 20); // scale to 20 chars max
    int bar_stay = (int)(stay * 20);
    int bar_down = (int)(down * 20);

    printf("AI: up [");
    for (int i = 0; i < bar_up; i++)
        printf("#");
    for (int i = bar_up; i < 20; i++)
        printf(" ");
    printf("] %3.0f%%\n", up * 100);

    printf("    st [");
    for (int i = 0; i < bar_stay; i++)
        printf("#");
    for (int i = bar_stay; i < 20; i++)
        printf(" ");
    printf("] %3.0f%%\n", stay * 100);

    printf("    dn [");
    for (int i = 0; i < bar_down; i++)
        printf("#");
    for (int i = bar_down; i < 20; i++)
        printf(" ");
    printf("] %3.0f%%\n", down * 100);
}
