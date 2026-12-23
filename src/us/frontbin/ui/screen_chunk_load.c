#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003BBA08 (src/frontbin/3BBA08.c): `fade_to_black`(5) -> (6) */
/* localdecomp:start func_U_003B6528 */
/* localdecomp:start func_U_003B6528 */
#include "vu0.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C;
    s32 f40, f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C;
    s32 f80, f84, f88, f8C, f90, f94, f98;
} SceneChunkHeader;
typedef struct { s32 off; u16 h4; u16 h6; s32 f8; s32 fC; } SceneTextureEntry;
typedef struct { s32 off; s32 oclass; s32 f8; s32 fC; u8 f10[0x10]; } SceneMobyClassEntry;
typedef struct { s32 f0; f32 f4, f8, fC, f10, f14, f18, f1C; s32 f20, f24; } SceneMobySpawn;
typedef struct { u8 r, g, b, a; } __attribute__((aligned(4))) RGBA_003B6528;
typedef struct { s32 f0, f4, f8; RGBA_003B6528 cC, c10, c14; f32 f18, f1C, f20, f24; } SceneFogSettings;
typedef struct {
    u8 pad0[0x10]; f32 f10, f14, f18; u8 pad1C[0x24 - 0x1C]; u8 *f24; u8 pad28[4]; f32 f2C;
    u8 b30; u8 pad31; u16 h32; u8 pad34[4]; s32 f38; u8 pad3C[0x7E - 0x3C]; u8 b7E;
    u8 pad7F[0xC0 - 0x7F]; u8 fC0[0x30]; f32 fF0, fF4, fF8; u8 padFC[4];
} SceneMoby;
typedef struct {
    u8 pad0[0x18]; SceneChunkHeader *f18; u8 *f1C; u8 pad20[0x48 - 0x20]; u8 *f48;
    u8 pad4C[0x64 - 0x4C]; u8 *f64; u8 *f68; u8 pad6C[4]; u8 *f70; u8 pad74[4]; s32 f78;
} SceneMemoryRegions;
typedef struct { u8 pad[0x2E0]; s32 f2E0, f2E4; f32 f2E8; u8 pad2EC[0x25C0 - 0x2EC]; s32 f25C0; } G_003B6528;
typedef struct { u8 pad[0x18]; s32 f18; s32 f1C; u8 pad20[0x2E - 0x20]; s16 h2E; s32 f30; u8 pad34[4]; unsigned long f38; } P_003B6528;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x12B8 - 0x1288]; struct { s32 a, b; } t[1]; } L_003B6528;
typedef struct { u8 pad[0x40]; s16 h40; } K_003B6528;
typedef struct { u8 pad[0x20]; u32 f20; u8 pad24[0x34 - 0x24]; u32 f34; } V_003B6528;
typedef struct { u8 pad[0x228]; f32 f228, f22C; u8 pad230[8]; f32 f238, f23C; u8 pad240[0x10];
    RGBA_003B6528 c250, c254, c258; s32 f25C, f260, f264; } SceneViewFog;
typedef struct { u8 *f0; u8 pad4[2]; u8 b6; u8 b7; } X_003B6528;
typedef struct { u8 pad[0x20]; u8 b20; } Q_003B6528;

extern G_003B6528 hero_us;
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
extern K_003B6528 player_bolts_us;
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
extern u8 mp_staging_match_roster_us[];
extern s32 texture_data_base_us;
extern u8 scene_light_table_us[];
extern u8 point_light_spheres_us[];
extern u8 point_light_caches_us[];
extern u8 scene_light_table_defaults_us[] __attribute__((section(".sdata")));
extern unsigned long special_texture_registers_us[];
extern SceneMoby *D_U_001DA51C;
extern SceneMoby *moby_dynamic_start_us;
extern SceneMoby *D_U_001DA524;
extern s32 moby_pvar_block_count_us;
extern u8 *moby_pvar_blocks_us;
extern s16 moby_class_ids_us[];
extern X_003B6528 *D_U_002D67C0[];
extern Q_003B6528 *cutscene_class0_moby_us;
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

