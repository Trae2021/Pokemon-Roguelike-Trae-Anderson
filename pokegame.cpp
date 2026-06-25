#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <unistd.h>
#include <ncurses.h>

#include "minmax.cpp"
#include "heap.h"
#include "map.h" 
#include "character.h"

#include "pc.h"
#include "data.cpp"
#include "pokemon.cpp"
#include "cost.cpp"
#include "terrain.cpp"
 
#define KEY_ESC 27

#define ENCOUNTER_CHANCE 10

int rival[MAP_WIDTH][MAP_HEIGHT];
int hiker[MAP_WIDTH][MAP_HEIGHT];
int worldX = WORLD_HEIGHT/2;
int worldY = WORLD_WIDTH/2;
Map * world[WORLD_WIDTH][WORLD_HEIGHT] = {0};
 
int NUM_POKEBALLS;
int NUM_POTIONS;
int NUM_REVIVES;

void printGame(Map * map) {
  int i, j;
  char c;
  for (i = 0; i < MAP_HEIGHT; i++) {
    for (j = 0; j < MAP_WIDTH; j++) {
      if (PC.x == j && PC.y == i) {
	mvaddch(2*i + 1, 2*j, PLAYER_C);
      } else if (map->arr[j][i].character) {
	mvaddch(2*i + 1, 2*j, map->arr[j][i].character->type);
      } else {
	c = map->arr[j][i].type;
	if (c == GRASS_C || c == CLEAR_C) {
	  attron(COLOR_PAIR(COLOR_GREEN));
	  mvaddch(2*i + 1, 2*j, c);
	  attroff(COLOR_PAIR(COLOR_GREEN));
	} else if (c == CRAG_C) {
	  attron(COLOR_PAIR(COLOR_YELLOW));
	  mvaddch(2*i + 1, 2*j, c);
	  attroff(COLOR_PAIR(COLOR_YELLOW));
	} else if (c == FOREST_C) {
	  attron(COLOR_PAIR(COLOR_CYAN));
	  mvaddch(2*i + 1, 2*j, c);
	  attroff(COLOR_PAIR(COLOR_CYAN));
	} else if (c == WATER_C || c == MART_C) {
	  attron(COLOR_PAIR(COLOR_BLUE));
	  mvaddch(2*i + 1, 2*j, c);
	  attroff(COLOR_PAIR(COLOR_BLUE));
	} else if (c == MOUNTAIN_C || c == CENTER_C) {
	  attron(COLOR_PAIR(COLOR_RED));
	  mvaddch(2*i + 1, 2*j, c);
	  attroff(COLOR_PAIR(COLOR_RED));
	} else {
	  mvaddch(2*i + 1, 2*j, c);
	}
      }
    }
  }
  refresh();
}

static int next_cmp(const void *key, const void *with) {
  if ((((Character *) key)->next - ((Character *) with)->next) == 0) {
    return ((Character *) key)->num - ((Character *) with)->num;
  } else {
    return ((Character *) key)->next - ((Character *) with)->next;
  }
}

void clearOptions(WINDOW *win, int oLine) {
  int i, j;
  for (i = oLine; i < oLine + 6; i++) {
    for (j = 1; j < 59; j++) {
      mvwprintw(win, i, j, " ");
    }
  }
}

int battleBag(WINDOW * win, int oLine, char item) {
  int i;
  char input;
  while (input != KEY_ESC) {
    clearOptions(win, oLine);
    for (i = 0; PC.party[i]; i++) {
      mvwprintw(win, i + oLine, 1, "%d: %s (%d/%d)", i + 1, PC.party[i]->name, PC.party[i]->HP, PC.party[i]->HP_MAX);
    }
    wrefresh(win);
    input = getch();
    if (input == '1' || input == '2' || input == '3' || input == '4' || input == '5' || input == '6') {
      int poke = input - '1';
      if (poke > 5 || !PC.party[poke]) {continue;}
      if (item == 'p') {
	if (PC.party[poke]->HP <= 0) {
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine, 1, "A potion would have no effect on a fainted Pokemon");
	  wrefresh(win);
	  getch();
	  continue;
	} else if (PC.party[poke]->HP == PC.party[poke]->HP_MAX) {
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine, 1, "That pokemon is already at full health!");
	  wrefresh(win);
	  getch();
	  continue;
	} else {
	  clearOptions(win, oLine);
	  NUM_POTIONS--;
	  mvwprintw(win, oLine, 1, "You used a potion on %s", PC.party[poke]->name);
	  wrefresh(win);
	  getch();
	  clearOptions(win, oLine);
	  PC.party[poke]->HP = min(PC.party[poke]->HP + 20, PC.party[poke]->HP_MAX);
	  if (PC.party[poke]->HP == PC.party[poke]->HP_MAX) {
	    mvwprintw(win, oLine, 1, "%s was healed to full HP!", PC.party[poke]->name);
	  } else {
	    mvwprintw(win, oLine, 1, "%s was healed for 20 HP!", PC.party[poke]->name);
	  }
	  wrefresh(win);
	  getch();
	  return 1;
	}
      } else {
	if (PC.party[poke]->HP > 0) {
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine, 1, "A revive would have no effect on a conscious Pokemon");
	  wrefresh(win);
	  getch();
	} else {
	  clearOptions(win, oLine);
	  NUM_REVIVES--;
	  mvwprintw(win, oLine, 1, "You used a revive on %s", PC.party[poke]->name);
	  wrefresh(win);
	  getch();
	  clearOptions(win, oLine);
	  PC.party[poke]->HP = PC.party[poke]->HP_MAX/2;
	  mvwprintw(win, oLine, 1, "%s was revived to half HP!", PC.party[poke]->name);
	  wrefresh(win);
	  getch();
	  return 1;
	}
      }
    }
  }
  return 0;
}

int useMove(struct Move * move, struct Pokemon * user, struct Pokemon * target) {
  int damage;
  damage = (2 * user->level)/5 + 2;
  if (move->power < INT_MAX) {
    damage = damage * move->power;
  }
  damage = damage * (user->ATK/target->DEF);
  damage = damage/50 + 2;
  damage = damage * (rand() % 15 + 85) / 100;
  if (rand() % 255 < (user->B_SPE/2)) {
    damage = damage * 3 / 2;
  }
  if (user->type1_id == move->type_id || user->type2_id == move->type_id) {
    damage = damage * 3 / 2;
  }
  target->HP = max(0, target->HP - damage);
  return damage;
}

