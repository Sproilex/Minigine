# Minigine — Specification v1.0

## 1. Purpose

A small, terminal-based game-object runtime modelled on Unity's core: a scene of named objects with a transform hierarchy and attachable behaviours, updated by a fixed-timestep game loop and loaded from a text file.

## 2. Scope

- **In:** scene loading, object/component lifecycle, transform hierarchy, spawning and destroying at runtime, terminal output, a headless mode for tests and benchmarks.
- **Out:** rendering inside the core, physics, scripting languages, multithreading, an ECS.

## 3. Input

### 3.1 Command line

```text
minigine <scene-file> [--seconds N] [--print-every S] [--seed N] [--headless]
```

| Option | Description |
| --- | --- |
| `--seconds N` | Simulated time to run, then exit (default: run until Ctrl+C) |
| `--print-every S` | Print the scene tree every S simulated seconds (default 1.0) |
| `--seed N` | Seed for any randomness (default 0) |
| `--headless` | Do not sleep between frames: simulate as fast as possible |

### 3.2 Scene file (plain text, UTF-8)

- One statement per line. `#` starts a comment. Blank lines are ignored.
- A block starts with `object <Name>` or `prefab <Name>` and ends at the next block or at the end of the file.
- Inside a block:

  ```text
  position <x> <y>
  rotation <degrees>
  parent <ObjectName>                 (objects only)
  component <Type> [key=value ...]
  ```

- Object and prefab names are unique within the file.
- Numbers are decimal floats; keys and values contain no spaces.

Example:

```text
prefab Bullet
  component Mover vx=0 vy=5
  component Lifetime seconds=2

object Ship
  position 0 0
  component Rotator speed=90
  component Spawner prefab=Bullet every=0.5 max=20

object Cannon
  parent Ship
  position 1 0

object Drone
  position 10 5
  component Follower target=Ship speed=2
```

### 3.3 Built-in component types

| Type | Behaviour |
| --- | --- |
| `Transform` | Always present on every object; position, rotation, parent |
| `Mover` | Moves by (vx, vy) units per second |
| `Rotator` | Rotates by speed degrees per second |
| `Lifetime` | Destroys its object after the given seconds |
| `Spawner` | Spawns an instance of a prefab every N seconds, at most max alive at once; instances appear at the spawner's world position |
| `Follower` | Moves towards the named target object at the given speed |

## 4. Behaviour (functional requirements)

- **FR-1** — Fixed timestep: the simulation advances in steps of exactly 1/60 s. In real-time mode, a slow frame catches up with at most 5 steps, then drops the remaining time.
- **FR-2** — Each component's `Start` runs exactly once, before its first `Update`.
- **FR-3** — Within a step, objects update in creation order. Components on one object update in the order they were added.
- **FR-4** — An object spawned during a step does not update until the next step.
- **FR-5** — Destroying an object marks it immediately. It stops updating from that point and is removed at the end of the step. `OnDestroy` runs once per component. Destroying an object twice is harmless.
- **FR-6** — Destroying a parent destroys all of its descendants in the same step.
- **FR-7** — World position and rotation are computed through the parent chain. Changing a parent moves its children with it.
- **FR-8** — Spawned instances are named `<Prefab>#<n>`, where n counts up from 1 for each prefab.
- **FR-9** — Any object can be found by name. Lookups must not scan every object.
- **FR-10** — A component that refers to another object (`Follower`) must detect that its target was destroyed. Expected behaviour: it stops moving and prints `"<Name> lost target <Target>"` once. Never a crash, a dangling access, or undefined behaviour.
- **FR-11** — Same scene + same seed + `--headless` gives identical output on every run (deterministic).
- **FR-12** — Scene errors (unknown component, unknown key, missing parent or prefab, duplicate name, bad number) report `file:line` and a reason on stderr, then exit with code 2. Nothing is simulated.

## 5. Output

### 5.1 Periodic output

Every `--print-every` seconds, on stdout:

```text
[t=1.00s step=60] alive=24 spawned=2 destroyed=0 step_avg=0.04ms
Scene
├─ Ship (0.00, 0.00) 90.0°
│  └─ Cannon (0.00, 1.00) 90.0°        ← world coordinates
├─ Drone (9.12, 4.60) 0.0°
└─ Bullet#1 (0.00, 4.98) 0.0°
```

### 5.2 Exit summary

On exit (end of `--seconds` or Ctrl+C), a summary:

```text
simulated=60.00s steps=3600 spawned=120 destroyed=118 peak_alive=26
step time: avg 0.04ms  p99 0.11ms  max 0.30ms
```

### 5.3 Exit codes

| Code | Meaning |
| --- | --- |
| 0 | Success |
| 1 | Usage error |
| 2 | Scene error |
| 3 | Runtime error |

Errors go to stderr, never to stdout.

## 6. Non-functional requirements

### Platform / build

- **NF-1** — C++20. Builds with both g++ and clang++ on Linux.
- **NF-2** — The `minigine` executable.
- **NF-3** — Zero warnings with `-Wall -Wextra -Werror -pedantic-errors`.

### Dependencies

- **NF-4** — Core library and executable: the C++ standard library only.
- **NF-5** — Tests: GoogleTest, fetched by CMake (no manual install).
- **NF-6** — No Boost or other third-party libraries.

### Performance (Release build, `--headless`, your machine)

- **NF-8** — 10,000 objects with Mover + Rotator: average step time under 1 ms.
- **NF-9** — 100,000 objects with Mover + Rotator: average step under 16 ms (one frame at 60 Hz).
- **NF-10** — Loading a 10,000-object scene: under 100 ms.
- **NF-11** — 10,000 name lookups: under 1 ms in total.

### Memory and correctness

- **NF-12** — Stress scene, 1,000 spawns and 1,000 destroys per simulated second for 600 simulated seconds: memory use (RSS) after 60 s and after 600 s differs by less than 5%.
- **NF-13** — The whole test suite and the stress scene pass under AddressSanitizer, LeakSanitizer and UndefinedBehaviorSanitizer with zero reports.
- **NF-14** — Never crashes on a malformed scene file (see FR-12).

## 7. Tests

- **T-1** — A unit test for every FR above.
- **T-2** — Golden-output tests: run each scene in `examples/` with `--headless --seconds 5 --seed 1` and compare stdout with a stored expected file. (Step-time numbers are excluded from the comparison.)
- **T-3** — Scene-error tests: one broken file per FR-12 case; check exit code 2, and that `file:line` appears in stderr.
- **T-4** — A benchmark target that prints the NF-8 to NF-11 measurements.

## 8. TODO

- Solve Parent scene deserialization
<!-- - Implement ObjectFollower -->
- Implement ObjectSpawner
<!-- - **4** - Implement ObjectLifetime -->
<!-- - **5** - Implement Search by Name on Scene -->
<!-- - **6** - Implement Destroy logic -->
- Implement Child storage in GameObjects for removal on Destroy logic
- Create "Prefab" Logic (Non-Instantiated templates)
<!-- - Need to Improve reference management between GameObjects to avoid dangling refs -->