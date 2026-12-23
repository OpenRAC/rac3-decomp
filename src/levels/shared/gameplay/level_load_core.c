#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"

typedef struct {
    u8 pad0[0x30];
    s32 n;
    u8 pad1[0x18];
    s32 x4C;
    u8 pad2[0x8];
    s32 x58;
} CutsceneSubtitleState;
typedef struct { s32 v[83]; } Row004296B0;
typedef struct {
    u8 pad[37404];
    s32 base;
    u8 pad2[56];
    Row004296B0 rows[1];
} Big004296B0;
typedef struct {
    s32 v[83];
} CutsceneTocRow;
typedef struct {
    u8 pad[0x921C];
    s32 base;
    u8 pad2[8];
    CutsceneTocRow rows[1];
} CutsceneDiscToc;

typedef struct {
    u8 pad0[0x58];
    s32 x58;
    s16 x5C;
    u8 pad5E[0x68 - 0x5E];
    s32 x68;
} S_004294D0;

extern S_004294D0 playing_scene;

/* localdecomp:start func_L01_0042B4F8 */
#include "vu0.h"
typedef struct { s32 w[4]; } __attribute__((aligned(16))) Q_0042B4F8;
typedef int u128_0042B4F8 __attribute__((mode(TI)));
typedef struct { s32 off; u16 w; u16 h; s32 pad[2]; } LevelTextureEntry;
/* level file header: word fields named by their hex offset */
typedef struct {
    s32 w00, w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C;
    s32 w40, w44, w48, w4C, w50, w54, w58, w5C, w60, w64, w68, w6C, w70, w74, w78, w7C;
    s32 w80, w84, w88, w8C, w90, w94, w98, w9C, wA0, wA4, wA8, wAC, wB0, wB4, wB8;
} LevelCoreHeader;
/* loader state at `level_load_context` */
typedef struct {
    s32 w00, w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C;
    s32 w40, w44, w48, w4C, w50, w54, w58, w5C, w60, w64, w68, w6C, w70, w74, w78;
} LevelLoadContext;
typedef struct {
    u8 *p0;
    u8 pad4[2];
    u8 b6, b7;
    u8 pad8[4];
    u8 bC, bD;
    u8 padE[0x1A];
    u8 *p28;
    u8 pad2C[0x1C];
    s32 w48[1];
} LoadedMobyClass;
typedef struct { s16 off; s16 n; } SoundRemapSpan;
typedef struct { u8 pad0[0x1A]; s16 h1A; s32 i1C; } LevelSoundDefinition;

