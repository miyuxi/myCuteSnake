#ifndef MAIN_H
#define MAIN_H

typedef enum { dir_up, dir_down, dir_left, dir_right } Dir;

typedef enum {
        key_quit,
        key_stop,
        key_up,
        key_down,
        key_left,
        key_right,
        key_null
} Key;
typedef struct {
        int input;
        Key key;
} KeyBind;

typedef enum { game, stop, fail, quit } Status;
extern Status status;

typedef struct Node {
        int r, c;
        struct Node* next;
        struct Node* last;
} Node;

typedef struct {
        Node* front;
        Node* rear;
        int len;
} LinkQueue;

typedef struct {
        char head;
        char tail;
} Body;
typedef struct {
        Dir dir;
        Body body;
        int point;
        LinkQueue queue;
        KeyBind* keyBind;
} Pc;

typedef struct {
        int rows, cols;
        int have_food;
        int food_r, food_c;
        char** wall;
} World;

#endif
