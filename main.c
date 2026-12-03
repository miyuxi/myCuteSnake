#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

typedef enum { up, down, left, right } Dir;

typedef struct Node {
        int r, c;
        struct Node* next;
} Node;

typedef struct {
        Node* front;
        Node* rear;
        int len;
} LinkQueue;

typedef struct {
        Dir dir;
        char head;
        char tail;
        int point;
        int flag;
        LinkQueue queue;
} Pc;

typedef struct {
        int rows, cols;
        int have_food;
} World;

void snake_move(Pc* pc, World* world, int food_r, int food_c);
int check_ps(World* world, int y, int x);
void draw_snake(Pc* pc);
void draw_box(World* world);
void rand_food(World* world, int* r, int* c);

// int rows, cols;

int main() {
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
        World world = {.have_food = 0};

        getmaxyx(stdscr, world.rows, world.cols);

        pc.queue.front = (Node*)malloc(sizeof(Node));
        pc.queue.rear = pc.queue.front;
        pc.queue.len = 1;
        pc.queue.front->r = 5;
        pc.queue.front->c = 5;
        pc.queue.front->next = NULL;

        int food_r = 10, food_c = 10;
        int is_stop = 0;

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
                        snake_move(&pc, &world, food_r, food_c);
                        clear();
                        draw_box(&world);
                        draw_snake(&pc);
                        if (!world.have_food) {
                                rand_food(&world, &food_r, &food_c);
                                world.have_food = 1;
                        }
                        mvaddch(food_r, food_c, '!');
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
                                        pc->flag = 0;
                                }
                                q = q->next;
                        }
                        free(q->next);
                        pc->queue.rear = q;
                        pc->queue.rear->next = NULL;
                }
        } else {
                pc->flag = 0;
        }
}

int check_ps(World* world, int y, int x) {
        if (y < 1 || x < 1 || y > world->rows - 2 || x > world->cols - 2) {
                return 0;
        }
        return 1;
}

void draw_snake(Pc* pc) {
        Node* q = pc->queue.front;
        int cnt = 1;
        while (q != NULL) {
                if (cnt) {
                        mvaddch(q->r, q->c, pc->head);
                        cnt = 0;
                } else {
                        mvaddch(q->r, q->c, pc->tail);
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

void rand_food(World* world, int* r, int* c) {
        *r = rand() % (world->rows - 2) + 1;
        *c = rand() % (world->cols - 2) + 1;
}
