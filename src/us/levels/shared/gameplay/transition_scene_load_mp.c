#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_transition_types.h"

/* NTSC-U version of `transition_scene_load_mp`. Constants changed from PAL to NTSC-U: 5 -> 6. */
/* localdecomp:start func_L39_00608730 */
#include "vu0.h"
__asm__(".extern D_L39_00240474, 16");
__asm__(".extern D_L39_0024C288_00608730, 16");
__asm__(".extern D_L39_0024C290, 16");
__asm__(".extern D_L39_0024BB64, 16");
__asm__(".extern D_L39_0024BB65, 16");
__asm__(".extern D_L39_0024BB66, 16");
__asm__(".extern D_L39_0024BB68_00608730, 16");
__asm__(".extern D_L39_0024BB6C_00608730, 16");
__asm__(".extern D_L39_0024BB70_00608730, 16");
__asm__(".extern D_L39_0024BB74, 16");
__asm__(".extern D_L39_0024CAD0_00608730, 16");
__asm__(".extern D_L39_0024C090, 16");
__asm__(".extern D_L39_0024C298, 16");
__asm__(".extern D_001D4BE0_sda_00608730, 4");
__asm__(".extern D_001DA124_sda_00608730, 4");
__asm__(".extern D_001DA128_sda_00608730, 4");
__asm__(".extern D_001DA130_sda_00608730, 4");

