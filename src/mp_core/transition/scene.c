#include "common.h"
#include "structs/mp_core_records.h"
#include "structs/globals_ui.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_load_transition_scene */
#include "vu0.h"
__asm__(".extern mp_texture_allocation_base, 16");
__asm__(".extern mp_first_scene_workspace, 16");
__asm__(".extern mp_second_scene_workspace, 16");
__asm__(".extern mp_default_fog_red, 16");
__asm__(".extern mp_default_fog_green, 16");
__asm__(".extern mp_default_fog_blue, 16");
__asm__(".extern mp_default_fog_near_distance, 16");
__asm__(".extern mp_default_fog_far_distance, 16");
__asm__(".extern mp_default_fog_near_intensity, 16");
__asm__(".extern mp_default_fog_far_intensity, 16");
__asm__(".extern D_00244950, 16");
__asm__(".extern D_00244890, 16");
__asm__(".extern mp_view_depth_limit, 16");
__asm__(".extern mp_texture_cursor, 4");
__asm__(".extern mp_transition_scene_flags, 4");
__asm__(".extern mp_scene_extra_bytes, 4");
__asm__(".extern D_00243670, 4");
typedef struct {
    /* 0x00 */ s32 sceneFlags;
    /* 0x04 */ s32 uploadOffset;
    /* 0x08 */ s32 dataOffset;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 uploadCount;
    /* 0x14 */ s32 uploads;
    /* 0x18 */ s32 geometry;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 geometryTextures;
    /* 0x24 */ s32 sky;
    /* 0x28 */ s32 classCount;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 classes;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 textureCount;
    /* 0x3C */ s32 textures;
    /* 0x40 */ s32 resourceDirectory;
    /* 0x44 */ s32 resourceCount;
    /* 0x48 */ s32 resourceEntries;
    /* 0x4C */ s32 effectCount;
    /* 0x50 */ s32 effects;
    /* 0x54 */ s32 fallbackImage;
    /* 0x58 */ s32 fallbackPalette;
    /* 0x5C */ s32 pixelData;
    /* 0x60 */ s32 resourceBase;
    /* 0x64 */ s32 effectData;
    /* 0x68 */ s32 extraBytes;
    /* 0x6C */ u8 unk_6C[0x28];
    /* 0x94 */ s32 environment;
    /* 0x98 */ s32 sceneValue;
} TransitionHeader;
typedef struct {
    /* 0x00 */ s32 pixelOffset;
    /* 0x04 */ u16 width;
    /* 0x06 */ u8 unk_06[0xA];
} TransitionTexture;
typedef struct {
    /* 0x00 */ s32 modelOffset;
    /* 0x04 */ s32 classId;
    /* 0x08 */ s32 useCachedTexture;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ u8 textureMap[0x10];
} TransitionClass;
typedef struct {
    /* 0x00 */ s32 clearRed;
    /* 0x04 */ s32 clearGreen;
    /* 0x08 */ s32 clearBlue;
    /* 0x0C */ s32 fogRed;
    /* 0x10 */ s32 fogGreen;
    /* 0x14 */ s32 fogBlue;
    /* 0x18 */ f32 fogNear;
    /* 0x1C */ f32 fogFar;
    /* 0x20 */ f32 nearIntensity;
    /* 0x24 */ f32 farIntensity;
} SceneEnvironment;

extern f32 D_00244190[] __attribute__((section(".sdata")));
__asm__(".extern D_00244190, 16");
extern s32 D_00244198[] __attribute__((section(".sdata")));
__asm__(".extern D_00244198, 16");
extern s32 mp_texture_cursor;
extern s32 mp_texture_allocation_base;
extern s32 mp_memory_slots[];
extern struct MpVramLayout mp_vram_layout;
extern struct MpTransitionState mp_transition_state;
extern struct MpDiscDirectory mp_disc_directory;
extern s32 mp_transition_scene_flags;
extern s32 mp_scene_extra_bytes;
extern s32 D_00243670;
extern s32 mp_transition_texture_addresses[];
extern unsigned long mp_cached_texture_registers[];
extern u8 mp_cached_class_texture_map[];
extern s32 mp_moby_class_count;
extern s32 mp_transition_texture_count;
extern s32 mp_effect_image_base;
extern s32 mp_moby_class_limits[];
extern unsigned long mp_fallback_texture[];
extern u8 D_0024CC40[];
extern u8 D_0024CD40[];
extern u8 mp_initial_scene_table[];
extern u8 mp_scene_table_defaults[] __attribute__((section(".sdata")));
__asm__(".extern mp_scene_table_defaults, 16");
extern u8 D_0024D380[];
extern s32 mp_packet_buffer_size;
typedef struct {
    /* 0x00 */ s32 address;
    /* 0x04 */ s32 count;
} SceneWorkspace;
extern SceneWorkspace mp_first_scene_workspace;
extern SceneWorkspace mp_second_scene_workspace;
extern u8 mp_view_parameters[];
extern u8 mp_default_fog_red;
extern u8 mp_default_fog_green;
extern u8 mp_default_fog_blue;
extern f32 mp_default_fog_near_distance;
extern f32 mp_default_fog_far_distance;
extern f32 mp_default_fog_near_intensity;
extern f32 mp_default_fog_far_intensity;
extern s32 D_00245210[];
extern f32 D_00244950;
extern s32 D_00244890;
extern s32 mp_view_depth_limit;

