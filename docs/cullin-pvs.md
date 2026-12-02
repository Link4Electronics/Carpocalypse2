# Culling en Dreamcast: métodos compatibles y estado del culling por columnas

Notas de investigación. La parte de compatibilidad con la consola y BRender es criterio propio, no algo que digan las fuentes. Nada de esto fue medido.

## Lo que hace el hardware

- El PVR2 descarta caras traseras y triángulos diminutos, y resuelve la superficie oculta por tile antes de texturizar. El overdraw casi no pesa.
- KOS no transforma nada, solo recibe polígonos. Todo lo que reduzca el trabajo de CPU antes de enviar el polígono lo tiene que hacer el juego.

## Métodos y compatibilidad

| Método | Compatible | Estado en el código |
|---|---|---|
| Frustum por objeto o grupo (esfera o caja) | Sí, barato en SH4 | Hecho (volumen por grupo) |
| Outcodes por triángulo | Sí | Hecho |
| Distancia y tamaño en pantalla (objetos de menos de 3 px) | Sí | Hecho |
| Triángulos diminutos | Sí | Hecho |
| Yon y niebla como distancia máxima | Sí | Hecho |
| Translúcidos lejanos | Sí | Hecho |
| Orden de cerca a lejos con corte al 80% de la lista | Sí | Hecho |
| LOD por distancia | Sí; los modelos se generan con una herramienta, BRender no trae LOD | Columnas lejanas hechas (`lod.py`); resto pendiente (`dc-lod-plan.md`) |
| Segmentos de pista con PVS precalculado | Sí; encaja con pistas lineales; tabla pequeña en RAM | No hecho |
| Portales (cada portal actúa de frustum de la zona siguiente) | Posible; el costo de CPU en ejecución es el punto débil; las ciudades abiertas cumplen mal la condición de celdas cerradas | No hecho |
| BSP con PVS tipo Quake | Posible, pero exige reorganizar la geometría; poco práctico | No hecho |
| Oclusión por software | No recomendado: el SH4 no tiene margen y el PVR ya resuelve la oclusión por píxel | No hecho |
| Oclusión por hardware (queries) | No existe en el PVR2 | No aplica |

## Recomendación

El límite medido es el CPU, no las listas. Lo que más rinde es descartar columnas enteras antes de transformar un solo vértice (frustum por columna, luego PVS por columna), y después el LOD de modelos lejanos. Portales y BSP cuestan más de lo que ahorran en este caso.

## Estado del culling por columnas

No usa ninguna tabla de visibilidad (ni PVS ni portales). Revisado en `src/carma2/common/brucetrk.c`.

**Selección de columnas** (`brucetrk.c:2340-2434`)
- Proyecta las esquinas del frustum al suelo y las convierte a coordenadas de columna con `XZToColumnXZ`.
- Arma un rectángulo mínimo (`min_x..max_x`, `min_z..max_z`) y lo agranda una columna por lado.
- Recorre todo el rectángulo. Una columna se salta solo si no existe o si la lista del PVR ya está llena (`TRACK_FULL()`).

**Lo agregado en la versión Dreamcast** (`brucetrk.c:37-112`)
- `TRACK_ORDER` recorre de cerca a lejos, para que el corte por lista llena pierda lo lejano.
- `DCTrackAdd` cambia el modelo por uno lejano (`L<nombre>`, generado por `tools/dreamcast/lod.py`) cuando la columna pasa de `gDCFarDist2`. Es un LOD, no una prueba de visibilidad.

**Consecuencias**
- Un rectángulo alineado a los ejes contiene más que el frustum. Las columnas de las esquinas se mandan igual a `BrZbsSceneRenderAdd` y las descarta después la prueba de volumen del renderer, con parte del trabajo ya hecho.
- Una columna detrás de un edificio o una colina se dibuja igual, porque nada la declara oculta.

## Mejoras posibles

