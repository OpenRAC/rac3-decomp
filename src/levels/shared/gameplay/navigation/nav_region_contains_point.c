#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L40_00490D70);

/* localdecomp:start func_L40_00490D80 */
typedef struct {
    u8 pad0[0x22];
    s16 n0;
    s16 n2;
    s16 n1;
    u8 pad28[0x8];
    s32 *l0;
    s32 *l2;
    s32 *l1;
    u8 pad3C[0x4];
} NavRegionShapes;

extern NavRegionShapes nav_region_table[];
extern s32 nav_box_contains(void *, s32);
extern s32 nav_cylinder_contains(void *, s32);
extern s32 nav_sphere_contains(void *, s32);

/* nav_region_contains_point: Tests whether a point is inside any shape of a navigation region: its boxes, cylinders and spheres (nav_box_contains, nav_cylinder_contains, nav_sphere_contains).
 * @param a0 the point.
 * @param a1 the region index in `nav_region_table`.
 * @return 1 when inside.
 */
s32 nav_region_contains_point(void *point, s32 region) {
    NavRegionShapes *rec = &nav_region_table[region];
    s32 i;

    for (i = 0; i < rec->n0; i++) {
        if (nav_box_contains(point, rec->l0[i])) {
            return 1;
        }
    }
    for (i = 0; i < rec->n1; i++) {
        if (nav_cylinder_contains(point, rec->l1[i])) {
            return 1;
        }
    }
    for (i = 0; i < rec->n2; i++) {
        if (nav_sphere_contains(point, rec->l2[i])) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L40_00490D80 */
