#include "draw.h"
#include <ncurses.h>

void draw_snake(Pc* pc) {
        Node* q = pc->queue.front;
        int cnt = 1;
        while (q != NULL) {
                if (cnt) {
                        mvaddch(q->r, q->c, pc->body.head);
                        cnt = 0;
                } else {
                        mvaddch(q->r, q->c, pc->body.tail);
                }
                q = q->next;
        }
}

void draw_box(World* world) {
        for (int i = 0; i < world->cols; ++i) {
                mvprintw(0, i, "#");
                mvprintw(world->rows - 1, i, "#");
        }
        for (int i = 0; i < world->rows; ++i) {
                mvprintw(i, 0, "#");
                mvprintw(i, world->cols - 1, "#");
        }
}
