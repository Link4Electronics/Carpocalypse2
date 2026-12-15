# Dreamcast: plan de culling, PVS y LODs de pista

Plan único para continuar en otra PC (reemplaza a `dc-lod-plan.md` y `cullin-pvs.md`). Estado: rama `dreamcast-port`, después del commit `f33bd84`. La parte de compatibilidad con la consola y BRender es criterio propio, no algo que digan las fuentes.

## Objetivo

- **Dibujar hasta 3x la distancia original sin pasar del tiempo de CPU de 1x** (si 3x no se puede, informar la distancia máxima que cumple: 2x, 1,5x).
- Que las listas del PVR no se llenen (opaca: 448 KB útiles; translúcida: 96 KB).
- Que entre en la RAM de 16 MB, con margen en carreras seguidas.
- La distancia de dibujo del juego **no se cambia** (`gDCLodMult` = 1) hasta cumplir lo anterior.

## Reglas del proyecto

- El código crítico de rendimiento va en ensamblador SH4, con su referencia en C, registrado con `c2_dc_asm()` (`cmake/DreamcastAsm.cmake`) y con un test de equivalencia en el estilo de `tools/tests/sh4_*.c` (`tools/tests/sh4_run.sh`).
- Las pruebas finales son en Flycast con MMU estricta e intérprete (sin dynarec).
- No usar ni versionar datos del juego original: las herramientas los leen de una instalación local.
- Las herramientas que generan datos (LODs, PVS) corren en el PC al armar el disco (`make-cdi.ps1`), nunca en la consola.
- No correr dos sesiones de build o prueba sobre la misma carpeta de build.

## Lo que hace el hardware

- El PVR2 descarta caras traseras y triángulos diminutos, y resuelve la superficie oculta por tile antes de texturizar. El overdraw casi no pesa.
- KOS no transforma nada, solo recibe polígonos. Todo lo que reduzca el trabajo de CPU antes de enviar el polígono lo tiene que hacer el juego.

## Métodos y estado

| Método | Compatible | Estado |
|---|---|---|
| Frustum por objeto o grupo (esfera o caja) | Sí, barato en SH4 | Hecho (volumen por grupo) |
| Outcodes por triángulo | Sí | Hecho |
| Distancia y tamaño en pantalla (objetos de menos de ~3 px) | Sí | Hecho |
| Triángulos diminutos | Sí | Hecho |
| Yon y niebla como distancia máxima | Sí | Hecho |
| Translúcidos lejanos | Sí | Hecho |
| Orden de cerca a lejos con corte al 80 % de la lista | Sí | Hecho |
| **Frustum por columna** | Sí, barato | **Fase A** |
| LOD por distancia | Sí; los modelos los genera una herramienta, BRender no trae LOD | Un nivel de columnas lejanas hecho (`lod.py`); resto en la **fase E** |
| **Segmentos de pista con PVS precalculado** | Sí; tabla pequeña en RAM | **Fases B y C** |
| Portales | Posible; costo de CPU en ejecución; las ciudades abiertas cumplen mal la condición de celdas cerradas | No se hace |
| BSP con PVS tipo Quake | Posible, pero exige reorganizar la geometría | No se hace |
| Oclusión por software | No recomendado: el SH4 no tiene margen y el PVR ya resuelve la oclusión por píxel | No se hace |
| Oclusión por hardware (queries) | No existe en el PVR2 | No aplica |

## Estado del código de columnas

Sin tabla de visibilidad (ni PVS ni portales). `src/carma2/common/brucetrk.c`:

- **Selección** (`RenderTrack`): proyecta las esquinas del frustum al suelo, las convierte a coordenadas de columna con `XZToColumnXZ`, arma un rectángulo mínimo y lo agranda una columna por lado. Recorre todo el rectángulo. Una columna se salta solo si no existe o si la lista del PVR ya está llena (`TRACK_FULL()`).
- **Dreamcast:** `TRACK_ORDER` recorre de cerca a lejos para que el corte por lista llena pierda lo lejano. `DCTrackAdd` cambia, mientras se dibuja, el modelo de los actores de una columna más allá de `gDCFarDist2` por su modelo `L<nombre>` (de `lod.py`). `gDCLodMult` (en `graphics.c`) escala el yon y la niebla; vale 1 salvo en la medición.
- **Consecuencias:** un rectángulo alineado a los ejes contiene más que el frustum, y las columnas de las esquinas se mandan igual y las descarta después la prueba de volumen del renderer, con parte del trabajo ya hecho. Una columna detrás de un edificio o una colina se dibuja igual, porque nada la declara oculta.

