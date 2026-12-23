#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/screen_chunk_load.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB530.c's earlier functions */
extern void wad_decompress(u8 *, u32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
void wad_decompress(u8 *, u32);
extern void wad_decompress();
extern void flush_cache_syscall();
extern void sound_bank_load_blocking(s32 a, s32 *p);

/* localdecomp:start func_003BBA08 */
#include "vu0.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C;
    s32 f40, f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C;
    s32 f80, f84, f88, f8C, f90, f94, f98;
} SceneChunkHeader;
typedef struct { s32 off; u16 h4; u16 h6; s32 f8; s32 fC; } SceneTextureEntry;
typedef struct { s32 off; s32 oclass; s32 f8; s32 fC; u8 f10[0x10]; } SceneMobyClassEntry;
typedef struct { s32 f0; f32 f4, f8, fC, f10, f14, f18, f1C; s32 f20, f24; } SceneMobySpawn;
typedef struct { u8 r, g, b, a; } __attribute__((aligned(4))) RGBA_003BBA08;
typedef struct { s32 f0, f4, f8; RGBA_003BBA08 cC, c10, c14; f32 f18, f1C, f20, f24; } SceneFogSettings;
typedef struct {
    u8 pad0[0x10]; f32 f10, f14, f18; u8 pad1C[0x24 - 0x1C]; u8 *f24; u8 pad28[4]; f32 f2C;
    u8 b30; u8 pad31; u16 h32; u8 pad34[4]; s32 f38; u8 pad3C[0x7E - 0x3C]; u8 b7E;
    u8 pad7F[0xC0 - 0x7F]; u8 fC0[0x30]; f32 fF0, fF4, fF8; u8 padFC[4];
} SceneMoby;
typedef struct {
    u8 pad0[0x18]; SceneChunkHeader *f18; u8 *f1C; u8 pad20[0x48 - 0x20]; u8 *f48;
    u8 pad4C[0x64 - 0x4C]; u8 *f64; u8 *f68; u8 pad6C[4]; u8 *f70; u8 pad74[4]; s32 f78;
} SceneMemoryRegions;
typedef struct { u8 pad[0x2E0]; s32 f2E0, f2E4; f32 f2E8; u8 pad2EC[0x25C0 - 0x2EC]; s32 f25C0; } G_003BBA08;
typedef struct { u8 pad[0x18]; s32 f18; s32 f1C; u8 pad20[0x2E - 0x20]; s16 h2E; s32 f30; u8 pad34[4]; unsigned long f38; } P_003BBA08;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x12B8 - 0x1288]; struct { s32 a, b; } t[1]; } L_003BBA08;
typedef struct { u8 pad[0x40]; s16 h40; } K_003BBA08;
typedef struct { u8 pad[0x20]; u32 f20; u8 pad24[0x34 - 0x24]; u32 f34; } V_003BBA08;
typedef struct { u8 pad[0x228]; f32 f228, f22C; u8 pad230[8]; f32 f238, f23C; u8 pad240[0x10];
    RGBA_003BBA08 c250, c254, c258; s32 f25C, f260, f264; } SceneViewFog;
typedef struct { u8 *f0; u8 pad4[2]; u8 b6; u8 b7; } X_003BBA08;
typedef struct { u8 pad[0x20]; u8 b20; } Q_003BBA08;