int printPokeStats(WINDOW *win, int x, int y, struct Pokemon * pokemon) {
  int i;
  for (i = 1; i < 59; i++) {
    mvwprintw(win, y, i, " ");
  }
  for (i = 1; i < 59; i++) {
    mvwprintw(win, y + 2, i, " ");
  }
  mvwprintw(win, y, x, "%s [%d/%d]", pokemon->name, pokemon->HP, pokemon->HP_MAX);
  mvwprintw(win, y + 1, x, "ATK DEF SPC SPD SPE");
  mvwprintw(win, y + 2, x, "%3d %3d %3d %3d %3d", pokemon->ATK, pokemon->DEF, pokemon->SPC, pokemon->SPD, pokemon->SPE);
  return 1;
}

int freeAttack(WINDOW *win, int oLine, struct Pokemon * pc, struct Pokemon *enemy, char type[]) {
  int enemyMoveNum = rand() % enemy->num_moves;
  clearOptions(win, oLine);
  mvwprintw(win, oLine, 1, "The %s %s used %s!", type, enemy->name, enemy->moves[enemyMoveNum]->name);
  if (rand() % 100 < enemy->moves[enemyMoveNum]->accuracy) {
    mvwprintw(win, oLine + 1, 1, "It dealt %d damage to the your %s!", useMove(enemy->moves[enemyMoveNum], enemy, pc), pc->name);
    if (pc->HP <= 0) {
      mvwprintw(win, oLine + 2, 1, "Your %s fainted!!", pc->name);
    }
  } else {
    mvwprintw(win, oLine + 1, 1, "The attack missed!");
  }
  wrefresh(win);
  getch();
  return 1;
}
  

int attack(WINDOW *win, int oLine, struct Pokemon * pc, struct Pokemon * enemy, int moveNum, char type[]) {
  int enemyMoveNum = rand() % enemy->num_moves;
  bool pcFirst = false;
  if (pc->moves[moveNum]->priority > enemy->moves[enemyMoveNum]->priority) {
    pcFirst = true;
  } else if (pc->moves[moveNum]->priority == enemy->moves[enemyMoveNum]->priority) {
    if (pc->SPD > enemy->SPD) {
      pcFirst = true;
    } else if (pc->SPD == enemy->SPD) {
      if (rand() % 2 == 0)  {
	pcFirst = true;
      }
    }
  }
  if (pcFirst) {
    clearOptions(win, oLine);
    mvwprintw(win, oLine, 1, "Your %s used %s!", pc->name, pc->moves[moveNum]->name);
    if (rand() % 100 < pc->moves[moveNum]->accuracy) {
      mvwprintw(win, oLine + 1, 1, "It dealt %d damage to the %s %s!", useMove(pc->moves[moveNum], pc, enemy), type, enemy->name);
      if (enemy->HP <= 0) {
	mvwprintw(win, oLine + 2, 1, "The %s %s fainted!!", type, enemy->name);
	wrefresh(win);
	getch();
	return 1;
      }
    } else {
      mvwprintw(win, oLine + 1, 1, "The attack missed!");
    }
    wrefresh(win);
    getch();
    clearOptions(win, oLine);
    mvwprintw(win, oLine, 1, "The %s %s used %s!", type, enemy->name, enemy->moves[enemyMoveNum]->name);
    if (rand() % 100 < enemy->moves[enemyMoveNum]->accuracy) {
      mvwprintw(win, oLine + 1, 1, "It dealt %d damage to the your %s!", useMove(enemy->moves[enemyMoveNum], enemy, pc), pc->name);
      if (pc->HP <= 0) {
	mvwprintw(win, oLine + 2, 1, "Your %s fainted!!", pc->name);
      }
    } else {
      mvwprintw(win, oLine + 1, 1, "The attack missed!");
    }
    wrefresh(win);
    getch();
  } else {
    clearOptions(win, oLine);
    mvwprintw(win, oLine, 1, "The %s %s used %s!", type, enemy->name, enemy->moves[enemyMoveNum]->name);
    if (rand() % 100 < enemy->moves[enemyMoveNum]->accuracy) {
      mvwprintw(win, oLine + 1, 1, "It dealt %d damage to the your %s!", useMove(enemy->moves[enemyMoveNum], enemy, pc), pc->name);
      if (pc->HP <= 0) {
	mvwprintw(win, oLine + 2, 1, "Your %s fainted!!", pc->name);
	wrefresh(win);
	getch();
	return 1;
      }
    } else {
      mvwprintw(win, oLine + 1, 1, "The attack missed!");
    }
    wrefresh(win);
    getch();
    clearOptions(win, oLine);
    mvwprintw(win, oLine, 1, "Your %s used %s!", pc->name, pc->moves[moveNum]->name);
    if (rand() % 100 < pc->moves[moveNum]->accuracy) {
      mvwprintw(win, oLine + 1, 1, "It dealt %d damage to the %s %s!", useMove(pc->moves[moveNum], pc, enemy), type, enemy->name);
      if (enemy->HP <= 0) {
	mvwprintw(win, oLine + 2, 1, "The %s %s fainted!!", type, enemy->name);
      }
    } else {
      mvwprintw(win, oLine + 1, 1, "The attack missed!");
    }
    wrefresh(win);
    getch();
  }
  return 1;
}

int replaceFainted(WINDOW * win, int oLine, int * current) {
  int i;
  int pokeSelect = 0;
  while (pokeSelect != KEY_ESC) {
    clearOptions(win, oLine);
    for (i = 0; PC.party[i]; i++) {
      mvwprintw(win, i + oLine, 1, "%d: %s (%d/%d)", i + 1, PC.party[i]->name, PC.party[i]->HP, PC.party[i]->HP_MAX);
    }
    wrefresh(win);
    pokeSelect = getch();
    if (pokeSelect == '1' || pokeSelect == '2' || pokeSelect == '3' || pokeSelect == '4' || pokeSelect == '5' || pokeSelect == '6') {
      pokeSelect = pokeSelect - '1';
      if (PC.party[pokeSelect] != NULL) {
	if (PC.party[pokeSelect]->HP <= 0) {
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine, 1, "%s cannot continue fighting!", PC.party[pokeSelect]->name);
	  wrefresh(win);
	  getch();
	  continue;
	} else {
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine, 1, "%s, come back!", PC.party[*current]->name);
	  wrefresh(win);
	  getch();
	  *current = pokeSelect;
	  printPokeStats(win, 2, 9, PC.party[*current]);
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine, 1, "%s, I choose you!", PC.party[*current]->name);
	  wrefresh(win);
	  getch();
	  return 1;
	}
      }
    }
  }
  return 1;
}

