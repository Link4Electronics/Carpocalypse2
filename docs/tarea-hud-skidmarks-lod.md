# Tarea: HUD en PVR, skidmarks/resortes, medir niveles y LOD

Rama `dreamcast-port`. Hacer en este orden y no saltar pasos. Responder siempre en español.

## Reglas

- Pruebas siempre ocultas: Flycast en un escritorio oculto y con volumen 0 (`-Hidden`, `config:aica.Volume=0`). Nunca abrir ventanas visibles.
- Capturas solo con F12 enviado por PostMessage a la ventana oculta, unos 75 s después de arrancar. Las capturas quedan en `%USERPROFILE%\Pictures\Screenshots\Flycast-*.png`.
- Si algo falla visualmente, capturar enseguida. Nada de desvíos.
- Hacer todo lo pedido, sin recortarlo.
- Código asm: nunca revertirlo.
- Hacer commit o push solo cuando el usuario lo pida.

## Entorno

Herramientas en `G:` (DreamSDK y Flycast). Antes de descargar nada, comprobar si ya está ahí.

```sh
export KOS_BASE=/g/DreamSDK/opt/toolchains/dc/kos KOS_CC_BASE=/g/DreamSDK/opt/toolchains/dc/sh-elf \
  PATH="/g/DreamSDK/mingw64/bin:/g/DreamSDK/usr/bin:/g/DreamSDK/opt/toolchains/dc/sh-elf/bin:$PATH"
cmake --build build-dc-lod          # build de prueba (autoplay)
powershell.exe -NoProfile -ExecutionPolicy Bypass -File make-cdi.ps1 -Build build-dc-lod -Pvs '^$'
rm -f build-dc-lod/dc-serial.txt
powershell.exe -NoProfile -ExecutionPolicy Bypass -File tools/dreamcast/run_flycast.ps1 \
  -Cdi build-dc-lod/carpocalypse2.cdi -Flycast G:/FlycastTest/flycast.exe \
  -FlycastArgs '-config Dynarec:Enabled=yes -config config:aica.Volume=0' \
  -Out build-dc-lod/dc-serial.txt -Seconds 120 -Hidden
```

- `make-cdi.ps1` está en la raíz del repo, no en `tools/`. Llamarlo siempre con `powershell.exe -File`.
- ISO final para consola: `cmake --build build-dc`, luego `make-cdi.ps1 -Build build-dc -Iso`. El resultado es `build-dc/carma2-dma.iso`.

## Estado de partida

- Hoy, en NEWCITY2, al empezar la carrera quedan unos 2.4 MB de RAM libres. El contador del juego marca 2299K durante la carrera. El objetivo es tener 2–3 MB o más en todos los niveles.
- Ya hecho:
  - Los índices de usuario de los modelos estáticos se descartan (`prepmesh.c`, `DCPreparedDropUserIndices`).
  - Se marcan los vértices blancos (`gDCWhite_vertex_colours`).
  - Se liberan los píxeles de las texturas de efectos después de subirlas (`sbuffer.c`, `DrawnOnly`).
  - Los modelos LOD lejanos se fusionan con los cercanos (`brucetrk.c`, `DCFarModelsMerge`/`DCFarPrepare`; `gstored.c`, `gDCFar_groups`, `unused_0x22`/`nedges`).
- Tamaños de estructuras en DC:
  - `br_vertex`: 28 bytes (en PC son 40).
  - `br_face`: 36 bytes (en PC son 40).
  - `fmt_vertex`: 20 bytes.
  - `v11face`: 16 bytes.

## 1. HUD dibujado por el PVR

Hoy la CPU pinta el HUD en un back buffer de 640×480 en 565 (`hVideo->lockedPixels`, 600K, se reserva en `src/brender/drivers/dcrend/devpixmp.c:224`). Ese buffer se sube como overlay con color clave en `src/brender/drivers/dcrend/video.c`: `DCVideoSceneBegin` lo limpia y `UploadOverlay`/`UploadKeyed` lo suben, en ambos casos solo los bloques marcados en `gDCHudDirty`.

Objetivo:
- **En carrera**, el HUD se dibuja con primitivas PVR: cuadrados con textura para sprites y fuentes, y polígonos para rectángulos y líneas. El buffer de 600K se libera al entrar a la carrera.
- **En menús**, el buffer se queda: los menús pintan pantallas completas y lo necesitan.

