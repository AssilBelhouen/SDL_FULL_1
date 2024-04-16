run: game
	./game
game: background_file person mini__map
	gcc game.c *.o -o game -lSDL -lSDL_image \
			-lSDL_mixer -lSDL_ttf -lSDL_gfx -g
	rm *.o
mini__map:
	gcc ./mini_map/*c -c -g

background_file:
	gcc ./background/*.c -c
person:
	gcc ./player/*.c -c -g
install:
	sudo apt-get install libsdl-gfx1.2-dev \
	libsdl1.2-dev libsdl-image1.2-dev \
	libsdl-mixer1.2-dev libsdl-ttf2.0-dev libpulse-dev libxt-dev \
	

clean:
	rm *.o
debug:game
	gdb game
