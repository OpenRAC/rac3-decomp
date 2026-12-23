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

/* collision_load: takes the level's collision file. Its three header offsets give the
   terrain coll_line uses, the hero's groups and the camera's groups, whose groups' data
   offsets it relocates. */
void collision_load(s32 *header) {
    s32 i;
    s32 j;

    if (header[0] != 0) {
        coll_result[0] = (u8 *)header + header[0];
    }
    if (header[1] != 0) {
        hero_collision_groups = (CollisionGroupList *)((u8 *)header + header[1]);
        for (i = 0; i < hero_collision_groups->count; i++) {
            hero_collision_groups->groups[i].data = (s32)((u8 *)hero_collision_groups + hero_collision_groups->groups[i].data);
        }
    } else {
        hero_collision_groups = 0;
    }
    if (header[2] != 0) {
        camera_collision_groups = (CollisionGroupList *)((u8 *)header + header[2]);
        for (j = 0; j < camera_collision_groups->count; j++) {
            camera_collision_groups->groups[j].data = (s32)((u8 *)camera_collision_groups + camera_collision_groups->groups[j].data);
        }
    } else {
        camera_collision_groups = 0;
    }
}
/* localdecomp:end func_L01_00427E58 */

/* localdecomp:start func_L01_00427F18 */
typedef struct {
    f32 x;
    f32 y;
} MobyClassSize;

/* Works out the size in KB of each loaded moby class from the gaps between their data offsets
   (the last one ends at end_offset) and sorts them largest first. Nothing is done with the
   result, so it was probably a memory report with the printing removed. */
