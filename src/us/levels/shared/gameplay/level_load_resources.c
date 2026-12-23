#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A4290 (src/levels/shared/L39_005A4058.c): the same code but
 * one call: where PAL calls the empty func_L01_003EDD80, NTSC-U calls the empty `camera_fixed_init`
 * (PAL func_L01_003EE638) */
/* localdecomp:start func_L39_005A2628 */
typedef struct {
    s32 stage;
    s32 busy;
    s32 archive0;
    s32 archive1;
} LevelArchiveLoadState;

extern LevelArchiveLoadState D_L39_00240408_005A2628 __attribute__((section(".sdata")));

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


extern Blk D_L39_0025F780_005A2628;
extern Blk level_chunk_current_mp_us;
extern int current_level_mp_us;
extern unsigned char level_progress_flags_copy_mp_us[] __attribute__((section(".sdata")));
extern unsigned char progress_flags_mp_us[];
extern int D_L39_001FC5D0[];
extern unsigned long texture_preset_regs_mp_us[3];
extern unsigned long texture_preset_regs_alt_mp_us[3];
extern int tfrag_texture_addresses_mp_us[];
extern int moby_texture_addresses_mp_us[];
extern int tie_texture_addresses_mp_us[];
extern int shrub_texture_addresses_mp_us[];
extern int tfrag_texture_count_mp_us;
extern int moby_texture_count_mp_us;
extern int tie_texture_count_mp_us;
extern int shrub_texture_count_mp_us;
extern int level_occlusion_data_mp_us;
extern int D_L39_0024CA20_005A2628;
extern Bank *mp_moby_class_headers_us[];
extern int D_L39_00293B60[];
extern unsigned char mp_moby_class_slot_by_id_us[];
extern int D_L39_00275130[];
extern short moby_interface_class_id_by_type_us[];
extern int tie_classes_mp_us[];
extern int D_L39_002B6B20_005A2628[];
extern int texture_data_base_mp_us;
extern int D_L39_0024BF60_005A2628;
extern TI128 D_L39_0024BF20 __attribute__((section(".sdata"))), D_L39_0024BF30 __attribute__((section(".sdata"))), D_L39_0024BF40_005A2628 __attribute__((section(".sdata"))), D_L39_0024BF50 __attribute__((section(".sdata")));
extern int D_L39_0024BC84;
extern int D_L39_0024BC88;
extern int D_L39_0024BC8C_005A2628;
extern int sound_volume_grid_count_mp_us;
extern RelEnt *sound_volume_grids_mp_us;
extern int tfrag_record_count_mp_us;
extern Slot32 *mp_level_sound_defs_us;
extern int mp_level_sound_def_count_us;
extern int D_L39_0024BD20_005A2628;
extern int D_L39_0024CBE0_005A2628;
extern int func_L39_0059F650(int);
extern int log2dim_5A4290(int);
extern void hud_load_mp(void);
extern void func_L01_004AF780(void);
extern void fe_func_0038CD28(void *, void *, int);
extern void fe_func_0038CC88(void *, void *, int);
extern void func_L39_0059E018(void *, int, int, void *);
extern void func_001264E0(int);
extern int fe_func_003A0760(void *, void *);
extern void tfrag_data_prepare_mp(void *, void *);
extern void fe_func_00398668(void *);
extern void collision_load(void *);
extern void fe_func_00399D68(void *, void *, void *, int);
extern void moby_class_size_report(void *, int, void *);
extern void checksum_regions_init_mp(void);
extern void tie_class_prepare_mp(void *, void *, void *, int);
extern void camera_fixed_init(void *, int);
extern void shrub_class_prepare_mp(void *, void *, void *, void *, int);
extern void fe_func_003985B8(void *, int);
extern void height_map_header_set(void *);
extern void fe_func_00398498(void *, void *, void *, int);
extern int func_L39_0059F650(int);
extern void tfrag_occlusion_remap(void);
extern void chunk_visibility_apply(int);
extern void func_L01_003EFF58(int);

