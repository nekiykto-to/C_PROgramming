CC = gcc
# -fsanitize=address может немного замедлять программу -> убрать его в конце
CFLAGS = -Wall -Wextra -g -fsanitize=address -I.
SRC = main.c map/map.c enemies/enemies.c
OUT = main

build:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run: build
	./$(OUT)
