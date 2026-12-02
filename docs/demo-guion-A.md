# Guion de demo: parte de A (pipeline y run rojo), ~1:30 min

Quien habla no navega: otra persona maneja las pestañas.

**Pestañas abiertas antes de empezar:** Actions (run verde de `main`), run rojo
`46932736539`, run verde `46936034937`, run rojo real `46804616886`, artifact de
`main` y la terminal con el artifact ya descargado.

## 1. El pipeline (25 s)

*Pestaña: Actions, run verde de `main`.*

> El proyecto no tenía pipeline. Escribí `ci.yml` por capas: primero un job que
> compila en Linux, luego pruebas con `ctest`, lint con clang-format y
> clang-tidy, y al final una **matrix Linux + Windows**. Corre en cada push a
> `main` y en cada pull request.

Señalar los bloques: `build` (una fila por SO), `lint` y `sanitizers` (de B).

## 2. Run rojo y su arreglo (35 s)

*Pestaña: run rojo `46932736539`, luego el verde `46936034937`.*

> Para comprobar que el CI no es decorativo, añadí una prueba que falla a
> propósito, `CHECK_EQ(1, 2)`. Los dos builds se pusieron rojos y el lint siguió
> verde, porque el error está en las pruebas, no en el formato. Revertí el
> commit y el check volvió a verde.

Si preguntan por el PR #18: se mergeó por error y se revirtió en el #19; `main`
quedó limpio.

## 3. Un rojo real (15 s)

*Pestaña: run `46804616886`.*

> También tuvimos un rojo real: el lint falló porque Ubuntu trae clang-format 18
> y el repo usa 19.1.5. Lo arreglé fijando la versión con `pip`, no
> desactivando la regla.

## 4. Artifact (15 s)

*Pestaña: artifact + terminal.*

> Cada ejecución sube un artifact por plataforma, con el ejecutable y los
> `assets/`. Lo descargué y lo ejecuté.

```powershell
.\arcade_rescue.exe --headless --ticks 300 --seed 7
```

Debe salir una línea JSON con `"state":"Running"` y la versión.

## Respuestas preparadas (mi área)

- **Artifact frente a release:** el artifact es temporal (14 días) y cuelga de
  un run. El release es permanente, con tag y notas.
- **Si cae el runner de Windows:** `fail-fast: false` deja que Linux termine y
  se vea qué falló, pero el PR no se da por bueno hasta que Windows pase.
- **Cambia una dependencia:** raylib está fijada en 6.2 (`FetchContent` con tag),
  igual que en `find_package`.
- **Dónde vive el token:** el CI usa el `GITHUB_TOKEN` automático de Actions. No
  hay secretos en el repo y `.gitignore` bloquea `.env`, `*.pem` y `*.key`.
- **Por qué clang-tidy no falla el job:** hay 9 avisos pendientes de B, por eso
  `WarningsAsErrors` está vacío por ahora.

## Antes del ensayo

1. Alinear con C la versión: la demo muestra `VERSION` y el release es `v1.0.0`.
2. Descargar un artifact reciente (caducan a los 14 días).
3. Cronometrar: la parte debe durar 1:30 a 1:40 sin buscar archivos en vivo.
