#include <ncurses.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define H 27
#define W 106
#define START_Y_POS (H/2)
#define START_X_POS (W/2)

typedef struct {
    WINDOW *win;
    int score;
    char snake;
    int appleYPos;
    int appleXPos;
    int direction; // 1 = up, 2 = down, 3 = left, 4 = right

    // Snake length additions
    int bodyY[H * W];
    int bodyX[H * W];
    int length;
    int head;
    int tail;
} Game;

void resetGame(Game *g);
void printApple(Game *g);
void welcomeScreen(void);
bool deathScreen(Game *g);

int main () {
    // Setup
    initscr();
    cbreak();
    noecho();
    curs_set(0);

    // Terminal size
    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    Game g;

    welcomeScreen();
    g.win = newwin(H + 2, W + 2, 1, (cols - (W + 2)) / 2);
    keypad(g.win, TRUE);
    g.snake = '#';
    resetGame(&g);
    nodelay(g.win, TRUE);

    // Random start direction
    g.direction = rand() % (4 - 1 + 1) + 1; // 1 to 4

    while (1)
    {
        int newY = g.bodyY[g.head];
        int newX = g.bodyX[g.head];

        // Update direction
        int key = wgetch(g.win); 
        if (key != ERR) 
        {
            switch (key) 
            {
                case KEY_UP:
                case 'w':
                    g.direction = 1;
                    break;
                case KEY_DOWN:
                case 's':
                    g.direction = 2;
                    break;
                case KEY_LEFT:
                case 'a':
                    g.direction = 3;
                    break;
                case KEY_RIGHT:
                case 'd':
                    g.direction = 4;
                    break;
                case 'q':
                    delwin(g.win);
                    endwin();
                    return 0;
            }
        }

        // Update position
        switch (g.direction) 
        {
            case 1:
                newY -= 1;
                break;
            case 2:
                newY += 1;
                break;
            case 3:
                newX -= 1;
                break;
            case 4:
                newX += 1;
                break;
        }

        // Border collision
        if ((newY != 0) && (newY != (H + 1)) && (newX != 0) && (newX != (W + 1)))
        {
            // Continue
            g.head = (g.head + 1) % (H * W);
            g.bodyY[g.head] = newY;
            g.bodyX[g.head] = newX;
            mvwaddch(g.win, newY, newX, g.snake);

            // Check if snake ate apple
            if ((newY == g.appleYPos) && (newX == g.appleXPos))
            {
                // Inc. score and place new apple
                g.score ++;
                g.length ++;
                mvprintw(0, 0, "Score: %04d\n", g.score);
                refresh();
                printApple(&g);
                
            }
            else
            {
                mvwaddch(g.win, g.bodyY[g.tail], g.bodyX[g.tail], ' ');
                g.tail = (g.tail + 1) % (H * W);
            }
            
        }
        else
        {
            // Dead
            if (deathScreen(&g))
                break;
            else
                resetGame(&g);
        }

        // Make vertical and horizontal speed the same
        // (rows 2x taller than columns are wide)
        if ((g.direction == 1) || (g.direction == 2))
            napms(100);
        else
            napms(50);
    }
    endwin();
    return 0;
}

// Resets game at beginning or post-death
void resetGame(Game *g) {
    werase(g->win);

    g->score = 0;
    g->length = 1;
    g->head = g->tail = 0;

    g->bodyY[g->head] = START_Y_POS;
    g->bodyX[g->head] = START_X_POS;

    mvprintw(0, 0, "Score: %04d\n", g->score);
    refresh();

    box(g->win, 0, 0);

    mvwaddch(g->win, g->bodyY[g->head], g->bodyX[g->head], g->snake);
    printApple(g);
    wrefresh(g->win);

    return;
}

// Randomly print number of apples
void printApple(Game *g) {
    char apple = '@';

    int minY = 1;
    int maxY = H;
    int minX = 1;
    int maxX = W;

    int ranY = rand() % (maxY - minY + 1) + minY; // minY to maxY
    int ranX = rand() % (maxX - minX + 1) + minX; // minX to maxX
    mvwaddch(g->win, ranY, ranX, apple);

    g->appleYPos = ranY;
    g->appleXPos = ranX;

    return;
}

void welcomeScreen() {
    // Terminal size
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    box(stdscr, 0, 0);

    while (1) 
    {
        char title[] = "SNAKE";
        int y = (rows/2) - 1;
        int x = (cols - strlen(title)) / 2; // Centered, accounted for text length
        attron(A_BOLD | A_STANDOUT);
        mvprintw(y, x, "%s", title);

        char begin[] = "Press ENTER to begin!";
        y = (rows/2);
        x = (cols - strlen(begin)) / 2; // Centered, accounted for text length
        mvprintw(y, x, "%s", begin);
        attroff(A_BOLD | A_STANDOUT);

        switch(getch())
        {
            case '\n': 
            case '\r': 
            case KEY_ENTER:
                return;
        }
    }

}

bool deathScreen(Game *g) {
    // Terminal size
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    box(stdscr, 0, 0);

    while (1) 
    {
        char dead[] = "You Died :(";
        int y = (rows/2) - 2;
        int x = (cols - strlen(dead)) / 2; // Centered, accounted for text length
        attron(A_BOLD | A_STANDOUT);
        mvprintw(y, x, "%s", dead);

        char scoreText[] = "Score: ";
        y = (rows/2) - 1;
        x = (cols - strlen(scoreText) - 4) / 2;
        mvprintw(y, x, "%s%04d", scoreText, g->score);

        char proceed[] = "Press ENTER to continue, or 'q' to quit.";
        y = (rows/2);
        x = (cols - strlen(proceed) - 4) / 2;
        mvprintw(y, x, "%s", proceed);

        attroff(A_BOLD | A_STANDOUT);

        switch(getch())
        {
            case '\n': 
            case '\r': 
            case KEY_ENTER:
                return false;
            case 'q':
                return true;
        }
    }

}