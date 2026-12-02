# Dreamcast: plan de mediciones y LODs de pista

Documento para continuar el trabajo en otra PC. Estado al commit `28e1f4f` (rama `dreamcast-port`).

## Objetivo

- **Dibujar hasta 3x la distancia actual sin perder performance** (mismo tiempo de CPU por cuadro que hoy a 1x).
- Que las listas del PVR no se llenen (opaca: 448 KB útiles; translúcida: 96 KB).
- Que entre en la RAM de 16 MB.
- La distancia de dibujo actual **no se cambia** hasta cumplir lo anterior.

## Reglas del proyecto

- El código crítico de rendimiento va en ensamblador SH4, con su referencia en C y registrado con `c2_dc_asm()` (`cmake/DreamcastAsm.cmake`).
- Las pruebas finales se hacen en Flycast con MMU estricta e intérprete (sin dynarec).
- No usar ni versionar datos del juego original: las herramientas los leen de una instalación local.

## Estado actual

Culling ya implementado: outcodes por triángulo, prueba de volumen por grupo, objetos de menos de ~3 px, triángulos diminutos, translúcidos lejanos, columnas de cerca a lejos con corte al 80% de la lista, yon limitado al fin de la niebla.

**No hay LOD de pista.**

### Mediciones ya hechas

Flycast con intérprete, build sin strict con piloto automático, modos alternados cuadro a cuadro (15 ventanas de 20 cuadros por modo), nivel de la primera carrera. Solo el dibujo del mundo:

| Promedio por cuadro | Sin culling | Con culling (1x) | Culling + 1,5x |
|---|---|---|---|
| Lista opaca | 120 KB | 91 KB | 107 KB |
| Lista opaca, pico | 373 KB | 274 KB | 301 KB |
| Lista translúcida | 8,7 KB | 7,2 KB | 9,8 KB |
| Tiempo de CPU | 69,7 ms | 66,5 ms | 81,5 ms |

Conclusiones:

- A 1,5x la lista entra; **el límite es el CPU**.
- Los tiempos de Flycast sirven para comparar modos, no como FPS de consola. El tiempo de render del PVR no se mide.
- El piloto automático **no repite la carrera** (cambian rivales y posiciones). Comparar corridas separadas no sirve: hay que alternar los modos dentro de la misma corrida.
- El "sin culling" seguía calculando outcodes, así que el ahorro real de CPU puede ser algo menor.

### Datos del nivel

`DATA/RACES/newcity1.TWT`, archivo `NEWCITY1.DAT`: 249 modelos, 18.878 caras, mediana 38 caras por modelo, máximo 505. Incluye columnas de pista y accesorios.

## Preparar la otra PC

1. DreamSDK R4 (sh-elf-gcc, KallistiOS, mkisofs, cdi4dc).
2. Python 3 con Pillow.
3. Instalación del juego (carpeta con `DATA`).
4. Flycast, en una copia privada para pruebas, con `emu.cfg`:

   ```ini
   [config]
   Debug.SerialConsoleEnabled = yes
   Dynarec.Enabled = no
   aica.Volume = 0
   rend.vsync = no
   ```

5. Build de medición:

   ```bash
   cmake -S . -B build-dc -G Ninja -DCMAKE_BUILD_TYPE=Release \
     -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/dreamcast.cmake -DCARPOCALYPSE2_DC_AUTOPLAY=ON
   cmake --build build-dc
   ```

6. Disco:

   ```powershell
   .\make-cdi.ps1 -Game '<carpeta del juego>' -Sdk '<DreamSDK>' -Build build-dc
   ```

El script que corre Flycast oculto y captura la consola serie (`build-dc-strict/run_c2.ps1`) **no está en git**. Hay que copiarlo de la PC original o escribir uno nuevo, idealmente en `tools/dreamcast/`.

No correr dos sesiones de build o prueba sobre la misma carpeta: se pisan el disco y se cierran el Flycast entre sí.

## Tareas

### Fase 1: medir a 3x

Instrumentación **temporal**, en una copia del árbol; no se commitea.

- [ ] Alternar cuatro modos, uno por cuadro:
  - 0: como hoy (1x).
  - 1: 3x completo.
  - 2: 3x sin dibujar las columnas lejanas.
  - 3: 3x, y en las columnas lejanas se descarta lo que mida menos de ~16 px (`gDCSizeCull = 8`).
- [ ] 3x significa multiplicar el yon de la cámara y el inicio y fin de la niebla (`DCStartWorldFog`, `DCClampYonToFog` en `graphics.c`). Aplicar el yon **después** de dibujar el cielo, o su modelo se reconstruye en cada cuadro.
- [ ] "Columna lejana": centro de la columna más allá de la distancia visible a 1x (`yon * gYon_factor`), en `RenderTrack` (`brucetrk.c`).
- [ ] Medir por separado pista cercana, pista lejana y resto: tiempo, grupos, vértices, caras y bytes de lista opaca.
- [ ] Contar columnas dibujadas y columnas cortadas por lista llena.
- [ ] El timer de KOS (`timer_us_gettime64`) es inline: usar un wrapper en un archivo que incluya `<kos.h>`.
- [ ] Correr al menos 15 ventanas por modo y promediar.