Pasos:
1. Hacer un inventario de todas las rutas por las que el HUD escribe en el back buffer:
   - `DRPixelmapRectangleMaskedCopy` y otras copias;
   - fuentes y texto;
   - `BrPixelmapLine`/`Fill`;
   - el mapa;
   - los rectángulos oscurecidos de los mensajes (`DimRect`);
   - `PurgeRect`.
2. Convertir cada ruta a una lista de primitivas PVR que se manda en la lista translúcida/punch-through después de la escena 3D. Los sprites y las fuentes van a texturas en VRAM, con el color clave convertido en alfa. Vigilar la VRAM libre.
3. Liberar `lockedPixels` en carrera y reservarlo de nuevo al volver a los menús, sin fugas ni fragmentación.
4. Medir el tiempo de frame y la RAM libre, antes y después.
5. Verificar con capturas ocultas:
   - HUD completo: tiempo, daños, mapa, mensajes, créditos;
   - pausa;
   - menús;
   - pantalla de guardado.

   Los elementos tienen que quedar alineados, sin bordes del color clave y con la transparencia correcta.

## 2. Skidmarks y resortes (repulsor) estirados en un eje

Síntoma: las marcas de frenada y el efecto del resorte repulsor se estiran en un solo eje.

Hipótesis: el mismo error que ya se corrigió en `crush.c` `FUN_004f39a0`. Ese código armaba geometría a mano con los tamaños del PC (0x28 por vértice, 40 por cara) en vez de `sizeof(br_vertex)`/`sizeof(br_face)` del DC.

Pasos:
1. Revisar el código de skidmarks y del repulsor (buscar `skid`/`repuls` en `src/carma2/common/`: `car.c`, `crush.c`, `depth.c`, `powerups.c`, `pedestrn.c`).
2. Buscar strides fijos, offsets numéricos y accesos con `+0x..` sobre vértices o caras. Revisar también las matrices: un escalado que se aplica en un solo eje.
3. Corregir usando campos tipados y `sizeof`.
4. Verificar con una captura oculta de una frenada fuerte y otra del resorte en acción.

## 3. Medir todos los niveles y optimizar sus LOD

1. Para cada nivel, correr la build autoplay oculta y anotar:
   - RAM libre al empezar la carrera (la línea `PrintMemoryDump` y el contador del juego);
   - la línea `[far] N far models merged into their near ones, X of their Y faces found`.
2. Hacer una tabla con nivel, RAM libre, modelos fusionados y % de caras encontradas.
3. Atacar los niveles por debajo de 2 MB y los que tengan un % de caras bajo. Revisar por qué no fusionan:
   - modelos cercanos que conservan `vertex_user` o tienen caras;
   - el L-modelo generado por `tools/dreamcast/lod.py` no coincide con el cercano.

   Ajustar `lod.py` o `DCFarPrepare` según corresponda.
4. Hacer una captura oculta mirando a lo lejos por una calle larga en cada nivel, para confirmar que no hay huecos en el horizonte.
5. Comprobar que cada nivel termina una carrera completa sin crash, `BADMAT` ni `BADFACE`.

## Al terminar

- Generar la ISO DMA de release.
- Informar en español:
  - la tabla de RAM por nivel;
  - la ganancia de tiempo de frame del HUD;
  - lo que quedó sin verificar.

## Avance (4/12/2026)

Pruebas en la PC con las herramientas en `D:`. `run_flycast.ps1` ahora acepta `-Shots 40,75` (F12 en el escritorio oculto).

Línea base NEWCITY2 (`build-dc-lod`, autoplay): 32–35 FPS, 2223K de RAM libre, 529K de VRAM libre, `[far]` 127 modelos fusionados (9714 de 9744 caras).
### Inventario de escritura del HUD en el back buffer (punto 1.1)

