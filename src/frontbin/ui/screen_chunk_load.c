#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/screen_chunk_load.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB530.c's earlier functions */
extern void wad_decompress(u8 *, u32);
void wad_decompress(u8 *, u32);
extern void wad_decompress();
extern void flush_cache_syscall();

/* localdecomp:start func_003BBA08 */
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
typedef struct { u8 pad[0x18]; s32 unk_18; s32 unk_1C; u8 pad20[0x2E - 0x20]; s16 unk_2E; s32 unk_30; u8 pad34[4]; unsigned long unk_38; } P_003BBA08;
typedef struct { u8 pad[0x1284]; s32 unk_1284; u8 pad1288[0x12B8 - 0x1288]; struct { s32 a, b; } t[1]; } L_003BBA08;
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u8 pad24[0x34 - 0x24];
    /* 0x34 */ u32 unk_34;
} V_003BBA08;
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

extern struct Hero hero;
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
extern struct OldSaveBonusRecord old_save_bonus_record;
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
extern struct Moby *moby_array_begin;
extern struct Moby *moby_array_end;
extern struct Moby *D_001DA4A4;
extern s32 moby_pvar_block_count;
extern u8 *moby_pvar_blocks;
extern s16 moby_class_ids[];
extern struct MobyClass *moby_class_table[];
extern struct Moby *cutscene_hero_moby;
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
extern void armor_attach(struct MobyClass *, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void fog_apply(s32);
extern void reset_draw_queues(void);


/* Loads the data chunk of the current front-end scene: decompresses it, uploads its textures,
   registers its moby classes, creates its mobys and applies its fog settings. With load_ship
   nonzero the ship's texture and model are reloaded first if they changed. */
void screen_chunk_load(s32 load_ship, s32 unused) {
    ScreenChunkLoadView *ratchet;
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
    ratchet->unk_2E8 = -1.0f;
    ratchet->unk_2E0 = 0;
    ratchet->unk_2E4 = 0;
    ratchet->body_moby = 0;
    {
        s32 j;
        for (j = 0; j < 1; j++) {
            front_screen_black_fade[j] = 1.0f;
            front_screen_white_flash[j] = 0;
        }
    }
    packet_buffer_size = 0x100000;
    init_memory_slots();
    front_vram_free_start = front_vram_next_free = front_vram_layout.unk_20;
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
        if (D_0016C580.unk_30 != a) {
            texture_slot_load(a);
        }
        b = ship_config & 3;
        if (D_0016C580.unk_18 != b) {
            ship_load(b);
        }
    }
    {
        s32 c = old_save_bonus_record.unk_40;
        if (D_001D4B60 != c) {
            armor_load(c);
        }
    }
    stream_state[7] = saved_busy;
    disc_read_blocking(memory_regions.unk_18->unk_400000,
                  disc_toc.t[D_0016C580.unk_2E].a + disc_toc.unk_1284,
                  disc_toc.t[D_0016C580.unk_2E].b);
    fade_to_black(5);
    snd_CheckLoadInProgress(0);
    flush_cache_syscall(0);
    size = ((s32 (*)(u8 *, u32))wad_decompress)(memory_regions.unk_18->unk_400000,
                                                (u32)memory_regions.unk_18);
    flush_cache_syscall(0);
    header = memory_regions.unk_18;
    heap_end = (u8 *)header + size;
    data = (u8 *)header + header->unk_08;
    textures = (u8 *)header + header->unk_04;
    base = data + header->unk_5C;
    memory_regions.heap_end = heap_end;
    screen_draw_flags = header->unk_00;
    textures_upload_to_gs(textures, header->image_count, 0, (u8 *)header + header->unk_14);
    if (screen_draw_flags & 2) {
        ScreenChunkLoadSceneTextureEntry *t = (ScreenChunkLoadSceneTextureEntry *)((u8 *)header + header->unk_20);
        s32 cnt = header->unk_1C;
        tfrag_texture_count = cnt;
        for (i = 0; i < cnt; i++) {
            addr = (s32)base + t[i].off;
            tfrag_texture_addresses[i] = addr + ((30 - plzcw_asm(t[i].unk_04)) << 28);
        }
    }
    if (screen_draw_flags & 4) {
        ScreenChunkLoadSceneTextureEntry *t = (ScreenChunkLoadSceneTextureEntry *)((u8 *)header + header->unk_3C);
        s32 cnt = header->unk_38;
        moby_texture_count = cnt;
        for (i = 0; i < cnt; i++) {
            addr = (s32)base + t[i].off;
            moby_texture_addresses[i] = addr + ((30 - plzcw_asm(t[i].unk_04)) << 28);
        }
    }
    if (screen_draw_flags & 1) {
        sky_relocate(data + header->unk_24);
    }
    if (screen_draw_flags & 4) {
        SceneMobyClassEntry *c = (SceneMobyClassEntry *)((u8 *)header + header->unk_30);
        moby_class_count = 0;
        for (i = 0; i < header->unk_28; i++, c++) {
            u8 *m = c->off ? data + c->off : 0;
            if (c->oclass != 0xD54) {
                if (c->unk_08 != 0) {
                    preset_texture_table[1] = 0xFFA0000000E0;
                    preset_texture_table[0] = D_0016C580.unk_38;
                    preset_texture_table[2] = 0x0040000400004000;
                    moby_class_register(m, 0, D_001D5F30, c->oclass);
                    D_002DDC30[moby_class_count - 1] = 0xFFFC0000;
                } else {
                    moby_class_register(m, (u8 *)header + header->unk_3C, c->remap, c->oclass);
                }
            }
        }
    }
    if (screen_draw_flags & 2) {
        screen_tex_table_load(memory_regions.unk_1C = data + header->unk_18, (u8 *)header + header->unk_20);
    }
    if (screen_draw_flags & 0x10) {
        particle_textures_init((u8 *)header + header->unk_40, data + header->unk_60, (u8 *)header + header->unk_48, header->count);
    }
    D_001D9C04 = (s32)(data + header->unk_64);
    fx_textures_init((u8 *)header + header->unk_50, header->unk_4C);
    addr = (front_vram_layout.unk_34 + header->unk_54 * 4) >> 8;
    tex0lo = addr | 0x1DB08000;
    tex0hi = ((long)(s32)((front_vram_layout.unk_20 + header->unk_58) >> 8) << 37) | ((long)0xB800 << 19);
    texture_preset_minus2[0] = (tex0lo | tex0hi) | ((long)-1 << 63);
    texture_preset_minus2[1] = 0xFFA0000000E0;
    texture_preset_minus2[2] = 0x0040000400004000;
    zero_qwords(front_point_lights, 0x100);
    zero_qwords(point_light_piece_lists, 0x180);
    zero_qwords(front_light_block, 0x400);
    copy_qwords(front_light_block, D_001D6EA0, 0x40);
    if (screen_draw_flags & 0xC) {
        s32 count = 0x41;
        struct Moby *moby;
        ScreenChunkLoadSceneMobySpawn *spawn;
        s32 mobys_size;
        n = header->moby_count;
        moby_array_begin = (struct Moby *)heap_end;
        mobys_size = (n + 0x41) << 8;
        fill_words(heap_end, 0, mobys_size);
        heap_end += mobys_size;
        spawn = (ScreenChunkLoadSceneMobySpawn *)((u8 *)header + header->unk_34);
        moby = moby_array_begin;
        for (i = 0; i < n; i++) {
            moby_init(moby, spawn->oclass);
            *(u16 *)&moby->draw_dist = 0xFF;
            moby->update_dist = 0xFF;
            moby->position.x = spawn->position_x;
            moby->position.y = spawn->position_y;
            moby->position.z = spawn->position_z;
            moby->rotation.x = spawn->rotation_x;
            moby->rotation.y = spawn->rotation_y;
            moby->rotation.z = spawn->rotation_z;
            if (moby->pclass != 0) {
                moby->scale = spawn->scale * ((SceneMobyUnk24 *)moby->pclass)->unk_24;
            } else {
                moby->scale = spawn->scale;
            }
            matrix_from_angles(sp, &moby->rotation.x);
            spawn++;
            copy_matrix_rows3(moby->matrix, sp);
            moby_pack_render_fields(moby, 0x303030, 0, 0, 0);
            *(s32 *)&moby->light = 0;
            moby->armor_tint &= ~1;
            moby++;
        }
        moby_array_end = moby_array_begin + n;
        if (screen_draw_flags & 8) {
            moby_array_end = moby_array_end + 1;
        }
        D_001DA4A4 = moby_array_end + count;
        ((struct Moby *)moby_array_end)->state = 0xFF;
        moby_pvar_block_count = count * 2;
        moby_pvar_blocks = heap_end;
        heap_end = (u8 *)moby_pvar_table_init(0x41, (s32)(heap_end + count * 128));
        {
            struct Moby *q = (struct Moby *)(moby_array_end + 1);
            for (i = 0; i < count; i++) {
                q->state = 0xFE;
                q = (struct Moby *)((u8 *)q + 0x100);
            }
        }
        {
            s32 k;
            struct MobyClass *x;
            D_0016C580.unk_1C = moby_class_count++;
            k = D_0016C580.unk_1C;
            D_002DDC30[k] = 0xFFFC0000;
            moby_class_ids[k] = 0xD54;
            x = (struct MobyClass *)memory_regions.unk_70;
            moby_class_table[k] = x;
            moby_class_index_by_id[0xD54] = D_0016C580.unk_1C;
            if (x->metal_count != 0) {
                ScreenChunkLoadData *r = (u8 *)x->packets + x->metal_start * 16;
                u8 *w = *(u8 **)r + r->unk_04 * 16;
                ((unsigned long *)w)[-4] = texture_preset_minus2[0];
                *(unsigned long *)(w - 0x10) = texture_preset_minus2[2];
            }
        }
        if (moby_class_index_by_id[0] != 0xFF) {
            s32 d = old_save_bonus_record.unk_40;
            if (D_001D4B60 != d) {
                armor_install(d);
                D_001D4B60 = old_save_bonus_record.unk_40;
            }
            armor_attach(moby_class_table[0], memory_regions.model);
            D_002DDC30[0] = 0xFFFC0000;
        }
        if (screen_draw_flags & 8) {
            cutscene_hero_moby = (struct Moby *)(moby_array_end - 1);
            cutscene_hero_moby->state = 0xFD;
        }
    }
    if (screen_draw_flags & 8) {
        packet_buffer_size = packet_buffer_size - 0x60000;
        D_001D8CD8 = header->unk_68;
    }
    heap_end += 0x400;
    memory_regions.heap_end2 = heap_end;
    D_001DA5C0 = heap_end;
    heap_end += 0x20000;
    D_001DA5C8 = -1;
    D_001DA5C4 = 0;
    D_001DA5CC = 0;
    zero_qwords(D_002FC640, 0x200);
    transition_sound_bank_count = header->unk_98;
    if (header->unk_94 != 0) {
        SceneFogSettings *fog = (SceneFogSettings *)((u8 *)header + header->unk_94);
        front_render_view.red = fog->red;
        front_render_view.green = fog->green;
        front_render_view.blue = fog->blue;
        front_render_view.unk_250 = fog->unk_0C;
        front_render_view.unk_254 = fog->unk_10;
        front_render_view.unk_258 = fog->unk_14;
        front_render_view.unk_228 = fog->unk_18;
        front_render_view.unk_22C = fog->unk_1C;
        front_render_view.unk_238 = fog->unk_20;
        front_render_view.unk_23C = fog->fog_far_int;
        fog_color_b = front_render_view.unk_258.r;
        fog_color_r = front_render_view.unk_250.r;
        fog_color_g = front_render_view.unk_254.r;
        fog_near_distance = front_render_view.unk_228;
        fog_far_distance = front_render_view.unk_22C;
        fog_near_intensity = front_render_view.unk_238;
        fog_far_intensity = front_render_view.unk_23C;
        gfx_set_fill_color(front_render_view.red, front_render_view.green, front_render_view.blue);
        camera_underwater[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    memory_regions.heap_end3 = heap_end;
    D_001DA690 = 983040.0f;
    D_001DA4D0 = 0x3C0;
    D_001DA5D0 = 0x7D0000;
}
/* localdecomp:end func_003BBA08 */
