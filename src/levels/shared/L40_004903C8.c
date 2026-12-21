#include "common.h"

/* localdecomp:start func_L40_004903C8 */
typedef struct {
    u8 pad0[0x20];
    s16 h20[8];
    f32 f30[8];
    u8 pad50[0x10];
} S_004903C8;

extern S_004903C8 D_L40_002926E0[];

/* nav_node_link: Links two navigation nodes both ways in the first free neighbour slot (8 per node) with their distance. Nothing happens when either is full.
 * @param a first node index.
 * @param b second node index.
 * @param v the distance.
 */
void func_L40_004903C8(s32 index_a, s32 index_b, f32 distance) {
    S_004903C8 *node_a = &D_L40_002926E0[index_a];
    S_004903C8 *node_b = &D_L40_002926E0[index_b];
    s32 slot_a = -1;
    s32 slot_b = -1;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (node_a->h20[i] == -1) {
            slot_a = i;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (node_b->h20[i] == -1) {
            slot_b = i;
            break;
        }
    }
    if (slot_a != -1 && slot_b != -1) {
        node_a->h20[slot_a] = index_b;
        node_a->f30[slot_a] = distance;
        node_b->h20[slot_b] = index_a;
        node_b->f30[slot_b] = distance;
    }
}
/* localdecomp:end func_L40_004903C8 */

/* localdecomp:start func_L40_004904B8 */
#include "vu0.h"

extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);

/* points_bounding_sphere: Finds the centre and radius of a set of points: the average is the centre, the radius the farthest point from it (the centre goes to out, the radius to out +0xC).
 * Also returns the highest and lowest z.
 * @param a0 the points (16 bytes each).
 * @param a1 how many.
 * @param a2 the output (centre and radius).
 * @param a3 receives the highest z.
 * @param a4 receives the lowest z.
 */
void func_L40_004904B8(u8 *points, s32 count, u8 *out, f32 *z_max, f32 *z_min)
{
    vu0_v4 sum;
    u8 *pa;
    f32 radius;
    f32 z;
    f32 r;
    s32 i;

    {
        f32 z0 = *(f32 *)(points + 8);
        *z_max = z0;
        qzero(&sum);
        *z_min = z0;
    }
    radius = 0.0f;
    if (count > 0) {
        u8 *q = points;
        s32 k = count;
        do {
            vec_add_ab(&sum, &sum, q);
            q += 16;
            k--;
        } while (k != 0);
    }
    func_0038CE20(&sum, &sum, 1.0f / (f32)count);
    if (count > 0) {
        pa = points;
        i = count;
        do {
            r = func_0038CF00(&sum, pa);
            z = *(f32 *)(pa + 8);
            if (radius < r) {
                radius = r;
            }
            if (*z_max < z) {
                *z_max = z;
            }
            if (z < *z_min) {
                *z_min = z;
            }
            pa += 16;
            i--;
        } while (i != 0);
    }
    *(vu0_q *)out = *(vu0_q *)&sum;
    *(f32 *)(out + 0xC) = radius;
}
/* localdecomp:end func_L40_004904B8 */
