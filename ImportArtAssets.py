# Run inside Unreal Editor (Window > Developer Tools > Output Log, Python console)
# Requires Editor Scripting Utilities / Python Editor Script Plugin.
import unreal
import os

PROJECT_DIR = unreal.Paths.project_dir()
SOURCE_DIR = os.path.join(PROJECT_DIR, "Content", "ArtSource")
DEST_MESH = "/Game/Art/Characters"
DEST_TEX = "/Game/Art/Textures"

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

def import_file(filename, destination):
    task = unreal.AssetImportTask()
    task.filename = os.path.join(SOURCE_DIR, filename)
    task.destination_path = destination
    task.automated = True
    task.replace_existing = True
    task.save = True
    asset_tools.import_asset_tasks([task])
    return task.imported_object_paths

for filename in [
    "SM_Elemi_Standard.obj",
    "SM_Elemi_Fire.obj",
    "SM_BlindFaun.obj",
    "SM_Shadow_Stalker.obj",
]:
    unreal.log("Importing model: " + filename)
    import_file(filename, DEST_MESH)

for filename in [
    "T_Bark.png", "T_Mycelium.png", "T_VioletBark.png",
    "T_PaleWood.png", "T_Leaf.png", "T_Ember.png",
    "T_Shadow.png", "T_Bone.png",
]:
    unreal.log("Importing texture: " + filename)
    import_file(filename, DEST_TEX)

unreal.EditorAssetLibrary.save_directory(DEST_MESH, only_if_is_dirty=False)
unreal.EditorAssetLibrary.save_directory(DEST_TEX, only_if_is_dirty=False)
unreal.log("Elemi art-source import finished. Assign imported meshes to the ArtMesh components in the character/enemy Blueprints.")
