#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005A4058 */
typedef struct {
    u8 pad0[0x79A4];
    s32 f79A4;
    u8 pad79A8[0x79B0 - 0x79A8];
    s32 f79B0;
    s32 f79B4;
    u8 pad79B8[0x79C0 - 0x79B8];
    s32 f79C0;
    s32 f79C4;
} DiscTocLevelArchives;

extern DiscTocLevelArchives disc_toc_mp;
extern u32 sound_bank_handles_mp[];
extern u32 sound_bank_handle_second_mp[];
typedef struct {
    s32 stage;
    s32 busy;
    s32 archive0;
    s32 archive1;
} LevelArchiveLoadState;

extern LevelArchiveLoadState level_load_state_mp __attribute__((section(".sdata")));
extern s32 level_read_polls_mp;
extern s32 level_read_retry_mp;
extern s32 disc_read_mode_mp;
extern s32 D_L39_0025F6EC[];

extern void func_L39_00194670(void);
extern s32 func_L39_00193590(void);
extern s32 func_L39_00194A38(s32);
extern s32 func_L39_00194AF8(void);
extern s32 mp_sce_cd_get_error(void);
extern void func_L39_00193B50(void);
extern s32 disc_read_menu_mp(s32, s32, s32);
extern void sound_reserve_menu_reverb(void);
extern void sound_bank_load_first_mp(void);
extern void sound_bank_load_entry_mp(s32);

/* from rac2-decomp's func_00293A60 */
s32 func_L39_005A4058(void) {
    /* Advances the background load of the level's two archives by one step: reads both from disc
       into buffers, then waits for the follow-up sound and data work. Returns 1 when everything
       is done, otherwise 0; a disc error or a stalled drive steps back to repeat the read. */
    func_L39_00194670();
    func_L39_00193590();
    if (func_L39_00194A38(1) != 0) {
        level_read_polls_mp++;
        if (disc_read_mode_mp != 1) {
            return 0;
        }
        if (level_read_polls_mp < 0x2D1) {
            return 0;
        }
        level_read_retry_mp = disc_read_mode_mp;
        disc_read_mode_mp = 0;
        if (level_load_state_mp.stage < 3) {
            level_load_state_mp.stage--;
        }
        func_L39_00194AF8();
        return 0;
    }
    if (mp_sce_cd_get_error() != 0 && level_read_retry_mp == 0) {
        level_read_retry_mp = 1;
        disc_read_mode_mp = 0;
        if (level_load_state_mp.stage < 3) {
            level_load_state_mp.stage--;
        }
    }
    switch (level_load_state_mp.stage) {
    case 0: {
        u32 bytes;

        bytes = ((disc_toc_mp.f79C4 << 11) + 4095) & 0xFFFFF000;
        level_load_state_mp.archive1 = D_L39_0025F6EC[0] - bytes;
        bytes = ((disc_toc_mp.f79B4 << 11) + 4095) & 0xFFFFF000;
        level_load_state_mp.archive0 = level_load_state_mp.archive1 - bytes;
        disc_read_menu_mp(level_load_state_mp.archive0, disc_toc_mp.f79B0 + disc_toc_mp.f79A4, disc_toc_mp.f79B4);
        level_load_state_mp.stage++;
        break;
    }
    case 1:
        disc_read_menu_mp(level_load_state_mp.archive1, disc_toc_mp.f79C0 + disc_toc_mp.f79A4, disc_toc_mp.f79C4);
        level_load_state_mp.stage++;
        break;
    case 2:
        if (level_load_state_mp.busy != 0) {
            return 0;
        }
        sound_reserve_menu_reverb();
        sound_bank_load_first_mp();
        level_load_state_mp.stage++;
        break;
    case 3:
        func_L39_00193590();
        if (sound_bank_handles_mp[0] != 0xFFFFFFFF) {
            level_load_state_mp.stage++;
        }
        break;
    case 4:
        sound_bank_load_entry_mp(0);
        level_load_state_mp.stage++;
        break;
    case 5:
        func_L39_00193590();
        if (sound_bank_handle_second_mp[0] != 0xFFFFFFFF) {
            func_L39_00193B50();
            return 1;
        }
        break;
    }
    return 0;
}
/* localdecomp:end func_L39_005A4058 */

