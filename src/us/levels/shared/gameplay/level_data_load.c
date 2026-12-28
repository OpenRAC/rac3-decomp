#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_collision_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/globals_movie.h"
#include "structs/collision_types.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `level_data_load`: the level loader passes 8.0f to the final setup call where
 * PAL passes 7.0f. The two short caller suffixes preserve the compiler's register order for the
 * buffer and matrix bases.
 */
/* localdecomp:start func_L39_0059F650 */


typedef struct {
    /* 0x0000 */ char pad00[0x64C];
    /* 0x064C */ int unk_64C;
    /* 0x0650 */ char pad650[0x18];
    /* 0x0668 */ int grind_high_frames;
    /* 0x066C */ int unk_66C;
    /* 0x0670 */ char pad670[0x79A4 - 0x670 + DISC_TOC_SHIFT];
    /* 0x79A4 */ int unk_79A4;
    /* 0x79A8 */ char pad79A8[0x18];
    /* 0x79C0 */ int unk_79C0;
    /* 0x79C4 */ int unk_79C4;
} Boot_59F650;


extern int *D_L39_00242B64;
extern int D_L39_00242B68;
extern int *D_L39_00242B6C;
extern int D_L39_00242B70;
extern int D_L39_0024BD48_0059F650;
extern struct MpLevelPaths *mp_level_paths_us;
extern char *D_L39_0024C11C;   /* clip volumes, 0x90 bytes each */
extern int D_L39_0024C120;
extern char *level_cuboids_mp_us;   /* cuboids */
extern int D_L39_0024C104;
extern char *D_L39_0024C124;   /* spheres */
extern int D_L39_0024C128;
extern char *D_L39_0024C12C;   /* cylinders */
extern int D_L39_0024C130_0059F650;
extern int D_L39_0024C134;     /* path count */
extern char *D_001E08A8_sda;   /* path data */
typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int unk_04;
} Path_59F650;
extern LevelRail *D_001E0500_sda;
extern int mp_entry_arg_buffer;
extern char *D_L39_0024C288_0059F650;
extern int D_L39_0024C28C;
extern int D_L39_0024C290;
extern int D_001E0A04_sda;

extern LoadCtx D_L39_0025F780_0059F650;
extern Boot_59F650 D_L39_001F0B80_0059F650;
extern char *D_L39_00240414;
extern char game_camera_mp_us[];
extern char D_L39_00269000[];
extern struct MpPlayerSettings mp_player_settings_us;
extern float frame_time_scale_mp_us;
extern struct CollResult coll_result_mp_us;
extern char D_L39_0025F8C0[];
extern char D_L39_0024BCC0[];
extern char D_L39_00276820[];
extern char D_L39_00292820[];
extern struct MpViewContext mp_view_context_us;
extern unsigned char fog_red_mp_us;
extern unsigned char fog_green_mp_us;
extern unsigned char fog_blue_mp_us;
extern float D_L39_0024BB68_0059F650;
extern float D_L39_0024BB6C_0059F650;
extern float D_L39_0024BB70_0059F650;
extern float fog_far_intensity_mp_us;
extern int non_flat_gravity_mp_us;
extern float level_death_height_l39_us;
extern float overlay_camera_focus_mp_us;
extern float D_L39_0024BD54;
extern float D_L39_0024BD58;
extern float D_L39_0024BD5C;
extern struct MpTransitionState mp_transition_state_us;
extern Tutorial level_chunk_current_mp_us;
extern int D_001D7208_sda;
extern int D_L39_0024CB34;
extern float D_L39_0024CAD0_0059F650;
extern float D_L39_0024CA08;
extern int D_L39_0024C090;
extern int D_001E0A08_sda;
extern char mp_scene_vif0_chain_us[];
extern char D_L39_002668C0_59F650[];
extern char D_L39_002669C0[];
extern char D_L39_002664C0[];
extern int D_001E0648_sda;
extern char D_L39_002652C0[];
extern char D_L39_002654C0[];
extern int D_001E1214_sda;
extern char *D_001E1210_sda;
extern struct HelpBoxMp help_box_mp_us;
extern struct HelpMessagesMp *help_messages_mp_us;
extern int D_001E1260_sda;
extern TieBounds *D_001E1254_sda;
extern TieBounds *D_001E1258_sda;
extern LevelMatrix *D_L39_0024CAEC_0059F650;
extern int D_L39_0024CB20;
extern const int D_L39_00242E20;
extern char *D_L39_0024CB58[];
extern TieBounds *tie_instances_by_view_mp_us[];
extern TieBounds *tie_instances_end_by_view_mp_us[];
extern char *D_L39_0024CB98[];
extern int D_L39_0024CB68[];
extern int D_L39_0024CB78_0059F650[];
extern int D_L39_0024CB88[];
extern char *D_L39_0024CB1C;
extern char D_L39_002BC840[];
extern int D_L39_0024CB10;
extern int D_L39_0024CB14;
extern int D_001E1288_sda;
extern TieClass *tie_classes_mp_us[];
extern unsigned char D_L39_002BA840[];
extern ShrubBounds *D_L39_0024C9F8;
extern int D_L39_0024C9F4_0059F650;
extern LevelMatrix *D_L39_0024CA00_59F650;
extern unsigned char *D_L39_0024CA04;
extern ShrubBounds *D_001E116C_sda;
extern int D_L39_00244990[];
extern ShrubClass *D_L39_002B6B20_0059F650[];
extern unsigned char D_L39_002B6CA0[];
extern LevelCameraRecord *D_001E00C0_sda;
extern int D_001E00C4_sda;
extern SoundSystem mp_sound_state_us;
extern int D_L39_00264AC0[][3];
extern int D_L39_00264B80[][3];
extern LoadedMoby *D_001E07CC_sda;
extern LoadedMoby *mp_level_moby_end_us;
extern LoadedMoby *D_L39_0024C070;
extern LoadedMoby *mp_moby_instances_last_us;
extern int D_001E07E4_sda;
extern int moby_pvar_table_init_us(int, char *);
extern short level_toc_buffer_mp_us[];
extern int current_level_mp_us;
extern int moby_group_table_l39_us[];
extern int D_001E0808_sda;
extern int D_L39_0024C09C;
extern char *D_L39_00293C40[];
extern char *D_L39_0024B9C0;
extern char *D_L39_0024BED4;
extern int D_L39_0024BED0;
extern char *D_001E0830_sda;
extern int D_L39_0024C0AC;
extern char D_L39_002960C0[];
extern int level_occlusion_data_mp_us;
extern unsigned short *D_001E1264_sda;
extern int D_001E0404_sda;
extern short rocket_moby_list_mp_us;
extern short D_L39_00294438[];
extern short mp_stream_reset_wait_frames;
extern short D_L39_0024C1C0;
extern struct PlayerMineListsMp player_mine_lists_mp_us[];
extern int frame_count_mp_us;
extern int D_001E04A4_sda;
extern int D_L39_00243338;
extern int D_L39_00243340;
extern int D_L39_00243344;
extern int D_L39_00243348;
extern int D_L39_0024334C;
extern char D_L39_00242658[] __attribute__((section(".sdata")));
extern char D_L39_00242628[] __attribute__((section(".sdata")));
extern char *D_001E0230_sda;
extern char *D_L39_00242688;