int battle(Character * enemy) {
  if (enemy->defeated) {
    mvprintw(0, 0, "%c: You've already defeated me...", enemy->type);
    return 0;
  }
  char opposing[] = "opposing";
  WINDOW *win = newwin(20, 60, 10, 40);
  box(win, 0, 0);
  mvwprintw(win, 0, 1, "Pokemon Battle");
  int line = 1;
  if (enemy->type == 'h') {mvwprintw(win, line, 30, "Hiker:");}
  if (enemy->type == 'r') {mvwprintw(win, line, 30, "Rival:");}
  if (enemy->type == 's') {mvwprintw(win, line, 30, "Sentry:");}
  if (enemy->type == 'p') {mvwprintw(win, line, 30, "Pacer:");}
  if (enemy->type == 'w') {mvwprintw(win, line, 30, "Wanderer:");}
  if (enemy->type == 'e') {mvwprintw(win, line, 30, "Explorer:");}
  if (enemy->type == 'm') {mvwprintw(win, line, 30, "Swimmer:");}
  line++;
  int i;
  int numEnemyPokemon = 0;
  for (i = 0; enemy->party[i] && i < 6; i++) {
    mvwprintw(win, line, 2*i + 30, "O ");
    numEnemyPokemon++;
  }
  while (i < 6) {
    mvwprintw(win, line, 2*i + 30, "- ");
    i++;
  }
  line++;
  int pc_poke = 6;
  int enemy_poke = 0;
  printPokeStats(win, 30, line, enemy->party[enemy_poke]);
  line = line + 4;
  mvwprintw(win, line, 2, "You :");
  line++;
  int numPCPokemon = 0;
  for (i = 0; PC.party[i] && i < 6; i++) {
    if (PC.party[i]->HP > 0) {
      pc_poke = min(pc_poke, i);
      mvwprintw(win, line, 2*numPCPokemon + 2, "O ");
      numPCPokemon++;
    }
  }
  if (pc_poke > 5) {
    return 0;
  }
  for (i = numPCPokemon; i < 6; i++) {
    mvwprintw(win, line, 2*i + 2, "- ");
  }
  line++;
  printPokeStats(win, 2, line, PC.party[pc_poke]);
  line = line + 3;
  for (i = 1; i < 59; i++) {
    mvwprintw(win, line, i, "-");
  }
  line++;
  int oLine = line;
  int input;
  while (input != KEY_ESC) {
    printPokeStats(win, 30, 3, enemy->party[enemy_poke]);
    printPokeStats(win, 2, 9, PC.party[pc_poke]);
    clearOptions(win, oLine);
    mvwprintw(win, oLine, 1, "f - fight");
    mvwprintw(win, oLine + 1, 1, "b - bag");
    mvwprintw(win, oLine + 2, 1, "r - run");
    mvwprintw(win, oLine + 3, 1, "p - pokemon");
    wrefresh(win);
    input = getch();
    if (input == 'f') {
      clearOptions(win, oLine);
      mvwprintw(win, oLine, 1, "1: %s", PC.party[pc_poke]->moves[0]->name);
      if (PC.party[pc_poke]->num_moves > 1) {mvwprintw(win, oLine + 1, 1, "2: %s", PC.party[pc_poke]->moves[1]->name);}
      wrefresh(win);
      int moveSelect = 0;
      while (moveSelect != KEY_ESC) {
	moveSelect = getch();
	if (moveSelect == '1' || (moveSelect == '2' && PC.party[pc_poke]->num_moves > 1)) {
	  attack(win, oLine, PC.party[pc_poke], enemy->party[enemy_poke], moveSelect - '1', opposing);
	  if (enemy->party[enemy_poke]->HP <= 0) {
	    mvwprintw(win, 2, (numEnemyPokemon - 1)*2 + 30, "- ");
	    numEnemyPokemon--;
	    if (numEnemyPokemon > 0) {
	      enemy_poke++;
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "The opposing trainer sends out a %s!", enemy->party[enemy_poke]->name);
	      printPokeStats(win, 30, 3, enemy->party[enemy_poke]);
	      wrefresh(win);
	      getch();
	    } else {
	      erase();
	      enemy->defeated = 1;
	      mvprintw(0, 0, "%c: Oh no! I've been defeated!", enemy->type);
	      wrefresh(win);
	      return 1;
	    }
	  }
	  if (PC.party[pc_poke]->HP <= 0) {
	    numPCPokemon--;
	    if (numPCPokemon > 0) {
	      replaceFainted(win, oLine, &pc_poke);
	    } else {
	      erase();
	      wrefresh(win);
	      return 0;
	    }
	  }
	  break;
	}
      }
    } else if (input == 'b') {
      int itemSelect = 0;
      while (itemSelect != KEY_ESC) {
	clearOptions(win, oLine);
	mvwprintw(win, oLine, 1, "1: Pokeballs (x%d)", NUM_POKEBALLS);
	mvwprintw(win, oLine + 1, 1, "2: Potions (x%d)", NUM_POTIONS);
	mvwprintw(win, oLine + 2, 1, "3: Revives (x%d)", NUM_REVIVES);
	wrefresh(win);
	itemSelect = getch();
	if (itemSelect == '1') {
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine, 1, "That, my friend, is what is known as stealing.");
	  wrefresh(win);
	  getch();
	} else if (itemSelect == '2') {
	  if (NUM_POTIONS > 0) {
	    if (battleBag(win, oLine, 'p')) {
	      freeAttack(win, oLine, PC.party[pc_poke], enemy->party[enemy_poke], opposing);
	      if (PC.party[pc_poke]->HP <= 0) {
		numPCPokemon--;
		if (numPCPokemon > 0) {
		  replaceFainted(win, oLine, &pc_poke);
		} else {
		  erase();
		  wrefresh(win);
		  return 0;
		}
	      }
	      break;
	    }
	  }
	} else if (itemSelect == '3') {
	  if (NUM_REVIVES > 0) {
	    if (battleBag(win, oLine, 'r')) {
	      freeAttack(win, oLine, PC.party[pc_poke], enemy->party[enemy_poke], opposing);
	      if (PC.party[pc_poke]->HP <= 0) {
		numPCPokemon--;
		if (numPCPokemon > 0) {
		  replaceFainted(win, oLine, &pc_poke);
		} else {
		  erase();
		  wrefresh(win);
		  return 0;
		}
	      }
	      break;
	    }
	  }
	}
      }
    } else if (input == 'r') {
      clearOptions(win, oLine);
      mvwprintw(win, oLine, 1, "You can't flee from a trainer battle!");
      wrefresh(win);
      getch();
      continue;
    } else if (input == 'p') {
      int pokeSelect = 0;
      while (pokeSelect != KEY_ESC) {
	clearOptions(win, oLine);
	for (i = 0; PC.party[i]; i++) {
	  mvwprintw(win, i + oLine, 1, "%d: %s (%d/%d)", i + 1, PC.party[i]->name, PC.party[i]->HP, PC.party[i]->HP_MAX);
	}
	wrefresh(win);
	pokeSelect = getch();
	if (pokeSelect == '1' || pokeSelect == '2' || pokeSelect == '3' || pokeSelect == '4' || pokeSelect == '5' || pokeSelect == '6') {
	  pokeSelect = pokeSelect - '1';
	  if (PC.party[pokeSelect] != NULL) {
	    if (PC.party[pokeSelect]->HP <= 0) {
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "%s cannot continue fighting!", PC.party[pokeSelect]->name);
	      wrefresh(win);
	      getch();
	      continue;
	    } else if (pokeSelect == pc_poke) {
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "%s is already in battle!", PC.party[pokeSelect]->name);
	      wrefresh(win);
	      getch();
	      continue;
	    } else {
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "%s, come back!", PC.party[pc_poke]->name);
	      wrefresh(win);
	      getch();
	      pc_poke = pokeSelect;
	      printPokeStats(win, 2, 9, PC.party[pc_poke]);
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "%s, I choose you!", PC.party[pc_poke]->name);
	      wrefresh(win);
	      getch();
	      freeAttack(win, oLine, PC.party[pc_poke], enemy->party[enemy_poke], opposing);
	      if (PC.party[pc_poke]->HP <= 0) {
		numPCPokemon--;
		if (numPCPokemon > 0) {
		  replaceFainted(win, oLine, &pc_poke);
		} else {
		  erase();
		  wrefresh(win);
		  return 0;
		}
	      }
	      break;
	    }
	  }
	}
      }
    }
  }
  return 1;
}
 