## Preparar la otra PC

1. DreamSDK R4 (sh-elf-gcc, KallistiOS, mkisofs, cdi4dc), Python 3 con Pillow y numpy, y la instalación del juego (carpeta con `DATA`).
2. Flycast en una copia privada con `Debug.SerialConsoleEnabled = yes` y el intérprete (`Dynarec.Enabled = no`, o `-config Dynarec:Enabled=no` en la línea de comandos). Una copia con MMU estricta no corre un build que no sea el estricto (cierra con "SH4 exception when blocked").
3. Build de medición, en una carpeta propia:

   ```bash
   cmake -S . -B build-dc-lod -G Ninja -DCMAKE_BUILD_TYPE=Release \
     -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/dreamcast.cmake \
     -DCARPOCALYPSE2_DC_AUTOPLAY=ON -DCARPOCALYPSE2_DC_LODTEST=ON
   cmake --build build-dc-lod
   ```

   Con el entorno del SDK: `KOS_BASE`, `KOS_CC_BASE` y el `PATH` con `mingw64\bin`, `usr\bin` y `opt\toolchains\dc\sh-elf\bin`.
4. Disco (la primera vez comprime texturas, unos minutos; se puede copiar `build-dc/disc` a `build-dc-lod/disc` para reutilizarlas). `C2_LOD_AREA` (m², por defecto 12) fija el filtro de caras de `lod.py`:

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File .\make-cdi.ps1 -Game '<carpeta del juego>' -Sdk '<DreamSDK>' -Build build-dc-lod
   ```

5. Correr Flycast oculto y capturar la consola serie (`-Out` relativo al directorio actual; sin sonido en los altavoces):

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\dreamcast\run_flycast.ps1 -Cdi build-dc-lod\carpocalypse2.cdi -Flycast '<flycast.exe>' -FlycastArgs '-config Dynarec:Enabled=no' -Out build-dc-lod\dc-serial.txt -Seconds 300 -Hidden
   ```

6. **Cómo se mide** (`src/carma2/platform/dreamcast/dc_lodtest.c`, solo con `CARPOCALYPSE2_DC_LODTEST`): el mundo se dibuja alternando cuatro modos cuadro a cuadro dentro de la misma corrida (el piloto automático no repite la carrera, así que comparar corridas separadas no sirve): 0 = 1x; 1 = 3x completo; 2 = 3x con modelos lejanos; 3 = 3x sin columnas lejanas. Cada 20 cuadros de un modo imprime una línea `[lod] mN ...` con promedios por cuadro (tiempo, columnas cercanas y lejanas, grupos, vértices y caras por zona, bytes de lista, `sw` = columnas con modelo lejano). Con 300 s salen ~140 ventanas por modo; promediar por modo (un script suelto `agg.py`, no está en git). Los tiempos de Flycast sirven para comparar modos, no como FPS de consola.
7. El log serie de cualquier build para Dreamcast imprime `[mem] <paso>: free <KB>` en cada `PrintMemoryDump`; con `LODTEST` agrega los tipos de asignación más grandes entre pasos.

## Mediciones hechas (newcity1, primera carrera)

Instrumentación temporal; el tiempo es el del dibujo del mundo (de `BrZbsSceneRenderBegin` a `End`).

**Culling ya implementado, antes de esta sesión** (promedio por cuadro, solo el mundo):

| | Sin culling | Culling 1x | Culling + 1,5x |
|---|---|---|---|
| Lista opaca | 120 KB | 91 KB | 107 KB |
| Lista opaca, pico | 373 KB | 274 KB | 301 KB |
| Lista translúcida | 8,7 KB | 7,2 KB | 9,8 KB |
| CPU (otra métrica) | 69,7 ms | 66,5 ms | 81,5 ms |

**Fase 1, 3x sin LOD** (140 ventanas por modo):

| | 1x | 3x | 3x sin columnas lejanas |
|---|---|---|---|
| Mundo | 9,5 ms | 18,7 ms | 7,5 ms |
| Columnas cercanas / lejanas | 14 / 12 | 14 / 53 | 14 / 0 |
| Caras (todo) | 3.019 | 5.932 | 2.431 |
| Lista opaca, pico | 105 KB | 169 KB | 94 KB |

