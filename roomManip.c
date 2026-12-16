#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "roomManip.h"
#include "strManip.h"
#include "character.h"
#define AC_BLACK "\x1b[30m"
#define AC_RED "\x1b[31m"
#define AC_GREEN "\x1b[32m"
#define AC_YELLOW "\x1b[33m"
#define AC_BLUE "\x1b[34m"
#define AC_MAGENTA "\x1b[35m"
#define AC_CYAN "\x1b[36m"
#define AC_WHITE "\x1b[37m"
#define AC_NORMAL "\x1b[m"


// create room struct
Room *roomCreate(Room *room){
    Room *newRoom = (Room*) malloc(sizeof(Room));
    //catch in case room is null 
    if(newRoom == NULL){
        printf("Malloc failed for Room\n");
        return NULL;
    }

    //copies str to get name code and desc
    strcpy(newRoom->name, room->name);
    strcpy(newRoom->code, room->code);
    strcpy(newRoom->desc, room->desc);

    //sets starting directions to null
    newRoom->North = NULL;
    newRoom->South = NULL;
    newRoom->East = NULL;
    newRoom->West = NULL;

    //return new room
    return newRoom;


}

//read room funt
Room **readRoomFile(const char *filename, int *size) {
    if (filename == NULL) {
        return NULL;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    int capacity = 4;
    int count = 0;


Room **rooms = malloc(capacity * sizeof(*rooms));
    if (rooms == NULL) {
        fclose(file);
        return NULL;
    }

    char line[512];
    char name[256] = "";
    char code[64] = "";
    char desc[512] = "";

    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        char *colon = strchr(line, ':');
        if (colon != NULL) {
            *colon = '\0';
            char *key = line;
            char *value = colon + 1;

            while (*value == ' ' || *value == '\t') {
                value++;
            }

            for (int j = 0; key[j] != '\0'; j++) {
                key[j] = tolower((unsigned char)key[j]);
            }

            if (strstr(key, "name") != NULL) {
                strncpy(name, value, sizeof(name) - 1);
                name[sizeof(name) - 1] = '\0';
            } else if (strstr(key, "code") != NULL) {
                strncpy(code, value, sizeof(code) - 1);
                code[sizeof(code) - 1] = '\0';
            } else if (strstr(key, "description") != NULL) {
                strncpy(desc, value, sizeof(desc) - 1);
                desc[sizeof(desc) - 1] = '\0';
            }
        }

    if (name[0] != '\0' && code[0] != '\0' && desc[0] != '\0') {
            
    if (count >= capacity) {
        capacity *= 2;
                
    Room **temp = realloc(rooms, capacity * sizeof(*temp));
        if (temp == NULL) {
        for (int i = 0; i < count; i++) {
            free(rooms[i]);
        }
        free(rooms);
        fclose(file);
        return NULL;
                }
    rooms = temp;
            }

            Room *room = malloc(sizeof(*room));
            if (room == NULL) {
                for (int i = 0; i < count; i++) {
                    free(rooms[i]);
                }
                free(rooms);
                fclose(file);
                return NULL;
            }

            strcpy(room->name, name);
            strcpy(room->code, code);
            strcpy(room->desc, desc);

            room->North = NULL;
            room->East = NULL;
            room->South = NULL;
            room->West = NULL;

            rooms[count] = room;
            count++;

            name[0] = '\0';
            code[0] = '\0';
            desc[0] = '\0';
        }
    }

    fclose(file);
    if (size != NULL) {
        *size = count;
    }
    return rooms;
}

