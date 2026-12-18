# ncurses-snake

Terminal Snake in C using ncurses.

## Deps 
#### (WSL / Ubuntu)
```bash
sudo apt update
sudo apt install -y build-essential libncurses-dev
```
#### Windows (in MINGW UCRT64 terminal)
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-ncurses
```

## Build & run
#### (WSL / Ubuntu)
```bash
gcc snake.c -o snake -lncurses
./snake
```
#### Windows (in MINGW UCRT64 terminal)
```bash
gcc snake.c -o snake.exe -I/ucrt64/include/ncursesw -lncursesw -static -DNCURSES_STATIC
./snake
```

## Gameplay
Arrow keys or WASD to move, `q` to quit.