#include "main.h"
#include "draw.h"
#include "logic.h"
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

Status status = game;

int main() {
        /*** init ***/
        srand((unsigned)time(NULL));
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);
        curs_set(0);

        int ch = -1;
        Pc pc = {
            .dir = right,
            .head = '@',
            .tail = 'o',
            .point = 0,
        };
        World world = {.have_food = 0, .food_r = 10, .food_c = 10};

        getmaxyx(stdscr, world.rows, world.cols);

        pc.queue.front = (Node*)malloc(sizeof(Node));
        pc.queue.rear = pc.queue.front;
        pc.queue.len = 1;
        pc.queue.front->r = 5;
        pc.queue.front->c = 5;
        pc.queue.front->next = NULL;

        /*** game loop ***/
        while (1) {
                timeout(100);
                ch = getch();
                switch (status) {
                case game:
                        switch (ch) {
                        case 'q':
                                status = quit;
                                break;
                        case 'w':
                                if (pc.dir != down)
                                        pc.dir = up;
                                break;
                        case 'a':
                                if (pc.dir != right)
                                        pc.dir = left;
                                break;
                        case 's':
                                if (pc.dir != up)
                                        pc.dir = down;
                                break;
                        case 'd':
                                if (pc.dir != left)
                                        pc.dir = right;
                                break;
                        case 'f':
                                status = stop;
                                break;
                        default:
                                break;
                        }
                        snake_move(&pc, &world, world.food_r, world.food_c);
                        erase();
                        draw_box(&world);
                        draw_snake(&pc);
                        if (!world.have_food) {
                                rand_food(&world);
                                world.have_food = 1;
                        }
                        mvaddch(world.food_r, world.food_c, '!');
                        break;
                case stop:
                        erase();
                        draw_box(&world);
                        mvprintw(world.rows / 2, world.cols / 2 - 4,
                                 "point: %d", pc.queue.len - 1);
                        mvprintw(world.rows / 2 + 1, world.cols / 2 - 8,
                                 "enter f to back");
                        if (ch == 'f') {
                                status = game;
                        }
                        break;
                case fail:
                        erase();
                        draw_box(&world);
                        mvprintw(world.rows / 2, world.cols / 2 - 4,
                                 "point: %d", pc.queue.len - 1);
                        mvprintw(world.rows / 2 + 1, world.cols / 2 - 8,
                                 "enter q to quit");
                        if (ch == 'q') {
                                status = quit;
                        }
                        break;
                case quit:
                        endwin();
                        free_queue(&pc);
                        return 0;
                }
                refresh();
        }
}
