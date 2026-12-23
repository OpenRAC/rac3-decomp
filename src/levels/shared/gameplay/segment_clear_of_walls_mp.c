#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/segment_clear_of_walls_mp.h"

LINKER_REMNANT("asm/levels", func_L39_005BEAE0);

/* localdecomp:start func_L39_005BEAF8 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

extern int segment_clip_wall_outlines_mp(void *, void *, Vec4 *);
extern int segment_clip_wall_edges_mp(void *, void *, Vec4 *);

/* Tests the segment a-b against both kinds of wall (outlines and single edges). With out, writes
   the clipped end point and returns 0 if either blocked it; without out, returns 1 only when
   both are clear. */
int segment_clear_of_walls_mp(void *a, void *b, Vec4 *out) {
    Vec4 clipped;
    int clear;
    if (out != 0) {
        clear = segment_clip_wall_outlines_mp(a, b, &clipped);
        clear &= segment_clip_wall_edges_mp(a, &clipped, &clipped);
        *out = clipped;
        return clear;
    }
    if (segment_clip_wall_outlines_mp(a, b, 0) != 0) {
        int t = segment_clip_wall_edges_mp(a, b, 0);
        if (t != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005BEAF8 */

/* localdecomp:start func_L39_005BEB98 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, r;
    Vec4 *pts;
    s32 n;
    s32 pad[2];
} WallOutline;

extern s32 D_L39_0024C120_005BEB98;
extern WallOutline D_L39_002947C0_005BEB98[];
extern f32 D_L39_002433D4_005BEB98; __asm__(".extern D_L39_002433D4_005BEB98, 4");
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void segment_closest_point_005BEB98(Vec4 *, void *, void *, void *);

/* Tests the segment a-b against the wall outlines (chains of points, each with a height in w) in
   the horizontal plane. Returns 1 if clear; otherwise 0, and writes the point where the segment
   is stopped to out. */
int segment_clip_wall_outlines_mp(void *a, void *b, Vec4 *out) {
    Vec4 basis[3];
    Vec4 near;
    Vec4 d0;
    Vec4 d1;
    f32 inv_length;
    f32 margin;
    f32 y0;
    f32 y1;
    f32 t;
    f32 wall_low;
    f32 wall_high;
    f32 h;
    f32 min_z;
    f32 max_z;
    f32 hit_fraction;
    s32 clear;
    s32 i;
    s32 j;
    s32 close;
    s32 edge;
    WallOutline *outline;
    vu0_q q;

    vec_sub_ba(&basis[0], b, a);
    basis[0].v[2] = 0.0f;
    inv_length = 1.0f / vec_length(&basis[0]);
    vec_set_length(&basis[0], &basis[0], inv_length);
    __asm__("vmr32.xyzw %0, vf0" : "=j"(q));
    basis[1].v[0] = basis[0].v[1];
    basis[1].v[1] = -basis[0].v[0];
    basis[1].v[2] = 0.0f;
    margin = D_L39_002433D4_005BEB98 * inv_length;
    __asm__("sqc2 %1, %0" : "=m"(basis[2]) : "j"(q));
    if (out != 0) {
        *out = *(Vec4 *)b;
    }
    clear = 1;
    hit_fraction = 1.0f;
    if (((Vec4 *)a)->v[2] > ((Vec4 *)b)->v[2]) {
        max_z = ((Vec4 *)a)->v[2];
        min_z = ((Vec4 *)b)->v[2];
    } else {
        max_z = ((Vec4 *)b)->v[2];
        min_z = ((Vec4 *)a)->v[2];
    }
    for (i = 0; i < D_L39_0024C120_005BEB98; i++) {
        outline = &D_L39_002947C0_005BEB98[i];
        segment_closest_point_005BEB98(&near, a, b, outline);
        if (outline->r < vec_distance(&near, outline)) {
            continue;
        }
        vec_sub_ba(&d0, outline->pts, a);
        vec_rotate_by_matrix(&d0, &d0, basis);
        for (j = 1; j < outline->n; j++) {
            vec_sub_ba(&d1, &outline->pts[j], a);
            vec_rotate_by_matrix(&d1, &d1, basis);
            close = 0;
            edge = 0;
            if (fabs_asm(d1.v[1]) < margin || fabs_asm(d0.v[1]) < margin) {
                close = 1;
            }
            y0 = d0.v[1];
            y1 = d1.v[1];
            if (y1 * y0 <= 0.0f || close) {
                t = (d0.v[0] - d1.v[0]) / (y0 - y1);
                t *= -y1;
                t += d1.v[0];
                if (fabs_asm(t) < margin) {
                    edge = 1;
                }
                if (hit_fraction == 1.0f && 0.0f < t && t < margin + 1.0f) {
                    edge = 1;
                }
                if ((0.0f < t && t <= hit_fraction) || edge) {
                    wall_low = outline->pts[j - 1].v[2] - outline->pts[j - 1].v[3];
                    wall_high = wall_low + outline->pts[j - 1].v[3];
                    if (outline->pts[j].v[2] < wall_low) {
                        wall_low = outline->pts[j].v[2];
                    }
                    h = outline->pts[j].v[2] + outline->pts[j].v[3];
                    if (wall_high < h) {
                        wall_high = h;
                    }
                    wall_low -= 0.5f;
                    if ((wall_low < min_z && max_z < wall_high) || (min_z < wall_low && wall_low < max_z) || (min_z < wall_high && wall_high < max_z)) {
                        hit_fraction = t;
                        if (out == 0) {
                            return 0;
                        }
                        clear = 0;
                    }
                }
            }
            d0 = d1;
        }
    }
    if (out != 0 && !clear) {
        vec3_lerp(out, a, b, hit_fraction);
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_005BEB98 */

/* localdecomp:start func_L39_005BEFB0 */
#include "vu0.h"

typedef struct {
    Vec4 p0;
    Vec4 p1;
    Vec4 c;
    f32 f30;
    f32 base;
    f32 height;
    f32 f3C;
} WallEdge;

extern s32 D_L39_0024C124_005BEFB0 __attribute__((section(".sdata")));
extern WallEdge D_L39_00294FC0_005BEFB0[];
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void segment_closest_point_005BEFB0(Vec4 *, void *, void *, void *);

/* Tests the segment a-b against the single wall edges, each with a base height and height.
   Returns 1 if clear; otherwise 0, and writes the point where the segment is stopped to out. */
int segment_clip_wall_edges_mp(void *a, void *b, Vec4 *out) {
    Vec4 basis[4];
    Vec4 v0;
    Vec4 v1;
    vu0_q q;
    f32 hit_fraction;
    f32 min_z;
    f32 max_z;
    f32 az;
    f32 bz;
    s32 miss;
    s32 i;
    WallEdge *edge;

    vec_sub_ba(&basis[0], b, a);
    basis[0].v[2] = 0.0f;
    vec_set_length(&basis[0], &basis[0], 1.0f / vec_length(&basis[0]));
    basis[1].v[0] = basis[0].v[1];
    basis[1].v[1] = -basis[0].v[0];
    basis[1].v[2] = 0.0f;
    __asm__("vmr32.xyzw %0, vf0" : "=j"(q));
    __asm__("sqc2 %1, %0" : "=m"(basis[2]) : "j"(q));
    if (out != 0) {
        *out = *(Vec4 *)b;
    }
    hit_fraction = 1.0f;
    miss = 1;
    az = ((Vec4 *)a)->v[2];
    bz = ((Vec4 *)b)->v[2];
    if (bz < az) {
        max_z = az;
        min_z = bz;
    } else {
        max_z = bz;
        min_z = az;
    }
    for (i = 0; i < D_L39_0024C124_005BEFB0; i++) {
        edge = &D_L39_00294FC0_005BEFB0[i];
        segment_closest_point_005BEFB0(&basis[3], a, b, &edge->c);
        if (edge->c.v[3] < vec_distance(&basis[3], &edge->c)) {
            continue;
        }
        vec_sub_ab(&v0, &edge->p0, a);
        vec_rotate_by_matrix(&v0, &v0, basis);
        vec_sub_ab(&v1, &edge->p1, a);
        vec_rotate_by_matrix(&v1, &v1, basis);
        if (v1.v[1] * v0.v[1] < 0.0f) {
            f32 t = (v0.v[0] - v1.v[0]) / (v0.v[1] - v1.v[1]);
            t *= -v1.v[1];
            t += v1.v[0];
            if (t > 0.0f && t < hit_fraction) {
                f32 lo = edge->base;
                f32 hi = lo + edge->height;
                if ((lo < min_z && max_z < hi) || (min_z < lo && lo < max_z) || (min_z < hi && hi < max_z)) {
                    hit_fraction = t;
                    if (out == 0) {
                        return 0;
                    }
                    miss = 0;
                }
            }
        }
    }
    if (out == 0) {
        return 1;
    }
    if (miss != 0) {
        return 1;
    }
    vec3_lerp(out, a, b, hit_fraction);
    return 0;
}
/* localdecomp:end func_L39_005BEFB0 */

LINKER_REMNANT("asm/levels", func_L39_005BF280);