extern G_003BBA08 hero;
extern f32 front_screen_black_fade[] __attribute__((section(".sdata")));
extern s32 front_screen_white_flash[] __attribute__((section(".sdata")));
extern s32 packet_buffer_size;
extern V_003BBA08 front_vram_layout;
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern u8 D_001D9D80[];
extern u8 moby_class_index_by_id[];
extern u8 moby_class_texture_remaps[];
extern s32 D_002DDC30[];
extern u8 stream_state[];
extern P_003BBA08 D_0016C580;
extern u32 ship_config;
extern s32 D_001D4B60;
extern K_003BBA08 old_save_bonus_record;
extern L_003BBA08 disc_toc;
extern SceneMemoryRegions memory_regions;
extern s32 screen_draw_flags;
__asm__(".extern D_001D8CD4, 4");
extern s32 tfrag_texture_count;
extern s32 tfrag_texture_addresses[];
extern s32 moby_texture_count;
extern s32 moby_texture_addresses[];
extern s32 moby_class_count;
extern unsigned long preset_texture_table[];
extern u8 D_001D5F30[];
extern s32 D_001D9C04;
extern u8 front_light_block[];
extern u8 front_point_lights[];
extern u8 point_light_piece_lists[];
extern u8 D_001D6EA0[] __attribute__((section(".sdata")));
extern unsigned long texture_preset_minus2[];
extern SceneMoby *moby_array_begin;
extern SceneMoby *moby_array_end;
extern SceneMoby *D_001DA4A4;
extern s32 moby_pvar_block_count;
extern u8 *moby_pvar_blocks;
extern s16 moby_class_ids[];
extern X_003BBA08 *moby_class_table[];
extern Q_003BBA08 *cutscene_hero_moby;
extern s32 D_001D8CD8;
__asm__(".extern D_001D8CD8, 4");
extern u8 *D_001DA5C0;
extern s32 D_001DA5C4;
extern s32 D_001DA5C8;
extern s32 D_001DA5CC;
extern u8 D_002FC640[];
extern SceneViewFog front_render_view;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 camera_underwater[];
extern f32 D_001DA690;
extern s32 D_001DA4D0;
extern s32 D_001DA5D0;
extern u32 transition_sound_bank_count;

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
extern void snd_CheckLoadInProgress(s32);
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
extern void armor_attach(X_003BBA08 *, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void fog_apply(s32);
extern void reset_draw_queues(void);

/* Loads the data chunk of the current front-end scene: decompresses it, uploads its textures,
   registers its moby classes, creates its mobys and applies its fog settings. With load_ship
   nonzero the ship's texture and model are reloaded first if they changed. */
void screen_chunk_load(s32 load_ship, s32 unused) {
    G_003BBA08 *ratchet;
    s32 i;
    u8 saved_busy;
    SceneChunkHeader *header;
    u8 *data;
    u8 *heap_end;
    u8 *base;
    s32 size;
    s32 n;
    u8 sp[0x40] __attribute__((aligned(16)));
    long tex0lo;
    long tex0hi;
    s32 addr;
    u8 *textures;

    ratchet = &hero;
    ratchet->f2E8 = -1.0f;
    ratchet->f2E0 = 0;
    ratchet->f2E4 = 0;
    ratchet->f25C0 = 0;
    {
        s32 j;
        for (j = 0; j < 1; j++) {
            front_screen_black_fade[j] = 1.0f;
            front_screen_white_flash[j] = 0;
        }
    }
    packet_buffer_size = 0x100000;
    init_memory_slots();
    front_vram_free_start = front_vram_next_free = front_vram_layout.f20;
    fill_words(D_001D9D80, 0x87654321, 16);
    fill_words(moby_class_index_by_id, -1, 0x2000);
    fill_words(moby_class_texture_remaps, -1, 0xF00);
    fill_words(D_002DDC30, 0, 0xF0);
    screen_params_init();
    view_projection_setup();
    packet_buffers_reset();
    saved_busy = stream_state[7];
    stream_state[7] = 0;
    if (load_ship != 0) {
        s32 a = (ship_config >> 16) & 0x1F;
        s32 b;
        if (D_0016C580.f30 != a) {
            texture_slot_load(a);
        }
        b = ship_config & 3;
        if (D_0016C580.f18 != b) {
            ship_load(b);
        }
    }
    {
        s32 c = old_save_bonus_record.h40;
        if (D_001D4B60 != c) {
            armor_load(c);
        }
    }
    stream_state[7] = saved_busy;
    disc_read_blocking((u8 *)memory_regions.f18 + 0x400000,
                  disc_toc.t[D_0016C580.h2E].a + disc_toc.f1284,
                  disc_toc.t[D_0016C580.h2E].b);
    fade_to_black(5);
    snd_CheckLoadInProgress(0);
    flush_cache_syscall(0);
    size = ((s32 (*)(u8 *, u32))wad_decompress)((u8 *)memory_regions.f18 + 0x400000,
                                                (u32)memory_regions.f18);
    flush_cache_syscall(0);
    header = memory_regions.f18;
    heap_end = (u8 *)header + size;
    data = (u8 *)header + header->f8;
    textures = (u8 *)header + header->f4;
    base = data + header->f5C;
    memory_regions.f48 = heap_end;
    screen_draw_flags = header->f0;
    textures_upload_to_gs(textures, header->f10, 0, (u8 *)header + header->f14);
    if (screen_draw_flags & 2) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)header + header->f20);
        s32 cnt = header->f1C;
        tfrag_texture_count = cnt;
        for (i = 0; i < cnt; i++) {
            addr = (s32)base + t[i].off;
            tfrag_texture_addresses[i] = addr + ((30 - plzcw_asm(t[i].h4)) << 28);
        }
    }
    if (screen_draw_flags & 4) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)header + header->f3C);
        s32 cnt = header->f38;
        moby_texture_count = cnt;
        for (i = 0; i < cnt; i++) {
            addr = (s32)base + t[i].off;
            moby_texture_addresses[i] = addr + ((30 - plzcw_asm(t[i].h4)) << 28);
        }
    }
    if (screen_draw_flags & 1) {
        sky_relocate(data + header->f24);
    }
    if (screen_draw_flags & 4) {
        SceneMobyClassEntry *c = (SceneMobyClassEntry *)((u8 *)header + header->f30);
        moby_class_count = 0;
        for (i = 0; i < header->f28; i++, c++) {
            u8 *m = c->off ? data + c->off : 0;
            if (c->oclass != 0xD54) {
                if (c->f8 != 0) {
                    preset_texture_table[1] = 0xFFA0000000E0;
                    preset_texture_table[0] = D_0016C580.f38;
                    preset_texture_table[2] = 0x0040000400004000;
                    moby_class_register(m, 0, D_001D5F30, c->oclass);
                    D_002DDC30[moby_class_count - 1] = 0xFFFC0000;
                } else {
                    moby_class_register(m, (u8 *)header + header->f3C, c->f10, c->oclass);
                }
            }
        }
    }
    if (screen_draw_flags & 2) {
        screen_tex_table_load(memory_regions.f1C = data + header->f18, (u8 *)header + header->f20);
    }
    if (screen_draw_flags & 0x10) {
        particle_textures_init((u8 *)header + header->f40, data + header->f60, (u8 *)header + header->f48, header->f44);
    }
    D_001D9C04 = (s32)(data + header->f64);
    fx_textures_init((u8 *)header + header->f50, header->f4C);
    addr = (front_vram_layout.f34 + header->f54 * 4) >> 8;
    tex0lo = (long)addr | 0x1DB08000;
    tex0hi = ((long)(s32)((front_vram_layout.f20 + header->f58) >> 8) << 37) | ((long)0xB800 << 19);
    texture_preset_minus2[0] = (tex0lo | tex0hi) | ((long)-1 << 63);
    texture_preset_minus2[1] = 0xFFA0000000E0;
    texture_preset_minus2[2] = 0x0040000400004000;
    zero_qwords(front_point_lights, 0x100);
    zero_qwords(point_light_piece_lists, 0x180);
    zero_qwords(front_light_block, 0x400);
    copy_qwords(front_light_block, D_001D6EA0, 0x40);
    if (screen_draw_flags & 0xC) {
        s32 count = 0x41;
        SceneMoby *moby;
        SceneMobySpawn *spawn;
        s32 mobys_size;
        n = header->f2C;
        moby_array_begin = (SceneMoby *)heap_end;
        mobys_size = (n + 0x41) << 8;
        fill_words(heap_end, 0, mobys_size);
        heap_end += mobys_size;
        spawn = (SceneMobySpawn *)((u8 *)header + header->f34);
        moby = moby_array_begin;
        for (i = 0; i < n; i++) {
            moby_init(moby, spawn->f0);
            moby->h32 = 0xFF;
            moby->b30 = 0xFF;
            moby->f10 = spawn->f4;
            moby->f14 = spawn->f8;
            moby->f18 = spawn->fC;
            moby->fF0 = spawn->f10;
            moby->fF4 = spawn->f14;
            moby->fF8 = spawn->f18;
            if (moby->f24 != 0) {
                moby->f2C = spawn->f1C * *(f32 *)(moby->f24 + 0x24);
            } else {
                moby->f2C = spawn->f1C;
            }
            matrix_from_angles(sp, &moby->fF0);
            spawn++;
            copy_matrix_rows3(moby->fC0, sp);
            moby_pack_render_fields(moby, 0x303030, 0, 0, 0);
            moby->f38 = 0;
            moby->b7E &= ~1;
            moby++;
        }
        moby_array_end = moby_array_begin + n;
        if (screen_draw_flags & 8) {
            moby_array_end = moby_array_end + 1;
        }
        D_001DA4A4 = moby_array_end + count;
        ((Q_003BBA08 *)moby_array_end)->b20 = 0xFF;
        moby_pvar_block_count = count * 2;
        moby_pvar_blocks = heap_end;
        heap_end = (u8 *)moby_pvar_table_init(0x41, (s32)(heap_end + count * 128));
        {
            Q_003BBA08 *q = (Q_003BBA08 *)(moby_array_end + 1);
            for (i = 0; i < count; i++) {
                q->b20 = 0xFE;
                q = (Q_003BBA08 *)((u8 *)q + 0x100);
            }
        }
        {
            s32 k;
            X_003BBA08 *x;
            D_0016C580.f1C = moby_class_count++;
            k = D_0016C580.f1C;
            D_002DDC30[k] = 0xFFFC0000;
            moby_class_ids[k] = 0xD54;
            x = (X_003BBA08 *)memory_regions.f70;
            moby_class_table[k] = x;
            moby_class_index_by_id[0xD54] = D_0016C580.f1C;
            if (x->b6 != 0) {
                u8 *r = x->f0 + x->b7 * 16;
                u8 *w = *(u8 **)r + *(s32 *)(r + 4) * 16;
                *(unsigned long *)(w - 0x20) = texture_preset_minus2[0];
                *(unsigned long *)(w - 0x10) = texture_preset_minus2[2];
            }
        }
        if (moby_class_index_by_id[0] != 0xFF) {
            s32 d = old_save_bonus_record.h40;
            if (D_001D4B60 != d) {
                armor_install(d);
                D_001D4B60 = old_save_bonus_record.h40;
            }
            armor_attach(moby_class_table[0], memory_regions.f78);
            D_002DDC30[0] = 0xFFFC0000;
        }
        if (screen_draw_flags & 8) {
            cutscene_hero_moby = (Q_003BBA08 *)(moby_array_end - 1);
            cutscene_hero_moby->b20 = 0xFD;
        }
    }
    if (screen_draw_flags & 8) {
        packet_buffer_size = packet_buffer_size - 0x60000;
        D_001D8CD8 = header->f68;
    }
    heap_end += 0x400;
    memory_regions.f64 = heap_end;
    D_001DA5C0 = heap_end;
    heap_end += 0x20000;
    D_001DA5C8 = -1;
    D_001DA5C4 = 0;
    D_001DA5CC = 0;
    zero_qwords(D_002FC640, 0x200);
    transition_sound_bank_count = header->f98;
    if (header->f94 != 0) {
        SceneFogSettings *fog = (SceneFogSettings *)((u8 *)header + header->f94);
        front_render_view.f25C = fog->f0;
        front_render_view.f260 = fog->f4;
        front_render_view.f264 = fog->f8;
        front_render_view.c250 = fog->cC;
        front_render_view.c254 = fog->c10;
        front_render_view.c258 = fog->c14;
        front_render_view.f228 = fog->f18;
        front_render_view.f22C = fog->f1C;
        front_render_view.f238 = fog->f20;
        front_render_view.f23C = fog->f24;
        fog_color_b = front_render_view.c258.r;
        fog_color_r = front_render_view.c250.r;
        fog_color_g = front_render_view.c254.r;
        fog_near_distance = front_render_view.f228;
        fog_far_distance = front_render_view.f22C;
        fog_near_intensity = front_render_view.f238;
        fog_far_intensity = front_render_view.f23C;
        gfx_set_fill_color(front_render_view.f25C, front_render_view.f260, front_render_view.f264);
        camera_underwater[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    memory_regions.f68 = heap_end;
    D_001DA690 = 983040.0f;
    D_001DA4D0 = 0x3C0;
    D_001DA5D0 = 0x7D0000;
}
/* localdecomp:end func_003BBA08 */
