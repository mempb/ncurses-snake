#include <ncurses.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

#define H 26
#define W 106
#define START_Y_POS (H/2)
#define START_X_POS (W/2)
#define PATH_LEN 4096

typedef struct {
    WINDOW *win;
    int score;
    char snake;
    int appleYPos;
    int appleXPos;
    int direction; // 1 = up, 2 = down, 3 = left, 4 = right
    int bodyY[H * W];
    int bodyX[H * W];
    int length;
    int head;
    int tail;
    int highScore;
    int lastHigh;
    char hsPath[PATH_LEN];
} Game;

void gameLoop(Game *g);
void resetGame(Game *g);
void printApple(Game *g);
bool hitsBody(Game *g, int y, int x, bool ate);
void getHighScorePath(char *out);
void createHighScoreFile(const char *path);
void loadHighScore(Game *g);
void saveHighScore(Game *g);
void welcomeScreen(void);
bool deathScreen(Game *g);

int main (void) {
    // Setup
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    srand(time(NULL));

    Game g;

    // High score
    getHighScorePath(g.hsPath);
    createHighScoreFile(g.hsPath);
    loadHighScore(&g);

    // Terminal size
    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    if (rows < H + 4 || cols < W + 2)
    {
        endwin();
        printf("Terminal too small: need %dx%d, have %dx%d\n", W + 2, H + 4, cols, rows);
        return 1;
    }

    welcomeScreen();
    g.win = newwin(H + 2, W + 2, 2, (cols - (W + 2)) / 2);
    keypad(g.win, TRUE);
    g.snake = '#';
    resetGame(&g);
    nodelay(g.win, TRUE);

    // Main game loop
    gameLoop(&g);

    // End
    delwin(g.win);
    endwin();
    return 0;
}

// Game
void gameLoop(Game *g) {
    while (1)
    {
        int newY = g->bodyY[g->head];
        int newX = g->bodyX[g->head];

        int oldDirection = g->direction;

        // Update direction
        // Only if last dir not opposite of new dir
        int key = wgetch(g->win); 
        if (key != ERR) 
        {
            switch (key) 
            {
                case KEY_UP:
                case 'w':
                    if (oldDirection != 2)
                        g->direction = 1;
                    break;
                case KEY_DOWN:
                case 's':
                    if (oldDirection != 1)
                        g->direction = 2;
                    break;
                case KEY_LEFT:
                case 'a':
                    if (oldDirection != 4)
                        g->direction = 3;
                    break;
                case KEY_RIGHT:
                case 'd':
                    if (oldDirection != 3)
                        g->direction = 4;
                    break;
                case 'q':
                    return;
            }
        }

        // Update position
        switch (g->direction) 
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

        // Border collision, body collision, and apple checking
        // If new postion != border && body, continue
        bool ateApple = (newY == g->appleYPos) && (newX == g->appleXPos);
        bool isBorder = (newY == 0) || (newY == (H + 1)) || (newX == 0) || (newX == (W + 1));
        bool isBody   = hitsBody(g, newY, newX, ateApple);

        if (!isBorder && !isBody)
        {
            // Continue
            g->head = (g->head + 1) % (H * W);
            g->bodyY[g->head] = newY;
            g->bodyX[g->head] = newX;
            mvwaddch(g->win, newY, newX, g->snake);

            // Check if snake ate apple
            if (ateApple)
            {
                // Inc. score and place new apple
                g->score ++;
                g->length ++;
                if (g->score > g->highScore)
                {
                    g->highScore = g->score;
                    saveHighScore(g);
                }
                mvprintw(0, 0, "High Score: %04d\n", g->highScore);
                mvprintw(1, 0, "Score:      %04d\n", g->score);
                refresh();
                printApple(g);
            }
            else
            {
                mvwaddch(g->win, g->bodyY[g->tail], g->bodyX[g->tail], ' ');
                g->tail = (g->tail + 1) % (H * W);
            }

            wrefresh(g->win);
        }
        else
        {
            if (deathScreen(g))
                break;
            else
                resetGame(g);
        }

        // Make vertical and horizontal speed the same
        // (rows 2x taller than columns are wide)
        if ((g->direction == 1) || (g->direction == 2))
            napms(100);
        else
            napms(50);
    }

    return;
}

// Resets game at beginning or post-death
void resetGame(Game *g) {
    werase(g->win);
    erase();

    g->score = 0;
    g->length = 1;
    g->head = g->tail = 0;
    g->lastHigh = g->highScore;

    g->bodyY[g->head] = START_Y_POS;
    g->bodyX[g->head] = START_X_POS;

    // Random start direction
    g->direction = rand() % (4 - 1 + 1) + 1; // 1 to 4

    mvprintw(0, 0, "High Score: %04d\n", g->highScore);
    mvprintw(1, 0, "Score:      %04d\n", g->score);
    refresh();

    box(g->win, 0, 0);

    mvwaddch(g->win, g->bodyY[g->head], g->bodyX[g->head], g->snake);
    printApple(g);
    wrefresh(g->win);

    return;
}

