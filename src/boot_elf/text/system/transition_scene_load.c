#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/transition_scene_load.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void wad_decompress(u8 *, u32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
void wad_decompress(u8 *, u32);
extern void wad_decompress();
/* --- end of declarations from other files --- */

/* declarations of 3BB948.c's earlier functions */
extern void fill_words();
extern void flush_cache_syscall_short();
extern void sound_bank_load_blocking(s32 a, s32 *p);

/* localdecomp:start func_003BBDC0 */
#include "vu0.h"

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

extern S_1A4BE0_003BBDC0 hero;
extern f32 screen_fade_black[2];
extern s32 screen_fade_white[2];
extern s32 packet_buffer_size;
extern s32 gs_buffer_addresses[];
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern u8 D_001D9D80[];
extern u8 moby_class_slots[];
extern s32 moby_class_texture_remaps[];
extern s32 D_002DDC30[];
extern MusicStreamState sound_stream_state;
extern SceneLoadState D_0016C580_003BBDC0;
extern u16 ship_paint_config;
extern u32 ship_config;
extern HeroArmorChoice player_bolts;
extern s32 D_001D4B60_003BBDC0;
extern S_160C40_003BBDC0 disc_toc;
extern PacketBufferInfo packet_buffer_info;
__asm__(".extern D_001D8CD4, 4");
extern s32 transition_scene_flags;
extern s32 tfrag_texture_count;
extern s32 tfrag_texture_addresses[];
extern s32 moby_texture_count;
extern s32 moby_texture_addresses[];
extern s32 moby_class_count;
extern unsigned long texture_preset_registers[3];
extern s32 D_001D5F30_003BBDC0[];
extern s32 texture_data_base;
extern u8 scene_light_table[];
extern unsigned long special_texture_registers[];
extern u8 point_light_spheres[];
extern u8 point_light_caches[];
extern u8 scene_light_table_defaults[8];
extern SceneSpawnedMoby *moby_table_start;
extern SceneClassData *moby_class_defs[];
extern SceneSpareMoby *moby_dynamic_start;
extern SceneSpareMoby *D_001DA4A4_003BBDC0;
extern s32 moby_pvar_block_count;
extern u8 *moby_pvar_blocks;
extern s16 moby_class_ids[];
extern SceneSpareMoby *cutscene_class0_moby;
__asm__(".extern D_001D8CD8, 4");
extern s32 transition_scene_extra_bytes;
extern u8 *D_001DA5C0_003BBDC0;
extern s32 D_001DA5C8_003BBDC0;
extern s32 D_001DA5C4_003BBDC0;
extern s32 D_001DA5CC;
extern u8 D_002FC640[];
extern u32 transition_sound_bank_count;
extern SceneFogState render_view_state;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 camera_underwater_flag[];
extern f32 D_001DA690;
extern s32 D_001DA4D0;
extern s32 D_001DA5D0;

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
extern void moby_init();
extern void matrix_from_angles(void *, f32 *);
extern void copy_matrix_rows3(void *, void *);
extern unsigned long moby_pack_render_fields(u8 *, unsigned long, unsigned long, unsigned long, unsigned long);
extern u32 moby_pvar_table_init(s32, s32);
extern void armor_install(s32);
extern void armor_attach(u8 *, u8 *);
extern void gfx_set_fill_color(s32, long, long);
extern void fog_apply(s32);
extern void reset_draw_queues(void);

/* Loads and sets up the level transition scene: unpacks its data block, registers textures,
   classes and animations, creates the scene's mobys plus 0x41 spare slots, and applies its fog
   and view settings. reload_ship also reloads the ship paint and hull if the configuration
   changed. */
