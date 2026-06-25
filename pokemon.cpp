#ifndef POKEMON_H
#define POKEMON_H

#define MALE 'M'
#define FEMALE 'F'

#define MAX_MOVES 2
#define NUM_POKEMON 1092
#define SHINY_CHANCE 200 //Original: 8192

int GRASS_POKE[] = {1, 3, 4, 7, 12, 14, 0};
int FOREST_POKE[] = {1, 7, 8, 12, 18, 0};
int CRAG_POKE[] = {1, 2, 4, 5, 6, 10, 13, 0};
int MOUNTAIN_POKE[] = {3, 5, 6, 8, 9, 16, 17, 0};
int WATER_POKE[] = {11, 15, 0};


struct Move {
  char name[100];
  int type_id;
  int power;
  int pp, maxPP;
  int accuracy;
  int priority;
};

struct Pokemon {
  int id, species_id;
  char name[100];
  int level;
  int B_HP, B_ATK, B_DEF, B_SPC, B_SPD, B_SPE;
  int IV_HP, IV_ATK, IV_DEF, IV_SPC, IV_SPD, IV_SPE;
  int HP_MAX, ATK, DEF, SPC, SPD, SPE;
  int HP;
  char gender;
  bool shiny;
  int type1_id, type2_id;
  char type1[25], type2[25];
  int num_moves;
  struct Move * moves[MAX_MOVES];
};

void makeMove(struct Move * move, struct Move_C * data) {
  strcpy(move->name, data->identifier);
  move->maxPP = data->pp;
  move->pp = move->maxPP;
  move->power = data->power;
  move->accuracy = data->accuracy;
  move->priority = data->priority;
  move->type_id = data->type_id;
}

void fillMoves(struct Pokemon * pokemon) {
  getPokemonMoves(pokemon_move_csv, false);
  int i;
  int move1 = 0;
  int level1 = 0;
  int move2 = 0;
  int level2 = 0;
  pokemon->num_moves = 0;
  for(i = 0; pokemon_move_csv[i]; i++) {
    if (pokemon_move_csv[i]->pokemon_id == pokemon->id && pokemon_move_csv[i]->level <= pokemon->level) {
      pokemon->num_moves = min(pokemon->num_moves + 1, 2);
      if (level2 < level1) {
	move2 = pokemon_move_csv[i]->move_id;
	level2 = pokemon_move_csv[i]->level;
      } else {
	move1 = pokemon_move_csv[i]->move_id;
	level1 = pokemon_move_csv[i]->level;
      }
    } 
  }
  for (i = 0; pokemon_move_csv[i]; i++) {
    free(pokemon_move_csv[i]);
  }
  pokemon->moves[0] = (struct Move *) malloc(sizeof(struct Move));
  pokemon->moves[1] = (struct Move *) malloc(sizeof(struct Move));
  getMoves(move_csv, false);
  for(i = 0; move_csv[i]; i++) {
    if (move1 == move_csv[i]->id) {
      makeMove(pokemon->moves[0], move_csv[i]);
    } else if (move2 == move_csv[i]->id) {
      makeMove(pokemon->moves[1], move_csv[i]);
    }
  }
  if (pokemon->num_moves == 0) {
    strcpy(pokemon->moves[0]->name, "Struggle");
    pokemon->moves[0]->maxPP = 0;
    pokemon->moves[0]->pp = 0;
    pokemon->moves[0]->power = 50;
    pokemon->moves[0]->accuracy = 100;
    pokemon->moves[0]->priority = 0;
    pokemon->moves[0]->type_id = 10001;
  }
  for (i = 0; move_csv[i]; i++) {
    free(move_csv[i]);
  }
}

int hpCalc(int base, int iv, int level) {
  return ((((base + iv) * 2 * level) / 100) + level + 5);
}

int statCalc(int base, int iv, int level) {
  return ((((base + iv) * 2 * level) / 100) + 5);
}

bool checkType(int type1, int type2, char terrain) {
  int i;
  if (terrain == GRASS_C) {
    for (i = 0; GRASS_POKE[i]; i++) {
      if (type1 == GRASS_POKE[i] || type2 == GRASS_POKE[i]) {
	return true;
      }
    }
  } else if (terrain == FOREST_C) {
    for (i = 0; FOREST_POKE[i]; i++) {
      if (type1 == FOREST_POKE[i] || type2 == FOREST_POKE[i]) {
	return true;
      }
    }
  } else if (terrain == CRAG_C) {
    for (i = 0; CRAG_POKE[i]; i++) {
      if (type1 == CRAG_POKE[i] || type2 == CRAG_POKE[i]) {
	return true;
      }
    }
  } else if (terrain == MOUNTAIN_C) {
    for (i = 0; MOUNTAIN_POKE[i]; i++) {
      if (type1 == MOUNTAIN_POKE[i] || type2 == MOUNTAIN_POKE[i]) {
	return true;
      }
    }
  } else if (terrain == WATER_C) {
    for (i = 0; WATER_POKE[i]; i++) {
      if (type1 == WATER_POKE[i] || type2 == WATER_POKE[i]) {
	return true;
      }
    }
  }
  return false;
}

