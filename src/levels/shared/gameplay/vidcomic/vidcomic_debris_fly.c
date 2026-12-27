#include "common.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"


/* declared by functions of L31_003ABC08.c, which this file was cut from */
extern void vidcomic_debris_fly(struct Moby *);
extern s32 timer_tick(u8 *);
extern void moby_remove(void *);

/* localdecomp:start func_L31_003ABF70 */
#include "vu0.h"
extern struct CollResult coll_result;
extern s32 vidcomic_point_in_view(void *, f32);
extern f32 angle_add(f32, f32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern f32 vec3_dot(void *, void *);
extern void vidcomic_debris_burst(void *, void *);
extern void moby_set_state(void *, s32, s32);

/* Falling/moving prop: advances its height by its speed, drops itself when it leaves the world,
 * turns toward its heading and, on hitting the ground/hit target, snaps to the hit point and
 * switches state. */
void vidcomic_debris_fly(struct Moby *obj) {
    struct VidcomicDebrisVars *v = obj->pvar;
    vu0_v4 pos;
    vu0_v4 d;

    timer_tick(&v->arm_delay);
    v->unk_00.z = v->unk_00.z + v->gravity;
    vec_add_ba(&pos, &obj->position, v);
    if (vidcomic_point_in_view(&pos, 1.5f) == 0) {
        moby_remove(obj);
        return;
    }
    obj->rotation.y = angle_add(obj->rotation.y, v->spin);
    if (coll_sphere_push(&pos, v->radius_24, 0x10, obj) != 0 && v->arm_delay <= 0) {
        vec_sub_ab(&d, &coll_result.pos, &obj->position);
        if (0.0f < vec3_dot(&d, v)) {
            if (coll_result.moby == 0 || (s32)coll_result.moby != v->owner) {
                vidcomic_debris_burst(obj, &coll_result.pos);
                *(vu0_q *)&obj->position = *(vu0_q *)&coll_result.pos;
                moby_set_state(obj, 1, -1);
                return;
            }
        }
    }
    obj->position = pos;
}
/* localdecomp:end func_L31_003ABF70 */
