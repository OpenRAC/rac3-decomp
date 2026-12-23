#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_003BBDC0 (src/boot_elf/text/3BBDC0.c): `fade_to_black` gets 6, not 5 */
/* localdecomp:start func_U_003BBCE8 */
#include "vu0.h"
extern void wad_decompress(u8 *, u32);

typedef struct { u8 p0[0x2E0]; s32 f2E0; s32 f2E4; f32 f2E8; u8 p2EC[0x25C0 - 0x2EC]; s32 f25C0; } S_1A4BE0_003BBDC0;
typedef struct { u8 p0[7]; u8 f7; u8 p8[8]; } MusicStreamState;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; u8 p20[0xE]; s16 f2E; s32 f30; u8 p34[4]; unsigned long f38; } SceneLoadState;
typedef struct { u8 p0[0x40]; s16 f40; } HeroArmorChoice;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1288[0x30]; struct { s32 a; s32 b; } e[1]; } S_160C40_003BBDC0;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C;
    s32 f40, f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C;
    s32 f80, f84, f88, f8C, f90, f94, f98;
} TransitionSceneHeader;
typedef struct { u8 p0[0x18]; TransitionSceneHeader *f18; u8 *f1C; u8 p20[0x28]; u8 *f48; u8 p4C[0x18]; s32 f64; s32 f68; u8 p6C[4]; struct SceneClassData *f70; u8 p74[4]; s32 f78; } PacketBufferInfo;
typedef struct { u8 *p; s32 n; u8 p8[8]; } SceneClassPacket;
typedef struct SceneClassData { SceneClassPacket *f0; u8 p4[2]; u8 f6; u8 f7; } SceneClassData;
typedef struct { s32 off; u16 w; u8 p6[0xA]; } SceneTextureEntry;
typedef struct { s32 off; s32 cls; s32 f8; s32 fC; u8 f10[0x10]; } SceneClassEntry;
typedef struct { s32 f0; f32 f4, f8, fC, f10, f14, f18, f1C; u8 p20[8]; } SceneMobySpawn;
typedef struct { u8 p0[0x24]; f32 f24; } SceneMobyClassScale;
typedef struct {
    u8 p0[0x10]; f32 f10, f14, f18; u8 p1C[8]; SceneMobyClassScale *f24; u8 p28[4]; f32 f2C; u8 f30; u8 p31; s16 f32; u8 p34[4]; s32 f38;
    u8 p3C[0x42]; u8 f7E; u8 p7F[0x41]; u8 fC0[0x30]; f32 fF0, fF4, fF8; u8 pFC[4];
} SceneSpawnedMoby;
typedef struct { u8 p0[0x20]; u8 f20; u8 p21[0xDF]; } SceneSpareMoby;
typedef struct {
    u8 p0[0x228]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C; u8 p240[0x10];
    s32 f250, f254, f258, f25C, f260, f264;
} SceneFogState;
typedef struct { s32 f0, f4, f8, fC, f10, f14; f32 f18, f1C, f20, f24; } SceneFogSettings;

extern S_1A4BE0_003BBDC0 hero_us;
extern f32 screen_fade_black_us[2];
extern s32 screen_fade_white_us[2];
extern s32 packet_buffer_size_us;
extern s32 gs_buffer_addresses_us[];
extern s32 vram_alloc_base_us;
extern s32 vram_alloc_ptr_us;
extern u8 D_U_001D9E00[];
extern u8 moby_class_slots_us[];
extern s32 moby_class_texture_remaps_us[];
extern s32 D_U_002DDCB0[];
extern MusicStreamState D_001CCFD0;
extern SceneLoadState D_0016C580;
extern u16 ship_paint_config_us;
extern u32 ship_config_us;
extern HeroArmorChoice player_bolts;
extern s32 D_001D4B60;
extern S_160C40_003BBDC0 D_00160C40;
extern PacketBufferInfo D_U_00227600;
__asm__(".extern D_U_001D8D04, 4");
extern s32 transition_scene_flags_us;
extern s32 tfrag_texture_count_us;
extern s32 tfrag_texture_addresses_us[];
extern s32 moby_texture_count_us;
extern s32 moby_texture_addresses_us[];
extern s32 moby_class_count_us;
extern unsigned long texture_preset_registers_us[3];
extern s32 D_U_001D5F30[];
extern s32 texture_data_base_us;
extern u8 scene_light_table_us[];
extern unsigned long special_texture_registers_us[];
extern u8 D_U_002FF680[];
extern u8 point_light_caches_us[];
extern u8 scene_light_table_defaults_us[8];
extern SceneSpawnedMoby *D_U_001DA51C;
extern SceneClassData *D_U_002DA7C0[];
extern SceneSpareMoby *D_U_001DA520;
extern SceneSpareMoby *D_U_001DA524;
extern s32 moby_pvar_block_count_us;
extern u8 *D_U_001DA530;
extern s16 moby_class_ids_us[];
extern SceneSpareMoby *D_U_001D9C4C;
__asm__(".extern D_U_001D8D08, 4");
extern s32 transition_scene_extra_bytes_us;
extern u8 *D_U_001DA640;
extern s32 D_U_001DA648;
extern s32 D_U_001DA644;
extern s32 D_U_001DA64C;
extern u8 D_U_002FC6C0[];
extern u32 transition_sound_bank_count_us;
extern SceneFogState render_view_state_us;
extern u8 fog_color_r_us, fog_color_g_us, fog_color_b_us;
extern f32 fog_near_distance_us, fog_far_distance_us, fog_near_intensity_us, fog_far_intensity_us;
extern s32 D_U_00222950[];
extern f32 D_U_001DA710;
extern s32 D_U_001DA550;
extern s32 D_U_001DA650;

