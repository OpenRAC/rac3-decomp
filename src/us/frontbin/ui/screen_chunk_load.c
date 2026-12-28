#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/ui_types.h"

/* NTSC-U version of `screen_chunk_load`: `fade_to_black`(5) -> (6). */
/* localdecomp:start func_U_003B6528 */
/* localdecomp:start func_U_003B6528 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ s32 red;
    /* 0x04 */ s32 green;
    /* 0x08 */ s32 blue;
    /* 0x0C */ RGBA unk_0C;
    /* 0x10 */ RGBA unk_10;
    /* 0x14 */ RGBA unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 fog_far_int;
} SceneFogSettings;
typedef struct { u8 pad[0x18]; s32 unk_18; s32 unk_1C; u8 pad20[0x2E - 0x20]; s16 unk_2E; s32 unk_30; u8 pad34[4]; unsigned long unk_38; } P_003B6528;
typedef struct { u8 pad[0x1284 + DISC_TOC_SHIFT]; s32 unk_1284; u8 pad1288[0x12B8 - 0x1288]; struct { s32 a, b; } t[1]; } L_003B6528;
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u8 pad24[0x34 - 0x24];
    /* 0x34 */ u32 unk_34;
} V_003B6528;
typedef struct {
    /* 0x000 */ u8 pad[0x228];
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 pad230[8];
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ u8 pad240[0x10];
    /* 0x250 */ RGBA unk_250;
    /* 0x254 */ RGBA unk_254;
    /* 0x258 */ RGBA unk_258;
    /* 0x25C */ s32 red;
    /* 0x260 */ s32 green;
    /* 0x264 */ s32 blue;
} SceneViewFog;
typedef struct {
    /* 0x00 */ u8 *packets;
    /* 0x04 */ u8 pad4[2];
    /* 0x06 */ u8 metal_count;
    /* 0x07 */ u8 metal_start;
} X_003B6528;

extern struct Hero hero_us;
extern f32 D_U_001D9C50[] __attribute__((section(".sdata")));
extern s32 screen_fade_white_us[] __attribute__((section(".sdata")));
extern s32 packet_buffer_size_us;
extern V_003B6528 D_001A1ED0;
extern s32 vram_alloc_ptr_us;
extern s32 vram_alloc_base_us;
extern u8 D_U_001D9E00[];
extern u8 moby_class_slots_us[];
extern u8 moby_class_texture_remaps_us[];
extern s32 D_U_002D9CB0[];
extern u8 D_001CCFD0[];
extern P_003B6528 D_0016C580;
extern u32 ship_config_us;
extern s32 D_001D4B60;
extern struct PlayerBolts player_bolts_us;
extern L_003B6528 disc_toc_us;
extern SceneMemoryRegions D_U_00227600;
extern s32 transition_scene_flags_us;
__asm__(".extern D_U_001D8D04, 4");
extern s32 tfrag_texture_count_us;
extern s32 tfrag_texture_addresses_us[];
extern s32 moby_texture_count_us;
extern s32 moby_texture_addresses_us[];
extern s32 moby_class_count_us;
extern unsigned long texture_preset_registers_us[];
extern u8 mp_staging_match_settings_us[];
extern s32 texture_data_base_us;
extern u8 scene_light_table_us[];
extern u8 point_light_spheres_us[];
extern u8 point_light_caches_us[];
extern u8 scene_light_table_defaults_us[] __attribute__((section(".sdata")));
extern unsigned long special_texture_registers_us[];
extern struct Moby *D_U_001DA51C;
extern struct Moby *moby_dynamic_start_us;
extern struct Moby *D_U_001DA524;
extern s32 moby_pvar_block_count_us;
extern u8 *moby_pvar_blocks_us;
extern s16 moby_class_ids_us[];
extern X_003B6528 *D_U_002D67C0[];
extern struct Moby *cutscene_class0_moby_us;
extern s32 transition_scene_extra_bytes_us;
__asm__(".extern D_U_001D8D08, 4");
extern u8 *D_U_001DA640;
extern s32 D_U_001DA644;
extern s32 D_U_001DA648;
extern s32 D_U_001DA64C;
extern u8 D_U_002F86C0[];
extern SceneViewFog render_view_state_us;
extern u8 fog_color_r_us, fog_color_g_us, fog_color_b_us;
extern f32 fog_near_distance_us, fog_far_distance_us, fog_near_intensity_us, fog_far_intensity_us;
extern s32 camera_underwater_flag_us[];
extern f32 D_U_001DA710;
extern s32 D_U_001DA550;
extern s32 D_U_001DA650;
extern u32 transition_sound_bank_count_us;

