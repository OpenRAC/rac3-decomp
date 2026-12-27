#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/globals_gameplay.h"

LINKER_REMNANT("asm/levels", func_L40_00490D70);

/* localdecomp:start func_L40_00490D80 */

extern struct NavRegionTable nav_region_table[];
extern s32 nav_box_contains(void *, s32);
extern s32 nav_cylinder_contains(void *, s32);
extern s32 nav_sphere_contains(void *, s32);

/*
 * Tests whether a point is inside any shape of a navigation region: its boxes, cylinders and
 * spheres (nav_box_contains, nav_cylinder_contains, nav_sphere_contains).
 * @param a0 the point.
 * @param a1 the region index in `nav_region_table`.
 * @return 1 when inside.
 */
s32 nav_region_contains_point(void *point, s32 region) {
    struct NavRegionTable *rec = &nav_region_table[region];
    s32 i;

    for (i = 0; i < rec->box_count; i++) {
        if (nav_box_contains(point, rec->spheres[i])) {
            return 1;
        }
    }
    for (i = 0; i < rec->cylinder_count; i++) {
        if (nav_cylinder_contains(point, rec->unk_38[i])) {
            return 1;
        }
    }
    for (i = 0; i < rec->sphere_count; i++) {
        if (nav_sphere_contains(point, rec->cylinders[i])) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L40_00490D80 */
