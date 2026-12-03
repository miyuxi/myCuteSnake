#include "logic.h"
#include "main.h"
#include <stdlib.h>

void snake_move(Pc* pc, World* world, int food_r, int food_c) {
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
        if (check_ps(world, tmp_r, tmp_c)) {
                Node* tmp_node = (Node*)malloc(sizeof(Node));
                tmp_node->r = tmp_r;
                tmp_node->c = tmp_c;
                tmp_node->next = pc->queue.front;
                pc->queue.front = tmp_node;
                if (tmp_r == food_r && tmp_c == food_c) {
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

int check_ps(World* world, int y, int x) {
        if (y < 1 || x < 1 || y > world->rows - 2 || x > world->cols - 2) {
                return 0;
        }
        return 1;
}

void free_queue(Pc* pc) {
        Node* p = pc->queue.front;
        Node* q = p->next;
        while (q != NULL) {
                free(p);
                p = q;
                q = p->next;
        }
        free(p);
}

void rand_food(World* world) {
        world->food_r = rand() % (world->rows - 2) + 1;
        world->food_c = rand() % (world->cols - 2) + 1;
}
