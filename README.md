
<div align="center">

# 🕹️ ARCADE RESCUE

### De build roto a release

![CI](https://github.com/AxorXT/arcade-rescue-herencia/actions/workflows/ci.yml/badge.svg)
![Docker](https://github.com/AxorXT/arcade-rescue-herencia/actions/workflows/docker.yml/badge.svg)
![Version](https://img.shields.io/badge/version-1.0.0-brightgreen)
![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![License](https://img.shields.io/badge/license-MIT-green)

Videojuego Snake desarrollado con C++17 y raylib.

[🌐 Sitio web](https://axorxt.github.io/arcade-rescue-herencia/) |
[📦 Descargar juego](https://github.com/AxorXT/arcade-rescue-herencia/releases/tag/v1.0.0) |
[🐳 GHCR](https://github.com/users/AxorXT/packages/container/package/arcade-rescue-herencia)

</div>

---

## Descripción

Arcade Rescue es un videojuego basado en el clásico Snake.

El proyecto forma parte de una actividad académica cuyo objetivo
es recuperar un videojuego heredado con errores de compilación,
lógica, pruebas y distribución.

Se implementaron herramientas y prácticas de DevOps para permitir
la compilación, validación y distribución automatizada del producto.

## Características

- Videojuego desarrollado en C++17.
- Interfaz gráfica mediante raylib.
- Frontend de consola.
- Modo headless.
- Pruebas automatizadas mediante CTest.
- CI/CD mediante GitHub Actions.
- Compilaciones para Linux y Windows.
- Análisis estático y sanitizers.
- Distribución mediante GitHub Releases.
- Imagen Docker publicada en GHCR.
- Sitio web mediante GitHub Pages.

## Descargas

La versión estable actual es **v1.0.0**.

| Plataforma | Descarga |
|---|---|
| Windows | [Descargar ZIP](https://github.com/AxorXT/arcade-rescue-herencia/releases/download/v1.0.0/arcade-rescue-windows.zip) |
| Linux | [Descargar TAR.GZ](https://github.com/AxorXT/arcade-rescue-herencia/releases/download/v1.0.0/arcade-rescue-linux.tar.gz) |

Descomprime todos los archivos antes de ejecutar el videojuego.

En Linux se requieren bibliotecas de ejecución compatibles con
la compilación de Ubuntu 24.04.

## Cómo jugar

Controla la serpiente y recolecta comida para aumentar tu puntuación
y longitud. Evita chocar contra los bordes y contra tu propio cuerpo.

| Tecla | Acción |
|---|---|
| WASD / Flechas | Movimiento |
| Espacio | Iniciar partida |
| P | Pausar |
| R | Reiniciar |
| ESC | Salir |

## Requisitos de compilación

- Git.
- CMake 3.20 o superior.
- Compilador compatible con C++17.
- Conexión a internet para descargar raylib.
- Docker Desktop o Docker Engine (opcional).

### Clonar el repositorio

```bash
git clone https://github.com/AxorXT/arcade-rescue-herencia.git
cd arcade-rescue-herencia
```

### Dependencias gráficas en Ubuntu

```bash
sudo apt-get update
sudo apt-get install -y libgl1-mesa-dev libx11-dev \
libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

### Compilar en Linux

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### Compilar en Windows

Desde una terminal con las herramientas de compilación
de Visual Studio disponibles:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

### Ejecutar en Linux

```bash
./build/arcade_rescue
```

### Ejecutar en Windows

```powershell
.\build\Release\arcade_rescue.exe
```

## Pruebas automatizadas

```bash
ctest --test-dir build -C Release --output-on-failure --no-tests=error
```

Las pruebas verifican el comportamiento de la lógica del juego.
El pipeline también ejecuta pruebas en modo headless.

### Smoke test en Linux

```bash
./build/arcade_rescue --headless --ticks 300 --seed 7
```

### Smoke test en Windows

```powershell
.\build\Release\arcade_rescue.exe --headless --ticks 300 --seed 7
```

La semilla fija permite obtener simulaciones reproducibles.

## CI/CD

El proyecto utiliza GitHub Actions para automatizar los procesos
de compilación, validación y distribución.

| Workflow | Función |
|---|---|
| ci.yml | Compilación, pruebas, lint, sanitizers y artifacts. |
| docker.yml | Construcción, validación y publicación de la imagen Docker. |
| release.yml | Compilación y publicación de releases mediante tags. |

Los artifacts se generan para Linux y Windows y se conservan
durante 14 días en el workflow de CI.

## Docker

El Dockerfile utiliza Ubuntu 24.04 como imagen base.

Durante la construcción:

1. Se instalan las dependencias.
2. Se configura el proyecto con CMake.
3. Se desactiva raylib.
4. Se compila el videojuego.
5. Se ejecutan las pruebas mediante CTest.
6. Se ejecuta un smoke test headless.

### Construir la imagen localmente

```bash
docker build -t arcade-rescue .
docker run --rm arcade-rescue
```

### Descargar la imagen publicada en GHCR

```bash
docker pull ghcr.io/axorxt/arcade-rescue-herencia:latest
```

### Ejecutar la imagen

```bash
docker run --rm ghcr.io/axorxt/arcade-rescue-herencia:latest
```

La imagen no requiere una ventana gráfica ni una GPU.

## Release

La versión v1.0.0 fue publicada automáticamente mediante
el workflow release.yml.

El workflow se activa al publicar un tag de versión y genera
los ejecutables para Linux y Windows.

[Consultar release v1.0.0](https://github.com/AxorXT/arcade-rescue-herencia/releases/tag/v1.0.0)

## GitHub Pages

El proyecto cuenta con un sitio web que incluye información
del videojuego, instrucciones de compilación, controles,
descargas y documentación.

[Visitar sitio web](https://axorxt.github.io/arcade-rescue-herencia/)

## Evidencias

- [Pipeline de CI](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46973721088)
- [Publicación en GHCR](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46973721259)
- [Workflow de release](https://github.com/AxorXT/arcade-rescue-herencia/actions/runs/46981414146)
- [Release v1.0.0](https://github.com/AxorXT/arcade-rescue-herencia/releases/tag/v1.0.0)
- [GitHub Actions](https://github.com/AxorXT/arcade-rescue-herencia/actions)
- [Sitio web](https://axorxt.github.io/arcade-rescue-herencia/)

## Investigación

Se realizó una investigación sobre AddressSanitizer y
UndefinedBehaviorSanitizer como herramientas para detectar
errores durante la ejecución del código.

[Consultar investigación](docs/investigacion.md)

## Equipo de desarrollo

| Integrante | Responsabilidades |
|---|---|
| Diego | Build master, CMake y CI. |
| Claudio | QA, corrección de errores, pruebas e investigación. |
| Angel | Docker, GHCR, releases, GitHub Pages y documentación. |

## Uso de inteligencia artificial

Se utilizó ChatGPT como herramienta de apoyo para comprender
errores de compilación, preparar configuraciones de Docker,
proponer workflows de GitHub Actions, desarrollar el sitio web
y redactar la documentación.

Las configuraciones fueron revisadas, implementadas y probadas
por los integrantes responsables.

## Licencia

Proyecto distribuido bajo licencia MIT.

Fuente Press Start 2P bajo SIL Open Font License 1.1.

---

**ARCADE RESCUE — v1.0.0**
