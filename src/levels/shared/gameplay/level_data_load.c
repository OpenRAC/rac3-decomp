#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/gameplay/level_data_load.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/boot_elf_records.h"
#include "structs/shared_collision_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/collision_types.h"
#include "structs/globals_movie.h"
#include "structs/gameplay_types.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A12B8 */


typedef struct {
    /* 0x00 */ void *moby;
    /* 0x04 */ char pad04[0x3C];
    /* 0x40 */ int unk_40;
    /* 0x44 */ int unk_44;
    /* 0x48 */ int unk_48;
} Sel_5A12B8;


extern int *D_L39_002429E4;
extern int D_L39_002429E8;
extern int *D_L39_002429EC;
extern int D_L39_002429F0;
extern int D_L39_0024BC48;
extern struct MpLevelPaths *mp_level_paths;
extern char *level_clip_volumes;   /* clip volumes, 0x90 bytes each */
extern int level_clip_volume_count;
extern char *mp_level_cuboids;   /* cuboids */
extern int level_cuboid_count;
extern char *level_spheres;   /* spheres */
extern int level_sphere_count;
extern char *level_cylinders;   /* cylinders */
extern int level_cylinder_count;
extern int level_path_count;     /* path count */
extern char *level_path_data;   /* path data */
extern LevelRail *level_rails;
extern int level_rail_count;
extern char *particle_array;
extern int D_L39_0024C18C;
extern int particle_last_index;
extern int D_L39_0024C194;

extern struct MemorySlotsMp memory_slots_mp;
extern struct DiscToc disc_toc_mp;
extern char *level_data_compressed_mp;
extern char game_camera[];
extern char moby_anim_layers[];
extern struct MpPlayerSettings mp_player_settings;
extern float frame_time_scale_mp;
extern struct CollResult coll_result;
extern char vram_upload_buffer_mp[];
extern char D_L39_0024BBC0[];
extern char D_L39_00276720[];
extern char D_L39_00292720[];
extern struct MpViewContext mp_view_context;
extern unsigned char fog_red;
extern unsigned char fog_green;
extern unsigned char fog_blue;
extern float fog_near_distance_mp;
extern float fog_far_distance_mp;
extern float fog_near_intensity_mp;
extern float fog_far_intensity_mp;
extern int non_flat_gravity_mp;
extern float level_death_height;
extern float overlay_camera_focus_mp;
extern float overlay_camera_focus_y_mp;
extern float overlay_camera_focus_z_mp;
extern float D_L39_0024BC5C;
extern Sel_5A12B8 D_L39_001FC340;
extern Tutorial level_chunk_current;
extern int mp_level_sound_count;
extern int D_L39_0024CA34;
extern float D_L39_0024C9D0;
extern float D_L39_0024C908;
extern int D_L39_0024BF90;
extern int D_L39_0024C198;
extern char mp_scene_vif0_chain[];
extern char point_lights[];
extern char point_light_piece_lists_mp[];
extern char directional_lights_mp[];
extern int D_L39_0024BDD8;
extern char D_L39_002651C0[];
extern char D_L39_002653C0[];
extern int tfrag_record_count_mp;
extern char *tfrag_records_mp;
extern struct HelpBoxMp help_box_mp;
extern struct HelpMessagesMp *help_messages_mp;
extern int tie_total;
extern TieBounds *tie_bounds;
extern TieBounds *tie_instances_end_mp;
extern LevelMatrix *tie_instance_matrices_mp;
extern int D_L39_0024CA20;
extern const int mp_split_view_count;
extern char *D_L39_0024CA58[];
extern TieBounds *tie_bounds_views[];
extern TieBounds *tie_instances_end_by_view_mp[];
extern char *D_L39_0024CA98[];
extern int D_L39_0024CA68[];
extern int D_L39_0024CA78[];
extern int D_L39_0024CA88[];
extern char *D_L39_0024CA1C;
extern char D_L39_002BC740[];
extern int D_L39_0024CA10;
extern int D_L39_0024CA14;
extern int D_L39_0024CA18;
extern TieClass *tie_classes_mp[];
extern unsigned char tie_class_slot_table[];
extern ShrubBounds *shrub_instances;
extern int shrub_total;
extern LevelMatrix *shrub_matrices;
extern unsigned char *shrub_colors;
extern ShrubBounds *shrub_instances_end_mp;
extern int D_L39_00244810[];
extern struct ShrubClasses *shrub_classes[];
extern unsigned char shrub_class_slot_table[];
extern LevelCameraRecord *level_cameras_mp;
extern int level_camera_count_mp;
extern SoundSystem mp_sound_block;
extern int cuboid_reward_xp[][3];
extern int cuboid_reward_bolts[][3];
extern struct Moby *mp_moby_instances;
extern struct Moby *mp_level_moby_end;
extern struct Moby *moby_dynamic_start_mp;
extern struct Moby *mp_moby_instances_last;
extern int D_L39_0024BF74;
extern int moby_pvar_table_init(int, char *);
extern short level_toc_buffer_mp[];
extern int current_level_mp;
extern int moby_group_table[];
extern int moby_group_last_index;
extern int D_L39_0024BF9C;
extern char *level_path_table_mp[];
extern char *D_L39_0024B8C0;
extern char *D_L39_0024BDD4;
extern int D_L39_0024BDD0;
extern char *environment_points_mp;
extern int environment_point_count_mp;
extern char D_L39_00295FC0[];
extern int level_occlusion_data;
extern unsigned short *D_L39_0024C9F4;
extern int level_occlusion_mode;
extern short rocket_moby_list_mp;
extern short D_L39_00294338[];
extern short D_L39_0024C080;
extern short D_L39_0024C0C0;
extern struct PlayerMineListsMp player_mine_lists_mp[];
extern int frame_count_mp;
extern int D_L39_0024BC34;
extern int D_L39_002431F8;
extern int D_L39_00243200;
extern int D_L39_00243204;
extern int D_L39_00243208;
extern int D_L39_0024320C;
extern char D_L39_002424D8[] __attribute__((section(".sdata")));
extern char D_L39_002424A8[] __attribute__((section(".sdata")));
extern char *D_L39_0024B9C0;
extern char *D_L39_00242508;

