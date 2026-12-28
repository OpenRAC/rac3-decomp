#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_render.h"
#include "structs/globals_gameplay.h"
#include "structs/system_types.h"

/* NTSC-U version of `screen_chunk_load`: `fade_to_black` gets 6, not 5. */
/* localdecomp:start func_U_003BBCE8 */
#include "vu0.h"
extern void wad_decompress(u8 *, u32);

typedef struct { u8 unk_00[0x1284 + DISC_TOC_SHIFT]; s32 unk_1284; u8 unk_1288[0x30]; struct { s32 a; s32 b; } e[1]; } S_160C40;
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ TransitionSceneHeader *unk_18;
    /* 0x1C */ u8 *tex;
    /* 0x20 */ u8 unk_20[0x28];
    /* 0x48 */ u8 *unk_48;
    /* 0x4C */ u8 unk_4C[0x18];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ struct SceneClassData *unk_70;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ s32 model;
} PacketBufferInfo;
typedef struct SceneClassData {
    /* 0x00 */ SceneClassPacket *unk_00;
    /* 0x04 */ u8 unk_04[2];
    /* 0x06 */ u8 metal_count;
    /* 0x07 */ u8 unk_07;
} SceneClassData;

extern struct Hero hero_us;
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
extern struct PlayerBolts player_bolts;
extern s32 D_001D4B60;
extern S_160C40 D_00160C40;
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
extern struct Moby *D_U_001DA51C;
extern SceneClassData *D_U_002DA7C0[];
extern struct Moby *D_U_001DA520;
extern struct Moby *D_U_001DA524;
extern s32 moby_pvar_block_count_us;
extern u8 *D_U_001DA530;
extern s16 moby_class_ids_us[];
extern struct Moby *D_U_001D9C4C;
__asm__(".extern D_U_001D8D08, 4");
extern s32 transition_scene_extra_bytes_us;
extern u8 *D_U_001DA640;
extern s32 D_U_001DA648;
extern s32 D_U_001DA644;
extern s32 D_U_001DA64C;
extern u8 D_U_002FC6C0[];
extern u32 transition_sound_bank_count_us;
extern struct RenderViewState render_view_state_us;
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

