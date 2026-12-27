#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_audio.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/level_file.h"

/*
 * NTSC-U version of `level_load_resources` in
 * src/levels/shared/gameplay/service_level_archive_load.c: the same code but one call: where PAL
 * calls the empty func_L01_003EDD80, NTSC-U calls the empty `camera_fixed_init` (PAL
 * func_L01_003EE638).
 */
/* localdecomp:start func_L39_005A2628 */

extern LevelArchiveLoadState D_L39_00240408_005A2628 __attribute__((section(".sdata")));

#include "vu0.h"


extern ServiceLevelArchiveLoadRecord D_L39_0025F780_005A2628;
extern ServiceLevelArchiveLoadRecord level_chunk_current_mp_us;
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
extern struct MpMobyClassHeaders *mp_moby_class_headers_us[];
extern int D_L39_00293B60[];
extern unsigned char mp_moby_class_slot_by_id_us[];
extern int D_L39_00275130[];
extern short moby_interface_class_id_by_type_us[];
extern int tie_classes_mp_us[];
extern int D_L39_002B6B20_005A2628[];
extern int texture_data_base_mp_us;
extern int D_L39_0024BF60_005A2628;
extern vu0_q D_L39_0024BF20 __attribute__((section(".sdata"))), D_L39_0024BF30 __attribute__((section(".sdata"))), D_L39_0024BF40_005A2628 __attribute__((section(".sdata"))), D_L39_0024BF50 __attribute__((section(".sdata")));
extern int D_L39_0024BC84;
extern int D_L39_0024BC88;
extern int D_L39_0024BC8C_005A2628;
extern int sound_volume_grid_count_mp_us;
extern struct SoundVolumeGridsMp *sound_volume_grids_mp_us;
extern int tfrag_record_count_mp_us;
extern struct MpLevelSoundDefs *mp_level_sound_defs_us;
extern int mp_level_sound_def_count_us;
extern int D_L39_0024BD20_005A2628;
extern int D_L39_0024CBE0_005A2628;
extern int level_data_load_us(int);
extern void hud_load_mp(void);
extern void tie_matrices_reset(void);
extern void restore_draw_environment_us(void *, void *, int);
extern void copy_memory_aligned_us(void *, void *, int);
extern void upload_texture_images(void *, int, int, void *);
extern void mp_flush_cache_us(int);
extern int wad_decompress_us(void *, void *);
extern void tfrag_data_prepare_mp(void *, void *);
extern void sky_relocate_us(void *);
extern void collision_load(void *);
extern void moby_class_register_us(void *, void *, void *, int);
extern void moby_class_size_report(void *, int, void *);
extern void checksum_regions_init_mp_us(void);
extern void tie_class_prepare_mp(void *, void *, void *, int);
extern void camera_fixed_init(void *, int);
extern void shrub_class_prepare_mp(void *, void *, void *, void *, int);
extern void fx_textures_init_us(void *, int);
extern void height_map_header_set(void *);
extern void particle_textures_init_us(void *, void *, void *, int);
extern void tfrag_occlusion_remap(void);
extern void chunk_visibility_apply(int);
extern void mirror_mode_apply(int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ int unk_04;
} LevelLoadResourcesData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ int class_index;
} LevelLoadResourcesDataView;

typedef struct {
    /* 0x00 */ unsigned short unk_00;
    /* 0x02 */ u8 pad_02[0x2];
} LevelLoadResourcesDataEntry;


/* Sets up the level from its loaded archive. When load is non-zero it unpacks the header,
   textures, collision, moby, tie and shrub classes and animation slots; it then loads the level
   data image. resume is not used. Returns 0. */