struct Pokemon * makePokemon(int distance, char terrain) {
  struct Pokemon * poke = (struct Pokemon *) malloc(sizeof(struct Pokemon));
  int i;
  if (distance <= 200) {
    if (distance <= 1) {distance = 2;}
    poke->level = (rand() % (distance/2)) + 1;
  } else {
    int min = (distance - 200)/2;
    int range = 101 - min;
    poke->level = (rand() % range) + min;
  }
  do {
    getPokemon(pokemon_csv, false);
    int choice = rand() % NUM_POKEMON;
    strcpy(poke->name, pokemon_csv[choice]->identifier);
    poke->id = pokemon_csv[choice]->id;
    poke->species_id = pokemon_csv[choice]->species_id;
    for (i = 0; pokemon_csv[i]; i++) {
      free(pokemon_csv[i]);
    }
    getPokemonTypes(pokemon_type_csv, false);
    poke->type1_id = 0;
    poke->type2_id = 0;
    for (i = 0; pokemon_type_csv[i]; i++) {
      if (pokemon_type_csv[i]->pokemon_id == poke->id) {
	if (pokemon_type_csv[i]->slot == 1) {
	  poke->type1_id = pokemon_type_csv[i]->type_id;
	} else {
	  poke->type2_id = pokemon_type_csv[i]->type_id;
	}
      }
    }
    for (i = 0; pokemon_type_csv[i]; i++) {
      free(pokemon_type_csv[i]);
    }
  } while (!checkType(poke->type1_id, poke->type2_id, terrain));
  fillMoves(poke);
  poke->IV_HP = rand() % 16;
  poke->IV_ATK = rand() % 16;
  poke->IV_DEF = rand() % 16;
  poke->IV_SPC = rand() % 16;
  poke->IV_SPD = rand() % 16;
  poke->IV_SPE = rand() % 16;
  getPokemonStats(pokemon_stat_csv, false);
  for (i = 0; pokemon_stat_csv[i]; i++) {
    if (pokemon_stat_csv[i]->pokemon_id == poke->id) {
      break;
    }
  }
  poke->B_HP = pokemon_stat_csv[i]->base_stat;
  poke->B_ATK = pokemon_stat_csv[i+1]->base_stat;
  poke->B_DEF = pokemon_stat_csv[i+2]->base_stat;
  poke->B_SPC = pokemon_stat_csv[i+3]->base_stat;
  poke->B_SPD = pokemon_stat_csv[i+4]->base_stat;
  poke->B_SPE = pokemon_stat_csv[i+5]->base_stat;
  poke->HP_MAX = hpCalc(poke->B_HP, poke->IV_HP, poke->level);
  poke->HP = poke->HP_MAX;
  poke->ATK = statCalc(poke->B_ATK, poke->IV_ATK, poke->level);
  poke->DEF = statCalc(poke->B_DEF, poke->IV_DEF, poke->level);
  poke->SPC = statCalc(poke->B_SPC, poke->IV_SPC, poke->level);
  poke->SPD = statCalc(poke->B_SPD, poke->IV_SPD, poke->level);
  poke->SPE = statCalc(poke->B_SPE, poke->IV_SPE, poke->level);
  for (i = 0; pokemon_stat_csv[i]; i++) {
    free(pokemon_stat_csv[i]);
  }
  getTypeNames(type_name_csv, false);
  for (i = 0; type_name_csv[i]; i++) {
    if (type_name_csv[i]->type_id == poke->type1_id) {
      strcpy(poke->type1, type_name_csv[i]->name);
    }
    if (type_name_csv[i]->type_id == poke->type2_id) {
      strcpy(poke->type2, type_name_csv[i]->name);
    }
  }
  for (i = 0; type_name_csv[i]; i++) {
    free(type_name_csv[i]);
  }
  getPokemonSpecies(pokemon_species_csv, false);
  for (i = 0; pokemon_species_csv[i]; i++) {
    if (pokemon_species_csv[i]->id == poke->species_id) {
      break;
    }
  }
  if (pokemon_species_csv[i]->gender_rate < 0) {
    poke->gender = '-';
  } else {
    if (rand() % 8 < pokemon_species_csv[i]->gender_rate) {
      poke->gender = 'F';
    } else {
      poke->gender = 'M';
    }
  }
  for (i = 0; pokemon_species_csv[i]; i++) {
    free(pokemon_species_csv[i]);
  }
  if (rand() % SHINY_CHANCE == 0) {
    poke->shiny = true;
  } else {
    poke->shiny = false;
  }
  return poke;
}

struct Pokemon * getStarter() {
  struct Pokemon * choices[3];
  choices[0] = makePokemon(0, FOREST_C);
  choices[1] = makePokemon(0, CRAG_C);
  choices[2] = makePokemon(0, WATER_C);
  WINDOW *win = newwin(5, 30, 1, 1);
  box(win, 0, 0);
  mvwprintw(win, 0, 1, "Starter Pokemon");
  mvwprintw(win, 1, 1, "1: %s", choices[0]->name);
  mvwprintw(win, 2, 1, "2: %s", choices[1]->name);
  mvwprintw(win, 3, 1, "3: %s", choices[2]->name);
  wrefresh(win);
  char input;
  while (input != '1' && input != '2' && input != '3') {
    input = wgetch(win);
  }
  erase();
  wrefresh(win);
  return choices[(int) (input - '1')];
}

#endif
