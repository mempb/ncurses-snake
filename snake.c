#include <ncurses.h>

#define H 27
#define W 106

// Playfield size
#define START_Y_POS (H/2)
#define START_X_POS (W/2)

void welcomeScreen(void);

int main () {
    // Setup
    initscr();
    cbreak();
    noecho();
    curs_set(0);

    int rows, cols;
    getmaxyx(stdscr, rows, cols); // terminal size

    welcomeScreen();

    int score = 0;
    mvprintw(0, 0, "Score: %d\n", score);
    refresh();

    WINDOW *win = newwin(H+2, W+2, 1, (cols - (W+2)) / 2);
    box(win, 0, 0);

    keypad(win, TRUE);

    int curYPos = START_Y_POS;
    int curXPos = START_X_POS;

    char snake = '#';
    mvwaddch(win, curYPos, curXPos, snake);
    wrefresh(win);

    while (1)
    {
        switch (wgetch(win)) 
        {
            case KEY_UP:
                curYPos -= 1;
                break;
            case KEY_DOWN:
                curYPos += 1;
                break;
            case KEY_LEFT:
                curXPos -= 1;
                break;
            case KEY_RIGHT:
                curXPos += 1;
                break;
            case 'q':
                delwin(win);
                endwin();
                return 0;
        }
        werase(win);
        box(win, 0, 0);
        mvwaddch(win, curYPos, curXPos, snake);
        wrefresh(win);
    }

    endwin();
    return 0;
}

void welcomeScreen() {
    while (1) 
    {
        mvprintw(0, 0, "SNAKE");
        mvprintw(1, 0, "Press ENTER to begin!");
        switch(getch())
        {
            case '\n': 
            case '\r': 
            case KEY_ENTER:
                break;
        }
        return;
    }

}