/* Loads and sets up the level transition scene: unpacks its data block, registers textures,
   classes and animations, creates the scene's mobys plus 0x41 spare slots, and applies its fog
   and view settings. reload_ship also reloads the ship paint and hull if the configuration
   changed. */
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

    hero_us.down.z = -1.0f;
    *(s32 *)&((struct Hero *)&hero_us)->down = 0;
    *(s32 *)&((struct Hero *)&hero_us)->down.y = 0;
    hero_us.body_moby = 0;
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
    saved = D_001CCFD0.unk_07;
    D_001CCFD0.unk_07 = 0;
    if (a0 != 0) {
        s32 t;
        SceneLoadState *g;
        t = ship_paint_config_us & 0x1F;
        g = &D_0016C580;
        if (g->unk_30 != t) {
            texture_slot_load(t);
        }
        if (g->unk_18 != (ship_config_us & 3)) {
            ship_load(ship_config_us & 3);
        }
    }
    if (D_001D4B60 != player_bolts.worn_armor) {
        armor_load(player_bolts.worn_armor);
    }
    D_001CCFD0.unk_07 = saved;
    {
        S_160C40 *b = &D_00160C40;
        s32 k = D_0016C580.unk_2E;
        disc_read_blocking((u8 *)D_U_00227600.unk_18 + 0x400000, b->e[k].a + b->unk_1284, b->e[k].b);
    }
    fade_to_black(6);
    snd_CheckLoadInProgress(0);
    flush_cache_syscall(0);
    r = ((s32 (*)(u8 *, u32))wad_decompress)((u8 *)D_U_00227600.unk_18 + 0x400000, (u32)D_U_00227600.unk_18);
    flush_cache_syscall(0);
    h = D_U_00227600.unk_18;
    mem = (u8 *)h + r;
    base = (u8 *)h + h->unk_08;
    {
        u8 *p4 = (u8 *)h + h->unk_04;
        buf = base + h->unk_5C;
        D_U_00227600.unk_48 = mem;
        transition_scene_flags_us = h->unk_00;
        textures_upload_to_gs(p4, h->image_count, 0, (s32 *)((u8 *)h + h->unk_14));
    }
    if (transition_scene_flags_us & 2) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)h + h->unk_20);
        s32 c = h->unk_1C;
        tfrag_texture_count_us = c;
        for (i = 0; i < c; i++) {
            p = (s32)(buf + t[i].off);
            tfrag_texture_addresses_us[i] = p + ((30 - plzcw_asm(t[i].w)) << 28);
        }
    }
    if (transition_scene_flags_us & 4) {
        SceneTextureEntry *t = (SceneTextureEntry *)((u8 *)h + h->unk_3C);
        s32 c = h->unk_38;
        moby_texture_count_us = c;
        for (i = 0; i < c; i++) {
            p = (s32)(buf + t[i].off);
            moby_texture_addresses_us[i] = p + ((30 - plzcw_asm(t[i].w)) << 28);
        }
    }
    if (transition_scene_flags_us & 1) {
        sky_relocate(base + h->unk_24);
    }
    if (transition_scene_flags_us & 4) {
        SceneClassEntry *e = (SceneClassEntry *)((u8 *)h + h->unk_30);
        moby_class_count_us = 0;
        for (i = 0; i < h->unk_28; i++, e++) {
            p = 0;
            if (e->off != 0) p = (s32)(base + e->off);
            if (e->cls != 0xD54) {
                if (e->unk_08 != 0) {
                    texture_preset_registers_us[0] = D_0016C580.unk_38;
                    texture_preset_registers_us[1] = 0xFFA0000000E0;
                    texture_preset_registers_us[2] = 0x40000400004000;
                    moby_class_register((char *)p, 0, D_U_001D5F30, e->cls);
                    D_U_002DDCB0[moby_class_count_us - 1] = 0xFFFC0000;
                } else {
                    moby_class_register((char *)p, (s32)((u8 *)h + h->unk_3C), e->remap, e->cls);
                }
            }
        }
    }
    if (transition_scene_flags_us & 2) {
        u8 *tex = base + h->unk_18;
        D_U_00227600.tex = tex;
        screen_tex_table_load(tex, (u8 *)h + h->unk_20);
    }
    if (transition_scene_flags_us & 0x10) {
        particle_textures_init((s32 *)((u8 *)h + h->unk_40), (s32)(base + h->unk_60), (s32 *)((u8 *)h + h->unk_48), h->count);
    }
    texture_data_base_us = (s32)(base + h->unk_64);
    fx_textures_init((u8 *)h + h->unk_50, h->unk_4C);
    {
        s32 cbp;
        p = (u32)(gs_buffer_addresses_us[13] + (h->unk_54 << 2)) >> 8;
        cbp = (u32)(gs_buffer_addresses_us[8] + h->unk_58) >> 8;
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
        struct Moby *m;
        struct Moby *q;
        n = h->moby_count;
        D_U_001DA51C = (struct Moby *)mem;
        extra = 0x41;
        fill_words(mem, 0, (n + extra) << 8);
        mem += (n + extra) << 8;
        r = (SceneMobySpawn *)((u8 *)h + h->unk_34);
        m = D_U_001DA51C;
        for (i = 0; i < n; i++) {
            moby_init_boot_us(m, r->oclass);
            m->draw_dist = 0xFF;
            m->update_dist = 0xFF;
            m->position.x = r->position_x;
            m->position.y = r->position_y;
            m->position.z = r->position_z;
            m->rotation.x = r->rotation_x;
            m->rotation.y = r->rotation_y;
            m->rotation.z = r->rotation_z;
            if ((SceneMobyClassScale *)m->pclass != 0) {
                m->scale = r->scale * ((SceneMobyClassScale *)m->pclass)->unk_24;
            } else {
                m->scale = r->scale;
            }
            matrix_from_angles(mtx, &m->rotation.x);
            r++;
            copy_matrix_rows3(((u8 *)&m->matrix), mtx);
            ((void (*)(u8 *, s32, s32, s32, s32))moby_pack_render_fields)((u8 *)m, 0x303030, 0, 0, 0);
            m->armor_tint &= 0xFE;
            *(s32 *)&m->unk_38 = 0;
            m++;
        }
        D_U_001DA520 = (struct Moby *)((u8 *)D_U_001DA51C + (n << 8));
        if (transition_scene_flags_us & 8) {
            D_U_001DA520 = D_U_001DA520 + 1;
        }
        q = D_U_001DA520;
        D_U_001DA524 = q + extra;
        q->state = 0xFF;
        moby_pvar_block_count_us = extra * 2;
        D_U_001DA530 = mem;
        mem = (u8 *)moby_pvar_table_init(extra, (s32)(mem + extra * 0x80));
        {
            struct Moby *o = D_U_001DA520 + 1;
            for (i = 0; i < extra; i++) {
                o->state = 0xFE;
                o++;
            }
        }
        {
            SceneLoadState *g = &D_0016C580;
            SceneClassData *v;
            s32 k = moby_class_count_us;
            g->moby_class_id_index = k;
            k++;
            moby_class_count_us = k;
            D_U_002DDCB0[g->moby_class_id_index] = 0xFFFC0000;
            moby_class_ids_us[g->moby_class_id_index] = 0xD54;
            D_U_002DA7C0[g->moby_class_id_index] = v = D_U_00227600.unk_70;
            moby_class_slots_us[0xD54] = *(u8 *)&g->moby_class_id_index;
            if (v->metal_count != 0) {
                SceneClassPacket *pe = &v->unk_00[v->unk_07];
                u8 *d = pe->p + (pe->n << 4);
                ((unsigned long *)d)[-4] = special_texture_registers_us[0];
                *(unsigned long *)(d - 0x10) = special_texture_registers_us[2];
            }
        }
        if (moby_class_slots_us[0] != 0xFF) {
            if (D_001D4B60 != player_bolts.worn_armor) {
                armor_install(player_bolts.worn_armor);
                D_001D4B60 = player_bolts.worn_armor;
            }
            armor_attach((u8 *)D_U_002DA7C0[0], (u8 *)D_U_00227600.model);
            D_U_002DDCB0[0] = 0xFFFC0000;
        }
        if (transition_scene_flags_us & 8) {
            D_U_001D9C4C = D_U_001DA520 - 1;
            D_U_001D9C4C->state = 0xFD;
        }
    }
    if (transition_scene_flags_us & 8) {
        packet_buffer_size_us = packet_buffer_size_us - 0x60000;
        transition_scene_extra_bytes_us = h->unk_68;
    }
    mem += 0x400;
    D_U_00227600.unk_64 = (s32)mem;
    D_U_001DA640 = mem;
    mem += 0x20000;
    D_U_001DA648 = -1;
    D_U_001DA644 = 0;
    D_U_001DA64C = 0;
    zero_qwords(D_U_002FC6C0, 0x200);
    transition_sound_bank_count_us = h->unk_98;
    if (h->unk_94 != 0) {
        SceneFogSettings *f = (SceneFogSettings *)((u8 *)h + h->unk_94);
        struct RenderViewState *g = &render_view_state_us;
        s32 a, b, c;
        a = f->unk_00;
        g->unk_25C = a;
        b = f->unk_04;
        g->unk_260 = b;
        c = f->unk_08;
        g->unk_264 = c;
        g->unk_250 = f->red;
        g->unk_254 = f->green;
        g->unk_258 = f->blue;
        g->fog_near_dist = f->fog_near_dist;
        g->fog_far_dist = f->fog_far_dist;
        g->fog_near_int = f->fog_near_int;
        g->fog_far_int = f->fog_far_int;
        fog_color_r_us = *(u8 *)&g->unk_250;
        fog_color_g_us = *(u8 *)&g->unk_254;
        fog_color_b_us = *(u8 *)&g->unk_258;
        fog_near_distance_us = g->fog_near_dist;
        fog_far_distance_us = g->fog_far_dist;
        fog_near_intensity_us = g->fog_near_int;
        fog_far_intensity_us = g->fog_far_int;
        gfx_set_fill_color(a, b, c);
        D_U_00222950[0] = 0;
        fog_apply(0);
    }
    reset_draw_queues();
    D_U_00227600.unk_68 = (s32)mem;
    D_U_001DA710 = 983040.0f;
    D_U_001DA550 = 0x3C0;
    D_U_001DA650 = 0x7D0000;
}
/* localdecomp:end func_U_003BBCE8 */
