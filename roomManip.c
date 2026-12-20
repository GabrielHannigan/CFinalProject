#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "roomManip.h"
#include "strManip.h"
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

    //file management read onlu
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    int capacity = 4;
    int count = 0;

//mallocing capacity of needed rooms
Room **rooms = malloc(capacity * sizeof(*rooms));
    if (rooms == NULL) {
        fclose(file);
        return NULL;
    }

    //declare space for varaibles
    char line[512];
    char name[256] = "";
    char code[64] = "";
    char desc[512] = "";

    //while loop to clean loaded data
    while (fgets(line, sizeof(line), file) != NULL) {
        //strip loaded lines
        line[strcspn(line, "\r\n")] = '\0';
        //make a dictionary essentially at first colon
        char *colon = strchr(line, ':');
        if (colon != NULL) {
            *colon = '\0';
            char *key = line;
            char *value = colon + 1;

            //skip leading spaces and tabs
            while (*value == ' ' || *value == '\t') {
                value++;
            }

            //check for if lowercase key
            for (int j = 0; key[j] != '\0'; j++) {
                key[j] = tolower((unsigned char)key[j]);
            }

            //store value in named buffers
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
    //use values to make a rooom
    if (name[0] != '\0' && code[0] != '\0' && desc[0] != '\0') {
            
    //doubles room array     
    if (count >= capacity) {
        capacity *= 2;
                
    //resize to temp pointer    
    Room **temp = realloc(rooms, capacity * sizeof(*temp));
        //if realloc fails free rooms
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

            //heap malloc room struct
            Room *room = malloc(sizeof(*room));
            if (room == NULL) {
                for (int i = 0; i < count; i++) {
                    free(rooms[i]);
                }
                free(rooms);
                fclose(file);
                return NULL;
            }

            //take temp buffers and pop room
            strcpy(room->name, name);
            strcpy(room->code, code);
            strcpy(room->desc, desc);

            //sets pointers to null
            room->North = NULL;
            room->East = NULL;
            room->South = NULL;
            room->West = NULL;

            //append rooms and move count pointer to prep for next room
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
        printf("%sRoom %d:%s\n", AC_GREEN, index++, AC_NORMAL);
        printf("%sName: %s%s\n", current->name, AC_CYAN, AC_NORMAL);
        printf("%sCode: %s%s\n", current->code, AC_CYAN, AC_NORMAL);
        printf("%sDesc: %s%s\n", current->desc, AC_YELLOW, AC_NORMAL);
        printf("%s--------------------%s\n", AC_BLUE, AC_NORMAL);
        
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