- Píxeles a mano (avisan con `DCHudDirty`): `graphics2.c` (blitters), `graphics.c` (puntos del mapa y copias escaladas), `font.c`, `spark.c`, `displays.c`, `flicplay.c`, `utility.c`, `network.c`.
- Vía BRender (`pmmem.c` marca solo): `BrPixelmapLine` (`displays.c`, `graphics.c`, `replay_callbacks.c`, `timer.c`), `RectangleFill`/`Fill`, `RectangleCopy`/`Copy`, `BrPixelmapText`.
- Texto y sprites del juego: `DRPixelmapText`, `DRPixelmapRectangle*`, `DRPixelmapCopy`.
- `DimRect`/`DimAFewBits` leen el back buffer: en PVR tienen que ser un cuadrado translúcido.
- VRAM: con 529K libres, los sprites del HUD solo entran con holgura si en carrera también se libera la textura overlay (otros 600K de VRAM).

### Funciones a convertir (hecho: `DRPixelmapText` en carrera, vía `DCHudSprite` en `video.c`; el resto pendiente)

- `font.c` `DRPixelmapText` (glifos 16 bits, negro transparente, en columna o en fila).
- `graphics2.c`: `DRPixelmapRectangleMaskedCopy`, `FUN_0047bc80`, `FUN_0047d700`, `DRPixelmapBlend75Copy`.
- `graphics.c`: `FUN_0047c670`, `CopyMapToScreen`, `DrawMapSmallBlip`, `DrawArrow`, `DR16BitPixelmapRotatedAndFeatheredCopy`.
- `spark.c` `DrawLine3DThroughBRender` (líneas 3D pintadas en 2D, con profundidad).
- `displays.c` `DimRectangle`/`DimAFewBits` (leen el buffer); `utility.c` `Copy8BitTo16Bit`; `flicplay.c`; `network.c`.
- `pmmem.c`: líneas, rellenos y copias de BRender hacia el back buffer.

Notas de diseño: `video.c` solo refresca el HUD cuadro por medio (`hudSkip`), así que las primitivas deben guardarse y repetirse en el cuadro saltado. Los 600K se liberan solo cuando **todas** las rutas de carrera estén convertidas.

## 4. Look 3dfx: lo que falta (investigado el 4/12/2026)

Comparación de capturas del juego en 3dfx con capturas de Dreamcast y lectura del código. No se cambió código ni se probó nada.

### Ya está
HUD translúcido, filtrado bilineal, niebla por tabla del PVR y sombra translúcida. La sombra es una versión simplificada: negra con alfa, en vez de oscurecer la textura del suelo (`graphics1.c`, `InitShadow`).

### Falta

| Qué | Qué se nota | Dónde |
|---|---|---|
| Iluminación por vértice | Autos y demás modelos marcados como iluminados salen planos, a brillo pleno, sin degradado | `src/brender/drivers/dcrend/gstored.c` (~línea 504): con luces en la escena usa el color de la superficie y no calcula nada por vértice |
| Mipmaps | Las texturas lejanas titilan al moverse | `dcrend/sbuffer.c` (~línea 248) |
| Mapas de entorno | Se pierden los reflejos de vidrios y cromados donde el juego los use | `dcrend/gstored.c` (~línea 400): usa las UV del modelo |

### Orden y costos
1. **Iluminación primero**: es lo que más cambia el aspecto de los autos. Va en ensamblador SH4, con modo C para depurar. NEWCITY2 está en 28–35 FPS con CPU al 99 %: medir antes y después.
2. **Mapas de entorno**.
3. **Mipmaps al final**: ocupan alrededor de un tercio más de VRAM por textura y quedan unos 500K libres.

### Sin comparar
- Agua, humo y sangre.
- Cielo: una captura de Dreamcast lo muestra casi negro. Falta saber si el nivel es así o es un fallo; comparar con una captura 3dfx del mismo lugar.

### Medido en carrera (NEWCITY2, autoplay)

Escriben en el buffer o en imágenes intermedias: `pmmem.c` (`copyBits`, `copyTo`, `rectangleCopyTo`, `rectangleFill`, `line`, `fill`, `pixelSet`), `DrawArrow`, `DR16BitPixelmapRotatedAndFeatheredCopy` y `DRPixelmapRectangleMaskedCopy`.

En las muestras, `DRPixelmapRectangleMaskedCopy` no escribió en el back buffer durante la carrera (destinos fuera del buffer), así que convertirla no sirvió. Siguen las rutas de `pmmem.c`.

