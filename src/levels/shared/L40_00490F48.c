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

/* nav_region_add: Adds a region to the list D_L40_002996E0 (64 entries): its position, tag, and the lists of boxes, spheres and cylinders that make it up (counts n0, n2, n1), then finds up to 8 navigation nodes that lie inside it.
 * @param pos the region centre.
 * @param l0 the box list; n0 its length.
 * @param l2 the sphere list; n2 its length.
 * @param l1 the cylinder list; n1 its length.
 * @return the region's index.
 */
s32 func_L40_00490F48(u128_00490F48 *pos, s16 x20, s32 *l0, s16 n0, s32 *l2, s16 n2, s32 *l1, s16 n1, s32 x38) {
    S_00490F48 *region;
    u8 *node;
    s16 *out;
    s32 i, found, k;

    if (D_L40_00248630 >= 64) {
        func_L01_004A0A78_00490F48(D_L40_002433F8);
    }
    region = &D_L40_002996E0_00490F48[D_L40_00248630++];
    region->pos = *pos;
    region->x20 = x20;
    region->n0 = n0;
    region->n2 = n2;
    region->n1 = n1;
    region->l0 = l0;
    region->l2 = l2;
    region->l1 = l1;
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
