# MAGIC WORLD

Unreal Engine 5.4+ C++ fantasy survival RPG foundation.

## Current branch

Development is happening on `ue5-foundation`. The `main` branch is kept separate.

## Implemented in source

- C++ game module and runtime/editor targets.
- Third-person character foundation with camera boom and follow camera.
- Walk, sprint, jump and basic mouse-look input bindings.
- Character attribute component: health, mana and stamina, with a configurable blocking damage multiplier.
- Basic inventory component with stack add/remove/count operations.
- Melee combat component with light/heavy attacks, stamina costs, cooldowns and forward sphere-overlap hit detection against actors with the MAGIC WORLD attribute component.
- Optional light/heavy attack montage properties and an attack-started event for future Animation Blueprint integration.
- Player dodge movement with stamina cost and cooldown.
- Hold-to-block input that reduces incoming damage.
- Enemy character foundation with periodic player detection, navigation-based chasing and close-range attacks. Place enemy instances in a level with a Nav Mesh Bounds Volume for pathfinding.
- Default game mode and player pawn selection.
- Procedural forest environment actor using hierarchical instanced meshes.
- Runtime forest generation with a clear spawn area, trees, understory, rocks, grass and sparse crystal landmarks.

## Current controls

- WASD: movement
- Mouse: camera look
- Space: jump
- Left Shift: sprint
- Left Mouse Button: light attack (20 base damage, 12 stamina)
- Right Mouse Button: heavy attack (45 base damage, 28 stamina)
- Left Control (hold): block (reduces incoming damage to 25% by default)
- Left Alt: dodge (20 stamina, 0.8 second cooldown by default)

## Combat and animation notes

Attacks only damage actors that have a `UMagicWorldAttributeComponent` and are detected in the forward hit area. The enemy class uses the player pawn as its target and needs a navigation mesh to chase correctly. The attack montage properties are empty by default. Actual swing, block and dodge animations require imported animation assets and assignment in an Animation Blueprint or character Blueprint. Enemy visuals also need a skeletal mesh and animation assets.

## Important prototype limitations

The forest generator currently uses Unreal Engine basic primitive meshes as placeholder geometry. It is a procedural layout foundation, not final AAA foliage, landscape art, materials, water, lighting, sound or a finished level. A real player character skeletal mesh, animation assets, mobile touch UI, enemy art/animations, enemy spawning, crafting, and full survival gameplay still need to be added.

The project has not yet been compiled or run in Unreal Engine. Do not treat the source additions as tested until a UE 5.4+ build succeeds.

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
