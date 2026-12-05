#include "logic.h"
#include "main.h"
#include <stdlib.h>

void snakeInit(Pc* pc, int r, int c, Dir dir, Body body, KeyBind* key_bind) {
        pc->dir = dir;
        pc->body = body;
        pc->queue.front = (Node*)malloc(sizeof(Node));
        pc->queue.front->r = r;
        pc->queue.front->c = c;
        pc->keyBind = key_bind;

        pc->queue.len = 1;
        pc->point = 0;
        pc->queue.rear = pc->queue.front;
        pc->queue.front->next = NULL;
        pc->queue.front->last = NULL;
}

void snakeKeyBoard(Pc* pc, Key key) {
        switch (key) {
        case key_quit:
                status = quit;
                break;
        case key_stop:
                status = stop;
                break;
        case key_up:
                if (pc->dir != dir_down) {
                        pc->dir = dir_up;
                }
                break;
        case key_down:
                if (pc->dir != dir_up) {
                        pc->dir = dir_down;
                }
                break;
        case key_left:
                if (pc->dir != dir_right) {
                        pc->dir = dir_left;
                }
                break;
        case key_right:
                if (pc->dir != dir_left) {
                        pc->dir = dir_right;
                }
                break;
        case key_null:
        default:
                break;
        }
}

void snakeMove(Pc* pc, World* world) {
        int tmp_r = pc->queue.front->r;
        int tmp_c = pc->queue.front->c;
        switch (pc->dir) {
        case dir_up:
                tmp_r--;
                break;
        case dir_down:
                tmp_r++;
                break;
        case dir_left:
                tmp_c--;
                break;
        case dir_right:
                tmp_c++;
                break;
        }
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

int aiControl(Pc* pc, World* world) {
        Dir dirs[] = {dir_up, dir_down, dir_left, dir_right};
        Key dirkeys[] = {key_up, key_down, key_left, key_right};
        int dr = pc->queue.front->r - world->food_r;
        int dc = pc->queue.front->c - world->food_c;
        for (int i = 0; i < 4; ++i) {
                switch (dirs[i]) {
                case dir_up:
                        if (pc->dir == dir_down) {
                                continue;
                        }
                        if (dr <= 0) {
                                continue;
                        }
                        break;
                case dir_down:
                        if (pc->dir == dir_up) {
                                continue;
                        }
                        if (dr >= 0) {
                                continue;
                        }
                        break;
                case dir_left:
                        if (pc->dir == dir_right) {
                                continue;
                        }
                        if (dc <= 0) {
                                continue;
                        }
                        break;
                case dir_right:
                        if (pc->dir == dir_left) {
                                continue;
                        }
                        if (dc >= 0) {
                                continue;
                        }
                        break;
                }
                return dirkeys[i];
        }
        return key_null;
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

Key switchInput(Pc* pc, int input) {
        int i = 0;
        while (pc->keyBind[i].key != key_null) {
                if (input == pc->keyBind[i].input) {
                        return pc->keyBind[i].key;
                }

                i++;
        }
        return key_null;
}
