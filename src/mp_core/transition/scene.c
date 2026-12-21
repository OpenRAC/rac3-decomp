#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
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
    s32 sceneFlags; s32 uploadOffset; s32 dataOffset; u8 pC[4]; s32 uploadCount; s32 uploads; s32 geometry; s32 f1C; s32 geometryTextures; s32 sky; s32 classCount; u8 p2C[4];
    s32 classes; u8 p34[4]; s32 textureCount; s32 textures; s32 resourceDirectory; s32 resourceCount; s32 resourceEntries; s32 effectCount; s32 effects; s32 fallbackImage; s32 fallbackPalette;
    s32 pixelData; s32 resourceBase; s32 effectData; s32 extraBytes; u8 p6C[0x28]; s32 environment; s32 sceneValue;
} TransitionHeader;
typedef struct { s32 pixelOffset; u16 width; u8 p6[0xA]; } TransitionTexture;
typedef struct { s32 modelOffset; s32 classId; s32 useCachedTexture; u8 pC[4]; u8 textureMap[0x10]; } TransitionClass;
typedef struct { s32 clearRed; s32 clearGreen; s32 clearBlue; s32 fogRed; s32 fogGreen; s32 fogBlue; f32 fogNear; f32 fogFar; f32 nearIntensity; f32 farIntensity; } SceneEnvironment;

extern f32 D_00244190[] __attribute__((section(".sdata")));
__asm__(".extern D_00244190, 16");
extern s32 D_00244198[] __attribute__((section(".sdata")));
__asm__(".extern D_00244198, 16");
extern s32 mp_texture_cursor;
extern s32 mp_texture_allocation_base;
extern s32 mp_memory_slots[];
typedef struct { u8 p0[0x20]; s32 paletteBase; u8 p24[0x10]; s32 pixelBase; } TextureMemory;
extern TextureMemory mp_vram_layout;
typedef struct { u8 p0[0x2E]; s16 sceneIndex; u8 p30[8]; unsigned long cachedTex0; } TransitionState;
extern TransitionState mp_transition_state;
typedef struct { u8 p0[0x1284]; s32 baseSector; u8 p1288[0x30]; struct { s32 sector; s32 sectors; } scenes[1]; } SceneDirectory;
extern SceneDirectory mp_disc_directory;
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
typedef struct { s32 address; s32 count; } SceneWorkspace;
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

/* mp_load_transition_scene: Load the selected scene into the menu arena. Unpack its textures,
   models and sky, then apply the scene's fog and clear colour if present. Both callback
   arguments are unused. */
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
    mp_texture_allocation_base = mp_texture_cursor = mp_vram_layout.paletteBase;
    mp_init_viewport();
    mp_rebuild_projection();
    mp_reset_packet_buffers();
    net_update();
    /* Stage the compressed scene 4 MiB above its unpack destination. */
    mp_submit_menu_read(mp_memory_slots[6] + 0x400000,
                      mp_disc_directory.scenes[mp_transition_state.sceneIndex].sector + mp_disc_directory.baseSector, mp_disc_directory.scenes[mp_transition_state.sceneIndex].sectors);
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
                mp_cached_texture_registers[0] = mp_transition_state.cachedTex0;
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
        address = (u32)(mp_vram_layout.pixelBase + (header->fallbackImage << 2)) >> 8;
        paletteBlock = (u32)(mp_vram_layout.paletteBase + header->fallbackPalette) >> 8;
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
        u8 *view = mp_view_parameters;
        *(s32 *)(view + 0x25C) = environment->clearRed;
        *(s32 *)(view + 0x260) = environment->clearGreen;
        *(s32 *)(view + 0x264) = environment->clearBlue;
        *(s32 *)(view + 0x250) = environment->fogRed;
        *(s32 *)(view + 0x254) = environment->fogGreen;
        *(s32 *)(view + 0x258) = environment->fogBlue;
        *(f32 *)(view + 0x228) = environment->fogNear;
        *(f32 *)(view + 0x22C) = environment->fogFar;
        *(f32 *)(view + 0x238) = environment->nearIntensity;
        *(f32 *)(view + 0x23C) = environment->farIntensity;
        mp_default_fog_blue = view[0x258];
        mp_default_fog_red = view[0x250];
        mp_default_fog_green = view[0x254];
        mp_default_fog_near_distance = *(f32 *)(view + 0x228);
        mp_default_fog_far_distance = *(f32 *)(view + 0x22C);
        mp_default_fog_near_intensity = *(f32 *)(view + 0x238);
        mp_default_fog_far_intensity = *(f32 *)(view + 0x23C);
        mp_set_clear_colour(*(s32 *)(view + 0x25C), *(s32 *)(view + 0x260), *(s32 *)(view + 0x264));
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
