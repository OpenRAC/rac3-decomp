#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/transition_scene_load.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_moby.h"
#include "structs/globals_save.h"
#include "structs/globals_render.h"
#include "structs/globals_gameplay.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void wad_decompress(u8 *, u32);
void wad_decompress(u8 *, u32);
extern void wad_decompress();
/* --- end of declarations from other files --- */

/* declarations of 3BB948.c's earlier functions */
extern void fill_words();

/* localdecomp:start func_003BBDC0 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ TransitionSceneHeader *header;
    /* 0x1C */ u8 *tex;
    /* 0x20 */ u8 unk_20[0x28];
    /* 0x48 */ u8 *free_mem;
    /* 0x4C */ u8 unk_4C[0x18];
    /* 0x64 */ s32 free_mem2;
    /* 0x68 */ s32 free_mem3;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ struct MobyClassDefs *unk_70;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ s32 model;
} PacketBufferInfo;

extern struct Hero hero;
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
extern struct PlayerBolts player_bolts;
extern s32 D_001D4B60_003BBDC0;
extern struct DiscToc disc_toc;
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
extern struct Moby *moby_table_start;
extern struct MobyClassDefs *moby_class_defs[];
extern struct Moby *moby_dynamic_start;
extern struct Moby *D_001DA4A4_003BBDC0;
extern s32 moby_pvar_block_count;
extern u8 *moby_pvar_blocks;
extern s16 moby_class_ids[];
extern struct Moby *cutscene_class0_moby;
__asm__(".extern D_001D8CD8, 4");
extern s32 transition_scene_extra_bytes;
extern u8 *D_001DA5C0_003BBDC0;
extern s32 D_001DA5C8_003BBDC0;
extern s32 D_001DA5C4_003BBDC0;
extern s32 D_001DA5CC;
extern u8 D_002FC640[];
extern u32 transition_sound_bank_count;
extern struct RenderViewState render_view_state;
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
extern void screen_tex_table_load(struct ScreenHeader *, u8 *);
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

    hero.down.z = -1.0f;
    *(s32 *)&((struct Hero *)&hero)->down = 0;
    *(s32 *)&((struct Hero *)&hero)->down.y = 0;
    hero.body_moby = 0;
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
    saved_f7 = sound_stream_state.unk_07;
    sound_stream_state.unk_07 = 0;
    if (reload_ship != 0) {
        s32 t;
        SceneLoadState *g;
        t = ship_paint_config & 0x1F;
        g = &D_0016C580_003BBDC0;
        if (g->unk_30 != t) {
            texture_slot_load(t);
        }
        if (g->unk_18 != (ship_config & 3)) {
            ship_load(ship_config & 3);
        }
    }
    if (D_001D4B60_003BBDC0 != player_bolts.worn_armor) {
        armor_load(player_bolts.worn_armor);
    }
    sound_stream_state.unk_07 = saved_f7;
    {
        struct DiscToc *b = &disc_toc;
        s32 k = D_0016C580_003BBDC0.unk_2E;
        disc_read_blocking((u8 *)packet_buffer_info.header + 0x400000, b->unk_12B8[k].unk_00 + b->base_1284, b->unk_12B8[k].count);
    }
    fade_to_black(5);
    snd_CheckLoadInProgress(0);
    flush_cache_syscall(0);
    unpacked_size = ((s32 (*)(u8 *, u32))wad_decompress)((u8 *)packet_buffer_info.header + 0x400000, (u32)packet_buffer_info.header);
    flush_cache_syscall(0);
    header = packet_buffer_info.header;
    free_mem = (u8 *)header + unpacked_size;
    data = (u8 *)header + header->unk_08;
    {
        u8 *p4 = (u8 *)header + header->unk_04;
        tex_data = data + header->unk_5C;
        packet_buffer_info.free_mem = free_mem;
        transition_scene_flags = header->unk_00;
        textures_upload_to_gs(p4, header->image_count, 0, (s32 *)((u8 *)header + header->unk_14));
    }
    if (transition_scene_flags & 2) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)header + header->unk_20);
        s32 c = header->unk_1C;
        tfrag_texture_count = c;
        for (i = 0; i < c; i++) {
            p = (s32)(tex_data + t[i].off);
            tfrag_texture_addresses[i] = p + ((30 - plzcw_asm(t[i].w)) << 28);
        }
    }
    if (transition_scene_flags & 4) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)header + header->unk_3C);
        s32 c = header->unk_38;
        moby_texture_count = c;
        for (i = 0; i < c; i++) {
            p = (s32)(tex_data + t[i].off);
            moby_texture_addresses[i] = p + ((30 - plzcw_asm(t[i].w)) << 28);
        }
    }
    if (transition_scene_flags & 1) {
        sky_relocate(data + header->unk_24);
    }
    if (transition_scene_flags & 4) {
        SceneClassEntry *e = (SceneClassEntry *)((u8 *)header + header->unk_30);
        moby_class_count = 0;
        for (i = 0; i < header->unk_28; i++, e++) {
            p = 0;
            if (e->off != 0) p = (s32)(data + e->off);
            if (e->cls != 0xD54) {
                if (e->unk_08 != 0) {
                    texture_preset_registers[0] = D_0016C580_003BBDC0.unk_38;
                    texture_preset_registers[1] = 0xFFA0000000E0;
                    texture_preset_registers[2] = 0x40000400004000;
                    moby_class_register((char *)p, 0, D_001D5F30_003BBDC0, e->cls);
                    D_002DDC30[moby_class_count - 1] = 0xFFFC0000;
                } else {
                    moby_class_register((char *)p, (s32)((u8 *)header + header->unk_3C), e->remap, e->cls);
                }
            }
        }
    }
    if (transition_scene_flags & 2) {
        struct ScreenHeader *tex = data + header->unk_18;
        packet_buffer_info.tex = tex;
        screen_tex_table_load(tex, (u8 *)header + header->unk_20);
    }
    if (transition_scene_flags & 0x10) {
        particle_textures_init((s32 *)((u8 *)header + header->unk_40), (s32)(data + header->unk_60), (s32 *)((u8 *)header + header->unk_48), header->count);
    }
    texture_data_base = (s32)(data + header->unk_64);
    fx_textures_init((u8 *)header + header->unk_50, header->unk_4C);
    {
        s32 cbp;
        p = (u32)(gs_buffer_addresses[13] + (header->unk_54 << 2)) >> 8;
        cbp = (u32)(gs_buffer_addresses[8] + header->unk_58) >> 8;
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
        struct Moby *m;
        struct Moby *q;
        moby_count = header->moby_count;
        moby_table_start = (struct Moby *)free_mem;
        spare_count = 0x41;
        fill_words(free_mem, 0, (moby_count + spare_count) << 8);
        free_mem += (moby_count + spare_count) << 8;
        unpacked_size = (SceneMobySpawn *)((u8 *)header + header->unk_34);
        m = moby_table_start;
        for (i = 0; i < moby_count; i++) {
            moby_init(m, unpacked_size->oclass);
            m->draw_dist = 0xFF;
            m->update_dist = 0xFF;
            m->position.x = unpacked_size->position_x;
            m->position.y = unpacked_size->position_y;
            m->position.z = unpacked_size->position_z;
            m->rotation.x = unpacked_size->rotation_x;
            m->rotation.y = unpacked_size->rotation_y;
            m->rotation.z = unpacked_size->rotation_z;
            if (m->pclass != 0) {
                m->scale = unpacked_size->scale * ((SceneMobyClassScale *)m->pclass)->unk_24;
            } else {
                m->scale = unpacked_size->scale;
            }
            matrix_from_angles(matrix, &m->rotation.x);
            unpacked_size++;
            copy_matrix_rows3((&m->matrix), matrix);
            ((void (*)(u8 *, s32, s32, s32, s32))moby_pack_render_fields)((u8 *)m, 0x303030, 0, 0, 0);
            m->armor_tint &= 0xFE;
            *(s32 *)&m->unk_38 = 0;
            m++;
        }
        moby_dynamic_start = (struct Moby *)((u8 *)moby_table_start + (moby_count << 8));
        if (transition_scene_flags & 8) {
            moby_dynamic_start = moby_dynamic_start + 1;
        }
        q = moby_dynamic_start;
        D_001DA4A4_003BBDC0 = q + spare_count;
        q->state = 0xFF;
        moby_pvar_block_count = spare_count * 2;
        moby_pvar_blocks = free_mem;
        free_mem = (u8 *)moby_pvar_table_init(spare_count, (s32)(free_mem + spare_count * 0x80));
        {
            struct Moby *o = moby_dynamic_start + 1;
            for (i = 0; i < spare_count; i++) {
                o->state = 0xFE;
                o++;
            }
        }
        {
            SceneLoadState *g = &D_0016C580_003BBDC0;
            struct MobyClassDefs *v;
            s32 k = moby_class_count;
            g->moby_class_id_index = k;
            k++;
            moby_class_count = k;
            D_002DDC30[g->moby_class_id_index] = 0xFFFC0000;
            moby_class_ids[g->moby_class_id_index] = 0xD54;
            moby_class_defs[g->moby_class_id_index] = v = packet_buffer_info.unk_70;
            moby_class_slots[0xD54] = *(u8 *)&g->moby_class_id_index;
            if (v->unk_06 != 0) {
                SceneClassPacket *pe = &((SceneClassPacket *)v->unk_00)[v->unk_07[0]];
                u8 *d = pe->p + (pe->n << 4);
                ((unsigned long *)d)[-4] = special_texture_registers[0];
                *(unsigned long *)(d - 0x10) = special_texture_registers[2];
            }
        }
        if (moby_class_slots[0] != 0xFF) {
            if (D_001D4B60_003BBDC0 != player_bolts.worn_armor) {
                armor_install(player_bolts.worn_armor);
                D_001D4B60_003BBDC0 = player_bolts.worn_armor;
            }
            armor_attach((u8 *)moby_class_defs[0], (u8 *)packet_buffer_info.model);
            D_002DDC30[0] = 0xFFFC0000;
        }
        if (transition_scene_flags & 8) {
            cutscene_class0_moby = moby_dynamic_start - 1;
            cutscene_class0_moby->state = 0xFD;
        }
    }
    if (transition_scene_flags & 8) {
        packet_buffer_size = packet_buffer_size - 0x60000;
        transition_scene_extra_bytes = header->unk_68;
    }
    free_mem += 0x400;
    packet_buffer_info.free_mem2 = (s32)free_mem;
    D_001DA5C0_003BBDC0 = free_mem;
    free_mem += 0x20000;
    D_001DA5C8_003BBDC0 = -1;
    D_001DA5C4_003BBDC0 = 0;
    D_001DA5CC = 0;
    zero_qwords(D_002FC640, 0x200);
    transition_sound_bank_count = header->unk_98;
    if (header->unk_94 != 0) {
        SceneFogSettings *f = (SceneFogSettings *)((u8 *)header + header->unk_94);
        struct RenderViewState *g = &render_view_state;
        s32 a, b, c;
        a = f->unk_00;
        g->unk_25C = a;
        b = f->unk_04;
        g->unk_260 = b;
        c = f->unk_08;
        g->unk_264 = c;
        g->unk_250 = f->unk_0C;
        g->unk_254 = f->unk_10;
        g->unk_258 = f->unk_14;
        g->fog_near_dist = f->fog_near_dist;
        g->fog_far_dist = f->fog_far_dist;
        g->fog_near_int = f->fog_near_int;
        g->fog_far_int = f->fog_far_int;
        fog_color_r = *(u8 *)&g->unk_250;
        fog_color_g = *(u8 *)&g->unk_254;
        fog_color_b = *(u8 *)&g->unk_258;
        fog_near_distance = g->fog_near_dist;
        fog_far_distance = g->fog_far_dist;
        fog_near_intensity = g->fog_near_int;
        fog_far_intensity = g->fog_far_int;
        gfx_set_fill_color(a, b, c);
        camera_underwater_flag[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    packet_buffer_info.free_mem3 = (s32)free_mem;
    D_001DA690 = 983040.0f;
    D_001DA4D0 = 0x3C0;
    D_001DA5D0 = 0x7D0000;
}
/* localdecomp:end func_003BBDC0 */
