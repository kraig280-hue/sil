# Art source import — Unreal Engine 5.4

The art source package contains four original OBJ meshes and eight procedural
color/grain texture tiles. The supplied tree-creature reference is used only
for material language and palette. Its silhouette is not copied.

## Import
1. Open the project in Unreal Engine 5.4.
2. Enable **Python Editor Script Plugin** and **Editor Scripting Utilities**.
3. Restart the editor if requested.
4. Run `Tools/ImportArtAssets.py` from the Unreal Python console.
5. Set import uniform scale to approximately 80 if the OBJ importer prompts
   for a scale; the source meshes are authored in meter-like units.
6. Review normals and collision. Keep the character mesh collision disabled;
   the Character capsule remains responsible for gameplay collision.

## Mesh assets
- `SM_Elemi_Standard.obj` — original standard-form character visual.
- `SM_Elemi_Fire.obj` — fire-form visual variant, including the scythe silhouette.
- `SM_BlindFaun.obj` — blind forest predator, vibration-sensitive.
- `SM_Shadow_Stalker.obj` — generic Shadow enemy visual.

## Blueprint hookup
Create `BP_Elemi` derived from `AElemiCharacter` and assign:
- `ArtMesh` -> `SM_Elemi_Standard`
- `StandardFormMesh` -> `SM_Elemi_Standard`
- `FireFormMesh` -> `SM_Elemi_Fire`

Create two Blueprints derived from `AElemiEnemyBase`:
- `BP_BlindFaun`: ArtMesh -> `SM_BlindFaun`; Tactic -> BlindFaun.
- `BP_ShadowStalker`: ArtMesh -> `SM_Shadow_Stalker`; Tactic -> ShadowStalker.

Place a Nav Mesh Bounds Volume over the playable arena and build navigation.
Assign the player pawn in the active GameMode and place both enemy Blueprints
inside the navigation bounds.

## Current limitation
These are static mesh source models, not skeletal meshes. No skinning, rig,
Animation Blueprint, animation montages, or in-engine material instances are
included yet. Those require a DCC/Unreal asset-authoring pass and validation
inside an installed Unreal Editor.
