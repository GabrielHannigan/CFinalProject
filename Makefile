dungeon: main.c strManip.c roomManip.c
	gcc -Wall -std=c99 main.c strManip.c roomManip.c -o dungeon

clean:
	rm -f dungeon