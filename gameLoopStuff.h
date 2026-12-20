#ifndef GAMELOOPSTUFF_H
#define GAMELOOPSTUFF_H
#include "roomManip.h"

//struct to keep score
typedef struct ScoreEntry{
        char name[64];
        int roomsCleared;
        int dungeonSize;
} ScoreEntry;

//save and print functions
void saveHighScores(const char *filename, const char *playerName, int roomsCleared, int dungeonSize);
void printHighScores(const char *filename);

//tombstone struct
typedef struct Tombstone{
    Room *room;
    int valid;
} Tombstone;

int playDungeon(Tombstone **tombstone, int dungeonSize, char *playerName, size_t nameSize);
Tombstone **createTombstones(Room **roomArray, int arraySize, int dungeonSize);






#endif