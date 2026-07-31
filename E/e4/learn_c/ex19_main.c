#include "ex19.h"
#include "object.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern Object RoomProto;
extern Object MonsterProto;
extern Object MapProto;

int Map_init(void *self) {
  assert(self != NULL);
  Map *map = self;

  // make some rooms for a small map
  Room *hall = NEW(Room, "The great Hall");
  Room *throne = NEW(Room, "The throne room");
  Room *arena = NEW(Room, "The arena, with the minotaur");
  Room *kitchen = NEW(Room, "Kitchen, you have the knife now");
  Room *hell = NEW(Room, "The hell, with the devil");
  assert(hall != NULL && throne != NULL && arena != NULL && kitchen != NULL);
  assert(hell != NULL);

  // put the bad guy in the arena
  arena->bad_guy = NEW(Monster, "The evil minotaur");
  hell->bad_guy = NEW(Monster, "The bad devil");
  assert(arena->bad_guy != NULL);

  // setup the map rooms
  hall->north = throne;

  throne->west = arena;
  throne->east = kitchen;
  throne->south = hall;

  arena->east = throne;
  arena->west = hell;
  kitchen->west = throne;

  // start the map and the character off in the hall
  map->start = hall;
  map->location = hall;

  return 1;
}

int process_input(Map *game) {
  assert(game != NULL);
  printf("\n> ");

  char ch = getchar();
  getchar(); // eat ENTER

  int damage = rand() % 4;

  switch (ch) {
  case 'q':
  case -1:
    printf("Giving up? You suck.\n");
    return 0;
    break;

  case 'n':
    game->_(move)(game, NORTH);
    break;

  case 's':
    game->_(move)(game, SOUTH);
    break;

  case 'e':
    game->_(move)(game, EAST);
    break;

  case 'w':
    game->_(move)(game, WEST);
    break;

  case 'a':

    game->_(attack)(game, damage);
    break;
  case 'l':
    printf("You can go:\n");
    if (game->location->north)
      printf("NORTH\n");
    if (game->location->south)
      printf("SOUTH\n");
    if (game->location->east)
      printf("EAST\n");
    if (game->location->west)
      printf("WEST\n");
    break;

  default:
    printf("What?: %d\n", ch);
  }

  return 1;
}

int main(int argc, char *argv[]) {
  // simple way to setup the randomness
  srand(time(NULL));

  // make our map to work with
  Map *game = NEW(Map, "The Hall of the Minotaur.");
  assert(game != NULL);

  printf("You enter the ");
  game->location->_(describe)(game->location);

  while (process_input(game)) {
  }

  return 0;
}