int encounter(Pokemon * pokemon) {
  char wild[] = "wild";
  WINDOW *win = newwin(20, 60, 10, 40);
  box(win, 0, 0);
  mvwprintw(win, 0, 1, "Wild Encounter");
  int line = 1;
  mvwprintw(win, line, 30, "Wild");
  line++;
  int i;
  int pc_poke = 0;
  printPokeStats(win, 30, line, pokemon);
  line = line + 5;
  mvwprintw(win, line, 2, "You :");
  line++;
  int numPCPokemon = 0;

  for (i = 0; PC.party[i] && i < 6; i++) {
    if (PC.party[i]->HP > 0) {
      pc_poke = min(pc_poke, i);
      mvwprintw(win, line, 2*numPCPokemon + 2, "O ");
      numPCPokemon++;
    }
  }
  if (pc_poke > 5) {
    return 0;
  }
  for (i = numPCPokemon; i < 6; i++) {
    mvwprintw(win, line, 2*i + 2, "- ");
  }
  line++;
  printPokeStats(win, 2, line, PC.party[pc_poke]);
  line = line + 3;
  for (i = 1; i < 59; i++) {
    mvwprintw(win, line, i, "-");
  }
  line++;
  int oLine = line;
  int input;
  while (input != KEY_ESC) {
    printPokeStats(win, 30, 2, pokemon);
    printPokeStats(win, 2, 9, PC.party[pc_poke]);
    clearOptions(win, oLine);
    mvwprintw(win, oLine, 1, "f - fight");
    mvwprintw(win, oLine + 1, 1, "b - bag");
    mvwprintw(win, oLine + 2, 1, "r - run");
    mvwprintw(win, oLine + 3, 1, "p - pokemon");
    wrefresh(win);
    input = getch();
    if (input == 'f') {
      clearOptions(win, oLine);
      mvwprintw(win, oLine, 1, "1: %s", PC.party[pc_poke]->moves[0]->name);
      if (PC.party[pc_poke]->num_moves > 1) {mvwprintw(win, oLine + 1, 1, "2: %s", PC.party[pc_poke]->moves[1]->name);}
      wrefresh(win);
      int moveSelect = 0;
      while (moveSelect != KEY_ESC) {
	moveSelect = getch();
	if (moveSelect == '1' || (moveSelect == '2' && PC.party[pc_poke]->num_moves > 1)) {
	  attack(win, oLine, PC.party[pc_poke], pokemon, moveSelect - '1', wild);
	  if (pokemon->HP <= 0) {
	    clearOptions(win, oLine);
	    mvwprintw(win, oLine, 1, "The wild %s was defeated!", pokemon->name);
	    wrefresh(win);
	    getch();
	    erase();
	    wrefresh(win);
	    free(pokemon);
	    return 1;
	  }
	  if (PC.party[pc_poke]->HP <= 0) {
	    numPCPokemon--;
	    if (numPCPokemon > 0) {
	      replaceFainted(win, oLine, &pc_poke);
	    } else {
	      erase();
	      wrefresh(win);
	      return 0;
	    }
	  }
	  break;
	}
      }
    } else if (input == 'b') {
      int itemSelect = 0;
      while (itemSelect != KEY_ESC) {
	clearOptions(win, oLine);
	mvwprintw(win, oLine, 1, "1: Pokeballs (x%d)", NUM_POKEBALLS);
	mvwprintw(win, oLine + 1, 1, "2: Potions (x%d)", NUM_POTIONS);
	mvwprintw(win, oLine + 2, 1, "3: Revives (x%d)", NUM_REVIVES);
	wrefresh(win);
	itemSelect = getch();
	if (itemSelect == '1') {
	  NUM_POKEBALLS--;
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine, 1, "You throw a pokeball at the wild %s...", pokemon->name);
	  wrefresh(win);
	  getch();
	  mvwprintw(win, oLine + 1, 1, "Congrats! You caught the wild %s!", pokemon->name);
	  wrefresh(win);
	  getch();
	  for (i = 0; i < 6; i++) {
	    if (!PC.party[i]) {
	      PC.party[i] = pokemon;
	      erase();
	      wrefresh(win);
	      return 1;
	    }
	  }
	  clearOptions(win, oLine);
	  mvwprintw(win, oLine + 1, 1, "Oh wait...You're out of space...", pokemon->name);
	  wrefresh(win);
	  getch();
	  mvwprintw(win, oLine + 1, 1, "You drop the newly caught Pokemon off at the closest pokemon shelter and continue on your way", pokemon->name);
	  wrefresh(win);
	  getch();
	  erase();
	  wrefresh(win);
	  free(pokemon);
	  return 1;
	} else if (itemSelect == '2') {
	  if (NUM_POTIONS > 0) {
	    if (battleBag(win, oLine, 'p')) {
	      freeAttack(win, oLine, PC.party[pc_poke], pokemon, wild);
	      if (PC.party[pc_poke]->HP <= 0) {
		numPCPokemon--;
		if (numPCPokemon > 0) {
		  replaceFainted(win, oLine, &pc_poke);
		} else {
		  erase();
		  wrefresh(win);
		  free(pokemon);
		  return 0;
		}
	      }
	      break;
	    }
	  }
	} else if (itemSelect == '3') {
	  if (NUM_REVIVES > 0) {
	    if (battleBag(win, oLine, 'r')) {
	      freeAttack(win, oLine, PC.party[pc_poke], pokemon, wild);
	      if (PC.party[pc_poke]->HP <= 0) {
		numPCPokemon--;
		if (numPCPokemon > 0) {
		  replaceFainted(win, oLine, &pc_poke);
		} else {
		  erase();
		  wrefresh(win);
		  free(pokemon);
		  return 0;
		}
	      }
	      break;
	    }
	  }
	}
      }
    } else if (input == 'r') {
      clearOptions(win, oLine);
      mvwprintw(win, oLine, 1, "You fled from the wild %s!", pokemon->name);
      wrefresh(win);
      getch();
      erase();
      wrefresh(win);
      free(pokemon);
      return 1;
    } else if (input == 'p') {
      int pokeSelect = 0;
      while (pokeSelect != KEY_ESC) {
	clearOptions(win, oLine);
	for (i = 0; PC.party[i]; i++) {
	  mvwprintw(win, i + oLine, 1, "%d: %s (%d/%d)", i + 1, PC.party[i]->name, PC.party[i]->HP, PC.party[i]->HP_MAX);
	}
	wrefresh(win);
	pokeSelect = getch();
	if (pokeSelect == '1' || pokeSelect == '2' || pokeSelect == '3' || pokeSelect == '4' || pokeSelect == '5' || pokeSelect == '6') {
	  pokeSelect = pokeSelect - '1';
	  if (PC.party[pokeSelect] != NULL) {
	    if (PC.party[pokeSelect]->HP <= 0) {
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "%s cannot continue fighting!", PC.party[pokeSelect]->name);
	      wrefresh(win);
	      getch();
	      continue;
	    } else if (pokeSelect == pc_poke) {
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "%s is already in battle!", PC.party[pokeSelect]->name);
	      wrefresh(win);
	      getch();
	      continue;
	    } else {
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "%s, come back!", PC.party[pc_poke]->name);
	      wrefresh(win);
	      getch();
	      pc_poke = pokeSelect;
	      printPokeStats(win, 2, 9, PC.party[pc_poke]);
	      clearOptions(win, oLine);
	      mvwprintw(win, oLine, 1, "%s, I choose you!", PC.party[pc_poke]->name);
	      wrefresh(win);
	      getch();
	      freeAttack(win, oLine, PC.party[pc_poke], pokemon, wild);
	      if (PC.party[pc_poke]->HP <= 0) {
		numPCPokemon--;
		if (numPCPokemon > 0) {
		  replaceFainted(win, oLine, &pc_poke);
		} else {
		  erase();
		  wrefresh(win);
		  free(pokemon);
		  return 0;
		}
	      }
	      break;
	    }
	  }
	}
      }
    }
  }
  return 1;
}
 
