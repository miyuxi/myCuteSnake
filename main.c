#include "game/draw.h"
#include "game/logic.h"
#include "game/main.h"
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

        int ch_p;
        int ch_ai;
        Pc pc1;
        Pc pc2;
        Body body1 = {'@', 'o'};
        Body body2 = {'$', '^'};
        KeyBind key_bind1[] = {
            {'q', key_quit}, {'f', key_stop},  {'w', key_up}, {'s', key_down},
            {'a', key_left}, {'d', key_right}, {-1, key_null}};
        KeyBind key_bind2[] = {{-1, key_null}, {-1, key_null}, {-1, key_null},
                               {-1, key_null}, {-1, key_null}, {-1, key_null},
                               {-1, key_null}};
        snakeInit(&pc1, 5, 5, dir_right, body1, key_bind1);
        snakeInit(&pc2, 15, 15, dir_right, body2, key_bind2);
        World world;
        worldInit(&world, 25, 50);

        // getmaxyx(stdscr, world.rows, world.cols);

        /*** game loop ***/
        while (1) {
                timeout(100);
                ch_p = getch();
                ch_ai = aiControl(&pc2, &world);
                switch (status) {
                case game:
                        snakeKeyBoard(&pc1, switchInput(&pc1, ch_p));

                        snakeKeyBoard(&pc2, ch_ai);
                        clearWall(&world);
                        addWall(&pc1, &world);
                        addWall(&pc2, &world);
                        snakeMove(&pc1, &world);
                        snakeMove(&pc2, &world);
                        erase();
                        draw_box(&world);
                        draw_snake(&pc1);
                        draw_snake(&pc2);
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
                        if (ch_p == 'f') {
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
                        switch (ch_p) {
                        case 'q':
                                status = quit;
                                break;
                        case 'r':
                                status = game;
                                freePc(&pc1);
                                freePc(&pc2);
                                snakeInit(&pc1, 5, 5, dir_right, body1,
                                          key_bind1);
                                snakeInit(&pc2, 15, 15, dir_right, body2,
                                          key_bind2);
                                randFood(&world);
                                break;
                        }
                        break;
                case quit:
                        endwin();
                        freePc(&pc1);
                        freePc(&pc2);
                        freeWorld(&world);
                        return 0;
                }
                refresh();
        }
}