### Costo de CPU del HUD (Flycast con dynarec, NEWCITY2, 4/12/2026)

Por cuadro: borrar 0,55 ms; subir a VRAM 0,50 ms; desde el fin del mundo 3D hasta presentar, 2,8 ms (incluye el dibujo del HUD y todo lo demás de ese tramo: es una cota superior). Falta medir en consola real.

### Iluminación por vértice (probada el 4/12/2026, apagada)

Implementada en C en `gstored.c` (`DC_VERTEX_LIGHTING 0`). En NEWCITY2 el 84 % de los grupos dibujados están marcados como iluminados (escenario incluido), con una luz direccional. Con la caché de 256 grupos las capturas dieron 18–19 FPS y no se vio diferencia clara en el auto. Para activarla: guardar las normales con cada modelo al prepararlo, medir su RAM, comparar contra una captura 3dfx y pasar el cálculo a asm.

### Iluminación por vértice, activada solo en autos (4/12/2026)

`gstored.c` + `sh4/light.S`. Normales por grupo guardadas hasta salir de la carrera (unos 45 KB en NEWCITY2). Costo medido del cálculo en asm: 1,4 a 2,2 % del tiempo de CPU (unos 0,19 µs por vértice), sin contar el primer cálculo de normales ni las caras recortadas. Materiales de autos: ambiente 0,6, difusa 0,2 (efecto suave).

Pendiente: el escenario también está marcado como iluminado (ambiente 0,1–0,3) pero con esta fórmula queda mucho más oscuro que en las capturas 3dfx, así que se excluye (`DC_LIT_MIN_KA`). Falta comparar el auto contra 3dfx desde el mismo punto y probar en consola.

### Lo que queda por CPU en carrera, medido dentro del back buffer (4/12/2026)

NEWCITY2, autoplay, solo escrituras en pantalla (`DRPixelmapText` ya va por PVR):

| Función | Qué es | Llamadas | Píxeles |
|---|---|---|---|
| `pmmem` `copyBits` | letras de BRender (incluye el medidor en pantalla) | 132058 | 5,4 M |
| `DrawArrow` | flechas del mapa | 53316 | 53 K |
| `pmmem` `line` | líneas | 11819 | 1,1 M |
| `pmmem` `rectangleFill` | barras y fondos | 7402 | 8,3 M |
| `pmmem` `pixelSet` | puntos | 5924 | 6 K |
| `DR16BitPixelmapRotatedAndFeatheredCopy` | mapa rotado | 1481 | 4,5 M |

Los paneles del HUD no aparecen: no se pintan en el back buffer. Pausa, oscurecidos, animaciones y chispas 2D no salieron en esta corrida y falta provocarlos.

Orden de conversión: `copyBits` primero (queda arriba de todo); los rellenos van junto o después, porque si no taparían las letras. Luego líneas, puntos, flechas y el mapa. Subir `HUD_QUADS` (256).

### Letras y rellenos de BRender al PVR (2026-12-04)

- `copyBits` (letras) y `rectangleFill` pasan por `gDCHudBits` / `gDCHudFill` (pmmem.c, instalados en dcrend/video.c).
- Medido en NEWCITY2 (90 s, dynarec): ~144 quads por cuadro (antes ~56) y 77 texturas. Letras correctas en las capturas.
- Rellenos: 0 quads por cuadro en esa corrida. La ruta está compilada pero **sin verificar**; falta saber si los rellenos de carrera son de color 0 (borrados, siguen por CPU) u ocurren antes de `gDCRaceFrame`.
- Faltan: líneas, puntos, flechas, mapa rotado, pausa/oscurecidos/flic/chispas; liberar el buffer de 600K. Sin medición de FPS.

### Líneas, puntos, flechas y minimapa (2026-12-04)

- Rellenos: en carrera son todos de color 0 (borrado del medidor, 136x11), así que no hay nada que dibujar en el PVR. La ruta queda para colores opacos, sin verificar.
- Puntos (`pixelSet`, flechas, puntos del mapa) y líneas rectas: quads en la capa superior (`gDCHudDot`), uniendo píxeles contiguos.
- Minimapa: la CPU lo sigue rotando, ahora a un buffer temporal que se manda como sprite (capa inferior).
- NEWCITY2, 130 s, dynarec: sin excepciones; minimapa, flechas y marcadores visibles en las capturas.
- Siguen por CPU: líneas diagonales, pausa/oscurecidos/flic/chispas 2D y otros que usan `DCHudDirty`. Falta volver a medir qué escribe en el buffer antes de liberar los 600K. Sin medición de FPS.

