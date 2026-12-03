#ifndef LOGIC_H
#define LOGIC_H

#include "main.h"

void snake_move(Pc* pc, World* world, int food_r, int food_c);
int check_ps(World* world, int y, int x);
void rand_food(World* world);

#endif
