#ifndef DATA_H
#define DATA_H

#include <cstdio>
#include <sys/stat.h>

const char INT_MAXX[20] = "2147483647";

struct Pokemon_C {
  int id;
  char identifier[100];
  int species_id;
  int height;
  int weight;
  int base_exp;
  int order;
  int is_default;
};

struct Move_C {
  int id;
  char identifier[100];
  int generation_id;
  int type_id;
  int power;
  int pp;
  int accuracy;
  int priority;
  int target_id;
  int damage_class_id;
  int effect_id;
  int effect_chance;
  int contest_type_id;
  int contest_effect_id;
  int super_contest_effect_id;
};

struct Pokemon_Move {
  int pokemon_id, version_group_id, move_id, pokemon_move_method_id, level, order;
};

struct Pokemon_Species {
  int id,generation_id,evolves_from_species_id,evolution_chain_id,color_id,shape_id,habitat_id,gender_rate,capture_rate,base_happiness,is_baby,hatch_counter,has_gender_differences,growth_rate_id,forms_switchable,is_legendary,is_mythical,order,conquest_order;
    char identifier[100];
};

struct Experience {
  int growth_rate_id,level,experience;
};

struct Type_Name {
  int type_id,local_language_id;
  char name[25];
};

struct Pokemon_Stat {
  int pokemon_id,stat_id,base_stat,effort;
};

struct Stat {
  int id,damage_class_id,is_battle_only,game_index;
  char identifier[25];
};

struct Pokemon_Type {
  int pokemon_id,type_id,slot;
};


struct Pokemon_C * pokemon_csv[2000];
struct Move_C * move_csv[1000];
struct Pokemon_Move * pokemon_move_csv[600000];
struct Pokemon_Species * pokemon_species_csv[1000];
struct Experience * experience_csv[750];
struct Type_Name * type_name_csv[25];
struct Pokemon_Stat * pokemon_stat_csv[7500];
struct Stat * stat_csv[8];
struct Pokemon_Type * pokemon_type_csv[2000];

char * clear(char * str) {
  int i;
  for (i = 0; str[i]; i++) {
    str[i] = '\0';
  }
  return str;
}

bool found(char * str) {
  struct stat db;
  if (stat(str, &db) == 0) {
    //printf("FOUND\n");
    return true;
  } else {
    //printf("INVALID");
    return false;
  }
}

char * findPokedex(char * str, int method) {
  if (method == 0) {
    //search /share/cs327
    char path[31] = "/share/cs327/pokedex/data/csv";
    int i;
    for (i = 0; path[i]; i++) {
      str[i] = path[i];
    }
    str[i] = '\0';
    return str;
  } else if (method == 1) {
    //search $HOME/.poke327/
    char * env = getenv("HOME");
    char path[27] = "/.poke327/pokedex/data/csv";
    int i, j;
    for (i = 0; env[i]; i++) {
      str[i] = env[i];
    }
    for (j = 0; path[j]; j++) {
      str[i+j] = path[j];
    }
    str[i+j] = '\0';
    return str;
  } else if (method == 2) {
    //search Documents
    char path[33] = "../../Documents/pokedex/data/csv";
    int i, j;
    for (i = 0; str[i]; i++) {
    }
    for (j = 0; path[j]; j++) {
      str[i+j] = path[j];
    }
    str[i+j] = '\0';
    return str;
  } else if (method == 3) {
    //search /share/cs327/pokedex
    char path[38] = "/share/cs327/pokedex/pokedex/data/csv";
    int i;
    for (i = 0; path[i]; i++) {
      str[i] = path[i];
    }
    str[i] = '\0';
    return str;
  } else if (method == 4) {
    //search $HOME/.poke327/pokedex
    char * env = getenv("HOME");
    char path[35] = "/.poke327/pokedex/pokedex/data/csv";
    int i, j;
    for (i = 0; env[i]; i++) {
      str[i] = env[i];
    }
    for (j = 0; path[j]; j++) {
      str[i+j] = path[j];
    }
    str[i+j] = '\0';
    return str;
  } else {
    //search Documents/pokedex
    char path[41] = "../../Documents/pokedex/pokedex/data/csv";
    int i, j;
    for (i = 0; str[i]; i++) {
    }
    for (j = 0; path[j]; j++) {
      str[i+j] = path[j];
    }
    str[i+j] = '\0';
    return str;
  }
}

char * findPokedex(char * str) {
  int i;
  for (i = 0; i < 6; i++) {
    clear(str);
    findPokedex(str, i);
    //printf("%s\n", str);
    if (found(str)) {
      return str;
    }
  }
  printf("/pokedex folder not found.");
  return str;
}

int getDataFile(char * str) {
  int i, j;
  char path[100];
  for (i = 0; str[i]; i++) {
    path[i] = str[i];
  }
  path[i] = '\0';
  findPokedex(str);
  for (i = 0; str[i]; i++) {
  }
  for (j = 0; path[j]; j++) {
    str[i+j] = path[j];
  }
  str[i+j] = '\0';
  return 1;
}

int fillBlanks(char arr[], int size) {
  int i, j, h;
  char hold[size];
  strcpy(hold, arr);
  j = 1;
  for (i = 1; hold[i]; i++) {
    if (hold[i] == ',' && hold[i-1] == ',') {
      for (h = 0; INT_MAXX[h]; h++) {
	arr[j] = INT_MAXX[h];
	j++;
      }
    }
    arr[j] = hold[i];
    j++;
  }
  if (hold[i - 1] == ',') {
    for (h = 0; INT_MAXX[h]; h++) {
	arr[j] = INT_MAXX[h];
	j++;
      }
  }
  return 1;
}

