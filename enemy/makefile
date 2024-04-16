enemy:backg.o perso.o enemy.o game.c
	gcc *.o game.c -o enemy -lm -lSDL -lSDL_image -lSDL_mixer -lSDL_ttf -g
	rm *.o
	./enemy
backg.o:backg.c
	gcc backg.c -c
perso.o:perso.c
	gcc perso.c -c
enemy.o:enemy.c
	gcc enemy.c -c
remove:
	rm *.o
run:background
	./background
gdb:background
	gdb background
compile:
	gcc *.c -lSDL -lSDL_image -lSDL_mixer -lSDL_ttf -g