// Places an apple on a random empty cell
void printApple(Game *g) {
    char apple = '@';
    int ranY, ranX;

    // Pick again until the cell isn't on the snake
    do
    {
        ranY = rand() % H + 1;    // 1 to H
        ranX = rand() % W + 1;    // 1 to W
    } while (hitsBody(g, ranY, ranX, true));

    mvwaddch(g->win, ranY, ranX, apple);

    g->appleYPos = ranY;
    g->appleXPos = ranX;
}

// True if (y, x) lands on a body segment.
// If not eating, the tail moves away this tick, so skip it.
bool hitsBody(Game *g, int y, int x, bool ate) {
    int i;
    int count;

    if (ate) 
    {
        i = g->tail;                      // tail stays, so check it
        count = g->length;
    } 
    else 
    {
        i = (g->tail + 1) % (H * W);      // tail moves away, so skip it
        count = g->length - 1;
    }

    for (int n = 0; n < count; n++) 
    {
        if (g->bodyY[i] == y && g->bodyX[i] == x)
            return true;
        i = (i + 1) % (H * W);
    }

    return false;
}

// Builds "<binary folder>/highscore.txt" into out.
// Falls back to "highscore.txt" in the current directory on failure.
void getHighScorePath(char *out) {
    char buf[PATH_LEN - 16];              // leaves room for "highscore.txt" + '\0'

#ifdef _WIN32
    DWORD n = GetModuleFileNameA(NULL, buf, sizeof(buf));
    if (n == 0 || n == sizeof(buf))       // failed or truncated
    {
        snprintf(out, PATH_LEN, "highscore.txt");
        return;
    }
#else
    ssize_t n = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    if (n == -1 || n == (ssize_t)(sizeof(buf) - 1))   // failed or truncated
    {
        snprintf(out, PATH_LEN, "highscore.txt");
        return;
    }
    buf[n] = '\0';                        // readlink doesn't null-terminate
#endif

    // Find the last path separator
    char *slash = strrchr(buf, '/');
#ifdef _WIN32
    char *bslash = strrchr(buf, '\\');
    if (slash == NULL || (bslash != NULL && bslash > slash))
        slash = bslash;
#endif

    if (slash == NULL)
    {
        snprintf(out, PATH_LEN, "highscore.txt");
        return;
    }

    *(slash + 1) = '\0';                  // keep the folder, drop the exe name
    snprintf(out, PATH_LEN, "%shighscore.txt", buf);
}

// Creates the high score file with 0 if it doesn't exist. Leaves an existing file alone.
void createHighScoreFile(const char *path) {
    FILE *f = fopen(path, "r");
    if (f != NULL)
    {
        fclose(f);                        // already exists
        return;
    }

    f = fopen(path, "w");
    if (f == NULL)
        return;                           // can't create it (read-only folder, etc.)

    fprintf(f, "0\n");
    fclose(f);
}

// Reads the high score from file. Defaults to 0 if the file is missing or bad.
void loadHighScore(Game *g) {
    g->highScore = 0;

    FILE *f = fopen(g->hsPath, "r");
    if (f == NULL)
        return;

    if (fscanf(f, "%d", &g->highScore) != 1)
        g->highScore = 0;

    fclose(f);
}

// Writes the current high score to file.
void saveHighScore(Game *g) {
    FILE *f = fopen(g->hsPath, "w");
    if (f == NULL)
        return;

    fprintf(f, "%d\n", g->highScore);
    fclose(f);
}

void welcomeScreen(void) {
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
    erase();
    box(stdscr, 0, 0);

    while (1) 
    {
        char dead[] = "You Died :(";
        int y = (rows/2) - 3;
        int x = (cols - strlen(dead)) / 2; // Centered, accounted for text length
        attron(A_BOLD | A_STANDOUT);
        mvprintw(y, x, "%s", dead);

        char scoreText[32];
        snprintf(scoreText, sizeof(scoreText), "Score: %04d", g->score);
        y = (rows/2) - 2;
        x = (cols - (int)strlen(scoreText)) / 2;
        mvprintw(y, x, "%s", scoreText);

        char highScoreText[32];
        snprintf(highScoreText, sizeof(highScoreText), "High Score: %04d", g->highScore);
        y = (rows/2) - 1;
        x = (cols - (int)strlen(highScoreText)) / 2;
        mvprintw(y, x, "%s", highScoreText);

        if (g->score > g->lastHigh)
        {
            char newHigh[] = "!!! New High Score !!!";
            y = (rows/2) - 0;
            x = (cols - strlen(newHigh)) / 2;
            attron(A_BOLD | A_STANDOUT);
            mvprintw(y, x, "%s", newHigh);

            char proceed[] = "Press ENTER to continue, or 'q' to quit.";
            y = (rows/2) + 1;
            x = (cols - (int)strlen(proceed)) / 2;
            mvprintw(y, x, "%s", proceed);
        }
        else{
            char proceed[] = "Press ENTER to continue, or 'q' to quit.";
            y = (rows/2);
            x = (cols - (int)strlen(proceed)) / 2;
            mvprintw(y, x, "%s", proceed);
        }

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