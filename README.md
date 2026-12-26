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
make
./Frogger
```

Hay que ejecutarlo desde esa misma carpeta: las imágenes, fuentes y sonidos se cargan con rutas relativas.

Para borrar lo compilado: `make clean`.

## Controles

| Tecla | Acción |
|---|---|
| Flechas | Mover la rana / navegar los menús |
| Enter o Espacio | Seleccionar en los menús |
| P | Pausar / reanudar |
| Esc | Salir del juego |

## Cómo se juega

- Cruzá la calle esquivando autos y camiones, y el río subido a troncos y tortugas.
- Sobre los troncos y las tortugas podés moverte para los cuatro lados. Si te sacan de la pantalla, perdés una vida.
- Un grupo de tortugas se hunde cada tanto (dos desde el nivel 2): parpadean antes de hacerlo.
- Desde el nivel 2, uno de los troncos es un cocodrilo: se puede pisar el lomo, pero no la cabeza.
- Hay que caer justo en un nenúfar libre: la orilla y los nenúfares ocupados cuestan una vida.
- Cada rana tiene 40 segundos para llegar.
- Empezás con 3 vidas, que se recuperan al pasar de nivel. En cada nivel hay más velocidad y más tránsito, hasta un tope.

| Puntos | Por |
|---|---|
| 1 | Cada fila nueva que avanza la rana |
| 20 | Llegar a un nenúfar |
| 1 | Cada segundo que sobra al llegar |
| 50 | Comerse la mosca que aparece en un nenúfar |
| 100 | Completar los 6 nenúfares y pasar de nivel |

Los puntajes se guardan en `HallOfFame.txt`, que se crea solo al terminar la primera partida.

## Problemas comunes

- **La ventana no entra en la pantalla:** mide 960×960. Cambiá `SIZE_DISPLAY` en `display_settings.h` (por ejemplo, a `800`) y volvé a compilar.
- **`No pude inicializar: carpeta fonts` o `No pude cargar la imagen`:** lo estás ejecutando desde otra carpeta.
- **No se escucha nada:** si no hay un dispositivo de audio disponible, el juego arranca igual, sin sonido.

## Versión Raspberry Pi

El target `make raspi` **no compila con lo que hay en este repositorio**: faltan `music.c`, `music.h`, `disdrv.o`, `joydrv.o`, `libAudioSDL2.o` y las constantes `WIN` y `GAMEOVER`.
Las mecánicas nuevas (tiempo, moscas, cocodrilos, tortugas que se hunden) son solo de la versión de PC.
