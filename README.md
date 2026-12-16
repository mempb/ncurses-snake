# ncurses-snake

Terminal Snake in C using ncurses.

## Deps (WSL / Ubuntu)
```bash
sudo apt update
sudo apt install -y build-essential libncurses-dev
```

## Build & run
```bash
gcc snake.c -o snake -lncurses
./snake
```

Arrow keys to move, `q` to quit.