int level_load_resources(int load, int resume)
{
    Hdr *h = (Hdr *)D_L39_0025F780_005A2628.p[0xC / 4];
    int *f = (int *)D_L39_00240408_005A2628.archive0;
    char *base;
    char *end;
    int used;
    int i;
    int c1, c2, c3, c4;
    int fx;
    int fy;
    char *e;
    TexRef *t1, *tex, *t3, *t4;
    char *tab;
    Span *span;
    unsigned short *us;
    char *q2, *q;
    int a3, ci, k, j;

    if (load)
        hud_load_mp();
    base = D_L39_0025F780_005A2628.p[0x18 / 4];
    if (load) {
        func_L01_004AF780();
        level_chunk_current_mp_us.i[0] = 0;
        fe_func_0038CD28(h, (char *)(f[2] + (int)f), f[3]);
        fe_func_0038CC88(level_progress_flags_copy_mp_us, progress_flags_mp_us + current_level_mp_us * 16, 16);
        func_L39_0059E018((char *)(f[4] + (int)f), h->i[0], h->i[0x84 / 4], (char *)h + h->i[1]);
        func_001264E0(0);
        used = fe_func_003A0760((char *)(f[0x12] + (int)f), base);
        D_L39_0025F780_005A2628.p[0x2C / 4] = base + h->i[0x60 / 4];
        fx = D_L39_001FC5D0[0x20 / 4];
        fy = D_L39_001FC5D0[0x34 / 4];
        texture_preset_regs_mp_us[0] = (int)((fy + h->i[0x90 / 4] * 4) >> 8) | 0x1DB08000 | ((long)0xB800 << 19) |
            ((long)((fx + h->i[0x94 / 4]) >> 8) << 37) | 0x8000000000000000L;
        texture_preset_regs_mp_us[1] = 0xFFA0000000E0UL;
        texture_preset_regs_mp_us[2] = 0x40000400004000UL;
        texture_preset_regs_alt_mp_us[0] = (int)((fy + h->i[0x98 / 4] * 4) >> 8) | 0x19B04000 | ((long)0xB000 << 19) |
            ((long)((fx + h->i[0x9C / 4]) >> 8) << 37) | 0x8000000000000000L;
        texture_preset_regs_alt_mp_us[1] = 0xFFA0000000E0UL;
        texture_preset_regs_alt_mp_us[2] = 0x40000400004000UL;

        t1 = (TexRef *)((char *)h + h->i[0x34 / 4]);
        tfrag_texture_count_mp_us = h->i[0x30 / 4];
        for (c1 = 0; c1 < tfrag_texture_count_mp_us; c1++)
            tfrag_texture_addresses_mp_us[c1] = D_L39_0025F780_005A2628.i[0x2C / 4] + t1[c1].offset + ((30 - plzcw_asm(t1[c1].kind)) << 28);
        tex = (TexRef *)((char *)h + h->i[0x3C / 4]);
        moby_texture_count_mp_us = h->i[0x38 / 4];
        for (c2 = 0; c2 < moby_texture_count_mp_us; c2++) {
            int value = D_L39_0025F780_005A2628.i[0x2C / 4] + tex[c2].offset + ((30 - plzcw_asm(tex[c2].kind)) << 28);
            moby_texture_addresses_mp_us[c2] = value;
        }
        t3 = (TexRef *)((char *)h + h->i[0x44 / 4]);
        tie_texture_count_mp_us = h->i[0x40 / 4];
        for (c3 = 0; c3 < tie_texture_count_mp_us; c3++) {
            int value = D_L39_0025F780_005A2628.i[0x2C / 4] + t3[c3].offset + ((30 - plzcw_asm(t3[c3].kind)) << 28);
            tie_texture_addresses_mp_us[c3] = value;
        }
        t4 = (TexRef *)((char *)h + h->i[0x4C / 4]);
        shrub_texture_count_mp_us = h->i[0x48 / 4];
        for (c4 = 0; c4 < shrub_texture_count_mp_us; c4++) {
            int value = D_L39_0025F780_005A2628.i[0x2C / 4] + t4[c4].offset + ((30 - plzcw_asm(t4[c4].kind)) << 28);
            shrub_texture_addresses_mp_us[c4] = value;
        }
        D_L39_0025F780_005A2628.p[0x1C / 4] = base + h->i[0x8 / 4];
        tfrag_data_prepare_mp(D_L39_0025F780_005A2628.p[0x1C / 4], (char *)h + h->i[0x34 / 4]);
        level_chunk_current_mp_us.p[0x8 / 4] = D_L39_0025F780_005A2628.p[0x1C / 4];
        if (h->i[0xC / 4] != 0) {
            char *p = base + h->i[0xC / 4];
            D_L39_0025F780_005A2628.p[0x20 / 4] = p;
            level_occlusion_data_mp_us = (int)p;
        } else {
            D_L39_0025F780_005A2628.p[0x20 / 4] = 0;
            level_occlusion_data_mp_us = 0;
        }
        if (h->i[0x10 / 4] != 0) {
            char *p = base + h->i[0x10 / 4];
            D_L39_0025F780_005A2628.p[0x24 / 4] = p;
            fe_func_00398668(p);
        } else {
            D_L39_0024CA20_005A2628 = 0;
            D_L39_0025F780_005A2628.p[0x24 / 4] = 0;
        }
        {
            char *p = base + h->i[0x14 / 4];
            D_L39_0025F780_005A2628.p[0x28 / 4] = p;
            collision_load(p);
        }
        level_chunk_current_mp_us.p[0x4 / 4] = D_L39_0025F780_005A2628.p[0x28 / 4];
        for (i = 0, q2 = (char *)h + h->i[0x1C / 4]; i < h->i[0x18 / 4]; i++, q2 += 0x20) {
            char *p = *(int *)q2 != 0 ? base + *(int *)q2 : 0;
            fe_func_00399D68(p, (char *)h + h->i[0x3C / 4], q2 + 0x10, *(int *)(q2 + 4));
        }
        D_L39_0025F780_005A2628.p[0x38 / 4] = (char *)mp_moby_class_headers_us[0];
        moby_class_size_report((char *)h + h->i[0x1C / 4], h->i[0x18 / 4], (char *)h + h->i[0x24 / 4]);
        checksum_regions_init_mp();
        D_L39_00293B60[0] = 0;
        us = (unsigned short *)((char *)h + h->i[0xAC / 4]);
        while ((short)*us >= 0) {
            int slot = mp_moby_class_slot_by_id_us[(short)*us];
            if (slot != 0xFF)
                D_L39_00275130[slot] = 0xFFF00000;
            us++;
        }
        for (i = 0, q2 = (char *)h + h->i[0x24 / 4]; i < h->i[0x20 / 4]; i++, q2 += 0x20)
            tie_class_prepare_mp(base + *(int *)q2, (char *)h + h->i[0x44 / 4], q2 + 0x10, *(int *)(q2 + 4));
        if (tie_classes_mp_us[0] != 0)
            D_L39_0025F780_005A2628.i[0x3C / 4] = tie_classes_mp_us[0];
        camera_fixed_init((char *)h + h->i[0x24 / 4], h->i[0x20 / 4]);
        for (i = 0, q2 = (char *)h + h->i[0x2C / 4]; i < h->i[0x28 / 4]; i++, q2 += 0x30)
            shrub_class_prepare_mp(base + *(int *)q2, (char *)h + h->i[0x4C / 4], q2 + 0x10, q2 + 0x20, *(int *)(q2 + 4));
        if (D_L39_002B6B20_005A2628[0] != 0)
            D_L39_0025F780_005A2628.i[0x40 / 4] = D_L39_002B6B20_005A2628[0];
        {
            char *p = base + h->i[0x68 / 4];
            D_L39_0025F780_005A2628.p[0x34 / 4] = p;
            texture_data_base_mp_us = (int)p;
        }
        fe_func_003985B8((char *)h + h->i[0x5C / 4], h->i[0x58 / 4]);
        if (h->i[0xA4 / 4] != 0) {
            height_map_header_set(base + h->i[0xA4 / 4]);
        } else {
            D_L39_0024BF60_005A2628 = 0;
            qzero(&D_L39_0024BF20);
            qzero(&D_L39_0024BF30);
            qzero(&D_L39_0024BF40_005A2628);
            qzero(&D_L39_0024BF50);
        }
        if (h->i[0xA8 / 4] != 0)
            D_L39_0024BC84 = (int)(base + h->i[0xA8 / 4]);
        else
            D_L39_0024BC84 = 0;
        if (h->i[0xB0 / 4] != 0)
            D_L39_0024BC88 = (int)(base + h->i[0xB0 / 4]);
        else
            D_L39_0024BC88 = 0;
        if (h->i[0xB8 / 4] != 0)
            D_L39_0024BC8C_005A2628 = (int)(base + h->i[0xB8 / 4]);
        else
            D_L39_0024BC8C_005A2628 = 0;
        if (h->i[0xB4 / 4] != 0) {
            int *t = (int *)(base + h->i[0xB4 / 4]);
            int n = t[0];
            char *rel;
            RelEnt *ent = (RelEnt *)(t + 2);
            sound_volume_grid_count_mp_us = n;
            rel = (char *)t + t[1];
            sound_volume_grids_mp_us = ent;
            for (j = 0; j < n; j++)
                ent[j].off += (int)rel;
        } else {
            sound_volume_grids_mp_us = 0;
        }
        {
            char *x1 = base + h->i[0x64 / 4];
            char *x2;
            D_L39_0025F780_005A2628.p[0x30 / 4] = x1;
            x2 = (char *)h + h->i[0x54 / 4];
            fe_func_00398498((char *)h + h->i[0x6C / 4], x1, x2, h->i[0x50 / 4]);
        }
        base = (char *)((unsigned int)(base + used + 0x3F) & ~0x3F);
        if (tfrag_record_count_mp_us != level_chunk_current_mp_us.i[0x18 / 4]) {
            char *dst;
            int size;
            /* do-while(0) as in rac2's LoadLevelArchiveResources_pal
             * (rac2 src/pal/levels/shared/L00_00305570-cc.c), the same block of the same loader */
            do {
                level_chunk_current_mp_us.p[0x10 / 4] = base;
                size = h->i[0x30 / 4];
            } while (0);
            dst = base;
            size *= 16;
            base += size;
            fe_func_0038CD28(dst, (char *)h + h->i[0x34 / 4], size);
            level_chunk_current_mp_us.p[0x14 / 4] = base;
            base = (char *)(((unsigned int)(base + level_chunk_current_mp_us.i[0x18 / 4] * 2) + 0x7F) & ~0x3F);
        }
        tab = (char *)h + h->i[0x70 / 4];
        span = (Span *)tab;
        {
            int nslots = span->count;
            mp_level_sound_defs_us = (Slot32 *)base;
            mp_level_sound_def_count_us = nslots;
            fe_func_0038CC88(base, tab + span->off, nslots * 32);
            span++;
            base += nslots * 32;
        }
        e = tab + span->off;
        for (a3 = 0; a3 < mp_level_sound_def_count_us; a3++) {
            if (mp_level_sound_defs_us[a3].h1A >= span->count) {
                mp_level_sound_defs_us[a3].h1A = -1;
            } else {
                mp_level_sound_defs_us[a3].h1A = *(unsigned short *)(e + mp_level_sound_defs_us[a3].h1A * 4);
            }
            mp_level_sound_defs_us[a3].i1C = 0;
        }
        end = base + 0x3F;
        span++;
        for (ci = 0, q = (char *)h + h->i[0x1C / 4]; ci < h->i[0x18 / 4]; ci++, span++, q += 0x20) {
            int cls = mp_moby_class_slot_by_id_us[*(int *)(q + 4)];
            if (moby_interface_class_id_by_type_us[cls] == *(int *)(q + 4)) {
                int first;
                /* rac2's span check (L00_00305570-cc.c), whose STUB_printf of the class id and
                 * the two counts is an empty (compiled-out) macro in this build */
                if ((span->count != 0 || mp_moby_class_headers_us[cls]->bD != 0) && span->count - 1 != mp_moby_class_headers_us[cls]->bD)
                    do { } while (0);
                e = tab + span->off;
                first = *(int *)e;
                e += 4;
                for (k = 0; k < mp_moby_class_headers_us[cls]->bD; k++, e += 4) {
                    mp_moby_class_headers_us[cls]->slots[k].h1A = *(unsigned short *)e;
                    mp_moby_class_headers_us[cls]->slots[k].i1C = first + 1;
                }
            }
        }
        base = (char *)((unsigned int)end & ~0x3F);
        D_L39_0025F780_005A2628.p[0x48 / 4] = base;
    }
    D_L39_0025F780_005A2628.i[0x68 / 4] = func_L39_0059F650(load);
    if (level_chunk_current_mp_us.i[0xC / 4] != 0) {
        if (load)
            tfrag_occlusion_remap();
        chunk_visibility_apply(level_chunk_current_mp_us.i[0]);
    }
    D_L39_0024BD20_005A2628 = 0;
    D_L39_0024CBE0_005A2628 = 0;
    func_L01_003EFF58(1);
    return 0;
}
/* localdecomp:end func_L39_005A2628 */
