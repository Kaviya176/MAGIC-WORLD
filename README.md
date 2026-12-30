# MAGIC WORLD

Unreal Engine 5.4+ C++ fantasy survival RPG foundation.

## Current branch

Development is happening on `ue5-foundation`. The `main` branch is kept separate.

## Implemented in source

- C++ game module and runtime/editor targets.
- Third-person character foundation with camera boom and follow camera.
- Walk, sprint, jump and basic mouse-look input bindings.
- Character attribute component: health, mana and stamina.
- Basic inventory component with stack add/remove/count operations.
- Default game mode and player pawn selection.
- Procedural forest environment actor using hierarchical instanced meshes.
- Runtime forest generation with a clear spawn area, trees, understory, rocks, grass and sparse crystal landmarks.

## Important prototype limitations

The forest generator currently uses Unreal Engine basic primitive meshes as placeholder geometry. It is a procedural layout foundation, not final AAA foliage, landscape art, materials, water, lighting, sound or a finished level. A real character skeletal mesh, animation assets, mobile touch UI, combat and survival gameplay still need to be added.

The project has not yet been compiled or run in Unreal Engine. Do not treat the source additions as tested until a UE 5.4+ build succeeds.

## Input mappings

Default keyboard mappings are in `Config/DefaultInput.ini`:

- WASD: movement
- Mouse: camera look
- Space: jump
- Left Shift: sprint

## Build

Open `MagicWorld.uproject` in Unreal Engine 5.4 or newer on a supported development PC, allow project files to be generated, then compile the `MagicWorldEditor` target. A phone and GitHub alone cannot compile or run Unreal Engine.

## Planned milestones

1. Project foundation and third-person character.
2. Playable forest environment with real art assets and lighting.
3. Character animation and responsive PC/mobile controls.
4. Combat and enemy AI.
5. Inventory, crafting and survival.
6. Open-world regions and exploration.
7. Quests, NPCs and story.
8. Hidden progression and boss systems.
9. Audio, UI and effects.
10. Optimization, testing and polish.
