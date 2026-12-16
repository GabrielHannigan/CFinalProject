#ifndef CHARACTER_H
#define CHARACTER_H


typedef struct Character{
    char name[32];
    int hp;
    int maxHp;
    int attack;
}Character;

int runCombat(Character *player, Character *enemy);



#endif