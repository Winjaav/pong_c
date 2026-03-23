#include <curses.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_X 80
#define MIN_X 0
#define MAX_Y 25
#define MIN_Y 0

typedef struct {
    int x, y, score;
    bool movY, movX;
} obj;

int main() {
    initscr();
    start_color();

    init_pair(1, COLOR_CYAN, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_WHITE, COLOR_BLACK);

    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(50);

    obj r2 = {MIN_X + 1, MAX_Y / 2, 0, false, false};
    obj r1 = {MAX_X - 2, MAX_Y / 2, 0, false, false};
    obj ball = {MAX_X / 2, MAX_Y / 2, 0, false, true};

    while (r1.score < 21 && r2.score < 21) {
        int input;
        while ((input = getch()) != ERR) {
            if (input == 'a' && r2.y > MIN_Y + 2) r2.y--;
            if (input == 'z' && r2.y < MAX_Y - 2) r2.y++;
            if (input == 'k' && r1.y > MIN_Y + 2) r1.y--;
            if (input == 'm' && r1.y < MAX_Y - 2) r1.y++;
            if (input == 27) break;
        }
        if (input == 27) break;

        if (ball.y <= MIN_Y + 1 || ball.y >= MAX_Y - 1) ball.movY = !ball.movY;

        if (ball.x <= MIN_X + 2) {
            if (ball.y >= r2.y - 1 && ball.y <= r2.y + 1)
                ball.movX = true;
            else if (ball.x <= MIN_X + 1) {
                r1.score++;
                ball.x = MAX_X / 2;
                ball.y = MAX_Y / 2;
            }
        }
        if (ball.x >= MAX_X - 2) {
            if (ball.y >= r1.y - 1 && ball.y <= r1.y + 1)
                ball.movX = false;
            else if (ball.x >= MAX_X - 1) {
                r2.score++;
                ball.x = MAX_X / 2;
                ball.y = MAX_Y / 2;
            }
        }

        if (ball.movX)
            ball.x++;
        else
            ball.x--;

        if (ball.movY)
            ball.y++;
        else
            ball.y--;

        clear();

        mvvline(MIN_Y, MAX_X / 2, ACS_VLINE, MAX_Y);
        mvhline(MIN_Y, MIN_X, ACS_HLINE, MAX_X);
        mvhline(MAX_Y, MIN_X, ACS_HLINE, MAX_X);

        attron(COLOR_PAIR(3));
        mvprintw(MIN_Y + 1, MAX_X / 2 - 5, " %d : %d ", r2.score, r1.score);
        attroff(COLOR_PAIR(3));

        attron(COLOR_PAIR(2));
        mvaddch(ball.y, ball.x, 'O');
        attroff(COLOR_PAIR(2));

        attron(COLOR_PAIR(1));
        for (int i = -1; i <= 1; i++) {
            mvaddch(r2.y + i, r2.x, ACS_VLINE);
            mvaddch(r1.y + i, r1.x, ACS_VLINE);
        }
        attroff(COLOR_PAIR(1));

        refresh();
    }

    endwin();

    if (r1.score >= 21)
        printf("\nWinner: RIGHT PLAYER (%d:%d)!\n", r1.score, r2.score);
    else if (r2.score >= 21)
        printf("\nWinner: LEFT PLAYER (%d:%d)!\n", r2.score, r1.score);
    else
        printf("\nGame ended.\n");

    return 0;
}