typedef struct {
    Q_0042B4F8 q;
    s16 f10, f12, f14;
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
extern unsigned long D_001D4BA8[];
extern u8 D_L01_001D6D10_sda[4];
__asm__(".extern D_L01_001D6D10_sda, 4");
extern unsigned long class_texture_gs_regs[];
extern s32 moby_class_slot_count;
extern s32 D_L01_00200670[];
extern LoadedMobyClass *moby_class_table[];
extern u8 moby_class_slots_l01[];
extern s16 moby_class_slot_ids[];
typedef struct { u8 pad0[0x32]; u8 b32; u8 pad33[0xD]; s16 h40; } G_0042B4F8;
extern G_0042B4F8 player_bolts;
extern s32 temp_moby_class_stack[];
extern s32 D_001D4B60;
extern s32 wrench_current_look[] __attribute__((section(".sdata")));
extern s32 tie_class_table[];
extern s32 shrub_classes[];
extern s32 D_L01_001DF984;
extern u128_0042B4F8 height_map_origin __attribute__((section(".sdata")));
extern u128_0042B4F8 D_L01_001DFED0 __attribute__((section(".sdata")));
extern u128_0042B4F8 D_L01_001DFEE0 __attribute__((section(".sdata")));
extern u128_0042B4F8 height_map_cell_size __attribute__((section(".sdata")));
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
extern void func_L01_004B32E8(void);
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
extern void hero_sequence_relocate(LoadedMobyClass *, s32);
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
extern void func_L01_004A35C0(void);
extern void moby_challenge_scale(u8 *);
extern void func_L01_003F1E98(s32);

/* base + offset + (index of the highest set bit of w) << 28; plzcw in retail */
static __inline__ s32 TexAddr_0042B4F8(s32 base, s32 off, u32 w) {
    return base + off + ((30 - plzcw_asm(w)) << 28);
}

/* Loads the level core: when fresh_load is set, unpacks the core data, sets up textures and
   collision, registers every moby, tie and shrub class and reads the other tables of the core
   header. It then loads the gameplay data and finishes level start-up. Always returns 0. */
s32 level_load_core(s32 fresh_load, s32 arg2) {
    LevelCoreHeader *header = (LevelCoreHeader *)level_load_context.w0C;
    u8 *header_bytes = (u8 *)header;
    s32 *boot = (s32 *)(&transition_load_started)[1]; /* D_001D4B50, as the word after `transition_load_started` (src/boot_elf/text/381250.c) */
    s32 base;
    s32 size, i, j, k, n, slot, t;
    LevelTextureEntry *tex;
    s32 *e;
    u8 *eb;
    if (fresh_load != 0) hud_load();
    base = level_load_context.w18;
    if (fresh_load != 0) {
        func_L01_004B32E8();
        level_chunk_current[0] = 0;
        copy_qwords(header, (void *)(boot[2] + (s32)boot), boot[3]);
        copy_memory_aligned(level_progress_flags_copy, &progress_flags[level_current], 16);
        textures_upload_to_gs((u8 *)(boot[4] + (s32)boot), header->w00, header->w84, (s32 *)(header_bytes + header->w04));
        flush_cache_syscall(0);
        size = wad_decompress(boot[0x12] + (s32)boot, base);
        level_load_context.w2C = base + header->w60;
        D_L01_001DFE90[0] = (unsigned long)((gs_buffer_addresses[13] + header->w90 * 4) >> 8) | ((unsigned long)2 << 14)
            | ((unsigned long)0x1B << 20) | ((unsigned long)7 << 26) | ((unsigned long)7 << 30)
            | ((unsigned long)1 << 34) | ((unsigned long)((gs_buffer_addresses[8] + header->w94) >> 8) << 37)
            | ((unsigned long)4 << 61);
        D_L01_001DFE90[1] = 0xFFA0000000E0ULL;
        D_L01_001DFE90[2] = 0x0040000400004000ULL;
        D_L01_001DFEA8[0] = (unsigned long)((gs_buffer_addresses[13] + header->w98 * 4) >> 8) | ((unsigned long)1 << 14)
            | ((unsigned long)0x1B << 20) | ((unsigned long)6 << 26) | ((unsigned long)6 << 30)
            | ((unsigned long)1 << 34) | ((unsigned long)((gs_buffer_addresses[8] + header->w9C) >> 8) << 37)
            | ((unsigned long)4 << 61);
        D_L01_001DFEA8[1] = 0xFFA0000000E0ULL;
        D_L01_001DFEA8[2] = 0x0040000400004000ULL;
        {
            LevelTextureEntry *tx = (LevelTextureEntry *)(header_bytes + header->w34);
            tfrag_texture_count_l01 = header->w30;
            for (t = 0; t < tfrag_texture_count_l01; t++)
                tfrag_texture_addresses_l01[t] = TexAddr_0042B4F8(level_load_context.w2C, tx[t].off, tx[t].w);
        }
        tex = (LevelTextureEntry *)(header_bytes + header->w3C);
        moby_texture_count_l01 = header->w38;
        for (t = 0; t < moby_texture_count_l01; t++)
            moby_texture_addresses_l01[t] = TexAddr_0042B4F8(level_load_context.w2C, tex[t].off, tex[t].w);
        gadget_buffer_area.q = ((Q_0042B4F8 *)tex)[header->w80];
        gadget_buffer_area.f10 = header->w80;
        {
            LevelTextureEntry *tx = (LevelTextureEntry *)(header_bytes + header->w44);
            tie_texture_count = header->w40;
            for (t = 0; t < tie_texture_count; t++)
                tie_texture_addresses_l01[t] = TexAddr_0042B4F8(level_load_context.w2C, tx[t].off, tx[t].w);
        }
        {
            LevelTextureEntry *tx = (LevelTextureEntry *)(header_bytes + header->w4C);
            shrub_texture_count = header->w48;
            for (t = 0; t < shrub_texture_count; t++)
                shrub_texture_addresses_l01[t] = TexAddr_0042B4F8(level_load_context.w2C, tx[t].off, tx[t].w);
        }
        level_load_context.w1C = base + header->w08;
        screen_tex_table_load(level_load_context.w1C, (s32)(header_bytes + header->w34));
        level_chunk_current[2] = level_load_context.w1C;
        if (header->w0C != 0) {
            level_load_context.w20 = base + header->w0C;
            level_occlusion_data = level_load_context.w20;
        } else {
            level_load_context.w20 = 0;
            level_occlusion_data = 0;
        }
        if (header->w10 != 0) {
            level_load_context.w24 = base + header->w10;
            sky_relocate(level_load_context.w24);
        } else {
            D_L01_001E0DF0 = 0;
            level_load_context.w24 = 0;
        }
        level_load_context.w28 = base + header->w14;
        collision_load(level_load_context.w28);
        level_chunk_current[1] = level_load_context.w28;
        eb = header_bytes + header->w1C;
        for (i = 0; i < header->w18; i++, eb += 0x20) {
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
                moby_class_register(addr, (s32)(header_bytes + header->w3C), (s32)(eb + 0x10), e[1]);
            }
        }
        level_load_context.w38 = (s32)moby_class_table[0];
        moby_class_size_report((s32 *)(header_bytes + header->w1C), header->w18, (s32 *)(header_bytes + header->w24));
        D_0016C580.i[0x1C / 4] = moby_class_slot_count++;
        D_L01_00200670[D_0016C580.i[0x1C / 4]] = 0xFFFC0000;
        moby_class_slot_ids[D_0016C580.i[0x1C / 4]] = 0xD54;
        moby_class_table[D_0016C580.i[0x1C / 4]] = (LoadedMobyClass *)level_load_context.w70;
        moby_class_slots_l01[0xD54] = D_0016C580.i[0x1C / 4];
        gadget_buffer_area.f12 = moby_class_slot_count++;
        temp_moby_class_stack[0] = 0;
        if (D_001D4B60 != player_bolts.h40) {
            armor_install(player_bolts.h40);
            D_001D4B60 = player_bolts.h40;
        }
        armor_attach((s32)moby_class_table[0], level_load_context.w78);
        D_L01_00200670[0] = 0xFFFC0000;
        {
        s32 slot = moby_class_slots_l01[0xD54];
        if (slot != 0xFF) {
            LoadedMobyClass *o = moby_class_table[slot];
            if (o->b6 != 0) {
                s32 *t = (s32 *)(o->p0 + o->b7 * 16);
                u8 *end = (u8 *)t[0] + t[1] * 16;
                *(unsigned long *)(end - 0x20) = D_L01_001DFEA8[0];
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
            armor_attach((s32)moby_class_table[wrench_current_look[1]], level_load_context.w74);
            D_L01_00200670[wrench_current_look[1]] = 0xFFFC0000;
        }
        {
            s16 *sp = (s16 *)(header_bytes + header->wAC);
            while (*sp >= 0) {
                { s32 s = moby_class_slots_l01[*sp]; if (s != 0xFF) D_L01_00200670[s] = 0xFFF00000; }
                sp++;
            }
        }
        e = (s32 *)(header_bytes + header->w78);
        for (k = 0; k < moby_class_table[0]->bC; k++, e++) {
            if (*e != 0) {
                moby_class_table[0]->w48[k] = base + *e;
                hero_sequence_relocate(moby_class_table[0], k);
            }
        }
        level_load_context.w44 = moby_class_table[0]->w48[0];
        eb = header_bytes + header->w24;
        for (i = 0; i < header->w20; i++, eb += 0x20)
            tie_class_register(base + *(s32 *)eb, (s32)(header_bytes + header->w44), (s32)(eb + 0x10), *(s32 *)(eb + 4));
        if (tie_class_table[0] != 0) level_load_context.w3C = tie_class_table[0];
        tie_class_report_stub((s32)(header_bytes + header->w24), header->w20);
        eb = header_bytes + header->w2C;
        for (i = 0; i < header->w28; i++, eb += 0x30)
            shrub_class_register(base + *(s32 *)eb, (s32)(header_bytes + header->w4C), (s32)(eb + 0x10), (s32)(eb + 0x20), *(s32 *)(eb + 4));
        if (shrub_classes[0] != 0) level_load_context.w40 = shrub_classes[0];
        level_load_context.w34 = base + header->w68;
        D_L01_001DF984 = level_load_context.w34;
        fx_textures_init((s32)(header_bytes + header->w5C), header->w58);
        if (header->wA4 != 0) {
            height_map_header_set(base + header->wA4);
        } else {
            height_map_cells = 0;
            qzero(&height_map_origin);
            qzero(&D_L01_001DFED0);
            qzero(&D_L01_001DFEE0);
            qzero(&height_map_cell_size);
        }
        if (header->wA8 != 0) D_L01_001DFB84 = base + header->wA8;
        else D_L01_001DFB84 = 0;
        if (header->wB0 != 0) D_L01_001DFB88 = base + header->wB0;
        else D_L01_001DFB88 = 0;
        if (header->wB8 != 0) D_L01_001DFB8C = base + header->wB8;
        else D_L01_001DFB8C = 0;
        if (header->wB4 != 0) {
            s32 *p = (s32 *)(base + header->wB4);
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
            s32 x1 = base + header->w64;
            s32 x2;
            level_load_context.w30 = x1;
            x2 = (s32)(header_bytes + header->w54);
            particle_textures_init((s32)(header_bytes + header->w6C), x1, x2, header->w50);
        }
        base = (base + size + 0x3F) & ~0x3FU;
        if (tfrag_total_veldin != level_chunk_current[6]) {
            s32 sz;
            level_chunk_current[4] = base;
            sz = header->w30 << 4;
            base += sz;
            copy_qwords((void *)level_chunk_current[4], header_bytes + header->w34, sz);
            level_chunk_current[5] = base;
            base = (base + level_chunk_current[6] * 2 + 0x7F) & ~0x3FU;
        }
        {
            SoundRemapSpan *ent = (SoundRemapSpan *)(header_bytes + header->w70);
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
                if (((LevelSoundDefinition *)sound_definition_table)[a3].h1A >= ent->n) {
                    ((LevelSoundDefinition *)sound_definition_table)[a3].h1A = -1;
                } else {
                    ((LevelSoundDefinition *)sound_definition_table)[a3].h1A = *(u16 *)(map + ((LevelSoundDefinition *)sound_definition_table)[a3].h1A * 4);
                }
                ((LevelSoundDefinition *)sound_definition_table)[a3].i1C = 0;
            }
            }
            {
            u8 *ob = header_bytes + header->w1C;
            ent++;
            for (m = 0; m < header->w18; ent++, ob += 0x20, m++) {
                s32 key = *(s32 *)(ob + 4);
                LoadedMobyClass *o;
                s32 n;
                slot = moby_class_slots_l01[key];
                if (moby_class_slot_ids[slot] != key) continue;
                /* rac2's span check (src/pal/levels/shared/L00_00305570-cc.c, the same loader), whose
                 * STUB_printf of the class id and the two counts is an empty (compiled-out) macro here */
                if ((ent->n != 0 || moby_class_table[slot]->bD != 0) && ent->n - 1 != moby_class_table[slot]->bD)
                    do { } while (0);
                map = blk + ent->off;
                n = *(s32 *)map;
                map += 4;
                for (j = 0; j < moby_class_table[slot]->bD; j++, map += 4) {
                    *(u16 *)(moby_class_table[slot]->p28 + j * 0x20 + 0x1A) = *(u16 *)map;
                    *(s32 *)(moby_class_table[slot]->p28 + j * 0x20 + 0x1C) = n + 1;
                }
            }
            }
        }
        base = (base + 0x3F) & ~0x3FU;
        level_load_context.w48 = base;
    }
    level_load_context.w68 = level_load_gameplay(fresh_load);
    if (fresh_load != 0) gadget_buffer_area.f14 = -1;
    if (level_chunk_current[3] != 0) {
        if (fresh_load != 0) tfrag_occlusion_remap();
        chunk_visibility_apply(level_chunk_current[0]);
    }
    if (arg2 != 0) checkpoint_restore();
    else func_L01_004A35C0();
    D_L01_001DFC20 = 0;
    if (player_bolts.b32 != 0) {
        u8 *p = moby_array;
        if (p != moby_array_end) {
            do {
                moby_challenge_scale(p);
                p += 0x100;
            } while (p != moby_array_end);
        }
    }
    D_L01_001E1078 = 0;
    func_L01_003F1E98(1);
    return 0;
}
/* localdecomp:end func_L01_0042B4F8 */

