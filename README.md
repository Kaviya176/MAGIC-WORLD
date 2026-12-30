# MAGIC WORLD

Unreal Engine 5.4+ C++ fantasy survival RPG foundation.

## Current branch

Development is happening on `ue5-foundation`. The `main` branch is kept separate.

## Implemented in source

- C++ game module and runtime/editor targets.
- Third-person character foundation with camera boom and follow camera.
- Walk, sprint, jump and basic mouse-look input bindings.
- Character attributes: health, mana and stamina.
- Blocking state with configurable incoming-damage reduction.
- Inventory component with item stack add/remove/count operations.
- Equipment component with weapon, off-hand, armor and accessory slots; equipping consumes an inventory item, replacing equipment returns the previous item, and unequipping returns it to inventory.
- Equipment stat-bonus aggregation for health, mana, stamina, attack and defense. Attack bonuses now increase melee damage, while defense bonuses reduce incoming damage (capped at 80% reduction from armor alone). Health, mana and stamina bonuses are exposed but are not yet automatically applied to maximum attributes.
- Crafting component that validates ingredient quantities and creates output items through the inventory component.
- Melee combat component with light/heavy attacks, stamina costs, cooldowns and forward sphere-overlap hit detection.
- Optional attack montage properties and an attack-started event for future Animation Blueprint integration.
- Dodge movement with stamina cost and cooldown.
- Stamina-based sprinting: sprint drains stamina, running out automatically ends the sprint, and stamina regenerates while not sprinting or blocking. Update interval and rates are configurable.
- Hunger and thirst component with gradual depletion, food/water restore functions and damage when either reaches zero.
- Enemy character foundation with periodic player detection, navigation-based chasing and close-range attacks.
- Default game mode and player pawn selection.
- Procedural forest layout actor using hierarchical instanced meshes.

## Current keyboard controls

- WASD: movement
- Mouse: camera look
- Space: jump
- Left Shift: sprint
- Left Mouse Button: light attack (20 base damage, 12 stamina)
- Right Mouse Button: heavy attack (45 base damage, 28 stamina)
- Left Control (hold): block (incoming damage reduced to 25% by default)
- Left Alt: dodge (20 stamina, 0.8 second cooldown by default)

## Gameplay setup notes

- Enemy instances need a Nav Mesh Bounds Volume to chase using navigation. Enemy skeletal mesh, animations and placement/spawning still need to be authored in the Unreal Editor.
- Attack montage properties are empty by default. Real attack, block and dodge animations require imported animation assets and assignment in a Blueprint/Animation Blueprint.
- Crafting is callable from C++/Blueprint using ingredient item IDs and quantities. Recipe definitions, a crafting UI, gathering and item-use integration are not yet connected.
- Equipment is callable from C++/Blueprint. Item definitions and UI are not yet authored, and aggregated equipment bonuses are not yet applied automatically to combat or maximum attributes.
- Food and water items can call the survival component's `ConsumeFood` and `DrinkWater` functions.
- The forest layout still uses basic primitive meshes as placeholders, not finished foliage, terrain materials, water, lighting or final environment art.

## Not yet completed or verified

The project has not yet been compiled or run in Unreal Engine. These source additions are not confirmed build-clean or playable until a UE 5.4+ build succeeds. Real character/enemy meshes, animation assets, mobile touch controls, enemy spawning, recipe data, save/load, quests, world streaming and final art remain future work.

## Build

Open `MagicWorld.uproject` in Unreal Engine 5.4 or newer on a supported development PC, allow project files to be generated, then compile the `MagicWorldEditor` target. A phone and GitHub alone cannot compile or run Unreal Engine.
