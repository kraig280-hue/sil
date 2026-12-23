# Elemi & The Fading Melody — Vertical Slice development package

Target: Unreal Engine 5.4 (Windows)

## Current package contents
- C++ gameplay foundation under `Source/Elemi`
- Input and engine configuration under `Config`
- Original character/enemy static-mesh source under `Content/ArtSource`
- Procedural texture tiles and OBJ material files
- Unreal Editor import helper: `Tools/ImportArtAssets.py`
- Art direction, import steps and honest implementation status under `Documentation`

## Quick start
1. Install Unreal Engine 5.4 and Visual Studio 2022 with the C++ game development workload.
2. Right-click `Elemi_The_Fading_Melody.uproject` and generate Visual Studio project files.
3. Open the project and allow Unreal to compile the C++ module.
4. Enable Python Editor Script Plugin and Editor Scripting Utilities.
5. Run `Tools/ImportArtAssets.py` in the Unreal Python console.
6. Follow `Documentation/ART_ASSET_IMPORT.md` to create the character/enemy Blueprints and place them in a NavMesh-enabled test map.

## Input
WASD move · Mouse look · Space jump · Left Shift dodge · Left Mouse attack · 1 standard form · 2 fire form

## Important
This is an updated source-development package, not a compiled Unreal project build.
The current environment has no Unreal Editor, UnrealBuildTool or Blender, so no editor compilation, asset import, animation rigging, in-engine playtest or Windows packaging has been performed. See `Documentation/PROJECT_STATUS.md`.
