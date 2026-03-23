#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define PLAYER_SIZE 3
#define WIN_SCORE 21

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int score;
} Player;

typedef struct {
    Point pos;
    int dx, dy;
} Ball;

Player left_player = {.pos = {5, HEIGHT / 2}, .score = 0};
Player right_player = {.pos = {WIDTH - 5, HEIGHT / 2}, .score = 0};
Ball ball = {.pos = {WIDTH / 2 + 1, HEIGHT / 2}, .dx = 1, .dy = 1};

void render_field() {
    printf("                                      %d | %d\n", left_player.score, right_player.score);
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            if (col == 0 || col == WIDTH - 1 || row == 0 || row == HEIGHT - 1) {
                putchar('#');
            } else if (col == WIDTH / 2) {
                putchar('|');
            } else if (row == ball.pos.y && col == ball.pos.x) {
                putchar('*');
            } else if ((left_player.pos.x == col && abs(left_player.pos.y - row) <= PLAYER_SIZE / 2) ||
                       (right_player.pos.x == col && abs(right_player.pos.y - row) <= PLAYER_SIZE / 2)) {
                putchar('|');
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
    printf("Позиция левого игрока: (%d,%d)\n", left_player.pos.x, left_player.pos.y);
    printf("Позиция правого игрока: (%d,%d)\n", right_player.pos.x, right_player.pos.y);
    printf("Позиция мяча: (%d,%d); направление мяча: (%d,%d)\n", ball.pos.x, ball.pos.y, ball.dx, ball.dy);
}

void reset_ball() {
    ball.pos.x = WIDTH / 2;
    ball.pos.y = HEIGHT / 2;
    ball.dx *= -1;
}

void collision_check() {
    bool hit_top_bottom = false;
    bool hit_left_right = false;

    if (ball.pos.y <= 0 || ball.pos.y >= HEIGHT - 1) {
        hit_top_bottom = true;
    }

    if ((abs(ball.pos.x - left_player.pos.x) <= 1 &&
         abs(ball.pos.y - left_player.pos.y) <= PLAYER_SIZE / 2) ||
        (abs(ball.pos.x - right_player.pos.x) <= 1 &&
         abs(ball.pos.y - right_player.pos.y) <= PLAYER_SIZE / 2)) {
        hit_left_right = true;
    }

    if (hit_top_bottom && hit_left_right) {
        ball.dx *= -1;
        ball.dy *= -1;
    } else if (hit_top_bottom) {
        ball.dy *= -1;
    } else if (hit_left_right) {
        ball.dx *= -1;
    }

    if (ball.pos.x <= 0) {
        right_player.score++;
        reset_ball();
    } else if (ball.pos.x >= WIDTH - 1) {
        left_player.score++;
        reset_ball();
    }
}

int main() {
    printf("a/z для левой ракетки, k/m для правой ракетки\n");
    printf("для пропуска шага нажми пробел\n");
    printf("нажми enter для начала игры\n");

    while (left_player.score < WIN_SCORE && right_player.score < WIN_SCORE) {
        render_field();
        char input = getchar();

        switch (input) {
            case ' ':
                ball.pos.x += ball.dx;
                ball.pos.y += ball.dy;
                collision_check();
                break;
            case 'a':
                if (left_player.pos.y > 2) left_player.pos.y--;
                break;
            case 'z':
                if (left_player.pos.y < HEIGHT - 3) left_player.pos.y++;
                break;
            case 'k':
                if (right_player.pos.y > 2) right_player.pos.y--;
                break;
            case 'm':
                if (right_player.pos.y < HEIGHT - 3) right_player.pos.y++;
                break;
            default:
                continue;
        }

        ball.pos.x += ball.dx;
        ball.pos.y += ball.dy;
        collision_check();
    }
    printf("Игра закончена! Итоговый счёт: %d:%d\n", left_player.score, right_player.score);
    return 0;
}
