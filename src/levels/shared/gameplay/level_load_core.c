#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_movie.h"
#include "structs/globals_gameplay.h"
#include "structs/cutscene.h"
#include "structs/moby.h"
#include "structs/level_file.h"

typedef struct {
    /* 0x000 */ s32 v[83];
} Row004296B0;
typedef struct {
    u8 pad[37404 + DISC_TOC_SHIFT];
    s32 base;
    u8 pad2[56];
    Row004296B0 rows[1];
} Big004296B0;
typedef struct {
    u8 pad[0x921C + DISC_TOC_SHIFT];
    s32 base;
    u8 pad2[8];
    Row004296B0 rows[1];
} CutsceneDiscToc;


extern CutscenePlayback playing_scene;

/* localdecomp:start func_L01_0042B4F8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 w[4];
} __attribute__((aligned(16))) Q_0042B4F8;
typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ u16 w;
    /* 0x06 */ u16 h;
    /* 0x08 */ s32 pad[2];
} LevelTextureEntry;
/* loader state at `level_load_context` */
typedef struct {
    s32 unk_00, unk_04, unk_08, header, unk_10, unk_14, unk_18, header2, unk_20, sky, header3, unk_2C, unk_30, unk_34, unk_38, unk_3C;
    s32 unk_40, unk_44, unk_48, unk_4C, unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C, unk_70, model, model2;
} LevelLoadContext;
typedef struct {
    /* 0x00 */ s16 off;
    /* 0x02 */ s16 n;
} SoundRemapSpan;
typedef struct {
    /* 0x00 */ u8 pad0[0x1A];
    /* 0x1A */ s16 map_index;
    /* 0x1C */ s32 unk_1C;
} LevelSoundDefinition;

typedef struct {
    Q_0042B4F8 q;
    s16 tex_index, unk_12, unk_14;
} P_0042B4F8;

extern LevelLoadContext level_load_context;
extern s32 transition_load_started;
extern s32 level_chunk_current[];
extern u8 level_progress_flags_copy[] __attribute__((section(".sdata")));
extern Q_0042B4F8 progress_flags[];
extern unsigned long D_L01_001DFE90[];
extern unsigned long D_L01_001DFEA8[];
extern s32 gs_buffer_addresses[];
extern s32 level_current;
extern s32 tfrag_texture_count_l01;
extern s32 moby_texture_count_l01;
extern s32 tie_texture_count;
extern s32 shrub_texture_count;
extern s32 tfrag_texture_addresses_l01[];
extern s32 moby_texture_addresses_l01[];
extern s32 tie_texture_addresses_l01[];
extern s32 shrub_texture_addresses_l01[];
extern P_0042B4F8 gadget_buffer_area;
/* g_hero_moby_default in rac2: read as its doubleword 0x38 and its word 0x1C, as rac2 does */
typedef union { s32 i[0x40]; unsigned long d[0x20]; } Hero_0042B4F8;
extern Hero_0042B4F8 D_0016C580;
extern u8 D_L01_001D6D10_sda[4];
__asm__(".extern D_L01_001D6D10_sda, 4");
extern unsigned long class_texture_gs_regs[];
extern s32 moby_class_slot_count;
extern s32 D_L01_00200670[];
extern struct MobyClass *moby_class_table[];
extern u8 moby_class_slots_l01[];
extern s16 moby_class_slot_ids[];
extern struct PlayerBolts player_bolts;
extern s32 temp_moby_class_stack[];
extern s32 D_001D4B60;
extern s32 wrench_current_look[] __attribute__((section(".sdata")));
extern s32 tie_class_table[];
extern s32 shrub_classes[];
extern s32 D_L01_001DF984;
extern vu0_q height_map_origin __attribute__((section(".sdata")));
extern vu0_q D_L01_001DFED0 __attribute__((section(".sdata")));
extern vu0_q D_L01_001DFEE0 __attribute__((section(".sdata")));
extern vu0_q height_map_cell_size __attribute__((section(".sdata")));
extern s32 height_map_cells;
extern s32 level_occlusion_data, D_L01_001DFB84, D_L01_001DFB88, D_L01_001DFB8C;
extern s32 ambient_grid_count, ambient_grid_table;
extern s32 tfrag_total_veldin;
extern s32 sound_definition_table, sound_definition_count;
extern s32 D_L01_001DFC20;
extern u8 *moby_array;
extern u8 *moby_array_end;
extern s32 D_L01_001E1078;
extern s32 D_L01_001E0DF0;

