#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/globals_audio.h"
#include "structs/level_file.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A4058 */

extern struct DiscToc disc_toc_mp;
extern u32 sound_bank_handles_mp[];
extern u32 sound_bank_handle_second_mp[];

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
s32 service_level_archive_load(void) {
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

        bytes = ((disc_toc_mp.unk_79C4 << 11) + 4095) & 0xFFFFF000;
        level_load_state_mp.archive1 = D_L39_0025F6EC[0] - bytes;
        bytes = ((disc_toc_mp.unk_79B4 << 11) + 4095) & 0xFFFFF000;
        level_load_state_mp.archive0 = level_load_state_mp.archive1 - bytes;
        disc_read_menu_mp(level_load_state_mp.archive0, disc_toc_mp.unk_79B0 + disc_toc_mp.unk_79A4, disc_toc_mp.unk_79B4);
        level_load_state_mp.stage++;
        break;
    }
    case 1:
        disc_read_menu_mp(level_load_state_mp.archive1, disc_toc_mp.unk_79C0 + disc_toc_mp.unk_79A4, disc_toc_mp.unk_79C4);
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


extern ServiceLevelArchiveLoadRecord memory_slots_mp;
extern ServiceLevelArchiveLoadRecord level_chunk_current;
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
extern struct MpMobyClassHeaders *mp_moby_class_headers[];
extern int D_L39_00293A60[];
extern unsigned char mp_moby_class_slot_by_id[];
extern int D_L39_00275030[];
extern short moby_interface_class_id_by_type[];
extern int tie_classes_mp[];
extern int shrub_classes[];
extern int texture_data_base_mp;
extern int D_L39_0024BE60;
extern vu0_q D_L39_0024BE20 __attribute__((section(".sdata"))), D_L39_0024BE30 __attribute__((section(".sdata"))), D_L39_0024BE40 __attribute__((section(".sdata"))), D_L39_0024BE50 __attribute__((section(".sdata")));
extern int D_L39_0024BB84;
extern int D_L39_0024BB88;
extern int D_L39_0024BB8C;
extern int sound_volume_grid_count_mp;
extern struct SoundVolumeGridsMp *sound_volume_grids_mp;
extern int tfrag_record_count_mp;
extern struct MpLevelSoundDefs *mp_level_sound_defs;
extern int mp_level_sound_def_count;
extern int D_L39_0024BC20;
extern int display_list_size_max_mp;
extern int level_data_load(int);
extern void hud_load_mp(void);
extern void tie_matrices_reset(void);
extern void copy_qwords(void *, void *, int);
extern void copy_memory_aligned(void *, void *, int);
extern void upload_texture_images(void *, int, int, void *);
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
extern void tfrag_occlusion_remap(void);
extern void chunk_visibility_apply(int);
extern void mirror_mode_apply(int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ int unk_04;
} ServiceLevelArchiveLoadData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ int class_index;
} ServiceLevelArchiveLoadDataView;

typedef struct {
    /* 0x00 */ unsigned short unk_00;
    /* 0x02 */ u8 pad_02[0x2];
} ServiceLevelArchiveLoadDataEntry;


/* Sets up the level from its loaded archive. When load is non-zero it unpacks the header,
   textures, collision, moby, tie and shrub classes and animation slots; it then loads the level
   data image. resume is not used. Returns 0. */
