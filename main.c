#include <stdio.h>
#include <stdlib.h>
#include "roomManip.h"
#include "menuMake.h"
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
    //checks command line argument
    
    if (argc < 2) {
        printf("%sUsage: %s <roomListFile>\n", AC_YELLOW,argv[0]);
        return 1;
    }

    //variable array size set to zero
    int arraySize = 0;
    
    // creates room array from file
    Room *roomArray = readRoomFile(argv[1], &arraySize);
    if (roomArray == NULL || arraySize == 0) {
        printf("%sFailed to load room.\n", AC_RED);
        //exits program
        return 1;
    }

    // gets user input for dungeon size
    char inputBuffer[64];
    printf("%sEnter the size of the dungeon: \n", AC_BLUE);
    //catch to make sure there is a room and if not display error and free mem and exit
    if (fgets(inputBuffer, sizeof(inputBuffer), stdin) == NULL) {
        printf("%sInput error.\n", AC_RED);
        free(roomArray);
        return 1;
    }

    // makes the str input into an int
    int dungeonSize = atoi(inputBuffer);
    //catch tp make sure size is an unsigned int
    if (dungeonSize <= 0) {
        printf("%sInvalid size.\n", AC_BLUE);
        free(roomArray);
        return 1;
    }

    // makes dungeon that size as an array
    Room *dungeonStart = createDungeon(roomArray, arraySize, dungeonSize);
    //catch to make sure its a valid array and frees mem and exits
    if (dungeonStart == NULL) {
        printf("%sFailed to make dungeon.\n", AC_RED);
        free(roomArray);
        return 1;
    }

    //prints off dungeon
    printf("%s\n--- Dungeon ---\n", AC_GREEN);
    printDungeon(dungeonStart);

    // deletes dungeon and frees mem
    deleteDungeon(dungeonStart);
    free(roomArray);

    return 0;
}