/* localdecomp:start func_L01_0042C1F8 */
typedef struct { u8 pad0[0x30]; s32 n; u8 pad34[0x68 - 0x34]; s32 x68; } CutsceneClassRead;
extern Big004296B0 disc_toc;
extern void disc_read_start(s32, s32, s32);
extern void fade_to_black(s32);
extern void disc_read_update(s32);

/* Reads the current cutscene's file named by words 10 and 11 of its table row (start sector and
   sector count) into the cutscene buffer and waits for it. Returns 1, or 0 when the cutscene has
   no such file. */
s32 cutscene_classes_read(void) {
    CutsceneClassRead *cutscene = (CutsceneClassRead *)&playing_scene;
    CutsceneDiscToc *toc = (CutsceneDiscToc *)&disc_toc;
    s32 buffer = cutscene->x68;
    s32 sector = toc->rows[cutscene->n].v[10];
    s32 sector_count = toc->rows[cutscene->n].v[11];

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
extern s32 temp_moby_class_stack[];

extern void flush_cache_syscall(s32);
extern s32 wad_decompress(s32, s32);
extern void memory_copy_quads_backward(s32, s32, s32);
extern void temp_moby_class_load(s32, s32, s32);

/* Unpacks the cutscene's class bundle, moves it to the end of its 0x8E000-byte area and loads
   each moby class listed in it, keeping the number added so they can be removed later. */
void cutscene_classes_load(void) {
    s32 size, spare, new_start, loaded_before;
    s32 *entry;
    s32 class_id, textures_offset, class_offset, textures;

    flush_cache_syscall(0);
    size = wad_decompress(playing_scene.x68, playing_scene.x58);
    flush_cache_syscall(0);
    spare = 0x8E000 - size;
    if (spare > 16) {
        new_start = playing_scene.x58 + spare;
        memory_copy_quads_backward(new_start, playing_scene.x58, size);
        playing_scene.x58 = new_start;
    }
    loaded_before = temp_moby_class_stack[0];
    entry = (s32 *)playing_scene.x58;
    while ((class_id = *entry++) >= 0) {
        textures_offset = *entry++;
        class_offset = *entry;
        entry += 2;
        textures = 0;
        if (textures_offset != 0) {
            textures = playing_scene.x58 + textures_offset;
        }
        temp_moby_class_load(class_id, playing_scene.x58 + class_offset, textures);
    }
    playing_scene.x5C = temp_moby_class_stack[0] - loaded_before;
}
/* localdecomp:end func_L01_0042C278 */

/* localdecomp:start func_L01_0042C370 */
extern S_004294D0 playing_scene;
typedef struct {
    u8 pad[92];
    s16 count;
} CutsceneClassCount;

extern void temp_moby_class_unload(void);

/* Removes every moby class that was loaded for the cutscene, newest first. */
void cutscene_classes_unload(void) {
    while (((CutsceneClassCount *)&playing_scene)[0].count > 0) {
        temp_moby_class_unload();
        ((CutsceneClassCount *)&playing_scene)[0].count--;
    }
}
/* localdecomp:end func_L01_0042C370 */

/* localdecomp:start func_L01_0042C3C0 */
extern Big004296B0 disc_toc;
extern void disc_read_start(s32, s32, s32);
extern void disc_read_update(s32);

/* Reads the current cutscene's file named by words 0 and 1 of its table row (start sector and
   sector count) to 0x8E000 past the start of the class buffer and waits for it. Returns 1 and
   remembers the address, or 0 when there is no such file. */
s32 cutscene_subtitles_read(void) {
    CutsceneSubtitleState *cutscene = (CutsceneSubtitleState *)&playing_scene;
    CutsceneDiscToc *toc = (CutsceneDiscToc *)&disc_toc;
    s32 buffer = cutscene->x58 + 0x8E000;
    s32 sector, sector_count;

    cutscene->x4C = 0;
    sector = toc->rows[cutscene->n].v[0];
    sector_count = toc->rows[cutscene->n].v[1];
    if (sector_count > 0) {
        disc_read_start(buffer, sector + toc->base, sector_count);
        disc_read_update(1);
        cutscene->x4C = buffer;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0042C3C0 */

/* localdecomp:start func_L01_0042C458 */
extern S_004294D0 playing_scene;
typedef struct {
    u8 pad[48];
    s32 n;
    u8 pad2[56];
    s32 h;
} CutsceneChunkCursor;
extern Big004296B0 disc_toc;
extern void disc_read_start(s32, s32, s32);
extern void disc_read_update(s32);
/* Starts reading chunk i of the current cutscene into the cutscene buffer without waiting; a
   chunk runs from sector offset i to offset i + 1 of the cutscene's table row. Always returns 1. */
s32 cutscene_chunk_read(s32 chunk) {
    CutsceneChunkCursor *cutscene = &(*(CutsceneChunkCursor *)&playing_scene);
    Big004296B0 *toc = &disc_toc;
    s32 buffer = cutscene->h;
    s32 sector = toc->rows[cutscene->n].v[chunk];
    s32 sector_count = toc->rows[cutscene->n].v[chunk + 1] - sector;
    if (sector_count > 0) {
        disc_read_start(buffer, sector + toc->base, sector_count);
        disc_read_update(0);
    }
    return 1;
}
/* localdecomp:end func_L01_0042C458 */
