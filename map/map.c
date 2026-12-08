#include <stdio.h>
#include <stdlib.h>

#include "common.h"
#include "map/map.h"
#include "map/matrix/matrix.h"


int generate_map(LevelMap *map, int min_size, int floor, MapChars *map_chars, Player *player) {
    map->map = generate_matrix((unsigned int) height, (unsigned int) width);
    if (map->map == NULL) return 1;

    map->width = min_size * 2 + (rand() % (min_size / 5 * floor + 1));
    map->height = min_size + (rand() % (min_size / 10 * floor + 1));

    map->map_chars = map_chars;
    map->space_flag = SPACE_FLAG;
    map->wall_flag = WALL_FLAG;
    map->floor = floor;
    map->kills_to_go_count = 2 + floor;

    map->enemies_count = map->kills_to_go_count + min_size / 3 + floor;
    map->chests_count = floor;

    map->spawn
    map->exit

    map->player; // !!! <-- Player из player/player.h
    map->enemies; // !!!
    map->chests; // !!!

    return 0;

}