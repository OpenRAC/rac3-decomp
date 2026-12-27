#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/transition_scene_load_mp.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_ui.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_0060AE30 */
#include "vu0.h"
__asm__(".extern D_L39_002402F4, 16");
__asm__(".extern D_L39_0024C188, 16");
__asm__(".extern D_L39_0024C190, 16");
__asm__(".extern D_L39_0024BA64, 16");
__asm__(".extern D_L39_0024BA65, 16");
__asm__(".extern D_L39_0024BA66, 16");
__asm__(".extern D_L39_0024BA68, 16");
__asm__(".extern D_L39_0024BA6C, 16");
__asm__(".extern D_L39_0024BA70, 16");
__asm__(".extern D_L39_0024BA74, 16");
__asm__(".extern D_L39_0024C9D0, 16");
__asm__(".extern D_L39_0024BF90, 16");
__asm__(".extern D_L39_0024C198, 16");
__asm__(".extern D_001D4BE0_sda, 4");
__asm__(".extern D_001DA124_sda, 4");
__asm__(".extern D_001DA128_sda, 4");
__asm__(".extern D_001DA130_sda, 4");

extern f32 screen_fade_mp[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B9D0, 16");
extern s32 screen_white_fade_mp[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B9D8, 16");
extern s32 vram_alloc_next_mp;
extern s32 texture_allocation_base_mp;
extern s32 memory_slots_mp[];
extern struct MpVramLayout mp_vram_layout;
extern struct MpTransitionState mp_transition_state;
extern struct MpDiscDirectory mp_disc_directory;
extern s32 D_001DA124_sda;
extern s32 D_001DA128_sda;
extern s32 D_001DA130_sda;
extern s32 moby_texture_addresses_mp[];
extern unsigned long shared_texture_registers_mp[];
extern u8 D_L39_00242D50[];
extern s32 moby_class_count_mp;
extern s32 moby_texture_count_mp;
extern s32 texture_data_base_mp;
extern s32 D_L39_00275030[];
extern unsigned long texture_preset_regs_mp[];
extern u8 point_lights[];
extern u8 point_light_piece_lists_mp[];
extern u8 directional_lights_mp[];
extern u8 default_directional_light_mp[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243EA0, 16");
extern u8 D_L39_00295FC0[];
extern s32 display_list_size_limit_mp;
extern TransitionSceneLoadView particle_array;
extern TransitionSceneLoadView particle_last_index;
extern u8 mp_view_context[];
extern u8 fog_red;
extern u8 fog_green;
extern u8 fog_blue;
extern f32 fog_near_distance_mp;
extern f32 fog_far_distance_mp;
extern f32 fog_near_intensity_mp;
extern f32 fog_far_intensity_mp;
extern s32 camera_underwater_mp[];
extern f32 D_L39_0024C9D0;
extern s32 D_L39_0024BF90;
extern s32 D_L39_0024C198;

extern void mem_slots_init_mp(void);
extern void screen_params_init(void);
extern void view_projection_setup_mp(void);
extern void packet_buffers_reset(void);
extern s32 net_update(void);
extern s32 disc_read_menu_mp(s32, s32, s32);
extern void fade_to_black_mp(s32);
extern void sound_disc_sync(s32);
extern void mp_flush_cache(s32);
extern s32 wad_decompress(s32, s32);
extern void upload_texture_images(s32, s32, s32, s32);
extern void sky_relocate(s32);
extern void moby_class_register(s32, s32, void *, s32);
extern void tfrag_data_prepare_mp(s32, s32);
extern void particle_textures_init(s32, s32, s32, s32);
extern void fx_textures_init(s32, s32);
extern void zero_qwords(void *, s32);
extern void copy_qwords(void *, void *, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void fog_apply(s32);
extern void reset_draw_queues(void);

/* Loads and sets up the level transition scene: reads and unpacks its data block for the
   transition type, uploads textures, registers the sky, moby classes, particle and effect
   textures, clears scratch tables and applies the scene's fog and view settings. */
void transition_scene_load_mp(s32 a0, s32 a1) {
    s32 i;
    s32 unpacked_size;
    s32 free_mem;
    TransitionSceneHeaderMp *header;
    s32 data_base;
    s32 tex_data;
    s32 m;
    s32 images;

    {
        s32 k;
        for (k = 0; k < 1; k++) {
            screen_fade_mp[k] = 1.0f;
            screen_white_fade_mp[k] = 0;
        }
    }
    display_list_size_limit_mp = 0x100000;
    mem_slots_init_mp();
    texture_allocation_base_mp = vram_alloc_next_mp = mp_vram_layout.palette_base;
    screen_params_init();
    view_projection_setup_mp();
    packet_buffers_reset();
    net_update();
    disc_read_menu_mp(memory_slots_mp[6] + 0x400000,
                      mp_disc_directory.scenes[mp_transition_state.scene_index].sector + mp_disc_directory.base_sector, mp_disc_directory.scenes[mp_transition_state.scene_index].sectors);
    net_update();
    fade_to_black_mp(5);
    net_update();
    sound_disc_sync(0);
    net_update();
    mp_flush_cache(0);
    unpacked_size = wad_decompress(memory_slots_mp[6] + 0x400000, memory_slots_mp[6]);
    mp_flush_cache(0);
    net_update();
    header = (TransitionSceneHeaderMp *)memory_slots_mp[6];
    free_mem = (s32)header + unpacked_size;
    data_base = (s32)header + header->data_offset;
    images = (s32)header + header->upload_offset;
    tex_data = data_base + header->pixel_data;
    memory_slots_mp[0x12] = free_mem;
    D_001DA124_sda = header->scene_flags;
    upload_texture_images(images, header->image_count, 0, (s32)header + header->uploads);
    if (D_001DA124_sda & 4) {
        TransitionTextureEntryMp *t = (TransitionTextureEntryMp *)((s32)header + header->textures);
        s32 n = header->texture_count;
        moby_texture_count_mp = n;
        for (i = 0; i < n; i++) {
            m = tex_data + t[i].unk_00;
            moby_texture_addresses_mp[i] = m + ((30 - plzcw_asm(t[i].unk_04)) << 28);
        }
    }
    if (D_001DA124_sda & 1) {
        sky_relocate(data_base + header->sky);
    }
    net_update();
    if (D_001DA124_sda & 4) {
        TransitionMobyClassEntryMp *o = (TransitionMobyClassEntryMp *)((s32)header + header->classes);
        moby_class_count_mp = 0;
        for (i = 0; i < header->class_count; i++, o++) {
            m = 0;
            if (o->model_offset != 0) {
                m = data_base + o->model_offset;
            }
            if (o->class_id == 0xD54) {
                continue;
            }
            if (o->use_cached_texture != 0) {
                shared_texture_registers_mp[1] = 0xFFA0000000E0;
                shared_texture_registers_mp[0] = mp_transition_state.cached_tex0;
                shared_texture_registers_mp[2] = 0x0040000400004000;
                moby_class_register(m, 0, D_L39_00242D50, o->class_id);
                D_L39_00275030[moby_class_count_mp - 1] = 0xFFFC0000;
            } else {
                moby_class_register(m, (s32)header + header->textures, o->remap, o->class_id);
            }
        }
    }
    net_update();
    if (D_001DA124_sda & 2) {
        s32 x = data_base + header->geometry;
        memory_slots_mp[7] = x;
        tfrag_data_prepare_mp(x, (s32)header + header->geometry_textures);
    }
    if (D_001DA124_sda & 0x10) {
        particle_textures_init((s32)header + header->resource_directory, data_base + header->resource_base, (s32)header + header->resource_entries, header->count);
    }
    texture_data_base_mp = data_base + header->effect_data;
    fx_textures_init((s32)header + header->effects, header->effect_count);
    {
        unsigned long t, u;
        s32 hi;
        m = (u32)(mp_vram_layout.pixel_base + (header->fallback_image << 2)) >> 8;
        hi = (u32)(mp_vram_layout.palette_base + header->fallback_palette) >> 8;
        t = (unsigned long)m | 0x1DB08000;
        u = ((unsigned long)hi << 37) | ((unsigned long)0xB800 << 19);
        texture_preset_regs_mp[0] = (t | u) | ((unsigned long)-1 << 63);
        texture_preset_regs_mp[1] = 0xFFA0000000E0;
        texture_preset_regs_mp[2] = 0x0040000400004000;
    }
    zero_qwords(point_lights, 0x100);
    zero_qwords(point_light_piece_lists_mp, 0x180);
    zero_qwords(directional_lights_mp, 0x400);
    copy_qwords(directional_lights_mp, default_directional_light_mp, 0x40);
    if (D_001DA124_sda & 8) {
        display_list_size_limit_mp -= 0x60000;
        D_001DA128_sda = header->extra_bytes;
    }
    free_mem += 0x400;
    memory_slots_mp[0x19] = free_mem;
    particle_array.free_mem = free_mem;
    free_mem += 0x20000;
    particle_last_index.free_mem = -1;
    particle_array.unk_04 = 0;
    particle_last_index.unk_04 = 0;
    zero_qwords(D_L39_00295FC0, 0x200);
    D_001DA130_sda = header->scene_value;
    if (header->environment != 0) {
        TransitionFogSettingsMp *s = (TransitionFogSettingsMp *)((s32)header + header->environment);
        struct MpViewContextRecord *b = mp_view_context;
        b->red = s->red;
        b->green = s->green;
        b->blue = s->blue;
        b->unk_250 = s->unk_0C;
        b->unk_254 = s->unk_10;
        b->unk_258 = s->unk_14;
        b->unk_228 = s->fog_near;
        b->unk_22C = s->fog_far;
        b->unk_238 = s->near_intensity;
        b->unk_23C = s->far_intensity;
        fog_blue = (u8)b->unk_258;
        fog_red = (u8)b->unk_250;
        fog_green = (u8)b->unk_254;
        fog_near_distance_mp = b->unk_228;
        fog_far_distance_mp = b->unk_22C;
        fog_near_intensity_mp = b->unk_238;
        fog_far_intensity_mp = b->unk_23C;
        gfx_set_fill_color(b->red, b->green, b->blue);
        camera_underwater_mp[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    memory_slots_mp[0x1A] = free_mem;
    D_L39_0024C9D0 = 983040.0f;
    D_L39_0024BF90 = 0x3C0;
    D_L39_0024C198 = 0x7D0000;
}
/* localdecomp:end func_L39_0060AE30 */
