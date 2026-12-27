#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00490080 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos;
    f32 distance;
    f32 unk_14;
    f32 unk_18;
    u8 pad1C[4];
    s16 unk_20[8];
    f32 unk_30[8];
    u8 pad50[0x10];
} NavNode;

extern NavNode nav_node_table[];
extern s32 nav_node_count;
extern f32 vec_distance_xy(void *, void *);
extern s32 segment_clear_of_walls_mp(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void nav_node_link(s32, s32, f32);

/* Stores the cross product of a and b in r. */
static __inline__ void cross_00490080(vu0_v4 *out, vu0_v4 *a, vu0_v4 *b) {
    vec3_cross(out, a, b);
}

/* Scales a vector in place to length s. */
static __inline__ void scale_00490080(vu0_v4 *vector, f32 length) {
    vec_set_length(vector, vector, length);
}

/* Returns the distance between two navigation nodes. */
static __inline__ f32 dist_00490080(NavNode *first, NavNode *second) {
    return vec_distance(first, second);
}

/*
 * Builds the links of the navigation graph: every pair of nodes closer than 40 on the plane whose
 * line (and two side lines 0.5 to each side) is clear is linked (nav_node_link). Then each node
 * gets its radius (the farthest linked node plus 2) and its height range (the linked nodes' lowest
 * and highest z, 5 below and above).
 */
void nav_nodes_link_visible(void) {
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 between;
    vu0_v4 side_start;
    vu0_v4 side_end;
    vu0_q qu;
    NavNode *node_a;
    NavNode *node_b;
    s32 i, j, node, slot, neighbour_index;
    f32 distance, z, lowest, highest;

    for (i = 0; i < nav_node_count; i++) {
        node_a = &nav_node_table[i];
        for (j = i + 1; j < nav_node_count; j++) {
            node_b = &nav_node_table[j];
            if (vec_distance_xy(node_a, node_b) > 40.0f) {
                continue;
            }
            if (!segment_clear_of_walls_mp(node_a, node_b, 0)) {
                continue;
            }
            __asm__("vmr32.xyzw %0, vf0" : "=j"(qu));
            __asm__("sqc2 %1, %0" : "=m"(up) : "j"(qu));
            vec_sub_ab(&between, node_a, node_b);
            cross_00490080(&side, &between, &up);
            scale_00490080(&side, 0.5f);
            vec_add_ba(&side_start, node_a, &side);
            vec_add_ab(&side_end, node_b, &side);
            if (!segment_clear_of_walls_mp(&side_start, &side_end, 0)) {
                continue;
            }
            vec_sub_ba(&side_start, node_a, &side);
            vec_sub_ab(&side_end, node_b, &side);
            if (!segment_clear_of_walls_mp(&side_start, &side_end, 0)) {
                continue;
            }
            nav_node_link(i, j, dist_00490080(node_a, node_b));
        }
    }
    for (node = 0; node < nav_node_count; node++) {
        lowest = highest = nav_node_table[node].pos.z;
        for (slot = 0; slot < 8 && (neighbour_index = nav_node_table[node].unk_20[slot]) != -1; slot++) {
            distance = dist_00490080(&nav_node_table[node], &nav_node_table[neighbour_index]);
            if (nav_node_table[node].distance < distance) {
                nav_node_table[node].distance = distance;
            }
            z = nav_node_table[neighbour_index].pos.z;
            if (z < lowest) {
                lowest = z;
            } else if (highest < z) {
                highest = z;
            }
        }
        nav_node_table[node].unk_14 = lowest - 5.0f;
        nav_node_table[node].unk_18 = highest + 5.0f;
        nav_node_table[node].distance += 2.0f;
    }
}
/* localdecomp:end func_L40_00490080 */
