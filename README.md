# RaspiFroggy

Versión del clásico **Frogger** escrita en C, hecha como trabajo final de una materia de programación (2023).
Tiene una versión para PC, con [Allegro 5](https://liballeg.org/), y otra para Raspberry Pi, con matriz de LEDs y joystick.

## Instalación (Ubuntu / Debian)

```bash
sudo apt update
sudo apt install build-essential liballegro5-dev liballegro-acodec5-dev \
  liballegro-audio5-dev liballegro-dialog5-dev liballegro-image5-dev \
  liballegro-physfs5-dev liballegro-ttf5-dev
```

## Compilar y correr

Desde la carpeta del proyecto (la que contiene el `makefile`):

```bash
make allegro
./Frogger
```

Hay que ejecutarlo desde esa misma carpeta: las imágenes, fuentes y sonidos se cargan con rutas relativas.

Para borrar los archivos objeto: `make clean`.

## Controles

| Tecla | Acción |
|---|---|
| Flechas | Mover la rana / navegar los menús |
| Enter o Espacio | Seleccionar en los menús |
| P | Pausar / reanudar |
| Esc | Salir del juego |

## Cómo se juega

- Cruzá la calle esquivando autos y camiones, y el río subido a troncos y tortugas.
- Sobre el río la rana solo avanza o retrocede: izquierda y derecha no la mueven.
- Cada llegada a un nenúfar suma 20 puntos. Al completar los 6 se pasa de nivel y se suman 100.
- Empezás con 3 vidas. En cada nivel cambia la velocidad del tránsito.

Los puntajes se guardan en `HallOfFame.txt`, que se crea solo al terminar la primera partida.

## Problemas comunes

- **La ventana no entra en la pantalla:** mide 960×960. Cambiá `SIZE_DISPLAY` en `display_settings.h` (por ejemplo, a `800`) y volvé a compilar.
- **`Could not load 'font'` o faltan imágenes:** lo estás ejecutando desde otra carpeta.
- **`No pude instalar la musica`:** el juego necesita un dispositivo de audio disponible para arrancar.

## Versión Raspberry Pi

El target `make raspi` **no compila con lo que hay en este repositorio**: faltan `music.c`, `music.h`, `disdrv.o`, `joydrv.o` y `libAudioSDL2.o`.