extern int disc_read_us(void *, int, int);
extern void mp_flush_cache_us(int);
extern void wad_decompress_us(void *, void *);
extern void fill_words_us(void *, int, int);
extern void anim_pose_slots_clear_us(void);
extern void set_video_timing_mp_us(int);
extern void zero_qwords_us(void *, int);
extern void fog_apply_us(int);
extern void gfx_set_fill_color_us(int, int, int);
extern void vif0_send_chain_us(void *);
extern void copy_memory_aligned_us(void *, void *, int);
extern void tfrag_lights_apply_us(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern float vec_length_us(void *);
extern void vec4_scale_us(void *, void *, float);
extern void restore_draw_environment_us(void *, void *, int);
extern void shrub_lights_apply_us(void *);
extern void resolve_lookup_record(void *);
extern void moby_init_us(void *, int);
extern float raycast_down_height_us(void *, int, int, float);
extern void moby_update_bounds_us(void *);
extern void moby_pack_render_fields_us(void *, int, int, int, int);
extern void reset_draw_queues_us(void);
extern void cameras_level_init_mp(void);
extern void camera_update_all_mp(void);
extern void pad_history_clear(int);
extern void projectile_fx_init_mp(void);
extern void entity_slots_reset(void);
extern void font_color_codes_on_level(void);
extern void screen_fade_in_start(int, float);


typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ int unk_04;
    /* 0x08 */ int unk_08;
} LevelDataLoadData;


/* Unpacks the level's data image into the level heap and sets up everything it describes: header
   settings, help text, ties, shrubs, mobys and their private data, paths, rails, trigger volumes
   and groups. When reload is zero it first reads the compressed image from disc. */