- 3x cuesta +9,1 ms; el piso (sin lejanas) queda por debajo de 1x, así que el costo está en las columnas lejanas.
- El costo lejano va con las **caras** (~3,2 µs por cara; ajuste: ~5 µs por grupo + ~2,6 µs por cara). Los grupos de material pesan poco, así que unirlos no es prioridad. Descartar lo menor de ~16 px solo ahorra 2,1 ms de 9,1.
- La lista opaca no se llena a 3x. La translúcida sube a 27 KB de 96 KB.

**Datos del nivel** (`python tools/dreamcast/lod.py <carpeta del juego>`): 249 modelos, 18.878 caras; 212 columnas con 17.820 caras, 2.211 grupos de material (8 caras por grupo) y 2.832 caras de menos de 0,05 m²; 37 accesorios con 1.058 caras. Las caras de menos de 4 m² son el 76 % de las caras y el 12 % del área.

**Fase 3, LOD de un nivel** (modo 2 = 3x con modelos lejanos, `C2_LOD_AREA` = filtro en m²):

| Por cuadro | 1x | 3x completo | 3x con LOD | Piso |
|---|---|---|---|---|
| Mundo, 4 m² | 10,0 ms | 20,9 ms | 17,7 ms | 7,8 ms |
| Mundo, 12 m² | 9,0 ms | 15,6 ms | 12,8 ms | 7,2 ms |
| Caras lejanas, 12 m² | 536 | 2.615 | 1.073 | 0 |
| Lista opaca, pico (12 m²) | 95 KB | 143 KB | 104 KB | 84 KB |

- **No cumple la meta**: a 3x quedan +3,8 ms sobre 1x con 12 m². El presupuesto de las columnas lejanas a 3x sería ~1,8 ms (hoy ~5,4 ms). Con este LOD la distancia que se acerca a la meta sería ~2x (sin medir).
- El colapso de aristas (meshoptimizer) casi no sirve: de 17.820 a 15.270 caras. Las columnas son polígonos sueltos, no mallas conectadas. Lo que rinde es quitar caras chicas sin mover vértices (no hay grietas entre columnas).
- La geometría de la mayoría de las columnas cuelga de actores hijos, no del actor de la columna; el cambio de modelo recorre todos los hijos.
- Hoy ~25 % de las columnas lejanas no tienen modelo reducido (se descartan los modelos donde el filtro quita menos del 10 % de las caras o que no son una columna "X Z").

**RAM durante la carga de una carrera** (libre de 16 MB):

| Paso | RAM libre |
|---|---|
| Menú principal listo | 7,8 MB |
| Inicio de `LoadTrack` | 7,5 MB |
| Texturas, materiales y modelos de la pista | 3,4–3,8 MB (−3,7 a −4,0 MB; modelos preparados 1,4 MB, vértices 0,9 MB) |
| Columnas extraídas (`ExtractColumns`) | 1,6–1,9 MB (−1,6 MB; caras 2,0 MB y vértices 1,6 MB asignados entre pasos) |
| Después de liberar temporales | 3,5 MB |
| Tu auto / cada rival | −0,4 MB / −0,27 a −0,36 MB (5 rivales ≈ −1,4 MB) |
| Entrando al juego | 1,5 MB |

## Tareas

### Fase A: frustum por columna

Costo bajo; dice cuánto queda por ganar con el PVS.

- [ ] **A1. Medir antes de cambiar.** En `dc_lodtest.c` y `brucetrk.c` (macro `TRACK_ADD`), contar por cuadro: columnas del rectángulo, columnas fuera del frustum (círculo o caja en XZ, con margen por la altura de los edificios) y el tiempo que cuesta cada una fuera. Es temporal, bajo `CARPOCALYPSE2_DC_LODTEST`.
- [ ] **A2. Prueba de frustum por columna** en `RenderTrack`, antes de `TRACK_ADD`. Primero en C (referencia), luego en SH4 (`src/carma2/common/sh4/`), registrada con `c2_dc_asm()`.
- [ ] **A3. Test de equivalencia** (`tools/tests/sh4_colcull.c` y su `_ref.h`): el asm y la referencia dan lo mismo en casos límite (cámara dentro de la columna, columna en el borde, ángulos de campo extremos) y ninguna columna visible se descarta.
- [ ] **A4. Repetir la medición** de cuatro modos con A activa. Meta: bajar el tiempo de los modos 1 y 2 sin cambiar la imagen.

