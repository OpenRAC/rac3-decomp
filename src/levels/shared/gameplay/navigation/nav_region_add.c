#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/nav_region_add.h"

/* localdecomp:start func_L40_00490F48 */
typedef int u128_00490F48 __attribute__((mode(TI)));

typedef struct {
    u128_00490F48 pos;
    s16 idx[8];
    s16 x20;
    s16 n0;
    s16 n2;
    s16 n1;
    u8 pad28[0x4];
    s32 *l0;
    s32 *l2;
    s32 *l1;
    s32 x38;
    u8 pad3C[0x4];
} NavRegion;

extern s32 nav_region_count;
extern s32 nav_node_count;
extern u8 nav_region_full_message[];
extern NavRegion nav_region_table[];
extern u8 nav_node_table[];
extern void options_menu_open_stub(u8 *);
extern s32 nav_region_contains_point(void *, s32);

/* nav_region_add: adds a region to the list `nav_region_table` (64 entries): its position, a tag and
   the lists of boxes, spheres and cylinders that make it up, then records up to 8 navigation
   nodes that lie inside it. tag is stored at +0x20. Returns the region's index. */
s32 nav_region_add(u128_00490F48 *pos, s16 tag, s32 *boxes, s16 box_count, s32 *spheres, s16 sphere_count, s32 *cylinders, s16 cylinder_count, s32 x38) {
    NavRegion *region;
    u8 *node;
    s16 *out;
    s32 i, found, k;

    if (nav_region_count >= 64) {
        options_menu_open_stub(nav_region_full_message);
    }
    region = &nav_region_table[nav_region_count++];
    region->pos = *pos;
    region->x20 = tag;
    region->n0 = box_count;
    region->n2 = sphere_count;
    region->n1 = cylinder_count;
    region->l0 = boxes;
    region->l2 = spheres;
    region->l1 = cylinders;
    region->x38 = x38;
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
