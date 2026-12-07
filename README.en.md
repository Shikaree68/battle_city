<p align="center"><sub><a href="README.md">Русский</a> · <b>English</b></sub></p>

# Battle City

[![CI](https://github.com/Shikaree68/battle_city/actions/workflows/ci.yml/badge.svg)](https://github.com/Shikaree68/battle_city/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/Shikaree68/battle_city?display_name=tag&sort=semver)](https://github.com/Shikaree68/battle_city/releases/latest)
[![License: Apache 2.0](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)](#)
[![OpenGL 4.6](https://img.shields.io/badge/OpenGL-4.6-5586A4?style=flat-square&logo=opengl&logoColor=white)](#)
[![Platforms](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-4E4E4E?style=flat-square)](#)
[![CMake](https://img.shields.io/badge/CMake-3.11%2B-064F8C?style=flat-square&logo=cmake&logoColor=white)](#)


An educational remake of the classic **Battle City** (NES, 1985) in **C++20**
and **OpenGL 4.6 Core**, built while following the **SimpleCoding** video
course. Inside — a sprite renderer, AABB physics, and levels and resources
loaded from JSON.

![Start screen](res/textures/start_screen.png)

> ⚠️ The project is under active development. The renderer, physics, start
> screen and a controllable tank are implemented; enemy logic and level
> progression are still in progress (see [Status and plans](#status-and-plans)).

## Screenshots

| Start screen | Gameplay |
| :---: | :---: |
| ![Start screen](docs/screenshots/start.png) | ![Gameplay](docs/screenshots/gameplay.png) |

## Demo

![Gameplay demo](docs/screenshots/gameplay.gif)

> Recorded from the Windows build: the start screen, level start, tank movement
> and shots into a brick wall.

## Source and acknowledgements

The project is based on the **SimpleCoding** course:

- [Video course: building a 2D game with OpenGL](https://www.youtube.com/watch?v=wf37ukItjE8&list=PL6x9Hnsyqn2XU7vc8-oFLojbibK91fVd-)
- [Original course repository](https://github.com/simple-coding-channel/BattleCity)

This is not the channel's official repository. The architecture and a
significant part of the code follow the original course project; in this
version the code has been rewritten and renamed in its own style, with custom
levels and other changes added. Rights to the original code, graphics and
videos belong to the SimpleCoding author.

## Features

- Sprite renderer on OpenGL 4.6 Core (shaders, VAO/VBO/IBO).
- Texture atlases and frame-by-frame sprite animation.
- Orthographic camera preserving aspect ratio with black bars on window
  resize.
- Game states: start screen with a menu and a level.
- Game objects: tank, projectile, brick and concrete walls, water, bushes,
  ice, eagle and map borders.
- Physics: AABB collisions, grid alignment of the tank, and querying objects
  only in the area next to a moving object.
- Destructible brick walls (by block quarters) and projectile explosions.
- Tank spawn animation and a temporary shield after respawn.
- Levels, the start screen and all resources are described in
  `res/resources.json`.

## Controls

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | Move the tank (up, left, down, right) |
| `Space` | Fire |
| `W` / `S` | Navigate the start screen menu |
| `Enter` | Select a menu item / start the game |
| `Esc` | Quit the game |

## Technologies

| Component | Purpose |
| --- | --- |
| C++20 | Project language |
| OpenGL 4.6 Core | Graphics |
| [GLFW](https://www.glfw.org/) | Window, context, input |
| [GLAD](https://glad.dav1d.de/) | OpenGL function loading |
| [GLM](https://github.com/g-truc/glm) | Vectors and matrices |
| [RapidJSON](https://rapidjson.org/) | Parsing `resources.json` |
| [stb_image](https://github.com/nothings/stb) | Loading PNG textures |
| CMake | Build system |

## Requirements

- **CMake** 3.11 or newer.
- A compiler with **C++20** support: MSVC 2022/2026, GCC 10+, Clang 12+.
- A GPU and driver with **OpenGL 4.6** support.
- Windows is the primary platform; Linux and macOS are supported at the source
  and CMake level.

## Verified configurations

| Platform | Compiler / environment | Result |
| --- | --- | --- |
| Windows 11 | MinGW-w64 GCC 13.2.0, Ninja, CMake 3.29 | ✅ build and run |
| Linux (WSL2, Ubuntu 26.04) | GCC 15.2.0, CMake 4.2, X11 | ✅ build and run (Mesa/llvmpipe) |
| Windows | MSVC 2022, x64 (GitHub Actions) | ✅ build (CI) |
| Linux | GCC and Clang (GitHub Actions) | ✅ build (CI) |
| macOS | AppleClang | ⚠️ not verified |

The build is checked automatically in CI on three configurations: GCC and Clang
on Linux, MSVC on Windows.

The WSL2 run used Mesa software rendering with the
`LIBGL_ALWAYS_SOFTWARE=1` and `MESA_GL_VERSION_OVERRIDE=4.6` variables. They are
not needed on a real GPU with OpenGL 4.6.

## Build and run

### 0. Prebuilt binary

To just play the game, you do not need to build anything: download
`BattleCity-windows-x64.zip` from the
[Releases](https://github.com/Shikaree68/battle_city/releases/latest) page,
unpack it and run `BattleCity.exe` — the `res` folder is already next to it.

### 1. Clone

```bash
git clone --recursive https://github.com/Shikaree68/battle_city.git
cd battle_city
```

`GLM` is a git submodule, hence the `--recursive` flag. If the repository was
already cloned without it:

```bash
git submodule update --init --recursive
```

### 2. Build on Windows

The easiest way is to run `build.bat`:

```bat
build.bat
```

The script removes the old `build` directory, configures the project and
builds the `Release` configuration. It targets the **Visual Studio 18 2026**
generator; with a different Visual Studio version, build manually:

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

The executable and copied resources appear in `build\bin\Release\`:

```bat
build\bin\Release\BattleCity.exe
```

If Visual Studio is not installed, you can build with MinGW-w64 and Ninja:

```bat
set CC=gcc
set CXX=g++
cmake -S . -B build-mingw -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-mingw
build-mingw\bin\BattleCity.exe
```

> MinGW-w64 and Ninja must be in `PATH` (for example, from MSYS2 or Strawberry
> Perl).

### 3. Build on Linux/macOS

Install the dependencies (Debian/Ubuntu example):

```bash
sudo apt install build-essential cmake libgl1-mesa-dev xorg-dev
```

Then:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bin/BattleCity
```

> Resources (`res/`) are copied next to the executable during the post-build
> step, so the game must be launched from the directory containing the binary.

### 4. Tests

Unit tests use GoogleTest and run through CTest. Test builds are enabled with
the `BATTLE_CITY_BUILD_TESTS` option:

```bash
cmake -S . -B build-tests -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBATTLE_CITY_BUILD_TESTS=ON
cmake --build build-tests --target battle_city_tests
ctest --test-dir build-tests --output-on-failure
```

The tests cover the pure AABB collision logic, the timer and sprite frame
animation. They run in CI on Linux and Windows.

## Cross-compilation

There is no ready-made cross toolchain in the repository. The game has almost
no platform-specific code: the window, input and OpenGL context are
encapsulated in GLFW, so building for another OS is possible given:

- a CMake toolchain file and a sysroot for the target system;
- a C++20-capable compiler for the target platform;
- OpenGL headers and libraries, and on Linux also X11 (RandR, Xinerama,
  Xcursor, XInput, XShape).

All non-system libraries are already in `external/`. Native builds on Windows
and Linux are verified; a "Windows → Linux" cross build was not configured in
this environment — it requires a separate `x86_64-linux-gnu` toolchain and a
sysroot with the libraries listed above.

## Project structure

```text
battle_city/
├── external/               # Third-party libraries
│   ├── glad/               # OpenGL loader
│   ├── glfw/               # Window and input
│   ├── glm/                # Math (git submodule)
│   └── rapidjson/          # JSON parser
├── res/                    # Game resources
│   ├── shaders/            # Vertex and fragment shaders
│   ├── textures/           # Atlases and textures
│   └── resources.json      # Shaders, textures, sprites, levels
├── src/
│   ├── Game/
│   │   ├── GameStates/     # Start screen, level, state interface
│   │   ├── GameObjects/    # Tank, projectile, walls, water, bushes, eagle, etc.
│   │   ├── game.cpp        # Game states, input, viewport
│   │   └── game.h
│   ├── Physics/            # AABB collisions and moving objects
│   ├── Renderer/           # Shaders, buffers, textures, sprites, animator
│   ├── Resources/          # Resource manager and JSON loading
│   ├── System/             # Timer
│   └── main.cpp            # GLFW/GLAD init and the game loop
├── CMakeLists.txt
├── build.bat
└── README.md
```

## Architecture

The game is built around a simple loop in `src/main.cpp`:

1. Initialize GLFW, create the window and OpenGL context, load GLAD.
2. Load resources and levels from `res/resources.json`.
3. Every frame: process events → `Game::Update(delta)` →
   `PhysicsEngine::Update(delta)` → clear the screen → `Game::Render()` →
   swap buffers.

Main modules:

- **`Game`** — holds the current state (`StartScreen`, `Level`, ...), the
  pressed-key array, and configures the viewport and projection matrix.
- **`GameState`** — common state interface: `Render`, `Update`,
  `ProcessInput`, virtual screen size.
- **`Level`** — parses the map from strings, creates objects, stores player
  and enemy respawn points, and returns objects in a given area for physics.
- **`GameObject`** — base class for all objects: position, size, direction,
  speed, colliders and collision callbacks.
- **`PhysicsEngine`** — static engine: moves objects, checks AABBs, resolves
  collisions and aligns tanks to a 4-pixel grid.
- **`Renderer` / `Sprite` / `SpriteAnimator`** — low-level rendering: shader
  program, textures, animation frames and quad drawing.
- **`ResourceManager`** — single entry point for loading shaders, atlases,
  sprites, the start screen and levels from JSON.

The start screen is also described by a character map in `resources.json` and
assembled from brick sprites.

## Level format

Levels live in `res/resources.json` in the `levels` array. Each level is an
array of equal-length strings (short strings are padded with `D`). One
character is one 16×16-pixel map block.

| Character | Object |
| --- | --- |
| `0`–`3` | Brick wall: right, bottom, left, top |
| `4` | Full brick wall |
| `5`–`8` | Concrete wall: right, bottom, left, top |
| `9` | Full concrete wall |
| `G` `H` `I` `J` | Brick wall corners |
| `A` | Water |
| `B` | Bushes |
| `C` | Ice |
| `D` | Empty cell |
| `E` | Eagle (base) |
| `K`, `L` | Player 1 and 2 spawn points |
| `M`, `N`, `O` | Enemy spawn points |

A 13×14 block map gives a 208×224-pixel playfield; the default window scales it
by 3× (768×720).

## Status and plans

Already working:

- [x] Sprite renderer, atlases and animations
- [x] Physics and collisions, destructible bricks
- [x] Player tank: movement, shooting, respawn, shield
- [x] Start screen with a menu
- [x] Three levels and map loading from JSON

Compared with the original course project, enemy AI, a full game over flow and
some other mechanics are not implemented yet — they are listed below.

Planned:

- [ ] Enemies and their AI, wave spawning
- [ ] Level progression, score, lives and win/lose conditions
- [ ] Second player ("2 PLAYERS" menu item)
- [ ] Power-ups (star, helmet, shovel, grenade, etc.)
- [ ] Ice, water and bushes affecting gameplay
- [ ] Sound and music
- [ ] Full pause, score and game over screens

## License

This repository includes a [LICENSE](LICENSE) file with the **Apache 2.0**
license. Note that the original source project has no separate license, so the
terms of use for its code, graphics and materials are determined by the
SimpleCoding channel author.

---

Repository author: [Shikaree68](https://github.com/Shikaree68)
Original project: [simple-coding-channel/BattleCity](https://github.com/simple-coding-channel/BattleCity)