int move_char(Map * map, Character * chr) {
  char type = chr->type;
  int x = chr->x;
  int y = chr->y;
  int min, newX, newY;
  int i, j;
  int tie, breaker;
  char terrain;
  newX = x;
  newY = y;
  switch (type) {
  case HIKER_C:
    if (chr->defeated) {
      break;
    }
    min = INT_MAX;
    for (i = -1; i < 2; i++) {
      for (j = -1; j < 2; j++) {
	if (x + i > 0 && x + i < MAP_WIDTH - 1 && y + j > 0 && y + j < MAP_HEIGHT - 1 && ((map->arr[x + i][y + j].character == NULL) || map->arr[x + i][y + j].character == &PC)) {
	  if (hiker[x + i][y + j] < min) {
	    min = hiker[x + i][y + j];
	    newX = x + i;
	    newY = y + j;
	    tie = 1;
	  } else if (hiker[x + i][y + j] == min && min < INT_MAX) {
	    tie++;
	    breaker = rand() % tie;
	    if (breaker == 0) {
	      min = hiker[x + i][y + j];
	      newX = x + i;
	      newY = y + j;
	    }
	  }
	}
      }
    }
    break;
  case RIVAL_C:
    if (chr->defeated) {
      break;
    }
    min = INT_MAX;
    for (i = -1; i < 2; i++) {
      for (j = -1; j < 2; j++) {
	if (x + i > 0 && x + i < MAP_WIDTH - 1 && y + j > 0 && y + j < MAP_HEIGHT - 1 && ((map->arr[x + i][y + j].character == NULL) || map->arr[x + i][y + j].character == &PC)) {
	  if (rival[x + i][y + j] < min) {
	    min = rival[x + i][y + j];
	    newX = x + i;
	    newY = y + j;
	    tie = 1;
	  } else if (rival[x + i][y + j] == min && min < INT_MAX) {
	    tie++;
	    breaker = rand() % tie;
	    if (breaker == 0) {
	      min = rival[x + i][y + j];
	      newX = x + i;
	      newY = y + j;
	    }
	  }
	}
      }
    }
    break;
  case PACER_C:
    while (chr->dirX == 0 && chr->dirY == 0) {
      chr->dirX = rand() % 3 - 1;
      chr->dirY = rand() % 3 - 1;
    }
    if ((x + chr->dirX < 1) || (x + chr->dirX > MAP_WIDTH - 2) || (y + chr->dirY < 1) || (y + chr->dirY > MAP_HEIGHT - 2)
	||  (rival[x + chr->dirX][y + chr->dirY] >= INT_MAX) || ((map->arr[x + chr->dirX][y + chr->dirY].character != NULL) && (map->arr[x + chr->dirX][y + chr->dirY].character != &PC))) {
      chr->dirX = 0 - chr->dirX;
      chr->dirY = 0 - chr->dirY;
    }
    newX = x + chr->dirX;
    newY = y + chr->dirY;
    break;
  case WANDERER_C:
    terrain = map->arr[x][y].type;
    while ((chr->dirX == 0 && chr->dirY == 0) || (map->arr[x + chr->dirX][y + chr->dirY].type != terrain)
	   || ((map->arr[x + chr->dirX][y + chr->dirY].character != NULL) && (map->arr[x + chr->dirX][y + chr->dirY].character != &PC))) {
      chr->dirX = rand() % 3 - 1;
      chr->dirY = rand() % 3 - 1;
    }
    newX = x + chr->dirX;
    newY = y + chr->dirY;
    break;
  case SENTRY_C:
    //stays the same
    break;
  case EXPLORER_C:
    while ((x + chr->dirX < 1) || (x + chr->dirX > MAP_WIDTH - 2) || (y + chr->dirY < 1) || (y + chr->dirY > MAP_HEIGHT - 2)
	   ||  (rival[x + chr->dirX][y + chr->dirY] >= INT_MAX) || (chr->dirX == 0 && chr->dirY == 0)
	   || ((map->arr[x + chr->dirX][y + chr->dirY].character != NULL) && (map->arr[x + chr->dirX][y + chr->dirY].character != &PC))) {
      chr->dirX = rand() % 3 - 1;
      chr->dirY = rand() % 3 - 1;
    }
    newX = x + chr->dirX;
    newY = y + chr->dirY;
    break;
  case SWIMMER_C:
    while ((chr->dirX == 0 && chr->dirY == 0) || (map->arr[x + chr->dirX][y + chr->dirY].type != WATER_C)
	   || ((map->arr[x + chr->dirX][y + chr->dirY].character != NULL) && (map->arr[x + chr->dirX][y + chr->dirY].character != &PC))) {
      chr->dirX = rand() % 3 - 1;
      chr->dirY = rand() % 3 - 1;
    }
    newX = x + chr->dirX;
    newY = y + chr->dirY;
    break;
  }
  if (newX == PC.x && newY == PC.y) {
    battle(chr);
  } else {
    map->arr[chr->x][chr->y].character = NULL;
    chr->x = newX;
    chr->y = newY;
    map->arr[newX][newY].character = chr;
  }
  return 1;
}

