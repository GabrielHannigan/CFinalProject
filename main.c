#include <stdio.h>
#include <stdlib.h>
#include "roomManip.h"

int main(int argc, char *argv[]) {
    //checks command line argument
    if (argc < 2) {
        printf("Usage: %s <roomListFile>\n", argv[0]);
        return 1;
    }

    //variable array size set to zero
    int arraySize = 0;
    
    // creates room array from file
    Room *roomArray = readRoomFile(argv[1], &arraySize);
    if (roomArray == NULL || arraySize == 0) {
        printf("Failed to load room.\n");
        //exits program
        return 1;
    }

    // gets user input for dungeon size
    char inputBuffer[64];
    printf("Enter the size of the dungeon: ");
    //catch to make sure there is a room and if not display error and free mem and exit
    if (fgets(inputBuffer, sizeof(inputBuffer), stdin) == NULL) {
        printf("Input error.\n");
        free(roomArray);
        return 1;
    }

    // makes the str input into an int
    int dungeonSize = atoi(inputBuffer);
    //catch tp make sure size is an unsigned int
    if (dungeonSize <= 0) {
        printf("Invalid size.\n");
        free(roomArray);
        return 1;
    }

    // makes dungeon that size as an array
    Room *dungeonStart = createDungeon(roomArray, arraySize, dungeonSize);
    //catch to make sure its a valid array and frees mem and exits
    if (dungeonStart == NULL) {
        printf("Failed to make dungeon.\n");
        free(roomArray);
        return 1;
    }

    //prints off dungeon
    printf("\n--- Dungeon ---\n");
    printDungeon(dungeonStart);

    // deletes dungeon and frees mem
    deleteDungeon(dungeonStart);
    free(roomArray);

    return 0;
}

