#ifndef LOGIC_H
#define LOGIC_H

#include "main.h"

void snakeInit(Pc* pc, int r, int c, Dir dir, Body body, DirKey dirKey);
void snakeKeyBoard(Pc* pc, int ch);
void snakeMove(Pc* pc, World* world);
int checkPos(World* world, int y, int x);
void freeQueue(Pc* pc);
void randFood(World* world);

#endif
