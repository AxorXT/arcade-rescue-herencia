# Evidencias de CI/CD (rol A)

Los enlaces de runs tienen la forma
`https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/<ID>`.

## 1. Build limpio en Linux y Windows

| Evidencia | Run |
|---|---|
| Verde en PR (matrix Linux + Windows) | [46822108842](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46822108842) |
| Verde en `main` tras el merge del PR #16 | [46964343616](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46964343616) |

## 2. Lint en el pipeline

| Evidencia | Run |
|---|---|
| Rojo real: clang-format v18 de Ubuntu difiere de la v19.1.5 del repo | [46804616886](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46804616886) |
| Verde tras fijar `clang-format==19.1.5` | [46820913183](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46820913183) |
| Verde en `main` tras el merge del PR #15 | [46964152262](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46964152262) |

El rojo no fue un error del código: la versión de clang-format que trae
Ubuntu formatea distinto. Se arregló fijando la versión por `pip`.
clang-tidy solo avisa (`WarningsAsErrors` vacío) y no hace fallar el job.

## 3. Artifacts descargables

| Evidencia | Run |
|---|---|
| Run que sube los artifacts (PR #17) | [46961694607](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46961694607) |
| Run en `main` tras el merge del PR #17 | [46964432910](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46964432910) |

Artifacts: `arcade-rescue-Linux` y `arcade-rescue-Windows` (ejecutable +
`assets/`, retención de 14 días). El artifact se descargó y se ejecutó con
`--headless --ticks 300 --seed 7` 

![Artifact descargado y ejecutado](evidencia/artifact-ejecutado.png)

## 4. Run rojo provocado y su arreglo

| Evidencia | Run |
|---|---|
| Rojo provocado (prueba que falla a propósito) | [46932736539](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46932736539) |
| Verde tras el revert | [46936034937](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46936034937) |

![Run rojo provocado](evidencia/run-rojo-provocado.png)

![Run verde tras el revert](evidencia/run-verde-tras-revert.png)

Se añadió `CHECK_EQ(1, 2)` en una rama de prueba, el check se puso rojo, y
se revirtió el commit y volvió a verde.

Nota: el PR #18 (de prueba, "No integrar") se mergeó por error y se
revirtió en el PR #19. El resultado en `main` es limpio: la prueba que
falla ya no existe en `tests/`.

## 5. Sanitizers (rol B, como referencia)

| Evidencia | Run |
|---|---|
| Rojo provocado | [46966522271](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46966522271) |
| Verde | [46967017314](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46967017314) |

## 6. PRs del rol A

| PR | Qué hace |
|---|---|
| #7 | Usar C++17 |
| #10 | Enganchar `tests/` a CMake para que `ctest` los encuentre |
| #12 | Unificar la versión de raylib en 6.2 |
| #13 | Aplicar clang-format a `src` y `tests` |
| #14 | CI: compilar y probar en Linux |
| #15 | CI: job de lint |
| #16 | CI: matrix Linux + Windows |
| #17 | CI: artifacts por plataforma |

## 7. Uso de IA

Se usó Claude Code como guía: estructura de los workflows, comandos de git
y redacción de descripciones de PR. Los workflows los escribí y los
entiendo yo; el resultado se comprobó con los runs enlazados arriba.

## Pendiente

- Proteger `main` con checks obligatorios (requiere permisos de admin).
