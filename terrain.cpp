#define WORLD_WIDTH 401
#define WORLD_HEIGHT 401

void placeBuilding(struct Tile arr[MAP_WIDTH][MAP_HEIGHT], char type) {
  int x, y;
    while (1) {
      x = rand() % 77 + 1;
      y = rand() % 18 + 2;
      if (arr[x][y].type != PATH_C && arr[x+1][y].type != PATH_C && arr[x][y-1].type != PATH_C && arr[x+1][y-1].type != PATH_C) {
	arr[x][y].type = type;
	arr[x+1][y].type = type;
	arr[x][y-1].type = type;
	arr[x+1][y-1].type = type;
	break;
      }
    }
    int dir;
    int i = 1;
    while (1) {
      if (x + 1 + i < MAP_WIDTH && arr[x + 1 + i][y].type == PATH_C) {
	dir = 1;
	break;
      }
      if (y + 1 + i < MAP_HEIGHT && arr[x][y + i].type == PATH_C) {
	dir = 2;
	break;
      }
      if (x - i >= 0 && arr[x - i][y].type == PATH_C) {
	dir = 3;
	break;
      }
      if (y - 1 - i >= 0 && arr[x][y - 1 - i].type == PATH_C) {
	dir = 4;
	break;
      }
      i++;
    }
    if (dir == 1) {
      i = 1;
      while(arr[x + 1 + i][y].type != PATH_C) {
	arr[x + 1 + i][y].type = PATH_C;
	i++;
      }
    } else if (dir == 2) {
      i = 1;
      while(arr[x][y + i].type != PATH_C) {
	arr[x][y + i].type = PATH_C;
	i++;
      }
    } else if (dir == 3) {
      i = 1;
      while(arr[x - i][y].type != PATH_C) {
	arr[x - i][y].type = PATH_C;
	i++;
      }
    } else {
      i = 1;
      while(arr[x][y - 1 - i].type != PATH_C) {
	arr[x][y - 1 - i].type = PATH_C;
	i++;
      }
    }
}

void fill(struct Tile arr[MAP_WIDTH][MAP_HEIGHT], int q, char type, int left, int right, int up, int down, int horSect, int verSect) {
  int i, j;
  if (q == 1) {
    for (i = 0; i < max(left, right); i++) {
      for (j = min(up, down); j < MAP_WIDTH; j++) {
	if (((j < horSect && i < left) || (j > horSect && i < right) || (j == horSect && i < min(right, left))) &&
	    ((i < verSect && j > up) || (i > verSect && j > down) || (i == verSect && j > max(up, down)))) {
	  arr[j][i].type = type;
	}
      }
    }
  }
  else if (q == 2) {
    for (i = min(left, right); i < MAP_HEIGHT; i++) {
      for (j = min(up, down); j < MAP_WIDTH; j++) {
	if (((j < horSect && i > left) || (j > horSect && i > right) || (j == horSect && i > max(right, left))) &&
	    ((i < verSect && j > up) || (i > verSect && j > down) || (i == verSect && j > max(up, down)))) {
	  arr[j][i].type = type;
	}
      }
    }
  }
  else if (q == 3) {
    for (i = min(left, right); i < MAP_HEIGHT; i++) {
      for (j = 0; j < max(up, down); j++) {
	if (((j < horSect && i > left) || (j > horSect && i > right) || (j == horSect && i > max(right, left))) &&
	    ((i < verSect && j < up) || (i > verSect && j < down) || (i == verSect && j < min(up, down)))) {
	  arr[j][i].type = type;
	}
      }
    }
  }
  else {
    for (i = 0; i < max(left, right); i++) {
      for (j = 0; j < max(up, down); j++) {
	if (((j < horSect && i < left) || (j > horSect && i < right) || (j == horSect && i < min(right, left))) &&
	    ((i < verSect && j < up) || (i > verSect && j < down) || (i == verSect && j < min(up, down)))) {
	  arr[j][i].type = type;
	}
      }
    }
  }
}

int check(struct Tile arr[MAP_WIDTH][MAP_HEIGHT], int q,  int x, int y, int left, int right, int up, int down, int horSect, int verSect) {
  if (q == 1 && x > min(up, down) && y < max(left, right)) {
    if (((x < horSect && y < left) || (x > horSect && y < right) || (x == horSect && y < min(right, left))) &&
	((y < verSect && x > up) || (y > verSect && x > down) || (y == verSect && x > max(up, down)))) {
      return 1;
    }
  }
  else if (q == 2 && x > min(up, down) && y > min(left, right)) {
    if (((x < horSect && y > left) || (x > horSect && y > right) || (x == horSect && y > max(right, left))) &&
	((y < verSect && x > up) || (y > verSect && x > down) || (y == verSect && x > max(up, down)))) {
      return 1;
    }
  }
  else if (q == 3 && x < max(up, down) && y > min(left, right)) {
    if (((x < horSect && y > left) || (x > horSect && y > right) || (x == horSect && y > max(right, left))) &&
	((y < verSect && x < up) || (y > verSect && x < down) || (y == verSect && x < min(up, down)))) {
      return 1;
    }
  }
  else if (x < max(up, down) && y < max(left, right)){
    if (((x < horSect && y < left) || (x > horSect && y < right) || (x == horSect && y < min(right, left))) &&
	((y < verSect && x < up) || (y > verSect && x < down) || (y == verSect && x < min(up, down)))) {
      return 1;
    }
  }
  return 0;
}