int next_init(Map * map) {
  int i;
  for (i = 0; map->npcs[i]; i++) {
    map->npcs[i]->next = 0;
  }
  return 1;
}

int travel(Map * world[WORLD_WIDTH][WORLD_HEIGHT], int x, int y) {
  if (world[x][y] == NULL) {
    world[x][y] = (Map *) malloc(sizeof (Map));
    int i, j;
    for (i = 0; i < MAP_HEIGHT; i++) {
      for (j = 0; j < MAP_WIDTH; j++) {
	world[x][y]->arr[j][i].character = NULL;
      }
    }
    world[x][y]->arr[PC.x][PC.y].character = &PC;
    makeTerrain(world[x][y]->arr, world, x, y);
    placeTrainers(world[x][y], abs(x - WORLD_WIDTH/2) + abs(y - WORLD_HEIGHT/2));
    PC.next = 0;
    next_init(world[x][y]);
  } else {
    PC.next = world[x][y]->pcTurn;
  }
  return 1;
}
 
int step(heap_t h, Map * map) {
  int i;
  static Character *c;
  //clear any messages
  for (i = 0; i < MAP_WIDTH*2; i++) {
    mvaddch(0, i, ' ');
  }
  //random encounters
  if (map->arr[PC.x][PC.y].type == GRASS_C || map->arr[PC.x][PC.y].type == MOUNTAIN_C || map->arr[PC.x][PC.y].type == WATER_C || map->arr[PC.x][PC.y].type == FOREST_C || map->arr[PC.x][PC.y].type == CRAG_C) {
    if(rand() % 100 < ENCOUNTER_CHANCE) {
      encounter(makePokemon(abs(worldX - WORLD_WIDTH/2) + abs(worldY - WORLD_HEIGHT/2), map->arr[PC.x][PC.y].type));
    }
  }
  //continue
  heap_init(&h, next_cmp, NULL);
  PC.hn = heap_insert(&h, &PC);
  for (i = 0; map->npcs[i]; i++) {
    map->npcs[i]->hn = heap_insert(&h, map->npcs[i]);
  }
  while ((c = (Character *)heap_remove_min(&h))) {
    if (c->type == PLAYER_C) {
      PC.next = PC.next + getCost(map, PLAYER_C, PC.x, PC.y);
      c->hn = heap_insert(&h, c);
      printf("\n");
      break;
    }
    map->npcs[c->num]->next = map->npcs[c->num]->next + getCost(map, c->type, c->x, c->y);
    c->hn = heap_insert(&h, c);
    move_char(map, c);
  }
  heap_delete(&h);
  return 1;
}

int movePC(Map * map, int x, int y) {
  if(getCost(map, PLAYER_C, PC.x + x, PC.y + y) >= INT_MAX) {
    return 0;
  }
  if(map->arr[PC.x + x][PC.y + y].character) {
    //BATTLE!
    battle(map->arr[PC.x + x][PC.y + y].character);
    return 0;
  }
  map->arr[PC.x][PC.y].character = NULL;
  if(PC.x + x >= MAP_WIDTH - 1) {
    if (PC.x + x < MAP_WIDTH && map->arr[PC.x + x][PC.y + y].type != PATH_C) {
      return 0;
    }
    map->pcTurn = PC.next;
    worldX++;
    PC.x = 1;
    PC.y = map->e;
    travel(world, worldX, worldY);
    return 1;
  }
  if(PC.x + x <= 0) {
    if (PC.x + x > -1 && map->arr[PC.x + x][PC.y + y].type != PATH_C) {
      return 0;
    }
    map->pcTurn = PC.next;
    worldX--;
    PC.x = MAP_WIDTH - 2;
    PC.y = map->w;
    travel(world, worldX, worldY);
    return 1;
  }
  if (PC.y + y >= MAP_HEIGHT - 1) {
    if (PC.y + y < MAP_HEIGHT && map->arr[PC.x + x][PC.y + y].type != PATH_C) {
      return 0;
    }
    map->pcTurn = PC.next;
    worldY++;
    PC.x = map->s;
    PC.y = 1;
    travel(world, worldX, worldY);
    return 1;
  }
  if (PC.y + y <= 0) {
    if (PC.y + y > 0 && map->arr[PC.x + x][PC.y + y].type != PATH_C) {
      return 0;
    }
    map->pcTurn = PC.next;
    worldY--;
    PC.x = map->n;
    PC.y = MAP_HEIGHT - 2;
    travel(world, worldX, worldY);
    return 1;
  }
  PC.x = PC.x + x;
  PC.y = PC.y + y;
  map->arr[PC.x][PC.y].character = &PC;
  return 1;
}

