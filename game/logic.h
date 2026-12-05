#ifndef LOGIC_H
#define LOGIC_H

#include "main.h"

void snakeInit(Pc* pc, int r, int c, Dir dir, Body body, KeyBind* dirKey);
void snakeKeyBoard(Pc* pc, Key key);
void snakeMove(Pc* pc, World* world);
int aiControl(Pc* pc, World* world);
int checkPos(World* world, int y, int x);
void freePc(Pc* pc);

void randFood(World* world);
void worldInit(World* world, int rows, int cols);
void freeWorld(World* world);
void addWall(Pc* Pc, World* world);
void clearWall(World* world);

Key switchInput(Pc* pc, int input);

#endif
