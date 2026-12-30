#!/usr/bin/env python3
"""Static repository checks for MAGIC WORLD. This does not compile Unreal C++."""
from pathlib import Path
import json
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
errors = []

def require_file(relative):
    path = ROOT / relative
    if not path.is_file():
        errors.append(f"Missing required file: {relative}")
        return None
    return path

uproject_path = require_file("MagicWorld.uproject")
if uproject_path:
    try:
        project = json.loads(uproject_path.read_text(encoding="utf-8"))
        modules = project.get("Modules", [])
        if not any(m.get("Name") == "MagicWorld" for m in modules):
            errors.append("MagicWorld.uproject does not declare the MagicWorld module.")
    except (json.JSONDecodeError, OSError) as exc:
        errors.append(f"MagicWorld.uproject is not valid JSON: {exc}")

required = [
    "Source/MagicWorld.Target.cs",
    "Source/MagicWorldEditor.Target.cs",
    "Source/MagicWorld/MagicWorld.Build.cs",
    "Source/MagicWorld/Private/MagicWorld.cpp",
    "Source/MagicWorld/Public/MagicWorldCharacter.h",
    "Source/MagicWorld/Private/MagicWorldCharacter.cpp",
    "Source/MagicWorld/Public/MagicWorldAttributeComponent.h",
    "Source/MagicWorld/Private/MagicWorldAttributeComponent.cpp",
    "Source/MagicWorld/Public/MagicWorldInventoryComponent.h",
    "Source/MagicWorld/Private/MagicWorldInventoryComponent.cpp",
    "Source/MagicWorld/Public/MagicWorldCombatComponent.h",
    "Source/MagicWorld/Private/MagicWorldCombatComponent.cpp",
    "Source/MagicWorld/Public/MagicWorldSurvivalComponent.h",
    "Source/MagicWorld/Private/MagicWorldSurvivalComponent.cpp",
    "Source/MagicWorld/Public/MagicWorldCraftingComponent.h",
    "Source/MagicWorld/Private/MagicWorldCraftingComponent.cpp",
    "Source/MagicWorld/Public/MagicWorldEnemyCharacter.h",
    "Source/MagicWorld/Private/MagicWorldEnemyCharacter.cpp",
    "Source/MagicWorld/Public/MagicWorldForestGenerator.h",
    "Source/MagicWorld/Private/MagicWorldForestGenerator.cpp",
    "Source/MagicWorld/Public/MagicWorldGameMode.h",
    "Source/MagicWorld/Private/MagicWorldGameMode.cpp",
    "Config/DefaultEngine.ini",
    "Config/DefaultInput.ini",
]
for item in required:
    require_file(item)

build_path = ROOT / "Source/MagicWorld/MagicWorld.Build.cs"
if build_path.is_file():
    build = build_path.read_text(encoding="utf-8")
    for dependency in ('"Core"', '"CoreUObject"', '"Engine"', '"InputCore"'):
        if dependency not in build:
            errors.append(f"Build.cs is missing dependency {dependency}.")

engine_path = ROOT / "Config/DefaultEngine.ini"
if engine_path.is_file():
    engine_config = engine_path.read_text(encoding="utf-8")
    if "GlobalDefaultGameMode=/Script/MagicWorld.MagicWorldGameMode" not in engine_config:
        errors.append("DefaultEngine.ini does not select MagicWorldGameMode.")

input_path = ROOT / "Config/DefaultInput.ini"
if input_path.is_file():
    input_config = input_path.read_text(encoding="utf-8")
    for action in ("Jump", "Sprint", "LightAttack", "HeavyAttack", "Block", "Dodge"):
        if f'ActionName="{action}"' not in input_config:
            errors.append(f"DefaultInput.ini is missing the {action} action mapping.")

if errors:
    print("MAGIC WORLD static checks FAILED:")
    for error in errors:
        print(f" - {error}")
    sys.exit(1)

print("MAGIC WORLD static repository checks passed.")
print("Note: this check does not compile or launch Unreal Engine.")
