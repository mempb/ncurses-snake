# ncurses-snake

Terminal Snake in C using ncurses.

## Gameplay
Arrow keys or WASD to move, `q` to quit.

![Gameplay](docs/gameplay.gif)

## Deps 
#### (WSL / Ubuntu)
```bash
sudo apt update
sudo apt install -y build-essential libncurses-dev
```
#### Windows (in MSYS UCRT64 terminal)
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-ncurses
```

## Build & run
#### (WSL / Ubuntu)
```bash
gcc snake.c -o snake -lncurses
./snake
```
#### Windows
```bash
# in MSYS UCRT64 terminal
cd /c/pathToSnake.c
gcc snake.c -o snake.exe -I/ucrt64/include/ncursesw -lncursesw -static -DNCURSES_STATIC

# in Windows terminal
./snake
```