#ifndef ROOMMANIP_H
#define ROOMMANIP_H


//makes a room struct
typedef struct Room{
    char *name;
    char *code;
    char *desc;

    //directions of which possible to go
    struct Room *North;
    struct Room *South;
    struct Room *East;
    struct Room *West;

} Room;

Room *createRoom(const char *name, const char *code, const char *desc);
Room *createDungeon(const char *filename);
void printDungeon(Room *startingRoom);
void deleteDungeon(Room *startingRoom);

#endif