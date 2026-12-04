# Physics Playground

A small C++ physics playground built with GLUT and OpenGL. Launch the ball by dragging it with the mouse, then adjust the simulation while it moves.

## Requirements

- macOS
- Xcode Command Line Tools with `clang++`
- The system OpenGL and GLUT frameworks

## Build and run

Build the application:

```sh
make
```

Build and launch it:

```sh
make run
```

Remove the built executable:

```sh
make clean
```

## Controls

- Drag the ball and release to launch it in the arrow's direction.
- **Space** — pause or resume
- **R** — reset the simulation
- **G / F** — increase or decrease gravity
- **B / N** — increase or decrease bounce (restitution)
- **+ / -** — increase or decrease friction
- **Q** or **Esc** — quit

## Source layout

- `src/main.cc` — application setup and shared simulation state
- `src/physics.cc` — physics integration and window resizing
- `src/rendering.cc` — scene rendering and visual theme
- `src/input.cc` — keyboard and mouse controls
- `src/physics_engine.h` — shared types, state declarations, and function declarations