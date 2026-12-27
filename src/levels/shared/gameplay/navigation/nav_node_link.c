#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L40_004903C8 */

extern struct NavNodeTable nav_node_table[];

/*
 * Links two navigation nodes both ways, with their distance, in the first free neighbor slot of
 * each (8 per node). Does nothing when either node is full.
 */
void nav_node_link(s32 index_a, s32 index_b, f32 distance) {
    struct NavNodeTable *node_a = &nav_node_table[index_a];
    struct NavNodeTable *node_b = &nav_node_table[index_b];
    s32 slot_a = -1;
    s32 slot_b = -1;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (node_a->unk_20[i] == -1) {
            slot_a = i;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (node_b->unk_20[i] == -1) {
            slot_b = i;
            break;
        }
    }
    if (slot_a != -1 && slot_b != -1) {
        node_a->unk_20[slot_a] = index_b;
        node_a->unk_30[slot_a] = distance;
        node_b->unk_20[slot_b] = index_a;
        node_b->unk_30[slot_b] = distance;
    }
}
/* localdecomp:end func_L40_004903C8 */

/* localdecomp:start func_L40_004904B8 */
#include "vu0.h"

extern void vec_scale(void *, void *, f32);
extern f32 vec_distance(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 radius;
} NavNodeLinkOut;


/*
 * Finds a bounding sphere of a set of points: the center is their average and the radius the
 * distance to the farthest one. Also returns the highest and lowest z. The points are 16 bytes
 * each; out receives the center, with the radius.
 */
void points_bounding_sphere(struct Moby *points, s32 count, NavNodeLinkOut *out, f32 *z_max, f32 *z_min)
{
    vu0_v4 sum;
    struct Moby *point;
    f32 radius;
    f32 z;
    f32 distance;
    s32 i;

    {
        f32 z0 = points->bsphere.z;
        *z_max = z0;
        qzero(&sum);
        *z_min = z0;
    }
    radius = 0.0f;
    if (count > 0) {
        u8 *cursor = points;
        s32 k = count;
        do {
            vec_add_ab(&sum, &sum, cursor);
            cursor += 16;
            k--;
        } while (k != 0);
    }
    vec_scale(&sum, &sum, 1.0f / (f32)count);
    if (count > 0) {
        point = points;
        i = count;
        do {
            distance = vec_distance(&sum, point);
            z = point->bsphere.z;
            if (radius < distance) {
                radius = distance;
            }
            if (*z_max < z) {
                *z_max = z;
            }
            if (z < *z_min) {
                *z_min = z;
            }
            point = (struct Moby *)&point->position;
            i--;
        } while (i != 0);
    }
    *(vu0_q *)out = *(vu0_q *)&sum;
    out->radius = radius;
}
/* localdecomp:end func_L40_004904B8 */
