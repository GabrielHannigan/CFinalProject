#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "roomManip.h"

Room *createRoom(const char *name, const char *code, const char *desc){
    Room *newRoom = (Room*) malloc(sizeof(Room));
    if(newRoom == NULL){
        printf("Malloc failed for Roo\n");
        return NULL;
    }

    newRoom->name = malloc(strlen(name) + 1);
    if (newRoom->name) strcpy(newRoom->name, name);

    newRoom->code = malloc(strlen(code) + 1);
    if (newRoom->code) strcpy(newRoom->code, code);

    newRoom->desc = malloc(strlen(desc) + 1);
    if (newRoom->desc) strcpy(newRoom->desc, desc);

    newRoom->North = NULL;
    newRoom->South = NULL;
    newRoom->East = NULL;
    newRoom->West = NULL;

    return newRoom;


}