//creates create dungeon function
Room *createDungeon(Room **roomArray, int arraySize, int dungeonSize) {
    //if array or dungeon size = zero return null
    if (arraySize <= 0 || dungeonSize <= 0)
    return NULL;

    //seed random unsigned or positive number using time to "randomize" a random int
    srand((unsigned int)time(NULL));

    //room pointers set to null
    Room *startRoom = NULL;
    Room *prevRoom = NULL;

    //for loop to increment i
    for (int i = 0; i < dungeonSize; i++) {
        //picks rand elem from array safely       
        int randomIndex = rand() % arraySize;
        // makes a heap copy of rand selected room
        Room *newRoom = roomCreate(roomArray[randomIndex]);

        if (startRoom == NULL) {
            startRoom = newRoom;
        } else {
            //ability to move forward or back rooms
            prevRoom->East = newRoom;
            newRoom->West = prevRoom;
        }
        prevRoom = newRoom;
    }

    return startRoom;
}
//function to print dungeon
void printDungeon(Room *startRoom) {
    //current room pointer
    Room *current = startRoom;
    int index = 1;
    //display room details while there is a room to display
    while (current != NULL) {
        printf("\033[0;32mRoom %d:\n", index++);
        printf("\033[0;36mName: %s\n", current->name);
        printf("\033[0;36mCode: %s\n", current->code);
        printf("\033[0;33mDesc: %s\n", current->desc);
        printf("\033[0;34m--------------------\n");
        
        //moves to next room 
        current = current->East;
    }
}

//delete dungeon function
void deleteDungeon(Room *startRoom) {
    //pointer current
    Room *current = startRoom;
    while (current != NULL) {
        //brings pointer to next room
        Room *nextRoom = current->East;
       //frees current room
        free(current);                  
       //move ahead
        current = nextRoom;            
    }
}

void saveHighScores(const char *filename, const char *playerName, int roomsCleared, int dungeonSize){
    FILE *file = fopen(filename, "a");
    if(file == NULL){
        printf("Could not open High Scores");
        return;
    }

    fprintf(file, "%s,%d,%d\n", playerName, roomsCleared, dungeonSize);
    fclose(file);
}

void printHighScores(const char *filename){
    FILE *file = fopen(filename, "r");
    if (file == NULL){
        printf("\nNo High Scores\n");
        return;
    }

    char line[256];
    int rank = 1;

    printf("\nMOST ROOMS CLEARED!\n");
    while(fgets(line, sizeof(line), file)!= NULL){
        char *name = strtok(line, ",");
        char *clearedStr = strtok(NULL, ",");
        char *totalRoomsStr = strtok(NULL, ",\n");

        if (name != NULL && clearedStr != NULL && totalRoomsStr != NULL){
            int cleared = atoi(clearedStr);
            int totalRooms = atoi(totalRoomsStr);
            printf("%d. %s - %d rooms cleared\n", rank++, name, cleared);
        }
    }

    if (rank == 1){
        printf("No High Scores yet.\n");
    }
    fclose(file);

}

int playDungeon(Tombstone **tombstone, int dungeonSize){
    if (tombstone == NULL || dungeonSize <= 0){
        return 0;
    }
    int roomsCleared = 0;
    Character player = {"Player", 50, 100, 12};

    for (int i = 0; i < dungeonSize; i++){
        if (tombstone[i] == NULL || !tombstone[i]->valid || tombstone[i]->room == NULL){
        continue;
        
    }
    Room *room = tombstone[i]->room;
    (void)room;
    
    Character enemy = {"Phantasm", 25, 35, 10};
        if (!runCombat(&player, &enemy)) {
        printf("You died in room %d!\n Rest in Peace\n", i + 1);
        break;
        
        }

        roomsCleared++;
    }

    return roomsCleared;
}

Tombstone **createTombstones(Room **roomArray, int arraySize, int dungeonSize) {
    if (roomArray == NULL || arraySize <= 0 || dungeonSize <= 0) {
        return NULL;
    }

    Tombstone **tombstones = malloc((size_t)dungeonSize * sizeof(*tombstones));
    if (tombstones == NULL) {
        return NULL;
    }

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
        tombstones[i]->valid = 1;
    }

    return tombstones;
}