extern void hud_load(void);
extern void tie_matrices_reset(void);
extern void copy_qwords(void *, void *, s32);
extern void copy_memory_aligned(void *, void *, s32);
extern void textures_upload_to_gs(u8 *, s32, s32, s32 *);
extern void flush_cache_syscall(s32);
extern s32 wad_decompress(s32, s32);
extern void screen_tex_table_load(s32, s32);
extern void sky_relocate(s32);
extern void collision_load(s32);
extern void moby_class_register(s32, s32, s32, s32);
extern void moby_class_size_report(s32 *, s32, s32 *);
extern void armor_install(s32);
extern void armor_attach(s32, s32);
extern s32 item_9_level_tier(void);
extern void wrench_mesh_relocate(s32);
extern void hero_sequence_relocate(struct MobyClass *, s32);
extern void tie_class_register(s32, s32, s32, s32);
extern void tie_class_report_stub(s32, s32);
extern void shrub_class_register(s32, s32, s32, s32, s32);
extern void fx_textures_init(s32, s32);
extern void height_map_header_set(s32);
extern void particle_textures_init(s32, s32, s32, s32);
extern s32 level_load_gameplay(s32);
extern void tfrag_occlusion_remap(void);
extern void chunk_visibility_apply(s32);
extern void checkpoint_restore(void);
extern void mem_clear_work_areas(void);
extern void moby_challenge_scale(u8 *);
extern void mirror_mode_apply(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 class_id;
} LevelLoadCoreData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} LevelLoadCoreDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1A];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ s32 unk_1C;
} LevelLoadCoreUnk28Entry;

typedef struct {
    /* 0x00 */ u16 map_index;
    /* 0x02 */ u8 pad_02[0x2];
} LevelLoadCoreMapEntry;


/* base + offset + (index of the highest set bit of w) << 28; plzcw in retail */
static __inline__ s32 TexAddr_0042B4F8(s32 base, s32 off, u32 w) {
    return base + off + ((30 - plzcw_asm(w)) << 28);
}

/* Loads the level core: when fresh_load is set, unpacks the core data, sets up textures and
   collision, registers every moby, tie and shrub class and reads the other tables of the core
   header. It then loads the gameplay data and finishes level start-up. Always returns 0. */
