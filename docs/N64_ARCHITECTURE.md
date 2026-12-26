# N64 Architecture Notes

This project is a C17 Nintendo 64 game using libdragon, Tiny3D, and a fixed-size
Entity Component System (ECS). These notes describe the conventions that new
features should preserve.

## Design principles

- Prefer data-oriented, procedural code over object-oriented abstractions.
- Keep components, systems, and state flow separate.
- Avoid runtime `malloc`/`free`; use fixed-size storage and explicit lifetimes.
- Run game logic at a fixed 60 Hz timestep.
- Keep rendering in the global render path rather than inside state updates.

## Build and assets

Examples use `n64.mk` and `t3d.mk`. Source files normally live in `src/`,
`src/states/`, and `src/systems/`.

Assets are packaged into a Dragon File System with `mkdfs`:

- `.glb` models are converted to `.t3dm` with `gltf_to_t3d`.
- `.xm` music is converted to `.xm64` with `audioconv64`.
- `.png` sprites are converted with `mksprite --format RGBA16`.

Runtime assets use `rom:/...` paths.

## State lifecycle

Each game state has an `init`, `update`, and `exit` function:

- `init` runs once when entering, creates entities, loads assets, and starts music.
- `update` runs every logic tick and returns a state ID or `STATE_NONE`.
- `exit` destroys entities, stops music, and frees state-owned assets.

`state_registry.c` maps state IDs to these function triples. The state machine
does not have a draw callback; rendering is handled globally by `render_tick()`.

## ECS conventions

Entities are integer IDs indexing flat component arrays. Component presence is
tracked by `has_<component>[MAX_ENTITIES]` arrays. New component types should
provide:

- a component struct;
- a component array and presence array;
- `ecs_add_<component>()`;
- `ecs_remove_<component>()`;
- `ecs_has_<component>()`;
- `ecs_get_<component>()`.

Systems iterate over entity IDs and check `entity_alive[e]` plus every required
component flag before reading or mutating component data.

## Main loop order

The logic phase follows this order:

1. `joypad_poll()`
2. `input_update()`
3. `ecs_tick_logic(input_action_held)`
4. `camera_system_update()`
5. `state_update()`

The render phase obtains a display surface, attaches the framebuffer and depth
buffer, calls `render_tick()`, and detaches with `rdpq_detach_show()`.

## Rendering

3D rendering uses Tiny3D. Mesh entities require a Position and may also have
Scale and Rotation. The normal sequence is:

```c
t3d_frame_start();
t3d_viewport_attach(viewport);
t3d_matrix_push(&model_matrix);
t3d_model_draw(model);
t3d_matrix_pop(1);
```

2D rendering uses libdragon RDPQ calls such as `rdpq_sprite_blit()` and
`rdpq_text_printf()` after the 3D pass.

## Resource ownership

The state that loads an asset owns it and must release it in its `exit` function.
Destroy ECS entities during state exit, free Tiny3D models with
`t3d_model_free()`, and stop and close music with the matching XM64 functions.

## Known gaps

- Model-matrix storage should remain preallocated rather than being allocated per frame.
- The ECS may eventually migrate from per-component booleans to entity bitmasks.
- The Text component exists but is not yet rendered by the 2D render system.
