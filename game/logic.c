#include "logic.h"
#include "main.h"
#include <stdlib.h>

void snakeInit(Pc* pc, int r, int c, Dir dir, Body body, DirKey dirKey) {
        pc->dir = dir;
        pc->body = body;
        pc->queue.front = (Node*)malloc(sizeof(Node));
        pc->queue.front->r = r;
        pc->queue.front->c = c;
        pc->dirKey = dirKey;

        pc->queue.len = 1;
        pc->point = 0;
        pc->queue.rear = pc->queue.front;
        pc->queue.front->next = NULL;
        pc->queue.front->last = NULL;
}

void snakeKeyBoard(Pc* pc, int ch) {
        switch (ch) {
        case 'q':
                status = quit;
                break;
        case 'f':
                status = stop;
                break;
        default:
                if (ch == pc->dirKey.up) {
                        if (pc->dir != down) {
                                pc->dir = up;
                        }
                } else if (ch == pc->dirKey.down) {
                        if (pc->dir != up) {
                                pc->dir = down;
                        }
                } else if (ch == pc->dirKey.left) {
                        if (pc->dir != right) {
                                pc->dir = left;
                        }
                } else if (ch == pc->dirKey.right) {
                        if (pc->dir != left) {
                                pc->dir = right;
                        }
                }
                break;
        }
}

void snakeMove(Pc* pc, World* world) {
        int tmp_r = pc->queue.front->r;
        int tmp_c = pc->queue.front->c;
        switch (pc->dir) {
        case up:
                tmp_r--;
                break;
        case down:
                tmp_r++;
                break;
        case left:
                tmp_c--;
                break;
        case right:
                tmp_c++;
                break;
        }
        clearWall(world);
        addWall(pc, world);
        if (checkPos(world, tmp_r, tmp_c) && !world->wall[tmp_r][tmp_c]) {
                Node* tmp_node = (Node*)malloc(sizeof(Node));
                tmp_node->r = tmp_r;
                tmp_node->c = tmp_c;
                pc->queue.front->last = tmp_node;
                tmp_node->next = pc->queue.front;
                tmp_node->last = NULL;
                pc->queue.front = tmp_node;
                if (tmp_r == world->food_r && tmp_c == world->food_c) {
                        pc->queue.len++;
                        world->have_food = 0;
                } else {
                        pc->queue.rear = pc->queue.rear->last;
                        free(pc->queue.rear->next);
                        pc->queue.rear->next = NULL;
                }
        } else {
                status = fail;
        }
}

int checkPos(World* world, int y, int x) {
        if (y < 1 || x < 1 || y > world->rows - 2 || x > world->cols - 2) {
                return 0;
        }
        return 1;
}

void freePc(Pc* pc) {
        Node* p = pc->queue.front;
        Node* q = p->next;
        while (q != NULL) {
                free(p);
                p = q;
                q = p->next;
        }
        free(p);
}

void randFood(World* world) {
        world->food_r = rand() % (world->rows - 2) + 1;
        world->food_c = rand() % (world->cols - 2) + 1;
}

void worldInit(World* world, int rows, int cols) {
        world->rows = rows;
        world->cols = cols;
        randFood(world);
        world->have_food = 1;
        world->wall = (char**)malloc(sizeof(char*) * (rows - 1));
        for (int i = 1; i < rows - 1; ++i) {
                world->wall[i] = (char*)malloc(sizeof(char) * (cols - 1));
        }
}

void freeWorld(World* world) {
        for (int i = 1; i < world->rows - 1; ++i) {
                free(world->wall[i]);
        }
        free(world->wall);
}

void addWall(Pc* Pc, World* world) {
        Node* p = Pc->queue.front->next;
        while (p != NULL) {
                world->wall[p->last->r][p->last->c] = 1;
                p = p->next;
        }
}

void clearWall(World* world) {
        for (int i = 1; i < world->rows - 1; ++i) {
                for (int j = 1; j < world->cols - 1; ++j) {
                        world->wall[i][j] = 0;
                }
        }
}