Decisión: si A1 muestra que casi no hay columnas fuera del frustum, A2 y A3 no se hacen.

### Fase B: PVS por columna (herramienta en el PC)

- [ ] **B1. `tools/dreamcast/pvs.py`, modo informe.** Reutiliza de `lod.py` y `peds.py` la lectura de TWT, DAT y ACT. Para cada columna origen: puntos de ojo en una grilla en XZ y 2 o 3 alturas (cabina, persecución, saltos). Para cada columna destino: puntos de muestra (vértices y centros de caras grandes). Rayos contra la geometría del nivel con una malla espacial o BVH sencillo en numpy.
- [ ] **B2. Qué ocluye.** Solo caras opacas. Los materiales con transparencia, color clave (vallas, carteles), agua y los que se rompen o se animan no ocluyen; hay que leer los flags del `.MAT` del nivel (`NEWCITY1.MAT`).
- [ ] **B3. Informe:** promedio de columnas visibles según PVS contra las del rectángulo y las del frustum, por nivel. Va a `docs/`. Meta para seguir: ahorro esperado mayor al 25 % de las columnas lejanas; si es menor, se corta aquí.
- [ ] **B4. Conservador:** agregar los vecinos inmediatos de cada columna visible y probar con rayos independientes que ninguna columna con visibilidad directa quede fuera. Tabla de 212 × 212 bits (~5,6 KB) en `newcity1`.
- [ ] **B5. Salida:** `<NIVEL>.PVS` dentro del paquete `RACES\*.TWT`, agregado por `make-cdi.ps1` (la reescritura del TWT ya existe en `lod.py`, función `gen`).
- [ ] **B6. Prueba de la herramienta:** índices válidos, tabla coherente, la columna propia y las vecinas siempre visibles.

### Fase C: PVS en el juego

- [ ] **C1. Carga:** leer `<NIVEL>.PVS` junto con el nivel (`world3.c`, después de `ExtractColumns`). `LoadTrackModels` solo toma `.DAT`, así que hay que abrir el archivo del paquete con la API de `packfile.c`. Liberarlo en `DisposeColumns`.
- [ ] **C2. `RenderTrack`:** saltar las columnas que no estén en el PVS de la columna de la cámara (`XZToColumnXZ`). Combinar con el frustum (A) y el LOD por distancia (`DCTrackAdd`).
- [ ] **C3. Fuera del PVS:** repetición, cámaras especiales y alturas no muestreadas usan el rectángulo completo. Sin archivo `.PVS` (otros niveles) todo queda como hoy.
- [ ] **C4. Variante de menor riesgo** si hay parpadeos: aplicar el PVS solo a las columnas lejanas y dejar las cercanas siempre.
- [ ] **C5. Autos, peatones y accesorios** que cuelgan de una columna que no se dibuja se ocultan con ella; verificar sombras y que no desaparezcan los de la vista cercana.

### Fase E: LODs de pista (segunda vuelta)

Meta: llevar el costo de las columnas lejanas a 3x de ~5,4 ms hacia ~1,8 ms (≈ 18 % de las caras lejanas de hoy sin LOD).

