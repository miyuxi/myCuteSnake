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
        if (checkPos(world, tmp_r, tmp_c)) {
                Node* tmp_node = (Node*)malloc(sizeof(Node));
                tmp_node->r = tmp_r;
                tmp_node->c = tmp_c;
                tmp_node->next = pc->queue.front;
                pc->queue.front = tmp_node;
                if (tmp_r == world->food_r && tmp_c == world->food_c) {
                        pc->queue.len++;
                        world->have_food = 0;
                } else {
                        Node* q = pc->queue.front;
                        while (q->next->next != NULL) {
                                if (tmp_r == q->next->r &&
                                    tmp_c == q->next->c) {
                                        status = fail;
                                }
                                q = q->next;
                        }
                        free(q->next);
                        pc->queue.rear = q;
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

void freeQueue(Pc* pc) {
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
