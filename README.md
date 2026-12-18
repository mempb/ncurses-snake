# ncurses-snake

Terminal Snake in C using ncurses.

## Gameplay
Arrow keys or WASD to move, `q` to quit.

![Gameplay](docs/gameplay.gif)

## Deps 

**Linux:** 

```sh
# Debian Based
sudo apt update
sudo apt install -y build-essential libncurses-dev
```

**Windows:**

```sh
# in MSYS UCRT64 terminal
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-ncurses
```

## Build & run

**Linux: (WSL / Ubuntu)** 

```sh
gcc snake.c -o snake -lncurses
./snake
```

**Windows:**

```sh
# in MSYS UCRT64 terminal
cd /c/pathToSnake.c
gcc snake.c -o snake.exe -I/ucrt64/include/ncursesw -lncursesw -static -DNCURSES_STATIC

# in Windows terminal
./snake
```