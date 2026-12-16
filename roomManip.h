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

typedef struct ScoreEntry{
        char name[64];
        int roomsCleared;
        int dungeonSize;
} ScoreEntry;

void saveHighScores(const char *filename, const char *playerName, int roomsCleared, int dungeonSize);
void printHighScores(const char *filename);

typedef struct Tombstone{
    Room *room;
    int valid;
} Tombstone;

int playDungeon(Tombstone **tombstone, int dungeonSize);
Tombstone **createTombstones(Room **roomArray, int arraySize, int dungeonSize);

#endif