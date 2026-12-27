#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfc4c.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/collision/collision_load.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/vector.h"
#include "structs/boot_elf_records.h"
#include "structs/collision_types.h"
#include "structs/globals_ui.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"
#include "structs/globals_camera.h"
#include "structs/globals_vehicles.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L01_00427E58 */
typedef struct {
    s32 sphere[3];      /* bounding sphere in 1/64 u, triangle and vertex counts */
    s32 data;           /* offset of the group's data, made a pointer here */
} CollisionGroup;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    CollisionGroup groups[1];
} CollisionGroupList;

extern u8 *coll_result[];
extern CollisionGroupList *hero_collision_groups;
extern CollisionGroupList *camera_collision_groups;

/*
 * Takes the level's collision file. Its three header offsets give the terrain coll_line uses, the
 * hero's groups and the camera's groups, whose groups' data offsets it relocates.
 */
void collision_load(struct LevelLoadResourcesHeader *header) {
    s32 i;
    s32 j;

    if (header->header != 0) {
        coll_result[0] = (u8 *)header + header->header;
    }
    if (header->unk_04 != 0) {
        hero_collision_groups = (CollisionGroupList *)((u8 *)header + header->unk_04);
        for (i = 0; i < hero_collision_groups->count; i++) {
            hero_collision_groups->groups[i].data = (s32)((u8 *)hero_collision_groups + hero_collision_groups->groups[i].data);
        }
    } else {
        hero_collision_groups = 0;
    }
    if (header->unk_08 != 0) {
        camera_collision_groups = (CollisionGroupList *)((u8 *)header + header->unk_08);
        for (j = 0; j < camera_collision_groups->count; j++) {
            camera_collision_groups->groups[j].data = (s32)((u8 *)camera_collision_groups + camera_collision_groups->groups[j].data);
        }
    } else {
        camera_collision_groups = 0;
    }
}
/* localdecomp:end func_L01_00427E58 */

/* localdecomp:start func_L01_00427F18 */

/* Works out the size in KB of each loaded moby class from the gaps between their data offsets
   (the last one ends at end_offset) and sorts them largest first. Nothing is done with the
   result, so it was probably a memory report with the printing removed. */
void moby_class_size_report(s32 *classes, s32 count, s32 *end_offset) {
    Vec2f sizes[512];
    s32 loaded;
    s32 m;
    s32 i;
    s32 k;
    s32 l;
    s32 j;
    s32 sorted;
    f32 tx;
    f32 ty;

    loaded = 0;
    for (i = 0; i < count; i++) {
        if (classes[0] != 0) {
            sizes[loaded].x = classes[1];
            sizes[loaded].y = classes[0];
            loaded++;
        }
        classes += 8;
    }
    for (l = 0; l < loaded - 1; l++) {
        sizes[l].y = (sizes[l + 1].y - sizes[l].y) * 0.0009765625f;
    }
    m = loaded - 1;
    sizes[m].y = (*end_offset - sizes[m].y) * 0.0009765625f;
    do {
        sorted = 1;
        for (j = 0; j < loaded - 1; j++) {
            if (sizes[j].y < sizes[j + 1].y) {
                tx = sizes[j].x;
                ty = sizes[j].y;
                sizes[j].x = sizes[j + 1].x;
                sizes[j].y = sizes[j + 1].y;
                sizes[j + 1].x = tx;
                sizes[j + 1].y = ty;
                sorted = 0;
            }
        }
    } while (sorted == 0);
    for (k = 0; k < loaded; k++) {
    }
}
/* localdecomp:end func_L01_00427F18 */

/* localdecomp:start func_L01_00428090 */
/* Does nothing. level_load_core passes it the tie class table and its count, so it was probably
   a report that is compiled out. */
void tie_class_report_stub(void) {

}
/* localdecomp:end func_L01_00428090 */

/* localdecomp:start func_L01_00428098 */


typedef struct {
    /* 0x00 */ void *moby;
    /* 0x04 */ char pad04[0x3C];
    /* 0x40 */ int unk_40;
    /* 0x44 */ int unk_44;
    /* 0x48 */ int unk_48;
} Sel;


extern int *tie_groups;
extern int tie_group_count;
extern int *shrub_groups;
extern int shrub_group_count;
extern int zone_target_lists;
extern struct ShapeGroupTable *shape_group_table;
extern char *level_clip_volumes;   /* clip volumes, 0x90 bytes each */
extern int level_clip_volume_count;
extern char *level_cuboids_l01;   /* cuboids */
extern int level_cuboid_count;
extern char *sphere_table_veldin;   /* spheres */
extern int level_sphere_count;
extern char *cylinder_table_veldin;   /* cylinders */
extern int level_cylinder_count;
extern int level_path_count;     /* path count */
extern char *level_path_data;   /* path data */
extern LevelRail *level_rails;
extern int level_rail_count;
extern char *particle_array;
extern int D_L01_001E027C;
extern int particle_last_index;
extern int D_L01_001E0284;