### Qué escribe todavía en el buffer en carrera (2026-12-04)

NEWCITY2, 200 s, dynarec, primeras 80.000 llamadas a `DCHudDirty` en carrera (instrumentación temporal, ya quitada):

| Rutina | Llamadas | Píxeles | Qué falta |
|---|---|---|---|
| `rectangleFill` | 11812 | 12,99 M | color 0 (borrados); sin buffer se pueden ignorar |
| `line` | 3800 | 1,39 M | diagonales (o color 0): quad inclinado |
| `DRPixelmapRectangleMaskedCopy` | 2950 | 0,22 M | sprites: pasar por `DCHudSprite` |
| `DrawArrow` | 61438 | 0,06 M | píxeles de color 0 (borrados) |

No aparecieron pausa, oscurecidos, flic ni chispas 2D: la corrida automática no los provoca.

### Sprites con máscara y líneas diagonales (2026-12-04)

- `DRPixelmapRectangleMaskedCopy` va por `DCHudSprite`; las diagonales completas dentro de pantalla por `gDCHudLine` (quad de 1 px). Las recortadas siguen por CPU.
- NEWCITY2, 200 s, dynarec: sin excepciones; mensajes, créditos y minimapa correctos en las capturas. En una (14-31-03) no está la etiqueta "WASTED n/5" y en las otras sí; se supone parpadeo, sin confirmar.
- Siguiente: revisar en el código pausa/oscurecidos/flic/chispas 2D y liberar el buffer de 600K en carrera.

### Inventario de lo que queda para liberar el buffer (2026-12-04, solo lectura de código)

- `DimRectangle` / versión DC (displays.c): lee y oscurece el buffer. En carrera el fondo es transparente (0), así que sobre el mundo no hace nada.
- `PlayNextFlicFrame`: en carrera escribe en texturas (world.c) y en flics de paneles (`gPanel_flic`).
- `CopyMapToScreen` (mapa grande, `gMap_view == 2`): imagen de pantalla completa; necesita el buffer.
- `DrawLine3D` (chispas, spark.c): dibuja en `pRender_screen` con depth buffer. No apareció en las mediciones; sin confirmar en DC.
- `NetFullScreenMessage` (red) y `Copy8BitTo16Bit`: fuera de carrera o en red.
- Liberar los 600K exige soltarlo al empezar la carrera y volver a reservarlo antes de pausa, menús o mapa grande. Una escritura que se escape corrompe memoria. No se hizo.

### Skidmarks y repulsor (2026-12-04)

No era el stride del DC: eran errores de la versión en C respecto del ensamblador original.
- `ConditionallyNoteSkid` (car.c) guardaba el punto de contacto en `prev_skid_pos`; va en `special_start`. Las marcas salían de un punto viejo: tramos de 6 a 11 unidades, con el arreglo el máximo medido es 0,88.
- `MungeRepulseRays` (controls.c) usaba `i` en vez de `j` al armar el anillo del rayo.
- `InitRepulseEffects` (powerups.c) escribía en `p` lo que corresponde a `map` (sin ensamblador para comparar; deducido).
- Sin verificar visualmente: la corrida automática no captó marcas en las capturas ni dispara el repulsor.

### Generación de LODs en paralelo (2026-12-04)

`make-cdi.ps1` corre `lod.py` para varias pistas a la vez (una por núcleo). En esta PC (2 núcleos): 29 s en serie, 20 s en paralelo, 48 archivos idénticos. Las tablas PVS quedan en serie: `pvs.exe` ya usa los núcleos (133 s contra 137 s en 4 pistas).
La medición por nivel (punto 3) sigue pendiente; son 40 carreras (índices 0 a 39 en el menú).

### RAM y modelos lejanos por carrera (2026-12-04)

`build-dc-lod`, autoplay, dynarec, solo hasta el inicio de la carrera, sin PVS en el disco. Medido antes de achicar 95 KB de memoria fija; las 6 que fallan se remidieron después y siguen sin cargar.

