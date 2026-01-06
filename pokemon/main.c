#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "functions.h"

int main(void) {

    srand(time(NULL));

    Type types[18];
    Move moves[486];
    Pokemon pokemon_list[1015];
    Player player1, player2;

    initialize(types, moves, pokemon_list, &player1, &player2);

    game(&player1, &player2);

    return 0;
}