extern f32 screen_fade_mp_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BAD0, 16");
extern s32 D_L39_0024BAD8_00608730[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BAD8_00608730, 16");
extern s32 D_001D4BE0_sda_00608730;
extern s32 texture_allocation_base_mp_us;
extern s32 D_L39_0025F780_00608730[];
extern VramLayoutSceneMp D_L39_001FC5D0;
extern struct MpTransitionState mp_transition_state_us;
extern MpLoadTransitionSceneView mp_disc_directory_level_us;
extern s32 D_001DA124_sda_00608730;
extern s32 D_001DA128_sda_00608730;
extern s32 D_001DA130_sda_00608730;
extern s32 moby_texture_addresses_mp_us[];
extern unsigned long D_L39_00268B40[];
extern u8 D_L39_00242E90[];
extern s32 D_L39_0024C040_00608730;
extern s32 moby_texture_count_mp_us;
extern s32 texture_data_base_mp_us;
extern s32 D_L39_00275130[];
extern unsigned long texture_preset_regs_mp_us[];
extern u8 D_L39_002668C0_00608730[];
extern u8 D_L39_002669C0[];
extern u8 D_L39_002664C0[];
extern u8 D_L39_00244010[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00244010, 16");
extern u8 D_L39_002960C0[];
extern s32 D_L39_0024CBD8_00608730;
extern TransitionSceneLoadView D_L39_0024C288_00608730;
extern TransitionSceneLoadView D_L39_0024C290;
extern u8 mp_view_context_us[];
extern u8 fog_red_mp_us;
extern u8 fog_green_mp_us;
extern u8 fog_blue_mp_us;
extern f32 D_L39_0024BB68_00608730;
extern f32 D_L39_0024BB6C_00608730;
extern f32 D_L39_0024BB70_00608730;
extern f32 fog_far_intensity_mp_us;
extern s32 D_L39_0024E3D0[];
extern f32 D_L39_0024CAD0_00608730;
extern s32 D_L39_0024C090;
extern s32 D_L39_0024C298;

extern void mem_slots_init_mp(void);
extern void screen_params_init_us(void);
extern void view_projection_setup_mp(void);
extern void packet_buffers_reset_us(void);
extern s32 func_00195AE8(void);
extern void disc_read_menu_mp_us(s32, s32, s32);
extern void fade_to_black_mp_us(s32);
extern void sound_disc_sync_us(s32);
extern void mp_flush_cache_us(s32);
extern s32 wad_decompress_us(s32, s32);
extern void upload_texture_images(s32, s32, s32, s32);
extern void sky_relocate_us(s32);
extern void moby_class_register_us(s32, s32, void *, s32);
extern void tfrag_data_prepare_mp(s32, s32);
extern void particle_textures_init_us(s32, s32, s32, s32);
extern void fx_textures_init_us(s32, s32);
extern void zero_qwords_us(void *, s32);
extern void restore_draw_environment_us(void *, void *, s32);
extern void gfx_set_fill_color_us(s32, s32, s32);
extern void fog_apply_us(s32);
extern void reset_draw_queues_us(void);

/* Loads and sets up the level transition scene: reads and unpacks its data block for the
   transition type, uploads textures, registers the sky, moby classes, particle and effect
   textures, clears scratch tables and applies the scene's fog and view settings. */
void transition_scene_load_mp_us(s32 a0, s32 a1) {
    s32 i;
    s32 base;
    s32 buf;
    TransitionSceneHeaderMp *h;
    s32 data;
    s32 tex;
    s32 m;
    s32 lights;

    {
        s32 k;
        for (k = 0; k < 1; k++) {
            screen_fade_mp_us[k] = 1.0f;
            D_L39_0024BAD8_00608730[k] = 0;
        }
    }
    D_L39_0024CBD8_00608730 = 0x100000;
    mem_slots_init_mp();
    texture_allocation_base_mp_us = D_001D4BE0_sda_00608730 = D_L39_001FC5D0.unk_20;
    screen_params_init_us();
    view_projection_setup_mp();
    packet_buffers_reset_us();
    func_00195AE8();
    disc_read_menu_mp_us(D_L39_0025F780_00608730[6] + 0x400000,
                      mp_disc_directory_level_us.unk_12B8[mp_transition_state_us.scene_index].a + mp_disc_directory_level_us.unk_1284, mp_disc_directory_level_us.unk_12B8[mp_transition_state_us.scene_index].b);
    func_00195AE8();
    fade_to_black_mp_us(6);
    func_00195AE8();
    sound_disc_sync_us(0);
    func_00195AE8();
    mp_flush_cache_us(0);
    base = wad_decompress_us(D_L39_0025F780_00608730[6] + 0x400000, D_L39_0025F780_00608730[6]);
    mp_flush_cache_us(0);
    func_00195AE8();
    h = (TransitionSceneHeaderMp *)D_L39_0025F780_00608730[6];
    buf = (s32)h + base;
    data = (s32)h + h->data_offset;
    lights = (s32)h + h->upload_offset;
    tex = data + h->pixel_data;
    D_L39_0025F780_00608730[0x12] = buf;
    D_001DA124_sda_00608730 = h->scene_flags;
    upload_texture_images(lights, h->image_count, 0, (s32)h + h->uploads);
    if (D_001DA124_sda_00608730 & 4) {
        TransitionTextureEntryMp *t = (TransitionTextureEntryMp *)((s32)h + h->textures);
        s32 n = h->texture_count;
        moby_texture_count_mp_us = n;
        for (i = 0; i < n; i++) {
            m = tex + t[i].unk_00;
            moby_texture_addresses_mp_us[i] = m + ((30 - plzcw_asm(t[i].unk_04)) << 28);
        }
    }
    if (D_001DA124_sda_00608730 & 1) {
        sky_relocate_us(data + h->sky);
    }
    func_00195AE8();
    if (D_001DA124_sda_00608730 & 4) {
        TransitionMobyClassEntryMp *o = (TransitionMobyClassEntryMp *)((s32)h + h->classes);
        D_L39_0024C040_00608730 = 0;
        for (i = 0; i < h->class_count; i++, o++) {
            m = 0;
            if (o->model_offset != 0) {
                m = data + o->model_offset;
            }
            if (o->class_id == 0xD54) {
                continue;
            }
            if (o->use_cached_texture != 0) {
                D_L39_00268B40[1] = 0xFFA0000000E0;
                D_L39_00268B40[0] = mp_transition_state_us.cached_tex0;
                D_L39_00268B40[2] = 0x0040000400004000;
                moby_class_register_us(m, 0, D_L39_00242E90, o->class_id);
                D_L39_00275130[D_L39_0024C040_00608730 - 1] = 0xFFFC0000;
            } else {
                moby_class_register_us(m, (s32)h + h->textures, o->remap, o->class_id);
            }
        }
    }
    func_00195AE8();
    if (D_001DA124_sda_00608730 & 2) {
        s32 x = data + h->geometry;
        D_L39_0025F780_00608730[7] = x;
        tfrag_data_prepare_mp(x, (s32)h + h->geometry_textures);
    }
    if (D_001DA124_sda_00608730 & 0x10) {
        particle_textures_init_us((s32)h + h->resource_directory, data + h->resource_base, (s32)h + h->resource_entries, h->count);
    }
    texture_data_base_mp_us = data + h->effect_data;
    fx_textures_init_us((s32)h + h->effects, h->effect_count);
    {
        unsigned long t, u;
        s32 hi;
        m = (u32)(D_L39_001FC5D0.unk_34 + (h->fallback_image << 2)) >> 8;
        hi = (u32)(D_L39_001FC5D0.unk_20 + h->fallback_palette) >> 8;
        t = (unsigned long)m | 0x1DB08000;
        u = ((unsigned long)hi << 37) | ((unsigned long)0xB800 << 19);
        texture_preset_regs_mp_us[0] = (t | u) | ((unsigned long)-1 << 63);
        texture_preset_regs_mp_us[1] = 0xFFA0000000E0;
        texture_preset_regs_mp_us[2] = 0x0040000400004000;
    }
    zero_qwords_us(D_L39_002668C0_00608730, 0x100);
    zero_qwords_us(D_L39_002669C0, 0x180);
    zero_qwords_us(D_L39_002664C0, 0x400);
    restore_draw_environment_us(D_L39_002664C0, D_L39_00244010, 0x40);
    if (D_001DA124_sda_00608730 & 8) {
        D_L39_0024CBD8_00608730 -= 0x60000;
        D_001DA128_sda_00608730 = h->extra_bytes;
    }
    buf += 0x400;
    D_L39_0025F780_00608730[0x19] = buf;
    D_L39_0024C288_00608730.free_mem = buf;
    buf += 0x20000;
    D_L39_0024C290.free_mem = -1;
    D_L39_0024C288_00608730.unk_04 = 0;
    D_L39_0024C290.unk_04 = 0;
    zero_qwords_us(D_L39_002960C0, 0x200);
    D_001DA130_sda_00608730 = h->scene_value;
    if (h->environment != 0) {
        TransitionFogSettingsMp *s = (TransitionFogSettingsMp *)((s32)h + h->environment);
        struct MpViewContextRecord *b = mp_view_context_us;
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
        fog_blue_mp_us = (u8)b->unk_258;
        fog_red_mp_us = (u8)b->unk_250;
        fog_green_mp_us = (u8)b->unk_254;
        D_L39_0024BB68_00608730 = b->unk_228;
        D_L39_0024BB6C_00608730 = b->unk_22C;
        D_L39_0024BB70_00608730 = b->unk_238;
        fog_far_intensity_mp_us = b->unk_23C;
        gfx_set_fill_color_us(b->red, b->green, b->blue);
        D_L39_0024E3D0[0] = 0;
        fog_apply_us(0);
    }
    reset_draw_queues_us();
    D_L39_0025F780_00608730[0x1A] = buf;
    D_L39_0024CAD0_00608730 = 983040.0f;
    D_L39_0024C090 = 0x3C0;
    D_L39_0024C298 = 0x7D0000;
}
/* localdecomp:end func_L39_00608730 */
