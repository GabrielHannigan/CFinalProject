#include <stdio.h>

Player *CreatePlayer(Player *player){
    Player *newPlayer = (*player) malloc(sizeof(player));
    if(newPlayer == NULL){
        printf("Malloc failed for Player\n");
        return NULL;
    }
    
}