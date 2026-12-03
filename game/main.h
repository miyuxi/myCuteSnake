#ifndef MAIN_H
#define MAIN_H

typedef enum { up, down, left, right } Dir;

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
        char up, down, left, right;
} DirKey;
typedef struct {
        Dir dir;
        Body body;
        int point;
        LinkQueue queue;
        DirKey dirKey;
} Pc;

typedef struct {
        int rows, cols;
        int have_food;
        int food_r, food_c;
        char** wall;
} World;

#endif