| N | Carrera | RAM libre | Modelos fusionados | % de caras |
|---|---|---|---|---|
| 0 | NICE BEAVER | 1910K | 129 | 99.7 |
| 1 | ROCKY TOO | 2370K | 135 | 99.5 |
| 2 | CITY SLICKER | 2092K | 127 | 99.7 |
| 3 | MISSION: BOULDER DASH | 3915K | 135 | 99.5 |
| 4 | TWIN SHRIEKS | **sin memoria** | - | - |
| 5 | CITY OF THE LOST GIBLETS | 2097K | 129 | 99.7 |
| 6 | GET YER ROCKS OFF | 2234K | 141 | 99.6 |
| 7 | MISSION: EYE OF THE BEAVER | 3105K | 127 | 99.7 |
| 8 | HOME SWEET GROAN | 741K | 152 | 99.5 |
| 9 | TIMBER! | **sin memoria** | - | - |
| 10 | STONED AGAIN | 2041K | 140 | 99.6 |
| 11 | MISSION: OUTBREAK! | 4066K | 87 | 98.7 |
| 12 | PISTE OFF | 1877K | 111 | 100.0 |
| 13 | SHOVE THY NEIGHBOR | 567K | 152 | 99.5 |
| 14 | WOODY WOODWRECKER | **sin memoria** | - | - |
| 15 | MISSION: TRUCKING HELL | 3064K | 152 | 99.5 |
| 16 | UNFAIR FUNFAIR | 867K | 109 | 99.2 |
| 17 | SNOW WAY OUT | 1547K | 116 | 100.0 |
| 18 | WEST SIDE GORY | 662K | 152 | 99.5 |
| 19 | MISSION: IN COLD BLOOD | 3850K | 116 | 100.0 |
| 20 | RUNWAY RUNAWAY | 913K | 42 | 95.0 |
| 21 | SCARE DEVIL | **sin memoria** | - | - |
| 22 | BOB SLAY | 1270K | 111 | 100.0 |
| 23 | MISSION: FAIR GRIND | 3034K | 109 | 99.2 |
| 24 | SEAMAN SPLATTER | 2857K | 11 | 99.0 |
| 25 | CON ROD AIR | 828K | 38 | 95.8 |
| 26 | ROLL UP, ROLL OVER... | **sin memoria** | 110 | 99.1 |
| 27 | MISSION: CONTROL FREAK | 3746K | 36 | 95.5 |
| 28 | SHEIK, RATTLE & ROLL | 1072K | 46 | 100.0 |
| 29 | GOING DOWN | 2152K | 11 | 99.0 |
| 30 | AIRPAIN 3 | 605K | 40 | 96.0 |
| 31 | MISSION: HARD CORE | 5331K | 11 | 99.0 |
| 32 | 2 MINUTE WARNING | 1584K | 115 | 99.2 |
| 33 | sand doomed | 796K | 50 | 100.0 |
| 34 | DEFCON FUSED | 1267K | 114 | 99.2 |
| 35 | MISSION: OIL BE BLOWED | 946K | 46 | 100.0 |
| 36 | NUCLEAR ARMS RACE | 1116K | 115 | 99.2 |
| 37 | THE BRUISE BROTHERS | **sin memoria** | 127 | 99.7 |
| 38 | I WANT TO BEREAVE | 508K | 49 | 100.0 |
| 39 | MISSION: CARPOCALYPSE NOW | 4489K | 114 | 99.2 |

Fallos: 4, 9, 14 y 21 al pedir `BR_MEMORY_FACES/72024`; 26 y 37 en `kMem_packed_file`. Falta comprobar si también fallan con el código del último commit.

### Comparación con el último commit (9187988), mismo disco con música
- 4, 9 y 14 tampoco cargan en el commit: ya fallaban antes.
- 21: carga en las dos (libre al final: commit 577 KB, actual 472 KB). La falla anterior del código actual no se repitió.
- 26 y 37: cargan en el commit (447 y 401 KB) y fallan con el código actual. El punto más justo de la carga en el commit era 125 KB y 197 KB.
- El código actual usa ~69 KB fijos más (bss +54 KB, texto +9 KB). Además hay ~120 KB que varían de una corrida a otra antes de la pantalla de inicio (causa sin identificar) y los oponentes cambian: son una sola corrida por caso.
- Ojo: sin ffmpeg el disco se arma sin música, salvo que queden .ADP viejos en `disc/MUSIC`; comparar siempre con el mismo disco.

