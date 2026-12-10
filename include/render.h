#ifndef RENDER_H
#define RENDER_H

#include "ball.h"
#include "paddle.h"
#include "world.h"

void draw_field(struct Field f, struct Ball b, struct Paddle p1, struct Paddle p2);

void draw_ai_belief(float up, float stay, float down);

// Show the game score
void current_game_score(int s1, int s2, struct Field *field);

#endif // !RENDER_H