void place(struct Tile arr[MAP_WIDTH][MAP_HEIGHT], int q, char type, float chance, float num, int left, int right, int up, int down, int horSect, int verSect) {
  int i, j, k;
  int x1, x2, y1, y2;
  for (k = 0; k < num; k++) {
    if((float) rand() / RAND_MAX < chance) {
      while (1) {
	x1 = rand() % MAP_WIDTH;
	y1 = rand() % MAP_WIDTH;
	if (check(arr, q, x1, y1, left, right, up, down, horSect, verSect)) {
	  break;
	}
      }
      while (1) {
	x2 = rand() % MAP_WIDTH;
	y2 = rand() % MAP_WIDTH;
	if (check(arr, q, x2, y2, left, right, up, down, horSect, verSect)) {
	  break;
	}
      }
      for (i = min(x1, x2); i <= max(x1, x2); i++) {
	for (j = min(y1, y2); j <= max(y1, y2); j++) {
	  if (check(arr, q, i, j, left, right, up, down, horSect, verSect) && i < MAP_WIDTH && i >= 0 && j < MAP_HEIGHT && j >= 0) {
	    arr[i][j].type = type;
	  }
	}
      } 
    }
  }
}

void makeTerrain(struct Tile arr[MAP_WIDTH][MAP_HEIGHT], Map * world[WORLD_WIDTH][WORLD_HEIGHT], int worldX, int worldY) {
  int i, j;
  for (i = 0; i < MAP_WIDTH; i++) {
    for (j = 0; j < MAP_HEIGHT; j++) {
      arr[i][j].type = CLEAR_C;
    }
  }
  int leftY, rightY, topX, bottomX;
  if (worldX > 0 && world[worldX - 1][worldY] != NULL) {
    leftY = world[worldX - 1][worldY]->e;
  } else {leftY = rand() % (MAP_HEIGHT - 2) + 1;}
  if (worldX < WORLD_WIDTH - 1 && world[worldX + 1][worldY] != NULL) {
    rightY = world[worldX + 1][worldY]->w;
  } else {rightY = rand() % (MAP_HEIGHT - 2) + 1;}
  if (worldY > 0 && world[worldX][worldY - 1] != NULL) {
    topX = world[worldX][worldY - 1]->s;
  } else {topX = rand() % (MAP_WIDTH - 2) + 1;}
  if (worldY < WORLD_HEIGHT - 1 && world[worldX][worldY + 1] != NULL) {
    bottomX = world[worldX][worldY + 1]->n;
  } else {bottomX = rand() % (MAP_WIDTH - 2) + 1;}
  world[worldX][worldY]->w = leftY;
  world[worldX][worldY]->e = rightY;
  world[worldX][worldY]->n = topX;
  world[worldX][worldY]->s = bottomX;
  arr[0][leftY].type = PATH_C;
  arr[MAP_WIDTH - 1][rightY].type = PATH_C;
  arr[topX][0].type = PATH_C;
  arr[bottomX][MAP_HEIGHT - 1].type = PATH_C;
  int intersectY = rand() % (MAP_HEIGHT - 2) + 1;
  int intersectX = rand() % (MAP_WIDTH - 2) + 1;
  int q; //Quadrant (1 = top-right, 2 = bottom-right, 3 = bottom-left, 4 = top-left)
  for (q = 1; q <= 4; q++) {
    float key = (float) rand() / RAND_MAX;
    if (key < GRASS_CHC) {
      fill(arr, q, GRASS_C, leftY, rightY, topX, bottomX, intersectX, intersectY);
      place(arr, q, MOUNTAIN_C, GRASS_MOUNTAIN, GRASS_MOUNTAIN_MAX, leftY, rightY, topX, bottomX, intersectX, intersectY);
      place(arr, q, WATER_C, GRASS_LAKE, GRASS_LAKE_MAX, leftY, rightY, topX, bottomX, intersectX, intersectY);
    } else if (key < FOREST_CHC + GRASS_CHC) {
      fill(arr, q, FOREST_C, leftY, rightY, topX, bottomX, intersectX, intersectY);
      place(arr, q, MOUNTAIN_C, FOREST_MOUNTAIN, FOREST_MOUNTAIN_MAX, leftY, rightY, topX, bottomX, intersectX, intersectY);
      place(arr, q, WATER_C, FOREST_LAKE, FOREST_LAKE_MAX, leftY, rightY, topX, bottomX, intersectX, intersectY);
    } else if (key < CRAG_CHC + FOREST_CHC + GRASS_CHC) {
      fill(arr, q, CRAG_C, leftY, rightY, topX, bottomX, intersectX, intersectY);
      place(arr, q, MOUNTAIN_C, CRAG_MOUNTAIN, CRAG_MOUNTAIN_MAX, leftY, rightY, topX, bottomX, intersectX, intersectY);
      place(arr, q, WATER_C, CRAG_LAKE, CRAG_LAKE_MAX, leftY, rightY, topX, bottomX, intersectX, intersectY);
    } else if (key < SEA_CHC + CRAG_CHC + FOREST_CHC + GRASS_CHC) {
      fill(arr, q, WATER_C, leftY, rightY, topX, bottomX, intersectX, intersectY);
      place(arr, q, MOUNTAIN_C, SEA_MOUNTAIN, SEA_MOUNTAIN_MAX, leftY, rightY, topX, bottomX, intersectX, intersectY);
    }
  }
  for (i = 0; i < MAP_WIDTH; i++) {
    arr[i][0].type = MOUNTAIN_C;
    arr[i][MAP_HEIGHT - 1].type = MOUNTAIN_C;
  }
  for (i = 0; i < MAP_HEIGHT; i++) {
    arr[0][i].type = MOUNTAIN_C;
    arr[MAP_WIDTH - 1][i].type = MOUNTAIN_C;
  }
  //Path from left to right
  int dir;
  for (i = 0; i <= intersectX; i++) {
    arr[i][leftY].type = PATH_C;
  }
  if (leftY - rightY > 0) {dir = -1;} else {dir = 1;}
  for (i = leftY; i != rightY; i = i + dir) {
    arr[intersectX][i].type = PATH_C;
  }
  for (i = intersectX; i < MAP_WIDTH; i++) {
    arr[i][rightY].type = PATH_C;
  }
  //Path from top to bottom
  for (i = 0; i <= intersectY; i++) {
    arr[topX][i].type = PATH_C;
  }
  if (topX - bottomX > 0) {dir = -1;} else {dir = 1;}
  for (i = topX; i != bottomX; i = i + dir) {
    arr[i][intersectY].type = PATH_C;
  }
  for (i = intersectY; i < 21; i++) {
    arr[bottomX][i].type = PATH_C;
  }
  if (worldX == 0) {
    arr[0][leftY].type = MOUNTAIN_C;
  }
  if (worldX == WORLD_WIDTH - 1) {
    arr[MAP_WIDTH - 1][rightY].type = MOUNTAIN_C;
  }
  if (worldY == 0) {
    arr[topX][0].type = MOUNTAIN_C;
  }
  if (worldY == WORLD_HEIGHT - 1) {
    arr[bottomX][MAP_HEIGHT - 1].type = MOUNTAIN_C;
  }
  
  float manhatten = abs(worldX - WORLD_WIDTH/2) + abs(worldY - WORLD_HEIGHT/2);
  float building_chance = ((-45*manhatten)/200 + 50)/100;
  if ((float)rand()/RAND_MAX < building_chance) {
    placeBuilding(arr, CENTER_C);
  }
  if ((float)rand()/RAND_MAX < building_chance) {
    placeBuilding(arr, MART_C);
  }
}