Respuestas que tiene que dar:

1. ¿Cuánto cuesta 3x sobre 1x (modo 1 menos modo 0)?
2. ¿Cuánto es el piso (modo 2)? Si ya el modo 2 supera al modo 0, el LOD de pista solo no alcanza.
3. ¿El costo lejano es de vértices, de grupos de material o de objetos (autos, peatones, accesorios)?
4. ¿Se llena la lista opaca a 3x?

### Fase 2: analizar el nivel (herramienta `tools/dreamcast/lod.py`, modo informe)

- [ ] Leer TWT y DAT. `tools/dreamcast/peds.py` ya tiene `twt()` y `chunks()`.
  - Chunks: `0x36` modelo, `0x17` vértices, `0x18` UVs, `0x35` caras, `0x16` lista de materiales, `0x1a` material por cara, `0x15` pivote, `0x00` fin. Enteros y floats big-endian. Ver `src/brender/core/v1db/v1dbfile.c` y `chunkids.h`.
- [ ] Leer `.ACT` para saber qué modelos son columnas (nombre `"X Z"`) y cuáles accesorios (`&NN...`).
- [ ] Informe por columna: caras, vértices, grupos de material, caras chicas, área.
- [ ] Estimar cuánto se puede reducir y cuánta RAM costarían los LODs.

### Fase 3: generar LODs

Solo si las fases 1 y 2 muestran que alcanza.

- [ ] Generar en la PC al armar el disco (integrar en `make-cdi.ps1`), nunca en la consola.
- [ ] Un modelo LOD por columna, solo para dibujar. Colisión, destrucción y daños siguen usando el original (usan índices de caras).
- [ ] **No mover los bordes entre columnas** (evita grietas).
- [ ] Colapsar aristas respetando material y continuidad de UVs.
- [ ] Quitar piezas chicas (barandas, carteles, detalles).
- [ ] **Unir grupos de material** a lo lejos (atlas o color plano) si la fase 1 dice que el costo es por grupo.
- [ ] No tocar materiales especiales: agua, rompibles, animados (funks, groovidelics).
- [ ] Prueba de la herramienta: bordes idénticos, sin caras degeneradas, índices válidos.

### Fase 4: integrar en el juego

- [ ] Cargar los LODs junto al nivel (`brucetrk.c`).
- [ ] Elegir original o LOD en `RenderTrack` según la distancia, con histéresis para que no parpadee.
- [ ] Hacer el cambio donde la niebla ya sea densa.
- [ ] Medir RAM libre en build strict (en la última corrida quedaban cerca de 1 MB, mínimo ~900 KB).
- [ ] Repetir la medición de la fase 1.
- [ ] Prueba final en strict e intérprete, revisando capturas en busca de huecos y saltos.

## Criterios de éxito

| Criterio | Meta |
|---|---|
| Tiempo de CPU del mundo a 3x | No mayor que hoy a 1x (referencia: ~66 ms en Flycast; volver a medir en la PC nueva) |
| Lista opaca, pico | Menos de 358 KB (80%), sin columnas cortadas |
| RAM libre mínima | Positiva con margen en las dos carreras seguidas |
| Visual | Sin grietas ni saltos notorios |

Si 3x no se puede, informar la distancia máxima que cumple la meta (por ejemplo 2x o 1,5x).

## Riesgos

- El modo 2 puede mostrar que lo caro no es la pista lejana (objetos, autos, costo fijo por actor).
- Edificios de pocos polígonos: simplificar mallas rinde poco.
- La RAM puede no alcanzar para LODs de todas las columnas; habría que generar solo las que más cuestan.
- Cada nivel es distinto: medir al menos uno de ciudad y uno abierto.

## Resultados fase 1 (newcity1, primera carrera)

Build `-DCARPOCALYPSE2_DC_LODTEST=ON` (`src/carma2/platform/dreamcast/dc_lodtest.c`), Flycast intérprete sin MMU, 140 ventanas de 20 cuadros por modo. Tiempo = dibujo del mundo (de `BrZbsSceneRenderBegin` a `End`), solo sirve para comparar modos.

| Promedio por cuadro | 0: 1x | 1: 3x | 2: 3x sin columnas lejanas | 3: 3x, lejos sin lo < 16 px |
|---|---|---|---|---|
| Tiempo del mundo | 9,5 ms | 18,7 ms | 7,5 ms | 16,6 ms |
| Columnas cercanas / lejanas | 14 / 12 | 14 / 53 | 14 / 0 | 14 / 53 |
| Grupos / vértices / caras (todo) | 346 / 4698 / 3019 | 685 / 9438 / 5932 | 270 / 3758 / 2431 | 578 / 7819 / 5088 |
| Lista opaca (final) / pico | 96 KB / 105 KB | 151 KB / 169 KB | 86 KB / 94 KB | 140 KB / 157 KB |
| Lista translúcida (final) | 7,7 KB | 27 KB | 6,8 KB | 16 KB |