int trainerList(Map * map) {
  WINDOW *win = newwin(NPC_MAX, 30, 1, 2*MAP_WIDTH);
  box(win, 0, 0);
  mvwprintw(win, 0, 1, "Trainer List");
  int i;
  for (i = 0; map->npcs[i]; i++) {
    int hor = map->npcs[i]->x - PC.x;
    int ver = map->npcs[i]->y - PC.y;
    if (hor > 0) {
      if (ver > 0) {
	mvwprintw(win, i+1, 1, "%c - %d South and %d East", map->npcs[i]->type, ver, hor);
      } else if (ver < 0) {
	mvwprintw(win, i+1, 1, "%c - %d North and %d East", map->npcs[i]->type, -ver, hor);
      } else {
	mvwprintw(win, i+1, 1, "%c - %d East", map->npcs[i]->type, hor);
      }
    } else if (hor < 0) {
      if (ver > 0) {
	mvwprintw(win, i+1, 1, "%c - %d South and %d West", map->npcs[i]->type, ver, -hor);
      } else if (ver < 0) {
	mvwprintw(win, i+1, 1, "%c - %d North and %d West", map->npcs[i]->type, -ver, -hor);
      } else {
	mvwprintw(win, i+1, 1, "%c - %d West", map->npcs[i]->type, -hor);
      }
    } else {
      if (ver > 0) {
	mvwprintw(win, i+1, 1, "%c - %d South", map->npcs[i]->type, ver);
      } else {
	mvwprintw(win, i+1, 1, "%c - %d North", map->npcs[i]->type, -ver);
      }
    }
  }
  wrefresh(win);
  char input;
  while (input != KEY_ESC) {
    input = getch();
  }
  erase();
  wrefresh(win);
  return 1;
}

int enterCenter() {
  WINDOW *win = newwin(NPC_MAX, 30, 1, 2*MAP_WIDTH);
  box(win, 0, 0);
  mvwprintw(win, 0, 1, "Pokemon Center");
  mvwprintw(win, 1, 1, "Here, let me see your");
  mvwprintw(win, 2, 1, "Pokemon for a moment...");
  wrefresh(win);
  usleep(500000);
  mvwprintw(win, 4, 13, ".");
  wrefresh(win);
  usleep(500000);
  mvwprintw(win, 4, 15, ".");
  wrefresh(win);
  usleep(500000);
  mvwprintw(win, 4, 17, ".");
  wrefresh(win);
  usleep(500000);
  int i;
  for (i = 0; PC.party[i] && i < 6; i++) {
    PC.party[i]->HP = PC.party[i]->HP_MAX;
  }
  mvwprintw(win, 6, 1, "There you are!");
  mvwprintw(win, 7, 1, "All healed up!");
  wrefresh(win);
  char input;
  while (input != ',' && input != '<') {
    input = getch();
  }
  erase();
  wrefresh(win);
  return 1;
}
  
int enterMart() {
  WINDOW *win = newwin(NPC_MAX, 30, 1, 2*MAP_WIDTH);
  box(win, 0, 0);
  mvwprintw(win, 0, 1, "Pokemon Mart");
  mvwprintw(win, 1, 1, "Here, let me get you some");
  mvwprintw(win, 2, 1, "items from the back...");
  wrefresh(win);
  usleep(500000);
  mvwprintw(win, 4, 13, ".");
  wrefresh(win);
  usleep(500000);
  mvwprintw(win, 4, 15, ".");
  wrefresh(win);
  usleep(500000);
  mvwprintw(win, 4, 17, ".");
  wrefresh(win);
  usleep(500000);
  NUM_POTIONS = 3;
  NUM_POKEBALLS = 2;
  NUM_REVIVES = 1;
  mvwprintw(win, 6, 1, "There you are! Now you're");
  mvwprintw(win, 7, 1, "prepared for anything!");
  wrefresh(win);
  char input;
  while (input != ',' && input != '<') {
    input = getch();
  }
  erase();
  wrefresh(win);
  return 1;
}

int enter(Map * map) {
  if (map->arr[PC.x][PC.y].type == MART_C) {
    enterMart();
  } else if (map->arr[PC.x][PC.y].type == CENTER_C) {
    enterCenter();
  } else {
    return 0;
  }
  return 1;
}
 
int fly() { 
  int x = WORLD_HEIGHT;
  int y = WORLD_WIDTH;
  echo();
  noraw();
  while (x > WORLD_WIDTH/2 || x < -WORLD_WIDTH/2 || y > WORLD_HEIGHT/2 || y < -WORLD_HEIGHT/2) {
    mvprintw(0, 0, "                                       ");
    mvprintw(0, 0, "ENTER FLIGHT COORDINATES: ");
    refresh();
    scanw("%d %d", &x, &y);
  }
  mvprintw(0, 0, "                                       ");
  noecho();
  raw();
  worldX = x + WORLD_WIDTH/2;
  worldY = y + WORLD_HEIGHT/2;
  travel(world, worldX, worldY);
  world[worldX][worldY]->arr[PC.x][PC.y].character = NULL;
  do {
    PC.x = rand() % MAP_WIDTH;
    PC.y = rand() % MAP_HEIGHT;
  } while (world[worldX][worldY]->arr[PC.x][PC.y].type != PATH_C || PC.x == MAP_WIDTH - 1 || PC.y == MAP_HEIGHT - 1 || PC.x == 0 || PC.y == 0);
  return 1;
}

int bagUse(char item) {
  WINDOW *win = newwin(8, 30, 1, 2*MAP_WIDTH);
  box(win, 0, 0);
  mvwprintw(win, 0, 1, "Use on who?");
  int i;
  for (i = 0; PC.party[i]; i++) {
    mvwprintw(win, i + 1, 1, "%d: %s (%d/%d)", i + 1, PC.party[i]->name, PC.party[i]->HP, PC.party[i]->HP_MAX);
  }
  wrefresh(win);
  char input;
  while (input != KEY_ESC) {
    input = getch();
    if (input == '1' || input == '2' || input == '3' || input == '4' || input == '5' || input == '6') {
      int poke = input - '1';
      if (poke > 5 || !PC.party[poke]) {continue;}
      if (item == 'p') {
	if (PC.party[poke]->HP <= 0) {
	  mvprintw(0, 0, "A potion would have no effect on a fainted Pokemon");
	} else if (PC.party[poke]->HP == PC.party[poke]->HP_MAX) {
	  mvprintw(0, 0, "The Pokemon is already at full health!");
	} else {
	  NUM_POTIONS--;
	  PC.party[poke]->HP = min(PC.party[poke]->HP + 20, PC.party[poke]->HP_MAX);
	  if (PC.party[poke]->HP == PC.party[poke]->HP_MAX) {
	    mvprintw(0, 0, "%s was healed to full HP!", PC.party[poke]->name);
	  } else {
	    mvprintw(0, 0, "%s was healed for 20 HP!", PC.party[poke]->name);
	  }
	  return 1;
	}
      } else {
	if (PC.party[poke]->HP > 0) {
	  mvprintw(0, 0, "A revive would have no effect on a conscious Pokemon");
	} else {
	  NUM_REVIVES--;
	  PC.party[poke]->HP = PC.party[poke]->HP_MAX/2;
	  mvprintw(0, 0, "%s was revived to half HP!", PC.party[poke]->name);
	  return 1;
	}
      }
    }
  }
  return 0;
}

