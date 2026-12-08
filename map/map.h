#pragma once

#include "enemies/enemies.h"

typedef struct Point {
    int x;
    int y;
} Point;

typedef Chest {
    Point *position;
    // ...
} Chest;

typedef struct LevelMap {
    int width;
    int height;
    int **map;
    int space_flag;
    int wall_flag;
    char space_char;
    char wall_char;
    int floor;
    Player *player;
    Enemy **enemies; // указатель на первый элемент динамического массива, элементы которого - указатели на Enemy
    int enemies_count;
    Point *spawn;
    Point *exit;
    Chest **chests; // динамич. массив указателей на сундуки
} LevelMap;

LevelMap generate_map(int width, int height, int floor);

void show_map(LevelMap *map);

