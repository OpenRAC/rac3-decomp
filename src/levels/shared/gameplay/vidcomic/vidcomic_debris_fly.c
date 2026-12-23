#include "common.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L31_003ABC08.c, which this file was cut from */
extern void vidcomic_debris_fly(u8 *);
extern s32 timer_tick(u8 *);
extern void moby_remove(void *);

/* localdecomp:start func_L31_003ABF70 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x18];
    s32 target;
    u8 pad1C[4];
    vu0_v4 pos;
} VidcomicDebrisCollResult;
extern VidcomicDebrisCollResult coll_result;
extern s32 vidcomic_point_in_view(void *, f32);
extern f32 angle_add(f32, f32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern f32 vec3_dot(void *, void *);
extern void vidcomic_debris_burst(void *, void *);
extern void moby_set_state(void *, s32, s32);

/* Falling/moving prop: advances its height by its speed, drops itself when it leaves the world,
 * turns toward its heading and, on hitting the ground/hit target, snaps to the hit point and
 * switches state. */
void vidcomic_debris_fly(u8 *obj) {
    u8 *v = *(u8 **)(obj + 0x68);
    vu0_v4 pos;
    vu0_v4 d;

    timer_tick(v + 0x1C);
    *(f32 *)(v + 8) = *(f32 *)(v + 8) + *(f32 *)(v + 0x18);
    vec_add_ba(&pos, obj + 0x10, v);
    if (vidcomic_point_in_view(&pos, 1.5f) == 0) {
        moby_remove(obj);
        return;
    }
    *(f32 *)(obj + 0xF4) = angle_add(*(f32 *)(obj + 0xF4), *(f32 *)(v + 0x28));
    if (coll_sphere_push(&pos, *(f32 *)(v + 0x24), 0x10, obj) != 0 && *(s32 *)(v + 0x1C) <= 0) {
        vec_sub_ab(&d, &coll_result.pos, obj + 0x10);
        if (0.0f < vec3_dot(&d, v)) {
            if (coll_result.target == 0 || coll_result.target != *(s32 *)(v + 0x20)) {
                vidcomic_debris_burst(obj, &coll_result.pos);
                *(vu0_q *)(obj + 0x10) = *(vu0_q *)&coll_result.pos;
                moby_set_state(obj, 1, -1);
                return;
            }
        }
    }
    *(vu0_q *)(obj + 0x10) = *(vu0_q *)&pos;
}
/* localdecomp:end func_L31_003ABF70 */
