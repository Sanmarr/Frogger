# Cómo compilar ejemplos:

raspi: main.c backEnd.o dispRaspi.o joystck.o winCond.o music.o
	gcc -o Frogger main.c backEnd.o winCond.o joystck.o dispRaspi.o disdrv.o joydrv.o ../libAudioSDL2.o -I/usr/local/include -L/usr/local/lib -lSDL2 -lpthread -Wall -D RASPI

music.o: music.c music.h 
	gcc -c music.c -Wall
backEnd.o: backEnd.c backEnd.h winCond.h
	gcc -c backEnd.c -Wall -D RASPI

dispRaspi.o: dispRaspi.c dispRaspi.h
	gcc -c dispRaspi.c -Wall -D RASPI

joystck.o: joystck.c joystck.h
	gcc -c joystck.c -Wall -D RASPI

winCond.o: winCond.c winCond.h
	gcc -c winCond.c -Wall -D RASPI

allegro: main.c TextA.o backEndA.o displayA.o keyboardA.o makeA.o winCondA.o soundA.o
	gcc -Wall -o Frogger main.c Text.o backEnd.o display.o keyboard.o make.o sound.o winCond.o -lpthread -lallegro -lallegro_acodec -lallegro_audio -lallegro_color -lallegro_dialog -lallegro_font -lallegro_image -lallegro_main -lallegro_memfile -lallegro_primitives -lallegro_ttf -lallegro_physfs

TextA.o: Text.c Text.h display_settings.h
	gcc -c Text.c -Wall

backEndA.o: backEnd.c backEnd.h winCond.h display_settings.h
	gcc -c backEnd.c -Wall

displayA.o: display.c display_settings.h keyboard_settings.h sim.h sound.h make.h backEnd.h Text.h winCond.h
	gcc -c display.c -Wall

keyboardA.o: keyboard.c keyboard_settings.h display_settings.h sim.h sound.h backEnd.h
	gcc -c keyboard.c -Wall

makeA.o: make.c make.h display_settings.h sim.h
	gcc -c make.c -Wall

soundA.o: sound.c sim.h sound.h backEnd.h
	gcc -c sound.c -Wall

winCondA.o: winCond.c winCond.h Text.h backEnd.h display_settings.h make.h
	gcc -c winCond.c -Wall

clean:
	rm -f *.exe *.o