Respuestas:

1. **3x cuesta +9,1 ms** sobre 1x (casi el doble).
2. **El piso (modo 2) es 7,5 ms, por debajo de 1x (9,5 ms)**: el LOD de pista sí puede alcanzar. Presupuesto de las columnas lejanas a 3x: ~2,0 ms.
3. El costo lejano **va con las caras** (~3,2 µs por cara; ajuste g+f: ~5 µs por grupo + ~2,6 µs por cara). Los grupos de material pesan poco. Descartar lo menor de 16 px (modo 3) solo ahorra 2,1 ms de 9,1.
4. La lista opaca **no se llena a 3x** (pico 169 KB de 448 KB; `cutfull` = 0). La translúcida sube a 27 KB de 96 KB.

Meta para el LOD: las columnas lejanas a 3x pasan de ~3.500 a ~630 caras (18 %), es decir ~12 caras por columna.

Datos del nivel (`tools/dreamcast/lod.py`): 212 columnas con 17.820 caras, 2.211 grupos de material (8 caras por grupo) y 2.832 caras de menos de 0,05 m²; 37 accesorios con 1.058 caras.

## Resultados fase 3 (LOD de pista) y RAM

Implementado: `tools/dreamcast/lod.py --gen` (lo llama `make-cdi.ps1` sobre cada `RACES\*.TWT`) agrega `<NIVEL>L.DAT` con un modelo `L<nombre>` por modelo de columna. `brucetrk.c` (`DCFarModelFind`, `DCTrackAdd`) cambia, solo mientras se dibuja, el modelo de los actores de una columna que está más allá de la distancia de dibujo original; `graphics.c` tiene `gDCLodMult` (1 = como el juego original; la medición lo pone en 3).

- **Colapso de aristas (meshoptimizer) no sirve aquí**: de 17.820 a 15.270 caras. Las columnas son polígonos sueltos, no mallas. Lo que rinde es **quitar caras chicas** (menos de N m², sin mover vértices, así no hay grietas entre columnas). `C2_LOD_AREA` fija N: 4 m² deja el 25 % de las caras del nivel; 12 m², el 14 %.
- La geometría de la mayoría de las columnas cuelga de actores hijos, no del actor de la columna: el cambio de modelo recorre todos los hijos.

Medición (140 ventanas por modo; modo 2 = 3x con modelos lejanos):

| Por cuadro | 1x | 3x completo | 3x, lejos con LOD | 3x sin lejos (piso) |
|---|---|---|---|---|
| Mundo, N = 4 m² | 10,0 ms | 20,9 ms | 17,7 ms | 7,8 ms |
| Mundo, N = 12 m² | 9,0 ms | 15,6 ms | 12,8 ms | 7,2 ms |
| Caras lejanas, N = 12 | 536 | 2.615 | 1.073 | 0 |
| Lista opaca, pico (N = 12) | 95 KB | 143 KB | 104 KB | 84 KB |

**La meta (3x sin pasar del tiempo de 1x) no se cumple solo quitando caras chicas**: queda a +3,8 ms con N = 12. Con N = 12 la distancia que sí se acerca sería ~2x (a verificar con `gDCLodMult = 2`). Faltan por probar: dos niveles de LOD, quitar también los accesorios lejanos y las columnas sin LOD (un 25 % de las lejanas no tiene modelo reducido). Falta revisar el aspecto con capturas (agujeros, saltos).

### RAM durante la carga de la carrera (RAM libre de 16 MB)

Con `PrintMemoryDump` (que estaba vacío) en el log serie del build `LODTEST`:

| Paso | RAM libre |
|---|---|
| Menú principal listo | 7,8 MB |
| Inicio de `LoadTrack` | 7,5 MB |
| Texturas, materiales y modelos de la pista cargados | 3,4–3,8 MB (−3,7 a −4,0 MB; modelos preparados 1,4 MB, vértices 0,9 MB) |
| Columnas extraídas (`ExtractColumns`) | 1,6–1,9 MB (−1,6 MB; caras 2,0 MB, vértices 1,6 MB asignados) |
| Después de liberar temporales | 3,5 MB |
| Tu auto | −0,4 MB |
| Cada rival (5) | −0,27 a −0,36 MB |
| Entrando al juego | 1,5 MB |

Candidatos: lo asignado en `ExtractColumns` (1,6 MB, parte transitoria), los modelos de los rivales (1,4 MB entre 5) y los modelos preparados de la pista (1,4 MB). No se cambió nada de RAM todavía.