extern struct LevelLoadContext level_load_context;
extern struct DiscToc disc_toc;
extern char *level_wad_buffer;
extern char game_camera[];
extern char moby_anim_layers[];
extern struct DisplayIs50hz display_is_50hz;
extern float frame_time_scale;
extern struct CollResult coll_result_00428098;
extern char D_L01_001EAA80[];
extern char D_L01_001DFBC0[];
extern char D_L01_00201D60[];
extern char D_L01_0021DD60[];
extern struct FogFlashViewSettings fog_flash_view_settings;
extern unsigned char level_fog_red;
extern unsigned char level_fog_green;
extern unsigned char level_fog_blue;
extern float level_fog_near_dist;
extern float level_fog_far_dist;
extern float level_fog_near_intensity;
extern float level_fog_far_intensity;
extern int level_custom_gravity;
extern float level_death_height;
extern float level_gravity_point;
extern float level_gravity_point_y;
extern float level_gravity_point_z;
extern float D_L01_001DFC5C;
extern Sel D_0016C580;
extern Tutorial level_chunk_current;
extern int D_L01_001D60EC;
extern int D_L01_001E0F14;
extern float D_L01_001E0EC0;
extern float D_L01_001E0DD8;
extern int D_L01_001E0050;
extern int D_L01_001E0288;
extern char D_00100AE0[];
extern char light_slots[];
extern char light_piece_lists[];
extern char D_L01_001F1740[];
extern int D_L01_001DFE78;
extern char D_L01_001F0540[];
extern char D_L01_001F0740[];
extern int tfrag_total_veldin;
extern char *tfrags_veldin;
extern struct HelpState help_state;
extern HelpTable *help_table;
extern int tie_total;
extern TieBounds *tie_bounds;
extern TieBounds *tie_bounds_end;
extern InstanceMatrix *tie_instances;
extern int D_L01_001E0F0C;
extern char *D_L01_001E0F08;
extern char D_L01_0023E800[];
extern int D_L01_001E0EFC;
extern int D_L01_001E0F00;
extern int D_L01_001E0F04;
extern TieClass *tie_class_table[];
extern unsigned char tie_class_slot_table[];
extern ShrubBounds *shrub_bounds;
extern int shrub_total;
extern InstanceMatrix *shrub_instances;
extern unsigned char *shrub_colors;
extern ShrubBounds *shrub_bounds_end;
extern int D_L01_001DA510[];
extern struct ShrubClasses *shrub_classes[];
extern unsigned char shrub_class_slot_table[];
extern struct CameraInstanceTable *camera_instance_table;
extern int camera_instance_total;
extern SoundSystem sound_slots_base;
extern int cuboid_reward_xp[][3];
extern int cuboid_reward_bolts[][3];
extern LoadedMoby *moby_array;
extern LoadedMoby *moby_array_end;
extern LoadedMoby *D_L01_001E0030;
extern LoadedMoby *moby_list_last;
extern int D_L01_001E0034;
extern int moby_pvar_table_init(int, char *);
extern short level_moby_index_map[];
extern int level_current;
extern int moby_groups[];
extern int moby_group_total;
extern int moby_group_pool_start;
extern char *map_path_table[];
extern char *camera_collider_grid;
extern char *D_L01_001DFE74;
extern int D_L01_001DFE70;
extern char *D_L01_001E00C0;
extern int D_L01_001E00B4;
extern char D_L01_00220840[];
extern int level_occlusion_data;
extern unsigned short *D_L01_001E0EE4;
extern int level_occlusion_mode;
extern short projectile_moby_list;
extern short D_L01_0021FEB8[];
extern short D_L01_001E0180;
extern short qwack_duck_moby_list;
extern Bank D_L01_0021FAB8[];
extern int frame_counter;
extern int nanotech_holder_leader;
extern int D_L01_001D7B88;
extern int D_L01_001D7B8C;
extern int D_L01_001D7B90;
extern int D_L01_001D7B94;
extern int D_L01_001D7B80;
extern char D_L01_001D6128[] __attribute__((section(".sdata")));
extern char D_L01_001D60F8[] __attribute__((section(".sdata")));
extern char *D_L01_001DF940;
extern char *D_L01_001D6158;

extern int disc_read(void *, int, int);
extern void flush_cache_syscall(int);
extern void wad_decompress(void *, void *);
extern void fill_words(void *, int, int);
extern void anim_pose_slots_clear(void);
extern void set_video_timing(int);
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
extern void camera_system_init(void);
extern void camera_manager_update(void);
extern void pad_history_clear(int);
extern void shared_state_reset(void);
extern void entity_slots_reset(void);
extern void font_color_codes_on_level(void);
extern void screen_fade_in_start(int, float);
extern struct Hero hero;
extern int level_sound_base_index;
extern unsigned char progress_flags[];
extern unsigned char moby_kill_counts[];
extern struct CheckpointSavedRecord checkpoint_saved_record;
extern unsigned char level_progress_flags_copy[1];
extern LoadedMoby *moby_array_dummy;
extern int ship_part_mobys_l01[];
extern int D_L01_001E238C;
extern void rand_seed_set(int);
extern int nanotech_amount_pick(int);
extern void store_current_level_table_value(void *, int);
extern LoadedMoby *moby_spawn(int, int);
extern void ship_update(void *);
extern void hero_reset(void);
extern void hero_level_start(void);
extern void func_L01_00457528(void);
extern void func_L01_00457558(void);
extern void death_list_clear(void);


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ int unk_10;
} CollisionLoadLang;


static __inline__ int get_nib_428098(int lvl, int half, unsigned char odd) {
    int v = moby_kill_counts[half + (lvl << 10)];

    return (odd ? (v >> 4) : v) & 8;
}

static __inline__ void set_nib_428098(int lvl, int half, unsigned char odd) {
    unsigned char *bp = &moby_kill_counts[half + (lvl << 10)];
    {
        int c = *bp;
        int v = c | 8;

        if (odd)
            v = c | 0x80;
        *bp = v;
    }
    {
        int c = *bp;
        int v = c & 0xF8;

        if (odd)
            v = c & 0x8F;
        *bp = v;
    }
}

static __inline__ void ensure_nib_428098(int lvl, int half, int odd) {
    if (!get_nib_428098(lvl, half, odd))
        set_nib_428098(lvl, half, odd);
}

/* Loads the level's gameplay data and unpacks it onto the level heap: header settings, help
   text, ties, shrubs, mobys, paths, rails, volumes and occlusion. fresh_load is 0 when the file
   has to be read from disc again, and mobys recorded as destroyed then stay away. Returns the
   new end of the heap. */
