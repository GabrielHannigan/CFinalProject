dungeon: main.c strManip.c roomManip.c menuMake.c
	gcc -Wall -std=c99 main.c strManip.c roomManip.c player.c -o dungeon

clean:
	rm -f dungeon