s32 level_load_core(s32 fresh_load, s32 option) {
    struct LevelIndex *header = (struct LevelIndex *)level_load_context.header;
    u8 *header_bytes = (u8 *)header;
    struct TransitionLoadStarted *boot = (struct TransitionLoadStarted *)(&transition_load_started)[1]; /* D_001D4B50, as the word after `transition_load_started` (src/boot_elf/text/381250.c) */
    s32 base;
    s32 size, i, j, k, n, slot, t;
    LevelTextureEntry *tex;
    s32 *e;
    u8 *eb;
    if (fresh_load != 0) hud_load();
    base = level_load_context.unk_18;
    if (fresh_load != 0) {
        tie_matrices_reset();
        level_chunk_current[0] = 0;
        copy_qwords(header, (void *)(boot->unk_08 + (s32)boot), boot->unk_0C);
        copy_memory_aligned(level_progress_flags_copy, &progress_flags[level_current], 16);
        textures_upload_to_gs((u8 *)(boot->unk_10 + (s32)boot), header->num_images, header->num_indexed_images, (s32 *)(header_bytes + header->images));
        flush_cache_syscall(0);
        size = wad_decompress(boot->unk_48 + (s32)boot, base);
        level_load_context.unk_2C = base + header->texture_data;
        D_L01_001DFE90[0] = (unsigned long)((gs_buffer_addresses[13] + header->mirror_image * 4) >> 8) | ((unsigned long)2 << 14)
            | ((unsigned long)0x1B << 20) | ((unsigned long)7 << 26) | ((unsigned long)7 << 30)
            | ((unsigned long)1 << 34) | ((unsigned long)((gs_buffer_addresses[8] + header->mirror_palette) >> 8) << 37)
            | ((unsigned long)4 << 61);
        D_L01_001DFE90[1] = 0xFFA0000000E0ULL;
        D_L01_001DFE90[2] = 0x0040000400004000ULL;
        D_L01_001DFEA8[0] = (unsigned long)((gs_buffer_addresses[13] + header->mirror_2_image * 4) >> 8) | ((unsigned long)1 << 14)
            | ((unsigned long)0x1B << 20) | ((unsigned long)6 << 26) | ((unsigned long)6 << 30)
            | ((unsigned long)1 << 34) | ((unsigned long)((gs_buffer_addresses[8] + header->mirror_2_palette) >> 8) << 37)
            | ((unsigned long)4 << 61);
        D_L01_001DFEA8[1] = 0xFFA0000000E0ULL;
        D_L01_001DFEA8[2] = 0x0040000400004000ULL;
        {
            LevelTextureEntry *tx = (LevelTextureEntry *)(header_bytes + header->tfrag_textures);
            tfrag_texture_count_l01 = header->num_tfrag_textures;
            for (t = 0; t < tfrag_texture_count_l01; t++)
                tfrag_texture_addresses_l01[t] = TexAddr_0042B4F8(level_load_context.unk_2C, tx[t].off, tx[t].w);
        }
        tex = (LevelTextureEntry *)(header_bytes + header->moby_textures);
        moby_texture_count_l01 = header->num_moby_textures;
        for (t = 0; t < moby_texture_count_l01; t++)
            moby_texture_addresses_l01[t] = TexAddr_0042B4F8(level_load_context.unk_2C, tex[t].off, tex[t].w);
        gadget_buffer_area.q = ((Q_0042B4F8 *)tex)[header->gadget_texture_index];
        gadget_buffer_area.tex_index = header->gadget_texture_index;
        {
            LevelTextureEntry *tx = (LevelTextureEntry *)(header_bytes + header->tie_textures);
            tie_texture_count = header->num_tie_textures;
            for (t = 0; t < tie_texture_count; t++)
                tie_texture_addresses_l01[t] = TexAddr_0042B4F8(level_load_context.unk_2C, tx[t].off, tx[t].w);
        }
        {
            LevelTextureEntry *tx = (LevelTextureEntry *)(header_bytes + header->shrub_textures);
            shrub_texture_count = header->num_shrub_textures;
            for (t = 0; t < shrub_texture_count; t++)
                shrub_texture_addresses_l01[t] = TexAddr_0042B4F8(level_load_context.unk_2C, tx[t].off, tx[t].w);
        }
        level_load_context.header2 = base + header->tfrags;
        screen_tex_table_load(level_load_context.header2, (s32)(header_bytes + header->tfrag_textures));
        level_chunk_current[2] = level_load_context.header2;
        if (header->occlusion != 0) {
            level_load_context.unk_20 = base + header->occlusion;
            level_occlusion_data = level_load_context.unk_20;
        } else {
            level_load_context.unk_20 = 0;
            level_occlusion_data = 0;
        }
        if (header->sky != 0) {
            level_load_context.sky = base + header->sky;
            sky_relocate(level_load_context.sky);
        } else {
            D_L01_001E0DF0 = 0;
            level_load_context.sky = 0;
        }
        level_load_context.header3 = base + header->collision;
        collision_load(level_load_context.header3);
        level_chunk_current[1] = level_load_context.header3;
        eb = header_bytes + header->moby_class_rows;
        for (i = 0; i < header->num_moby_classes; i++, eb += 0x20) {
            s32 addr;
            e = (s32 *)eb;
            addr = 0;
            if (e[0] != 0) addr = base + e[0];
            if (e[2] != 0) {
                if (e[2] == 1) class_texture_gs_regs[0] = D_0016C580.d[0x38 / 8];
                else class_texture_gs_regs[0] = ((unsigned long *)wrench_current_look)[3]; /* D_001D4BA8: the .sdata block's +0x18 doubleword, symbol+offset (out of delay slots, lui/ld) */
                class_texture_gs_regs[1] = 0xFFA0000000E0ULL;
                class_texture_gs_regs[2] = 0x0040000400004000ULL;
                moby_class_register(addr, 0, (s32)D_L01_001D6D10_sda, e[1]);
                D_L01_00200670[moby_class_slot_count - 1] = 0xFFFC0000;
            } else {
                moby_class_register(addr, (s32)(header_bytes + header->moby_textures), (s32)(eb + 0x10), e[1]);
            }
        }
        level_load_context.unk_38 = (s32)moby_class_table[0];
        moby_class_size_report((s32 *)(header_bytes + header->moby_class_rows), header->num_moby_classes, (s32 *)(header_bytes + header->tie_class_rows));
        D_0016C580.i[0x1C / 4] = moby_class_slot_count++;
        D_L01_00200670[D_0016C580.i[0x1C / 4]] = 0xFFFC0000;
        moby_class_slot_ids[D_0016C580.i[0x1C / 4]] = 0xD54;
        moby_class_table[D_0016C580.i[0x1C / 4]] = (struct MobyClass *)level_load_context.unk_70;
        moby_class_slots_l01[0xD54] = D_0016C580.i[0x1C / 4];
        gadget_buffer_area.unk_12 = moby_class_slot_count++;
        temp_moby_class_stack[0] = 0;
        if (D_001D4B60 != player_bolts.worn_armor) {
            armor_install(player_bolts.worn_armor);
            D_001D4B60 = player_bolts.worn_armor;
        }
        armor_attach((s32)moby_class_table[0], level_load_context.model2);
        D_L01_00200670[0] = 0xFFFC0000;
        {
        s32 slot = moby_class_slots_l01[0xD54];
        if (slot != 0xFF) {
            struct MobyClass *o = moby_class_table[slot];
            if (o->metal_count != 0) {
                s32 *t = (s32 *)(o->packets + o->metal_start * 16);
                u8 *end = (u8 *)t[0] + t[1] * 16;
                ((unsigned long *)end)[-4] = D_L01_001DFEA8[0];
                *(unsigned long *)(end - 0x10) = D_L01_001DFEA8[2];
            }
        }
        }
        {
            s32 id = item_9_level_tier();
            if (wrench_current_look[0] != id) wrench_mesh_relocate(id);
        }
        wrench_current_look[1] = moby_class_slots_l01[0x47];
        if (wrench_current_look[1] != 0xFF) {
            armor_attach((s32)moby_class_table[wrench_current_look[1]], level_load_context.model);
            D_L01_00200670[wrench_current_look[1]] = 0xFFFC0000;
        }
        {
            s16 *sp = (s16 *)(header_bytes + header->flagged_classes);
            while (*sp >= 0) {
                { s32 s = moby_class_slots_l01[*sp]; if (s != 0xFF) D_L01_00200670[s] = 0xFFF00000; }
                sp++;
            }
        }
        e = (s32 *)(header_bytes + header->hero_sequences);
        for (k = 0; k < moby_class_table[0]->seq_count; k++, e++) {
            if (*e != 0) {
                moby_class_table[0]->sequences[k] = base + *e;
                hero_sequence_relocate(moby_class_table[0], k);
            }
        }
        level_load_context.unk_44 = moby_class_table[0]->sequences[0];
        eb = header_bytes + header->tie_class_rows;
        for (i = 0; i < header->num_tie_classes; i++, eb += 0x20)
            tie_class_register(base + *(s32 *)eb, (s32)(header_bytes + header->tie_textures), (s32)(eb + 0x10), ((LevelLoadCoreData *)eb)->class_id);
        if (tie_class_table[0] != 0) level_load_context.unk_3C = tie_class_table[0];
        tie_class_report_stub((s32)(header_bytes + header->tie_class_rows), header->num_tie_classes);
        eb = header_bytes + header->shrub_class_rows;
        for (i = 0; i < header->num_shrub_classes; i++, eb += 0x30)
            shrub_class_register(base + *(s32 *)eb, (s32)(header_bytes + header->shrub_textures), (s32)(eb + 0x10), (s32)(eb + 0x20), ((LevelLoadCoreData *)eb)->class_id);
        if (shrub_classes[0] != 0) level_load_context.unk_40 = shrub_classes[0];
        level_load_context.unk_34 = base + header->effect_texture_data;
        D_L01_001DF984 = level_load_context.unk_34;
        fx_textures_init((s32)(header_bytes + header->effect_textures), header->num_effect_textures);
        if (header->height_map != 0) {
            height_map_header_set(base + header->height_map);
        } else {
            height_map_cells = 0;
            qzero(&height_map_origin);
            qzero(&D_L01_001DFED0);
            qzero(&D_L01_001DFEE0);
            qzero(&height_map_cell_size);
        }
        if (header->unk_A8 != 0) D_L01_001DFB84 = base + header->unk_A8;
        else D_L01_001DFB84 = 0;
        if (header->unk_B0 != 0) D_L01_001DFB88 = base + header->unk_B0;
        else D_L01_001DFB88 = 0;
        if (header->unk_B8 != 0) D_L01_001DFB8C = base + header->unk_B8;
        else D_L01_001DFB8C = 0;
        if (header->sound_volume_grids != 0) {
            s32 *p = (s32 *)(base + header->sound_volume_grids);
            Q_0042B4F8 *q = (Q_0042B4F8 *)(p + 2);
            s32 cnt = p[0];
            s32 data, c;
            ambient_grid_count = cnt;
            data = (s32)p + p[1];
            ambient_grid_table = (s32)q;
            for (c = 0; c < cnt; c++) q[c].w[1] += data;
        } else {
            ambient_grid_table = 0;
        }
        {
            /* x1/x2 as in rac2's LoadLevelArchiveResources_pal */
            s32 x1 = base + header->particle_texture_data;
            s32 x2;
            level_load_context.unk_30 = x1;
            x2 = (s32)(header_bytes + header->particle_textures);
            particle_textures_init((s32)(header_bytes + header->particle_definitions), x1, x2, header->num_particle_textures);
        }
        base = (base + size + 0x3F) & ~0x3FU;
        if (tfrag_total_veldin != level_chunk_current[6]) {
            s32 sz;
            level_chunk_current[4] = base;
            sz = header->num_tfrag_textures << 4;
            base += sz;
            copy_qwords((void *)level_chunk_current[4], header_bytes + header->tfrag_textures, sz);
            level_chunk_current[5] = base;
            base = (base + level_chunk_current[6] * 2 + 0x7F) & ~0x3FU;
        }
        {
            SoundRemapSpan *ent = (SoundRemapSpan *)(header_bytes + header->sounds);
            u8 *blk = (u8 *)ent;
            u8 *map;
            u8 *r;
            s32 m;
            sound_definition_count = ent->n;
            sound_definition_table = base;
            n = ent->n << 5;
            copy_memory_aligned((void *)base, blk + ent->off, n);
            ent++;
            base += n;
            map = blk + ent->off;
            {
            s32 a3;
            for (a3 = 0; a3 < sound_definition_count; a3++) {
                if (((LevelSoundDefinition *)sound_definition_table)[a3].map_index >= ent->n) {
                    ((LevelSoundDefinition *)sound_definition_table)[a3].map_index = -1;
                } else {
                    ((LevelSoundDefinition *)sound_definition_table)[a3].map_index = ((LevelLoadCoreMapEntry *)map)[((LevelSoundDefinition *)sound_definition_table)[a3].map_index].map_index;
                }
                ((LevelSoundDefinition *)sound_definition_table)[a3].unk_1C = 0;
            }
            }
            {
            u8 *ob = header_bytes + header->moby_class_rows;
            ent++;
            for (m = 0; m < header->num_moby_classes; ent++, ob += 0x20, m++) {
                s32 key = ((LevelLoadCoreDataView *)ob)->unk_04;
                struct MobyClass *o;
                s32 n;
                slot = moby_class_slots_l01[key];
                if (moby_class_slot_ids[slot] != key) continue;
                /* rac2's span check (src/pal/levels/shared/L00_00305570-cc.c, the same loader), whose
                 * STUB_printf of the class id and the two counts is an empty (compiled-out) macro here */
                if ((ent->n != 0 || moby_class_table[slot]->sound_count != 0) && ent->n - 1 != moby_class_table[slot]->sound_count)
                    do { } while (0);
                map = blk + ent->off;
                n = *(s32 *)map;
                map += 4;
                for (j = 0; j < moby_class_table[slot]->sound_count; j++, map += 4) {
                    ((LevelLoadCoreUnk28Entry *)moby_class_table[slot]->sounds)[j].unk_1A = *(u16 *)map;
                    ((LevelLoadCoreUnk28Entry *)moby_class_table[slot]->sounds)[j].unk_1C = n + 1;
                }
            }
            }
        }
        base = (base + 0x3F) & ~0x3FU;
        level_load_context.unk_48 = base;
    }
    level_load_context.unk_68 = level_load_gameplay(fresh_load);
    if (fresh_load != 0) gadget_buffer_area.unk_14 = -1;
    if (level_chunk_current[3] != 0) {
        if (fresh_load != 0) tfrag_occlusion_remap();
        chunk_visibility_apply(level_chunk_current[0]);
    }
    if (option != 0) checkpoint_restore();
    else mem_clear_work_areas();
    D_L01_001DFC20 = 0;
    if (player_bolts.count2 != 0) {
        u8 *p = moby_array;
        if (p != moby_array_end) {
            do {
                moby_challenge_scale(p);
                p += 0x100;
            } while (p != moby_array_end);
        }
    }
    D_L01_001E1078 = 0;
    mirror_mode_apply(1);
    return 0;
}
/* localdecomp:end func_L01_0042B4F8 */

