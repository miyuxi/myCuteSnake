#include "game/main.h"
#include "game/draw.h"
#include "game/logic.h"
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

        int ch;
        Pc pc1;
        // Pc pc2;
        Body body1 = {'@', 'o'};
        // Body body2 = {'$', '^'};
        DirKey key1 = {'w', 's', 'a', 'd'};
        // DirKey key2 = {'i', 'k', 'j', 'l'};
        snakeInit(&pc1, 5, 5, right, body1, key1);
        // snakeInit(&pc2, 15, 15, right, body2, key2);
        World world;
        worldInit(&world, 25, 50);

        // getmaxyx(stdscr, world.rows, world.cols);

        /*** game loop ***/
        while (1) {
                timeout(100);
                ch = getch();
                switch (status) {
                case game:
                        snakeKeyBoard(&pc1, ch);
                        // snakeKeyBoard(&pc2, ch);
                        snakeMove(&pc1, &world);
                        // snakeMove(&pc2, &world);
                        erase();
                        draw_box(&world);
                        draw_snake(&pc1);
                        // draw_snake(&pc2);
                        if (!world.have_food) {
                                randFood(&world);
                                world.have_food = 1;
                        }
                        mvaddch(world.food_r, world.food_c, '!');
                        break;
                case stop:
                        erase();
                        draw_box(&world);
                        mvprintw(world.rows / 2, world.cols / 2 - 4,
                                 "point: %d", pc1.queue.len - 1);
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
                                 "point: %d", pc1.queue.len - 1);
                        mvprintw(world.rows / 2 + 1, world.cols / 2 - 8,
                                 "enter q to quit");
                        mvprintw(world.rows / 2 + 2, world.cols / 2 - 8,
                                 "enter r to restart");
                        switch (ch) {
                        case 'q':
                                status = quit;
                                break;
                        case 'r':
                                status = game;
                                freePc(&pc1);
                                snakeInit(&pc1, 5, 5, right, body1, key1);
                                randFood(&world);
                                break;
                        }
                        break;
                case quit:
                        endwin();
                        freePc(&pc1);
                        freeWorld(&world);
                        // freeQueue(&pc2);
                        return 0;
                }
                refresh();
        }
}