int getPokemon(struct Pokemon_C * arr[2000], bool print) {
  char str[1000] = "/pokemon.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Pokemon_C *) malloc(sizeof(struct Pokemon_C));
    sscanf(str, "%d,%[^,],%d,%d,%d,%d,%d,%d", &arr[i]->id, arr[i]->identifier, &arr[i]->species_id, &arr[i]->height, &arr[i]->weight, &arr[i]->base_exp, &arr[i]->order, &arr[i]->is_default);
    i++;
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  return 1;
}

int getMoves(struct Move_C * arr[1000], bool print) {
  char str[1000] = "/moves.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Move_C *) malloc(sizeof(struct Move_C));
    sscanf(str, "%d,%[^,],%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", &arr[i]->id, arr[i]->identifier, &arr[i]->generation_id, &arr[i]->type_id, &arr[i]->power, &arr[i]->pp, &arr[i]->accuracy, &arr[i]->priority, &arr[i]->target_id, &arr[i]->damage_class_id, &arr[i]->effect_id, &arr[i]->effect_chance, &arr[i]->contest_type_id, &arr[i]->contest_effect_id, &arr[i]->super_contest_effect_id);
    i++;
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  arr[i] = NULL;
  return 1;
}

int getPokemonMoves(struct Pokemon_Move * arr[600000], bool print) {
  char str[1000] = "/pokemon_moves.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Pokemon_Move *) malloc(sizeof(struct Pokemon_Move));
    sscanf(str, "%d,%d,%d,%d,%d,%d", &arr[i]->pokemon_id, &arr[i]->version_group_id, &arr[i]->move_id, &arr[i]->pokemon_move_method_id, &arr[i]->level, &arr[i]->order);
    i++;
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  arr[i] = NULL;
  return 1;
}

int getPokemonSpecies(struct Pokemon_Species * arr[1000], bool print) {
  char str[1000] = "/pokemon_species.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Pokemon_Species *) malloc(sizeof(struct Pokemon_Species));
    sscanf(str, "%d,%[^,],%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d", &arr[i]->id, arr[i]->identifier,&arr[i]->generation_id,&arr[i]->evolves_from_species_id,&arr[i]->evolution_chain_id,&arr[i]->color_id,&arr[i]->shape_id,&arr[i]->habitat_id,&arr[i]->gender_rate,&arr[i]->capture_rate,&arr[i]->base_happiness,&arr[i]->is_baby,&arr[i]->hatch_counter,&arr[i]->has_gender_differences,&arr[i]->growth_rate_id,&arr[i]->forms_switchable,&arr[i]->is_legendary,&arr[i]->is_mythical,&arr[i]->order,&arr[i]->conquest_order);
    i++;
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  arr[i] = NULL;
  return 1;
}

int getExperience(struct Experience * arr[750], bool print) {
  char str[1000] = "/experience.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Experience *) malloc(sizeof(struct Experience));
    sscanf(str, "%d,%d,%d", &arr[i]->growth_rate_id,&arr[i]->level,&arr[i]->experience);
    i++;
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  arr[i] = NULL;
  return 1;
}

int getTypeNames(struct Type_Name * arr[25], bool print) {
  char str[1000] = "/type_names.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Type_Name *) malloc(sizeof(struct Type_Name));
    sscanf(str, "%d,%d,%s", &arr[i]->type_id,&arr[i]->local_language_id,arr[i]->name);
    if(arr[i]->local_language_id == 9) {
      i++;
    } else {
      free(arr[i]);
    }
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  arr[i] = NULL;
  return 1;
}

int getPokemonStats(struct Pokemon_Stat * arr[7500], bool print) {
  char str[1000] = "/pokemon_stats.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Pokemon_Stat *) malloc(sizeof(struct Pokemon_Stat));
    sscanf(str, "%d,%d,%d,%d", &arr[i]->pokemon_id,&arr[i]->stat_id,&arr[i]->base_stat,&arr[i]->effort);
    i++;
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  arr[i] = NULL;
  return 1;
}

int getStats(struct Stat * arr[8], bool print) {
  char str[1000] = "/stats.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Stat *) malloc(sizeof(struct Stat));
    sscanf(str, "%d,%d,%[^,],%d,%d", &arr[i]->id,&arr[i]->damage_class_id,arr[i]->identifier,&arr[i]->is_battle_only,&arr[i]->game_index);
    i++;
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  arr[i] = NULL;
  return 1;
}

int getPokemonTypes(struct Pokemon_Type * arr[2000], bool print) {
  char str[1000] = "/pokemon_types.csv";
  getDataFile(str);
  FILE *f;
  f = fopen(str, "r");
  fscanf(f, "%s\n", str);
  char end = '\n';
  int i = 0;
  do {
    clear(str);
    fscanf(f, "%s", str);
    if (print) {
      printf("%s\n", str);
    }
    fillBlanks(str, 1000);
    arr[i] = (struct Pokemon_Type *) malloc(sizeof(struct Pokemon_Type));
    sscanf(str, "%d,%d,%d", &arr[i]->pokemon_id,&arr[i]->type_id,&arr[i]->slot);
    i++;
  } while (fscanf(f, "%c", &end) == 1 && end == '\n');
  arr[i] = NULL;
  return 1;
}

#endif
