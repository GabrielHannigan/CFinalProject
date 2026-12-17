#include <stdio.h>
#include <stdlib.h>
#include "roomManip.h"
#include "gameLoopStuff.h"

#define AC_BLACK "\x1b[30m"
#define AC_RED "\x1b[31m"
#define AC_GREEN "\x1b[32m"
#define AC_YELLOW "\x1b[33m"
#define AC_BLUE "\x1b[34m"
#define AC_MAGENTA "\x1b[35m"
#define AC_CYAN "\x1b[36m"
#define AC_WHITE "\x1b[37m"
#define AC_NORMAL "\x1b[m"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("%sUsage: %s <roomListFile>\n%s", AC_YELLOW, argv[0], AC_NORMAL);
        return 1;
    }

    int arraySize = 0;
    Room **roomArray = readRoomFile(argv[1], &arraySize);
    if (roomArray == NULL || arraySize == 0) {
        printf("%sFailed to load room.\n%s", AC_RED, AC_NORMAL);
        free(roomArray);
        return 1;
    }

    char inputBuffer[64];
    printf("%sEnter the size of the dungeon:\n%s", AC_BLUE, AC_NORMAL);
    if (fgets(inputBuffer, sizeof(inputBuffer), stdin) == NULL) {
        printf("%sInput error.\n%s", AC_RED, AC_NORMAL);
        free(roomArray);
        return 1;
    }

    int dungeonSize = atoi(inputBuffer);
    if (dungeonSize <= 0) {
        printf("%sInvalid size.\n%s", AC_BLUE, AC_NORMAL);
        free(roomArray);
        return 1;
    }

    Room *dungeonStart = createDungeon(roomArray, arraySize, dungeonSize);
    if (dungeonStart == NULL) {
        printf("%sFailed to make dungeon.\n%s", AC_RED, AC_NORMAL);
        free(roomArray);
        return 1;
    }

    char playerName[64];
    int choice = 0;
    do {
        printf("%s\n1. Play Dungeon\n2. View High Scores\n3. Exit\n%s", AC_CYAN, AC_NORMAL);
        
        if (fgets(inputBuffer, sizeof(inputBuffer), stdin) == NULL) {
            printf("%sInput error.\n%s", AC_RED, AC_NORMAL);
            break;
        }


        Tombstone **tombstones = createTombstones(roomArray, arraySize, dungeonSize);
        choice = atoi(inputBuffer);
        if (choice == 1) {
            int roomsCleared = playDungeon(tombstones, dungeonSize, playerName, sizeof(playerName));
            printf("%sRooms cleared: %d\n%s", AC_GREEN, roomsCleared, AC_NORMAL);
            saveHighScores("highscores.txt", playerName, roomsCleared, dungeonSize);


        } else if (choice == 2) {
            printHighScores("highscores.txt");
        } else if (choice != 3) {
            printf("%sInvalid choice.\n%s", AC_YELLOW, AC_NORMAL);
        }
    } while (choice != 3);


    

    deleteDungeon(dungeonStart);
    free(roomArray);

    return 0;
}