extern void init_memory_slots(void);
extern void fill_words(void *, s32, s32);
extern void screen_params_init(void);
extern void view_projection_setup(void);
extern void packet_buffers_reset(void);
extern void texture_slot_load(s32);
extern void ship_load(s32);
extern void armor_load(s32);
extern s32 disc_read_blocking(u8 *, s32, s32);
extern void fade_to_black(s32);
extern s32 snd_CheckLoadInProgress(s32);
extern void flush_cache_syscall(s32);
extern void textures_upload_to_gs(u8 *, s32, s32, s32 *);
extern void sky_relocate(u8 *);
extern void moby_class_register(char *, s32, void *, s32);
extern void screen_tex_table_load(u8 *, u8 *);
extern void particle_textures_init(s32 *, s32, s32 *, s32);
extern void fx_textures_init(u8 *, s32);
extern void zero_qwords(void *, s32);
extern void copy_qwords(void *, void *, s32);
extern void moby_init_boot_us();
extern void matrix_from_angles(void *, f32 *);
extern void copy_matrix_rows3(void *, void *);
extern unsigned long moby_pack_render_fields(u8 *, unsigned long, unsigned long, unsigned long, unsigned long);
extern u32 moby_pvar_table_init(s32, s32);
extern void armor_install(s32);
extern void armor_attach(u8 *, u8 *);
extern void gfx_set_fill_color(s32, long, long);
extern void fog_apply(s32);
extern void reset_draw_queues(void);

