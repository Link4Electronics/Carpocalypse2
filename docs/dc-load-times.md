# Dreamcast: tiempos de carga

Medido en Newcity1, Flycast con intérprete (sin build estricta). Sirve para comparar, no es el tiempo
de consola: no simula la caché ni el lector de discos.

## Cómo medir

`-DCARPOCALYPSE2_DC_LOADTIME=ON` (`platform/dreamcast/dc_loadtime.c`): tras cada línea `[mem]` sale una
`[time]` con lo que tardó el tramo **anterior**, por tipo (ms/llamadas). En ese build, `[prep] ... out of
order` avisa si el ordenado nuevo de vértices difiere del viejo.

## Cambios (solo Dreamcast) y qué mirar si algo se ve raro

| Cambio | Archivo | Si falla se vería como | Cómo descartarlo |
|---|---|---|---|
| Vértices y caras del `.DAT` leídos en bloque | `brender/core/fw/datafile.c` (`DcReadPlainArray`) | geometría rota, caras sueltas, `BADFACE` en el log | quitar la llamada en `DfStructReadArray` |
| Peatones: al nacer no se busca el suelo, usan la altura de la cara | `carma2/common/pedestrn.c` (`gDCPed_spawning`) | peatones hundidos o flotando al empezar | dejar `gDCPed_spawning` en 0 |
| Comparación de nombres sin `toupper` | `brender/core/fw/pattern.c` | texturas o modelos que no se encuentran | volver a `toupper` |
| Animaciones de peatones: cada matriz en una lectura y huesos buscados una vez | `carma2/common/pedestrn.c` (`ReadMove`, `bone_of`) | peatones con poses o miembros deformados | quitar los `#ifdef __DREAMCAST__` de `ReadMove` |
| Sonidos convertidos a ADPCM en la PC | `tools/dreamcast/adpcm.py`, `make-cdi.ps1`, `dc_audio.c` (`Store`) | sonidos mudos, con ruido, o a otra velocidad | quitar la línea de `adpcm.py` en `make-cdi.ps1` (y `SOUND` de `/XD`), borrar `build-dc\disc\DATA\SOUND` |
| Texturas del arranque ya comprimidas en la PC | `tools/dreamcast/boottex.py`, `pretex.c` (`--image`), `loadtif.c` (`LoadReadyTexture`), `make-cdi.ps1` | explosiones, sangre, huellas, barro, íconos de powerups o texturas generales con colores o transparencias mal | quitar la línea de `boottex.py` en `make-cdi.ps1` y borrar `build-dc\disc\DATA` |

## Resultados (carga de la carrera)

- Al empezar: ~57 s
- Con `.DAT`, peatones y ordenado: ~40 s
- Sin suavizado: ~38 s
- Con animaciones, sonidos y caché de nombres: ~28 s (y ~3,5 s menos en el arranque)

- Arranque hasta el menú principal: de ~16,7 s a ~9,2 s con las texturas ya comprimidas

## Revertido

El ordenado por cubetas, el salteo del suavizado y la caché de búsquedas por nombre se quitaron: en las
pruebas se estiraban huellas y rejas y se duplicó un paragolpes (causa probable, no reproducida). Los
tiempos de arriba se midieron con ellos puestos; sin ellos la carga de la carrera es más larga.

## Pendiente

Ordenar el disco por carrera, modelos preparados en la PC
(volver a medir antes). El conversor ADPCM da los mismos bytes que el de la consola (comparado en 25
sonidos), pero nadie los escuchó todavía. Falta probar en la build estricta, en otras pistas y en consola.

## Fallos abiertos (3/12/2026, vistos en la consola emulada)

- Las huellas de frenada se repiten y se estiran muy lejos.
- Se duplican partes del auto de Max (paragolpes y otras piezas) que no terminan de desprenderse; afectan al manejo.
- Las rejas ya no se rompen.

Revertir el ordenado de vértices, el salteo del suavizado y la caché de nombres **no** los arregló. Falta
comparar con un build sin los cambios de carga (el del commit `d1123fb`) para saber si venían de antes.

La niebla quedó fija en `DENS 1.87` (`dc_fog.c`, `FOG_DENSER`), elegida a ojo.

