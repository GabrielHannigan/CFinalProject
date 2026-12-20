#./dungeon "dungeonRoomList_large.txt"

dungeon: main.c strManip.c roomManip.c
	gcc -Wall -std=c99 main.c strManip.c roomManip.c gameLoopStuff.c -o dungeon

# make and make clean

clean:
	rm -f dungeon