extern int disc_read(void *, int, int);
extern void mp_flush_cache(int);
extern void wad_decompress(void *, void *);
extern void fill_words(void *, int, int);
extern void anim_pose_slots_clear(void);
extern void set_video_timing_mp(int);
extern void zero_qwords(void *, int);
extern void fog_apply(int);
extern void gfx_set_fill_color(int, int, int);
extern void vif0_send_chain(void *);
extern void copy_memory_aligned(void *, void *, int);
extern void tfrag_lights_apply(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern float vec_length(void *);
extern void vec4_scale(void *, void *, float);
#include "vu0.h"
extern void copy_qwords(void *, void *, int);
extern void shrub_lights_apply(void *);
extern void resolve_lookup_record(void *);
extern void moby_init(void *, int);
extern float raycast_down_height_front(void *, int, int, float);
extern void moby_update_bounds(void *);
extern void moby_pack_render_fields(void *, int, int, int, int);
extern void reset_draw_queues(void);
extern void cameras_level_init_mp(void);
extern void camera_update_all_mp(void);
extern void pad_history_clear(int);
extern void projectile_fx_init_mp(void);
extern void entity_slots_reset(void);
extern void font_color_codes_on_level(void);
extern void screen_fade_in_start(int, float);


/* Unpacks the level's data image into the level heap and sets up everything it describes: header
   settings, help text, ties, shrubs, mobys and their private data, paths, rails, trigger volumes
   and groups. When reload is zero it first reads the compressed image from disc. */
char *level_data_load(int reload)
{
    struct Moby *level_data = memory_slots_mp.data;
    char *heap = memory_slots_mp.heap;
    short *moby_index_map; /* moby index by file order */
    int tmp; /* scratch int: section 0x44's data base, a group's offset and end flag in the group loop */
    struct LevelDataLoadRecord5 *p;

    if (!reload) {
        disc_read(heap, disc_toc_mp.unk_79C0 + disc_toc_mp.unk_79A4, disc_toc_mp.unk_79C4);
        level_data_compressed_mp = heap;
    }
    mp_flush_cache(0);
    wad_decompress(level_data_compressed_mp, level_data);
    mp_flush_cache(0);
    fill_words(game_camera, 0, 0x190);
    fill_words(moby_anim_layers, 0, 0x600);
    anim_pose_slots_clear();
    if (mp_player_settings.pal) {
        if (frame_time_scale_mp == 1.0f)
            set_video_timing_mp(1);
    } else {
        if (frame_time_scale_mp != 1.0f)
            set_video_timing_mp(0);
    }
    coll_result.joint_places = vram_upload_buffer_mp;
    coll_result.posed_mobys = D_L39_0024BBC0;
    coll_result.next_posed_moby = 0;
    coll_result.flags = 0;
    coll_result.next_hit = 0;
    zero_qwords(D_L39_00276720, 0x1C000);
    zero_qwords(D_L39_00292720, 0xC0);

    /* section 0: the level header */
    p = ((s8 *)level_data + ((int *)level_data)[(0) / 4]);
    mp_view_context.red = *(int *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    mp_view_context.green = *(int *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    mp_view_context.blue = *(int *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    fog_red = *(unsigned char *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    fog_green = *(unsigned char *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    fog_blue = *(unsigned char *)p;
    p = (struct LevelDataLoadRecord5 *)&p->unk_04;
    fog_near_distance_mp = *(float *)p;
    fog_far_distance_mp = *(float *)&p->unk_04;
    fog_near_intensity_mp = *(float *)&p->unk_08;
    fog_far_intensity_mp = *(float *)&p->unk_0C;
    level_death_height = *(float *)&p->unk_10;
    non_flat_gravity_mp = 0;
    p = (struct LevelDataLoadRecord5 *)&p->unk_14;
    if (*(int *)p) {
        non_flat_gravity_mp = 1;
        overlay_camera_focus_mp = *(float *)&p->unk_04;
        overlay_camera_focus_y_mp = *(float *)&p->unk_08;
        overlay_camera_focus_z_mp = *(float *)&p->unk_0C;
        D_L39_0024BC5C = 1.0f;
    }
    p = (struct LevelDataLoadRecord5 *)(p->unk_20);
    D_L39_001FC340.unk_40 = *(int *)p;
    D_L39_001FC340.unk_44 = *(int *)&p->unk_04;
    D_L39_001FC340.unk_48 = *(int *)&p->unk_08;
    level_chunk_current.count = 0;
    p = (struct LevelDataLoadRecord5 *)&p->unk_10;
    if (*(int *)&p->unk_0C) {
        int i;

        level_chunk_current.count = *(int *)&p->unk_0C;
        for (i = 0; i < level_chunk_current.count; i++) {
            float *e = (float *)((char *)&level_chunk_current + (i << 4));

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
    mp_level_sound_count = *(int *)p;
    fog_apply(0);
    D_L39_0024C9D0 = 983040.0f;
    D_L39_0024C908 = 500.0f;
    D_L39_0024CA34 = 0x3C0;
    D_L39_0024BF90 = 0x3C0;
    D_L39_0024C198 = 0x7D0000;
    gfx_set_fill_color(mp_view_context.red, mp_view_context.green, mp_view_context.blue);
    vif0_send_chain(mp_scene_vif0_chain);
    zero_qwords(point_lights, 0x100);
    zero_qwords(point_light_piece_lists_mp, 0x180);
    zero_qwords(directional_lights_mp, 0x400);

    /* section 4: up to twelve 64-byte records */
    {
        char *s = ((s8 *)level_data + ((int *)level_data)[(4) / 4]);
        int n = *(int *)s;

        s += 0x10;
        if (n >= 12)
            n = 12;
        if (n)
            copy_memory_aligned(directional_lights_mp, s, n << 6);
    }

    /* section 0x84 */
    if (((int *)level_data)[0x84 / 4]) {
        char *s = ((s8 *)level_data + ((int *)level_data)[(0x84) / 4]);
        int n = *(int *)s;

        s += 0x10;
        D_L39_0024BDD8 = n;
        if (n) {
            char *entries;
            int i;

            copy_memory_aligned(D_L39_002651C0, s, n << 4);
            entries = D_L39_002653C0;
            copy_memory_aligned(entries, s + (D_L39_0024BDD8 << 4), D_L39_0024BDD8 << 7);
            for (i = 0; i < D_L39_0024BDD8; i++) {
                struct LevelLoadGameplayRecord *e = (struct LevelLoadGameplayRecord *)(entries + (i << 7));

                if (e->unk_48 < 0)
                    e->unk_48 = 11;
                if (e->unk_4C < 0)
                    e->unk_4C = 11;
            }
        }
    } else {
        D_L39_0024BDD8 = 0;
    }
    {
        int i;

        for (i = 0; i < tfrag_record_count_mp; i++)
            ((Tfrag *)tfrag_records_mp)[i].unk_36 = 0xFFFF;
    }
    {
        int i = 0;

        while (i < tfrag_record_count_mp) {
            /* Batches of tfrag indices, 0xFFFF-terminated, built in scratchpad. */
            unsigned short *q = (unsigned short *)0x70003000;
            int k = 0;

            while (k < 0x3FF && i < tfrag_record_count_mp) {
                *q++ = i;
                k++;
                i++;
            }
            *q = 0xFFFF;
            tfrag_lights_apply((void *)0x70003000);
        }
    }
    memory_slots_mp.mark4_c = heap;

    /* section 0x10: the help text of the current language (D_001A7BB2[2]) */
    if (((int *)level_data)[0x10 / 4]) {
        int lang = mp_player_settings.language * 4;
        char *s = (s8 *)level_data + ((LevelDataLoadLang *)((s8 *)level_data + lang))->unk_10;
        int size;
        int i;

        help_box_mp.count = *(int *)s;
        s += 4;
        size = *(int *)s;
        s += 4;
        help_messages_mp = (struct HelpMessagesMp *)heap;
        size += 3;
        size &= ~3;
        copy_memory_aligned(heap, s, size);
        for (i = 0; i < help_box_mp.count; i++) {
            int delta = (int)help_messages_mp;

            help_messages_mp[i].text += delta;
        }
        heap = (char *)(((int)(heap + size) + 0x3F) & 0xFFFFFFC0u);
    }
    memory_slots_mp.mark50 = heap;

    /* section 0x34: the ties */
    {
        struct LevelLoadGameplayRecord6 *s = (struct LevelLoadGameplayRecord6 *)((s8 *)level_data + ((int *)level_data)[(0x34) / 4]);
        int n = *(int *)s;
        char *mark;
        int last;
        int i;

        s = (struct LevelLoadGameplayRecord6 *)&s->unk_10;
        tie_total = n;
        if (n >= 0x1000)
            tie_total = 0xFFF;
        tie_bounds = (TieBounds *)heap;
        D_L39_0024C9F4 = (unsigned short *)(s32)memory_slots_mp.unk_14;
        heap += tie_total << 5;
        D_L39_0024CA20 = 0x10000;
        D_L39_0024CA1C = D_L39_002BC740;
        D_L39_0024CA10 = 0;
        D_L39_0024CA14 = 0;
        D_L39_0024CA18 = 0;
        if (tie_total)
            fill_words(tie_bounds, 0, tie_total << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        tie_instance_matrices_mp = (LevelMatrix *)heap;
        heap += tie_total << 6;
        if (tie_total)
            fill_words(tie_instance_matrices_mp, 0, tie_total << 6);
        mark = heap;
        last = -1;
        tie_instances_end_mp = tie_bounds + tie_total;
        for (i = 0; i < tie_total; i++) {
            TieBounds *tie = tie_bounds + i;
            LevelMatrix *m = tie_instance_matrices_mp + i;
            int draw;
            int occl;
            float scale;
            float t;
            LevelVec4 *r1;
            LevelVec4 *r2;

            tie->unk_1D = tie_class_slot_table[*(int *)s];
            if (tie->unk_1D != last) {
                tie_classes_mp[tie->unk_1D]->first = i;
                tie_classes_mp[tie->unk_1D]->counter = 0;
                tie_classes_mp[tie->unk_1D]->table = mark;
                last = tie->unk_1D;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            tie_classes_mp[tie->unk_1D]->counter++;
            draw = s->unk_04 >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((tie_classes_mp[tie->unk_1D]->unk_38 + 3) >> 1) << 2;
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
            m->row[3].f[3] = tie_classes_mp[tie->unk_1D]->unk_40;
            vec_rotate_by_matrix(tie, &tie_classes_mp[tie->unk_1D]->sphere, m);
            scale = vec_length(&m->row[0]);
            scale = fmax_asm(scale, vec_length(r1));
            scale = fmax_asm(scale, vec_length(r2));
            tie->bounds.f[3] = tie_classes_mp[tie->unk_1D]->sphere.f[3] * scale;
            vec4_scale(tie, tie, m->row[3].f[3]);
            vec_add_ba(tie, tie, &m->row[3]);
            (tie_instance_matrices_mp + i)->row[0].f[3] = 1.0f / vec_length(&(tie_instance_matrices_mp + i)->row[0]);
            (tie_instance_matrices_mp + i)->row[1].f[3] = 1.0f / vec_length(&(tie_instance_matrices_mp + i)->row[1]);
            (tie_instance_matrices_mp + i)->row[2].f[3] = 1.0f / vec_length(&(tie_instance_matrices_mp + i)->row[2]);
            tie->unk_18 = *(unsigned short *)s;
            s = (struct LevelLoadGameplayRecord6 *)&s->unk_10;
        }
        fill_words(heap, 0, mark - heap);
        heap = (char *)(((int)(mark) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x94: tie groups */
    if (((int *)level_data)[0x94 / 4]) {
        short *s = (short *)((s8 *)level_data + ((int *)level_data)[(0x94) / 4]);
        int moby_index_map = *s++;

        while (moby_index_map != -1) {
            if (moby_index_map < tie_total) {
                TieBounds *tie = tie_bounds + moby_index_map;
                TieClass *cls = tie_classes_mp[tie->unk_1D];
                int n = *s;
                int w = cls->unk_38 + 3;
                char *dst = cls->table + (((w >> 1) * (moby_index_map - cls->first)) << 2);

                if (n == (w & 0xFFFE) || ((w & 0xFFFE) == 0x202 && n == 0x200))
                    copy_memory_aligned(dst, s + 1, n << 1);
            }
            s += *s + 1;
            moby_index_map = *s++;
        }
    }

    /* section 0x38: a relocated pointer table */
    {
        int *s = (int *)((s8 *)level_data + ((int *)level_data)[(0x38) / 4]);
        int n = *s++;
        int size = *s++;
        int *offs;
        char *base;

        s += 2;
        offs = s;
        D_L39_002429E4 = (int *)heap;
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
                    D_L39_002429E8 = i + 1;
                    D_L39_002429E4[i] = (int)(base + offs[i]);
                } else {
                    D_L39_002429E4[i] = 0;
                }
            }
        }
        if (size)
            copy_qwords(base, (char *)(((int)s + 0xF) & ~0xF), size);
    }
    if (mp_split_view_count >= 2) {
        int i;

        D_L39_0024CA58[2] = heap;
        heap += 0x80000;
        D_L39_0024CA58[3] = heap;
        heap += 0x80000;
        for (i = 0; i < mp_split_view_count; i++) {
            if (i == 0) {
                tie_bounds_views[0] = tie_bounds;
                tie_instances_end_by_view_mp[0] = tie_instances_end_mp;
                D_L39_0024CA98[0] = D_L39_0024CA1C;
            } else {
                tie_bounds_views[i] = (TieBounds *)heap;
                heap += tie_total << 5;
                heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
                if (tie_total)
                    copy_memory_aligned(tie_bounds_views[i], tie_bounds, tie_total << 5);
                tie_instances_end_by_view_mp[i] = tie_bounds_views[i] + tie_total;
                D_L39_0024CA98[i] = heap;
                heap += 0x2000;
            }
            D_L39_0024CA68[i] = D_L39_0024CA10;
            D_L39_0024CA78[i] = D_L39_0024CA14;
            D_L39_0024CA88[i] = D_L39_0024CA18;
        }
    }
    memory_slots_mp.mark54 = heap;

    /* section 0x40: the shrubs */
    {
        char *s = ((s8 *)level_data + ((int *)level_data)[(0x40) / 4]);
        int n = *(int *)s;
        int last;
        int i;
        int j;
        int c;

        shrub_instances = (ShrubBounds *)heap;
        s += 0x10;
        shrub_total = n;
        heap += n << 5;
        if (n)
            fill_words(shrub_instances, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        shrub_matrices = (LevelMatrix *)heap;
        heap += shrub_total << 6;
        if (shrub_total)
            fill_words(shrub_matrices, 0, shrub_total << 6);
        shrub_colors = (unsigned char *)heap;
        heap += shrub_total * 0x60;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (shrub_total)
            fill_words(shrub_colors, 0, shrub_total * 0x60);
        last = -1;
        D_L39_00244810[1] = (int)shrub_colors;
        shrub_instances_end_mp = shrub_instances + shrub_total;
        for (i = 0; i < shrub_total; i++) {
            int cls = shrub_class_slot_table[*(int *)s];
            ShrubBounds *shrub = shrub_instances + i;
            LevelMatrix *m = shrub_matrices + i;
            LevelVec4 *r1;
            LevelVec4 *r2;
            float a, b, scale, t;
            int w, h, r, g, bl;

            shrub->unk_1A = cls;
            if (cls != last) {
                last = cls;
                *(ShrubBounds **)&shrub_classes[cls]->first = shrub;
                shrub_classes[cls]->counter = 0;
            }
            shrub_classes[cls]->counter++;
            shrub->unk_18 = i;
            shrub->unk_10 = ((LevelDataLoadDataView *)s)->unk_04;
            if (shrub->unk_10 < 16.0f)
                shrub->unk_10 = 16.0f;
            shrub->unk_1B = 0;
            shrub->unk_1E = 0xFFFF;
            if (shrub_classes[cls]->unk_1C) {
                shrub->unk_17 = *shrub_classes[cls]->unk_1C;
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
            m->row[3].f[3] = shrub_classes[cls]->unk_20;
            m->row[2].i[3] = 0;
            s += 0x50;
            if (shrub_classes[cls]->unk_1C && !((int *)shrub_classes[cls]->unk_1C)[7]) {
                a = (vec_length(&m->row[0]) + vec_length(r1)) * 0.5f;
                b = vec_length(r2);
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
            vec_rotate_by_matrix(shrub, shrub_classes[cls], m);
            scale = vec_length(&m->row[0]);
            scale = fmax_asm(scale, vec_length(r1));
            scale = fmax_asm(scale, vec_length(r2));
            shrub->bounds.f[3] = shrub_classes[cls]->unk_0C * scale;
            vec4_scale(shrub, shrub, m->row[3].f[3]);
            vec_add_ba(shrub, shrub, &m->row[3]);
        }
        j = 0;
        while (j < shrub_total) {
            unsigned short *q = (unsigned short *)0x70000000;
            int k = 0;

            while (j < shrub_total && k < 0xFA0) {
                *q++ = j;
                k++;
                j++;
            }
            *q = 0xFFFF;
            shrub_lights_apply((void *)0x70000000);
        }

        for (c = 0; c < shrub_total; c++) {
            unsigned char *q = shrub_colors + c * 0x60;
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
            *(int *)&((ShrubMatriceEntry *)shrub_matrices)[c].unk_1C = (b << 16) | (g << 8) | r;
        }
    }

    /* section 0x44: another relocated pointer table */
    {
        int *s = (int *)((s8 *)level_data + ((int *)level_data)[(0x44) / 4]);
        int n = *s++;
        int size = *s++;
        int *offs;

        s += 2;
        offs = s;
        D_L39_002429EC = (int *)heap;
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
                    D_L39_002429F0 = i + 1;
                    D_L39_002429EC[i] = tmp + offs[i];
                } else {
                    D_L39_002429EC[i] = 0;
                }
            }
        }
        if (size)
            copy_qwords((char *)tmp, (char *)(((int)s + 0xF) & ~0xF), size);
    }

    /* section 8: 32-byte records */
    if (((int *)level_data)[8 / 4]) {
        char *s = ((s8 *)level_data + ((int *)level_data)[(8) / 4]);
        int n = *(int *)s;

        level_cameras_mp = (LevelCameraRecord *)heap;
        s += 0x10;
        level_camera_count_mp = n;
        heap += n << 5;
        if (n)
            fill_words(level_cameras_mp, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        {
            int i;

            for (i = 0; i < level_camera_count_mp; i++) {
                LevelCameraRecord *e = &level_cameras_mp[i];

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
    if (((int *)level_data)[0xC / 4]) {
        char *s = ((s8 *)level_data + ((int *)level_data)[(0xC) / 4]);
        int n = *(int *)s;

        s += 0x10;
        mp_sound_block.count = n;
        if (n) {
            int size = n * 0x90;
            int i;

            mp_sound_block.table = (LevelSoundInstance *)heap;
            heap += size;
            heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
            fill_words(mp_sound_block.table, 0, size);
            for (i = 0; i < mp_sound_block.count; i++) {
                LevelSoundInstance *e = mp_sound_block.table + i;

                copy_memory_aligned(e, s, 0x90);
                s += 0x90;
                resolve_lookup_record(e);
            }
        } else {
            mp_sound_block.table = 0;
        }
    }

    /* section 0x4C: the mobys */
    memory_slots_mp.mark58 = heap;
    moby_index_map = level_toc_buffer_mp;
    {
        char *p = ((s8 *)level_data + ((int *)level_data)[(0x4C) / 4]);
        int n2;
        int count = 0;
        int n;
        char *next;
        int i;

        n = *(int *)p;
        p += 4;
        n2 = *(int *)p;
        p += 0xC;
        mp_moby_instances = (struct Moby *)heap;
        fill_words(heap, 0, (n + n2) << 8);
        fill_words(cuboid_reward_xp, 0, 0xC0);
        fill_words(cuboid_reward_bolts, 0, 0xC0);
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
                cuboid_reward_xp[cls][w2] += xp;
                cuboid_reward_bolts[cls][w2] += bolts;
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
                moby_index_map[i] = -1;
            } else {
                struct Moby *m;
                int snap_to_ground;
                float ground_offset;
                int pv;
                int r;
                int g;
                int b;
                int upd;

                moby_index_map[i] = count;
                m = mp_moby_instances + count;
                moby_init(m, *(int *)p);
                p += 4;
                if (m->oclass == 0) {
                    m->draw_dist = 0;
                    m->update_dist = 0;
                    m->mode_flags |= 0x41;
                }
                m->uid = uid;
                m->mission = cls;
                m->bolt_source = w2 & 0xF;
                if (flags == 0)
                    m->bolt_source |= 0x80;
                m->bolts = bolts;
                m->xp = xp;
                if ((s8 *)m->pclass)
                    m->scale = ((LevelMobyClass *)m->pclass)->unk_24 * *(float *)p;
                p += 4;
                m->draw_dist = *(unsigned short *)p;
                p += 4;
                m->update_dist = *(unsigned char *)p;
                p += 0xC;
                m->position.x = ((vu0_v4 *) p)->x;
                m->position.y = ((vu0_v4 *) p)->y;
                m->position.z = ((vu0_v4 *) p)->z;
                p += 0xC;
                m->rotation.x = ((vu0_v4 *) p)->x;
                m->rotation.y = ((vu0_v4 *) p)->y;
                m->rotation.z = ((vu0_v4 *) p)->z;
                p += 0xC;
                m->group = *(unsigned char *)p;
                p += 4;
                snap_to_ground = *(int *)p;
                p += 4;
                ground_offset = *(float *)p;
                p += 4;
                if (snap_to_ground) {
                    float h = raycast_down_height_front(&m->position, 0, 0, 0.5f);

                    if (0.0f < h)
                        m->position.z = h + ground_offset;
                }
                p += 4;
                pv = *(int *)p;
                m->occlusion = 0x7F80;
                p += 4;
                *(s32 *)&m->pvar = pv;
                if (*(int *)p == 0)
                    m->occlusion = 0;
                p += 4;
                if ((s8 *)m->pclass)
                    ((LevelMobyClass *)m->pclass)->unk_44 |= *(unsigned short *)p;
                m->mode_flags |= *(unsigned short *)p;
                p += 4;
                if ((s8 *)m->pclass)
                    moby_update_bounds(m);
                r = *(int *)p;
                p += 4;
                g = *(int *)p;
                p += 4;
                b = *(int *)p;
                p += 4;
                upd = *(int *)p;
                count++;
                moby_pack_render_fields(m, (b << 16) + (g << 8) + r, 0, 0, 0);
                *(s32 *)&m->unk_38 = upd;
                m->armor_tint &= 0xFE;
            }
            p = next;
        }
        {
            int total = (count + n2) << 8;

            mp_level_moby_end = mp_moby_instances + count;
            mp_level_moby_end->state = 0xFF;
            heap += total;
            moby_dynamic_start_mp = (struct Moby *)heap;
            heap += n2 << 8;
            mp_moby_instances_last = (struct Moby *)((char *)mp_moby_instances + total - 0x100);
            D_L39_0024BF74 = n2 << 2;
            heap = (char *)moby_pvar_table_init(n2, (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u));
            memory_slots_mp.mark5_c = heap;
        }
    }

    /* sections 0x60 / 0x5C: pointed-to blobs copied into the heap */
    if (((int *)level_data)[0x60 / 4]) {
        char *pv = ((s8 *)level_data + ((int *)level_data)[(0x60) / 4]);
        LevelBlobEntry *tbl = (LevelBlobEntry *)((s8 *)level_data + (s32)level_data->cur_keyframe);
        int i;
        struct Moby *m;

        for (i = 0; i < level_camera_count_mp; i++) {
            int k = level_cameras_mp[i].heap;

            if (k < 0) {
                level_cameras_mp[i].heap = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                level_cameras_mp[i].heap = (int)heap;
                copy_qwords(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (i = 0; i < mp_sound_block.count; i++) {
            int k = mp_sound_block.table[i].heap;

            if (k < 0) {
                mp_sound_block.table[i].heap = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                mp_sound_block.table[i].heap = (int)heap;
                copy_qwords(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (m = mp_moby_instances; m != mp_level_moby_end; m++) {
            if (m->oclass == 0) {
                m->pvar = 0;
            } else {
                int k = (s32)m->pvar;

                if (k < 0) {
                    m->pvar = 0;
                } else {
                    int size = tbl[k].size;
                    char *src = pv + tbl[k].offset;

                    *(s32 *)&m->pvar = (int)heap;
                    copy_qwords(heap, src, size);
                    tbl[k].offset = (int)heap;
                    heap += size;
                }
            }
        }
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }
    memory_slots_mp.mark60 = heap;

    /* section 0x58: moby references through the blob directory */
    if ((s32)level_data->prev_keyframe) {
        int *q = (int *)((s8 *)level_data + (s32)level_data->prev_keyframe);
        LevelBlobEntry *tbl = (LevelBlobEntry *)((s8 *)level_data + (s32)level_data->cur_keyframe);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= (s32)memory_slots_mp.unk_18) {
                int *r = (int *)(x + off);

                if (*r >= 0)
                    *r = moby_index_map[*r];
            }
            q += 2;
        }
    }

    /* section 0x64: pointer relocations through the blob directory */
    if ((s32)level_data->update) {
        int *q = (int *)((s8 *)level_data + (s32)level_data->update);
        LevelBlobEntry *tbl = (LevelBlobEntry *)((s8 *)level_data + (s32)level_data->cur_keyframe);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= (s32)memory_slots_mp.unk_18) {
                int *r = (int *)(x + off);

                *r += x;
            }
            q += 2;
        }
    }

    /* section 0x50: moby groups */
    fill_words(moby_group_table, 0, 0x440);
    {
    int off = (s32)level_data->anim_layer;

    moby_group_last_index = 0;
    if (off) {
        char *q = (s8 *)level_data + off;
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
            copy_qwords(base, q, size);
        for (i = 0; i < n; i++, offs++) {
            tmp = *offs;
            if (tmp >= 0) {
                int g = (int)(base + tmp);
                unsigned short *src;
                short *dst;

                moby_group_table[i] = g;
                src = (unsigned short *)g;
                dst = (short *)src;
                moby_group_last_index = i + 1;
                do {
                    int id = *src;
                    short t;

                    tmp = *(short *)src;
                    g = (id & 0x7FFF) << 1; /* the entry's slot in the moby index, in two steps */
                    g += (int)moby_index_map;
                    tmp &= 0x8000;
                    t = *(short *)g;
                    if (t >= 0)
                        *dst++ = t;
                    if (tmp) {
                        if (moby_group_table[i] < (int)dst)
                            dst[-1] |= 0x8000;
                        else
                            moby_group_table[i] = 0;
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
    int off = (s32)level_data->first_joint_layer;

    D_L39_0024BF9C = moby_group_last_index;
    moby_group_last_index += 0x20;
    if (off) {
        struct SoundGroupVolumesRecord *q = (struct SoundGroupVolumesRecord *)((s8 *)level_data + off);
        char *base = heap;
        LevelBlobEntry *tbl;
        int size;
        int n;
        int i;

        size = *(int *)q;
        q = (struct SoundGroupVolumesRecord *)&q->unk_04;
        n = *(int *)q;
        q = (struct SoundGroupVolumesRecord *)&q->scaled_C;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            copy_qwords(base, q, size);
        q = (struct SoundGroupVolumesRecord *)((u8 *)q + size);
        tbl = (LevelBlobEntry *)((s8 *)level_data + (s32)level_data->cur_keyframe);
        for (i = 0; i < n; i++) {
            int w = *(int *)q;
            int hi = w >> 16;
            int x = tbl[w & 0xFFFF].offset;

            if (x >= (s32)memory_slots_mp.unk_18)
                *(int *)(x + hi) = (int)(base + q->unk_04);
            q = (struct SoundGroupVolumesRecord *)&q->effects_setting;
        }
    }

    }

    /* section 0x78: paths */
    if (level_data->glow_color) {
        struct SoundGroupVolumesRecord *q = (struct SoundGroupVolumesRecord *)((s8 *)level_data + level_data->glow_color);
        char *src;
        int size;
        int i;

        level_path_count = *(int *)q;
        src = (s8 *)q + *(int *)&q->unk_04;
        size = *(int *)&q->effects_setting;
        level_path_data = heap;
        heap += size;
        q = (struct SoundGroupVolumesRecord *)&q->scaled_10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            copy_qwords(level_path_data, src, size);
        for (i = 0; i < level_path_count; i++) {
            LevelPathHeader *e = (LevelPathHeader *)(level_path_data + *(int *)q);

            level_path_table_mp[i] = (char *)e;
            e->unk_04 = 0;
            q = (struct SoundGroupVolumesRecord *)&q->unk_04;
        }
    }

    /* section 0x7C: rails */
    if (((int *)level_data)[0x7C / 4]) {
        struct SoundGroupVolumesRecord *q = (struct SoundGroupVolumesRecord *)((s8 *)level_data + ((int *)level_data)[(0x7C) / 4]);
        char *src;
        char *copy;
        int n;
        int size;
        int i;

        n = *(int *)q;
        level_rail_count = n;
        src = (s8 *)q + *(int *)&q->unk_04;
        size = *(int *)&q->effects_setting;
        level_rails = (LevelRail *)heap;
        heap += n << 5;
        q = (struct SoundGroupVolumesRecord *)&q->scaled_10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        for (i = 0; i < level_rail_count; i++) {
            *(vu0_q *)&level_rails[i] = *(vu0_q *)q;
            q = (struct SoundGroupVolumesRecord *)&q->scaled_10;
            level_rails[i].unk_14 = *(int *)q;
            q = (struct SoundGroupVolumesRecord *)&q->scaled_10;
        }
        copy = heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            copy_qwords(copy, src, size);
        for (i = 0; i < level_rail_count; i++) {
            level_rails[i].data = copy + *(int *)q;
            q = (struct SoundGroupVolumesRecord *)&q->unk_04;
        }
    }

    /* section 0x74: clip volumes, 0x90-byte records from 0x80-byte sources */
    if (((int *)level_data)[0x74 / 4]) {
        char *q = ((s8 *)level_data + ((int *)level_data)[(0x74) / 4]);
        int n = *(int *)q;
        int i;

        level_clip_volumes = heap;
        level_clip_volume_count = n;
        q += 0x10;
        heap += n * 0x90;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words(level_clip_volumes, 0, n * 0x90);
        for (i = 0; i < level_clip_volume_count; i++) {
            copy_memory_aligned(level_clip_volumes + i * 0x90, q, 0x90);
            q += 0x80;
        }
    }

    /* sections 0x68, 0x6C, 0x70: cuboids, spheres and cylinders */
    if ((s32)level_data->pvar) {
        char *q = ((s8 *)level_data + (s32)level_data->pvar);
        int n = *(int *)q;
        int i;

        mp_level_cuboids = heap;
        q += 0x10;
        level_cuboid_count = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words(mp_level_cuboids, 0, n << 7);
        for (i = 0; i < level_cuboid_count; i++) {
            copy_memory_aligned(mp_level_cuboids + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)level_data)[0x6C / 4]) {
        char *q = ((s8 *)level_data + ((int *)level_data)[(0x6C) / 4]);
        int n = *(int *)q;
        int i;

        level_spheres = heap;
        q += 0x10;
        level_sphere_count = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words(level_spheres, 0, n << 7);
        for (i = 0; i < level_sphere_count; i++) {
            copy_memory_aligned(level_spheres + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)level_data)[0x70 / 4]) {
        char *q = ((s8 *)level_data + ((int *)level_data)[(0x70) / 4]);
        int n = *(int *)q;
        int i;

        level_cylinders = heap;
        q += 0x10;
        level_cylinder_count = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words(level_cylinders, 0, n << 7);
        for (i = 0; i < level_cylinder_count; i++) {
            copy_memory_aligned(level_cylinders + (i << 7), q, 0x80);
            q += 0x80;
        }
    }

    /* section 0x88 */
    if (((int *)level_data)[0x88 / 4]) {
        char *s = ((s8 *)level_data + ((int *)level_data)[(0x88) / 4]);
        int size = *(int *)s;

        D_L39_0024B8C0 = heap;
        s += 0x10;
        size += 0x4000;
        heap += size;
        copy_memory_aligned(D_L39_0024B8C0, s, size);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x80 */
    if (((int *)level_data)[0x80 / 4]) {
        char *s = ((s8 *)level_data + ((int *)level_data)[(0x80) / 4]);
        int n = *(int *)s;

        D_L39_0024BDD4 = heap;
        s += 0x10;
        D_L39_0024BDD0 = n;
        heap = (char *)(((int)heap + (n << 4) + 0x83F) & 0xFFFFFFC0u);
        if (n)
            copy_memory_aligned(D_L39_0024BDD4, s, (n << 4) + 0x800);
        else
            copy_memory_aligned(D_L39_0024BDD4, s, 0x800);
    }

    /* section 0x8C */
    if (((int *)level_data)[0x8C / 4]) {
        char *s = ((s8 *)level_data + ((int *)level_data)[(0x8C) / 4]);
        int n = *(int *)s;

        environment_points_mp = heap;
        s += 0x10;
        environment_point_count_mp = n;
        heap += n << 5;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            copy_memory_aligned(environment_points_mp, s, n << 5);
    }
    particle_array = heap;
    memory_slots_mp.mark64 = heap;
    heap += 0x20000;
    particle_last_index = -1;
    D_L39_0024C18C = 0;
    D_L39_0024C194 = 0;
    zero_qwords(D_L39_00295FC0, 0x200);
    if (current_level_mp >= 0)
        D_L39_001FC340.moby = 0;

    heap = (char *)(((int)heap + 0xF) & ~0xF);

    /* section 0x98: the group record and its five tables */
    {
        char *s;
        int size;
        int i;

        s = ((s8 *)level_data + level_data->collision);
        mp_level_paths = (struct MpLevelPaths *)heap;
        size = *(int *)s;
        heap += size;
        copy_memory_aligned(mp_level_paths, s + 4, size);
        if ((s8 *)mp_level_paths->unk_04)
            mp_level_paths->unk_04 += (int)mp_level_paths;
        else
            mp_level_paths->unk_04 = 0;
        if ((s8 *)mp_level_paths->unk_08)
            mp_level_paths->unk_08 += (int)mp_level_paths;
        else
            mp_level_paths->unk_08 = 0;
        if ((s8 *)mp_level_paths->unk_0C)
            mp_level_paths->unk_0C += (int)mp_level_paths;
        else
            mp_level_paths->unk_0C = 0;
        if ((s8 *)mp_level_paths->unk_10)
            mp_level_paths->unk_10 += (int)mp_level_paths;
        else
            mp_level_paths->unk_10 = 0;
        if ((s8 *)mp_level_paths->unk_14)
            mp_level_paths->unk_14 += (int)mp_level_paths;
        else
            mp_level_paths->unk_14 = 0;
        for (i = 0; i < mp_level_paths->count; i++) {
            GroupEntry *e;

            e = (GroupEntry *)mp_level_paths + i;
            if (e[1].unk_00)
                e[1].unk_0C += (int)(s8 *)mp_level_paths->unk_04;
            else
                e[1].unk_0C = 0;
            e = (GroupEntry *)mp_level_paths + i;
            if (e[1].unk_02)
                e[1].unk_10 += (int)(s8 *)mp_level_paths->unk_08;
            else
                e[1].unk_10 = 0;
            e = (GroupEntry *)mp_level_paths + i;
            if (e[1].unk_04)
                e[1].unk_14 += (int)(s8 *)mp_level_paths->unk_0C;
            else
                e[1].unk_14 = 0;
            e = (GroupEntry *)mp_level_paths + i;
            if (e[1].unk_06)
                e[1].unk_18 += (int)(s8 *)mp_level_paths->unk_10;
            else
                e[1].unk_18 = 0;
            e = (GroupEntry *)mp_level_paths + i;
            if (e[1].unk_08)
                e[1].unk_1C += (int)(s8 *)mp_level_paths->unk_14;
            else
                e[1].unk_1C = 0;
        }
        {
            int bytes;

            D_L39_0024BC48 = (int)heap;
            bytes = mp_level_paths->count * 0xE0;
            heap += bytes;
            fill_words((void *)D_L39_0024BC48, 0, bytes);
        }
    }

    if (level_occlusion_data && (s32)level_data->guber) {
        int *q = (int *)((s8 *)level_data + (s32)level_data->guber);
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
        if (level_chunk_current.count) {
            q += n1 * 2;
            if (level_chunk_current.unk_18 == n1)
                bad1 = 0;
            level_chunk_current.unk_1C = bad1 == 0;
        } else if (tfrag_record_count_mp == n1) {
            int i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (((Tfrag *)tfrag_records_mp)[i].unk_3D != q[1])
                    bad1 = 1;
                q += 2;
            }
        } else {
            q += n1 * 2;
        }
        bad2 = 1;
        if (tie_instances_end_mp - tie_bounds == n2) {
            int i;

            bad2 = 0;
            for (i = 0; i < n2; i++) {
                int id = (unsigned short)q[1];

                if (tie_bounds[i].occl != id)
                    bad2 = 1;
                q += 2;
            }
        } else {
            q += n2 * 2;
        }
        {
            struct Moby *m;
            unsigned short *table;
            int i;

            table = D_L39_0024C9F4 + 0x78000;
            fill_words(table, -1, 0x10000);
            for (i = 0; i < n3; i++) {
                if ((unsigned)(q[i * 2 + 1] + 0x4000) < 0x8000)
                    table[q[i * 2 + 1] + 0x4000] = q[i * 2];
            }
            for (m = mp_moby_instances; m->state != 0xFF; m++) {
                if (m->occlusion != 0x7F80) {
                    if ((unsigned)(*(s16 *)&m->uid + 0x4000) < 0x8000) {
                        short v = table[*(s16 *)&m->uid + 0x4000];

                        if (v < 0)
                            m->occlusion = 0x7F80;
                        else
                            m->occlusion = ((v >> 3) << 8) | (1 << (v & 7));
                    } else {
                        m->occlusion = 0x7F80;
                    }
                }
            }
        }
        if (bad1) {
            if (tfrag_record_count_mp > 0) {
                unsigned short *e = (unsigned short *)(tfrag_records_mp + 0x3A);
                int left = tfrag_record_count_mp;

                do {
                    *e = 0x7F80;
                    e = (unsigned short *)((char *)e + 0x40);
                } while (--left);
            }
        } else if (level_chunk_current.count) {
            int i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                level_chunk_current.bits[i] = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        } else {
            int i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                ((Tfrag *)tfrag_records_mp)[i].unk_3A = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        if (bad2) {
            TieBounds *t;
            unsigned short *table;
            int i;

            table = D_L39_0024C9F4 + 0x78000;
            q = &q0[n1 * 2 + 4];
            fill_words(table, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((unsigned)q[i * 2 + 1] < 0x4000)
                    table[q[i * 2 + 1]] = q[i * 2];
            }
            for (t = tie_bounds; t != tie_instances_end_mp; t++) {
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

                tie_bounds[i].occl = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        level_occlusion_mode = 2;
    } else {
        struct Moby *moby;
        TieBounds *tie;

        for (moby = mp_moby_instances; moby != mp_moby_instances_last; moby++)
            moby->occlusion = 0x7F80;
        for (tie = tie_bounds; tie != tie_instances_end_mp; tie++)
            tie->occl = 0x7F80;
        if (tfrag_record_count_mp > 0) {
            unsigned short *e = (unsigned short *)(tfrag_records_mp + 0x3A);
            int left = tfrag_record_count_mp;

            do {
                *e = 0x7F80;
                e = (unsigned short *)((char *)e + 0x40);
            } while (--left);
        }
        level_occlusion_mode = 0;
        level_chunk_current.unk_1C = 0;
    }
    if (mp_split_view_count >= 2) {
        int i;

        for (i = 1; i < mp_split_view_count; i++) {
            int j;

            for (j = 0; j < tie_total; j++)
                tie_bounds_views[i][j].occl = tie_bounds_views[0][j].occl;
        }
    }
    reset_draw_queues();
    cameras_level_init_mp();
    camera_update_all_mp();
    pad_history_clear(0);
    projectile_fx_init_mp();
    entity_slots_reset();
    font_color_codes_on_level();
    rocket_moby_list_mp = 0;
    {
        int i;

        for (i = 7; i >= 0; i--)
            player_mine_lists_mp[i].unk_00 = 0;
    }
    D_L39_002431F8 = 0xE0;
    D_L39_00243200 = 0xE0;
    D_L39_00243204 = 0xE0;
    D_L39_00243208 = 0xE0;
    D_L39_0024320C = 0xE0;
    D_L39_00294338[0] = 0;
    D_L39_0024C080 = 0;
    D_L39_0024C0C0 = 0;
    frame_count_mp = 0;
    D_L39_0024BC34 = 0;
    screen_fade_in_start(0, 7.0f);
    switch (current_level_mp) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        D_L39_0024B9C0 = D_L39_002424D8;
        break;
    default:
        D_L39_0024B9C0 = D_L39_002424A8;
        break;
    }
    D_L39_00242508 = D_L39_0024B9C0;
    return heap;
}
/* localdecomp:end func_L39_005A12B8 */