void screen_chunk_load(s32 reload_ship) {
    f32 matrix[16];
    TransitionSceneHeader *header;
    u8 *data;
    u8 *tex_data;
    u8 *free_mem;
    s32 i;
    s32 moby_count;
    s32 unpacked_size;
    u8 saved_f7;
    s32 spare_count;
    s32 p;

    hero.f2E8 = -1.0f;
    hero.f2E0 = 0;
    hero.f2E4 = 0;
    hero.f25C0 = 0;
    {
        s32 j;
        for (j = 0; j < 1; j++) {
            screen_fade_black[j] = 1.0f;
            screen_fade_white[j] = 0;
        }
    }
    packet_buffer_size = 0x100000;
    init_memory_slots();
    {
        s32 v = gs_buffer_addresses[8];
        vram_alloc_ptr = v;
        vram_alloc_base = v;
    }
    fill_words(D_001D9D80, 0x87654321, 0x10);
    fill_words(moby_class_slots, -1, 0x2000);
    fill_words(moby_class_texture_remaps, -1, 0xF00);
    fill_words(D_002DDC30, 0, 0xF0);
    screen_params_init();
    view_projection_setup();
    packet_buffers_reset();
    saved_f7 = sound_stream_state.f7;
    sound_stream_state.f7 = 0;
    if (reload_ship != 0) {
        s32 t;
        SceneLoadState *g;
        t = ship_paint_config & 0x1F;
        g = &D_0016C580_003BBDC0;
        if (g->f30 != t) {
            texture_slot_load(t);
        }
        if (g->f18 != (ship_config & 3)) {
            ship_load(ship_config & 3);
        }
    }
    if (D_001D4B60_003BBDC0 != player_bolts.f40) {
        armor_load(player_bolts.f40);
    }
    sound_stream_state.f7 = saved_f7;
    {
        S_160C40_003BBDC0 *b = &disc_toc;
        s32 k = D_0016C580_003BBDC0.f2E;
        disc_read_blocking((u8 *)packet_buffer_info.f18 + 0x400000, b->e[k].a + b->f1284, b->e[k].b);
    }
    fade_to_black(5);
    snd_CheckLoadInProgress(0);
    flush_cache_syscall(0);
    unpacked_size = ((s32 (*)(u8 *, u32))wad_decompress)((u8 *)packet_buffer_info.f18 + 0x400000, (u32)packet_buffer_info.f18);
    flush_cache_syscall(0);
    header = packet_buffer_info.f18;
    free_mem = (u8 *)header + unpacked_size;
    data = (u8 *)header + header->f8;
    {
        u8 *p4 = (u8 *)header + header->f4;
        tex_data = data + header->f5C;
        packet_buffer_info.f48 = free_mem;
        transition_scene_flags = header->f0;
        textures_upload_to_gs(p4, header->f10, 0, (s32 *)((u8 *)header + header->f14));
    }
    if (transition_scene_flags & 2) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)header + header->f20);
        s32 c = header->f1C;
        tfrag_texture_count = c;
        for (i = 0; i < c; i++) {
            p = (s32)(tex_data + t[i].off);
            tfrag_texture_addresses[i] = p + ((30 - plzcw_asm(t[i].w)) << 28);
        }
    }
    if (transition_scene_flags & 4) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)header + header->f3C);
        s32 c = header->f38;
        moby_texture_count = c;
        for (i = 0; i < c; i++) {
            p = (s32)(tex_data + t[i].off);
            moby_texture_addresses[i] = p + ((30 - plzcw_asm(t[i].w)) << 28);
        }
    }
    if (transition_scene_flags & 1) {
        sky_relocate(data + header->f24);
    }
    if (transition_scene_flags & 4) {
        SceneClassEntry *e = (SceneClassEntry *)((u8 *)header + header->f30);
        moby_class_count = 0;
        for (i = 0; i < header->f28; i++, e++) {
            p = 0;
            if (e->off != 0) p = (s32)(data + e->off);
            if (e->cls != 0xD54) {
                if (e->f8 != 0) {
                    texture_preset_registers[0] = D_0016C580_003BBDC0.f38;
                    texture_preset_registers[1] = 0xFFA0000000E0;
                    texture_preset_registers[2] = 0x40000400004000;
                    moby_class_register((char *)p, 0, D_001D5F30_003BBDC0, e->cls);
                    D_002DDC30[moby_class_count - 1] = 0xFFFC0000;
                } else {
                    moby_class_register((char *)p, (s32)((u8 *)header + header->f3C), e->f10, e->cls);
                }
            }
        }
    }
    if (transition_scene_flags & 2) {
        u8 *tex = data + header->f18;
        packet_buffer_info.f1C = tex;
        screen_tex_table_load(tex, (u8 *)header + header->f20);
    }
    if (transition_scene_flags & 0x10) {
        particle_textures_init((s32 *)((u8 *)header + header->f40), (s32)(data + header->f60), (s32 *)((u8 *)header + header->f48), header->f44);
    }
    texture_data_base = (s32)(data + header->f64);
    fx_textures_init((u8 *)header + header->f50, header->f4C);
    {
        s32 cbp;
        p = (u32)(gs_buffer_addresses[13] + (header->f54 << 2)) >> 8;
        cbp = (u32)(gs_buffer_addresses[8] + header->f58) >> 8;
        special_texture_registers[0] = (unsigned long)p | ((unsigned long)2 << 14) | ((unsigned long)0x1B << 20)
            | ((unsigned long)7 << 26) | ((unsigned long)7 << 30) | ((unsigned long)1 << 34)
            | ((unsigned long)cbp << 37) | ((unsigned long)4 << 61);
        special_texture_registers[1] = 0xFFA0000000E0;
        special_texture_registers[2] = 0x40000400004000;
    }
    zero_qwords(point_light_spheres, 0x100);
    zero_qwords(point_light_caches, 0x180);
    zero_qwords(scene_light_table, 0x400);
    copy_qwords(scene_light_table, scene_light_table_defaults, 0x40);
    if (transition_scene_flags & 0xC) {
        SceneMobySpawn *unpacked_size;
        SceneSpawnedMoby *m;
        SceneSpareMoby *q;
        moby_count = header->f2C;
        moby_table_start = (SceneSpawnedMoby *)free_mem;
        spare_count = 0x41;
        fill_words(free_mem, 0, (moby_count + spare_count) << 8);
        free_mem += (moby_count + spare_count) << 8;
        unpacked_size = (SceneMobySpawn *)((u8 *)header + header->f34);
        m = moby_table_start;
        for (i = 0; i < moby_count; i++) {
            moby_init(m, unpacked_size->f0);
            m->f32 = 0xFF;
            m->f30 = 0xFF;
            m->f10 = unpacked_size->f4;
            m->f14 = unpacked_size->f8;
            m->f18 = unpacked_size->fC;
            m->fF0 = unpacked_size->f10;
            m->fF4 = unpacked_size->f14;
            m->fF8 = unpacked_size->f18;
            if (m->f24 != 0) {
                m->f2C = unpacked_size->f1C * m->f24->f24;
            } else {
                m->f2C = unpacked_size->f1C;
            }
            matrix_from_angles(matrix, &m->fF0);
            unpacked_size++;
            copy_matrix_rows3(m->fC0, matrix);
            ((void (*)(u8 *, s32, s32, s32, s32))moby_pack_render_fields)((u8 *)m, 0x303030, 0, 0, 0);
            m->f7E &= 0xFE;
            m->f38 = 0;
            m++;
        }
        moby_dynamic_start = (SceneSpareMoby *)((u8 *)moby_table_start + (moby_count << 8));
        if (transition_scene_flags & 8) {
            moby_dynamic_start = moby_dynamic_start + 1;
        }
        q = moby_dynamic_start;
        D_001DA4A4_003BBDC0 = q + spare_count;
        q->f20 = 0xFF;
        moby_pvar_block_count = spare_count * 2;
        moby_pvar_blocks = free_mem;
        free_mem = (u8 *)moby_pvar_table_init(spare_count, (s32)(free_mem + spare_count * 0x80));
        {
            SceneSpareMoby *o = moby_dynamic_start + 1;
            for (i = 0; i < spare_count; i++) {
                o->f20 = 0xFE;
                o++;
            }
        }
        {
            SceneLoadState *g = &D_0016C580_003BBDC0;
            SceneClassData *v;
            s32 k = moby_class_count;
            g->f1C = k;
            k++;
            moby_class_count = k;
            D_002DDC30[g->f1C] = 0xFFFC0000;
            moby_class_ids[g->f1C] = 0xD54;
            moby_class_defs[g->f1C] = v = packet_buffer_info.f70;
            moby_class_slots[0xD54] = *(u8 *)&g->f1C;
            if (v->f6 != 0) {
                SceneClassPacket *pe = &v->f0[v->f7];
                u8 *d = pe->p + (pe->n << 4);
                *(unsigned long *)(d - 0x20) = special_texture_registers[0];
                *(unsigned long *)(d - 0x10) = special_texture_registers[2];
            }
        }
        if (moby_class_slots[0] != 0xFF) {
            if (D_001D4B60_003BBDC0 != player_bolts.f40) {
                armor_install(player_bolts.f40);
                D_001D4B60_003BBDC0 = player_bolts.f40;
            }
            armor_attach((u8 *)moby_class_defs[0], (u8 *)packet_buffer_info.f78);
            D_002DDC30[0] = 0xFFFC0000;
        }
        if (transition_scene_flags & 8) {
            cutscene_class0_moby = moby_dynamic_start - 1;
            cutscene_class0_moby->f20 = 0xFD;
        }
    }
    if (transition_scene_flags & 8) {
        packet_buffer_size = packet_buffer_size - 0x60000;
        transition_scene_extra_bytes = header->f68;
    }
    free_mem += 0x400;
    packet_buffer_info.f64 = (s32)free_mem;
    D_001DA5C0_003BBDC0 = free_mem;
    free_mem += 0x20000;
    D_001DA5C8_003BBDC0 = -1;
    D_001DA5C4_003BBDC0 = 0;
    D_001DA5CC = 0;
    zero_qwords(D_002FC640, 0x200);
    transition_sound_bank_count = header->f98;
    if (header->f94 != 0) {
        SceneFogSettings *f = (SceneFogSettings *)((u8 *)header + header->f94);
        SceneFogState *g = &render_view_state;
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
        fog_color_r = *(u8 *)&g->f250;
        fog_color_g = *(u8 *)&g->f254;
        fog_color_b = *(u8 *)&g->f258;
        fog_near_distance = g->f228;
        fog_far_distance = g->f22C;
        fog_near_intensity = g->f238;
        fog_far_intensity = g->f23C;
        gfx_set_fill_color(a, b, c);
        camera_underwater_flag[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    packet_buffer_info.f68 = (s32)free_mem;
    D_001DA690 = 983040.0f;
    D_001DA4D0 = 0x3C0;
    D_001DA5D0 = 0x7D0000;
}
/* localdecomp:end func_003BBDC0 */