### Recorte de memoria fija
- Las tablas del HUD (dcrend/video.c, `gHud`) y de las normales (gstored.c, `gNormals`) ahora se piden al usarlas en carrera y se liberan al salir. `bss` queda 1,2 KB sobre el commit (antes +54 KB).
- Con eso cargan 21, 26 y 37: libres 335, 154 y 328 KB (una corrida cada una; margen chico).
- Capturas en la carrera 2: HUD, textos, indicadores y minimapa correctos.
- Siguen sin cargar 4, 9 y 14 (tampoco cargan en el commit; no se volvieron a probar).

### Cuánta memoria les falta a 4, 9 y 14 (medido con 32 MB en Flycast)
Una corrida por carrera; para la prueba se amplió temporalmente el control BADMAT de prepmesh.c.
Punto más bajo llevado a 16 MB (negativo = lo que falta): carrera 4 ≈ -200 KB, 9 ≈ +30 KB (el pico dentro de
la extracción de columnas no se mide), 14 ≈ -400 KB. Hacen falta unos 500 KB para las tres con algo de margen.

Candidatos:
- Modelos del menú (`LoadMenuModels`, ~800 KB), cargados durante toda la carrera. Los usa el menú de pausa:
  liberarlos implica cambiar cómo se ve ese menú en carrera.
- Anillo de música `gRing` (dc_music.c): 128 → 64 KB da 64 KB; la reserva pasa de 4 a 2 s.
- `gTemporary_physics_render_buffer` (220 KB): lo usan física y render; sin analizar cuánto necesita de verdad.

### Alternativa probada: menos peatones articulados a la vez
- Los datos piden hasta 10 cuerpos articulados simultáneos por tipo de peatón (`max_boned_physicing_at_once`,
  pedestrn.c; 5 tipos en las carreras 4, 9 y 14). Cada cupo reserva un objeto de física por hueso.
- Prueba temporal con tope 2 (revertida): 4, 9 y 14 cargan con 16 MB, libres 1315, 1087 y 717 KB (una corrida cada una).
- Estimación sin medir: ~140 KB por cupo; con tope 4 la carrera 14 quedaría en unos 400 KB libres.
- No probado: qué pasa en juego cuando se atropella a más peatones que el tope.
- Otras opciones sin probar: modelos del menú (~800 KB), anillo de música (64 KB), fusionar las tablas de
  menús de red que no se usan en Dreamcast (~80 KB fijos).

### Límite de 4 peatones y sin red (2026-12-05)
- `max_boned_physicing_at_once` tope 4 en Dreamcast; netgame/network/menús de red reemplazados por
  `common/dc_nonet.c` (text -14 KB, bss -89 KB).
- Cargan: 4 (libres 1357 KB), 9 (1088), 14 (808), 26 (620), 2 (2358). Una corrida cada una.

### Modelos del menú
- Las 30 formas de animación de los paneles ahora son solo arreglos X/Y (`DCMenuPose`, interface.c):
  `LoadMenuModels` pasa de 821 KB a 118 KB. Carrera 14: libres 808 → 1423 KB.
- Capturado un menú (Single Player) en Flycast: paneles correctos. No capturadas las transiciones ni la pausa.
- Los fondos del menú no se tocaron: son texturas VQ en memoria de video, no ocupan RAM en carrera.

## Menús (2026-12-05)

- Compra de autos: los autos salían detrás del fondo (profundidad 0,2-0,7 contra 1,5 de los paneles). `gDCDepthBoost` (gstored.c) los adelanta; sin verificar en pantalla.
- Opciones y Gráficos: completos en Flycast (`pvr.rend=6`; el 3, OpenGL por píxel, dibuja mal en esta PC). La falla de la consola real sigue sin reproducir.

- Causa de la falla en la consola: la lista translúcida del PVR (96 KB por cuadro) se llenaba; Gráficos pide 105 KB y Controles 99. Ahora 128 KB (+64 KB de RAM). Con eso aparecen las últimas líneas.
