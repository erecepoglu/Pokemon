#include <stdio.h>
#include "functions.h"

static void displayTeams(Player *player1, Player *player2) {
    printf("%s's team:\n", player1->name);
    for (int i = 0; i < POKEMON_PER_PLAYER; i++) {
        printf("%d. %s (HP: %.0f)\n", i + 1,
               player1->pokemons[i].name,
               player1->pokemons[i].maxHP);
    }
    

    printf("\n%s's team:\n", player2->name);
    for (int i = 0; i < POKEMON_PER_PLAYER; i++) {
        printf("%d. %s (HP: %.0f)\n", i + 1,
               player2->pokemons[i].name,
               player2->pokemons[i].maxHP);
    }
}

void displayBattleStatus(Player *player1, Player *player2) {
    Pokemon *p1Active = &player1->pokemons[player1->currentIndex];
    Pokemon *p2Active = &player2->pokemons[player2->currentIndex];

    printf("--- NEW ROUND ---\n");
    printf("%s's %s (HP: %.0f)\n", player1->name, p1Active->name, p1Active->currentHP);
    printf("%s's %s (HP: %.0f)\n\n", player2->name, p2Active->name, p2Active->currentHP);
}

int getPlayerAction(Player *player) {
    int choice;
    do {
        printf("%s, choose your action:\n", player->name);
        printf("1 - Attack\n");
        printf("2 - Change Pokemon\n");
        scanf("%d", &choice);

        if (choice != 1 && choice != 2) {
            printf("Invalid choice. Please enter 1 or 2.\n\n");
        }
    } while (choice != 1 && choice != 2);
    
    return choice;
}

int getMoveChoice(Player *player) {
    Pokemon *current = &player->pokemons[player->currentIndex];
    int choice;

    printf("Select move:\n");
    for (int i = 0; i < MOVES_PER_POKEMON; i++) {
        printf("%d - %s\n", i + 1, current->moves[i].name);
    }

    do {
        printf("Please select a move (1-4):\n");
        scanf("%d", &choice);

        if (choice < 1 || choice > MOVES_PER_POKEMON) {
            printf("Invalid move. Please select between 1 and %d.\n", MOVES_PER_POKEMON);
        }
    } while (choice < 1 || choice > MOVES_PER_POKEMON);

    return choice - 1;
}

int getSwitchChoice(Player *player) {
    int choice;
    
    // 1. Keep asking until a valid choice is made
    while (1) {
        printf("Select Pokemon to switch:\n");
        
        // Display available options
        for (int i = 0; i < POKEMON_PER_PLAYER; i++) {
            // Only show Pokemon that are alive
            if (player->pokemons[i].currentHP > 0) {
                printf("%d - %s (HP: %.0f)", i + 1, 
                       player->pokemons[i].name, 
                       player->pokemons[i].currentHP);
                
                // Mark the current one so they know they can't switch to it
                if (i == player->currentIndex) {
                    printf(" [Active]");
                }
                printf("\n");
            }
        }

        printf("Please select a Pokemon to switch:\n");
        scanf("%d", &choice);

        // 2. Validate Range (1 to 6)
        if (choice < 1 || choice > POKEMON_PER_PLAYER) {
            printf("Invalid selection. Please choose 1-6.\n\n");
            continue;
        }

        int index = choice - 1;

        // 3. Validate HP (Cannot switch to fainted Pokemon)
        if (player->pokemons[index].currentHP <= 0) {
            printf("You cannot switch to a fainted Pokemon!\n\n");
            continue;
        }

        // 4. Validate Current Pokemon (Cannot switch to itself)
        if (index == player->currentIndex) {
            printf("%s is already in battle!\n\n", player->pokemons[index].name);
            continue;
        }

        // If we get here, the choice is valid
        return index;
    }
}

static void handleFaintedPokemon(Player *player) {
    Pokemon *current = &player->pokemons[player->currentIndex];

    if (current->currentHP <= 0) {
        printf("%s's %s fainted!\n", player->name, current->name);
        updateCurrentIndex(player);
    }
}

void game(Player *player1, Player *player2) {
    printf("=== POKEMON BATTLE ===\n");
    printf("%s vs %s\n\n", player1->name, player2->name);

    displayTeams(player1, player2);
    printf("\nBattle Start!\n\n");

    while (isAlive(player1) && isAlive(player2)) {
        gameRound(player1, player2);
    }

    if (isAlive(player1)) {
        printf("\n%s wins!\n", player1->name);
    } else {
        printf("\n%s wins!\n", player2->name);
    }
}

void gameRound(Player *player1, Player *player2) {
    displayBattleStatus(player1, player2);

    // Step 1: Ask P1 for Action (Attack or Switch)
    int p1Choice = getPlayerAction(player1);
    
    // Step 2: Ask P2 for Action (Attack or Switch)
    printf("\n");
    int p2Choice = getPlayerAction(player2);

    int p1MoveIndex = -1;
    int p2MoveIndex = -1;

    // Step 3: Ask P1 for Specifics (Which Move or Which Pokemon)
    printf("\n%s's turn details:\n", player1->name);
    if (p1Choice == 1) {
        p1MoveIndex = getMoveChoice(player1);
    } else {
        int newIndex = getSwitchChoice(player1);
        player1->currentIndex = newIndex;
    }

    // Step 4: Ask P2 for Specifics (Which Move or Which Pokemon)
    printf("\n%s's turn details:\n", player2->name);
    if (p2Choice == 1) {
        p2MoveIndex = getMoveChoice(player2);
    } else {
        int newIndex = getSwitchChoice(player2);
        player2->currentIndex = newIndex;
    }

    
    applyDamage(player1, player2, p1Choice, p1MoveIndex, p2Choice, p2MoveIndex);

    handleFaintedPokemon(player1);
    handleFaintedPokemon(player2);

    printf("\n");
}

int isAlive(Player *player) {
    for (int i = 0; i < POKEMON_PER_PLAYER; i++) {
        if (player->pokemons[i].currentHP > 0) {
            return 1;
        }
    }
    return 0;
}

void updateCurrentIndex(Player *player) {
    for (int i = 0; i < POKEMON_PER_PLAYER; i++) {
        if (player->pokemons[i].currentHP > 0) {
            player->currentIndex = i;
            printf("%s sends out %s!\n", player->name, player->pokemons[i].name);
            return;
        }
    }
}