void moby_class_size_report(s32 *classes, s32 count, s32 *end_offset) {
    MobyClassSize sizes[512];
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
typedef int TI128__428098 __attribute__((mode(TI)));
typedef union { TI128__428098 q; float f[4]; int i[4]; } Vec_428098;


typedef struct {
    char pad00[0xC];
    char *data;                   /* 0x0C: the level data image */
    int i10;
    int i14;
    int i18;
    char pad1C[0x2C];
    char *heap;                   /* 0x48 */
    char *mark4C;
    char *mark50;
    char *mark54;
    char *mark58;
    char *mark5C;
    char *mark60;
    char *mark64;
} LevelLoadContext;

typedef struct { char pad00[0x64C]; int f64C; char pad650[0x18]; int f668; int f66C; char pad670[0x79A4 - 0x670]; int i79A4; char pad79A8[0x18]; int i79C0; int i79C4; } LevelDiscToc;
typedef struct { char pad00[0x25C]; int i23C; int i240; int i244; } Cfg_428098;
typedef struct { void *moby; char pad04[0x3C]; int i40; int i44; int i48; } Sel_428098;
typedef struct { char pad00[8]; int i8; char pad0C[0x84]; } LevelSoundRecord;  /* 0x90 */
typedef struct { char pad00[0xB8]; int count; LevelSoundRecord *table; } SoundSystem;
typedef struct { char pad00[0xC]; int count; int i10; unsigned short *bits; int i18; int i1C; float pos[2][4]; float dir[2][4]; } Tutorial_428098;
typedef struct { char pad00[4]; char *p4; char *p8; int iC; int i10; int i14; } Coll_428098;

typedef struct {
    Vec_428098 bounds;              /* 0x00 */
    unsigned short h10;
    short h12;
    unsigned short h14;
    short h16;
    short h18;
    unsigned short h1A;
    unsigned char b1C;
    unsigned char b1D;            /* class index */
    unsigned char b1E;
    unsigned char b1F;
} TieBounds;                       /* 0x20 */

typedef struct { Vec_428098 row[4]; } InstanceMatrix;   /* 0x40 */

typedef struct {
    char pad00[0x20];
    int first;                    /* 0x20: the class's first tie index */
    char pad24[0xC];
    char *table;                  /* 0x30 */
    char pad34[4];
    short h38;
    char pad3A[4];
    unsigned short h3E;
    float f40;
    char pad44[0xC];
    Vec_428098 sphere;              /* 0x50: centreXYZ and radius */
} TieClass;

typedef struct {
    Vec_428098 bounds;              /* 0x00 */
    float f10;
    char pad14[3];
    unsigned char b17;
    short h18;
    unsigned char b1A;            /* class index */
    unsigned char b1B;
    unsigned short h1C;
    unsigned short h1E;
} ShrubBounds;                     /* 0x20 */

typedef struct {
    char pad00[0xC];
    float fC;
    char pad10[6];
    unsigned short h16;
    ShrubBounds *first;            /* 0x18 */
    float *p1C;
    float f20;
} ShrubClass;

typedef struct {
    char pad00[0x10];
    Vec_428098 pos;                 /* 0x10 */
    unsigned char state;          /* 0x20 */
    unsigned char b21;
    char pad22[2];
    char *pClass;                 /* 0x24 */
    char pad28[4];
    float f2C;
    unsigned char b30;
    char pad31;
    unsigned short h32;
    unsigned short h34;
    unsigned short h36;
    int i38;
    char pad3C[0x27];
    unsigned char b63;
    int i64;
    int i68;
    char pad6C[0x12];
    unsigned char b7E;
    char pad7F[0x2B];
    short oClass;                 /* 0xAA */
    char padAC[4];
    unsigned char bB0;
    unsigned char bB1;
    short hB2;
    short hB4;
    short hB6;
    char padB8[0x38];
    float rot[4];                 /* 0xF0 */
} LoadedMoby;                      /* 0x100 */

typedef struct { char pad00[0xC]; unsigned char b0C; char pad0D[0x17]; float f24; char pad28[0x1C]; unsigned short h44; } MobyClassHeader;

typedef struct {
    short h0, h2, h4, h6, h8;
    char pad0A[2];
    int iC, i10, i14, i18, i1C;
    char pad20[0x10];
} ShapeGroupEntry;                /* 0x30 */

typedef struct ShapeGroupTable {
    int count;                    /* 0x00 */
    char *p4;
    char *p8;
    char *pC;
    char *p10;
    char *p14;
    char pad18[0x18];
    ShapeGroupEntry entries[0];   /* 0x30 */
} ShapeGroupTable;

typedef struct { int offset; int size; } DataBlockEntry;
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
typedef struct { int i0; int i4; } LevelPathHeader;
typedef struct { Vec_428098 head; char *data; int i14; char pad18[8]; } LevelRail;   /* 0x20 */
extern LevelRail *level_rails;
extern int level_rail_count;
extern char *particle_array;
extern int D_L01_001E027C;
extern int particle_last_index;
extern int D_L01_001E0284;

extern LevelLoadContext level_load_context;
extern LevelDiscToc disc_toc;
extern char *level_wad_buffer;
extern char game_camera[];
extern char moby_anim_layers[];
typedef struct { int i0; char pad04[0xB3]; unsigned char lang; } LevelLoadOptions;
extern LevelLoadOptions display_is_50hz;
extern float frame_time_scale;
extern Coll_428098 coll_result_00428098;
extern char D_L01_001EAA80[];
extern char D_L01_001DFBC0[];
extern char D_L01_00201D60[];
extern char D_L01_0021DD60[];
extern Cfg_428098 fog_flash_view_settings;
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
extern Sel_428098 D_0016C580;
extern Tutorial_428098 level_chunk_current;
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
typedef struct { char pad00[0x36]; unsigned short h36; char pad38[2]; unsigned short h3A; char pad3C; unsigned char b3D; char pad3E[2]; } Tfrag;   /* 0x40 */
extern char *tfrags_veldin;
typedef struct { char pad00[0x2C]; int count; } HelpTextHeader;
extern HelpTextHeader help_state;
extern unsigned char D_001A7BB2[]; /* option bytes; [2] is the language */
typedef struct { int offset; int pad4[3]; } HelpTextEntry;
extern HelpTextEntry *help_table;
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
extern ShrubClass *shrub_classes[];
extern unsigned char shrub_class_slot_table[];
typedef struct { float f0, f4, f8; int iC; float f10, f14, f18; int i1C; } CameraInstance;
extern CameraInstance *camera_instance_table;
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
typedef struct { short h0; char pad02[0x7E]; } Bank_428098;
extern Bank_428098 D_L01_0021FAB8[];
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
extern void func_L01_0044DF00(int);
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
extern void moby_lights_apply(void *);
extern void func_L01_004AB070(void *);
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
typedef struct { char pad00[0x25C0]; LoadedMoby *body_moby; } HeroMobyView;
extern HeroMobyView hero;
extern int level_sound_base_index;
extern unsigned char progress_flags[];
extern unsigned char moby_kill_counts[];
typedef struct { char pad00[0x464]; unsigned char spent[1]; } Spent_428098;
extern Spent_428098 checkpoint_saved_record;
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
    char *hdr = level_load_context.data;
    char *heap = level_load_context.heap;
    short *idx; /* moby index by file order */
    int tmp; /* scratch int: section 0x44's data base, a group's offset and end flag in the group loop */
    char *p;
    float *ship_pos;

    if (!fresh_load) {
        disc_read(heap, disc_toc.i79C0 + disc_toc.i79A4, disc_toc.i79C4);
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
    if (display_is_50hz.i0) {
        if (frame_time_scale == 1.0f)
            func_L01_0044DF00(1);
    } else {
        if (frame_time_scale != 1.0f)
            func_L01_0044DF00(0);
    }
    coll_result_00428098.p4 = D_L01_001EAA80;
    coll_result_00428098.p8 = D_L01_001DFBC0;
    coll_result_00428098.iC = 0;
    coll_result_00428098.i10 = 0;
    coll_result_00428098.i14 = 0;
    zero_qwords(D_L01_00201D60, 0x1C000);
    zero_qwords(D_L01_0021DD60, 0xC0);

    /* section 0: the level header */
    p = (hdr + ((int *)hdr)[(0) / 4]);
    fog_flash_view_settings.i23C = *(int *)p;
    p += 4;
    fog_flash_view_settings.i240 = *(int *)p;
    p += 4;
    fog_flash_view_settings.i244 = *(int *)p;
    p += 4;
    level_fog_red = *(unsigned char *)p;
    p += 4;
    level_fog_green = *(unsigned char *)p;
    p += 4;
    level_fog_blue = *(unsigned char *)p;
    p += 4;
    level_fog_near_dist = *(float *)p;
    level_fog_far_dist = *(float *)(p + 4);
    level_fog_near_intensity = *(float *)(p + 8);
    level_fog_far_intensity = *(float *)(p + 0xC);
    level_death_height = *(float *)(p + 0x10);
    level_custom_gravity = 0;
    p += 0x14;
    if (*(int *)p) {
        level_custom_gravity = 1;
        level_gravity_point = *(float *)(p + 4);
        level_gravity_point_y = *(float *)(p + 8);
        level_gravity_point_z = *(float *)(p + 0xC);
        D_L01_001DFC5C = 1.0f;
    }
    ship_pos = (float *)(p + 0x10);
    p += 0x20;
    D_0016C580.i40 = *(int *)p;
    D_0016C580.i44 = *(int *)(p + 4);
    D_0016C580.i48 = *(int *)(p + 8);
    level_chunk_current.count = 0;
    p += 0x10;
    if (*(int *)(p + 0xC)) {
        int i;

        level_chunk_current.count = *(int *)(p + 0xC);
        for (i = 0; i < level_chunk_current.count; i++) {
            float *e = (float *)((char *)&level_chunk_current + (i << 4));

            e[8] = *(float *)p;
            e[9] = *(float *)(p + 4);
            e[10] = *(float *)(p + 8);
            e[16] = *(float *)(p + 0x10);
            e[17] = *(float *)(p + 0x14);
            e[18] = *(float *)(p + 0x18);
            p += 0x20;
        }
    } else {
        p += 0x20;
    }
    level_sound_base_index = *(int *)p;
    D_L01_001D60EC = *(int *)(p + 4);
    fog_apply(0);
    D_L01_001E0EC0 = 983040.0f;
    D_L01_001E0DD8 = 500.0f;
    D_L01_001E0F14 = 0x3C0;
    D_L01_001E0050 = 0x3C0;
    D_L01_001E0288 = 0x7D0000;
    gfx_set_fill_color(fog_flash_view_settings.i23C, fog_flash_view_settings.i240, fog_flash_view_settings.i244);
    vif0_send_chain(D_00100AE0);
    zero_qwords(light_slots, 0x100);
    zero_qwords(light_piece_lists, 0x180);
    zero_qwords(D_L01_001F1740, 0x400);

    /* section 4: up to twelve 64-byte records */
    {
        char *s = (hdr + ((int *)hdr)[(4) / 4]);
        int n = *(int *)s;

        s += 0x10;
        if (n >= 12)
            n = 12;
        if (n)
            copy_memory_aligned(D_L01_001F1740, s, n << 6);
    }

    /* section 0x84 */
    if (((int *)hdr)[0x84 / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x84) / 4]);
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
                char *e = entries + (i << 7);

                if (*(int *)(e + 0x48) < 0)
                    *(int *)(e + 0x48) = 11;
                if (*(int *)(e + 0x4C) < 0)
                    *(int *)(e + 0x4C) = 11;
            }
        }
    } else {
        D_L01_001DFE78 = 0;
    }
    {
        int i;

        for (i = 0; i < tfrag_total_veldin; i++)
            ((Tfrag *)tfrags_veldin)[i].h36 = 0xFFFF;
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
    level_load_context.mark4C = heap;

    {
        int c;
    /* section 0x10: the help text of the current language (D_001A7BB2[2]) */
    if (((int *)hdr)[0x10 / 4]) {
        int lang = display_is_50hz.lang * 4;
        char *s = hdr + *(int *)(hdr + lang + 0x10);
        int size;
        int i;

        help_state.count = *(int *)s;
        s += 4;
        size = *(int *)s;
        s += 4;
        help_table = (HelpTextEntry *)heap;
        size += 3;
        size &= ~3;
        copy_memory_aligned(heap, s, size);
        for (i = 0; i < help_state.count; i++) {
            int delta = (int)help_table;

            help_table[i].offset += delta;
        }
        heap = (char *)(((int)(heap + size) + 0x3F) & 0xFFFFFFC0u);
    }
    level_load_context.mark50 = heap;

    /* section 0x34: the ties */
    {
        char *s = (hdr + ((int *)hdr)[(0x34) / 4]);
        int n = *(int *)s;
        char *mark;
        int last;
        int i;

        s += 0x10;
        tie_total = n;
        if (n >= 0x1000)
            tie_total = 0xFFF;
        tie_bounds = (TieBounds *)heap;
        D_L01_001E0EE4 = (unsigned short *)level_load_context.i14;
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
            Vec_428098 *r1;
            Vec_428098 *r2;

            tie->b1D = tie_class_slot_table[*(int *)s];
            if (tie->b1D != last) {
                tie_class_table[tie->b1D]->first = i;
                tie_class_table[tie->b1D]->h3E = 0;
                tie_class_table[tie->b1D]->table = mark;
                last = tie->b1D;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            tie_class_table[tie->b1D]->h3E++;
            draw = *(int *)(s + 4) >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((tie_class_table[tie->b1D]->h38 + 3) >> 1) << 2;
            tie->b1C = draw;
            tie->h18 = 0;
            tie->h1A = 0xFFFF;
            tie->h16 = 0;
            tie->h14 = 0xFFFF;
            tie->b1F = 0xFF;
            occl = *(int *)(s + 0xC);
            m->row[0].q = *(TI128__428098 *)(s + 0x10);
            m->row[1].q = *(TI128__428098 *)(s + 0x20);
            m->row[2].q = *(TI128__428098 *)(s + 0x30);
            m->row[3].q = *(TI128__428098 *)(s + 0x40);
            s += 0x50;
            if (m->row[0].f[0] * (m->row[1].f[1] * m->row[2].f[2] - m->row[1].f[2] * m->row[2].f[1])
                + m->row[1].f[0] * (m->row[0].f[2] * m->row[2].f[1] - m->row[0].f[1] * m->row[2].f[2])
                + m->row[2].f[0] * (m->row[0].f[1] * m->row[1].f[2] - m->row[0].f[2] * m->row[1].f[1]) < 0.0f)
                tie->b1E |= 8;
            tie->h10 = occl;
            tie->h12 = i;
            m->row[3].f[3] = tie_class_table[tie->b1D]->f40;
            vec_rotate_by_matrix(tie, &tie_class_table[tie->b1D]->sphere, m);
            scale = vec_length(&m->row[0]);
            scale = fmax_asm(scale, vec_length(r1));
            scale = fmax_asm(scale, vec_length(r2));
            tie->bounds.f[3] = tie_class_table[tie->b1D]->sphere.f[3] * scale;
            vec4_scale(tie, tie, m->row[3].f[3]);
            vec_add_ba(tie, tie, &m->row[3]);
            (tie_instances + i)->row[0].f[3] = 1.0f / vec_length(&(tie_instances + i)->row[0]);
            (tie_instances + i)->row[1].f[3] = 1.0f / vec_length(&(tie_instances + i)->row[1]);
            (tie_instances + i)->row[2].f[3] = 1.0f / vec_length(&(tie_instances + i)->row[2]);
            tie->h18 = *(unsigned short *)s;
            s += 0x10;
        }
        fill_words(heap, 0, mark - heap);
        heap = (char *)(((int)(mark) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x94: tie groups */
    if (((int *)hdr)[0x94 / 4]) {
        short *s = (short *)(hdr + ((int *)hdr)[(0x94) / 4]);
        int idx = *s++;

        while (idx != -1) {
            if (idx < tie_total) {
                TieBounds *tie = tie_bounds + idx;
                TieClass *cls = tie_class_table[tie->b1D];
                int n = *s;
                int w = cls->h38 + 3;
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
        int *s = (int *)(hdr + ((int *)hdr)[(0x38) / 4]);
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
        char *s = (hdr + ((int *)hdr)[(0x40) / 4]);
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
            Vec_428098 *r1;
            Vec_428098 *r2;
            float a, b, scale, t;
            int w, h, r, g, bl;

            shrub->b1A = cls;
            if (cls != last) {
                last = cls;
                shrub_classes[cls]->first = shrub;
                shrub_classes[cls]->h16 = 0;
            }
            shrub_classes[cls]->h16++;
            shrub->h18 = i;
            shrub->f10 = *(float *)(s + 4);
            if (shrub->f10 < 16.0f)
                shrub->f10 = 16.0f;
            shrub->b1B = 0;
            shrub->h1E = 0xFFFF;
            if (shrub_classes[cls]->p1C) {
                shrub->b17 = *shrub_classes[cls]->p1C;
                t = shrub->b17 + 24.0f;
                if (shrub->f10 < t)
                    shrub->f10 = t;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            m->row[0].q = *(TI128__428098 *)(s + 0x10);
            m->row[1].q = *(TI128__428098 *)(s + 0x20);
            m->row[2].q = *(TI128__428098 *)(s + 0x30);
            m->row[3].q = *(TI128__428098 *)(s + 0x40);
            m->row[3].f[3] = shrub_classes[cls]->f20;
            m->row[2].i[3] = 0;
            s += 0x50;
            if (shrub_classes[cls]->p1C && !((int *)shrub_classes[cls]->p1C)[7]) {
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
            shrub->h1C = *(unsigned short *)s;
            s += 0x10;
            vec_rotate_by_matrix(shrub, shrub_classes[cls], m);
            scale = vec_length(&m->row[0]);
            scale = fmax_asm(scale, vec_length(r1));
            scale = fmax_asm(scale, vec_length(r2));
            shrub->bounds.f[3] = shrub_classes[cls]->fC * scale;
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
            moby_lights_apply((void *)0x70000000);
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
            *(int *)((char *)shrub_instances + c * 0x40 + 0x1C) = (b << 16) | (g << 8) | r;
        }
    }

    }
    /* section 0x44: another relocated pointer table */
    {
        int *s = (int *)(hdr + ((int *)hdr)[(0x44) / 4]);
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
        char *s = (hdr + ((int *)hdr)[(8) / 4]);
        int n = *(int *)s;

        camera_instance_table = (CameraInstance *)heap;
        s += 0x10;
        camera_instance_total = n;
        heap += n << 5;
        if (n)
            fill_words(camera_instance_table, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        {
            int i;

            for (i = 0; i < camera_instance_total; i++) {
                CameraInstance *e = &camera_instance_table[i];

                e->iC = *(int *)s;
                s += 4;
                e->f0 = ((float *)s)[0];
                e->f4 = ((float *)s)[1];
                e->f8 = ((float *)s)[2];
                s += 0xC;
                e->f10 = ((float *)s)[0];
                e->f14 = ((float *)s)[1];
                e->f18 = ((float *)s)[2];
                s += 0xC;
                e->i1C = *(int *)s;
                s += 4;
            }
        }
    }

    /* section 0xC: 0x90-byte records */
    if (((int *)hdr)[0xC / 4]) {
        char *s = (hdr + ((int *)hdr)[(0xC) / 4]);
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
                func_L01_004AB070(e);
            }
        } else {
            sound_slots_base.table = 0;
        }
    }

    /* section 0x4C: the mobys */
    level_load_context.mark58 = heap;
    idx = level_moby_index_map;
    {
        char *p = (hdr + ((int *)hdr)[(0x4C) / 4]);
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
                if (checkpoint_saved_record.spent[uid]) {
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
                m->hB2 = uid;
                m->bB0 = cls;
                m->bB1 = w2 & 0xF;
                if (flags == 0)
                    m->bB1 |= 0x80;
                m->hB4 = bolts;
                m->hB6 = xp;
                if (m->pClass)
                    m->f2C = ((MobyClassHeader *)m->pClass)->f24 * *(float *)p;
                p += 4;
                m->h32 = *(unsigned short *)p;
                p += 4;
                m->b30 = *(unsigned char *)p;
                p += 0xC;
                m->pos.f[0] = ((float *)p)[0];
                m->pos.f[1] = ((float *)p)[1];
                m->pos.f[2] = ((float *)p)[2];
                p += 0xC;
                m->rot[0] = ((float *)p)[0];
                m->rot[1] = ((float *)p)[1];
                m->rot[2] = ((float *)p)[2];
                p += 0xC;
                m->b21 = *(unsigned char *)p;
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
                m->h36 = 0x7F80;
                p += 4;
                m->i68 = pv;
                if (*(int *)p == 0)
                    m->h36 = 0;
                p += 4;
                if (m->pClass)
                    ((MobyClassHeader *)m->pClass)->h44 |= *(unsigned short *)p;
                m->h34 |= *(unsigned short *)p;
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
                m->i38 = upd;
                m->b7E &= 0xFE;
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
            LoadedMoby *dummy = moby_array + count;

            moby_array_dummy = dummy;
            moby_init(dummy, 0);
            dummy->state = 0xFD;
            heap += total;
            moby_array_end = moby_array_dummy + 1;
            moby_array_end->state = 0xFF;
            D_L01_001E0030 = (LoadedMoby *)heap;
            heap += n2 << 8;
            D_L01_001E0034 = n2 << 2;
            moby_list_last = (LoadedMoby *)((char *)moby_array + total - 0x100);
            heap = (char *)moby_pvar_table_init(n2, (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u));
            level_load_context.mark5C = heap;
        }
    }

    /* sections 0x60 / 0x5C: pointed-to blobs copied into the heap */
    if (((int *)hdr)[0x60 / 4]) {
        char *pv = (hdr + ((int *)hdr)[(0x60) / 4]);
        DataBlockEntry *tbl = (DataBlockEntry *)(hdr + ((int *)hdr)[(0x5C) / 4]);
        int i;
        LoadedMoby *m;

        for (i = 0; i < camera_instance_total; i++) {
            int k = camera_instance_table[i].i1C;

            if (k < 0) {
                camera_instance_table[i].i1C = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                camera_instance_table[i].i1C = (int)heap;
                copy_qwords(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (i = 0; i < sound_slots_base.count; i++) {
            int k = sound_slots_base.table[i].i8;

            if (k < 0) {
                sound_slots_base.table[i].i8 = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                sound_slots_base.table[i].i8 = (int)heap;
                copy_qwords(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (m = moby_array; m != moby_array_end; m++) {
            if (m->oClass == 0) {
                m->i68 = 0;
            } else {
                int k = m->i68;

                if (k < 0) {
                    m->i68 = 0;
                } else {
                    int size = tbl[k].size;
                    char *src = pv + tbl[k].offset;

                    m->i68 = (int)heap;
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
    if (((int *)hdr)[0x58 / 4]) {
        int *q = (int *)(hdr + ((int *)hdr)[(0x58) / 4]);
        DataBlockEntry *tbl = (DataBlockEntry *)(hdr + ((int *)hdr)[(0x5C) / 4]);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= level_load_context.i18) {
                int *r = (int *)(x + off);

                if (*r >= 0)
                    *r = idx[*r];
            }
            q += 2;
        }
    }

    /* section 0x64: pointer relocations through the blob directory */
    if (((int *)hdr)[0x64 / 4]) {
        int *q = (int *)(hdr + ((int *)hdr)[(0x64) / 4]);
        DataBlockEntry *tbl = (DataBlockEntry *)(hdr + ((int *)hdr)[(0x5C) / 4]);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= level_load_context.i18) {
                int *r = (int *)(x + off);

                *r += x;
            }
            q += 2;
        }
    }

    /* section 0x50: moby groups */
    fill_words(moby_groups, 0, 0x440);
    {
    int off = ((int *)hdr)[0x50 / 4];

    moby_group_total = 0;
    if (off) {
        char *q = hdr + off;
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
    int off = ((int *)hdr)[0x54 / 4];

    moby_group_pool_start = moby_group_total;
    moby_group_total += 0x20;
    if (off) {
        char *q = hdr + off;
        char *base = heap;
        DataBlockEntry *tbl;
        int size;
        int n;
        int i;

        size = *(int *)q;
        q += 4;
        n = *(int *)q;
        q += 0xC;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            copy_qwords(base, q, size);
        q += size;
        tbl = (DataBlockEntry *)(hdr + ((int *)hdr)[(0x5C) / 4]);
        for (i = 0; i < n; i++) {
            int w = *(int *)q;
            int hi = w >> 16;
            int x = tbl[w & 0xFFFF].offset;

            if (x >= level_load_context.i18)
                *(int *)(x + hi) = (int)(base + *(int *)(q + 4));
            q += 8;
        }
    }

    }

    /* section 0x78: paths */
    if (((int *)hdr)[0x78 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x78) / 4]);
        char *src;
        int size;
        int i;

        level_path_count = *(int *)q;
        src = q + *(int *)(q + 4);
        size = *(int *)(q + 8);
        level_path_data = heap;
        heap += size;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            copy_qwords(level_path_data, src, size);
        for (i = 0; i < level_path_count; i++) {
            LevelPathHeader *e = (LevelPathHeader *)(level_path_data + *(int *)q);

            map_path_table[i] = (char *)e;
            e->i4 = 0;
            q += 4;
        }
    }

    /* section 0x7C: rails */
    if (((int *)hdr)[0x7C / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x7C) / 4]);
        char *src;
        char *copy;
        int n;
        int size;
        int i;

        n = *(int *)q;
        level_rail_count = n;
        src = q + *(int *)(q + 4);
        size = *(int *)(q + 8);
        level_rails = (LevelRail *)heap;
        heap += n << 5;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        for (i = 0; i < level_rail_count; i++) {
            *(TI128__428098 *)&level_rails[i] = *(TI128__428098 *)q;
            q += 0x10;
            level_rails[i].i14 = *(int *)q;
            q += 0x10;
        }
        copy = heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            copy_qwords(copy, src, size);
        for (i = 0; i < level_rail_count; i++) {
            level_rails[i].data = copy + *(int *)q;
            q += 4;
        }
    }

    /* section 0x74: clip volumes, 0x90-byte records from 0x80-byte sources */
    if (((int *)hdr)[0x74 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x74) / 4]);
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
    if (((int *)hdr)[0x68 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x68) / 4]);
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
        char *q = (hdr + ((int *)hdr)[(0x6C) / 4]);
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
        char *q = (hdr + ((int *)hdr)[(0x70) / 4]);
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
        char *s = (hdr + ((int *)hdr)[(0x88) / 4]);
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
        char *s = (hdr + ((int *)hdr)[(0x80) / 4]);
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
        char *s = (hdr + ((int *)hdr)[(0x8C) / 4]);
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
            ship->h32 = 0xFF;
            ship->b30 = 0x10;
            ship->i64 = (int)ship_update;
            ship->h34 &= ~2;
            if (ship->b63)
                ship->b63 = 8;
            moby_update_bounds(ship);
            D_0016C580.moby = ship;
            store_current_level_table_value(ship, 0);
            ((MobyClassHeader *)((LoadedMoby *)D_0016C580.moby)->pClass)->b0C = 1;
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

        s = (hdr + ((int *)hdr)[(0x98) / 4]);
        shape_group_table = (ShapeGroupTable *)heap;
        size = *(int *)s;
        heap += size;
        copy_memory_aligned(shape_group_table, s + 4, size);
        if (shape_group_table->p4)
            shape_group_table->p4 += (int)shape_group_table;
        else
            shape_group_table->p4 = 0;
        if (shape_group_table->p8)
            shape_group_table->p8 += (int)shape_group_table;
        else
            shape_group_table->p8 = 0;
        if (shape_group_table->pC)
            shape_group_table->pC += (int)shape_group_table;
        else
            shape_group_table->pC = 0;
        if (shape_group_table->p10)
            shape_group_table->p10 += (int)shape_group_table;
        else
            shape_group_table->p10 = 0;
        if (shape_group_table->p14)
            shape_group_table->p14 += (int)shape_group_table;
        else
            shape_group_table->p14 = 0;
        for (i = 0; i < shape_group_table->count; i++) {
            ShapeGroupEntry *e;

            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].h0)
                e[1].iC += (int)shape_group_table->p4;
            else
                e[1].iC = 0;
            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].h2)
                e[1].i10 += (int)shape_group_table->p8;
            else
                e[1].i10 = 0;
            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].h4)
                e[1].i14 += (int)shape_group_table->pC;
            else
                e[1].i14 = 0;
            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].h6)
                e[1].i18 += (int)shape_group_table->p10;
            else
                e[1].i18 = 0;
            e = (ShapeGroupEntry *)shape_group_table + i;
            if (e[1].h8)
                e[1].i1C += (int)shape_group_table->p14;
            else
                e[1].i1C = 0;
        }
        {
            int bytes;

            zone_target_lists = (int)heap;
            bytes = shape_group_table->count * 0xE0;
            heap += bytes;
            fill_words((void *)zone_target_lists, 0, bytes);
        }
    }

    if (level_occlusion_data && ((int *)hdr)[0x90 / 4]) {
        int *q = (int *)(hdr + ((int *)hdr)[(0x90) / 4]);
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
            if (level_chunk_current.i18 == n1)
                bad1 = 0;
            level_chunk_current.i1C = bad1 == 0;
        } else if (tfrag_total_veldin == n1) {
            int i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (((Tfrag *)tfrags_veldin)[i].b3D != q[1])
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

                if (tie_bounds[i].h10 != id)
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
                if (m->h36 != 0x7F80) {
                    if ((unsigned)(m->hB2 + 0x4000) < 0x8000) {
                        short v = table[m->hB2 + 0x4000];

                        if (v < 0)
                            m->h36 = 0x7F80;
                        else
                            m->h36 = ((v >> 3) << 8) | (1 << (v & 7));
                    } else {
                        m->h36 = 0x7F80;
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

                ((Tfrag *)tfrags_veldin)[i].h3A = ((w >> 3) << 8) | (1 << (w & 7));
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
                int id = t->h10;

                if ((unsigned)id < 0x4000) {
                    short v = table[id];

                    if (v < 0)
                        t->h10 = 0x7F80;
                    else
                        t->h10 = ((v >> 3) << 8) | (1 << (v & 7));
                } else {
                    t->h10 = 0x7F80;
                }
            }
        } else {
            int i;

            q = &q0[n1 * 2 + 4];
            for (i = 0; i < n2; i++) {
                int w = q[0];

                tie_bounds[i].h10 = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        level_occlusion_mode = 2;
    } else {
        LoadedMoby *moby;
        TieBounds *tie;

        for (moby = moby_array; moby != moby_list_last; moby++)
            moby->h36 = 0x7F80;
        for (tie = tie_bounds; tie != tie_bounds_end; tie++)
            tie->h10 = 0x7F80;
        if (tfrag_total_veldin > 0) {
            unsigned short *e = (unsigned short *)(tfrags_veldin + 0x3A);
            int left = tfrag_total_veldin;

            do {
                *e = 0x7F80;
                e = (unsigned short *)((char *)e + 0x40);
            } while (--left);
        }
        level_occlusion_mode = 0;
        level_chunk_current.i1C = 0;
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
            D_L01_0021FAB8[i].h0 = 0;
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
        *(long *)((char *)D_0016C580.moby + 0x38) = *(long *)((char *)hero.body_moby + 0x38);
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