int level_load_resources_us(int load, int resume)
{
    struct LevelIndex *h = (struct LevelIndex *)((ServiceLevelArchiveLoadView *)&D_L39_0025F780_005A2628)->p[0xC / 4];
    struct LevelLoadResourcesFileTable *f = (int *)D_L39_00240408_005A2628.archive0;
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
    base = *(s8 **)&D_L39_0025F780_005A2628.unk_18;
    if (load) {
        tie_matrices_reset();
        level_chunk_current_mp_us.unk_00 = 0;
        restore_draw_environment_us(h, (char *)(f->unk_08 + (int)f), f->unk_0C);
        copy_memory_aligned_us(level_progress_flags_copy_mp_us, progress_flags_mp_us + current_level_mp_us * 16, 16);
        upload_texture_images((char *)(f->unk_10 + (int)f), h->num_images, h->num_indexed_images, (char *)h + h->images);
        mp_flush_cache_us(0);
        used = wad_decompress_us((char *)(f->unk_48 + (int)f), base);
        *(s8 **)&D_L39_0025F780_005A2628.unk_2C = base + h->texture_data;
        fx = D_L39_001FC5D0[0x20 / 4];
        fy = D_L39_001FC5D0[0x34 / 4];
        texture_preset_regs_mp_us[0] = (int)((fy + h->mirror_image * 4) >> 8) | 0x1DB08000 | ((long)0xB800 << 19) |
            ((long)((fx + h->mirror_palette) >> 8) << 37) | 0x8000000000000000L;
        texture_preset_regs_mp_us[1] = 0xFFA0000000E0UL;
        texture_preset_regs_mp_us[2] = 0x40000400004000UL;
        texture_preset_regs_alt_mp_us[0] = (int)((fy + h->mirror_2_image * 4) >> 8) | 0x19B04000 | ((long)0xB000 << 19) |
            ((long)((fx + h->mirror_2_palette) >> 8) << 37) | 0x8000000000000000L;
        texture_preset_regs_alt_mp_us[1] = 0xFFA0000000E0UL;
        texture_preset_regs_alt_mp_us[2] = 0x40000400004000UL;

        t1 = (TexRef *)((char *)h + h->tfrag_textures);
        tfrag_texture_count_mp_us = h->num_tfrag_textures;
        for (c1 = 0; c1 < tfrag_texture_count_mp_us; c1++)
            tfrag_texture_addresses_mp_us[c1] = D_L39_0025F780_005A2628.unk_2C + t1[c1].offset + ((30 - plzcw_asm(t1[c1].kind)) << 28);
        tex = (TexRef *)((char *)h + h->moby_textures);
        moby_texture_count_mp_us = h->num_moby_textures;
        for (c2 = 0; c2 < moby_texture_count_mp_us; c2++) {
            int value = D_L39_0025F780_005A2628.unk_2C + tex[c2].offset + ((30 - plzcw_asm(tex[c2].kind)) << 28);
            moby_texture_addresses_mp_us[c2] = value;
        }
        t3 = (TexRef *)((char *)h + h->tie_textures);
        tie_texture_count_mp_us = h->num_tie_textures;
        for (c3 = 0; c3 < tie_texture_count_mp_us; c3++) {
            int value = D_L39_0025F780_005A2628.unk_2C + t3[c3].offset + ((30 - plzcw_asm(t3[c3].kind)) << 28);
            tie_texture_addresses_mp_us[c3] = value;
        }
        t4 = (TexRef *)((char *)h + h->shrub_textures);
        shrub_texture_count_mp_us = h->num_shrub_textures;
        for (c4 = 0; c4 < shrub_texture_count_mp_us; c4++) {
            int value = D_L39_0025F780_005A2628.unk_2C + t4[c4].offset + ((30 - plzcw_asm(t4[c4].kind)) << 28);
            shrub_texture_addresses_mp_us[c4] = value;
        }
        D_L39_0025F780_005A2628.header = base + h->tfrags;
        tfrag_data_prepare_mp(D_L39_0025F780_005A2628.header, (char *)h + h->tfrag_textures);
        level_chunk_current_mp_us.header2 = D_L39_0025F780_005A2628.header;
        if (h->occlusion != 0) {
            char *p = base + h->occlusion;
            D_L39_0025F780_005A2628.unk_20 = p;
            level_occlusion_data_mp_us = (int)p;
        } else {
            D_L39_0025F780_005A2628.unk_20 = 0;
            level_occlusion_data_mp_us = 0;
        }
        if (h->sky != 0) {
            char *p = base + h->sky;
            D_L39_0025F780_005A2628.unk_24 = p;
            sky_relocate_us(p);
        } else {
            D_L39_0024CA20_005A2628 = 0;
            D_L39_0025F780_005A2628.unk_24 = 0;
        }
        {
            char *p = base + h->collision;
            D_L39_0025F780_005A2628.unk_28 = p;
            collision_load(p);
        }
        level_chunk_current_mp_us.unk_04 = D_L39_0025F780_005A2628.unk_28;
        for (i = 0, q2 = (char *)h + h->moby_class_rows; i < h->num_moby_classes; i++, q2 += 0x20) {
            char *p = *(int *)q2 != 0 ? base + *(int *)q2 : 0;
            moby_class_register_us(p, (char *)h + h->moby_textures, q2 + 0x10, ((LevelLoadResourcesDataView *)q2)->class_index);
        }
        D_L39_0025F780_005A2628.unk_38 = (char *)mp_moby_class_headers_us[0];
        moby_class_size_report((char *)h + h->moby_class_rows, h->num_moby_classes, (char *)h + h->tie_class_rows);
        checksum_regions_init_mp_us();
        D_L39_00293B60[0] = 0;
        us = (unsigned short *)((char *)h + h->flagged_classes);
        while ((short)*us >= 0) {
            int slot = mp_moby_class_slot_by_id_us[(short)*us];
            if (slot != 0xFF)
                D_L39_00275130[slot] = 0xFFF00000;
            us++;
        }
        for (i = 0, q2 = (char *)h + h->tie_class_rows; i < h->num_tie_classes; i++, q2 += 0x20)
            tie_class_prepare_mp(base + *(int *)q2, (char *)h + h->tie_textures, q2 + 0x10, ((LevelLoadResourcesDataView *)q2)->class_index);
        if (tie_classes_mp_us[0] != 0)
            D_L39_0025F780_005A2628.unk_3C = tie_classes_mp_us[0];
        camera_fixed_init((char *)h + h->tie_class_rows, h->num_tie_classes);
        for (i = 0, q2 = (char *)h + h->shrub_class_rows; i < h->num_shrub_classes; i++, q2 += 0x30)
            shrub_class_prepare_mp(base + *(int *)q2, (char *)h + h->shrub_textures, q2 + 0x10, q2 + 0x20, ((LevelLoadResourcesDataView *)q2)->class_index);
        if (D_L39_002B6B20_005A2628[0] != 0)
            D_L39_0025F780_005A2628.unk_40 = D_L39_002B6B20_005A2628[0];
        {
            char *p = base + h->effect_texture_data;
            D_L39_0025F780_005A2628.unk_34 = p;
            texture_data_base_mp_us = (int)p;
        }
        fx_textures_init_us((char *)h + h->effect_textures, h->num_effect_textures);
        if (h->height_map != 0) {
            height_map_header_set(base + h->height_map);
        } else {
            D_L39_0024BF60_005A2628 = 0;
            qzero(&D_L39_0024BF20);
            qzero(&D_L39_0024BF30);
            qzero(&D_L39_0024BF40_005A2628);
            qzero(&D_L39_0024BF50);
        }
        if (h->unk_A8 != 0)
            D_L39_0024BC84 = (int)(base + h->unk_A8);
        else
            D_L39_0024BC84 = 0;
        if (h->unk_B0 != 0)
            D_L39_0024BC88 = (int)(base + h->unk_B0);
        else
            D_L39_0024BC88 = 0;
        if (h->unk_B8 != 0)
            D_L39_0024BC8C_005A2628 = (int)(base + h->unk_B8);
        else
            D_L39_0024BC8C_005A2628 = 0;
        if (h->sound_volume_grids != 0) {
            int *t = (int *)(base + h->sound_volume_grids);
            int n = t[0];
            char *rel;
            struct SoundVolumeGridsMp *ent = (struct SoundVolumeGridsMp *)(t + 2);
            sound_volume_grid_count_mp_us = n;
            rel = (char *)t + t[1];
            sound_volume_grids_mp_us = ent;
            for (j = 0; j < n; j++)
                ent[j].y += (int)rel;
        } else {
            sound_volume_grids_mp_us = 0;
        }
        {
            char *x1 = base + h->particle_texture_data;
            char *x2;
            D_L39_0025F780_005A2628.unk_30 = x1;
            x2 = (char *)h + h->particle_textures;
            particle_textures_init_us((char *)h + h->particle_definitions, x1, x2, h->num_particle_textures);
        }
        base = (char *)((unsigned int)(base + used + 0x3F) & ~0x3F);
        if (tfrag_record_count_mp_us != level_chunk_current_mp_us.unk_18) {
            char *dst;
            int size;
            /* do-while(0) as in rac2's LoadLevelArchiveResources_pal
             * (rac2 src/pal/levels/shared/L00_00305570-cc.c), the same block of the same loader */
            do {
                level_chunk_current_mp_us.unk_10 = base;
                size = h->num_tfrag_textures;
            } while (0);
            dst = base;
            size *= 16;
            base += size;
            restore_draw_environment_us(dst, (char *)h + h->tfrag_textures, size);
            level_chunk_current_mp_us.unk_14 = base;
            base = (char *)(((unsigned int)(base + level_chunk_current_mp_us.unk_18 * 2) + 0x7F) & ~0x3F);
        }
        tab = (char *)h + h->sounds;
        span = (Span *)tab;
        {
            int nslots = span->count;
            mp_level_sound_defs_us = (struct MpLevelSoundDefs *)base;
            mp_level_sound_def_count_us = nslots;
            copy_memory_aligned_us(base, tab + span->off, nslots * 32);
            span++;
            base += nslots * 32;
        }
        e = tab + span->off;
        for (a3 = 0; a3 < mp_level_sound_def_count_us; a3++) {
            if (mp_level_sound_defs_us[a3].unk_1A >= span->count) {
                mp_level_sound_defs_us[a3].unk_1A = -1;
            } else {
                mp_level_sound_defs_us[a3].unk_1A = ((LevelLoadResourcesDataEntry *)e)[mp_level_sound_defs_us[a3].unk_1A].unk_00;
            }
            mp_level_sound_defs_us[a3].unk_1C = 0;
        }
        end = base + 0x3F;
        span++;
        for (ci = 0, q = (char *)h + h->moby_class_rows; ci < h->num_moby_classes; ci++, span++, q += 0x20) {
            int cls = mp_moby_class_slot_by_id_us[((LevelLoadResourcesData *)q)->unk_04];
            if (moby_interface_class_id_by_type_us[cls] == ((LevelLoadResourcesData *)q)->unk_04) {
                int first;
                /* rac2's span check (L00_00305570-cc.c), whose STUB_printf of the class id and
                 * the two counts is an empty (compiled-out) macro in this build */
                if ((span->count != 0 || mp_moby_class_headers_us[cls]->unk_0D != 0) && span->count - 1 != mp_moby_class_headers_us[cls]->unk_0D)
                    do { } while (0);
                e = tab + span->off;
                first = *(int *)e;
                e += 4;
                for (k = 0; k < mp_moby_class_headers_us[cls]->unk_0D; k++, e += 4) {
                    ((struct MpLevelSoundDefs *)mp_moby_class_headers_us[cls]->slots)[k].unk_1A = *(unsigned short *)e;
                    ((struct MpLevelSoundDefs *)mp_moby_class_headers_us[cls]->slots)[k].unk_1C = first + 1;
                }
            }
        }
        base = (char *)((unsigned int)end & ~0x3F);
        D_L39_0025F780_005A2628.unk_48 = base;
    }
    D_L39_0025F780_005A2628.unk_68 = level_data_load_us(load);
    if (level_chunk_current_mp_us.unk_0C != 0) {
        if (load)
            tfrag_occlusion_remap();
        chunk_visibility_apply(level_chunk_current_mp_us.unk_00);
    }
    D_L39_0024BD20_005A2628 = 0;
    D_L39_0024CBE0_005A2628 = 0;
    mirror_mode_apply(1);
    return 0;
}
/* localdecomp:end func_L39_005A2628 */
