#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "strManip.h"
#include "roomManip.h"

int main(){
    Room *startRoom = createDungeon("dungeonRoomList_large.txt");
    
    if (startRoom != NULL) {
        printf("Starting Room Name: %s\n", startRoom->name);
        printf("Starting Room Code: %s\n", startRoom->code);
        printf("Starting Room Desc: %s\n", startRoom->desc);
    } else {
        printf("Failed to load dungeon.\n");
    }

    return 0;
}

