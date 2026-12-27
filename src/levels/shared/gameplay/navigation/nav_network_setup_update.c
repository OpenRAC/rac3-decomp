#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L40_00414C40 */

typedef struct {
    u8 pad0[0x10];
    s16 tag;
    s16 box_count;
    s16 sphere_count;
    s16 cylinder_count;
    u8 pad18[4];
    s32 *boxes;
    s32 *spheres;
    s32 *cylinders;
    s32 *l3;
    u8 pad2C[4];
} NavSetupDataEntry;

typedef struct {
    u8 pad0[0x20];
    NavSetupDataEntry e[1];
} NavSetupDataTable;

extern NavSetupDataTable *nav_setup_data;
extern s32 *map_path_table[];
extern u8 *level_cuboids_l40;
extern u8 *level_cylinders;
extern u8 ranger_debris_pieces[1];
__asm__(".extern D_L40_00247510, 4");
extern f32 D_L40_00247510;

extern void path_table_init(s32 **paths, s32 *counts, s32 n);
extern s32 path_marker_add(void *p, s32 a1, f32 a, f32 b);
extern void nav_nodes_link_visible(u8 *p);
extern f32 vec_length(void *v);
extern s32 nav_zone_add(vu0_q *a0, f32 f12, f32 f13, f32 f14);
extern s32 nav_region_add(NavSetupDataEntry *e, s32 n0, s32 *l0, s32 n1, s32 *l1, s32 n2, s32 *l2, s32 n3, s32 *l3);
extern void nav_debug_draw_update(void);
extern void moby_set_state(struct Moby *, s32, s32);

typedef struct {
    s32 path_set;
    s32 spawn_set;
    s32 zone_set;
    s32 pad;
    s32 region_sets[8];
} NavSetupVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ f32 unk_28;
} NavNetworkSetupUpdateSpawn;


/*
 * Moby update that builds the bots' navigation network from the map's data. In state 0 it feeds
 * the path lists (`map_path_table`) to nav_paths_init, adds a node for each listed spawn
 * (`level_cuboids_l40`), links the nodes that see each other (nav_nodes_link_visible), adds the
 * zones and regions the data names and then goes to state 1; in state 1 it runs the debug draw
 * hook (`nav_debug_draw_update`). pVar +0x0, +0x4 and +0x8 are indices into the data table
 * `nav_setup_data`.
 * @param self the setup moby.
 */
void nav_network_setup_update(struct Moby *moby) {
    NavSetupVars *pvar = moby->pvar;
    s32 *paths[64];
    s32 counts[64];

    switch (moby->state) {
    case 0: {
        s32 i;
        s32 n;
        moby->update_dist = 0xFF;
        n = nav_setup_data->e[pvar->path_set].tag;
        for (i = 0; i < n; i++) {
            paths[i] = map_path_table[(nav_setup_data->e + pvar->path_set)->boxes[i]] + 4;
            counts[i] = *map_path_table[(nav_setup_data->e + pvar->path_set)->boxes[i]];
        }
        path_table_init(paths, counts, n);
    }
    {
        s32 i;
        s32 n = nav_setup_data->e[pvar->spawn_set].box_count;
        for (i = 0; i < n; i++) {
            u8 *spawn = level_cuboids_l40 + nav_setup_data->e[pvar->spawn_set].spheres[i] * 128;
            path_marker_add(spawn + 0x30, 0, ((NavNetworkSetupUpdateSpawn *)spawn)->unk_28, ((NavNetworkSetupUpdateSpawn *)spawn)->unk_28);
        }
    }
        nav_nodes_link_visible(ranger_debris_pieces);
        if (pvar->zone_set >= 0) {
            s32 i;
            s32 n = nav_setup_data->e[pvar->zone_set].cylinder_count;
            for (i = 0; i < n; i++) {
                f32 length;
                s32 offset = nav_setup_data->e[pvar->zone_set].l3[i] * 128;
                length = vec_length(level_cylinders + offset);
                nav_zone_add((vu0_q *)(level_cylinders + offset + 0x30), length * 0.2f, length, D_L40_00247510);
            }
        }
    {
        s32 i;
        for (i = 0; i < 8; i++) {
            if (pvar->region_sets[i] != -1) {
                NavSetupDataEntry *region = &nav_setup_data->e[pvar->region_sets[i]];
                nav_region_add(region, region->tag, region->boxes, region->box_count, region->spheres, region->sphere_count, region->cylinders, region->cylinder_count, region->l3);
            }
        }
    }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        nav_debug_draw_update();
        break;
    }
}
/* localdecomp:end func_L40_00414C40 */