int checkWater(Map * map) {
  int i, j;
  for (i = 0; i < MAP_HEIGHT; i++) {
    for (j = 0; j < MAP_WIDTH; j++) {
      if (map->arr[j][i].type == WATER_C) {return 1;}
    }
  }
  return 0;
}

char randomTrainer(int water) {
  int key = rand() % 7;
  switch(key) {
  case 0: return HIKER_C;
  case 1: return RIVAL_C;
  case 2: return PACER_C;
  case 3: return WANDERER_C;
  case 4: return SENTRY_C;
  case 5: return EXPLORER_C;
  case 6: if (water) {return SWIMMER_C;} else {return randomTrainer(water);}
  }
  return ' '; //unreachable
}

int trainerPokemon(struct Character * trainer, int d) {
  char poke_type;
  if (trainer->type == HIKER_C) {
    poke_type = MOUNTAIN_C;
  } else if (trainer->type == RIVAL_C) {
    poke_type = CRAG_C;
  } else {
    int random = rand() % 4;
    if (random == 0) {
      poke_type = GRASS_C;
    } else if (random == 1) {
      poke_type = CRAG_C;
    } else if (random == 2) {
      poke_type = WATER_C;
    } else if (random == 3) {
      poke_type = FOREST_C;
    }
  }
  int i = 0;
  int chance;
  do {
  chance = rand() % 10;
  trainer->party[i] = makePokemon(d, poke_type);
  i++;
  } while (i < 6 && chance < 6);
  if (i < 6) {trainer->party[i] = NULL;}
  return i;
}

