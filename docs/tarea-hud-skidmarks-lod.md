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
