# Collision Engine + Survival Dodger

A 2D collision engine written in C++20 with raylib, and a small survival game built on top of it.

![Survival Dodger gameplay](docs/dodger.gif)

## Survival Dodger

Dodge the falling enemies for as long as you can. The game gets harder at 30, 90 and 180 seconds.

**Controls:** arrow keys to move, Enter to start, R to restart.

## Collision engine
![Spatial grid demo with 30 moving circles](docs/engine.gif)

The demo compares the grid with checking every pair, live on screen. Run it with `./build/collision_engine`.

- Circle, box and polygon collision (polygons use the Separating Axis Theorem)
- Point-in-polygon check with ray casting
- Spatial grid that skips checks between shapes that are far apart

## Build and run (macOS)

```bash
brew install cmake raylib googletest
cmake -S . -B build
cmake --build build
./build/dodger
```

## Tests

```bash
ctest --test-dir build --output-on-failure
```

## Project structure

- `DodgerGame`: game rules and data, with no drawing code
- `DodgerRender`: all drawing
- `DodgerMain`: the game loop

## Design decisions

- **Separate files:** game rules, drawing and the main loop are split up. Each file has one job, and the game rules can be tested without opening a window.
- **One `Game` struct:** it holds everything about the current round, so restarting is just creating a new `Game`.
- **Tested difficulty:** `getDifficulty` only depends on the time, so the tests check the exact moments the level changes. They also caught a bug where a negative time returned the hardest level.