//d is distance from center of the map
int placeTrainers(Map * map, int d) {
  int i;
  for (i = 0; i < NPC_MAX + 1; i++) {
    map->npcs[i] = NULL;
  }
  int numTrainers = NPC_MIN;
  int key;
  for (i = 0; i < NPC_MAX - NPC_MIN; i++) {
    key = rand() % (WORLD_WIDTH/2 + WORLD_HEIGHT/2);
    if (key < d) {
      numTrainers++;
    }
  }
  //printf("%d\n", numTrainers);
  int x = rand() % (MAP_WIDTH - 2) + 1;
  int y = rand() % (MAP_HEIGHT - 2) + 1;
  while ((x == PC.x && y == PC.y) || (map->arr[x][y].character) || (map->arr[x][y].type == WATER_C) || map->arr[x][y].type == MOUNTAIN_C
	 || map->arr[x][y].type == FOREST_C) {
    x = rand() % (MAP_WIDTH - 2) + 1;
    y = rand() % (MAP_HEIGHT - 2) + 1;
  }
  map->npcs[0] = (Character *) malloc(sizeof (Character));
  map->npcs[0]->type = RIVAL_C;
  map->npcs[0]->x = x;
  map->npcs[0]->y = y;
  map->npcs[0]->num = 0;
  map->npcs[0]->dirX = 0;
  map->npcs[0]->dirY = 0;
  map->npcs[0]->defeated = 0;
  trainerPokemon(map->npcs[0], d);
  map->arr[x][y].character = map->npcs[0];
  x = rand() % (MAP_WIDTH - 2) + 1;
  y = rand() % (MAP_HEIGHT - 2) + 1;
  while ((x == PC.x && y == PC.x) || (map->arr[x][y].character) || (map->arr[x][y].type == WATER_C)) {
    x = rand() % (MAP_WIDTH - 2) + 1;
    y = rand() % (MAP_HEIGHT - 2) + 1;
  }
  map->npcs[1] = (Character *) malloc(sizeof (Character));
  map->npcs[1]->type = HIKER_C;
  map->npcs[1]->x = x;
  map->npcs[1]->y = y;
  map->npcs[1]->num = 1;
  map->npcs[1]->dirX = 0;
  map->npcs[1]->dirY = 0;
  map->npcs[1]->defeated = 0;
  trainerPokemon(map->npcs[1], d);
  map->arr[x][y].character = map->npcs[1];
  int water = checkWater(map);
  for (i = 2; i < numTrainers; i++) {
    char type = randomTrainer(water);
    x = rand() % (MAP_WIDTH - 2) + 1;
    y = rand() % (MAP_HEIGHT - 2) + 1;
    if (type != SWIMMER_C && type != HIKER_C) {
      while ((x == PC.x && y == PC.y) || (map->arr[x][y].character) || (map->arr[x][y].type == WATER_C) || map->arr[x][y].type == MOUNTAIN_C
	     || map->arr[x][y].type == FOREST_C) {
	x = rand() % (MAP_WIDTH - 2) + 1;
	y = rand() % (MAP_HEIGHT - 2) + 1;
      }
    } else if (type == HIKER_C) {
      while ((x == PC.x && y == PC.y) || (map->arr[x][y].character) || (map->arr[x][y].type == WATER_C)) {
	x = rand() % (MAP_WIDTH - 2) + 1;
	y = rand() % (MAP_HEIGHT - 2) + 1;
      }
    } else {
      while ((x == PC.x && y == PC.y) || (map->arr[x][y].character) || (map->arr[x][y].type != WATER_C)) {
	x = rand() % (MAP_WIDTH - 2) + 1;
	y = rand() % (MAP_HEIGHT - 2) + 1;
      }
    }
    map->npcs[i] = (Character *) malloc(sizeof (Character));
    map->npcs[i]->type = type;
    map->npcs[i]->x = x;
    map->npcs[i]->y = y;
    map->npcs[i]->num = i;
    map->npcs[i]->dirX = 0;
    map->npcs[i]->dirY = 0;
    map->npcs[i]->defeated = 0;
    trainerPokemon(map->npcs[i], d);
    map->arr[x][y].character = map->npcs[i];
  }
  return 0;
}
