#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L30_00341D88.c, which this file was cut from */
extern void vidcomic_bomber_fall(u8 *);
extern s32 vidcomic_bomber_snap_to_ground(u8 *);

/* localdecomp:start func_L30_003427F8 */
#include "vu0.h"
/* vu0_s: a 128-bit struct with TImode, so its "m" operands are TImode MEMs. gcc then tracks stack
 * dependences by offset; vu0_v4's BLKmode MEMs conflict with every stack store. */
typedef struct { vu0_q q; } vu0_s;

/* vec_load(): lqc2 into a "j" register, the value left for vec_sub_r() / vec_store2() */
static __inline__ vu0_q vec_load(void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_s *)s));
    return q;
}

/* vec_sub_r(): vsub.xyz of two loaded values, result left in a register */
static __inline__ vu0_q vec_sub_r(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* vec_store2(): two sqc2 in one statement (retail stores a copy and an op's result back to back) */
static __inline__ void vec_store2(void *d1, vu0_q q1, void *d2, vu0_q q2) {
    __asm__("sqc2 %2, %0\n\tsqc2 %3, %1" : "=m"(*(vu0_s *)d1), "=m"(*(vu0_s *)d2) : "j"(q1), "j"(q2));
}

/* vec_add_l1(): d = a + b; a loaded alone, b loaded and added in one statement, then sqc2 */
static __inline__ void vec_add_l1(void *d, void *a, void *b) {
    vu0_q x, t;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_s *)a));
    __asm__("lqc2 %1, %2\n\tvadd.xyz %0, %0, %1" : "+j"(x), "=&j"(t) : "m"(*(vu0_s *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(x));
}
extern f32 vidcomic_bomber_gravity;
extern f32 vidcomic_bomber_max_speed_x;
extern f32 vidcomic_bomber_max_speed_z;
__asm__(".extern D_L30_001DCE28, 4");
__asm__(".extern D_L30_001DCE3C, 4");
__asm__(".extern D_L30_001DCE40, 4");
extern vu0_v4 crawler_coll_hit_point;
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void vec_set_length(void *, void *, f32);

/* Moves the dropped bomber for one frame: applies gravity to its z velocity (stopping the fall
   on the ground), limits its x and z speeds, pushes it back out of whatever its collision sphere
   runs into, and moves it by the result. The sphere sits one radius (pvars +0x70) above the
   moby's origin. */
void vidcomic_bomber_fall(u8 *moby) {
    vu0_v4 new_center, center, move, push, position;
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (vidcomic_bomber_snap_to_ground(moby) && *(f32 *)(pvars + 0x68) < 0.0f) {
        *(f32 *)(pvars + 0x68) = 0.0f;
    } else {
        *(f32 *)(pvars + 0x68) += vidcomic_bomber_gravity;
    }
    if (*(f32 *)(pvars + 0x60) > vidcomic_bomber_max_speed_x) {
        *(f32 *)(pvars + 0x60) = vidcomic_bomber_max_speed_x;
    } else if (*(f32 *)(pvars + 0x60) < -vidcomic_bomber_max_speed_x) {
        *(f32 *)(pvars + 0x60) = -vidcomic_bomber_max_speed_x;
    }
    if (*(f32 *)(pvars + 0x68) > vidcomic_bomber_max_speed_z) {
        *(f32 *)(pvars + 0x68) = vidcomic_bomber_max_speed_z;
    } else if (*(f32 *)(pvars + 0x68) < -vidcomic_bomber_max_speed_z) {
        *(f32 *)(pvars + 0x68) = -vidcomic_bomber_max_speed_z;
    }
    *(u128_t *)&center = *(u128_t *)(moby + 0x10);
    center.z += *(f32 *)(pvars + 0x70);
    vec_add_ab(&new_center, &center, pvars + 0x60);
    if (coll_sphere_push(&new_center, 2, moby, *(f32 *)(pvars + 0x70))) {
        vec_sub_ab(&push, &new_center, &crawler_coll_hit_point);
        vec_set_length(&push, &push, 1.0f);
        vec_set_length(&push, &push, *(f32 *)(pvars + 0x70));
        vec_add_ab(&new_center, &push, &crawler_coll_hit_point);
    }
    {
        vu0_q qb = vec_load(&center);
        vu0_q qa = vec_load(&new_center);
        vu0_q q;
        qa = vec_sub_r(qa, qb);
        q = vec_load(moby + 0x10);
        vec_store2(&position, q, &move, qa);
    }
    vec_add_l1(moby + 0x10, &move, &position);
}
/* localdecomp:end func_L30_003427F8 */