extern void init_memory_slots(void);
extern void fill_words();
extern void zero_qwords();
extern void copy_qwords();
extern void screen_params_init(void);
extern void view_projection_setup();
extern void packet_buffers_reset(void);
extern void texture_slot_load(s32);
extern void ship_load(s32);
extern void armor_load(s32);
extern s32 disc_read_blocking();
extern void fade_to_black(s32);
extern void func_13CDF0(s32);
extern void func_11F0A0();
extern void wad_decompress(u8 *, u32);
extern void textures_upload_to_gs(u8 *, s32, s32, u8 *);
extern void sky_relocate(u8 *);
extern void moby_class_register(u8 *, u8 *, u8 *, s32);
extern void screen_tex_table_load(u8 *, u8 *);
extern void particle_textures_init(u8 *, u8 *, u8 *, s32);
extern void fx_textures_init(u8 *, s32);
extern void moby_init();
extern void matrix_from_angles(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
extern u32 moby_pvar_table_init(s32, s32);
extern void armor_install(s32);
extern void armor_attach(X_003B6528 *, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void fog_apply(s32);
extern void reset_draw_queues(void);


/* Loads and sets up the level transition scene: unpacks its data block, registers textures,
   classes and animations, creates the scene's mobys plus 0x41 spare slots, and applies its fog
   and view settings. reload_ship also reloads the ship paint and hull if the configuration
   changed. */
void screen_chunk_load(s32 reload, s32 unused) {
    ScreenChunkLoadView *g;
    s32 i;
    u8 saved;
    SceneChunkHeader *hdr;
    u8 *data;
    u8 *end;
    u8 *base;
    s32 size;
    s32 n;
    u8 sp[0x40] __attribute__((aligned(16)));
    long tex0lo;
    long tex0hi;
    s32 addr;
    u8 *tex;

    g = &hero_us;
    g->unk_2E8 = -1.0f;
    g->unk_2E0 = 0;
    g->unk_2E4 = 0;
    g->body_moby = 0;
    {
        s32 j;
        for (j = 0; j < 1; j++) {
            D_U_001D9C50[j] = 1.0f;
            screen_fade_white_us[j] = 0;
        }
    }
    packet_buffer_size_us = 0x100000;
    init_memory_slots();
    vram_alloc_base_us = vram_alloc_ptr_us = D_001A1ED0.unk_20;
    fill_words(D_U_001D9E00, 0x87654321, 16);
    fill_words(moby_class_slots_us, -1, 0x2000);
    fill_words(moby_class_texture_remaps_us, -1, 0xF00);
    fill_words(D_U_002D9CB0, 0, 0xF0);
    screen_params_init();
    view_projection_setup();
    packet_buffers_reset();
    saved = D_001CCFD0[7];
    D_001CCFD0[7] = 0;
    if (reload != 0) {
        s32 a = (ship_config_us >> 16) & 0x1F;
        s32 b;
        if (D_0016C580.unk_30 != a) {
            texture_slot_load(a);
        }
        b = ship_config_us & 3;
        if (D_0016C580.unk_18 != b) {
            ship_load(b);
        }
    }
    {
        s32 c = player_bolts_us.worn_armor;
        if (D_001D4B60 != c) {
            armor_load(c);
        }
    }
    D_001CCFD0[7] = saved;
    disc_read_blocking((u8 *)D_U_00227600.unk_18 + 0x400000,
                  disc_toc_us.t[D_0016C580.unk_2E].a + disc_toc_us.unk_1284,
                  disc_toc_us.t[D_0016C580.unk_2E].b);
    fade_to_black(6);
    func_13CDF0(0);
    func_11F0A0(0);
    size = ((s32 (*)(u8 *, u32))wad_decompress)((u8 *)D_U_00227600.unk_18 + 0x400000,
                                                (u32)D_U_00227600.unk_18);
    func_11F0A0(0);
    hdr = D_U_00227600.unk_18;
    end = (u8 *)hdr + size;
    data = (u8 *)hdr + hdr->unk_08;
    tex = (u8 *)hdr + hdr->unk_04;
    base = data + hdr->unk_5C;
    D_U_00227600.heap_end = end;
    transition_scene_flags_us = hdr->unk_00;
    textures_upload_to_gs(tex, hdr->image_count, 0, (u8 *)hdr + hdr->unk_14);
    if (transition_scene_flags_us & 2) {
        ScreenChunkLoadSceneTextureEntry *t = (ScreenChunkLoadSceneTextureEntry *)((u8 *)hdr + hdr->unk_20);
        s32 cnt = hdr->unk_1C;
        tfrag_texture_count_us = cnt;
        for (i = 0; i < cnt; i++) {
            addr = (s32)base + t[i].off;
            tfrag_texture_addresses_us[i] = addr + ((30 - plzcw_asm(t[i].unk_04)) << 28);
        }
    }
    if (transition_scene_flags_us & 4) {
        ScreenChunkLoadSceneTextureEntry *t = (ScreenChunkLoadSceneTextureEntry *)((u8 *)hdr + hdr->unk_3C);
        s32 cnt = hdr->unk_38;
        moby_texture_count_us = cnt;
        for (i = 0; i < cnt; i++) {
            addr = (s32)base + t[i].off;
            moby_texture_addresses_us[i] = addr + ((30 - plzcw_asm(t[i].unk_04)) << 28);
        }
    }
    if (transition_scene_flags_us & 1) {
        sky_relocate(data + hdr->unk_24);
    }
    if (transition_scene_flags_us & 4) {
        SceneMobyClassEntry *c = (SceneMobyClassEntry *)((u8 *)hdr + hdr->unk_30);
        moby_class_count_us = 0;
        for (i = 0; i < hdr->unk_28; i++, c++) {
            u8 *m = c->off ? data + c->off : 0;
            if (c->oclass != 0xD54) {
                if (c->unk_08 != 0) {
                    texture_preset_registers_us[1] = 0xFFA0000000E0;
                    texture_preset_registers_us[0] = D_0016C580.unk_38;
                    texture_preset_registers_us[2] = 0x0040000400004000;
                    moby_class_register(m, 0, mp_staging_match_settings_us, c->oclass);
                    D_U_002D9CB0[moby_class_count_us - 1] = 0xFFFC0000;
                } else {
                    moby_class_register(m, (u8 *)hdr + hdr->unk_3C, c->remap, c->oclass);
                }
            }
        }
    }
    if (transition_scene_flags_us & 2) {
        screen_tex_table_load(D_U_00227600.unk_1C = data + hdr->unk_18, (u8 *)hdr + hdr->unk_20);
    }
    if (transition_scene_flags_us & 0x10) {
        particle_textures_init((u8 *)hdr + hdr->unk_40, data + hdr->unk_60, (u8 *)hdr + hdr->unk_48, hdr->count);
    }
    texture_data_base_us = (s32)(data + hdr->unk_64);
    fx_textures_init((u8 *)hdr + hdr->unk_50, hdr->unk_4C);
    addr = (D_001A1ED0.unk_34 + hdr->unk_54 * 4) >> 8;
    tex0lo = (long)addr | 0x1DB08000;
    tex0hi = ((long)(s32)((D_001A1ED0.unk_20 + hdr->unk_58) >> 8) << 37) | ((long)0xB800 << 19);
    special_texture_registers_us[0] = (tex0lo | tex0hi) | ((long)-1 << 63);
    special_texture_registers_us[1] = 0xFFA0000000E0;
    special_texture_registers_us[2] = 0x0040000400004000;
    zero_qwords(point_light_spheres_us, 0x100);
    zero_qwords(point_light_caches_us, 0x180);
    zero_qwords(scene_light_table_us, 0x400);
    copy_qwords(scene_light_table_us, scene_light_table_defaults_us, 0x40);
    if (transition_scene_flags_us & 0xC) {
        s32 count = 0x41;
        struct Moby *o;
        ScreenChunkLoadSceneMobySpawn *mp;
        s32 sz;
        n = hdr->moby_count;
        D_U_001DA51C = (struct Moby *)end;
        sz = (n + 0x41) << 8;
        fill_words(end, 0, sz);
        end += sz;
        mp = (ScreenChunkLoadSceneMobySpawn *)((u8 *)hdr + hdr->unk_34);
        o = D_U_001DA51C;
        for (i = 0; i < n; i++) {
            moby_init(o, mp->oclass);
            *(u16 *)&o->draw_dist = 0xFF;
            o->update_dist = 0xFF;
            o->position.x = mp->position_x;
            o->position.y = mp->position_y;
            o->position.z = mp->position_z;
            o->rotation.x = mp->rotation_x;
            o->rotation.y = mp->rotation_y;
            o->rotation.z = mp->rotation_z;
            if (o->pclass != 0) {
                o->scale = mp->scale * ((SceneMobyUnk24 *)o->pclass)->unk_24;
            } else {
                o->scale = mp->scale;
            }
            matrix_from_angles(sp, &o->rotation.x);
            mp++;
            copy_matrix_rows3(o->matrix, sp);
            moby_pack_render_fields(o, 0x303030, 0, 0, 0);
            *(s32 *)&o->light = 0;
            o->armor_tint &= ~1;
            o++;
        }
        moby_dynamic_start_us = D_U_001DA51C + n;
        if (transition_scene_flags_us & 8) {
            moby_dynamic_start_us = moby_dynamic_start_us + 1;
        }
        D_U_001DA524 = moby_dynamic_start_us + count;
        ((struct Hero *)moby_dynamic_start_us)->unk_10[16] = 0xFF;
        moby_pvar_block_count_us = count * 2;
        moby_pvar_blocks_us = end;
        end = (u8 *)moby_pvar_table_init(0x41, (s32)(end + count * 128));
        {
            struct Hero *q = (struct Hero *)(moby_dynamic_start_us + 1);
            for (i = 0; i < count; i++) {
                q->unk_10[16] = 0xFE;
                q = (struct Hero *)&q->carry_accum;
            }
        }
        {
            s32 k;
            X_003B6528 *x;
            D_0016C580.unk_1C = moby_class_count_us++;
            k = D_0016C580.unk_1C;
            D_U_002D9CB0[k] = 0xFFFC0000;
            moby_class_ids_us[k] = 0xD54;
            x = (X_003B6528 *)D_U_00227600.unk_70;
            D_U_002D67C0[k] = x;
            moby_class_slots_us[0xD54] = D_0016C580.unk_1C;
            if (x->metal_count != 0) {
                ScreenChunkLoadData *r = x->packets + x->metal_start * 16;
                u8 *w = *(u8 **)r + r->unk_04 * 16;
                ((unsigned long *)w)[-4] = special_texture_registers_us[0];
                *(unsigned long *)(w - 0x10) = special_texture_registers_us[2];
            }
        }
        if (moby_class_slots_us[0] != 0xFF) {
            s32 d = player_bolts_us.worn_armor;
            if (D_001D4B60 != d) {
                armor_install(d);
                D_001D4B60 = player_bolts_us.worn_armor;
            }
            armor_attach(D_U_002D67C0[0], D_U_00227600.model);
            D_U_002D9CB0[0] = 0xFFFC0000;
        }
        if (transition_scene_flags_us & 8) {
            cutscene_class0_moby_us = (struct Moby *)(moby_dynamic_start_us - 1);
            cutscene_class0_moby_us->state = 0xFD;
        }
    }
    if (transition_scene_flags_us & 8) {
        packet_buffer_size_us = packet_buffer_size_us - 0x60000;
        transition_scene_extra_bytes_us = hdr->unk_68;
    }
    end += 0x400;
    D_U_00227600.heap_end2 = end;
    D_U_001DA640 = end;
    end += 0x20000;
    D_U_001DA648 = -1;
    D_U_001DA644 = 0;
    D_U_001DA64C = 0;
    zero_qwords(D_U_002F86C0, 0x200);
    transition_sound_bank_count_us = hdr->unk_98;
    if (hdr->unk_94 != 0) {
        SceneFogSettings *f = (SceneFogSettings *)((u8 *)hdr + hdr->unk_94);
        render_view_state_us.red = f->red;
        render_view_state_us.green = f->green;
        render_view_state_us.blue = f->blue;
        render_view_state_us.unk_250 = f->unk_0C;
        render_view_state_us.unk_254 = f->unk_10;
        render_view_state_us.unk_258 = f->unk_14;
        render_view_state_us.unk_228 = f->unk_18;
        render_view_state_us.unk_22C = f->unk_1C;
        render_view_state_us.unk_238 = f->unk_20;
        render_view_state_us.unk_23C = f->fog_far_int;
        fog_color_b_us = render_view_state_us.unk_258.r;
        fog_color_r_us = render_view_state_us.unk_250.r;
        fog_color_g_us = render_view_state_us.unk_254.r;
        fog_near_distance_us = render_view_state_us.unk_228;
        fog_far_distance_us = render_view_state_us.unk_22C;
        fog_near_intensity_us = render_view_state_us.unk_238;
        fog_far_intensity_us = render_view_state_us.unk_23C;
        gfx_set_fill_color(render_view_state_us.red, render_view_state_us.green, render_view_state_us.blue);
        camera_underwater_flag_us[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    D_U_00227600.heap_end3 = end;
    D_U_001DA710 = 983040.0f;
    D_U_001DA550 = 0x3C0;
    D_U_001DA650 = 0x7D0000;
}
/* localdecomp:end func_U_003B6528 */
/* localdecomp:end func_U_003B6528 */