char *level_load_gameplay(int fresh_load)
{
    struct Moby *hdr = level_load_context.data;
    char *heap = level_load_context.heap;
    short *idx; /* moby index by file order */
    int tmp; /* scratch int: section 0x44's data base, a group's offset and end flag in the group loop */
    struct LevelLoadGameplayRecord5 *p;
    float *ship_pos;

    if (!fresh_load) {
        disc_read(heap, disc_toc.unk_79C0 + disc_toc.unk_79A4, disc_toc.unk_79C4);
        level_wad_buffer = heap;
    }
    flush_cache_syscall(0);
    wad_decompress(level_wad_buffer, hdr);
    flush_cache_syscall(0);
    fill_words(&hero, 0, 0x28E0);
    fill_words(game_camera, 0, 0x190);
    fill_words(moby_anim_layers, 0, 0x400);
    anim_pose_slots_clear();
    rand_seed_set(0x4D2);
    if (display_is_50hz.state) {
        if (frame_time_scale == 1.0f)
            set_video_timing(1);
    } else {
        if (frame_time_scale != 1.0f)
            set_video_timing(0);
    }
    coll_result_00428098.joint_places = D_L01_001EAA80;
    coll_result_00428098.posed_mobys = D_L01_001DFBC0;
    *(int *)&coll_result_00428098.next_posed_moby = 0;
    *(int *)&coll_result_00428098.flags = 0;
    *(int *)&coll_result_00428098.next_hit = 0;
    zero_qwords(D_L01_00201D60, 0x1C000);
    zero_qwords(D_L01_0021DD60, 0xC0);

    /* section 0: the level header */
    p = (struct LevelLoadGameplayRecord5 *)((s8 *)hdr + ((int *)hdr)[(0) / 4]);
    fog_flash_view_settings.red = *(int *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    fog_flash_view_settings.green = *(int *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    fog_flash_view_settings.blue = *(int *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    level_fog_red = *(unsigned char *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    level_fog_green = *(unsigned char *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    level_fog_blue = *(unsigned char *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    level_fog_near_dist = *(float *)p;
    level_fog_far_dist = *(float *)&p->unk_04;
    level_fog_near_intensity = *(float *)&p->unk_08;
    level_fog_far_intensity = *(float *)&p->unk_0C;
    level_death_height = *(float *)&p->ship_pos_x;
    level_custom_gravity = 0;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_14;
    if (*(int *)p) {
        level_custom_gravity = 1;
        level_gravity_point = *(float *)&p->unk_04;
        level_gravity_point_y = *(float *)&p->unk_08;
        level_gravity_point_z = *(float *)&p->unk_0C;
        D_L01_001DFC5C = 1.0f;
    }
    ship_pos = (&p->ship_pos_x);
    p = (struct LevelLoadGameplayRecord5 *)(p->unk_20);
    D_0016C580.unk_40 = *(int *)p;
    D_0016C580.unk_44 = *(int *)&p->unk_04;
    D_0016C580.unk_48 = *(int *)&p->unk_08;
    level_chunk_current.count = 0;
    p = (struct LevelLoadGameplayRecord5 *)&p->ship_pos_x;
    if (*(int *)&p->unk_0C) {
        int i;

        level_chunk_current.count = *(int *)&p->unk_0C;
        for (i = 0; i < level_chunk_current.count; i++) {
            float *e = (float *)((char *)&level_chunk_current + (i << 4));

            e[8] = *(float *)p;
            e[9] = p->unk_04;
            e[10] = p->unk_08;
            e[16] = p->ship_pos_x;
            e[17] = p->unk_14;
            e[18] = p->unk_18;
            p = (struct LevelLoadGameplayRecord5 *)(p->unk_20);
        }
    } else {
        p = (struct LevelLoadGameplayRecord5 *)(p->unk_20);
    }
    level_sound_base_index = *(int *)p;
    D_L01_001D60EC = *(int *)&p->unk_04;
    fog_apply(0);
    D_L01_001E0EC0 = 983040.0f;
    D_L01_001E0DD8 = 500.0f;
    D_L01_001E0F14 = 0x3C0;
    D_L01_001E0050 = 0x3C0;
    D_L01_001E0288 = 0x7D0000;
    gfx_set_fill_color(fog_flash_view_settings.red, fog_flash_view_settings.green, fog_flash_view_settings.blue);
    vif0_send_chain(D_00100AE0);
    zero_qwords(light_slots, 0x100);
    zero_qwords(light_piece_lists, 0x180);
    zero_qwords(D_L01_001F1740, 0x400);

    /* section 4: up to twelve 64-byte records */
    {
        char *s = ((s8 *)hdr + ((int *)hdr)[(4) / 4]);
        int n = *(int *)s;

        s += 0x10;
        if (n >= 12)
            n = 12;
        if (n)
            copy_memory_aligned(D_L01_001F1740, s, n << 6);
    }

    /* section 0x84 */
    if (((int *)hdr)[0x84 / 4]) {
        char *s = ((s8 *)hdr + ((int *)hdr)[(0x84) / 4]);
        int n = *(int *)s;

        s += 0x10;
        D_L01_001DFE78 = n;
        if (n) {
            char *entries;
            int i;

            copy_memory_aligned(D_L01_001F0540, s, n << 4);
            entries = D_L01_001F0740;
            copy_memory_aligned(entries, s + (D_L01_001DFE78 << 4), D_L01_001DFE78 << 7);
            for (i = 0; i < D_L01_001DFE78; i++) {
                struct LevelLoadGameplayRecord *e = (struct LevelLoadGameplayRecord *)(entries + (i << 7));

                if (e->unk_48 < 0)
                    e->unk_48 = 11;
                if (e->unk_4C < 0)
                    e->unk_4C = 11;
            }
        }
    } else {
        D_L01_001DFE78 = 0;
    }
    {
        int i;

        for (i = 0; i < tfrag_total_veldin; i++)
            ((Tfrag *)tfrags_veldin)[i].unk_36 = 0xFFFF;
    }
    {
        int i = 0;

        while (i < tfrag_total_veldin) {
            unsigned short *q = (unsigned short *)0x70003000;
            int k = 0;

            while (k < 0x3FF && i < tfrag_total_veldin) {
                *q++ = i;
                k++;
                i++;
            }
            *q = 0xFFFF;
            tfrag_lights_apply((void *)0x70003000);
        }
    }
    level_load_context.mark4_c = heap;

    {
        int c;
    /* section 0x10: the help text of the current language (D_001A7BB2[2]) */
    if (((int *)hdr)[0x10 / 4]) {
        int lang = display_is_50hz.language * 4;
        char *s = (s8 *)hdr + ((CollisionLoadLang *)((s8 *)hdr + lang))->unk_10;
        int size;
        int i;

        help_state.count = *(int *)s;
        s += 4;
        size = *(int *)s;
        s += 4;
        help_table = (HelpTable *)heap;
        size += 3;
        size &= ~3;
        copy_memory_aligned(heap, s, size);
        for (i = 0; i < help_state.count; i++) {
            int delta = (int)help_table;

            help_table[i].text += delta;
        }
        heap = (char *)(((int)(heap + size) + 0x3F) & 0xFFFFFFC0u);
    }
    level_load_context.mark50 = heap;

    /* section 0x34: the ties */
    {
        struct LevelLoadGameplayRecord6 *s = (struct LevelLoadGameplayRecord6 *)((s8 *)hdr + ((int *)hdr)[(0x34) / 4]);
        int n = *(int *)s;
        char *mark;
        int last;
        int i;

        s = (struct LevelLoadGameplayRecord6 *)&s->unk_10;
        tie_total = n;
        if (n >= 0x1000)
            tie_total = 0xFFF;
        tie_bounds = (TieBounds *)heap;
        D_L01_001E0EE4 = (unsigned short *)level_load_context.unk_14;
        heap += tie_total << 5;
        D_L01_001E0F0C = 0x10000;
        D_L01_001E0F08 = D_L01_0023E800;
        D_L01_001E0EFC = 0;
        D_L01_001E0F00 = 0;
        D_L01_001E0F04 = 0;
        if (tie_total)
            fill_words(tie_bounds, 0, tie_total << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        tie_instances = (InstanceMatrix *)heap;
        heap += tie_total << 6;
        if (tie_total)
            fill_words(tie_instances, 0, tie_total << 6);
        mark = heap;
        last = -1;
        tie_bounds_end = tie_bounds + tie_total;
        for (i = 0; i < tie_total; i++) {
            TieBounds *tie = tie_bounds + i;
            InstanceMatrix *m = tie_instances + i;
            int draw;
            int occl;
            float scale;
            float t;
            CollisionLoadView *r1;
            CollisionLoadView *r2;

            tie->unk_1D = tie_class_slot_table[*(int *)s];
            if (tie->unk_1D != last) {
                tie_class_table[tie->unk_1D]->first = i;
                tie_class_table[tie->unk_1D]->counter = 0;
                tie_class_table[tie->unk_1D]->table = mark;
                last = tie->unk_1D;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            tie_class_table[tie->unk_1D]->counter++;
            draw = s->unk_04 >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((tie_class_table[tie->unk_1D]->unk_38 + 3) >> 1) << 2;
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
            m->row[3].f[3] = tie_class_table[tie->unk_1D]->unk_40;
            vec_rotate_by_matrix(tie, &tie_class_table[tie->unk_1D]->sphere, m);
            scale = vec_length(&m->row[0]);
            scale = fmax_asm(scale, vec_length(r1));
            scale = fmax_asm(scale, vec_length(r2));
            tie->bounds.f[3] = tie_class_table[tie->unk_1D]->sphere.f[3] * scale;
            vec4_scale(tie, tie, m->row[3].f[3]);
            vec_add_ba(tie, tie, &m->row[3]);
            (tie_instances + i)->row[0].f[3] = 1.0f / vec_length(&(tie_instances + i)->row[0]);
            (tie_instances + i)->row[1].f[3] = 1.0f / vec_length(&(tie_instances + i)->row[1]);
            (tie_instances + i)->row[2].f[3] = 1.0f / vec_length(&(tie_instances + i)->row[2]);
            tie->unk_18 = *(unsigned short *)s;
            s = (struct LevelLoadGameplayRecord6 *)&s->unk_10;
        }
        fill_words(heap, 0, mark - heap);
        heap = (char *)(((int)(mark) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x94: tie groups */
    if (((int *)hdr)[0x94 / 4]) {
        short *s = (short *)((s8 *)hdr + ((int *)hdr)[(0x94) / 4]);
        int idx = *s++;

        while (idx != -1) {
            if (idx < tie_total) {
                TieBounds *tie = tie_bounds + idx;
                TieClass *cls = tie_class_table[tie->unk_1D];
                int n = *s;
                int w = cls->unk_38 + 3;
                char *dst = cls->table + (((w >> 1) * (idx - cls->first)) << 2);

                if (n == (w & 0xFFFE) || ((w & 0xFFFE) == 0x202 && n == 0x200))
                    copy_memory_aligned(dst, s + 1, n << 1);
            }
            s += *s + 1;
            idx = *s++;
        }
    }

    /* section 0x38: a relocated pointer table */
    {
        int *s = (int *)((s8 *)hdr + ((int *)hdr)[(0x38) / 4]);
        int n = *s++;
        int size = *s++;
        int *offs;
        char *base;

        s += 2;
        offs = s;
        tie_groups = (int *)heap;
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
                    tie_group_count = i + 1;
                    tie_groups[i] = (int)(base + offs[i]);
                } else {
                    tie_groups[i] = 0;
                }
            }
        }
        if (size)
            copy_qwords(base, (char *)(((int)s + 0xF) & ~0xF), size);
    }
    level_load_context.mark54 = heap;

    /* section 0x40: the shrubs */
    {
        char *s = ((s8 *)hdr + ((int *)hdr)[(0x40) / 4]);
        int n = *(int *)s;
        int last;
        int i;
        int j;

        shrub_bounds = (ShrubBounds *)heap;
        s += 0x10;
        shrub_total = n;
        heap += n << 5;
        if (n)
            fill_words(shrub_bounds, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        shrub_instances = (InstanceMatrix *)heap;
        heap += shrub_total << 6;
        if (shrub_total)
            fill_words(shrub_instances, 0, shrub_total << 6);
        shrub_colors = (unsigned char *)heap;
        heap += shrub_total * 0x60;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (shrub_total)
            fill_words(shrub_colors, 0, shrub_total * 0x60);
        last = -1;
        D_L01_001DA510[1] = (int)shrub_colors;
        shrub_bounds_end = shrub_bounds + shrub_total;
        for (i = 0; i < shrub_total; i++) {
            int cls = shrub_class_slot_table[*(int *)s];
            ShrubBounds *shrub = shrub_bounds + i;
            InstanceMatrix *m = shrub_instances + i;
            CollisionLoadView *r1;
            CollisionLoadView *r2;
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
            *(int *)&((ShrubInstanceEntry *)shrub_instances)[c].scale = (b << 16) | (g << 8) | r;
        }
    }

    }
    /* section 0x44: another relocated pointer table */
    {
        int *s = (int *)((s8 *)hdr + ((int *)hdr)[(0x44) / 4]);
        int n = *s++;
        int size = *s++;
        int *offs;

        s += 2;
        offs = s;
        shrub_groups = (int *)heap;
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
                    shrub_group_count = i + 1;
                    shrub_groups[i] = tmp + offs[i];
                } else {
                    shrub_groups[i] = 0;
                }
            }
        }
        if (size)
            copy_qwords((char *)tmp, (char *)(((int)s + 0xF) & ~0xF), size);
    }

    /* section 8: 32-byte records */
    if (((int *)hdr)[8 / 4]) {
        char *s = ((s8 *)hdr + ((int *)hdr)[(8) / 4]);
        int n = *(int *)s;

        camera_instance_table = (struct CameraInstanceTable *)heap;
        s += 0x10;
        camera_instance_total = n;
        heap += n << 5;
        if (n)
            fill_words(camera_instance_table, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        {
            int i;

            for (i = 0; i < camera_instance_total; i++) {
                struct CameraInstanceTable *e = &camera_instance_table[i];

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
                e->params = *(int *)s;
                s += 4;
            }
        }
    }

    /* section 0xC: 0x90-byte records */
    if (((int *)hdr)[0xC / 4]) {
        char *s = ((s8 *)hdr + ((int *)hdr)[(0xC) / 4]);
        int n = *(int *)s;

        s += 0x10;
        sound_slots_base.count = n;
        if (n) {
            int size = n * 0x90;
            int i;

            sound_slots_base.table = (LevelSoundRecord *)heap;
            heap += size;
            heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
            fill_words(sound_slots_base.table, 0, size);
            for (i = 0; i < sound_slots_base.count; i++) {
                LevelSoundRecord *e = sound_slots_base.table + i;

                copy_memory_aligned(e, s, 0x90);
                s += 0x90;
                resolve_lookup_record(e);
            }
        } else {
            sound_slots_base.table = 0;
        }
    }

    /* section 0x4C: the mobys */
    level_load_context.mark58 = heap;
    idx = level_moby_index_map;
    {
        char *p = ((s8 *)hdr + ((int *)hdr)[(0x4C) / 4]);
        int n2;
        int count = 0;
        int n;
        char *next;
        int i;

        n = *(int *)p;
        p += 4;
        n2 = *(int *)p;
        p += 0xC;
        moby_array = (LoadedMoby *)heap;
        fill_words(heap, 0, (n + n2) << 8);
        fill_words(cuboid_reward_xp, 0, 0xC0);
        fill_words(cuboid_reward_bolts, 0, 0xC0);
        for (i = 0; i < n; i++) {
            int cls;
            int bolts;
            int w2;
            int flags;
            int uid;
            int bolts2;
            int xp;
            int xp2;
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
            {
                int b1 = *(int *)p;
                p += 4;
                bolts2 = *(int *)p;
                bolts = b1;
                p += 4;
            }
            {
                int x1 = *(int *)p;
                p += 4;
                xp2 = *(int *)p;
                xp = x1;
                p += 4;
            }
            w9 = *(int *)p;
            p += 4;
            if (cls >= 0 && w9 > 0) {
                int st = (progress_flags[cls + (level_current << 4)] >> (w2 << 1)) & 3;

                if (st == 0)
                    st = nanotech_amount_pick(cls);
                if (*(int *)p == 0x1F5 || *(int *)p == 0x200) {
                    if (w9 < st)
                        skip = 1;
                    else
                        skip = 0;
                } else if (st < w9) {
                    cuboid_reward_xp[cls][w2] += xp;
                    cuboid_reward_bolts[cls][w2] += bolts;
                    skip = 1;
                }
            }
            if (!skip && flags) {
                if (checkpoint_saved_record.arr[uid]) {
                    skip = 1;
                } else if (flags & 3) {
                    if (level_progress_flags_copy[cls] & 0x80) {
                        if (flags & 2) {
                            if (!get_nib_428098(level_current, uid >> 1, uid & 1)) set_nib_428098(level_current, uid >> 1, uid & 1);
                            bolts = bolts2;
                            xp = xp2;
                        } else {
                            skip = 1;
                        }
                    } else {
                        int t = (flags & 1) == 0;

                        if (t)
                            skip = 1;
                        else
                            skip = 0;
                    }
                } else if (flags & 8) {
                    if (fresh_load) {
                        unsigned char *bp = &moby_kill_counts[(uid >> 1) + (level_current << 10)];
                        unsigned char v = *bp;
                        unsigned char lo = v & 0xF8;

                        v &= 0x8F;
                        if (!(uid & 1))
                            v = lo;
                        *bp = v;
                    } else {
                        int v = moby_kill_counts[(uid >> 1) + (level_current << 10)];

                        if (((uid & 1) ? (v >> 4) : v) & 7)
                            skip = 1;
                    }
                } else if ((flags & 0xC) == 4) {
                    int v = moby_kill_counts[(uid >> 1) + (level_current << 10)];

                    if (((uid & 1) ? (v >> 4) : v) & 7)
                        skip = 1;
                }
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
                m = moby_array + count;
                moby_init(m, *(int *)p);
                p += 4;
                m->uid = uid;
                m->unk_B0 = cls;
                m->unk_B1 = w2 & 0xF;
                if (flags == 0)
                    m->unk_B1 |= 0x80;
                m->bolts = bolts;
                m->xp = xp;
                if (m->pClass)
                    m->scale = ((MobyClassHeader *)m->pClass)->unk_24 * *(float *)p;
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
                    float h = raycast_down_height_front(&m->pos, 0, 0, 0.5f);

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
                    ((MobyClassHeader *)m->pClass)->unk_44 |= *(unsigned short *)p;
                m->unk_34 |= *(unsigned short *)p;
                p += 4;
                if (m->pClass)
                    moby_update_bounds(m);
                r = *(int *)p;
                p += 4;
                g = *(int *)p;
                p += 4;
                b = *(int *)p;
                p += 4;
                upd = *(int *)p;
                p += 4;
                moby_pack_render_fields(m, (b << 16) + (g << 8) + r, 0, 0, 0);
                m->unk_38 = upd;
                m->unk_7E &= 0xFE;
                if (level_current >= 0) {
                    if (*(int *)p != -1)
                        store_current_level_table_value(m, *(int *)p);
                }
                count++;
            }
            p = next;
        }
        {
            int total = (count + n2) << 8;
            struct Moby *dummy = moby_array + count;

            moby_array_dummy = dummy;
            moby_init(dummy, 0);
            dummy->state = 0xFD;
            heap += total;
            moby_array_end = moby_array_dummy + 1;
            moby_array_end->state = 0xFF;
            D_L01_001E0030 = (struct Moby *)heap;
            heap += n2 << 8;
            D_L01_001E0034 = n2 << 2;
            moby_list_last = (struct Moby *)((char *)moby_array + total - 0x100);
            heap = (char *)moby_pvar_table_init(n2, (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u));
            level_load_context.mark5_c = heap;
        }
    }

    /* sections 0x60 / 0x5C: pointed-to blobs copied into the heap */
    if (((int *)hdr)[0x60 / 4]) {
        char *pv = ((s8 *)hdr + ((int *)hdr)[(0x60) / 4]);
        DataBlockEntry *tbl = (DataBlockEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);
        int i;
        LoadedMoby *m;

        for (i = 0; i < camera_instance_total; i++) {
            int k = camera_instance_table[i].params;

            if (k < 0) {
                camera_instance_table[i].params = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                camera_instance_table[i].params = (int)heap;
                copy_qwords(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (i = 0; i < sound_slots_base.count; i++) {
            int k = sound_slots_base.table[i].heap;

            if (k < 0) {
                sound_slots_base.table[i].heap = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                sound_slots_base.table[i].heap = (int)heap;
                copy_qwords(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (m = moby_array; m != moby_array_end; m++) {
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
                    copy_qwords(heap, src, size);
                    tbl[k].offset = (int)heap;
                    heap += size;
                }
            }
        }
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }
    level_load_context.mark60 = heap;

    /* section 0x58: moby references through the blob directory */
    if ((s32)hdr->prev_keyframe) {
        int *q = (int *)((s8 *)hdr + (s32)hdr->prev_keyframe);
        DataBlockEntry *tbl = (DataBlockEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= level_load_context.unk_18) {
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
        DataBlockEntry *tbl = (DataBlockEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= level_load_context.unk_18) {
                int *r = (int *)(x + off);

                *r += x;
            }
            q += 2;
        }
    }

    /* section 0x50: moby groups */
    fill_words(moby_groups, 0, 0x440);
    {
    int off = (s32)hdr->anim_layer;

    moby_group_total = 0;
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
            copy_qwords(base, q, size);
        for (i = 0; i < n; i++, offs++) {
            tmp = *offs;
            if (tmp >= 0) {
                int g = (int)(base + tmp);
                unsigned short *src;
                short *dst;

                moby_groups[i] = g;
                src = (unsigned short *)g;
                dst = (short *)src;
                moby_group_total = i + 1;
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
                        if (moby_groups[i] < (int)dst)
                            dst[-1] |= 0x8000;
                        else
                            moby_groups[i] = 0;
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

    moby_group_pool_start = moby_group_total;
    moby_group_total += 0x20;
    if (off) {
        struct SoundGroupVolumesRecord *q = (struct SoundGroupVolumesRecord *)((s8 *)hdr + off);
        char *base = heap;
        DataBlockEntry *tbl;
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
        tbl = (DataBlockEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);
        for (i = 0; i < n; i++) {
            int w = *(int *)q;
            int hi = w >> 16;
            int x = tbl[w & 0xFFFF].offset;

            if (x >= level_load_context.unk_18)
                *(int *)(x + hi) = (int)(base + q->unk_04);
            q = (struct SoundGroupVolumesRecord *)&q->effects_setting;
        }
    }

    }

    /* section 0x78: paths */
    if (hdr->glow_color) {
        struct SoundGroupVolumesRecord *q = (struct SoundGroupVolumesRecord *)((s8 *)hdr + hdr->glow_color);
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

            map_path_table[i] = (char *)e;
            e->unk_04 = 0;
            q = (struct SoundGroupVolumesRecord *)&q->unk_04;
        }
    }

    /* section 0x7C: rails */
    if (((int *)hdr)[0x7C / 4]) {
        struct SoundGroupVolumesRecord *q = (struct SoundGroupVolumesRecord *)((s8 *)hdr + ((int *)hdr)[(0x7C) / 4]);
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
    if (((int *)hdr)[0x74 / 4]) {
        char *q = ((s8 *)hdr + ((int *)hdr)[(0x74) / 4]);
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
    if ((s32)hdr->pvar) {
        char *q = ((s8 *)hdr + (s32)hdr->pvar);
        int n = *(int *)q;
        int i;

        level_cuboids_l01 = heap;
        q += 0x10;
        level_cuboid_count = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words(level_cuboids_l01, 0, n << 7);
        for (i = 0; i < level_cuboid_count; i++) {
            copy_memory_aligned(level_cuboids_l01 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)hdr)[0x6C / 4]) {
        char *q = ((s8 *)hdr + ((int *)hdr)[(0x6C) / 4]);
        int n = *(int *)q;
        int i;

        sphere_table_veldin = heap;
        q += 0x10;
        level_sphere_count = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words(sphere_table_veldin, 0, n << 7);
        for (i = 0; i < level_sphere_count; i++) {
            copy_memory_aligned(sphere_table_veldin + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)hdr)[0x70 / 4]) {
        char *q = ((s8 *)hdr + ((int *)hdr)[(0x70) / 4]);
        int n = *(int *)q;
        int i;

        cylinder_table_veldin = heap;
        q += 0x10;
        level_cylinder_count = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words(cylinder_table_veldin, 0, n << 7);
        for (i = 0; i < level_cylinder_count; i++) {
            copy_memory_aligned(cylinder_table_veldin + (i << 7), q, 0x80);
            q += 0x80;
        }
    }

    /* section 0x88 */
    if (((int *)hdr)[0x88 / 4]) {
        char *s = ((s8 *)hdr + ((int *)hdr)[(0x88) / 4]);
        int size = *(int *)s;

        camera_collider_grid = heap;
        s += 0x10;
        size += 0x4000;
        heap += size;
        copy_memory_aligned(camera_collider_grid, s, size);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x80 */
    if (((int *)hdr)[0x80 / 4]) {
        char *s = ((s8 *)hdr + ((int *)hdr)[(0x80) / 4]);
        int n = *(int *)s;

        D_L01_001DFE74 = heap;
        s += 0x10;
        D_L01_001DFE70 = n;
        heap = (char *)(((int)heap + (n << 4) + 0x83F) & 0xFFFFFFC0u);
        if (n)
            copy_memory_aligned(D_L01_001DFE74, s, (n << 4) + 0x800);
        else
            copy_memory_aligned(D_L01_001DFE74, s, 0x800);
    }

    /* section 0x8C */
    if (((int *)hdr)[0x8C / 4]) {
        char *s = ((s8 *)hdr + ((int *)hdr)[(0x8C) / 4]);
        int n = *(int *)s;

        D_L01_001E00C0 = heap;
        s += 0x10;
        D_L01_001E00B4 = n;
        heap += n << 5;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            copy_memory_aligned(D_L01_001E00C0, s, n << 5);
    }
    particle_array = heap;
    level_load_context.mark64 = heap;
    heap += 0x20000;
    particle_last_index = -1;
    D_L01_001E027C = 0;
    D_L01_001E0284 = 0;
    zero_qwords(D_L01_00220840, 0x200);
    if (level_current >= 0) {
        D_0016C580.moby = 0;
        if (ship_pos[0] > 0.0f) {
            int i;
            LoadedMoby *ship;

            for (i = 19; i >= 0; i--)
                ship_part_mobys_l01[i] = 0;
            ship = moby_spawn(0xD54, 0x80);
            ship->pos.f[0] = ship_pos[0];
            ship->pos.f[1] = ship_pos[1];
            ship->pos.f[2] = ship_pos[2];
            ship->rot[2] = ship_pos[3];
            ship->unk_32 = 0xFF;
            ship->unk_30 = 0x10;
            ship->update = (int)ship_update;
            ship->unk_34 &= ~2;
            if (ship->unk_63)
                ship->unk_63 = 8;
            moby_update_bounds(ship);
            D_0016C580.moby = ship;
            store_current_level_table_value(ship, 0);
            ((MobyClassHeader *)((LoadedMoby *)D_0016C580.moby)->pClass)->unk_0C = 1;
            if (level_current != 11)
                ship_update(D_0016C580.moby);
        }
    }

    heap = (char *)(((int)heap + 0xF) & ~0xF);

    /* section 0x98: the group record and its five tables */
    {
        char *s;
        int size;
        int i;

        s = ((s8 *)hdr + hdr->collision);
        shape_group_table = (struct ShapeGroupTable *)heap;
        size = *(int *)s;
        heap += size;
        copy_memory_aligned(shape_group_table, s + 4, size);
        if (shape_group_table->unk_04)
            shape_group_table->unk_04 += (int)shape_group_table;
        else
            shape_group_table->unk_04 = 0;
        if (shape_group_table->unk_08)
            shape_group_table->unk_08 += (int)shape_group_table;
        else
            shape_group_table->unk_08 = 0;
        if (shape_group_table->unk_0C)
            shape_group_table->unk_0C += (int)shape_group_table;
        else
            shape_group_table->unk_0C = 0;
        if (shape_group_table->unk_10)
            shape_group_table->unk_10 += (int)shape_group_table;
        else
            shape_group_table->unk_10 = 0;
        if (shape_group_table->unk_14)
            shape_group_table->unk_14 += (int)shape_group_table;
        else
            shape_group_table->unk_14 = 0;
        for (i = 0; i < shape_group_table->count; i++) {
            ShapeGroupEntry *e;

            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].unk_00)
                e[1].unk_0C += (int)shape_group_table->unk_04;
            else
                e[1].unk_0C = 0;
            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].unk_02)
                e[1].unk_10 += (int)shape_group_table->unk_08;
            else
                e[1].unk_10 = 0;
            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].unk_04)
                e[1].unk_14 += (int)shape_group_table->unk_0C;
            else
                e[1].unk_14 = 0;
            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].unk_06)
                e[1].unk_18 += (int)shape_group_table->unk_10;
            else
                e[1].unk_18 = 0;
            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].unk_08)
                e[1].unk_1C += (int)shape_group_table->unk_14;
            else
                e[1].unk_1C = 0;
        }
        {
            int bytes;

            zone_target_lists = (int)heap;
            bytes = shape_group_table->count * 0xE0;
            heap += bytes;
            fill_words((void *)zone_target_lists, 0, bytes);
        }
    }

    if (level_occlusion_data && (s32)hdr->guber) {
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
        if (level_chunk_current.count) {
            q += n1 * 2;
            if (level_chunk_current.unk_18 == n1)
                bad1 = 0;
            level_chunk_current.unk_1C = bad1 == 0;
        } else if (tfrag_total_veldin == n1) {
            int i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (((Tfrag *)tfrags_veldin)[i].unk_3D != q[1])
                    bad1 = 1;
                q += 2;
            }
        } else {
            q += n1 * 2;
        }
        bad2 = 1;
        if (tie_bounds_end - tie_bounds == n2) {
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
            LoadedMoby *m;
            unsigned short *table;
            int i;

            table = D_L01_001E0EE4 + 0x78000;
            fill_words(table, -1, 0x10000);
            for (i = 0; i < n3; i++) {
                if ((unsigned)(q[i * 2 + 1] + 0x4000) < 0x8000)
                    table[q[i * 2 + 1] + 0x4000] = q[i * 2];
            }
            for (m = moby_array; m->state != 0xFF; m++) {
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
            if (tfrag_total_veldin > 0) {
                unsigned short *e = (unsigned short *)(tfrags_veldin + 0x3A);
                int left = tfrag_total_veldin;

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

                ((Tfrag *)tfrags_veldin)[i].unk_3A = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        if (bad2) {
            TieBounds *t;
            unsigned short *table;
            int i;

            table = D_L01_001E0EE4 + 0x78000;
            q = &q0[n1 * 2 + 4];
            fill_words(table, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((unsigned)q[i * 2 + 1] < 0x4000)
                    table[q[i * 2 + 1]] = q[i * 2];
            }
            for (t = tie_bounds; t != tie_bounds_end; t++) {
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
        LoadedMoby *moby;
        TieBounds *tie;

        for (moby = moby_array; moby != moby_list_last; moby++)
            moby->unk_36 = 0x7F80;
        for (tie = tie_bounds; tie != tie_bounds_end; tie++)
            tie->occl = 0x7F80;
        if (tfrag_total_veldin > 0) {
            unsigned short *e = (unsigned short *)(tfrags_veldin + 0x3A);
            int left = tfrag_total_veldin;

            do {
                *e = 0x7F80;
                e = (unsigned short *)((char *)e + 0x40);
            } while (--left);
        }
        level_occlusion_mode = 0;
        level_chunk_current.unk_1C = 0;
    }
    reset_draw_queues();
    hero_reset();
    hero_level_start();
    camera_system_init();
    camera_manager_update();
    pad_history_clear(0);
    shared_state_reset();
    entity_slots_reset();
    func_L01_00457528();
    func_L01_00457558();
    death_list_clear();
    font_color_codes_on_level();
    projectile_moby_list = 0;
    {
        int i;

        for (i = 7; i >= 0; i--)
            D_L01_0021FAB8[i].unk_00 = 0;
        for (i = 11; i >= 0; i--)
            (&D_L01_001E238C)[i - 11] = 0;
    }
    D_L01_0021FEB8[0] = 0;
    D_L01_001E0180 = 0;
    qwack_duck_moby_list = 0;
    D_L01_001D7B80 = 0xE0;
    D_L01_001D7B88 = 0xE0;
    D_L01_001D7B8C = 0xE0;
    D_L01_001D7B90 = 0xE0;
    D_L01_001D7B94 = 0xE0;
    frame_counter = 0;
    nanotech_holder_leader = 0;
    if (D_0016C580.moby)
        ((struct Moby *)D_0016C580.moby)->light = hero.body_moby->light;
    screen_fade_in_start(0, 7.0f);
    switch (level_current) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        D_L01_001DF940 = D_L01_001D6128;
        break;
    default:
        D_L01_001DF940 = D_L01_001D60F8;
        break;
    }
    D_L01_001D6158 = D_L01_001DF940;
    return heap;
}
/* localdecomp:end func_L01_00428098 */
