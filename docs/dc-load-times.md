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


## Lectura del disco en bloques (2026-12-14)

El juego lee sus archivos de a 1 KB (el búfer de stdio): 14 088 lecturas para 13,5 MB en una carga de
carrera, y cada una cae en el controlador de disco como un comando por sector. Flycast no cobra esos
comandos (el lector de la consola real sí: un giro del disco cada uno), así que **la mejora no se ve en
el emulador**; allí se ve el costo real de leer en continuo.

- `platform/dreamcast/dc_cdcache.c`: los archivos de `/cd/DATA` se leen por una ventana de 8 KB que
  crece hasta 64 KB si la lectura es seguida (y vuelve a 8 KB tras un salto), en sectores enteros y a un
  búfer alineado, que es lo que deja correr el modo continuo del controlador. La posición del archivo
  se lleva ahí (`fs_seek`, `fs_tell` y `fs_close` también pasan por ahí). La ventana se libera al cerrar.
- En una carga de NEWCITY2: 14 163 lecturas de 1 KB → 1 441 de ventana; 15,2 MB leídos (21,9 MB con
  ventana fija de 32 KB, de ahí el crecimiento gradual). Sin archivos abiertos con ventana al empezar la
  carrera (RAM libre igual).
- `tools/dreamcast/loadorder.py`: añade a `bootorder.txt` los archivos que abre la carga de una carrera,
  en orden (145 más), para que estén juntos en el disco. Se corre sobre el log de un build
  `-DCARPOCALYPSE2_DC_LOADTIME=ON`, que ahora imprime `[file]` por archivo (KB leídos, ventanas).
- Con la medición (guest, Flycast): 22 s hasta empezar la carrera, de los que ~11 s son el disco a su
  velocidad en continuo; el resto es CPU (~12 s): `prepmodel` 1,5 s (818 modelos), `matfind` 4342
  búsquedas, `spawnpeds` 17 622 llamadas, 650 ms sin medir en el mundo de IA.

Falta medir en consola real; lo siguiente con más efecto sería leer por adelantado (otro hilo) mientras
la CPU prepara los modelos, y los modelos ya preparados en la PC.

## Archivos comprimidos y agrupados (2026-12-14), probados y apagados

Dos opciones de `make-cdi.ps1`, apagadas por defecto, con el código listo en `dc_cdcache.c`:

- `-Deflate` (`tools/dreamcast/dcz.py`): los archivos de DATA van al disco comprimidos con zlib en bloques de 32 KB (los .wav no; los que no ahorran un sector tampoco). El juego los descomprime al leer (bloque a bloque, `tell`/`seek`/tamaño siguen siendo los del original). La carga lee 9,7 MB del disco en vez de 15,2 MB y el CDI baja de 345 a 221 MB. En Flycast la carga **no se acorta** (23,1 s contra 21,7 s: el descomprimir cuesta lo que el emulador no cobra por leer el disco).
- `-Bundle` (`tools/dreamcast/bundle.py`): los 436 archivos de menos de 256 KB de `bootorder.txt` van juntos en `LOAD.BIN` y se leen por una ventana de 128 KB. Peor: 28,6 s, porque los archivos se abren en otro orden que el del paquete y la ventana lee 13 MB para servir 3,6 MB, y quita 330 KB de RAM libre. Requiere `-Deflate` o no, indistinto.

Flycast no cobra el tiempo de búsqueda de la lectora, que es lo que estas dos opciones intentan ahorrar en la consola; solo la consola dice si sirven. Para probarlo: `make-cdi.ps1 ... -Deflate` y comparar el tiempo de carga con el CDI normal.

## Preparar modelos sin ordenar (2026-12-14)

`PrepareGroups` (prepmesh.c) tardaba 2,3 s de la carga: tres ordenamientos de todas las esquinas de todas las caras (cara 52 ms, posición 551, soldadura 680) y el suavizado de normales 544 ms. En Dreamcast ahora `PrepareGroupsFast` agrupa por posición y suelda vértices con tablas hash (la versión ordenada sigue para PC y como `PrepareGroupsSorted`). Resultado en la carga de NEWCITY2 en Flycast: preparar modelos 2642 → 1636 ms, carga 21,6 → 20,8 s. La RAM libre baja ~60 KB (tablas temporales en el heap).

Comprobación: `-DCARPOCALYPSE2_DC_PREPCHECK=ON` prepara cada modelo con las dos versiones y compara cara por cara (110 000 modelos en una carrera): iguales salvo (a) el color de vértices soldados que tenían colores distintos (el representante elegido es otro; en la versión ordenada era arbitrario) y (b) unos pocos modelos con caras degeneradas (normal NaN: BUZZ.DAT, carbody.1, drvbod29) que quedan con 1–3 vértices menos.
Falta: el suavizado de normales (0,5 s, O(k²) por posición) y verlo en pantalla.