void screen_chunk_load(s32 reload, s32 unused) {
    G_003B6528 *g;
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
    g->f2E8 = -1.0f;
    g->f2E0 = 0;
    g->f2E4 = 0;
    g->f25C0 = 0;
    {
        s32 j;
        for (j = 0; j < 1; j++) {
            D_U_001D9C50[j] = 1.0f;
            screen_fade_white_us[j] = 0;
        }
    }
    packet_buffer_size_us = 0x100000;
    init_memory_slots();
    vram_alloc_base_us = vram_alloc_ptr_us = D_001A1ED0.f20;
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
        if (D_0016C580.f30 != a) {
            texture_slot_load(a);
        }
        b = ship_config_us & 3;
        if (D_0016C580.f18 != b) {
            ship_load(b);
        }
    }
    {
        s32 c = player_bolts_us.h40;
        if (D_001D4B60 != c) {
            armor_load(c);
        }
    }
    D_001CCFD0[7] = saved;
    disc_read_blocking((u8 *)D_U_00227600.f18 + 0x400000,
                  disc_toc_us.t[D_0016C580.h2E].a + disc_toc_us.f1284,
                  disc_toc_us.t[D_0016C580.h2E].b);
    fade_to_black(6);
    func_13CDF0(0);
    func_11F0A0(0);
    size = ((s32 (*)(u8 *, u32))wad_decompress)((u8 *)D_U_00227600.f18 + 0x400000,
                                                (u32)D_U_00227600.f18);
    func_11F0A0(0);
    hdr = D_U_00227600.f18;
    end = (u8 *)hdr + size;
    data = (u8 *)hdr + hdr->f8;
    tex = (u8 *)hdr + hdr->f4;
    base = data + hdr->f5C;
    D_U_00227600.f48 = end;
    transition_scene_flags_us = hdr->f0;
    textures_upload_to_gs(tex, hdr->f10, 0, (u8 *)hdr + hdr->f14);
    if (transition_scene_flags_us & 2) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)hdr + hdr->f20);
        s32 cnt = hdr->f1C;
        tfrag_texture_count_us = cnt;
        for (i = 0; i < cnt; i++) {
            addr = (s32)base + t[i].off;
            tfrag_texture_addresses_us[i] = addr + ((30 - plzcw_asm(t[i].h4)) << 28);
        }
    }
    if (transition_scene_flags_us & 4) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)hdr + hdr->f3C);
        s32 cnt = hdr->f38;
        moby_texture_count_us = cnt;
        for (i = 0; i < cnt; i++) {
            addr = (s32)base + t[i].off;
            moby_texture_addresses_us[i] = addr + ((30 - plzcw_asm(t[i].h4)) << 28);
        }
    }
    if (transition_scene_flags_us & 1) {
        sky_relocate(data + hdr->f24);
    }
    if (transition_scene_flags_us & 4) {
        SceneMobyClassEntry *c = (SceneMobyClassEntry *)((u8 *)hdr + hdr->f30);
        moby_class_count_us = 0;
        for (i = 0; i < hdr->f28; i++, c++) {
            u8 *m = c->off ? data + c->off : 0;
            if (c->oclass != 0xD54) {
                if (c->f8 != 0) {
                    texture_preset_registers_us[1] = 0xFFA0000000E0;
                    texture_preset_registers_us[0] = D_0016C580.f38;
                    texture_preset_registers_us[2] = 0x0040000400004000;
                    moby_class_register(m, 0, mp_staging_match_roster_us, c->oclass);
                    D_U_002D9CB0[moby_class_count_us - 1] = 0xFFFC0000;
                } else {
                    moby_class_register(m, (u8 *)hdr + hdr->f3C, c->f10, c->oclass);
                }
            }
        }
    }
    if (transition_scene_flags_us & 2) {
        screen_tex_table_load(D_U_00227600.f1C = data + hdr->f18, (u8 *)hdr + hdr->f20);
    }
    if (transition_scene_flags_us & 0x10) {
        particle_textures_init((u8 *)hdr + hdr->f40, data + hdr->f60, (u8 *)hdr + hdr->f48, hdr->f44);
    }
    texture_data_base_us = (s32)(data + hdr->f64);
    fx_textures_init((u8 *)hdr + hdr->f50, hdr->f4C);
    addr = (D_001A1ED0.f34 + hdr->f54 * 4) >> 8;
    tex0lo = (long)addr | 0x1DB08000;
    tex0hi = ((long)(s32)((D_001A1ED0.f20 + hdr->f58) >> 8) << 37) | ((long)0xB800 << 19);
    special_texture_registers_us[0] = (tex0lo | tex0hi) | ((long)-1 << 63);
    special_texture_registers_us[1] = 0xFFA0000000E0;
    special_texture_registers_us[2] = 0x0040000400004000;
    zero_qwords(point_light_spheres_us, 0x100);
    zero_qwords(point_light_caches_us, 0x180);
    zero_qwords(scene_light_table_us, 0x400);
    copy_qwords(scene_light_table_us, scene_light_table_defaults_us, 0x40);
    if (transition_scene_flags_us & 0xC) {
        s32 count = 0x41;
        SceneMoby *o;
        SceneMobySpawn *mp;
        s32 sz;
        n = hdr->f2C;
        D_U_001DA51C = (SceneMoby *)end;
        sz = (n + 0x41) << 8;
        fill_words(end, 0, sz);
        end += sz;
        mp = (SceneMobySpawn *)((u8 *)hdr + hdr->f34);
        o = D_U_001DA51C;
        for (i = 0; i < n; i++) {
            moby_init(o, mp->f0);
            o->h32 = 0xFF;
            o->b30 = 0xFF;
            o->f10 = mp->f4;
            o->f14 = mp->f8;
            o->f18 = mp->fC;
            o->fF0 = mp->f10;
            o->fF4 = mp->f14;
            o->fF8 = mp->f18;
            if (o->f24 != 0) {
                o->f2C = mp->f1C * *(f32 *)(o->f24 + 0x24);
            } else {
                o->f2C = mp->f1C;
            }
            matrix_from_angles(sp, &o->fF0);
            mp++;
            copy_matrix_rows3(o->fC0, sp);
            moby_pack_render_fields(o, 0x303030, 0, 0, 0);
            o->f38 = 0;
            o->b7E &= ~1;
            o++;
        }
        moby_dynamic_start_us = D_U_001DA51C + n;
        if (transition_scene_flags_us & 8) {
            moby_dynamic_start_us = moby_dynamic_start_us + 1;
        }
        D_U_001DA524 = moby_dynamic_start_us + count;
        ((Q_003B6528 *)moby_dynamic_start_us)->b20 = 0xFF;
        moby_pvar_block_count_us = count * 2;
        moby_pvar_blocks_us = end;
        end = (u8 *)moby_pvar_table_init(0x41, (s32)(end + count * 128));
        {
            Q_003B6528 *q = (Q_003B6528 *)(moby_dynamic_start_us + 1);
            for (i = 0; i < count; i++) {
                q->b20 = 0xFE;
                q = (Q_003B6528 *)((u8 *)q + 0x100);
            }
        }
        {
            s32 k;
            X_003B6528 *x;
            D_0016C580.f1C = moby_class_count_us++;
            k = D_0016C580.f1C;
            D_U_002D9CB0[k] = 0xFFFC0000;
            moby_class_ids_us[k] = 0xD54;
            x = (X_003B6528 *)D_U_00227600.f70;
            D_U_002D67C0[k] = x;
            moby_class_slots_us[0xD54] = D_0016C580.f1C;
            if (x->b6 != 0) {
                u8 *r = x->f0 + x->b7 * 16;
                u8 *w = *(u8 **)r + *(s32 *)(r + 4) * 16;
                *(unsigned long *)(w - 0x20) = special_texture_registers_us[0];
                *(unsigned long *)(w - 0x10) = special_texture_registers_us[2];
            }
        }
        if (moby_class_slots_us[0] != 0xFF) {
            s32 d = player_bolts_us.h40;
            if (D_001D4B60 != d) {
                armor_install(d);
                D_001D4B60 = player_bolts_us.h40;
            }
            armor_attach(D_U_002D67C0[0], D_U_00227600.f78);
            D_U_002D9CB0[0] = 0xFFFC0000;
        }
        if (transition_scene_flags_us & 8) {
            cutscene_class0_moby_us = (Q_003B6528 *)(moby_dynamic_start_us - 1);
            cutscene_class0_moby_us->b20 = 0xFD;
        }
    }
    if (transition_scene_flags_us & 8) {
        packet_buffer_size_us = packet_buffer_size_us - 0x60000;
        transition_scene_extra_bytes_us = hdr->f68;
    }
    end += 0x400;
    D_U_00227600.f64 = end;
    D_U_001DA640 = end;
    end += 0x20000;
    D_U_001DA648 = -1;
    D_U_001DA644 = 0;
    D_U_001DA64C = 0;
    zero_qwords(D_U_002F86C0, 0x200);
    transition_sound_bank_count_us = hdr->f98;
    if (hdr->f94 != 0) {
        SceneFogSettings *f = (SceneFogSettings *)((u8 *)hdr + hdr->f94);
        render_view_state_us.f25C = f->f0;
        render_view_state_us.f260 = f->f4;
        render_view_state_us.f264 = f->f8;
        render_view_state_us.c250 = f->cC;
        render_view_state_us.c254 = f->c10;
        render_view_state_us.c258 = f->c14;
        render_view_state_us.f228 = f->f18;
        render_view_state_us.f22C = f->f1C;
        render_view_state_us.f238 = f->f20;
        render_view_state_us.f23C = f->f24;
        fog_color_b_us = render_view_state_us.c258.r;
        fog_color_r_us = render_view_state_us.c250.r;
        fog_color_g_us = render_view_state_us.c254.r;
        fog_near_distance_us = render_view_state_us.f228;
        fog_far_distance_us = render_view_state_us.f22C;
        fog_near_intensity_us = render_view_state_us.f238;
        fog_far_intensity_us = render_view_state_us.f23C;
        gfx_set_fill_color(render_view_state_us.f25C, render_view_state_us.f260, render_view_state_us.f264);
        camera_underwater_flag_us[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    D_U_00227600.f68 = end;
    D_U_001DA710 = 983040.0f;
    D_U_001DA550 = 0x3C0;
    D_U_001DA650 = 0x7D0000;
}
/* localdecomp:end func_U_003B6528 */
/* localdecomp:end func_U_003B6528 */
