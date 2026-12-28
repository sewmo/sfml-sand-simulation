# sfml-sand-simulation

A falling-sand simulation with sand, water, stone, acid and smoke, in C++ and SFML.

**Created:** 29 July 2025 or earlier  
**Last changed:** 19 October 2025

> **Status:** Unfinished. The five elements work, and more are planned.

## About

The world is a grid of 400 by 400 cells. Every frame, each cell looks at its neighbours and decides where to move.

| Element | What it does |
|---|---|
| Sand | Falls and piles up |
| Water | Falls and spreads sideways |
| Stone | Stays where you put it |
| Acid | Flows like water and slowly eats everything it touches, itself included |
| Smoke | Rises, spreads and fades away |

I later tried the same idea with SDL2 in [cpp-sandbox](https://github.com/sewmo/cpp-sandbox).

## Tools and libraries

- A compiler with C++17 support
- CMake 3.16 or newer
- [SFML](https://www.sfml-dev.org) 2.6. It doesn't build with SFML 3

## Building

Change `SFML_DIR` in `CMakeLists.txt` to your own SFML folder, then run:

```
cmake -S . -B build
cmake --build build
```

## Usage

Run it from the project folder, because it loads its font from `assets/`:

```
$ ./build/Simulation
```

Hold the left mouse button to draw. The buttons in the top right corner change what you draw:

| Button | Action |
|---|---|
| Sand, Water, Stone, Acid, Smoke | Choose an element |
| Large, Medium, Small | Brush size |
| 1, 2, 3 | Density, from solid to scattered |
| Delete | Erase cells |
| Reset | Clear the grid |

## To do

- More elements, such as dirt, lava, oil, steam and fire.
- Reactions between elements, such as fire and water making steam.
- Velocity, so that sand keeps moving when it lands.
- Sand that sinks in water.
- Smooth lines when the mouse moves quickly.
- Better performance, with chunks and threads.

The full list is in `source/main.cpp`.

## Known bugs

- You can't draw close to the edges, because the whole brush has to fit inside the window.
- Sand rests on top of water.

## Credits

The font is [Intel One Mono](https://github.com/intel/intel-one-mono), under the SIL Open Font License.

## License

MIT, see [LICENSE](LICENSE).