int bag() {
  WINDOW *win = newwin(5, 30, 1, 2*MAP_WIDTH);
  box(win, 0, 0);
  mvwprintw(win, 0, 1, "Bag");
  mvwprintw(win, 1, 1, "1: Pokeballs (x%d)", NUM_POKEBALLS);
  mvwprintw(win, 2, 1, "2: Potions (x%d)", NUM_POTIONS);
  mvwprintw(win, 3, 1, "3: Revives (x%d)", NUM_REVIVES);
  char input;
  while (input != KEY_ESC) {
    wrefresh(win);
    input = getch();
    mvprintw(0, 0, "                                                                            ");
    if (input == '1') {
      mvprintw(0, 0, "Oak's words echoed... \"There's a time and place for everything but not now!\"");
    } else if (input == '2') {
      if (NUM_POTIONS == 0) {
	mvprintw(0, 0, "You are out of potions");
      } else {
	bagUse('p');
	break;
      }
    } else if (input == '3') {
      if (NUM_REVIVES == 0) {
	mvprintw(0, 0, "You are out of revives");
      } else {
	bagUse('r');
	break;
      }
    }
  }
  erase();
  wrefresh(win);
  return 1;
}
 
int main() {
  srand(time(NULL));
  
  ESCDELAY = 100; //fixes esc key delay
  //generate starting map
  world[worldX][worldY] = (Map *) malloc(sizeof (Map));
  makeTerrain(world[worldX][worldY]->arr, world, worldX, worldY);
  placeTrainers(world[worldX][worldY], abs(worldX - WORLD_WIDTH/2) + abs(worldY - WORLD_HEIGHT/2));
  next_init(world[worldX][worldY]);
  //place PC
  PC.x = MAP_WIDTH/2;
  PC.y = MAP_WIDTH/2;
  while (world[worldX][worldY]->arr[PC.x][PC.y].type != PATH_C || PC.x == MAP_WIDTH - 1 || PC.y == MAP_HEIGHT - 1 || PC.x == 0 || PC.y == 0) {
    PC.x = rand() % MAP_WIDTH;
    PC.y = rand() % MAP_HEIGHT;
  }
  world[worldX][worldY]->arr[PC.x][PC.y].character = &PC;
  //starting items
  NUM_POKEBALLS = 2;
  NUM_POTIONS = 3;
  NUM_REVIVES = 1;
  //cost maps
  costMap(rival, world[worldX][worldY], RIVAL_C);
  //printCost(rival);
  costMap(hiker, world[worldX][worldY], HIKER_C);
  //printCost(hiker);
  heap_t h;
  //user input
  int input = 0; 
  //curses
  initscr();
  PC.type = PLAYER_C; //not sure why, but initscr overrides PC's previously defined .type
  raw();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  start_color();
  init_pair(COLOR_RED, COLOR_RED, COLOR_BLACK);
  init_pair(COLOR_GREEN, COLOR_GREEN, COLOR_BLACK);
  init_pair(COLOR_YELLOW, COLOR_YELLOW, COLOR_BLACK);
  init_pair(COLOR_BLUE, COLOR_BLUE, COLOR_BLACK);
  init_pair(COLOR_CYAN, COLOR_CYAN, COLOR_BLACK);
  PC.party[0] = getStarter();
  PC.party[1] = NULL;
  step(h, world[worldX][worldY]);
  while(input != 'q') {
    printGame(world[worldX][worldY]);
    input = getch(); 
    switch(input) {
    case KEY_HOME :
    case '7' :
    case 'y' :
      if (movePC(world[worldX][worldY], -1, -1)) {
	costMap(rival, world[worldX][worldY], RIVAL_C);
	costMap(hiker, world[worldX][worldY], HIKER_C);
	step(h, world[worldX][worldY]);
      }
      break;
    case KEY_UP :
    case '8' :
    case 'k' :
      if (movePC(world[worldX][worldY], 0, -1)) {
	costMap(rival, world[worldX][worldY], RIVAL_C);
	costMap(hiker, world[worldX][worldY], HIKER_C);
	step(h, world[worldX][worldY]);
      }
      break;
    case  KEY_PPAGE :
    case '9' :
    case 'u' :
      if (movePC(world[worldX][worldY], 1, -1)) {
	costMap(rival, world[worldX][worldY], RIVAL_C);
	costMap(hiker, world[worldX][worldY], HIKER_C);
	step(h, world[worldX][worldY]);
      }
      break;
    case KEY_LEFT :
    case '4' :
    case 'h' :
      if (movePC(world[worldX][worldY], -1, 0)) {
	costMap(rival, world[worldX][worldY], RIVAL_C);
	costMap(hiker, world[worldX][worldY], HIKER_C);
	step(h, world[worldX][worldY]);
      }
      break;
    case '5' :
    case ' ' :
      step(h, world[worldX][worldY]);
      break;
    case KEY_RIGHT :
    case '6' :
    case 'l' :
      if (movePC(world[worldX][worldY], 1, 0)) {
	costMap(rival, world[worldX][worldY], RIVAL_C);
	costMap(hiker, world[worldX][worldY], HIKER_C);
	step(h, world[worldX][worldY]);
      }
      break;
    case KEY_END:
    case '1' :
    case 'b' :
      if (movePC(world[worldX][worldY], -1, 1)) {
	costMap(rival, world[worldX][worldY], RIVAL_C);
	costMap(hiker, world[worldX][worldY], HIKER_C);
	step(h, world[worldX][worldY]);
      }
      break;
    case KEY_DOWN :
    case '2' :
    case 'j' :
      if (movePC(world[worldX][worldY], 0, 1)) {
	costMap(rival, world[worldX][worldY], RIVAL_C);
	costMap(hiker, world[worldX][worldY], HIKER_C);
	step(h, world[worldX][worldY]);
      }
      break;
    case KEY_NPAGE:
    case '3' :
    case 'n' :
      if (movePC(world[worldX][worldY], 1, 1)) {
	costMap(rival, world[worldX][worldY], RIVAL_C);
	costMap(hiker, world[worldX][worldY], HIKER_C);
	step(h, world[worldX][worldY]);
      }
      break;
    case '.' :
    case '>' :
      enter(world[worldX][worldY]);
      break;
    case 't' :
      trainerList(world[worldX][worldY]);
      break;
    case 'f' :
      fly();
      break;
    case 'B' :
      bag();
      break;
    case 'q' : break;
    default : mvprintw(0, 0, "INVALID KEY: %d                   ", input);
    }
  }
  endwin();
}
