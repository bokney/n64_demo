# N64 Demo Framework

Reusable Nintendo 64 application boilerplate built with **libdragon** and **tiny3d**. The current Hello World project is a consumer example of the framework.

## Features

- **Fixed-timestep game loop** (60 Hz logic, decoupled render)
- **Phase-based state machine** (splash → title → menu → gameplay → game over)
- **ECS architecture** (entity creation, component storage, logic systems)
- **RDPQ + tiny3d rendering** (3D models, depth-buffered, lighting, camera)
- **Decoupled input system** (action mapping, held/pressed/released)

## Tech Stack

| Layer | Technology |
|---|---|
| Toolchain | `mipsel-none-elf-gcc` via libdragon |
| Graphics | RDPQ + tiny3d |
| Audio | libdragon mixer + XM64 player |
| Build | Makefile + `n64.mk` |
| Testing | Unity + host-compiled mocks |
| Language | C17 (gnu17, libdragon) |

## Building

```bash
make
```

Requires the libdragon submodule and N64 toolchain installed.

## Testing

```bash
make test
```

Unit tests run on the host using [Unity](https://github.com/ThrowTheSwitch/Unity) with mock headers for `libdragon` and `t3d`, so no N64 hardware or emulator is needed.

## Project Structure

```
framework/                 — reusable ECS, state, input, camera, lighting, and rendering
examples/hello-world/      — consumer application, states, and source assets
tests/                     — host-compiled Unity tests and mocks
filesystem/                — ignored generated example output
```
