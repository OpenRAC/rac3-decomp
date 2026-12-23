#include "common.h"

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
} S_00490F48;

extern s32 D_L40_00248630;
extern s32 D_L40_00248628;
extern u8 D_L40_002433F8[];
extern S_00490F48 D_L40_002996E0_00490F48[];
extern u8 D_L40_002926E0_00490F48[];
extern void func_L01_004A0A78_00490F48(u8 *);
extern s32 func_L40_00490D80(void *, s32);

/* nav_region_add: adds a region to the list D_L40_002996E0 (64 entries): its position, a tag and
   the lists of boxes, spheres and cylinders that make it up, then records up to 8 navigation
   nodes that lie inside it. tag is stored at +0x20. Returns the region's index. */
s32 func_L40_00490F48(u128_00490F48 *pos, s16 tag, s32 *boxes, s16 box_count, s32 *spheres, s16 sphere_count, s32 *cylinders, s16 cylinder_count, s32 x38) {
    S_00490F48 *region;
    u8 *node;
    s16 *out;
    s32 i, found, k;

    if (D_L40_00248630 >= 64) {
        func_L01_004A0A78_00490F48(D_L40_002433F8);
    }
    region = &D_L40_002996E0_00490F48[D_L40_00248630++];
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
    node = D_L40_002926E0_00490F48;
    found = 0;
    for (i = 0; i < D_L40_00248628; node += 0x60, i++) {
        if (func_L40_00490D80(node, D_L40_00248630 - 1)) {
            *out++ = i;
            if (++found >= 8) {
                break;
            }
        }
    }
    return D_L40_00248630 - 1;
}
/* localdecomp:end func_L40_00490F48 */