void screen_chunk_load(s32 a0) {
    f32 mtx[16];
    TransitionSceneHeader *h;
    u8 *base;
    u8 *buf;
    u8 *mem;
    s32 i;
    s32 n;
    s32 r;
    u8 saved;
    s32 extra;
    s32 p;

    hero_us.f2E8 = -1.0f;
    hero_us.f2E0 = 0;
    hero_us.f2E4 = 0;
    hero_us.f25C0 = 0;
    {
        s32 j;
        for (j = 0; j < 1; j++) {
            screen_fade_black_us[j] = 1.0f;
            screen_fade_white_us[j] = 0;
        }
    }
    packet_buffer_size_us = 0x100000;
    init_memory_slots();
    {
        s32 v = gs_buffer_addresses_us[8];
        vram_alloc_ptr_us = v;
        vram_alloc_base_us = v;
    }
    fill_words(D_U_001D9E00, 0x87654321, 0x10);
    fill_words(moby_class_slots_us, -1, 0x2000);
    fill_words(moby_class_texture_remaps_us, -1, 0xF00);
    fill_words(D_U_002DDCB0, 0, 0xF0);
    screen_params_init();
    view_projection_setup();
    packet_buffers_reset();
    saved = D_001CCFD0.f7;
    D_001CCFD0.f7 = 0;
    if (a0 != 0) {
        s32 t;
        SceneLoadState *g;
        t = ship_paint_config_us & 0x1F;
        g = &D_0016C580;
        if (g->f30 != t) {
            texture_slot_load(t);
        }
        if (g->f18 != (ship_config_us & 3)) {
            ship_load(ship_config_us & 3);
        }
    }
    if (D_001D4B60 != player_bolts.f40) {
        armor_load(player_bolts.f40);
    }
    D_001CCFD0.f7 = saved;
    {
        S_160C40_003BBDC0 *b = &D_00160C40;
        s32 k = D_0016C580.f2E;
        disc_read_blocking((u8 *)D_U_00227600.f18 + 0x400000, b->e[k].a + b->f1284, b->e[k].b);
    }
    fade_to_black(6);
    snd_CheckLoadInProgress(0);
    flush_cache_syscall(0);
    r = ((s32 (*)(u8 *, u32))wad_decompress)((u8 *)D_U_00227600.f18 + 0x400000, (u32)D_U_00227600.f18);
    flush_cache_syscall(0);
    h = D_U_00227600.f18;
    mem = (u8 *)h + r;
    base = (u8 *)h + h->f8;
    {
        u8 *p4 = (u8 *)h + h->f4;
        buf = base + h->f5C;
        D_U_00227600.f48 = mem;
        transition_scene_flags_us = h->f0;
        textures_upload_to_gs(p4, h->f10, 0, (s32 *)((u8 *)h + h->f14));
    }
    if (transition_scene_flags_us & 2) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)h + h->f20);
        s32 c = h->f1C;
        tfrag_texture_count_us = c;
        for (i = 0; i < c; i++) {
            p = (s32)(buf + t[i].off);
            tfrag_texture_addresses_us[i] = p + ((30 - plzcw_asm(t[i].w)) << 28);
        }
    }
    if (transition_scene_flags_us & 4) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)h + h->f3C);
        s32 c = h->f38;
        moby_texture_count_us = c;
        for (i = 0; i < c; i++) {
            p = (s32)(buf + t[i].off);
            moby_texture_addresses_us[i] = p + ((30 - plzcw_asm(t[i].w)) << 28);
        }
    }
    if (transition_scene_flags_us & 1) {
        sky_relocate(base + h->f24);
    }
    if (transition_scene_flags_us & 4) {
        SceneClassEntry *e = (SceneClassEntry *)((u8 *)h + h->f30);
        moby_class_count_us = 0;
        for (i = 0; i < h->f28; i++, e++) {
            p = 0;
            if (e->off != 0) p = (s32)(base + e->off);
            if (e->cls != 0xD54) {
                if (e->f8 != 0) {
                    texture_preset_registers_us[0] = D_0016C580.f38;
                    texture_preset_registers_us[1] = 0xFFA0000000E0;
                    texture_preset_registers_us[2] = 0x40000400004000;
                    moby_class_register((char *)p, 0, D_U_001D5F30, e->cls);
                    D_U_002DDCB0[moby_class_count_us - 1] = 0xFFFC0000;
                } else {
                    moby_class_register((char *)p, (s32)((u8 *)h + h->f3C), e->f10, e->cls);
                }
            }
        }
    }
    if (transition_scene_flags_us & 2) {
        u8 *tex = base + h->f18;
        D_U_00227600.f1C = tex;
        screen_tex_table_load(tex, (u8 *)h + h->f20);
    }
    if (transition_scene_flags_us & 0x10) {
        particle_textures_init((s32 *)((u8 *)h + h->f40), (s32)(base + h->f60), (s32 *)((u8 *)h + h->f48), h->f44);
    }
    texture_data_base_us = (s32)(base + h->f64);
    fx_textures_init((u8 *)h + h->f50, h->f4C);
    {
        s32 cbp;
        p = (u32)(gs_buffer_addresses_us[13] + (h->f54 << 2)) >> 8;
        cbp = (u32)(gs_buffer_addresses_us[8] + h->f58) >> 8;
        special_texture_registers_us[0] = (unsigned long)p | ((unsigned long)2 << 14) | ((unsigned long)0x1B << 20)
            | ((unsigned long)7 << 26) | ((unsigned long)7 << 30) | ((unsigned long)1 << 34)
            | ((unsigned long)cbp << 37) | ((unsigned long)4 << 61);
        special_texture_registers_us[1] = 0xFFA0000000E0;
        special_texture_registers_us[2] = 0x40000400004000;
    }
    zero_qwords(D_U_002FF680, 0x100);
    zero_qwords(point_light_caches_us, 0x180);
    zero_qwords(scene_light_table_us, 0x400);
    copy_qwords(scene_light_table_us, scene_light_table_defaults_us, 0x40);
    if (transition_scene_flags_us & 0xC) {
        SceneMobySpawn *r;
        SceneSpawnedMoby *m;
        SceneSpareMoby *q;
        n = h->f2C;
        D_U_001DA51C = (SceneSpawnedMoby *)mem;
        extra = 0x41;
        fill_words(mem, 0, (n + extra) << 8);
        mem += (n + extra) << 8;
        r = (SceneMobySpawn *)((u8 *)h + h->f34);
        m = D_U_001DA51C;
        for (i = 0; i < n; i++) {
            moby_init_boot_us(m, r->f0);
            m->f32 = 0xFF;
            m->f30 = 0xFF;
            m->f10 = r->f4;
            m->f14 = r->f8;
            m->f18 = r->fC;
            m->fF0 = r->f10;
            m->fF4 = r->f14;
            m->fF8 = r->f18;
            if (m->f24 != 0) {
                m->f2C = r->f1C * m->f24->f24;
            } else {
                m->f2C = r->f1C;
            }
            matrix_from_angles(mtx, &m->fF0);
            r++;
            copy_matrix_rows3(m->fC0, mtx);
            ((void (*)(u8 *, s32, s32, s32, s32))moby_pack_render_fields)((u8 *)m, 0x303030, 0, 0, 0);
            m->f7E &= 0xFE;
            m->f38 = 0;
            m++;
        }
        D_U_001DA520 = (SceneSpareMoby *)((u8 *)D_U_001DA51C + (n << 8));
        if (transition_scene_flags_us & 8) {
            D_U_001DA520 = D_U_001DA520 + 1;
        }
        q = D_U_001DA520;
        D_U_001DA524 = q + extra;
        q->f20 = 0xFF;
        moby_pvar_block_count_us = extra * 2;
        D_U_001DA530 = mem;
        mem = (u8 *)moby_pvar_table_init(extra, (s32)(mem + extra * 0x80));
        {
            SceneSpareMoby *o = D_U_001DA520 + 1;
            for (i = 0; i < extra; i++) {
                o->f20 = 0xFE;
                o++;
            }
        }
        {
            SceneLoadState *g = &D_0016C580;
            SceneClassData *v;
            s32 k = moby_class_count_us;
            g->f1C = k;
            k++;
            moby_class_count_us = k;
            D_U_002DDCB0[g->f1C] = 0xFFFC0000;
            moby_class_ids_us[g->f1C] = 0xD54;
            D_U_002DA7C0[g->f1C] = v = D_U_00227600.f70;
            moby_class_slots_us[0xD54] = *(u8 *)&g->f1C;
            if (v->f6 != 0) {
                SceneClassPacket *pe = &v->f0[v->f7];
                u8 *d = pe->p + (pe->n << 4);
                *(unsigned long *)(d - 0x20) = special_texture_registers_us[0];
                *(unsigned long *)(d - 0x10) = special_texture_registers_us[2];
            }
        }
        if (moby_class_slots_us[0] != 0xFF) {
            if (D_001D4B60 != player_bolts.f40) {
                armor_install(player_bolts.f40);
                D_001D4B60 = player_bolts.f40;
            }
            armor_attach((u8 *)D_U_002DA7C0[0], (u8 *)D_U_00227600.f78);
            D_U_002DDCB0[0] = 0xFFFC0000;
        }
        if (transition_scene_flags_us & 8) {
            D_U_001D9C4C = D_U_001DA520 - 1;
            D_U_001D9C4C->f20 = 0xFD;
        }
    }
    if (transition_scene_flags_us & 8) {
        packet_buffer_size_us = packet_buffer_size_us - 0x60000;
        transition_scene_extra_bytes_us = h->f68;
    }
    mem += 0x400;
    D_U_00227600.f64 = (s32)mem;
    D_U_001DA640 = mem;
    mem += 0x20000;
    D_U_001DA648 = -1;
    D_U_001DA644 = 0;
    D_U_001DA64C = 0;
    zero_qwords(D_U_002FC6C0, 0x200);
    transition_sound_bank_count_us = h->f98;
    if (h->f94 != 0) {
        SceneFogSettings *f = (SceneFogSettings *)((u8 *)h + h->f94);
        SceneFogState *g = &render_view_state_us;
        s32 a, b, c;
        a = f->f0;
        g->f25C = a;
        b = f->f4;
        g->f260 = b;
        c = f->f8;
        g->f264 = c;
        g->f250 = f->fC;
        g->f254 = f->f10;
        g->f258 = f->f14;
        g->f228 = f->f18;
        g->f22C = f->f1C;
        g->f238 = f->f20;
        g->f23C = f->f24;
        fog_color_r_us = *(u8 *)&g->f250;
        fog_color_g_us = *(u8 *)&g->f254;
        fog_color_b_us = *(u8 *)&g->f258;
        fog_near_distance_us = g->f228;
        fog_far_distance_us = g->f22C;
        fog_near_intensity_us = g->f238;
        fog_far_intensity_us = g->f23C;
        gfx_set_fill_color(a, b, c);
        D_U_00222950[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    D_U_00227600.f68 = (s32)mem;
    D_U_001DA710 = 983040.0f;
    D_U_001DA550 = 0x3C0;
    D_U_001DA650 = 0x7D0000;
}
/* localdecomp:end func_U_003BBCE8 */