1. **Barato:** probar cada columna contra los planos del frustum antes de agregarla (círculo o caja en XZ).
2. **PVS:** tabla precalculada de columnas visibles desde cada columna. Para `newcity1` el tamaño sería `ncolumns_x * ncolumns_z` por columna de origen; no se calculó.

## Fuentes

- [Tile Based Rendering: PowerVR's Solution (AnandTech)](https://www.anandtech.com/show/735/3)
- [PowerVR (Wikipedia)](https://en.wikipedia.org/wiki/PowerVR)
- [KOS pvr.h](https://cadcdev.sourceforge.net/docs/kos-2.0.0/pvr_8h_source.html)
- [Portal rendering (Wikipedia)](https://en.wikipedia.com/wiki/Portal_engine)
- [Culling (gamedev.net)](https://archive.gamedev.net/archive/reference/programming/features/culling/page2.html)

## Plan de trabajo: frustum por columna y PVS

Para continuar en otra PC. Estado al commit que sigue a `6b8b09c` (rama `dreamcast-port`): ya están el culling por triángulo y por grupo, el LOD de columnas lejanas (`tools/dreamcast/lod.py`, `DCTrackAdd` en `brucetrk.c`) y la instrumentación de medición (`CARPOCALYPSE2_DC_LODTEST`). Los resultados y el estado están en `docs/dc-lod-plan.md`.

### Objetivo

Dejar de mandar a `BrZbsSceneRenderAdd` las columnas que no se ven, para que dibujar más lejos (2x o 3x la distancia original) no cueste más CPU que hoy a 1x. Referencia medida en `dc-lod-plan.md`: a 3x el mundo cuesta 12,8 ms con LOD (filtro de 12 m²) contra 9,0 ms a 1x; el piso sin columnas lejanas es 7,2 ms. El costo de una columna va con las caras que se mandan, así que descartarlas enteras vale más que simplificarlas.

### Reglas del proyecto

- El código crítico de rendimiento va en ensamblador SH4, con su referencia en C y registrado con `c2_dc_asm()` (`cmake/DreamcastAsm.cmake`), y con un test de equivalencia en el estilo de `tools/tests/sh4_*.c`.
- Las pruebas finales son en Flycast con MMU estricta e intérprete.
- No usar ni versionar datos del juego original: las herramientas los leen de una instalación local.
- No correr dos sesiones de build o prueba sobre la misma carpeta de build.

### Preparar la otra PC

1. DreamSDK R4 (sh-elf-gcc, KallistiOS, mkisofs, cdi4dc), Python 3 con Pillow y numpy, y la instalación del juego (carpeta con `DATA`).
2. Flycast en una copia privada con `Debug.SerialConsoleEnabled = yes` y el intérprete (`Dynarec.Enabled = no`, o `-config Dynarec:Enabled=no` en la línea de comandos). Ojo: una copia de Flycast con MMU estricta no corre un build que no sea el estricto (cierra con "SH4 exception when blocked").
3. Build de medición, en una carpeta propia para no pisar otros builds:

   ```bash
   cmake -S . -B build-dc-lod -G Ninja -DCMAKE_BUILD_TYPE=Release \
     -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/dreamcast.cmake \
     -DCARPOCALYPSE2_DC_AUTOPLAY=ON -DCARPOCALYPSE2_DC_LODTEST=ON
   cmake --build build-dc-lod
   ```

   Con el entorno del SDK: `KOS_BASE`, `KOS_CC_BASE` y el `PATH` con `mingw64\bin`, `usr\bin` y `opt\toolchains\dc\sh-elf\bin`.
4. Disco (la primera vez comprime texturas, tarda unos minutos; se puede copiar `build-dc/disc` a `build-dc-lod/disc` para reutilizarlas):

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File .\make-cdi.ps1 -Game '<carpeta del juego>' -Sdk '<DreamSDK>' -Build build-dc-lod
   ```

5. Correr Flycast oculto y capturar la consola serie (`-Out` relativo al directorio actual; sin sonido en los altavoces):

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\dreamcast\run_flycast.ps1 -Cdi build-dc-lod\carpocalypse2.cdi -Flycast '<flycast.exe>' -FlycastArgs '-config Dynarec:Enabled=no' -Out build-dc-lod\dc-serial.txt -Seconds 300 -Hidden
   ```

   Cada 20 cuadros de un modo imprime una línea `[lod] mN ...` con promedios por cuadro. Con 300 s salen unas 140 ventanas por modo. Para promediar, el script de agregación usado fue un `agg.py` suelto (no está en git): agrupar por modo y promediar los campos `world`, `colsF`, `gF`, `vF`, `fF`, `fA`, `op`, `pk`.
6. La instrumentación alterna cuatro modos cuadro a cuadro dentro de la misma corrida (el piloto automático no repite la carrera, así que comparar corridas separadas no sirve): 0 = 1x; 1 = 3x completo; 2 = 3x con modelos lejanos; 3 = 3x sin columnas lejanas.

### Fase A: frustum por columna

Costo bajo; dice cuánto queda por ganar con el PVS.

- [ ] **A1. Medir antes de cambiar.** En `dc_lodtest.c` y `brucetrk.c` (macro `TRACK_ADD`), contar por cuadro: columnas del rectángulo, columnas fuera del frustum (círculo o caja en XZ, con margen por la altura de los edificios), y el tiempo que cuesta cada columna fuera. Es temporal, bajo `CARPOCALYPSE2_DC_LODTEST`.
- [ ] **A2. Prueba de frustum por columna** en `RenderTrack`, antes de `TRACK_ADD`. Primero en C (referencia), luego en SH4 (`src/carma2/common/sh4/`), registrada con `c2_dc_asm()`.
- [ ] **A3. Test de equivalencia** (`tools/tests/sh4_colcull.c` y su `_ref.h`, con `tools/tests/sh4_run.sh`): el asm y la referencia dan lo mismo en casos límite (cámara dentro de la columna, columna en el borde, ángulos de campo extremos), y ninguna columna visible se descarta.
- [ ] **A4. Repetir la medición** de cuatro modos con A activa. Meta: bajar el tiempo de los modos 1 y 2 sin cambiar la imagen.

Decisión: si A1 muestra que casi no hay columnas fuera del frustum, A2 y A3 no se hacen.

### Fase B: PVS por columna (herramienta en el PC)

- [ ] **B1. `tools/dreamcast/pvs.py`, modo informe.** Reutiliza de `lod.py` la lectura de TWT, DAT y ACT (`peds.py`: `twt()`, `chunks()`, `models()`). Para cada columna origen: puntos de ojo en una grilla en XZ y 2 o 3 alturas (cabina, persecución y saltos). Para cada columna destino: puntos de muestra (vértices y centros de caras grandes). Rayos contra la geometría del nivel con una malla espacial o BVH sencillo en numpy.
- [ ] **B2. Qué ocluye.** Solo caras opacas. Los materiales con transparencia, con color clave (texturas con huecos como vallas y carteles), el agua y los que se rompen o se animan no ocluyen. Hay que leer los flags del `.MAT` del nivel (`NEWCITY1.MAT`) para decidirlo.
- [ ] **B3. Informe:** promedio de columnas visibles según PVS contra las del rectángulo y contra las del frustum, por nivel. Va a `docs/`. Meta para seguir: ahorro esperado mayor al 25 % de las columnas lejanas. Si es menor, se corta aquí.
- [ ] **B4. Conservador:** agregar los vecinos inmediatos de cada columna visible, y probar con rayos independientes que ninguna columna con visibilidad directa quede fuera. Tabla de 212 × 212 bits (~5,6 KB) en `newcity1`.
- [ ] **B5. Salida:** `<NIVEL>.PVS` dentro del paquete `RACES\*.TWT`, agregado por `make-cdi.ps1` (como el `<NIVEL>L.DAT` de `lod.py`; la rutina que reescribe el TWT ya existe en `lod.py`, función `gen`). Generarlo solo en el PC al armar el disco, nunca en la consola.
- [ ] **B6. Prueba de la herramienta:** índices válidos, tabla coherente, la columna propia y las vecinas siempre visibles, sin columnas con visibilidad directa perdidas.

### Fase C: integración en el juego

- [ ] **C1. Carga:** leer `<NIVEL>.PVS` junto con el nivel (`world3.c`, después de `ExtractColumns`). `LoadTrackModels` solo toma `.DAT`, así que hay que abrir el archivo del paquete con la API de `packfile.c`. Liberarlo en `DisposeColumns`.
- [ ] **C2. `RenderTrack`:** saltar las columnas que no estén en el PVS de la columna de la cámara (calculada con `XZToColumnXZ`). Combinar con el frustum (fase A) y con el LOD por distancia (`DCTrackAdd`).
- [ ] **C3. Casos fuera del PVS:** repetición, cámaras especiales y alturas fuera de las muestreadas usan el rectángulo completo. Si no hay archivo `.PVS` (otros niveles), todo queda como hoy.
- [ ] **C4. Variante de menor riesgo** si hay parpadeos: aplicar el PVS solo a las columnas lejanas (las que ya usan LOD) y dejar las cercanas siempre.
- [ ] **C5. Autos, peatones y accesorios** que cuelgan de una columna que no se dibuja: se ocultan con ella; verificar sombras y que no desaparezcan los de la vista cercana.

### Fase D: verificación

- [ ] Repetir la medición de cuatro modos con A, B, el LOD y 2x o 3x.
- [ ] Capturas en puntos conflictivos (esquinas, cruces, bajo puentes, saltos), comparadas con PVS apagado, buscando columnas que desaparecen o saltan.
- [ ] Prueba final en Flycast con MMU estricta e intérprete (build estricto: `CARPOCALYPSE2_DC_STRICT`).
- [ ] Probar al menos un nivel de ciudad y uno abierto, y la segunda carrera seguida (la RAM libre mínima debe seguir positiva).

### Criterios de éxito

| Criterio | Meta |
|---|---|
| Tiempo de CPU del mundo a 3x (o la distancia máxima que cumpla) | No mayor que a 1x (referencia: ~9 ms en esta medición de Flycast; volver a medir en la PC nueva) |
| Columnas que desaparecen visiblemente | Cero en los recorridos de prueba |
| RAM extra | Menos de ~10 KB por nivel |
| Generación del PVS | Minutos al armar el disco, no horas |

Si 3x no se puede, informar la distancia máxima que cumple (2x, 1,5x).

### Riesgos

- En niveles abiertos el PVS puede casi no ahorrar: una tabla casi llena no sirve. El informe de B3 lo dice antes de integrar.
- Un PVS demasiado agresivo hace que columnas aparezcan de golpe: por eso es conservador y tiene margen de vecinos.
- La prueba de rayos no existe en `lod.py`; hay que escribirla (o reutilizar la lógica de `raycast.c`/`finteray.c`).
- Cada nivel necesita su `.PVS`, y no todos tienen la misma grilla de columnas.
- Las columnas sin LOD (hoy ~25 % de las lejanas) y los accesorios lejanos siguen costando aunque el PVS funcione: se atacan con el segundo nivel de LOD (pendiente en `dc-lod-plan.md`).

### Orden y decisión

1. A1 (medición). Decide si se hacen A2 y A3.
2. B1 a B3 (informe del PVS, sin integrar). Decide si se sigue con B4, B5 y la fase C.
3. Con A y B juntos, repetir la medición y, si falta, el segundo nivel de LOD.