extern void mp_init_memory_slots(void);
extern void mp_init_viewport(void);
extern void mp_rebuild_projection(void);
extern void mp_reset_packet_buffers(void);
extern s32 net_update(void);
extern s32 mp_submit_menu_read(s32, s32, s32);
extern void mp_fade_out(s32);
extern void sound_disc_sync(s32);
extern void func_001264E0(s32);
extern s32 func_0028BBE0(s32, s32);
extern void mp_upload_level_textures(s32, s32, s32, s32);
extern void mp_relocate_sky(s32);
extern void mp_register_moby_class(s32, s32, void *, s32);
extern void mp_patch_level_geometry(s32, s32);
extern void mp_relocate_level_resources(s32, s32, s32, s32);
extern void func_002863A8(s32, s32);
extern void func_00280158(void *, s32);
extern void func_00280220(void *, void *, s32);
extern void mp_set_clear_colour(s32, s32, s32);
extern void mp_select_camera_fog(s32);
extern void mp_reset_view_state(void);

/*
 * Load the selected scene into the menu arena. Unpack its textures, models and sky, then apply the
 * scene's fog and clear colour if present. Both callback arguments are unused.
 */
void mp_load_transition_scene(s32 unusedA, s32 unusedB) {
    s32 index;
    s32 unpackedBytes;
    s32 cursor;
    TransitionHeader *header;
    s32 data;
    s32 pixels;
    s32 address;
    s32 uploadData;

    {
        s32 viewIndex;
        for (viewIndex = 0; viewIndex < 1; viewIndex++) {
            D_00244190[viewIndex] = 1.0f;
            D_00244198[viewIndex] = 0;
        }
    }
    mp_packet_buffer_size = 0x100000;
    mp_init_memory_slots();
    mp_texture_allocation_base = mp_texture_cursor = mp_vram_layout.palette_base;
    mp_init_viewport();
    mp_rebuild_projection();
    mp_reset_packet_buffers();
    net_update();
    /* Stage the compressed scene 4 MiB above its unpack destination. */
    mp_submit_menu_read(mp_memory_slots[6] + 0x400000,
                      mp_disc_directory.scenes[mp_transition_state.scene_index].sector + mp_disc_directory.base_sector, mp_disc_directory.scenes[mp_transition_state.scene_index].sectors);
    net_update();
    mp_fade_out(5);
    net_update();
    sound_disc_sync(0);
    net_update();
    func_001264E0(0);
    unpackedBytes = func_0028BBE0(mp_memory_slots[6] + 0x400000, mp_memory_slots[6]);
    func_001264E0(0);
    net_update();
    header = (TransitionHeader *)mp_memory_slots[6];
    cursor = (s32)header + unpackedBytes;
    data = (s32)header + header->dataOffset;
    uploadData = (s32)header + header->uploadOffset;
    pixels = data + header->pixelData;
    mp_memory_slots[0x12] = cursor;
    mp_transition_scene_flags = header->sceneFlags;
    mp_upload_level_textures(uploadData, header->uploadCount, 0, (s32)header + header->uploads);
    if (mp_transition_scene_flags & 4) {
        TransitionTexture *texture = (TransitionTexture *)((s32)header + header->textures);
        s32 textureCount = header->textureCount;
        mp_transition_texture_count = textureCount;
        for (index = 0; index < textureCount; index++) {
            address = pixels + texture[index].pixelOffset;
            /* The high nibble holds the base-two log of the texture width. */
            mp_transition_texture_addresses[index] = address + ((30 - plzcw_asm(texture[index].width)) << 28);
        }
    }
    if (mp_transition_scene_flags & 1) {
        mp_relocate_sky(data + header->sky);
    }
    net_update();
    if (mp_transition_scene_flags & 4) {
        TransitionClass *mobyClass = (TransitionClass *)((s32)header + header->classes);
        mp_moby_class_count = 0;
        for (index = 0; index < header->classCount; index++, mobyClass++) {
            address = 0;
            if (mobyClass->modelOffset != 0) {
                address = data + mobyClass->modelOffset;
            }
            if (mobyClass->classId == 0xD54) {
                continue;
            }
            /* Some classes reuse the transition's cached TEX0 value. */
            if (mobyClass->useCachedTexture != 0) {
                mp_cached_texture_registers[1] = 0xFFA0000000E0;
                mp_cached_texture_registers[0] = mp_transition_state.cached_tex0;
                mp_cached_texture_registers[2] = 0x0040000400004000;
                mp_register_moby_class(address, 0, mp_cached_class_texture_map, mobyClass->classId);
                mp_moby_class_limits[mp_moby_class_count - 1] = 0xFFFC0000;
            } else {
                mp_register_moby_class(address, (s32)header + header->textures, mobyClass->textureMap, mobyClass->classId);
            }
        }
    }
    net_update();
    if (mp_transition_scene_flags & 2) {
        s32 geometry = data + header->geometry;
        mp_memory_slots[7] = geometry;
        mp_patch_level_geometry(geometry, (s32)header + header->geometryTextures);
    }
    if (mp_transition_scene_flags & 0x10) {
        mp_relocate_level_resources((s32)header + header->resourceDirectory, data + header->resourceBase, (s32)header + header->resourceEntries, header->resourceCount);
    }
    mp_effect_image_base = data + header->effectData;
    func_002863A8((s32)header + header->effects, header->effectCount);
    {
        unsigned long texture, paletteBits;
        s32 paletteBlock;
        address = (u32)(mp_vram_layout.pixel_base + (header->fallbackImage << 2)) >> 8;
        paletteBlock = (u32)(mp_vram_layout.palette_base + header->fallbackPalette) >> 8;
        texture = (unsigned long)address | 0x1DB08000;
        paletteBits = ((unsigned long)paletteBlock << 37) | ((unsigned long)0xB800 << 19);
        mp_fallback_texture[0] = (texture | paletteBits) | ((unsigned long)-1 << 63);
        mp_fallback_texture[1] = 0xFFA0000000E0;
        mp_fallback_texture[2] = 0x0040000400004000;
    }
    func_00280158(D_0024CC40, 0x100);
    func_00280158(D_0024CD40, 0x180);
    func_00280158(mp_initial_scene_table, 0x400);
    func_00280220(mp_initial_scene_table, mp_scene_table_defaults, 0x40);
    /* Reserve 384 KiB for scenes that need the extra buffer. */
    if (mp_transition_scene_flags & 8) {
        mp_packet_buffer_size -= 0x60000;
        mp_scene_extra_bytes = header->extraBytes;
    }
    cursor += 0x400;
    mp_memory_slots[0x19] = cursor;
    mp_first_scene_workspace.address = cursor;
    cursor += 0x20000;
    mp_second_scene_workspace.address = -1;
    mp_first_scene_workspace.count = 0;
    mp_second_scene_workspace.count = 0;
    func_00280158(D_0024D380, 0x200);
    D_00243670 = header->sceneValue;
    if (header->environment != 0) {
        SceneEnvironment *environment = (SceneEnvironment *)((s32)header + header->environment);
        struct MpViewParameter *view = mp_view_parameters;
        view->clear_red = environment->clearRed;
        view->green = environment->clearGreen;
        view->blue = environment->clearBlue;
        view->mp_default_fog_red = environment->fogRed;
        view->mp_default_fog_green = environment->fogGreen;
        view->mp_default_fog_blue = environment->fogBlue;
        view->mp_default_fog_near_distance = environment->fogNear;
        view->mp_default_fog_far_distance = environment->fogFar;
        view->mp_default_fog_near_intensity = environment->nearIntensity;
        view->mp_default_fog_far_intensity = environment->farIntensity;
        mp_default_fog_blue = (u8)view->mp_default_fog_blue;
        mp_default_fog_red = (u8)view->mp_default_fog_red;
        mp_default_fog_green = (u8)view->mp_default_fog_green;
        mp_default_fog_near_distance = view->mp_default_fog_near_distance;
        mp_default_fog_far_distance = view->mp_default_fog_far_distance;
        mp_default_fog_near_intensity = view->mp_default_fog_near_intensity;
        mp_default_fog_far_intensity = view->mp_default_fog_far_intensity;
        mp_set_clear_colour(view->clear_red, view->green, view->blue);
        D_00245210[0] = 0;
        mp_select_camera_fog(0);
    }
    mp_reset_view_state();
    mp_memory_slots[0x1A] = cursor;
    D_00244950 = 983040.0f;
    D_00244890 = 0x3C0;
    mp_view_depth_limit = 0x7D0000;
}
/* localdecomp:end mp_load_transition_scene */

LINKER_REMNANT("asm/mp_core/remnants", func_00295048);