/* localdecomp:start func_L01_0042C1F8 */
extern Big004296B0 disc_toc;
extern void disc_read_start(s32, s32, s32);
extern void fade_to_black(s32);
extern void disc_read_update(s32);

/* Reads the current cutscene's file named by words 10 and 11 of its table row (start sector and
   sector count) into the cutscene buffer and waits for it. Returns 1, or 0 when the cutscene has
   no such file. */
s32 cutscene_classes_read(void) {
    CutscenePlayback *cutscene = (CutscenePlayback *)&playing_scene;
    CutsceneDiscToc *toc = (CutsceneDiscToc *)&disc_toc;
    s32 buffer = cutscene->chunk_data;
    s32 sector = toc->rows[cutscene->slot].v[10];
    s32 sector_count = toc->rows[cutscene->slot].v[11];

    if (sector_count > 0) {
        disc_read_start(buffer, sector + toc->base, sector_count);
        fade_to_black(2);
        disc_read_update(1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0042C1F8 */

/* localdecomp:start func_L01_0042C278 */

extern void memory_copy_quads_backward(s32, s32, s32);
extern void temp_moby_class_load(s32, s32, s32);

/* Unpacks the cutscene's class bundle, moves it to the end of its 0x8E000-byte area and loads
   each moby class listed in it, keeping the number added so they can be removed later. */
void cutscene_classes_load(void) {
    s32 size, spare, new_start, loaded_before;
    s32 *entry;
    s32 class_id, textures_offset, class_offset, textures;

    flush_cache_syscall(0);
    size = wad_decompress(playing_scene.chunk_data, playing_scene.effect_buffer);
    flush_cache_syscall(0);
    spare = 0x8E000 - size;
    if (spare > 16) {
        new_start = playing_scene.effect_buffer + spare;
        memory_copy_quads_backward(new_start, playing_scene.effect_buffer, size);
        playing_scene.effect_buffer = new_start;
    }
    loaded_before = temp_moby_class_stack[0];
    entry = (s32 *)playing_scene.effect_buffer;
    while ((class_id = *entry++) >= 0) {
        textures_offset = *entry++;
        class_offset = *entry;
        entry += 2;
        textures = 0;
        if (textures_offset != 0) {
            textures = playing_scene.effect_buffer + textures_offset;
        }
        temp_moby_class_load(class_id, playing_scene.effect_buffer + class_offset, textures);
    }
    playing_scene.class_count = temp_moby_class_stack[0] - loaded_before;
}
/* localdecomp:end func_L01_0042C278 */

/* localdecomp:start func_L01_0042C370 */

extern void temp_moby_class_unload(void);

/* Removes every moby class that was loaded for the cutscene, newest first. */
void cutscene_classes_unload(void) {
    while (((CutscenePlayback *)&playing_scene)->class_count > 0) {
        temp_moby_class_unload();
        ((CutscenePlayback *)&playing_scene)->class_count--;
    }
}
/* localdecomp:end func_L01_0042C370 */

/* localdecomp:start func_L01_0042C3C0 */

/* Reads the current cutscene's file named by words 0 and 1 of its table row (start sector and
   sector count) to 0x8E000 past the start of the class buffer and waits for it. Returns 1 and
   remembers the address, or 0 when there is no such file. */
s32 cutscene_subtitles_read(void) {
    CutscenePlayback *cutscene = (CutscenePlayback *)&playing_scene;
    CutsceneDiscToc *toc = (CutsceneDiscToc *)&disc_toc;
    s32 buffer = cutscene->effect_buffer + 0x8E000;
    s32 sector, sector_count;

    *(s32 *)&cutscene->subtitles = 0;
    sector = toc->rows[cutscene->slot].v[0];
    sector_count = toc->rows[cutscene->slot].v[1];
    if (sector_count > 0) {
        disc_read_start(buffer, sector + toc->base, sector_count);
        disc_read_update(1);
        *(s32 *)&cutscene->subtitles = buffer;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0042C3C0 */

/* localdecomp:start func_L01_0042C458 */
/* Starts reading chunk i of the current cutscene into the cutscene buffer without waiting; a
   chunk runs from sector offset i to offset i + 1 of the cutscene's table row. Always returns 1. */
s32 cutscene_chunk_read(s32 chunk) {
    CutscenePlayback *cutscene = &(*(CutscenePlayback *)&playing_scene);
    Big004296B0 *toc = &disc_toc;
    s32 buffer = cutscene->chunk_packed;
    s32 sector = toc->rows[cutscene->slot].v[chunk];
    s32 sector_count = toc->rows[cutscene->slot].v[chunk + 1] - sector;
    if (sector_count > 0) {
        disc_read_start(buffer, sector + toc->base, sector_count);
        disc_read_update(0);
    }
    return 1;
}
/* localdecomp:end func_L01_0042C458 */