/* localdecomp:start func_L39_005A4290 */
#include "vu0.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { unsigned char b[0x400]; short h[0x200]; unsigned short uh[0x200]; int i[0x100];
                char *p[0x100]; unsigned long d[0x80]; TI128 q[0x40]; } Blk;
typedef struct { int i[0x40]; } Hdr;
typedef struct { unsigned char pad0[0x1A]; short h1A; int i1C; } Slot32;
typedef struct {
    unsigned char pad0[0xD];
    unsigned char bD;
    unsigned char padE[0x28 - 0xE];
    Slot32 *slots;
} Bank;
typedef struct { int offset; unsigned short kind; unsigned short pad6; int pad8[2]; } TexRef;
typedef struct { short off; short count; } Span;
typedef struct { int a; int off; int c; int d; } RelEnt;
typedef struct { int count; int reloff; RelEnt e[1]; } RelTab;


extern Blk memory_slots_mp;
extern Blk level_chunk_current;
extern int current_level_mp;
extern unsigned char level_progress_flags_copy[] __attribute__((section(".sdata")));
extern unsigned char progress_flags_mp[];
extern int vram_layout_mp[];
extern unsigned long texture_preset_regs_mp[3];
extern unsigned long texture_preset_regs_alt_mp[3];
extern int tfrag_texture_addresses_mp[];
extern int moby_texture_addresses_mp[];
extern int tie_texture_addresses_mp[];
extern int shrub_texture_addresses_mp[];
extern int tfrag_texture_count_mp;
extern int moby_texture_count_mp;
extern int tie_texture_count;
extern int shrub_texture_count;
extern int level_occlusion_data;
extern int sky_data_mp;
extern Bank *mp_moby_class_headers[];
extern int D_L39_00293A60[];
extern unsigned char mp_moby_class_slot_by_id[];
extern int D_L39_00275030[];
extern short moby_interface_class_id_by_type[];
extern int tie_classes_mp[];
extern int shrub_classes[];
extern int texture_data_base_mp;
extern int D_L39_0024BE60;
extern TI128 D_L39_0024BE20 __attribute__((section(".sdata"))), D_L39_0024BE30 __attribute__((section(".sdata"))), D_L39_0024BE40 __attribute__((section(".sdata"))), D_L39_0024BE50 __attribute__((section(".sdata")));
extern int D_L39_0024BB84;
extern int D_L39_0024BB88;
extern int D_L39_0024BB8C;
extern int sound_volume_grid_count_mp;
extern RelEnt *sound_volume_grids_mp;
extern int tfrag_record_count_mp;
extern Slot32 *mp_level_sound_defs;
extern int mp_level_sound_def_count;
extern int D_L39_0024BC20;
extern int display_list_size_max_mp;
extern int level_data_load(int);
extern int log2dim_5A4290(int);
extern void hud_load_mp(void);
extern void func_L01_004B32E8(void);
extern void copy_qwords(void *, void *, int);
extern void copy_memory_aligned(void *, void *, int);
extern void func_L39_0059FC80(void *, int, int, void *);
extern void mp_flush_cache(int);
extern int wad_decompress(void *, void *);
extern void tfrag_data_prepare_mp(void *, void *);
extern void sky_relocate(void *);
extern void collision_load(void *);
extern void moby_class_register(void *, void *, void *, int);
extern void moby_class_size_report(void *, int, void *);
extern void checksum_regions_init_mp(void);
extern void tie_class_prepare_mp(void *, void *, void *, int);
extern void camera_flythrough_check(void *, int);
extern void shrub_class_prepare_mp(void *, void *, void *, void *, int);
extern void fx_textures_init(void *, int);
extern void height_map_header_set(void *);
extern void particle_textures_init(void *, void *, void *, int);
extern int level_data_load(int);
extern void tfrag_occlusion_remap(void);
extern void chunk_visibility_apply(int);
extern void func_L01_003F1E98(int);

/* Sets up the level from its loaded archive. When load is non-zero it unpacks the header,
   textures, collision, moby, tie and shrub classes and animation slots; it then loads the level
   data image. resume is not used. Returns 0. */
