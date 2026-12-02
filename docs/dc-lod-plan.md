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
