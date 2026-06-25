#ifndef CHARACTER_H
#define CHARACTER_H

#define PLAYER_C '@'
#define HIKER_C 'h'
#define RIVAL_C 'r'
#define PACER_C 'p'
#define WANDERER_C 'w'
#define SENTRY_C 's'
#define EXPLORER_C 'e'
#define SWIMMER_C 'm'

class Character {
public:
  char type;
  int x, y;
  int num;
  int dirX, dirY;
  int next;
  heap_node_t *hn;
  int defeated;
  struct Pokemon * party[6];
};

#endif
