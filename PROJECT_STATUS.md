# Elemi & The Fading Melody — development status

## Approved decisions
- Engine target: Unreal Engine 5.4, C++ foundation with Blueprint extension.
- First milestone: polished Vertical Slice in the Whispering Forest.
- Uploaded tree-creature image: enemy-only material, texture and color reference.
- Do not copy the reference creature's silhouette or identity.
- First enemy concepts use existing lore: Blind Faun and a generic Shadow.
- Boss concepts require user approval before inclusion.

## Added in this development pass
- Four original stylized organic OBJ meshes: Elemi Standard, Elemi Fire,
  Blind Faun and Shadow Stalker.
- Eight original procedural color/grain texture tiles.
- OBJ/MTL source files and an Unreal Editor Python import helper.
- Character form mesh slots and runtime form mesh switching.
- Basic attack trace, damage application to enemy base, stamina cost and regen.
- Keyboard bindings: WASD movement, mouse camera, Space jump, Shift dodge,
  left mouse attack, 1 standard form, 2 fire form.
- Two enemy tactics in the shared enemy base:
  - Blind Faun detects moving/running player at greater range.
  - Shadow Stalker uses a shorter detection radius and faster pursuit.
- Enemy AI controller class assignment and static-mesh visual slot.
- Import and Blueprint hookup documentation.

## Not yet implemented / not verified
- No Unreal Engine, UnrealBuildTool or Blender executable is installed in this
  execution environment. C++ compilation and editor startup were not tested.
- OBJ models are static meshes. They do not yet have skeletons, skin weights,
  control rigs, Animation Blueprints or authored animation clips.
- Imported assets are source files in `Content/ArtSource`; they are not yet
  imported `.uasset` files and are not automatically placed in a level.
- Materials are provided as MTL references and texture tiles; final Unreal
  material instances and shader tuning remain to be authored in the editor.
- No polished combat animation windows, hit reactions, death animation,
  stealth state machine, vibration/audio perception system, boss, HUD cross,
  complete death/respawn, save/load, checkpoint, menu or packaged Windows build.
- The enemy AI is a first-pass pursuit/contact-attack implementation, not a
  finished behavior tree or production combat AI.
- No in-engine playtest or performance test has been performed.

## Required next pass
1. Import art assets with `Tools/ImportArtAssets.py`.
2. Create the three Blueprint classes and assign imported static meshes.
3. Compile the C++ project in Unreal Engine 5.4 and resolve any version-specific
   API/compiler issues.
4. Build a NavMesh test arena and validate movement, form switching, attack
   traces, enemy perception and pursuit.
5. Create proper skeletal rigs and animation clips for all three characters.
6. Replace static visual variants with skinned skeletal meshes and montage-driven
   attacks/transformation/hit/death animations.
7. Add UI, checkpoints, inventory/acorn, audio-reactive world interactions,
   and the complete short vertical-slice encounter.