- [ ] **E1. Cobertura.** Listar qué columnas lejanas no tienen modelo reducido y por qué (modelos con otro nombre que "X Z", filtro que quita menos del 10 %, columnas con geometría solo en hijos). Cubrir el ~25 % faltante.
- [ ] **E2. Dos niveles.** `L1<nombre>` (entre 1x y 2x, filtro ~4 m²) y `L2<nombre>` (entre 2x y 3x, filtro 12 a 20 m² o más). `lod.py` genera ambos; `DCTrackAdd` elige por distancia, con histéresis para que no parpadee, y haciendo el cambio donde la niebla ya sea densa. Medir cuánta RAM cuesta cada nivel.
- [ ] **E3. Quitar piezas chicas completas** (componentes conectados pequeños: barandas, carteles, detalles) en lugar de caras sueltas, para reducir huecos visibles con el mismo ahorro.
- [ ] **E4. Accesorios lejanos** (`&NN...`, 37 modelos / 1.058 caras en `newcity1`): no dibujarlos más allá de una distancia que el tamaño en pantalla justifique. Medir cuánto cuestan los accesorios, autos y peatones lejanos (la fase 1 dice que el piso es 7,2 ms; ver si ahí hay costo fijo por actor).
- [ ] **E5. Materiales especiales.** Hoy `lod.py` los reconoce por nombre (`KEEP`: wat, !, lava, slime, fire, glass). Reemplazarlo por los flags reales del `.MAT` (agua, rompibles, animados: funks, groovidelics, transparentes) y no tocar esas caras ni sus modelos.
- [ ] **E6. Unir grupos de material a lo lejos** (atlas o color plano): solo si una medición nueva muestra que el costo por grupo importa. El ajuste de la fase 1 dice que pesa poco.
- [ ] **E7. Pruebas del generador.** `lod.py` ya verifica que cada cara lejana es una cara del original, sin caras degeneradas ni índices inválidos (`check`). Agregar: bordes de columna idénticos entre vecinas (sin grietas) y que la cantidad de caras de cada nivel baje de forma monótona.
- [ ] **E8. Otros niveles.** Correr `lod.py --gen` sobre todos los `RACES\*.TWT` y revisar el resumen de cada uno (hoy solo se midió `newcity1`). Medir al menos un nivel abierto (por ejemplo `desert1`).
- [ ] **E9. Revisión visual.** Capturas de los puntos donde el LOD cambia (huecos, saltos de color o textura), comparadas con LOD apagado.
- [ ] **E10. RAM.** Medir RAM libre mínima en el build estricto con los LODs cargados, en dos carreras seguidas (en la última medición con el build estricto quedaban ~1 MB, mínimo ~900 KB).

### Fase F: RAM durante la partida

No se cambió nada todavía. El log `[mem]` ya permite medir cada paso.

- [ ] **F1. `ExtractColumns` (−1,6 MB):** averiguar cuánto es transitorio y cuánto permanente (`gMr_blendy` agrega vértices y caras de más según el área de textura; `MungeFaces` por columna; 1.688 actores) y reducir lo que sobra.
- [ ] **F2. Modelos de los rivales (≈ −1,4 MB entre 5):** ver qué parte es de choque y daños (copias por vértice) y si se puede compartir o diferir para los rivales lejanos.
- [ ] **F3. Modelos preparados y vértices de la pista (1,4 MB y 0,9 MB):** ver si una parte solo hace falta para colisión y destrucción, y si el modelo original se puede liberar o compactar cuando ya existe el modelo preparado.
- [ ] **F4. Medir con el build estricto** (`CARPOCALYPSE2_DC_STRICT`) la RAM libre mínima antes y después de cada cambio, en dos carreras seguidas.

### Fase D: verificación final

- [ ] Repetir la medición de cuatro modos con A, B, E y 2x o 3x, contra 1x.
- [ ] Capturas en puntos conflictivos (esquinas, cruces, bajo puentes, saltos), comparadas con PVS y LOD apagados, buscando columnas que desaparecen, saltan o abren huecos.
- [ ] Prueba final en Flycast con MMU estricta e intérprete (`CARPOCALYPSE2_DC_STRICT`).
- [ ] Un nivel de ciudad y uno abierto, y la segunda carrera seguida.
- [ ] Si se cumple la meta, exponer la distancia de dibujo en las opciones gráficas (hoy `gDCLodMult` = 1 y no se toca); si no, dejarla en la distancia máxima que cumple.

## Criterios de éxito

| Criterio | Meta |
|---|---|
| Tiempo de CPU del mundo a 3x (o la distancia máxima que cumpla) | No mayor que a 1x (referencia: ~9 ms en Flycast; volver a medir en la PC nueva) |
| Lista opaca, pico | Menos de 358 KB (80 %), sin columnas cortadas |
| Columnas que desaparecen visiblemente | Cero en los recorridos de prueba |
| RAM libre mínima | Positiva con margen en las dos carreras seguidas; PVS ≤ ~10 KB por nivel |
| Visual | Sin grietas ni saltos notorios |
| Generación (LODs y PVS) | Minutos al armar el disco, no horas |

## Orden y decisiones

