# Guion de demo: parte de B (un bug, su prueba y la investigación), ~1:30 min

Habla Claudio. Quien habla no navega: otra persona maneja las pestañas.

**Pestañas abiertas antes de empezar (en este orden):**

1. Commit `0aec84f` (fix del marcador) en GitHub.
2. `docs/evidencia/pruebas-codigo-heredado.txt` renderizado en GitHub.
3. `tests/test_game_rules.cpp` en GitHub, en la prueba `eating_adds_exactly_points_per_food`.
4. Run **verde** de sanitizers: <https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46965249609>
5. Run **rojo** de sanitizers: <https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46966522271>
6. `docs/investigacion.md` renderizado en GitHub.
7. Terminal con el binario de la release `v1.0.0` ya descomprimido.

## 1. El síntoma (15 s)

*Pestaña 2: `pruebas-codigo-heredado.txt`.*

> QA reportó que «el marcador no cuadra con las comidas». Lo reproduje: con el
> código heredado, la primera comida daba **40 puntos en vez de 10**. La
> puntuación se calculaba con el **largo de la serpiente**, que ya empieza en 3,
> y no con las comidas.

Señalar la línea `game.score() == 10 -> obtenido: 40, esperado: 10`.

## 2. La prueba que lo atrapa (20 s)

*Pestaña 3: `eating_adds_exactly_points_per_food`.*

> Escribí esta prueba antes de dar el bug por arreglado: pone comida delante de
> la cabeza, avanza un tick y exige exactamente 10 puntos, luego 20. Es
> determinista: semilla fija, sin ventana ni reloj.
> Con el código heredado, **6 de mis 7 pruebas fallan**; con los arreglos,
> pasan las 9.

Si preguntan por la séptima: `following_own_tail_is_allowed` pasa en los dos a
propósito, vigila que el arreglo del choque no se pase de estricto.

## 3. El arreglo (10 s)

*Pestaña 1: commit `0aec84f`.*

> El arreglo es una línea: `body_.size()` por `foodEaten_`. Cada bug tiene su
> propio commit `fix:`; en total arreglé 9, desde que no compilaba en Windows
> hasta la fuente que no cargaba desde `build/`.

## 4. Investigación: sanitizers (35 s)

*Pestaña 4 (verde) y luego 5 (rojo).*

> Investigué **AddressSanitizer y UBSan**. Detectan accesos fuera de rango y
> comportamiento indefinido mientras el programa corre. Agregué un job
> `sanitizers` al CI que compila con ellos y corre las pruebas y el modo
> headless. Con el código actual sale verde.

*Cambiar a la pestaña 5.*

> Para demostrar que sirve, metí a propósito una lectura fuera de un vector. Fíjense:
> **build Linux, build Windows y lint pasan**, pero **sanitizers falla**. Las
> pruebas normales no ven ese error; ASan sí. Cerré ese PR sin mergear.

## 5. Cierre con la release (10 s)

*Pestaña 7: terminal.*

```powershell
.\arcade_rescue.exe --headless --ticks 300 --seed 1
```

> Este es el binario de la release `v1.0.0`, descargado y ejecutado fuera del
> runner: gana con 20 comidas y 200 puntos, y el marcador cuadra.

Debe salir `"state":"Victory","score":200,"food":20`.

## Respuestas preparadas (mi área)

- **¿Por qué esa prueba y qué bug atrapa?** `eating_adds_exactly_points_per_food`
  atrapa el marcador mal calculado. Falla con el heredado (40 en vez de 10) y
  pasa con el fix. Evidencia en `docs/evidencia/`.
- **¿Los sanitizers habrían encontrado los bugs de QA?** No: eran de **lógica**,
  no de memoria. Esos los atrapan las pruebas. Los sanitizers vigilan que el
  código que ejecutan las pruebas no haga nada indefinido. Se complementan.
- **¿Por qué solo en Linux?** La opción de CMake excluye MSVC, y MSVC tiene ASan
  pero no UBSan. En local falló por no tener el componente instalado.
- **¿Qué pasa si UBSan no se configura bien?** Por defecto solo avisa y sale con
  código 0: el job saldría verde igual. Por eso usamos `halt_on_error=1`.
- **¿Cuánto cuesta?** ~2× más lento y ~3× más memoria. Irrelevante aquí (las
  pruebas tardan milisegundos) y no afecta a la release, que se compila sin
  sanitizers.
- **¿Por qué la imagen Docker no abre la ventana?** No hay pantalla ni GPU en un
  contenedor; usa `--headless`, que valida las reglas en cada tick y corre
  `ctest` al construir.

## Antes del ensayo

1. Descomprimir `arcade-rescue-windows.zip` de la release en el escritorio y
   dejar la terminal en esa carpeta.
2. Usar la semilla **1** (gana en el tick 201); la 7 con 300 ticks queda en
   `Running` porque no le da tiempo.
3. Cronometrar: 1:30 sin buscar archivos en vivo.
