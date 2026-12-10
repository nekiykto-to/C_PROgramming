#pragma once

#include "enemies/enemies.h"
#include "player/player.h"

enum map_flags {
    SPACE_FLAG,
    WALL_FLAG
};

typedef struct Point {
    int x;
    int y;
} Point;

typedef struct Chest {
    Point position;
    // ...
} Chest;

typedef struct MapChars {
    char space_char;
    char wall_char;
} MapChars;

typedef struct LevelMap {
    int width;
    int height;
    int **map;
    MapChars map_chars;
    int floor;
    Player player;
    Enemy *enemies; // указатель на первый элемент динамического массива, элементы которого - Enemy
    int enemies_count;
    Point spawn;
    Point exit;
    Chest *chests; // динамич. массив сундуков
    int chests_count;
    int kills_to_go_count;
} LevelMap;

Point generate_random_point(int width, int height);

void generate_walls(int width, int height, int **map_matrix, int v_count, int h_count);

int generate_map(LevelMap *map, int min_size, int floor, MapChars *map_chars, Player *player);

Chest *generate_chests_arr(int chests_count, int map_width, int map_height);

void show_map(LevelMap *map);

void free_map(LevelMap *map);