int level_load_resources(int load, int resume)
{
    Hdr *header = (Hdr *)memory_slots_mp.p[0xC / 4];
    int *file_table = (int *)level_load_state_mp.archive0;
    char *dest;
    char *end;
    int unpacked_size;
    int i;
    int c1, c2, c3, c4;
    int tex_base_x;
    int tex_base_y;
    char *e;
    TexRef *t1, *tex, *t3, *t4;
    char *tab;
    Span *span;
    unsigned short *class_ids;
    char *q2, *q;
    int slot_index, class_index, k, j;

    if (load)
        hud_load_mp();
    dest = memory_slots_mp.p[0x18 / 4];
    if (load) {
        func_L01_004B32E8();
        level_chunk_current.i[0] = 0;
        copy_qwords(header, (char *)(file_table[2] + (int)file_table), file_table[3]);
        copy_memory_aligned(level_progress_flags_copy, progress_flags_mp + current_level_mp * 16, 16);
        func_L39_0059FC80((char *)(file_table[4] + (int)file_table), header->i[0], header->i[0x84 / 4], (char *)header + header->i[1]);
        mp_flush_cache(0);
        unpacked_size = wad_decompress((char *)(file_table[0x12] + (int)file_table), dest);
        memory_slots_mp.p[0x2C / 4] = dest + header->i[0x60 / 4];
        tex_base_x = vram_layout_mp[0x20 / 4];
        tex_base_y = vram_layout_mp[0x34 / 4];
        texture_preset_regs_mp[0] = (int)((tex_base_y + header->i[0x90 / 4] * 4) >> 8) | 0x1DB08000 | ((long)0xB800 << 19) |
            ((long)((tex_base_x + header->i[0x94 / 4]) >> 8) << 37) | 0x8000000000000000L;
        texture_preset_regs_mp[1] = 0xFFA0000000E0UL;
        texture_preset_regs_mp[2] = 0x40000400004000UL;
        texture_preset_regs_alt_mp[0] = (int)((tex_base_y + header->i[0x98 / 4] * 4) >> 8) | 0x19B04000 | ((long)0xB000 << 19) |
            ((long)((tex_base_x + header->i[0x9C / 4]) >> 8) << 37) | 0x8000000000000000L;
        texture_preset_regs_alt_mp[1] = 0xFFA0000000E0UL;
        texture_preset_regs_alt_mp[2] = 0x40000400004000UL;

        t1 = (TexRef *)((char *)header + header->i[0x34 / 4]);
        tfrag_texture_count_mp = header->i[0x30 / 4];
        for (c1 = 0; c1 < tfrag_texture_count_mp; c1++)
            tfrag_texture_addresses_mp[c1] = memory_slots_mp.i[0x2C / 4] + t1[c1].offset + ((30 - plzcw_asm(t1[c1].kind)) << 28);
        tex = (TexRef *)((char *)header + header->i[0x3C / 4]);
        moby_texture_count_mp = header->i[0x38 / 4];
        for (c2 = 0; c2 < moby_texture_count_mp; c2++) {
            int value = memory_slots_mp.i[0x2C / 4] + tex[c2].offset + ((30 - plzcw_asm(tex[c2].kind)) << 28);
            moby_texture_addresses_mp[c2] = value;
        }
        t3 = (TexRef *)((char *)header + header->i[0x44 / 4]);
        tie_texture_count = header->i[0x40 / 4];
        for (c3 = 0; c3 < tie_texture_count; c3++) {
            int value = memory_slots_mp.i[0x2C / 4] + t3[c3].offset + ((30 - plzcw_asm(t3[c3].kind)) << 28);
            tie_texture_addresses_mp[c3] = value;
        }
        t4 = (TexRef *)((char *)header + header->i[0x4C / 4]);
        shrub_texture_count = header->i[0x48 / 4];
        for (c4 = 0; c4 < shrub_texture_count; c4++) {
            int value = memory_slots_mp.i[0x2C / 4] + t4[c4].offset + ((30 - plzcw_asm(t4[c4].kind)) << 28);
            shrub_texture_addresses_mp[c4] = value;
        }
        memory_slots_mp.p[0x1C / 4] = dest + header->i[0x8 / 4];
        tfrag_data_prepare_mp(memory_slots_mp.p[0x1C / 4], (char *)header + header->i[0x34 / 4]);
        level_chunk_current.p[0x8 / 4] = memory_slots_mp.p[0x1C / 4];
        if (header->i[0xC / 4] != 0) {
            char *p = dest + header->i[0xC / 4];
            memory_slots_mp.p[0x20 / 4] = p;
            level_occlusion_data = (int)p;
        } else {
            memory_slots_mp.p[0x20 / 4] = 0;
            level_occlusion_data = 0;
        }
        if (header->i[0x10 / 4] != 0) {
            char *p = dest + header->i[0x10 / 4];
            memory_slots_mp.p[0x24 / 4] = p;
            sky_relocate(p);
        } else {
            sky_data_mp = 0;
            memory_slots_mp.p[0x24 / 4] = 0;
        }
        {
            char *p = dest + header->i[0x14 / 4];
            memory_slots_mp.p[0x28 / 4] = p;
            collision_load(p);
        }
        level_chunk_current.p[0x4 / 4] = memory_slots_mp.p[0x28 / 4];
        for (i = 0, q2 = (char *)header + header->i[0x1C / 4]; i < header->i[0x18 / 4]; i++, q2 += 0x20) {
            char *p = *(int *)q2 != 0 ? dest + *(int *)q2 : 0;
            moby_class_register(p, (char *)header + header->i[0x3C / 4], q2 + 0x10, *(int *)(q2 + 4));
        }
        memory_slots_mp.p[0x38 / 4] = (char *)mp_moby_class_headers[0];
        moby_class_size_report((char *)header + header->i[0x1C / 4], header->i[0x18 / 4], (char *)header + header->i[0x24 / 4]);
        checksum_regions_init_mp();
        D_L39_00293A60[0] = 0;
        class_ids = (unsigned short *)((char *)header + header->i[0xAC / 4]);
        while ((short)*class_ids >= 0) {
            int slot = mp_moby_class_slot_by_id[(short)*class_ids];
            if (slot != 0xFF)
                D_L39_00275030[slot] = 0xFFF00000;
            class_ids++;
        }
        for (i = 0, q2 = (char *)header + header->i[0x24 / 4]; i < header->i[0x20 / 4]; i++, q2 += 0x20)
            tie_class_prepare_mp(dest + *(int *)q2, (char *)header + header->i[0x44 / 4], q2 + 0x10, *(int *)(q2 + 4));
        if (tie_classes_mp[0] != 0)
            memory_slots_mp.i[0x3C / 4] = tie_classes_mp[0];
        camera_flythrough_check((char *)header + header->i[0x24 / 4], header->i[0x20 / 4]);
        for (i = 0, q2 = (char *)header + header->i[0x2C / 4]; i < header->i[0x28 / 4]; i++, q2 += 0x30)
            shrub_class_prepare_mp(dest + *(int *)q2, (char *)header + header->i[0x4C / 4], q2 + 0x10, q2 + 0x20, *(int *)(q2 + 4));
        if (shrub_classes[0] != 0)
            memory_slots_mp.i[0x40 / 4] = shrub_classes[0];
        {
            char *p = dest + header->i[0x68 / 4];
            memory_slots_mp.p[0x34 / 4] = p;
            texture_data_base_mp = (int)p;
        }
        fx_textures_init((char *)header + header->i[0x5C / 4], header->i[0x58 / 4]);
        if (header->i[0xA4 / 4] != 0) {
            height_map_header_set(dest + header->i[0xA4 / 4]);
        } else {
            D_L39_0024BE60 = 0;
            qzero(&D_L39_0024BE20);
            qzero(&D_L39_0024BE30);
            qzero(&D_L39_0024BE40);
            qzero(&D_L39_0024BE50);
        }
        if (header->i[0xA8 / 4] != 0)
            D_L39_0024BB84 = (int)(dest + header->i[0xA8 / 4]);
        else
            D_L39_0024BB84 = 0;
        if (header->i[0xB0 / 4] != 0)
            D_L39_0024BB88 = (int)(dest + header->i[0xB0 / 4]);
        else
            D_L39_0024BB88 = 0;
        if (header->i[0xB8 / 4] != 0)
            D_L39_0024BB8C = (int)(dest + header->i[0xB8 / 4]);
        else
            D_L39_0024BB8C = 0;
        if (header->i[0xB4 / 4] != 0) {
            int *t = (int *)(dest + header->i[0xB4 / 4]);
            int n = t[0];
            char *rel;
            RelEnt *ent = (RelEnt *)(t + 2);
            sound_volume_grid_count_mp = n;
            rel = (char *)t + t[1];
            sound_volume_grids_mp = ent;
            for (j = 0; j < n; j++)
                ent[j].off += (int)rel;
        } else {
            sound_volume_grids_mp = 0;
        }
        {
            char *x1 = dest + header->i[0x64 / 4];
            char *x2;
            memory_slots_mp.p[0x30 / 4] = x1;
            x2 = (char *)header + header->i[0x54 / 4];
            particle_textures_init((char *)header + header->i[0x6C / 4], x1, x2, header->i[0x50 / 4]);
        }
        dest = (char *)((unsigned int)(dest + unpacked_size + 0x3F) & ~0x3F);
        if (tfrag_record_count_mp != level_chunk_current.i[0x18 / 4]) {
            char *dst;
            int size;
            /* do-while(0) as in rac2's LoadLevelArchiveResources_pal
             * (rac2 src/pal/levels/shared/L00_00305570-cc.c), the same block of the same loader */
            do {
                level_chunk_current.p[0x10 / 4] = dest;
                size = header->i[0x30 / 4];
            } while (0);
            dst = dest;
            size *= 16;
            dest += size;
            copy_qwords(dst, (char *)header + header->i[0x34 / 4], size);
            level_chunk_current.p[0x14 / 4] = dest;
            dest = (char *)(((unsigned int)(dest + level_chunk_current.i[0x18 / 4] * 2) + 0x7F) & ~0x3F);
        }
        tab = (char *)header + header->i[0x70 / 4];
        span = (Span *)tab;
        {
            int slot_count = span->count;
            mp_level_sound_defs = (Slot32 *)dest;
            mp_level_sound_def_count = slot_count;
            copy_memory_aligned(dest, tab + span->off, slot_count * 32);
            span++;
            dest += slot_count * 32;
        }
        e = tab + span->off;
        for (slot_index = 0; slot_index < mp_level_sound_def_count; slot_index++) {
            if (mp_level_sound_defs[slot_index].h1A >= span->count) {
                mp_level_sound_defs[slot_index].h1A = -1;
            } else {
                mp_level_sound_defs[slot_index].h1A = *(unsigned short *)(e + mp_level_sound_defs[slot_index].h1A * 4);
            }
            mp_level_sound_defs[slot_index].i1C = 0;
        }
        end = dest + 0x3F;
        span++;
        for (class_index = 0, q = (char *)header + header->i[0x1C / 4]; class_index < header->i[0x18 / 4]; class_index++, span++, q += 0x20) {
            int cls = mp_moby_class_slot_by_id[*(int *)(q + 4)];
            if (moby_interface_class_id_by_type[cls] == *(int *)(q + 4)) {
                int first;
                /* rac2's span check (L00_00305570-cc.c), whose STUB_printf of the class id and
                 * the two counts is an empty (compiled-out) macro in this build */
                if ((span->count != 0 || mp_moby_class_headers[cls]->bD != 0) && span->count - 1 != mp_moby_class_headers[cls]->bD)
                    do { } while (0);
                e = tab + span->off;
                first = *(int *)e;
                e += 4;
                for (k = 0; k < mp_moby_class_headers[cls]->bD; k++, e += 4) {
                    mp_moby_class_headers[cls]->slots[k].h1A = *(unsigned short *)e;
                    mp_moby_class_headers[cls]->slots[k].i1C = first + 1;
                }
            }
        }
        dest = (char *)((unsigned int)end & ~0x3F);
        memory_slots_mp.p[0x48 / 4] = dest;
    }
    memory_slots_mp.i[0x68 / 4] = level_data_load(load);
    if (level_chunk_current.i[0xC / 4] != 0) {
        if (load)
            tfrag_occlusion_remap();
        chunk_visibility_apply(level_chunk_current.i[0]);
    }
    D_L39_0024BC20 = 0;
    display_list_size_max_mp = 0;
    func_L01_003F1E98(1);
    return 0;
}
/* localdecomp:end func_L39_005A4290 */
