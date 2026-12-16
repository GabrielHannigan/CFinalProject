#include <stdio.h>
#include "character.h"

int isCharAlive(const Character *c){
    return(c != NULL && c->hp > 0);
}

void healChar(Character *c, int amount){
    if(c == NULL || amount <= 0 || c->hp <= 0){
        return;
    }
    c->hp += amount;
    if (c->hp > c->maxHp){
        c->hp = c ->maxHp;
    }
}

int runCombat(Character *player, Character *enemy){
    if (!isCharAlive(player) || !isCharAlive(enemy)){
        return 0;
    }

    printf("\n%s appears! (HP: %d/%d, ATK: %d)\n", enemy->name, enemy->hp, enemy->maxHp, enemy->attack);

    while (isCharAlive(player) && isCharAlive(enemy)) {
        enemy->hp -= player->attack;
        if (enemy->hp < 0) {
            enemy->hp = 0;
        }
        printf("%s attacks %s for %d damage (%s HP: %d)\n", player->name, enemy->name, player->attack, enemy->name, enemy->hp);

        if (!isCharAlive(enemy)) {
            printf("%s was beat!\nand another room cleared!\n", enemy->name);
            return 1;
        }

        player->hp -= enemy->attack;
        if (player->hp < 0) {
            player->hp = 0;
        }
        printf("%s attacks %s for %d damage (%s HP: %d)\n", enemy->name, player->name, enemy->attack, player->name, player->hp);
    }

    return isCharAlive(player);
}