char *level_data_load_us(int reload)
{
    struct Moby *hdr = D_L39_0025F780_0059F650.data;
    char *heap = D_L39_0025F780_0059F650.heap;
    short *idx; /* moby index by file order */
    int tmp; /* scratch int: section 0x44's data base, a group's offset and end flag in the group loop */
    struct LevelDataLoadRecord5 *p;

    if (!reload) {
        disc_read_us(heap, D_L39_001F0B80_0059F650.unk_79C0 + D_L39_001F0B80_0059F650.unk_79A4, D_L39_001F0B80_0059F650.unk_79C4);
        D_L39_00240414 = heap;
    }
    mp_flush_cache_us(0);
    wad_decompress_us(D_L39_00240414, hdr);
    mp_flush_cache_us(0);
    fill_words_us(game_camera_mp_us, 0, 0x190);
    fill_words_us(D_L39_00269000, 0, 0x600);
    anim_pose_slots_clear_us();
    if (mp_player_settings_us.pal) {
        if (frame_time_scale_mp_us == 1.0f)
            set_video_timing_mp_us(1);
    } else {
        if (frame_time_scale_mp_us != 1.0f)
            set_video_timing_mp_us(0);
    }
    coll_result_mp_us.joint_places = D_L39_0025F8C0;
    coll_result_mp_us.posed_mobys = D_L39_0024BCC0;
    coll_result_mp_us.next_posed_moby = 0;
    coll_result_mp_us.flags = 0;
    coll_result_mp_us.next_hit = 0;
    zero_qwords_us(D_L39_00276820, 0x1C000);
    zero_qwords_us(D_L39_00292820, 0xC0);

    /* section 0: the level header */
    p = (struct LevelDataLoadRecord5 *)((s8 *)hdr + ((int *)hdr)[(0) / 4]);
    mp_view_context_us.red = *(int *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    mp_view_context_us.green = *(int *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    mp_view_context_us.blue = *(int *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    fog_red_mp_us = *(unsigned char *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    fog_green_mp_us = *(unsigned char *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    fog_blue_mp_us = *(unsigned char *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    D_L39_0024BB68_0059F650 = *(float *)p;
    D_L39_0024BB6C_0059F650 = *(float *)&p->unk_04;
    D_L39_0024BB70_0059F650 = *(float *)&p->unk_08;
    fog_far_intensity_mp_us = *(float *)&p->unk_0C;
    level_death_height_l39_us = *(float *)&p->unk_10;
    non_flat_gravity_mp_us = 0;
    p = (struct LevelDataLoadRecord5 *)&p->unk_14;
    if (*(int *)p) {
        non_flat_gravity_mp_us = 1;
        overlay_camera_focus_mp_us = *(float *)&p->unk_04;
        D_L39_0024BD54 = *(float *)&p->unk_08;
        D_L39_0024BD58 = *(float *)&p->unk_0C;
        D_L39_0024BD5C = 1.0f;
    }
    p = (struct LevelDataLoadRecord5 *)(p->unk_20);
    mp_transition_state_us.unk_40 = *(int *)p;
    mp_transition_state_us.unk_44 = *(int *)&p->unk_04;
    mp_transition_state_us.unk_48 = *(int *)&p->unk_08;
    level_chunk_current_mp_us.count = 0;
    p = (struct LevelDataLoadRecord5 *)&p->unk_10;
    if (*(int *)&p->unk_0C) {
        int i;

        level_chunk_current_mp_us.count = *(int *)&p->unk_0C;
        for (i = 0; i < level_chunk_current_mp_us.count; i++) {
            float *e = (float *)((char *)&level_chunk_current_mp_us + (i << 4));

            e[8] = *(float *)p;
            e[9] = p->unk_04;
            e[10] = p->unk_08;
            e[16] = p->unk_10;
            e[17] = p->unk_14;
            e[18] = p->unk_18;
            p = (struct LevelDataLoadRecord5 *)(p->unk_20);
        }
    } else {
        p = (struct LevelDataLoadRecord5 *)(p->unk_20);
    }
    D_001D7208_sda = *(int *)p;
    fog_apply_us(0);
    D_L39_0024CAD0_0059F650 = 983040.0f;
    D_L39_0024CA08 = 500.0f;
    D_L39_0024CB34 = 0x3C0;
    D_L39_0024C090 = 0x3C0;
    D_001E0A08_sda = 0x7D0000;
    gfx_set_fill_color_us(mp_view_context_us.red, mp_view_context_us.green, mp_view_context_us.blue);
    vif0_send_chain_us(mp_scene_vif0_chain_us);
    zero_qwords_us(D_L39_002668C0_59F650, 0x100);
    zero_qwords_us(D_L39_002669C0, 0x180);
    zero_qwords_us(D_L39_002664C0, 0x400);

    /* section 4: up to twelve 64-byte records */
    {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(4) / 4]);
        int n = *(int *)s;

        s += 0x10;
        if (n >= 12)
            n = 12;
        if (n)
            copy_memory_aligned_us(D_L39_002664C0, s, n << 6);
    }

    /* section 0x84 */
    if (((int *)(s8 *)hdr)[0x84 / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x84) / 4]);
        int n = *(int *)s;

        s += 0x10;
        D_001E0648_sda = n;
        if (n) {
            char *entries;
            int i;

            copy_memory_aligned_us(D_L39_002652C0, s, n << 4);
            entries = D_L39_002654C0;
            copy_memory_aligned_us(entries, s + (D_001E0648_sda << 4), D_001E0648_sda << 7);
            for (i = 0; i < D_001E0648_sda; i++) {
                struct LevelLoadGameplayRecord *e = (struct LevelLoadGameplayRecord *)(entries + (i << 7));

                if (e->unk_48 < 0)
                    e->unk_48 = 11;
                if (e->unk_4C < 0)
                    e->unk_4C = 11;
            }
        }
    } else {
        D_001E0648_sda = 0;
    }
    {
        int i;

        for (i = 0; i < D_001E1214_sda; i++)
            ((Tfrag *)D_001E1210_sda)[i].unk_36 = 0xFFFF;
    }
    {
        int i = 0;

        while (i < D_001E1214_sda) {
            unsigned short *q = (unsigned short *)0x70003000;
            int k = 0;

            while (k < 0x3FF && i < D_001E1214_sda) {
                *q++ = i;
                k++;
                i++;
            }
            *q = 0xFFFF;
            tfrag_lights_apply_us((void *)0x70003000);
        }
    }
    D_L39_0025F780_0059F650.mark4C = heap;

    /* section 0x10: the help text of the current language */
    if (((int *)(s8 *)hdr)[0x10 / 4]) {
        int lang = mp_player_settings_us.language * 4;
        char *s = (s8 *)hdr + ((LevelDataLoadLang *)((s8 *)hdr + lang))->unk_10;
        int size;
        int i;

        help_box_mp_us.count = *(int *)s;
        s += 4;
        size = *(int *)s;
        s += 4;
        help_messages_mp_us = (struct HelpMessagesMp *)heap;
        size += 3;
        size &= ~3;
        copy_memory_aligned_us(heap, s, size);
        for (i = 0; i < help_box_mp_us.count; i++) {
            int delta = (int)help_messages_mp_us;

            help_messages_mp_us[i].text += delta;
        }
        heap = (char *)(((int)(heap + size) + 0x3F) & 0xFFFFFFC0u);
    }
    D_L39_0025F780_0059F650.mark50 = heap;

    /* section 0x34: the ties */
    {
        struct LevelLoadGameplayRecord6 *s = (struct LevelLoadGameplayRecord6 *)((s8 *)hdr + ((int *)(s8 *)hdr)[(0x34) / 4]);
        int n = *(int *)s;
        char *mark;
        int last;
        int i;

        s = (struct LevelLoadGameplayRecord6 *)&s->unk_10;
        D_001E1260_sda = n;
        if (n >= 0x1000)
            D_001E1260_sda = 0xFFF;
        D_001E1254_sda = (TieBounds *)heap;
        D_001E1264_sda = (unsigned short *)D_L39_0025F780_0059F650.unk_14;
        heap += D_001E1260_sda << 5;
        D_L39_0024CB20 = 0x10000;
        D_L39_0024CB1C = D_L39_002BC840;
        D_L39_0024CB10 = 0;
        D_L39_0024CB14 = 0;
        D_001E1288_sda = 0;
        if (D_001E1260_sda)
            fill_words_us(D_001E1254_sda, 0, D_001E1260_sda << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        D_L39_0024CAEC_0059F650 = (LevelMatrix *)heap;
        heap += D_001E1260_sda << 6;
        if (D_001E1260_sda)
            fill_words_us(D_L39_0024CAEC_0059F650, 0, D_001E1260_sda << 6);
        mark = heap;
        last = -1;
        D_001E1258_sda = D_001E1254_sda + D_001E1260_sda;
        for (i = 0; i < D_001E1260_sda; i++) {
            TieBounds *tie = D_001E1254_sda + i;
            LevelMatrix *m = D_L39_0024CAEC_0059F650 + i;
            int draw;
            int occl;
            float scale;
            float t;
            LevelVec4 *r1;
            LevelVec4 *r2;

            tie->unk_1D = D_L39_002BA840[*(int *)s];
            if (tie->unk_1D != last) {
                tie_classes_mp_us[tie->unk_1D]->first = i;
                tie_classes_mp_us[tie->unk_1D]->counter = 0;
                tie_classes_mp_us[tie->unk_1D]->table = mark;
                last = tie->unk_1D;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            tie_classes_mp_us[tie->unk_1D]->counter++;
            draw = s->unk_04 >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((tie_classes_mp_us[tie->unk_1D]->unk_38 + 3) >> 1) << 2;
            tie->draw = draw;
            tie->unk_18 = 0;
            tie->unk_1A = 0xFFFF;
            tie->unk_16 = 0;
            tie->unk_14 = 0xFFFF;
            tie->unk_1F = 0xFF;
            occl = s->occl;
            m->row[0].q = *(vu0_q *)&s->unk_10;
            m->row[1].q = *(vu0_q *)&s->unk_20;
            m->row[2].q = *(vu0_q *)&s->unk_30;
            m->row[3].q = *(vu0_q *)&s->unk_40;
            s = (struct LevelLoadGameplayRecord6 *)(s->unk_50);
            if (m->row[0].f[0] * (m->row[1].f[1] * m->row[2].f[2] - m->row[1].f[2] * m->row[2].f[1])
                + m->row[1].f[0] * (m->row[0].f[2] * m->row[2].f[1] - m->row[0].f[1] * m->row[2].f[2])
                + m->row[2].f[0] * (m->row[0].f[1] * m->row[1].f[2] - m->row[0].f[2] * m->row[1].f[1]) < 0.0f)
                tie->unk_1E |= 8;
            tie->occl = occl;
            tie->unk_12 = i;
            m->row[3].f[3] = tie_classes_mp_us[tie->unk_1D]->unk_40;
            vec_rotate_by_matrix_us(tie, &tie_classes_mp_us[tie->unk_1D]->sphere, m);
            scale = vec_length_us(&m->row[0]);
            scale = fmax_asm(scale, vec_length_us(r1));
            scale = fmax_asm(scale, vec_length_us(r2));
            tie->bounds.f[3] = tie_classes_mp_us[tie->unk_1D]->sphere.f[3] * scale;
            vec4_scale_us(tie, tie, m->row[3].f[3]);
            vec_add_ba(tie, tie, &m->row[3]);
            (D_L39_0024CAEC_0059F650 + i)->row[0].f[3] = 1.0f / vec_length_us(&(D_L39_0024CAEC_0059F650 + i)->row[0]);
            (D_L39_0024CAEC_0059F650 + i)->row[1].f[3] = 1.0f / vec_length_us(&(D_L39_0024CAEC_0059F650 + i)->row[1]);
            (D_L39_0024CAEC_0059F650 + i)->row[2].f[3] = 1.0f / vec_length_us(&(D_L39_0024CAEC_0059F650 + i)->row[2]);
            tie->unk_18 = *(unsigned short *)s;
            s = (struct LevelLoadGameplayRecord6 *)&s->unk_10;
        }
        fill_words_us(heap, 0, mark - heap);
        heap = (char *)(((int)(mark) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x94: tie groups */
    if (((int *)(s8 *)hdr)[0x94 / 4]) {
        short *s = (short *)((s8 *)hdr + ((int *)(s8 *)hdr)[(0x94) / 4]);
        int idx = *s++;

        while (idx != -1) {
            if (idx < D_001E1260_sda) {
                TieBounds *tie = D_001E1254_sda + idx;
                TieClass *cls = tie_classes_mp_us[tie->unk_1D];
                int n = *s;
                int w = cls->unk_38 + 3;
                char *dst = cls->table + (((w >> 1) * (idx - cls->first)) << 2);

                if (n == (w & 0xFFFE) || ((w & 0xFFFE) == 0x202 && n == 0x200))
                    copy_memory_aligned_us(dst, s + 1, n << 1);
            }
            s += *s + 1;
            idx = *s++;
        }
    }

    /* section 0x38: a relocated pointer table */
    {
        int *s = (int *)((s8 *)hdr + ((int *)(s8 *)hdr)[(0x38) / 4]);
        int n = *s++;
        int size = *s++;
        int *offs;
        char *base;

        s += 2;
        offs = s;
        D_L39_00242B64 = (int *)heap;
        heap += n << 2;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        s += (n + 3) & ~3;
        base = heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n) {
            int i;

            for (i = 0; i < n; i++) {
                if (offs[i] != -1) {
                    D_L39_00242B68 = i + 1;
                    D_L39_00242B64[i] = (int)(base + offs[i]);
                } else {
                    D_L39_00242B64[i] = 0;
                }
            }
        }
        if (size)
            restore_draw_environment_us(base, (char *)(((int)s + 0xF) & ~0xF), size);
    }
    if (D_L39_00242E20 >= 2) {
        int i;

        D_L39_0024CB58[2] = heap;
        heap += 0x80000;
        D_L39_0024CB58[3] = heap;
        heap += 0x80000;
        for (i = 0; i < D_L39_00242E20; i++) {
            if (i == 0) {
                tie_instances_by_view_mp_us[0] = D_001E1254_sda;
                tie_instances_end_by_view_mp_us[0] = D_001E1258_sda;
                D_L39_0024CB98[0] = D_L39_0024CB1C;
            } else {
                tie_instances_by_view_mp_us[i] = (TieBounds *)heap;
                heap += D_001E1260_sda << 5;
                heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
                if (D_001E1260_sda)
                    copy_memory_aligned_us(tie_instances_by_view_mp_us[i], D_001E1254_sda, D_001E1260_sda << 5);
                tie_instances_end_by_view_mp_us[i] = tie_instances_by_view_mp_us[i] + D_001E1260_sda;
                D_L39_0024CB98[i] = heap;
                heap += 0x2000;
            }
            D_L39_0024CB68[i] = D_L39_0024CB10;
            D_L39_0024CB78_0059F650[i] = D_L39_0024CB14;
            D_L39_0024CB88[i] = D_001E1288_sda;
        }
    }
    D_L39_0025F780_0059F650.mark54 = heap;

    /* section 0x40: the shrubs */
    {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x40) / 4]);
        int n = *(int *)s;
        int last;
        int i;
        int j;
        int c;

        D_L39_0024C9F8 = (ShrubBounds *)heap;
        s += 0x10;
        D_L39_0024C9F4_0059F650 = n;
        heap += n << 5;
        if (n)
            fill_words_us(D_L39_0024C9F8, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        D_L39_0024CA00_59F650 = (LevelMatrix *)heap;
        heap += D_L39_0024C9F4_0059F650 << 6;
        if (D_L39_0024C9F4_0059F650)
            fill_words_us(D_L39_0024CA00_59F650, 0, D_L39_0024C9F4_0059F650 << 6);
        D_L39_0024CA04 = (unsigned char *)heap;
        heap += D_L39_0024C9F4_0059F650 * 0x60;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (D_L39_0024C9F4_0059F650)
            fill_words_us(D_L39_0024CA04, 0, D_L39_0024C9F4_0059F650 * 0x60);
        last = -1;
        D_L39_00244990[1] = (int)D_L39_0024CA04;
        D_001E116C_sda = D_L39_0024C9F8 + D_L39_0024C9F4_0059F650;
        for (i = 0; i < D_L39_0024C9F4_0059F650; i++) {
            int cls = D_L39_002B6CA0[*(int *)s];
            ShrubBounds *shrub = D_L39_0024C9F8 + i;
            LevelMatrix *m = D_L39_0024CA00_59F650 + i;
            LevelVec4 *r1;
            LevelVec4 *r2;
            float a, b, scale, t;
            int w, h, r, g, bl;

            shrub->unk_1A = cls;
            if (cls != last) {
                last = cls;
                D_L39_002B6B20_0059F650[cls]->first = shrub;
                D_L39_002B6B20_0059F650[cls]->counter = 0;
            }
            D_L39_002B6B20_0059F650[cls]->counter++;
            shrub->unk_18 = i;
            shrub->unk_10 = ((LevelDataLoadDataView *)s)->unk_04;
            if (shrub->unk_10 < 16.0f)
                shrub->unk_10 = 16.0f;
            shrub->unk_1B = 0;
            shrub->unk_1E = 0xFFFF;
            if (D_L39_002B6B20_0059F650[cls]->unk_1C) {
                shrub->unk_17 = *D_L39_002B6B20_0059F650[cls]->unk_1C;
                t = shrub->unk_17 + 24.0f;
                if (shrub->unk_10 < t)
                    shrub->unk_10 = t;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            m->row[0].q = ((LevelDataLoadDataView *)s)->unk_10;
            m->row[1].q = ((LevelDataLoadDataView *)s)->unk_20;
            m->row[2].q = ((LevelDataLoadDataView *)s)->unk_30;
            m->row[3].q = ((LevelDataLoadDataView *)s)->unk_40;
            m->row[3].f[3] = D_L39_002B6B20_0059F650[cls]->unk_20;
            m->row[2].i[3] = 0;
            s += 0x50;
            if (D_L39_002B6B20_0059F650[cls]->unk_1C && !((int *)D_L39_002B6B20_0059F650[cls]->unk_1C)[7]) {
                a = (vec_length_us(&m->row[0]) + vec_length_us(r1)) * 0.5f;
                b = vec_length_us(r2);
                h = b * 4096.0f;
                w = a * 4096.0f;
                if (h > 0x10000)
                    h = 0x10000;
                if (w > 0x10000)
                    w = 0x10000;
                m->row[2].i[3] = w | (h << 16);
            }
            r = *(int *)s;
            s += 4;
            g = *(int *)s;
            s += 4;
            bl = *(int *)s;
            s += 8;
            g = (g << 8) | 0x80000000;
            m->row[0].i[3] = (bl << 16) | g | r;
            shrub->unk_1C = *(unsigned short *)s;
            s += 0x10;
            vec_rotate_by_matrix_us(shrub, D_L39_002B6B20_0059F650[cls], m);
            scale = vec_length_us(&m->row[0]);
            scale = fmax_asm(scale, vec_length_us(r1));
            scale = fmax_asm(scale, vec_length_us(r2));
            shrub->bounds.f[3] = D_L39_002B6B20_0059F650[cls]->unk_0C * scale;
            vec4_scale_us(shrub, shrub, m->row[3].f[3]);
            vec_add_ba(shrub, shrub, &m->row[3]);
        }
        j = 0;
        while (j < D_L39_0024C9F4_0059F650) {
            unsigned short *q = (unsigned short *)0x70000000;
            int k = 0;

            while (j < D_L39_0024C9F4_0059F650 && k < 0xFA0) {
                *q++ = j;
                k++;
                j++;
            }
            *q = 0xFFFF;
            shrub_lights_apply_us((void *)0x70000000);
        }

        for (c = 0; c < D_L39_0024C9F4_0059F650; c++) {
            unsigned char *q = D_L39_0024CA04 + c * 0x60;
            int r = 0;
            int g = 0;
            int b = 0;
            int texels = 24;
            int k;

            for (k = 0; k < texels; k++) {
                r += q[0];
                g += q[1];
                b += q[2];
                q += 4;
            }
            g /= texels;
            b /= texels;
            r /= texels;
            *(int *)&((ShrubMatriceEntry *)D_L39_0024CA00_59F650)[c].unk_1C = (b << 16) | (g << 8) | r;
        }
    }

    /* section 0x44: another relocated pointer table */
    {
        int *s = (int *)((s8 *)hdr + ((int *)(s8 *)hdr)[(0x44) / 4]);
        int n = *s++;
        int size = *s++;
        int *offs;

        s += 2;
        offs = s;
        D_L39_00242B6C = (int *)heap;
        heap += n << 2;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        s += n;
        tmp = (int)heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n) {
            int i;

            for (i = 0; i < n; i++) {
                if (offs[i] != -1) {
                    D_L39_00242B70 = i + 1;
                    D_L39_00242B6C[i] = tmp + offs[i];
                } else {
                    D_L39_00242B6C[i] = 0;
                }
            }
        }
        if (size)
            restore_draw_environment_us((char *)tmp, (char *)(((int)s + 0xF) & ~0xF), size);
    }

    /* section 8: 32-byte records */
    if (((int *)(s8 *)hdr)[8 / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(8) / 4]);
        int n = *(int *)s;

        D_001E00C0_sda = (LevelCameraRecord *)heap;
        s += 0x10;
        D_001E00C4_sda = n;
        heap += n << 5;
        if (n)
            fill_words_us(D_001E00C0_sda, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        {
            int i;

            for (i = 0; i < D_001E00C4_sda; i++) {
                LevelCameraRecord *e = &D_001E00C0_sda[i];

                e->unk_0C = *(int *)s;
                s += 4;
                e->unk_00 = ((vu0_v4 *) s)->x;
                e->unk_04 = ((vu0_v4 *) s)->y;
                e->unk_08 = ((vu0_v4 *) s)->z;
                s += 0xC;
                e->unk_10 = ((vu0_v4 *) s)->x;
                e->unk_14 = ((vu0_v4 *) s)->y;
                e->unk_18 = ((vu0_v4 *) s)->z;
                s += 0xC;
                e->heap = *(int *)s;
                s += 4;
            }
        }
    }

    /* section 0xC: 0x90-byte records */
    if (((int *)(s8 *)hdr)[0xC / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0xC) / 4]);
        int n = *(int *)s;

        s += 0x10;
        mp_sound_state_us.count = n;
        if (n) {
            int size = n * 0x90;
            int i;

            mp_sound_state_us.table = (LevelSoundInstance *)heap;
            heap += size;
            heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
            fill_words_us(mp_sound_state_us.table, 0, size);
            for (i = 0; i < mp_sound_state_us.count; i++) {
                LevelSoundInstance *e = mp_sound_state_us.table + i;

                copy_memory_aligned_us(e, s, 0x90);
                s += 0x90;
                resolve_lookup_record(e);
            }
        } else {
            mp_sound_state_us.table = 0;
        }
    }

    /* section 0x4C: the mobys */
    D_L39_0025F780_0059F650.mark58 = heap;
    idx = level_toc_buffer_mp_us;
    {
        char *p = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x4C) / 4]);
        int n2;
        int count = 0;
        int n;
        char *next;
        int i;

        n = *(int *)p;
        p += 4;
        n2 = *(int *)p;
        p += 0xC;
        D_001E07CC_sda = (LoadedMoby *)heap;
        fill_words_us(heap, 0, (n + n2) << 8);
        fill_words_us(D_L39_00264AC0, 0, 0xC0);
        fill_words_us(D_L39_00264B80, 0, 0xC0);
        for (i = 0; i < n; i++) {
            int cls;
            int w2;
            int flags;
            int uid;
            int bolts;
            int xp;
            int w9;
            char skip = 0;

            next = p + ((*(int *)p >> 2) << 2);
            p += 4;
            cls = *(int *)p;
            p += 4;
            w2 = *(int *)p;
            p += 4;
            flags = *(int *)p;
            p += 4;
            uid = *(int *)p;
            p += 4;
            bolts = *(int *)p;
            p += 8;
            xp = *(int *)p;
            p += 8;
            w9 = *(int *)p;
            p += 4;
            if (cls >= 0 && w9 > 0 && *(int *)p != 0x1F5 && *(int *)p != 0x200) {
                D_L39_00264AC0[cls][w2] += xp;
                D_L39_00264B80[cls][w2] += bolts;
                skip = 1;
            }
            if (!skip && flags && (flags & 3)) {
                int t = (flags & 1) == 0;

                if (t)
                    skip = 1;
                else
                    skip = 0;
            }
            if (*(int *)p == 0x7D0)
                skip = 1;
            if (skip) {
                idx[i] = -1;
            } else {
                LoadedMoby *m;
                int snap;
                float lift;
                int pv;
                int r;
                int g;
                int b;
                int upd;

                idx[i] = count;
                m = D_001E07CC_sda + count;
                moby_init_us(m, *(int *)p);
                p += 4;
                if (m->oClass == 0) {
                    m->unk_32 = 0;
                    m->unk_30 = 0;
                    m->unk_34 |= 0x41;
                }
                m->uid = uid;
                m->unk_B0 = cls;
                m->unk_B1 = w2 & 0xF;
                if (flags == 0)
                    m->unk_B1 |= 0x80;
                m->bolts = bolts;
                m->xp = xp;
                if (m->pClass)
                    m->scale = ((LevelMobyClass *)m->pClass)->unk_24 * *(float *)p;
                p += 4;
                m->unk_32 = *(unsigned short *)p;
                p += 4;
                m->unk_30 = *(unsigned char *)p;
                p += 0xC;
                m->pos.f[0] = ((vu0_v4 *) p)->x;
                m->pos.f[1] = ((vu0_v4 *) p)->y;
                m->pos.f[2] = ((vu0_v4 *) p)->z;
                p += 0xC;
                m->rot[0] = ((vu0_v4 *) p)->x;
                m->rot[1] = ((vu0_v4 *) p)->y;
                m->rot[2] = ((vu0_v4 *) p)->z;
                p += 0xC;
                m->unk_21 = *(unsigned char *)p;
                p += 4;
                snap = *(int *)p;
                p += 4;
                lift = *(float *)p;
                p += 4;
                if (snap) {
                    float h = raycast_down_height_us(&m->pos, 0, 0, 0.5f);

                    if (0.0f < h)
                        m->pos.f[2] = h + lift;
                }
                p += 4;
                pv = *(int *)p;
                m->unk_36 = 0x7F80;
                p += 4;
                m->heap = pv;
                if (*(int *)p == 0)
                    m->unk_36 = 0;
                p += 4;
                if (m->pClass)
                    ((LevelMobyClass *)m->pClass)->unk_44 |= *(unsigned short *)p;
                m->unk_34 |= *(unsigned short *)p;
                p += 4;
                if (m->pClass)
                    moby_update_bounds_us(m);
                r = *(int *)p;
                p += 4;
                g = *(int *)p;
                p += 4;
                b = *(int *)p;
                p += 4;
                upd = *(int *)p;
                count++;
                moby_pack_render_fields_us(m, (b << 16) + (g << 8) + r, 0, 0, 0);
                m->unk_38 = upd;
                m->unk_7E &= 0xFE;
            }
            p = next;
        }
        {
            int total = (count + n2) << 8;

            mp_level_moby_end_us = D_001E07CC_sda + count;
            mp_level_moby_end_us->state = 0xFF;
            heap += total;
            D_L39_0024C070 = (LoadedMoby *)heap;
            heap += n2 << 8;
            mp_moby_instances_last_us = (LoadedMoby *)((char *)D_001E07CC_sda + total - 0x100);
            D_001E07E4_sda = n2 << 2;
            heap = (char *)moby_pvar_table_init_us(n2, (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u));
            D_L39_0025F780_0059F650.mark5C = heap;
        }
    }

    /* sections 0x60 / 0x5C: pointed-to blobs copied into the heap */
    if (((int *)(s8 *)hdr)[0x60 / 4]) {
        char *pv = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x60) / 4]);
        LevelBlobEntry *tbl = (LevelBlobEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);
        int i;
        LoadedMoby *m;

        for (i = 0; i < D_001E00C4_sda; i++) {
            int k = D_001E00C0_sda[i].heap;

            if (k < 0) {
                D_001E00C0_sda[i].heap = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                D_001E00C0_sda[i].heap = (int)heap;
                restore_draw_environment_us(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (i = 0; i < mp_sound_state_us.count; i++) {
            int k = mp_sound_state_us.table[i].heap;

            if (k < 0) {
                mp_sound_state_us.table[i].heap = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                mp_sound_state_us.table[i].heap = (int)heap;
                restore_draw_environment_us(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (m = D_001E07CC_sda; m != mp_level_moby_end_us; m++) {
            if (m->oClass == 0) {
                m->heap = 0;
            } else {
                int k = m->heap;

                if (k < 0) {
                    m->heap = 0;
                } else {
                    int size = tbl[k].size;
                    char *src = pv + tbl[k].offset;

                    m->heap = (int)heap;
                    restore_draw_environment_us(heap, src, size);
                    tbl[k].offset = (int)heap;
                    heap += size;
                }
            }
        }
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }
    D_L39_0025F780_0059F650.mark60 = heap;

    /* section 0x58: moby references through the blob directory */
    if ((s32)hdr->prev_keyframe) {
        int *q = (int *)((s8 *)hdr + (s32)hdr->prev_keyframe);
        LevelBlobEntry *tbl = (LevelBlobEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= D_L39_0025F780_0059F650.unk_18) {
                int *r = (int *)(x + off);

                if (*r >= 0)
                    *r = idx[*r];
            }
            q += 2;
        }
    }

    /* section 0x64: pointer relocations through the blob directory */
    if ((s32)hdr->update) {
        int *q = (int *)((s8 *)hdr + (s32)hdr->update);
        LevelBlobEntry *tbl = (LevelBlobEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= D_L39_0025F780_0059F650.unk_18) {
                int *r = (int *)(x + off);

                *r += x;
            }
            q += 2;
        }
    }

    /* section 0x50: moby groups */
    fill_words_us(moby_group_table_l39_us, 0, 0x440);
    {
    int off = (s32)hdr->anim_layer;

    D_001E0808_sda = 0;
    if (off) {
        char *q = (s8 *)hdr + off;
        char *base = heap;
        int *offs;
        int n;
        int size;
        int i;

        n = *(int *)q;
        q += 4;
        size = *(int *)q;
        offs = (int *)(q + 0xC);
        heap += size;
        q = (char *)offs + (n << 2);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            restore_draw_environment_us(base, q, size);
        for (i = 0; i < n; i++, offs++) {
            tmp = *offs;
            if (tmp >= 0) {
                int g = (int)(base + tmp);
                unsigned short *src;
                short *dst;

                moby_group_table_l39_us[i] = g;
                src = (unsigned short *)g;
                dst = (short *)src;
                D_001E0808_sda = i + 1;
                do {
                    int id = *src;
                    short t;

                    tmp = *(short *)src;
                    g = (id & 0x7FFF) << 1; /* the entry's slot in the moby index, in two steps */
                    g += (int)idx;
                    tmp &= 0x8000;
                    t = *(short *)g;
                    if (t >= 0)
                        *dst++ = t;
                    if (tmp) {
                        if (moby_group_table_l39_us[i] < (int)dst)
                            dst[-1] |= 0x8000;
                        else
                            moby_group_table_l39_us[i] = 0;
                        break;
                    }
                    src++;
                } while (!tmp);
            }
        }
    }

    }

    /* section 0x54: blob pointers into a copied pool */
    {
    int off = (s32)hdr->first_joint_layer;

    D_L39_0024C09C = D_001E0808_sda;
    D_001E0808_sda += 0x20;
    if (off) {
        struct LevelLoadGameplayRecord6 *q = (struct LevelLoadGameplayRecord6 *)((s8 *)hdr + off);
        char *base = heap;
        LevelBlobEntry *tbl;
        int size;
        int n;
        int i;

        size = *(int *)q;
        q = (struct LevelLoadGameplayRecord6 *)&q->unk_04;
        n = *(int *)q;
        q = (struct LevelLoadGameplayRecord6 *)&q->occl;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            restore_draw_environment_us(base, q, size);
        q = (struct LevelLoadGameplayRecord6 *)((u8 *)q + size);
        tbl = (LevelBlobEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);
        for (i = 0; i < n; i++) {
            int w = *(int *)q;
            int hi = w >> 16;
            int x = tbl[w & 0xFFFF].offset;

            if (x >= D_L39_0025F780_0059F650.unk_18)
                *(int *)(x + hi) = (int)(base + q->unk_04);
            q = (struct LevelLoadGameplayRecord6 *)&q->unk_08;
        }
    }

    }

    /* section 0x78: paths */
    if (hdr->glow_color) {
        char *q = ((s8 *)hdr + hdr->glow_color);
        char *src;
        int size;
        int i;

        D_L39_0024C134 = *(int *)q;
        src = q + *(int *)&((LevelDataLoadData *)q)->unk_04;
        size = *(int *)&((LevelDataLoadData *)q)->unk_08;
        D_001E08A8_sda = heap;
        heap += size;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            restore_draw_environment_us(D_001E08A8_sda, src, size);
        for (i = 0; i < D_L39_0024C134; i++) {
            Path_59F650 *e = (Path_59F650 *)(D_001E08A8_sda + *(int *)q);

            D_L39_00293C40[i] = (char *)e;
            e->unk_04 = 0;
            q += 4;
        }
    }

    /* section 0x7C: rails */
    if (((int *)(s8 *)hdr)[0x7C / 4]) {
        char *q = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x7C) / 4]);
        char *src;
        char *copy;
        int n;
        int size;
        int i;

        n = *(int *)q;
        mp_entry_arg_buffer = n;
        src = q + *(int *)&((LevelDataLoadData *)q)->unk_04;
        size = *(int *)&((LevelDataLoadData *)q)->unk_08;
        D_001E0500_sda = (LevelRail *)heap;
        heap += n << 5;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        for (i = 0; i < mp_entry_arg_buffer; i++) {
            *(vu0_q *)&D_001E0500_sda[i] = *(vu0_q *)q;
            q += 0x10;
            D_001E0500_sda[i].unk_14 = *(int *)q;
            q += 0x10;
        }
        copy = heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            restore_draw_environment_us(copy, src, size);
        for (i = 0; i < mp_entry_arg_buffer; i++) {
            D_001E0500_sda[i].data = copy + *(int *)q;
            q += 4;
        }
    }

    /* section 0x74: clip volumes, 0x90-byte records from 0x80-byte sources */
    if (((int *)(s8 *)hdr)[0x74 / 4]) {
        char *q = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x74) / 4]);
        int n = *(int *)q;
        int i;

        D_L39_0024C11C = heap;
        D_L39_0024C120 = n;
        q += 0x10;
        heap += n * 0x90;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words_us(D_L39_0024C11C, 0, n * 0x90);
        for (i = 0; i < D_L39_0024C120; i++) {
            copy_memory_aligned_us(D_L39_0024C11C + i * 0x90, q, 0x90);
            q += 0x80;
        }
    }

    /* sections 0x68, 0x6C, 0x70: cuboids, spheres and cylinders */
    if ((s32)hdr->pvar) {
        char *q = ((s8 *)hdr + (s32)hdr->pvar);
        int n = *(int *)q;
        int i;

        level_cuboids_mp_us = heap;
        q += 0x10;
        D_L39_0024C104 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words_us(level_cuboids_mp_us, 0, n << 7);
        for (i = 0; i < D_L39_0024C104; i++) {
            copy_memory_aligned_us(level_cuboids_mp_us + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)(s8 *)hdr)[0x6C / 4]) {
        char *q = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x6C) / 4]);
        int n = *(int *)q;
        int i;

        D_L39_0024C124 = heap;
        q += 0x10;
        D_L39_0024C128 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words_us(D_L39_0024C124, 0, n << 7);
        for (i = 0; i < D_L39_0024C128; i++) {
            copy_memory_aligned_us(D_L39_0024C124 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)(s8 *)hdr)[0x70 / 4]) {
        char *q = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x70) / 4]);
        int n = *(int *)q;
        int i;

        D_L39_0024C12C = heap;
        q += 0x10;
        D_L39_0024C130_0059F650 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words_us(D_L39_0024C12C, 0, n << 7);
        for (i = 0; i < D_L39_0024C130_0059F650; i++) {
            copy_memory_aligned_us(D_L39_0024C12C + (i << 7), q, 0x80);
            q += 0x80;
        }
    }

    /* section 0x88 */
    if (((int *)(s8 *)hdr)[0x88 / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x88) / 4]);
        int size = *(int *)s;

        D_L39_0024B9C0 = heap;
        s += 0x10;
        size += 0x4000;
        heap += size;
        copy_memory_aligned_us(D_L39_0024B9C0, s, size);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x80 */
    if (((int *)(s8 *)hdr)[0x80 / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x80) / 4]);
        int n = *(int *)s;

        D_L39_0024BED4 = heap;
        s += 0x10;
        D_L39_0024BED0 = n;
        heap = (char *)(((int)heap + (n << 4) + 0x83F) & 0xFFFFFFC0u);
        if (n)
            copy_memory_aligned_us(D_L39_0024BED4, s, (n << 4) + 0x800);
        else
            copy_memory_aligned_us(D_L39_0024BED4, s, 0x800);
    }

    /* section 0x8C */
    if (((int *)(s8 *)hdr)[0x8C / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x8C) / 4]);
        int n = *(int *)s;

        D_001E0830_sda = heap;
        s += 0x10;
        D_L39_0024C0AC = n;
        heap += n << 5;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            copy_memory_aligned_us(D_001E0830_sda, s, n << 5);
    }
    D_L39_0024C288_0059F650 = heap;
    D_L39_0025F780_0059F650.mark64 = heap;
    heap += 0x20000;
    D_L39_0024C290 = -1;
    D_L39_0024C28C = 0;
    D_001E0A04_sda = 0;
    zero_qwords_us(D_L39_002960C0, 0x200);
    if (current_level_mp_us >= 0)
        mp_transition_state_us.hero_ = 0;

    heap = (char *)(((int)heap + 0xF) & ~0xF);

    /* section 0x98: the group record and its five tables */
    {
        char *s;
        int size;
        int i;

        s = ((s8 *)hdr + hdr->collision);
        mp_level_paths_us = (struct MpLevelPaths *)heap;
        size = *(int *)s;
        heap += size;
        copy_memory_aligned_us(mp_level_paths_us, s + 4, size);
        if ((s8 *)mp_level_paths_us->unk_04)
            mp_level_paths_us->unk_04 += (int)mp_level_paths_us;
        else
            mp_level_paths_us->unk_04 = 0;
        if ((s8 *)mp_level_paths_us->unk_08)
            mp_level_paths_us->unk_08 += (int)mp_level_paths_us;
        else
            mp_level_paths_us->unk_08 = 0;
        if ((s8 *)mp_level_paths_us->unk_0C)
            mp_level_paths_us->unk_0C += (int)mp_level_paths_us;
        else
            mp_level_paths_us->unk_0C = 0;
        if ((s8 *)mp_level_paths_us->unk_10)
            mp_level_paths_us->unk_10 += (int)mp_level_paths_us;
        else
            mp_level_paths_us->unk_10 = 0;
        if ((s8 *)mp_level_paths_us->unk_14)
            mp_level_paths_us->unk_14 += (int)mp_level_paths_us;
        else
            mp_level_paths_us->unk_14 = 0;
        for (i = 0; i < mp_level_paths_us->count; i++) {
            GroupEntry *e;

            e = (GroupEntry *)mp_level_paths_us + i;
            if (e[1].unk_00)
                e[1].unk_0C += (int)(s8 *)mp_level_paths_us->unk_04;
            else
                e[1].unk_0C = 0;
            e = (GroupEntry *)mp_level_paths_us + i;
            if (e[1].unk_02)
                e[1].unk_10 += (int)(s8 *)mp_level_paths_us->unk_08;
            else
                e[1].unk_10 = 0;
            e = (GroupEntry *)mp_level_paths_us + i;
            if (e[1].unk_04)
                e[1].unk_14 += (int)(s8 *)mp_level_paths_us->unk_0C;
            else
                e[1].unk_14 = 0;
            e = (GroupEntry *)mp_level_paths_us + i;
            if (e[1].unk_06)
                e[1].unk_18 += (int)(s8 *)mp_level_paths_us->unk_10;
            else
                e[1].unk_18 = 0;
            e = (GroupEntry *)mp_level_paths_us + i;
            if (e[1].unk_08)
                e[1].unk_1C += (int)(s8 *)mp_level_paths_us->unk_14;
            else
                e[1].unk_1C = 0;
        }
        {
            int bytes;

            D_L39_0024BD48_0059F650 = (int)heap;
            bytes = mp_level_paths_us->count * 0xE0;
            heap += bytes;
            fill_words_us((void *)D_L39_0024BD48_0059F650, 0, bytes);
        }
    }

    if (level_occlusion_data_mp_us && (s32)hdr->guber) {
        int *q = (int *)((s8 *)hdr + (s32)hdr->guber);
        int *q0;
        int n1;
        int n2;
        int n3;
        int bad1 = 1;
        int bad2;

        q0 = q;
        n1 = q[0];
        n2 = q[1];
        n3 = q[2];
        q += 4;
        if (level_chunk_current_mp_us.count) {
            q += n1 * 2;
            if (level_chunk_current_mp_us.unk_18 == n1)
                bad1 = 0;
            level_chunk_current_mp_us.unk_1C = bad1 == 0;
        } else if (D_001E1214_sda == n1) {
            int i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (((Tfrag *)D_001E1210_sda)[i].unk_3D != q[1])
                    bad1 = 1;
                q += 2;
            }
        } else {
            q += n1 * 2;
        }
        bad2 = 1;
        if (D_001E1258_sda - D_001E1254_sda == n2) {
            int i;

            bad2 = 0;
            for (i = 0; i < n2; i++) {
                int id = (unsigned short)q[1];

                if (D_001E1254_sda[i].occl != id)
                    bad2 = 1;
                q += 2;
            }
        } else {
            q += n2 * 2;
        }
        {
            LoadedMoby *m;
            unsigned short *table;
            int i;

            table = D_001E1264_sda + 0x78000;
            fill_words_us(table, -1, 0x10000);
            for (i = 0; i < n3; i++) {
                if ((unsigned)(q[i * 2 + 1] + 0x4000) < 0x8000)
                    table[q[i * 2 + 1] + 0x4000] = q[i * 2];
            }
            for (m = D_001E07CC_sda; m->state != 0xFF; m++) {
                if (m->unk_36 != 0x7F80) {
                    if ((unsigned)(m->uid + 0x4000) < 0x8000) {
                        short v = table[m->uid + 0x4000];

                        if (v < 0)
                            m->unk_36 = 0x7F80;
                        else
                            m->unk_36 = ((v >> 3) << 8) | (1 << (v & 7));
                    } else {
                        m->unk_36 = 0x7F80;
                    }
                }
            }
        }
        if (bad1) {
            if (D_001E1214_sda > 0) {
                unsigned short *e = (unsigned short *)(D_001E1210_sda + 0x3A);
                int left = D_001E1214_sda;

                do {
                    *e = 0x7F80;
                    e = (unsigned short *)((char *)e + 0x40);
                } while (--left);
            }
        } else if (level_chunk_current_mp_us.count) {
            int i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                level_chunk_current_mp_us.bits[i] = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        } else {
            int i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                ((Tfrag *)D_001E1210_sda)[i].unk_3A = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        if (bad2) {
            TieBounds *t;
            unsigned short *table;
            int i;

            table = D_001E1264_sda + 0x78000;
            q = &q0[n1 * 2 + 4];
            fill_words_us(table, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((unsigned)q[i * 2 + 1] < 0x4000)
                    table[q[i * 2 + 1]] = q[i * 2];
            }
            for (t = D_001E1254_sda; t != D_001E1258_sda; t++) {
                int id = t->occl;

                if ((unsigned)id < 0x4000) {
                    short v = table[id];

                    if (v < 0)
                        t->occl = 0x7F80;
                    else
                        t->occl = ((v >> 3) << 8) | (1 << (v & 7));
                } else {
                    t->occl = 0x7F80;
                }
            }
        } else {
            int i;

            q = &q0[n1 * 2 + 4];
            for (i = 0; i < n2; i++) {
                int w = q[0];

                D_001E1254_sda[i].occl = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        D_001E0404_sda = 2;
    } else {
        LoadedMoby *moby;
        TieBounds *tie;

        for (moby = D_001E07CC_sda; moby != mp_moby_instances_last_us; moby++)
            moby->unk_36 = 0x7F80;
        for (tie = D_001E1254_sda; tie != D_001E1258_sda; tie++)
            tie->occl = 0x7F80;
        if (D_001E1214_sda > 0) {
            unsigned short *e = (unsigned short *)(D_001E1210_sda + 0x3A);
            int left = D_001E1214_sda;

            do {
                *e = 0x7F80;
                e = (unsigned short *)((char *)e + 0x40);
            } while (--left);
        }
        D_001E0404_sda = 0;
        level_chunk_current_mp_us.unk_1C = 0;
    }
    if (D_L39_00242E20 >= 2) {
        int i;

        for (i = 1; i < D_L39_00242E20; i++) {
            int j;

            for (j = 0; j < D_001E1260_sda; j++)
                tie_instances_by_view_mp_us[i][j].occl = tie_instances_by_view_mp_us[0][j].occl;
        }
    }
    reset_draw_queues_us();
    cameras_level_init_mp();
    camera_update_all_mp();
    pad_history_clear(0);
    projectile_fx_init_mp();
    entity_slots_reset();
    font_color_codes_on_level();
    rocket_moby_list_mp_us = 0;
    {
        int i;

        for (i = 7; i >= 0; i--)
            player_mine_lists_mp_us[i].unk_00 = 0;
    }
    D_L39_00243338 = 0xE0;
    D_L39_00243340 = 0xE0;
    D_L39_00243344 = 0xE0;
    D_L39_00243348 = 0xE0;
    D_L39_0024334C = 0xE0;
    D_L39_00294438[0] = 0;
    mp_stream_reset_wait_frames = 0;
    D_L39_0024C1C0 = 0;
    frame_count_mp_us = 0;
    D_001E04A4_sda = 0;
    screen_fade_in_start(0, 8.0f);
    switch (current_level_mp_us) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        D_001E0230_sda = D_L39_00242658;
        break;
    default:
        D_001E0230_sda = D_L39_00242628;
        break;
    }
    D_L39_00242688 = D_001E0230_sda;
    return heap;
}
/* localdecomp:end func_L39_0059F650 */
