enigme_jeu:
	gcc ./Enigme/*.c -c -g
	gcc *.o -o enigme_game -lSDL -lSDL_image \
			-lSDL_mixer -lSDL_ttf -lSDL_gfx -g
	rm *.o
	./enigme_game
install:
	sudo apt-get install libsdl-gfx1.2-dev \
	libsdl1.2-dev libsdl-image1.2-dev \
	libsdl-mixer1.2-dev libsdl-ttf2.0-dev libpulse-dev libxt-dev \
