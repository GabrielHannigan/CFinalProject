#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "roomManip.h"
#include "strManip.h"
#include "gameLoopStuff.h"

//define text colors
#define AC_BLACK "\x1b[30m"
#define AC_RED "\x1b[31m"
#define AC_GREEN "\x1b[32m"
#define AC_YELLOW "\x1b[33m"
#define AC_BLUE "\x1b[34m"
#define AC_MAGENTA "\x1b[35m"
#define AC_CYAN "\x1b[36m"
#define AC_WHITE "\x1b[37m"
#define AC_NORMAL "\x1b[m"


//funct to svae highscore to external list
void saveHighScores(const char *filename, const char *playerName, int roomsCleared, int dungeonSize){
    FILE *file = fopen(filename, "a");
    //catch if it fails
    if(file == NULL){
        printf("Could not open High Scores");
        return;
    }
    //print to external and close file
    fprintf(file, "%s,%d,%d\n", playerName, roomsCleared, dungeonSize);
    fclose(file);
}


//funct to print high scores
void printHighScores(const char *filename){
    FILE *file = fopen(filename, "r");
    //catch if it fails
    if (file == NULL){
        printf("\nNo High Scores\n");
        return;
    }

    //line variable and rank 
    char line[256];
    int rank = 1;


    printf("\n%sMOST ROOMS CLEARED!\n", AC_GREEN);
    //looks through file for highscore data uses comma as delimetr
    while(fgets(line, sizeof(line), file)!= NULL){
        char *name = strtok(line, ",");
        char *clearedStr = strtok(NULL, ",");
        char *totalRoomsStr = strtok(NULL, ",\n");

        if (name != NULL && clearedStr != NULL && totalRoomsStr != NULL){
            int cleared = atoi(clearedStr);
            printf("%d. %s - %d rooms cleared\n", rank++, name, cleared);
        }
    }
    //fail atch
    if (rank == 1){
        printf("No High Scores yet.\n");
    }
    fclose(file);

}

//function to prompt user to advance the room
void waitForContinue(void) {
    char buf[32];
    printf("\n%sPress Enter to move on if you dare...%s", AC_BLUE, AC_NORMAL);
    //stdin looks for new line char to move the room ahead
    fgets(buf, sizeof(buf), stdin);
}


//function to handle turn based mechanics
int promptTurnChoice(void) {
    char buf[32];
    int choice = 0;

    //while loop of move options
    while (1) {
        printf("\n%sYour turn:\n  1. Attack\n  2. Heal\n*%s ", AC_YELLOW, AC_NORMAL);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return 1;
        }
        //fail catch
        if (sscanf(buf, "%d", &choice) == 1 && (choice == 1 || choice == 2)) {
            return choice;
        }
        printf("%sInvalid choice. Enter 1 to Attack or 2 to Heal.\n", AC_RED);
    }
}

int runTurnCombat(const char *playerName, int *playerHp, int playerMaxHp, int playerAtk, int *healsLeft, const char *enemyName, int *enemyHp, int enemyAtk) {
    while (*playerHp > 0 && *enemyHp > 0) {
    printf("\n%s HP: %d/%d * Heals: %d  **  %s HP: %d\n", playerName, *playerHp, playerMaxHp, *healsLeft, enemyName, *enemyHp);

    int choice = promptTurnChoice();

        if (choice == 1) {
            *enemyHp -= playerAtk;
            printf("You attack %s for %d damage!\n", enemyName, playerAtk);
            if (*enemyHp <= 0) {
                printf("You bested %s!\n", enemyName);
                return 1;
            }
        } else {
            if (*healsLeft > 0) {
                int healAmt = 15;
                int before = *playerHp;
                *playerHp += healAmt;
                if (*playerHp > playerMaxHp) {
                    *playerHp = playerMaxHp;
                }
                (*healsLeft)--;
                printf("You heal for %d HP (%d/%d HP, %d heals left).\n",*playerHp - before, *playerHp, playerMaxHp, *healsLeft);
            } else {
                printf("%sYou ran out of heals guess you'll be a ghost soon\n", AC_RED);
            }
        }

        if (*enemyHp > 0) {
            *playerHp -= enemyAtk;
            printf("%s%s hits you for %d !\n%s", AC_MAGENTA, enemyName, enemyAtk, AC_NORMAL);
        }
    }

    return (*playerHp > 0) ? 1 : 0;
}

void promptPlayerName(char *buffer, size_t size) {
    while (1) {
    printf("\n%sEnter your name: %s", AC_GREEN, AC_NORMAL);
    if (fgets(buffer, (int)size, stdin) == NULL) {
    
        if (size > 0) {
        strncpy(buffer, "Ghost Hunter", size - 1);
        buffer[size - 1] = '\0';
            
        }
    return;
}

        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        if (buffer[0] != '\0') {
            return;
        }
        printf("You can not have an empty name.\n");
    }
}

//function to play dungeon
int playDungeon(Tombstone **tombstones, int dungeonSize, char *playerName, size_t(nameSize)) {
    if (tombstones == NULL || dungeonSize <= 0) {
        return 0;
    }

    //get name
    promptPlayerName(playerName, nameSize);
    
    //player attributes
    int playerHp = 100;
    int playerMaxHp = 100;
    int playerAtk = 20;
    int healsLeft = 3;
    int roomsCleared = 0;

    //goes through room tombstones incrementally
    for (int i = 0; i < dungeonSize; i++) {
        if (tombstones[i] == NULL || !tombstones[i]->valid || tombstones[i]->room == NULL) {
            continue;
        }

        Room *curr = tombstones[i]->room;

        //display room number
        printf("\n*** Room %d of %d: %s ***\n%s\n", i + 1, dungeonSize, curr->code, curr->desc);

        //enemy attributes
        char *enemyName = "Phantasm";
        int enemyHp = 30;
        int enemyAtk = 10;


        //win loss tracker
        int survived = runTurnCombat(playerName, &playerHp, playerMaxHp, playerAtk, &healsLeft,enemyName, &enemyHp, enemyAtk);
        //loss condition
        if (!survived) {
            printf("\nYou were killed in %s!\n", curr->code);
            break;
        }

        tombstones[i]->valid = 0;
        roomsCleared++;
        //wait for player input to advance the room
        if (i + 1 < dungeonSize) {
            waitForContinue();
        }
    }

    return roomsCleared;
}

//makes dungeon size tombstone with room array and array size
Tombstone **createTombstones(Room **roomArray, int arraySize, int dungeonSize) {
    if (roomArray == NULL || arraySize <= 0 || dungeonSize <= 0) {
        return NULL;
    }

    //alloctes space for tombstone
    Tombstone **tombstones = malloc((size_t)dungeonSize * sizeof(*tombstones));
    if (tombstones == NULL) {
        return NULL;
    }

    //increment the tombstone
    for (int i = 0; i < dungeonSize; i++) {
        tombstones[i] = malloc(sizeof(*tombstones[i]));
        if (tombstones[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(tombstones[j]);
            }
            free(tombstones);
            return NULL;
        }


        tombstones[i]->room = roomArray[i % arraySize];
        //makes room active
        tombstones[i]->valid = 1;
    }

    return tombstones;
}