1. **A1** (medición). Decide si se hacen A2 y A3.
2. **E1 y E4** (cobertura de LOD y costo de accesorios): son baratas y dicen cuánto queda por ganar sin PVS.
3. **B1 a B3** (informe del PVS, sin integrar). Decide si se siguen B4 a B6 y la fase C.
4. **E2, E3 y E5** (dos niveles, piezas chicas, materiales especiales), con A y B ya medidos.
5. **F1 a F3** (RAM), en paralelo con lo anterior mientras no toquen los mismos archivos.
6. Fase D al final, y la exposición de la distancia en las opciones.

## Riesgos

- El costo restante puede no ser de la pista lejana sino de objetos (autos, peatones, accesorios, costo fijo por actor): el piso de 7,2 ms ya lo sugiere.
- En niveles abiertos el PVS puede casi no ahorrar (una tabla casi llena no sirve); el informe de B3 lo dice antes de integrar.
- Un PVS demasiado agresivo hace que columnas aparezcan de golpe: por eso es conservador y con margen de vecinos.
- La prueba de rayos no existe en `lod.py`; hay que escribirla (o reutilizar la lógica de `raycast.c` y `finteray.c`).
- Edificios de pocos polígonos: simplificar mallas rinde poco; quitar caras chicas puede dejar paredes con huecos a la vista.
- La RAM puede no alcanzar para dos niveles de LOD de todas las columnas; habría que generar solo las que más cuestan.
- Cada nivel es distinto y no todos tienen la misma grilla de columnas.

## Fuentes

- [Tile Based Rendering: PowerVR's Solution (AnandTech)](https://www.anandtech.com/show/735/3)
- [PowerVR (Wikipedia)](https://en.wikipedia.org/wiki/PowerVR)
- [KOS pvr.h](https://cadcdev.sourceforge.net/docs/kos-2.0.0/pvr_8h_source.html)
- [Portal rendering (Wikipedia)](https://en.wikipedia.com/wiki/Portal_engine)
- [Culling (gamedev.net)](https://archive.gamedev.net/archive/reference/programming/features/culling/page2.html)

## Resultados de la segunda vuelta (2026-12-02, newcity1)

Build de medición no estricto. Modos nuevos de `dc_lodtest.c`: 0 = 1x sin recorte, 1 = 1x con recorte, 2 = 3x con modelos lejanos sin recorte, 3 = igual con recorte. `python tools/dreamcast/lodagg.py <log>` promedia por modo.

Tiempo del mundo por cuadro:

| Corrida | 1x sin recorte | 1x con recorte | Lejos sin recorte | Lejos con recorte |
|---|---|---|---|---|
| 3x, un nivel de LOD, intérprete | 78,5 ms | 74,8 ms | 120,8 ms | 108,0 ms |
| 3x, dos niveles y accesorios ocultos, intérprete | 70,1 ms | 66,2 ms | 84,7 ms | 78,1 ms |
| 2x, ídem, intérprete | 73,5 ms | 68,7 ms | 76,5 ms | 71,2 ms |
| 2x, ídem, dynarec | 10,9 ms | 10,3 ms | 11,1 ms | 10,3 ms |

- Las diferencias entre PCs se explican por el modo del emulador: con dynarec dan ~10 ms, como las mediciones anteriores. Ninguno de los dos es el tiempo de la consola.
- **A 2x se cumple la meta con dynarec** (igual que 1x con recorte); con intérprete queda 3,6 % arriba. A 3x no (+18 % con intérprete).
- **Fase A hecha** (`DCColumnOutside`, `sh4/colcull.S`, test `tools/tests/sh4_colcull.c` pasa).
- **E2, E4, E5 hechas** (`L`/`M` en `lod.py`, accesorios ocultos lejos, alfa del material). Los materiales animados se siguen reconociendo por nombre. **E1** queda con la regla del 10 %.
- **E3 descartada:** quitar solo piezas enteras saca 14 a 18 % de las caras (por cara: 75 a 86 %).
- **Fase B, informe** (`pvs.py` + `pvs.c`): 212 columnas, visibles 167,6 por muestreo y 196 con vecinas; lejanas que quedarían afuera 8,4 % (23 % sin vecinas); 37 de 31.532 pares visibles según rayos independientes no están en la tabla. **Menor que el 25 % pedido: no se hacen B4 a B6 ni la fase C.**
- RAM libre mínima vista en el build de medición con dos niveles: 745 KB.

Pendiente: revisión visual (E9), E8, fase F, fase D (estricto, dos carreras) y exponer la distancia en las opciones. `gDCLodMult` sigue en 1.
