#ifndef ROOMMANIP_H
#define ROOMMANIP_H
#define HIGH_SCORE


//makes a room struct
typedef struct Room{
    char name[256];
    char code[64];
    char desc[1000];

    //directions of which possible to go
    struct Room *North;
    struct Room *South;
    struct Room *East;
    struct Room *West;
} Room;

Room **readRoomFile(const char *filename, int *size);
Room *roomCreate(Room *room);

Room *createDungeon(Room **roomArray, int arraySize, int dungeonSize);
void printDungeon(Room *startRoom);
void deleteDungeon(Room *startRoom);
#endif