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

//returns heap array of room
Room **readRoomFile(const char *filename, int *size);
//room pointer on heap
Room *roomCreate(Room *room);

//uses room and array tp make dungeon
Room *createDungeon(Room **roomArray, int arraySize, int dungeonSize);
//prints dungeon room
void printDungeon(Room *startRoom);
//deletes leaving dungeon
void deleteDungeon(Room *startRoom);
#endif