#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/nav_region_add.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L40_00490F48 */


extern s32 nav_region_count;
extern s32 nav_node_count;
extern u8 nav_region_full_message[];
extern struct NavRegionTable nav_region_table[];
extern u8 nav_node_table[];
extern void options_menu_open_stub(u8 *);
extern s32 nav_region_contains_point(void *, s32);

/*
 * Adds a region to the list `nav_region_table` (64 entries): its position, a tag and the lists of
 * boxes, spheres and cylinders that make it up, then records up to 8 navigation nodes that lie
 * inside it. tag is stored. Returns the region's index.
 */
s32 nav_region_add(vu0_q *pos, s16 tag, s32 *boxes, s16 box_count, s32 *spheres, s16 sphere_count, s32 *cylinders, s16 cylinder_count, s32 x38) {
    struct NavRegionTable *region;
    u8 *node;
    s16 *out;
    s32 i, found, k;

    if (nav_region_count >= 64) {
        options_menu_open_stub(nav_region_full_message);
    }
    region = &nav_region_table[nav_region_count++];
    region->pos = *pos;
    region->tag = tag;
    region->box_count = box_count;
    region->sphere_count = sphere_count;
    region->cylinder_count = cylinder_count;
    region->boxes = boxes;
    region->spheres = spheres;
    region->cylinders = cylinders;
    *(s32 *)&region->unk_38 = x38;
    for (k = 0; k < 8; k++) {
        region->idx[k] = -1;
    }
    out = region->idx;
    node = nav_node_table;
    found = 0;
    for (i = 0; i < nav_node_count; node += 0x60, i++) {
        if (nav_region_contains_point(node, nav_region_count - 1)) {
            *out++ = i;
            if (++found >= 8) {
                break;
            }
        }
    }
    return nav_region_count - 1;
}
/* localdecomp:end func_L40_00490F48 */
