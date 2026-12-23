#include "common.h"

/* localdecomp:start func_L40_00490080 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos;
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    s16 h20[8];
    f32 f30[8];
    u8 pad50[0x10];
} S_00490080;

extern S_00490080 D_L40_002926E0[];
extern s32 D_L40_00248628;
extern f32 func_0038CF38(void *, void *);
extern s32 func_L39_005BEAF8(void *, void *, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);
extern void func_L40_004903C8(s32, s32, f32);

/* Stores the cross product of a and b in r. */
static __inline__ void cross_00490080(vu0_v4 *out, vu0_v4 *a, vu0_v4 *b) {
    func_0038CE90(out, a, b);
}

/* Scales a vector in place to length s. */
static __inline__ void scale_00490080(vu0_v4 *vector, f32 length) {
    func_0038CF68(vector, vector, length);
}

/* Returns the distance between two navigation nodes. */
static __inline__ f32 dist_00490080(S_00490080 *first, S_00490080 *second) {
    return func_0038CF00(first, second);
}

/* nav_nodes_link_visible: Builds the links of the navigation graph: every pair of nodes closer than 40 on the plane whose line (and two side lines 0.5 to each side) is clear is linked (nav_node_link).
 * Then each node gets its radius (the farthest linked node plus 2) and its height range (the linked nodes' lowest and highest z, 5 below and above).
 */
void func_L40_00490080(void) {
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 between;
    vu0_v4 side_start;
    vu0_v4 side_end;
    vu0_q qu;
    S_00490080 *node_a;
    S_00490080 *node_b;
    s32 i, j, node, slot, neighbour_index;
    f32 distance, z, lowest, highest;

    for (i = 0; i < D_L40_00248628; i++) {
        node_a = &D_L40_002926E0[i];
        for (j = i + 1; j < D_L40_00248628; j++) {
            node_b = &D_L40_002926E0[j];
            if (func_0038CF38(node_a, node_b) > 40.0f) {
                continue;
            }
            if (!func_L39_005BEAF8(node_a, node_b, 0)) {
                continue;
            }
            __asm__("vmr32.xyzw %0, vf0" : "=j"(qu));
            __asm__("sqc2 %1, %0" : "=m"(up) : "j"(qu));
            vec_sub_ab(&between, node_a, node_b);
            cross_00490080(&side, &between, &up);
            scale_00490080(&side, 0.5f);
            vec_add_ba(&side_start, node_a, &side);
            vec_add_ab(&side_end, node_b, &side);
            if (!func_L39_005BEAF8(&side_start, &side_end, 0)) {
                continue;
            }
            vec_sub_ba(&side_start, node_a, &side);
            vec_sub_ab(&side_end, node_b, &side);
            if (!func_L39_005BEAF8(&side_start, &side_end, 0)) {
                continue;
            }
            func_L40_004903C8(i, j, dist_00490080(node_a, node_b));
        }
    }
    for (node = 0; node < D_L40_00248628; node++) {
        lowest = highest = D_L40_002926E0[node].pos.z;
        for (slot = 0; slot < 8 && (neighbour_index = D_L40_002926E0[node].h20[slot]) != -1; slot++) {
            distance = dist_00490080(&D_L40_002926E0[node], &D_L40_002926E0[neighbour_index]);
            if (D_L40_002926E0[node].f10 < distance) {
                D_L40_002926E0[node].f10 = distance;
            }
            z = D_L40_002926E0[neighbour_index].pos.z;
            if (z < lowest) {
                lowest = z;
            } else if (highest < z) {
                highest = z;
            }
        }
        D_L40_002926E0[node].f14 = lowest - 5.0f;
        D_L40_002926E0[node].f18 = highest + 5.0f;
        D_L40_002926E0[node].f10 += 2.0f;
    }
}
/* localdecomp:end func_L40_00490080 */
