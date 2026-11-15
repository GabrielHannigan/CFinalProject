#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "roomManip.h"
#include "strManip.h"


// create room struct
Room *createRoom(const char *name, const char *code, const char *desc){
    Room *newRoom = (Room*) malloc(sizeof(Room));
    //catch in case room is null 
    if(newRoom == NULL){
        printf("Malloc failed for Room\n");
        return NULL;
    }

    //mem allocation for string name code and desc
    newRoom->name = malloc(strlen(name) + 1);
    if (newRoom->name) strcpy(newRoom->name, name);

    newRoom->code = malloc(strlen(code) + 1);
    if (newRoom->code) strcpy(newRoom->code, code);

    newRoom->desc = malloc(strlen(desc) + 1);
    if (newRoom->desc) strcpy(newRoom->desc, desc);

    //sets starting directions to null
    newRoom->North = NULL;
    newRoom->South = NULL;
    newRoom->East = NULL;
    newRoom->West = NULL;

    //return new room
    return newRoom;


}

Room *createDungeon(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("File couldn't open %s", filename);
        return NULL;
    }

    char line[512];
    Room *startingRoom = NULL;

    char name[256] = "";
    char code[64] = "";
    char desc[512] = "";

    while (fgets(line, sizeof(line), file) != NULL) {
        // Strip trailing newline and carriage return characters (\n or \r)
        int i = 0;
        while (line[i] != '\0') {
            if (line[i] == '\n' || line[i] == '\r') {
                line[i] = '\0';
                break;
            }
            i++;
        }

        // Skip empty lines or comments
        if (strlen(line) == 0 || line[0] == '#') {
            continue;
        }

        //checks for colons and looks after
        char *colon = strchr(line, ':');
        if (colon != NULL) {
            *colon = '\0';
            //sets a key at line and a value at 1 passed the colon
            char *key = line;
            char *value = colon + 1;

            //trims key and val
            trim(key);
            trim(value);

            // Convert key to lowercase for case-insensitive matching
            for (int j = 0; key[j] != '\0'; j++) {
                key[j] = tolower((unsigned char)key[j]);
            }

           //gets name 
            if (strstr(key, "name") != NULL) {
                strncpy(name, value, sizeof(name) - 1);
            } 
            //gets code
            else if (strstr(key, "code") != NULL) {
                strncpy(code, value, sizeof(code) - 1);
            } 
            //gets description
            else if (strstr(key, "description") != NULL) {
                strncpy(desc, value, sizeof(desc) - 1);

                //creates new room with name code and desc
                Room *newRoom = createRoom(name, code, desc);
                if (startingRoom == NULL) {
                    startingRoom = newRoom;
                }

                //clears for next room
                name[0] = '\0';
                code[0] = '\0';
                desc[0] = '\0';
            }
            }
        }
    
        //closes file returns starting room
        fclose(file);
        return startingRoom;
    }

