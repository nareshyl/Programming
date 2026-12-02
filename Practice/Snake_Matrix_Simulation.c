
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 50
#define MAX_M 20
#define MAX_NAME 20

#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

typedef struct {
    char name[MAX_NAME];

    int row[MAX_N];
    int col[MAX_N];

    int length;
    int direction;
} Snake;

// Move one cell with boundary wrapping
void moveCell(int *r, int *c, int direction, int n) {

    if (direction == UP) {
        *r = (*r == 1) ? n : *r - 1;
    }
    else if (direction == DOWN) {
        *r = (*r == n) ? 1 : *r + 1;
    }
    else if (direction == LEFT) {
        *c = (*c == 1) ? n : *c - 1;
    }
    else if (direction == RIGHT) {
        *c = (*c == n) ? 1 : *c + 1;
    }
}

// Read and construct a snake
void createSnake(Snake *s, int hr, int hc,
                 int tr, int tc, int n) {

    int r = hr;
    int c = hc;

    s->length = 0;

    if (hr == tr) {
        s->direction = (hc > tc) ? LEFT : RIGHT;
    }
    else {
        s->direction = (hr > tr) ? UP : DOWN;
    }

    // Store every cell occupied by the snake
    while (1) {

        s->row[s->length] = r;
        s->col[s->length] = c;
        s->length++;

        if (r == tr && c == tc) {
            break;
        }

        moveCell(&r, &c, s->direction, n);

        if (s->length >= n) {
            break;
        }
    }
}

// Move the complete snake one step
void moveSnake(Snake *s, int n) {

    for (int i = 0; i < s->length; i++) {
        moveCell(&s->row[i], &s->col[i],
                 s->direction, n);
    }
}

// Check whether priest occupies a snake cell
int checkCollision(Snake *s, int pr, int pc) {

    for (int i = 0; i < s->length; i++) {

        if (s->row[i] == pr && s->col[i] == pc) {
            return 1;
        }
    }

    return 0;
}

int main(void) {

    int n, m;

    Snake snakes[MAX_M];

    scanf("%d", &n);
    scanf("%d", &m);

    if (n < 1 || n >= MAX_N || m < 0 || m >= MAX_M) {
        printf("Invalid input");
        return 0;
    }

    // Read snakes
    for (int i = 0; i < m; i++) {

        int hr, hc, tr, tc;

        scanf("%19s %d,%d %d,%d",
              snakes[i].name,
              &hr, &hc, &tr, &tc);

        createSnake(&snakes[i], hr, hc, tr, tc, n);
    }

    // Read priest entry point
    char entry[10];
    scanf("%9s", entry);

    int pr, pc;
    int priestDirection;

    int position = atoi(entry + 1);

    switch (entry[0]) {

        case 'W':
            pr = position;
            pc = 1;
            priestDirection = RIGHT;
            break;

        case 'E':
            pr = position;
            pc = n;
            priestDirection = LEFT;
            break;

        case 'N':
            pr = 1;
            pc = position;
            priestDirection = DOWN;
            break;

        case 'S':
            pr = n;
            pc = position;
            priestDirection = UP;
            break;

        default:
            printf("Invalid direction");
            return 0;
    }

    if (position < 1 || position > n) {
        printf("Invalid starting position");
        return 0;
    }

    // Check starting position
    for (int i = 0; i < m; i++) {

        if (checkCollision(&snakes[i], pr, pc)) {
            printf("%s %d,%d",
                   snakes[i].name, pr, pc);
            return 0;
        }
    }

    // Simulate priest crossing the matrix
    while (1) {

        // Move priest
        moveCell(&pr, &pc, priestDirection, n);

        // Move all snakes
        for (int i = 0; i < m; i++) {
            moveSnake(&snakes[i], n);
        }

        // Check collisions
        for (int i = 0; i < m; i++) {

            if (checkCollision(&snakes[i], pr, pc)) {

                printf("%s %d,%d",
                       snakes[i].name, pr, pc);

                return 0;
            }
        }

        // Check whether priest reached opposite boundary
        if ((priestDirection == RIGHT && pc == n) ||
            (priestDirection == LEFT && pc == 1) ||
            (priestDirection == DOWN && pr == n) ||
            (priestDirection == UP && pr == 1)) {

            printf("NIRVANA");
            return 0;
        }
    }

    return 0;
}
