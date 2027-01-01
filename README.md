# Minigine

A small, terminal-based game-object runtime in C++20, modelled on Unity's core: a scene of named objects with transforms and attachable components, loaded from a text file and updated by a game loop.

It uses only the C++ standard library. There is no renderer, physics or scripting: the focus is on object lifecycle, ownership and scene management.

> **Status: early development.** The core classes are in place, but scenes don't run end to end yet. See [Project status](#project-status).

## Getting started

### Requirements

- Linux
- A C++20 compiler (`g++` or `clang++`)
- CMake 4.0 or newer

### Build

```bash
git clone https://github.com/Sproilex/Minigine.git
cd Minigine

bash build.sh   # Release build, in ./build
bash debug.sh   # Debug build, in ./debug
```

Warnings are treated as errors (`-Wall -Wextra -Werror -pedantic-errors`).

### Run

```bash
./build/Minigine --scene_path examples/01_simple.scene
```

For now, this reads the file, prints the objects it finds and exits.

| Option | Description | State |
| --- | --- | --- |
| `--scene_path <file>` | Scene file to load | Parsed; objects are not added to the running scene yet |
| `--headless` | Simulate without sleeping between frames | Accepted, no effect yet |
| `--seconds <N>` | Simulated time to run | Not working yet |
| `--print_every <N>` | Seconds between scene printouts | Not working yet |
| `--seed <N>` | Random seed | Not working yet |

## How it works

| Class | Role |
| --- | --- |
| `Game` | Entry point for initialisation and the game loop |
| `Scene` | Owns the game objects and finds them by name through a hash map |
| `GameObject` | A named object with a `Transform` and a list of components that it owns |
| `Component` | Base class for behaviours, with `Awake`, `Start` and `Update` hooks |
| `SceneDeserializer` | Reads a scene file into a `SceneState`, which is then loaded into a `Scene` |

### Writing a component

Derive from `Component` and override the hooks you need:

```cpp
#include "Component.h"
#include "GameObject.h"
#include "Scene.h"

#include <iostream>

class Greeter : public Component {
public:
    using Component::Component;

    void Start() override {
        std::cout << "Hello from " << GetGameObject().GetName() << '\n';
    }
};
```

Then attach it to an object:

```cpp
Scene scene;
GameObject& player = scene.createGameObject("Player");
player.AddComponent<Greeter>();
```

`Start` runs once, before the object's first `Update`.

### Scene files

Scenes are plain text. Each `object` or `prefab` line starts a block, and `#` starts a comment:

```text
object Windmill
  position 5 5
  component Rotator speed=45
```

This is the format defined in the [specification](SPECIFICATION.md#32-scene-file-plain-text-utf-8). The parser doesn't fully support it yet, and `examples/01_simple.scene` uses a newer experimental syntax.

## Project status

| Feature | State |
| --- | --- |
| Game objects, components and transforms | Implemented |
| Finding objects by name | Implemented |
| `Mover`, `Rotator` and `Lifetime` components | Initial version, not loadable from scene files |
| Scene loading | In progress |
| `Spawner` component | In progress |
| Destroying objects | In progress |
| Fixed-timestep game loop | Planned |
| Parent/child hierarchy and world transforms | Planned |
| Prefabs | Planned |
| `Follower` component | Planned |
| Scene tree output and exit summary | Planned |
| Scene error reporting | Planned |
| Automated tests and benchmarks | Planned |

The full requirements, including performance and memory targets, are in [SPECIFICATION.md](SPECIFICATION.md).

## Project structure

```text
src/                  Core runtime and entry point
├─ components/        Built-in components
├─ Serialization/     Scene file parsing helpers
└─ Utils/             Shared utilities
examples/             Example scenes, with their expected results
tests/scenes/         Invalid scenes for the planned error tests
SPECIFICATION.md      Full project specification
```
