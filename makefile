# make           compila la version de PC (igual que "make allegro")
# make raspi     compila la version de Raspberry Pi (faltan archivos, ver README)
# make clean     borra lo compilado

CFLAGS = -Wall -Wextra -O2
LDLIBS = -lallegro -lallegro_acodec -lallegro_audio -lallegro_font -lallegro_image -lallegro_primitives -lallegro_ttf -lm

SRC = main.c backEnd.c display.c keyboard.c make.c sound.c Text.c winCond.c
OBJ = $(SRC:%.c=build/%.o)

.PHONY: allegro raspi clean

allegro: Frogger

Frogger: $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDLIBS)

# -MMD anota de que .h depende cada .c, para recompilar solo lo necesario
build/%.o: %.c | build
	$(CC) $(CFLAGS) -MMD -c $< -o $@

build:
	mkdir -p build

-include $(OBJ:.o=.d)

raspi: main.c backEnd.o dispRaspi.o joystck.o winCond.o music.o
	gcc -o Frogger main.c backEnd.o winCond.o joystck.o dispRaspi.o disdrv.o joydrv.o ../libAudioSDL2.o -I/usr/local/include -L/usr/local/lib -lSDL2 -lpthread -lm -Wall -D RASPI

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

clean:
	rm -rf build Frogger
	rm -f backEnd.o dispRaspi.o joystck.o winCond.o music.o