## La medición pesaba (2026-12-14)

Las líneas `[file]` y `[time]` del build LOADTIME salían por el puerto serie en plena carga (~96 KB, el emulador las cobra caro): **unos 7 s de los 20,8 s medidos eran la propia medición**. Ahora quedan en memoria y se imprimen juntas al final: la carga de NEWCITY2 en Flycast mide **13,6 s** (lectura 4,7 s, preparar modelos 1,6 s, spawnpeds 0,4 s, sin medir 5,0 s). Con `-Deflate` mide 14,5 s: sigue sin ganar en el emulador.
`-DCARPOCALYPSE2_DC_PCSAMPLE=ON` muestrea el PC 500 veces por segundo (`tools/dreamcast/pcprofile.py`), pero las interrupciones frenan la carrera y reparten mal; sirve solo para ver qué funciones pesan (PrepareGroupsFast, Smoothing, BrNamePatternMatch, BufferStoredDCCompactPage, DcReadPlainArray).

## Suavizado de normales y spawnpeds (2026-12-14)

`Smoothing` (prepmesh.c) copia una vez los grupos de suavizado y normales de las pocas esquinas de cada posición, y cuando todas comparten grupo (lo usual) calcula una sola suma; mismos bits que antes (comprobado con `CARPOCALYPSE2_DC_PREPCHECK`, 0 diferencias en 28 000 modelos). Preparar modelos 1634 → 1416 ms; carga 13,64 → 13,47 s.
`SpawnPedsOnFace`: 0,38 s en 17 622 llamadas, casi todas salen al principio; el tiempo está en crear los peatones de verdad (BuildPedestrian), no en la función. Sin ganancia fácil, no se tocó.

## Los segundos sin medir, por fase (2026-12-15)

Medidores nuevos en `dc_loadtime.c` (PossibleService, DrawLoadingBar, MungeTrackModel, PossibleTreeSurgery, DodgyModelUpdate, SmoothificateWorldMaterial, BrActorLoad, ReadSmashableEnvironment, DCPvsLoad, LoadAIWorldTrackInfo, LoadPerRaceDroneStuff, DCFarModelsMerge, InitSkids, InitPolyPedSystem, LoadHeadupImages, InitGame). Carga limpia de NEWCITY2 en Flycast: 13,5 s; sin medir quedan 4,5 s (antes 5,1).

De esos 4,5 s, unos 3,2 s son arranque y menús, no la carrera: BRender 0,45, tras iniciar la aplicación 0,56, crear y destruir menús 0,96 (esperas de las transiciones), fuentes 0,21, cabeceras 0,26 y el resto menor. En la carga de la carrera quedan unos 0,7 s repartidos (el tramo de texturas/materiales/modelos 0,30, el coche 0,18, finales 0,09 y 0,08).

Medido ahora: `DCFarModelsMerge` 0,23 s, `LoadHeadupImages` 0,19 s, `BrActorLoad` 0,18 s (90 llamadas). La lectura del disco sigue siendo lo mayor: 4,75 s en 14.207 llamadas.

## Paquetes de los drones leídos enteros y fusión de modelos lejanos (2026-12-15)

- `DCFarModelsMerge` busca cada cara una vez, no una por parte: 226 → 159 ms, mismo resultado (127 modelos, 9.714 caras).
- Los `.TWT` de `DATA/DRONES` (40–60 KB) se abrían unas 200 veces (EST02RED 62, EST02BLU 40...) y cada vez leían 8–16 KB del disco. Ahora `dc_cdcache.c` los guarda enteros (6 huecos, ≤64 KB) y `LoadPerRaceDroneStuff` los libera al terminar (`DCCacheSmallFree`). Bytes leídos 15,5 → 14,8 MB; en Flycast la carga pasa de 13,45 a 13,38 s, RAM libre 20 KB menos. La ganancia real está en la consola: unas 200 búsquedas del láser menos.
- Lo demás que se lee (NEWCITY2.TWT 2,4 MB, NEWC.TWT, coches, fuentes) se lee una vez; no hay más relecturas grandes.

## Imágenes `.TIF` sueltas agrupadas: `-BundleTif` (2026-12-15)

La carga abre unos 381 `.TIF` (3,1 MB; 132 distintos, algunos hasta 24 veces). `make-cdi.ps1 -BundleTif` junta esos 132 en `LOAD.BIN` (1,8 MB), con la ventana de lectura de LOAD.BIN en 32 KB. En Flycast sale peor: 14,25–14,36 s contra 13,38 s, porque Flycast cobra por byte, no por búsqueda, y la ventana trae TIF que esa carga no usa. Apagado por defecto. Para probarlo en consola real: `build-dc/carpocalypse2-tifbundle.cdi` contra `build-dc/carpocalypse2.cdi`.
