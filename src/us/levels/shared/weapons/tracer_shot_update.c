#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C8498 */
extern s32 moby_state_entered(void *);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern f32 vec_length_us(void *);
extern f32 vec_distance_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void tracer_impact_debris_us(void *);
extern void tracer_impact_embers_us(void *);
extern void draw_callback_add(void *, void *);
extern void tracer_shot_draw(u8 *);
extern u8 D_L05_001D66B0[8];
extern u8 *coll_hit_moby_daxx_us[];
extern vu0_q collision_hit_point_us[];

/* Writes v set to length s into d. */
static __inline__ void scale_003CA628(void *d, void *v, f32 s) {
    vec_set_length_us(d, v, s);
}

/* Update for a fast shot moby. It moves by its velocity and looks ahead for a collision; on the
   first hit it records the point and the frames left to reach it, and spawns impact effects. It
   is removed when its timer runs out or it leaves the world bounds. */
void tracer_shot_update_us(struct Moby *obj) {
    vu0_v4 old;
    vu0_v4 dest;
    vu0_q work[3];
    struct TracerVars *sub;
    struct Moby *hit;
    s32 result;
    f32 len;

    old = obj->position;
    sub = obj->pvar;
    if (obj->state == 0) {
        if (moby_state_entered(obj) == 0) {
            vec_add_ab(&obj->position, &obj->position, sub);
        }
        if (timer_tick_us(&sub->timer)) {
            moby_remove_us(obj);
            return;
        }
        if (sub->unk_30 == 0) {
            if (vec_length_us(sub) > sub->length) {
                vec_add_ab(&dest, &obj->position, sub);
            } else {
                scale_003CA628(&dest, sub, sub->length);
                vec_add_ab(&dest, &dest, &obj->position);
            }
            damage_info_fill(work, obj, 0x10001, sub->damage, D_L05_001D66B0);
            moby_list_coll_on();
            result = coll_line_us(&obj->position, &dest, 16, obj, work);
            if (result && (hit = coll_hit_moby_daxx_us[0]) && hit->oclass == 0x186D && hit->state != 2 && hit->state != 5) {
                hit->state = 4;
            }
            moby_list_coll_off();
            if (result) {
                sub->unk_30 = 1;
                *(vu0_q *)&sub->position = collision_hit_point_us[0];
                len = vec_distance_us(&obj->position, &sub->position);
                len = len / vec_length_us(sub);
                sub->timer = ((s32)len);
                sub->unk_28 = 1.0f / (f32)sub->timer;
                if (*(u8 **)((u8 *)collision_hit_point_us - 8) == 0) {
                    tracer_impact_debris_us(obj);
                } else {
                    tracer_impact_embers_us(&sub->position);
                }
            }
        }
        draw_callback_add(tracer_shot_draw, obj);
    }
    if (obj->position.x < 2.0f || obj->position.x > 1021.0f ||
        obj->position.y < 2.0f || obj->position.y > 1021.0f ||
        obj->position.z < 2.0f || obj->position.z > 1021.0f) {
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L05_003C8498 */
