#ifndef MAP_H
#define MAP_H

#define MAP_WIDTH 80
#define MAP_HEIGHT 21

#define MOUNTAIN_C '%'
#define FOREST_C 'T'
#define GRASS_C ':'
#define CLEAR_C '.'
#define CRAG_C '='
#define WATER_C '~'
#define PATH_C '#'
#define MART_C 'M'
#define CENTER_C 'C'

#define NPC_MIN 4
#define NPC_MAX 10

#define GRASS_CHC 0.4
#define GRASS_MOUNTAIN 0.2
#define GRASS_MOUNTAIN_MAX 1
#define GRASS_LAKE 0.3
#define GRASS_LAKE_MAX 1
#define FOREST_CHC 0.2
#define FOREST_MOUNTAIN 0
#define FOREST_MOUNTAIN_MAX 0
#define FOREST_LAKE 0.4
#define FOREST_LAKE_MAX 1
#define CRAG_CHC 0.2
#define CRAG_MOUNTAIN 0.7
#define CRAG_MOUNTAIN_MAX 2
#define CRAG_LAKE 0.1
#define CRAG_LAKE_MAX 1
#define SEA_CHC 0.1
#define SEA_MOUNTAIN 0.2
#define SEA_MOUNTAIN_MAX 1

struct Tile {
  char type;
  struct Character * character;
};

class Map {
public:
  struct Tile arr[MAP_WIDTH][MAP_HEIGHT];
  int n, s, e, w;
  int pcTurn;
  Character * npcs[NPC_MAX + 1];
};

#endif
