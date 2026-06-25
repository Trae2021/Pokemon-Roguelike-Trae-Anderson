bool CUT = false;
bool SURF = false;
bool ROCK_CLIMB = false;

struct Cost {
  heap_node_t *hn;
  int cost;
  int x, y;
};

static int cost_cmp(const void *key, const void *with) {
  return ((struct Cost *) key)->cost - ((struct Cost *) with)->cost;
}

int checkHM() {
  int i = 0;
  CUT = false;
  ROCK_CLIMB = false;
  SURF = false;
  while (i < 6 && PC.party[i]) {
    if (PC.party[i]->type1_id == 7 || PC.party[i]->type2_id == 7 || PC.party[i]->type1_id == 12 || PC.party[i]->type1_id == 12) {
      CUT = true;
    }
    if (PC.party[i]->type1_id == 5 || PC.party[i]->type2_id == 5 || PC.party[i]->type1_id == 6 || PC.party[i]->type1_id == 6) {
      ROCK_CLIMB = true;
    }
    if (PC.party[i]->type1_id == 11 || PC.party[i]->type2_id == 11) {
      SURF = true;
    }
    i++;
  }
  return 1;
}

int getCost(Map * map, char trainer_type, int x, int y) {
  char type = map->arr[x][y].type;
  if (trainer_type == HIKER_C) {
    if (type == PATH_C) {return 10;}
    if (type == MART_C) {return 50;}
    if (type == CENTER_C) {return 50;}
    if (type == GRASS_C) {return 15;}
    if (type == CLEAR_C) {return 10;}
    if (type == MOUNTAIN_C) {return 15;}
    if (type == FOREST_C) {return 15;}
    if (type == CRAG_C) {return 10;}
    return INT_MAX;
  } else if (trainer_type == SWIMMER_C) {
    if (type == WATER_C) {return 7;}
    return INT_MAX;
  } else if (trainer_type == PLAYER_C) {
    checkHM();
    if (type == PATH_C) {return 10;}
    if (type == MART_C) {return 10;}
    if (type == CENTER_C) {return 10;}
    if (type == GRASS_C) {return 15;}
    if (type == CLEAR_C) {return 10;}
    if (type == MOUNTAIN_C) {if (ROCK_CLIMB) {return 15;} else {return INT_MAX;}} 
    if (type == FOREST_C) {if (CUT) {return 15;} else {return INT_MAX;}} 
    if (type == CRAG_C) {return 10;}
    if (type == WATER_C) {if (SURF) {return 15;} else {return INT_MAX;}} 
    return INT_MAX;
  } else {
    if (type == PATH_C) {return 10;}
    if (type == MART_C) {return 50;}
    if (type == CENTER_C) {return 50;}
    if (type == GRASS_C) {return 20;}
    if (type == CLEAR_C) {return 10;}
    if (type == CRAG_C) {return 15;}
    return INT_MAX;
  }
  return INT_MAX;
}

void printCost(int costMap[MAP_WIDTH][MAP_HEIGHT]) {
  int i, j;
  for (i = 0; i < MAP_HEIGHT; i++) {
    for (j = 0; j < MAP_WIDTH; j++) {
      if (costMap[j][i] >= INT_MAX) {
	printf("   ");
      } else if (costMap[j][i] % 100 < 10) {
	printf("0%d ", costMap[j][i] % 100);
      } else {
	printf("%d ", costMap[j][i] % 100);
      }
    }
    printf("\n");
  }
}

int costMap(int costM[MAP_WIDTH][MAP_HEIGHT], Map * map, char trainer_type) {
  static struct Cost costMap[MAP_WIDTH][MAP_HEIGHT];
  static struct Cost *p;
  static int initialized = 0;
  heap_t h;
  int i, j;

  //set the correct x and y values for each cost struct
  if (!initialized) {
    for (i = 0; i < MAP_HEIGHT; i++) {
      for (j = 0; j < MAP_WIDTH; j++) {
        costMap[j][i].x = j;
        costMap[j][i].y = i;
      }
    }
    initialized = 1;
  }
  //set all costs to INT_MAX
  for (i = 0; i < MAP_HEIGHT; i++) {
    for (j = 0; j < MAP_WIDTH; j++) {
      costMap[j][i].cost = INT_MAX;
    }
  }
  //set cost of player location to 0
  costMap[PC.x][PC.y].cost = 0;
  //initialize heap & add all nodes
  heap_init(&h, cost_cmp, NULL);
  for (i = 1; i < MAP_HEIGHT - 1; i++) {
    for (j = 1; j < MAP_WIDTH - 1; j++) {
      costMap[j][i].hn = heap_insert(&h, &costMap[j][i]);
    }
  }
  //main body
  while ((p = (struct Cost *) heap_remove_min(&h))) {
    p->hn = NULL;
    if (p->cost >= INT_MAX || getCost(map, trainer_type, p->x, p->y) >= INT_MAX) {
      continue;
    }
    if ((costMap[p->x - 1][p->y - 1].hn) && (costMap[p->x - 1][p->y - 1].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x - 1, p->y - 1) < INT_MAX)) {
      costMap[p->x - 1][p->y - 1].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x - 1][p->y - 1].hn);
    }
    if ((costMap[p->x - 1][p->y].hn) && (costMap[p->x - 1][p->y].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x - 1, p->y) < INT_MAX))  {
      costMap[p->x - 1][p->y].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x - 1][p->y].hn);
    }
    if ((costMap[p->x - 1][p->y + 1].hn) && (costMap[p->x - 1][p->y + 1].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x - 1, p->y + 1) < INT_MAX))  {
      costMap[p->x - 1][p->y + 1].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x - 1][p->y + 1].hn);
    }
    if ((costMap[p->x][p->y - 1].hn) && (costMap[p->x][p->y - 1].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x, p->y - 1) < INT_MAX))  {
      costMap[p->x][p->y - 1].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x][p->y - 1].hn);
    }
    if ((costMap[p->x][p->y].hn) && (costMap[p->x][p->y].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x, p->y) < INT_MAX))  {
      costMap[p->x][p->y].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x][p->y].hn);
    }
    if ((costMap[p->x][p->y + 1].hn) && (costMap[p->x][p->y + 1].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x, p->y + 1) < INT_MAX))  {
      costMap[p->x][p->y + 1].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x][p->y + 1].hn);
    }
    if ((costMap[p->x + 1][p->y - 1].hn) && (costMap[p->x + 1][p->y - 1].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x + 1, p->y - 1) < INT_MAX))  {
      costMap[p->x + 1][p->y - 1].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x + 1][p->y - 1].hn);
    }
    if ((costMap[p->x + 1][p->y].hn) && (costMap[p->x + 1][p->y].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x + 1, p->y) < INT_MAX))  {
      costMap[p->x + 1][p->y].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x + 1][p->y].hn);
    }
    if ((costMap[p->x + 1][p->y + 1].hn) && (costMap[p->x + 1][p->y + 1].cost > (p->cost + getCost(map, trainer_type, p->x, p->y))) &&
	(getCost(map, trainer_type, p->x + 1, p->y + 1) < INT_MAX))  {
      costMap[p->x + 1][p->y + 1].cost = p->cost + getCost(map, trainer_type, p->x, p->y);
      heap_decrease_key_no_replace(&h, costMap[p->x + 1][p->y + 1].hn);
    }
  }
  for (i = 1; i < MAP_HEIGHT - 1; i++) {
    for (j = 1; j < MAP_WIDTH - 1; j++) {
      costM[j][i] = costMap[j][i].cost;
    }
  }
  return 1;
}