int level_load_resources(int load, int resume)
{
    struct LevelIndex *header = (struct LevelIndex *)((ServiceLevelArchiveLoadView *)&memory_slots_mp)->p[0xC / 4];
    struct LevelLoadResourcesFileTable *file_table = (int *)level_load_state_mp.archive0;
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
    dest = *(s8 **)&memory_slots_mp.unk_18;
    if (load) {
        tie_matrices_reset();
        level_chunk_current.unk_00 = 0;
        copy_qwords(header, (char *)(file_table->unk_08 + (int)file_table), file_table->unk_0C);
        copy_memory_aligned(level_progress_flags_copy, progress_flags_mp + current_level_mp * 16, 16);
        upload_texture_images((char *)(file_table->unk_10 + (int)file_table), header->num_images, header->num_indexed_images, (char *)header + header->images);
        mp_flush_cache(0);
        unpacked_size = wad_decompress((char *)(file_table->unk_48 + (int)file_table), dest);
        *(s8 **)&memory_slots_mp.unk_2C = dest + header->texture_data;
        tex_base_x = vram_layout_mp[0x20 / 4];
        tex_base_y = vram_layout_mp[0x34 / 4];
        texture_preset_regs_mp[0] = (int)((tex_base_y + header->mirror_image * 4) >> 8) | 0x1DB08000 | ((long)0xB800 << 19) |
            ((long)((tex_base_x + header->mirror_palette) >> 8) << 37) | 0x8000000000000000L;
        texture_preset_regs_mp[1] = 0xFFA0000000E0UL;
        texture_preset_regs_mp[2] = 0x40000400004000UL;
        texture_preset_regs_alt_mp[0] = (int)((tex_base_y + header->mirror_2_image * 4) >> 8) | 0x19B04000 | ((long)0xB000 << 19) |
            ((long)((tex_base_x + header->mirror_2_palette) >> 8) << 37) | 0x8000000000000000L;
        texture_preset_regs_alt_mp[1] = 0xFFA0000000E0UL;
        texture_preset_regs_alt_mp[2] = 0x40000400004000UL;

        t1 = (TexRef *)((char *)header + header->tfrag_textures);
        tfrag_texture_count_mp = header->num_tfrag_textures;
        for (c1 = 0; c1 < tfrag_texture_count_mp; c1++)
            tfrag_texture_addresses_mp[c1] = memory_slots_mp.unk_2C + t1[c1].offset + ((30 - plzcw_asm(t1[c1].kind)) << 28);
        tex = (TexRef *)((char *)header + header->moby_textures);
        moby_texture_count_mp = header->num_moby_textures;
        for (c2 = 0; c2 < moby_texture_count_mp; c2++) {
            int value = memory_slots_mp.unk_2C + tex[c2].offset + ((30 - plzcw_asm(tex[c2].kind)) << 28);
            moby_texture_addresses_mp[c2] = value;
        }
        t3 = (TexRef *)((char *)header + header->tie_textures);
        tie_texture_count = header->num_tie_textures;
        for (c3 = 0; c3 < tie_texture_count; c3++) {
            int value = memory_slots_mp.unk_2C + t3[c3].offset + ((30 - plzcw_asm(t3[c3].kind)) << 28);
            tie_texture_addresses_mp[c3] = value;
        }
        t4 = (TexRef *)((char *)header + header->shrub_textures);
        shrub_texture_count = header->num_shrub_textures;
        for (c4 = 0; c4 < shrub_texture_count; c4++) {
            int value = memory_slots_mp.unk_2C + t4[c4].offset + ((30 - plzcw_asm(t4[c4].kind)) << 28);
            shrub_texture_addresses_mp[c4] = value;
        }
        memory_slots_mp.header = dest + header->tfrags;
        tfrag_data_prepare_mp(memory_slots_mp.header, (char *)header + header->tfrag_textures);
        level_chunk_current.header2 = memory_slots_mp.header;
        if (header->occlusion != 0) {
            struct LevelLoadResourcesHeader *p = dest + header->occlusion;
            memory_slots_mp.unk_20 = p;
            level_occlusion_data = (int)p;
        } else {
            memory_slots_mp.unk_20 = 0;
            level_occlusion_data = 0;
        }
        if (header->sky != 0) {
            struct LevelLoadResourcesHeader *p = dest + header->sky;
            memory_slots_mp.unk_24 = p;
            sky_relocate(p);
        } else {
            sky_data_mp = 0;
            memory_slots_mp.unk_24 = 0;
        }
        {
            struct LevelLoadResourcesHeader *p = dest + header->collision;
            memory_slots_mp.unk_28 = p;
            collision_load(p);
        }
        level_chunk_current.unk_04 = memory_slots_mp.unk_28;
        for (i = 0, q2 = (char *)header + header->moby_class_rows; i < header->num_moby_classes; i++, q2 += 0x20) {
            struct LevelLoadResourcesHeader *p = *(int *)q2 != 0 ? dest + *(int *)q2 : 0;
            moby_class_register(p, (char *)header + header->moby_textures, q2 + 0x10, ((ServiceLevelArchiveLoadDataView *)q2)->class_index);
        }
        memory_slots_mp.unk_38 = (char *)mp_moby_class_headers[0];
        moby_class_size_report((char *)header + header->moby_class_rows, header->num_moby_classes, (char *)header + header->tie_class_rows);
        checksum_regions_init_mp();
        D_L39_00293A60[0] = 0;
        class_ids = (unsigned short *)((char *)header + header->flagged_classes);
        while ((short)*class_ids >= 0) {
            int slot = mp_moby_class_slot_by_id[(short)*class_ids];
            if (slot != 0xFF)
                D_L39_00275030[slot] = 0xFFF00000;
            class_ids++;
        }
        for (i = 0, q2 = (char *)header + header->tie_class_rows; i < header->num_tie_classes; i++, q2 += 0x20)
            tie_class_prepare_mp(dest + *(int *)q2, (char *)header + header->tie_textures, q2 + 0x10, ((ServiceLevelArchiveLoadDataView *)q2)->class_index);
        if (tie_classes_mp[0] != 0)
            memory_slots_mp.unk_3C = tie_classes_mp[0];
        camera_flythrough_check((char *)header + header->tie_class_rows, header->num_tie_classes);
        for (i = 0, q2 = (char *)header + header->shrub_class_rows; i < header->num_shrub_classes; i++, q2 += 0x30)
            shrub_class_prepare_mp(dest + *(int *)q2, (char *)header + header->shrub_textures, q2 + 0x10, q2 + 0x20, ((ServiceLevelArchiveLoadDataView *)q2)->class_index);
        if (shrub_classes[0] != 0)
            memory_slots_mp.unk_40 = shrub_classes[0];
        {
            struct LevelLoadResourcesHeader *p = dest + header->effect_texture_data;
            memory_slots_mp.unk_34 = p;
            texture_data_base_mp = (int)p;
        }
        fx_textures_init((char *)header + header->effect_textures, header->num_effect_textures);
        if (header->height_map != 0) {
            height_map_header_set(dest + header->height_map);
        } else {
            D_L39_0024BE60 = 0;
            qzero(&D_L39_0024BE20);
            qzero(&D_L39_0024BE30);
            qzero(&D_L39_0024BE40);
            qzero(&D_L39_0024BE50);
        }
        if (header->unk_A8 != 0)
            D_L39_0024BB84 = (int)(dest + header->unk_A8);
        else
            D_L39_0024BB84 = 0;
        if (header->unk_B0 != 0)
            D_L39_0024BB88 = (int)(dest + header->unk_B0);
        else
            D_L39_0024BB88 = 0;
        if (header->unk_B8 != 0)
            D_L39_0024BB8C = (int)(dest + header->unk_B8);
        else
            D_L39_0024BB8C = 0;
        if (header->sound_volume_grids != 0) {
            int *t = (int *)(dest + header->sound_volume_grids);
            int n = t[0];
            char *rel;
            struct SoundVolumeGridsMp *ent = (struct SoundVolumeGridsMp *)(t + 2);
            sound_volume_grid_count_mp = n;
            rel = (char *)t + t[1];
            sound_volume_grids_mp = ent;
            for (j = 0; j < n; j++)
                ent[j].y += (int)rel;
        } else {
            sound_volume_grids_mp = 0;
        }
        {
            char *x1 = dest + header->particle_texture_data;
            char *x2;
            memory_slots_mp.unk_30 = x1;
            x2 = (char *)header + header->particle_textures;
            particle_textures_init((char *)header + header->particle_definitions, x1, x2, header->num_particle_textures);
        }
        dest = (char *)((unsigned int)(dest + unpacked_size + 0x3F) & ~0x3F);
        if (tfrag_record_count_mp != level_chunk_current.unk_18) {
            char *dst;
            int size;
            /* do-while(0) as in rac2's LoadLevelArchiveResources_pal
             * (rac2 src/pal/levels/shared/L00_00305570-cc.c), the same block of the same loader */
            do {
                level_chunk_current.unk_10 = dest;
                size = header->num_tfrag_textures;
            } while (0);
            dst = dest;
            size *= 16;
            dest += size;
            copy_qwords(dst, (char *)header + header->tfrag_textures, size);
            level_chunk_current.unk_14 = dest;
            dest = (char *)(((unsigned int)(dest + level_chunk_current.unk_18 * 2) + 0x7F) & ~0x3F);
        }
        tab = (char *)header + header->sounds;
        span = (Span *)tab;
        {
            int slot_count = span->count;
            mp_level_sound_defs = (struct MpLevelSoundDefs *)dest;
            mp_level_sound_def_count = slot_count;
            copy_memory_aligned(dest, tab + span->off, slot_count * 32);
            span++;
            dest += slot_count * 32;
        }
        e = tab + span->off;
        for (slot_index = 0; slot_index < mp_level_sound_def_count; slot_index++) {
            if (mp_level_sound_defs[slot_index].unk_1A >= span->count) {
                mp_level_sound_defs[slot_index].unk_1A = -1;
            } else {
                mp_level_sound_defs[slot_index].unk_1A = ((ServiceLevelArchiveLoadDataEntry *)e)[mp_level_sound_defs[slot_index].unk_1A].unk_00;
            }
            mp_level_sound_defs[slot_index].unk_1C = 0;
        }
        end = dest + 0x3F;
        span++;
        for (class_index = 0, q = (char *)header + header->moby_class_rows; class_index < header->num_moby_classes; class_index++, span++, q += 0x20) {
            int cls = mp_moby_class_slot_by_id[((ServiceLevelArchiveLoadData *)q)->unk_04];
            if (moby_interface_class_id_by_type[cls] == ((ServiceLevelArchiveLoadData *)q)->unk_04) {
                int first;
                /* rac2's span check (L00_00305570-cc.c), whose STUB_printf of the class id and
                 * the two counts is an empty (compiled-out) macro in this build */
                if ((span->count != 0 || mp_moby_class_headers[cls]->unk_0D != 0) && span->count - 1 != mp_moby_class_headers[cls]->unk_0D)
                    do { } while (0);
                e = tab + span->off;
                first = *(int *)e;
                e += 4;
                for (k = 0; k < mp_moby_class_headers[cls]->unk_0D; k++, e += 4) {
                    ((struct MpLevelSoundDefs *)mp_moby_class_headers[cls]->slots)[k].unk_1A = *(unsigned short *)e;
                    ((struct MpLevelSoundDefs *)mp_moby_class_headers[cls]->slots)[k].unk_1C = first + 1;
                }
            }
        }
        dest = (char *)((unsigned int)end & ~0x3F);
        memory_slots_mp.unk_48 = dest;
    }
    memory_slots_mp.unk_68 = level_data_load(load);
    if (level_chunk_current.unk_0C != 0) {
        if (load)
            tfrag_occlusion_remap();
        chunk_visibility_apply(level_chunk_current.unk_00);
    }
    D_L39_0024BC20 = 0;
    display_list_size_max_mp = 0;
    mirror_mode_apply(1);
    return 0;
}
/* localdecomp:end func_L39_005A4290 */
