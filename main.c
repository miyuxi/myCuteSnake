#include "main.h"
#include "draw.h"
#include "logic.h"
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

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
            .flag = 1,
        };
        World world = {.have_food = 0, .food_r = 10, .food_c = 10};

        getmaxyx(stdscr, world.rows, world.cols);

        pc.queue.front = (Node*)malloc(sizeof(Node));
        pc.queue.rear = pc.queue.front;
        pc.queue.len = 1;
        pc.queue.front->r = 5;
        pc.queue.front->c = 5;
        pc.queue.front->next = NULL;

        int is_stop = 0;

        /*** game loop ***/
        while (pc.flag) {
                timeout(100);
                ch = getch();
                switch (ch) {
                case 'q':
                        pc.flag = 0;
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
                        is_stop = !is_stop;
                        break;
                default:
                        break;
                }
                if (!is_stop) {
                        snake_move(&pc, &world, world.food_r, world.food_c);
                        clear();
                        draw_box(&world);
                        draw_snake(&pc);
                        if (!world.have_food) {
                                rand_food(&world);
                                world.have_food = 1;
                        }
                        mvaddch(world.food_r, world.food_c, '!');
                }
        }

        clear();
        nodelay(stdscr, FALSE);
        draw_box(&world);
        mvprintw(world.rows / 2, world.cols / 2 - 4, "point: %d",
                 pc.queue.len - 1);
        getch();

        endwin();
        return 0;
}
