#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L07_003AFCF0 */
extern struct CollLineResult coll_line_result_us;
extern u8 *hero_moby[];
extern void beam_shot_draw(void *);
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_list_coll_on(void);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern f32 vec_distance_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern void moby_set_triggered(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 beam_shot_update_blast_us(struct Moby *);
extern void draw_callback_add(void *, void *);
extern void moby_remove_us(void *);

/* Updates a beam shot (class 0x19F3). State 0 extends the beam until its line test hits or 61
   frames pass, damaging the hero; state 1 fades it and keeps testing for the hero during the
   first half; state 2 waits for the end blast; state 3 removes it. */
void beam_shot_update_us(struct Moby *obj) {
    vu0_v4 v0;
    vu0_v4 v10;
    struct BeamShotVars *p;
    struct Moby *e;
    s32 hit;
    s32 w;

    p = obj->pvar;
    switch (obj->state) {
    case 0:
        p->angle = angle_add_us(p->angle, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        p->scale = p->scale + 1.3333334f;
        vec_scale_us(&v0, obj->matrix, p->scale);
        w = (s32)obj->parent;
        vec_add_ba(&v0, &obj->position, &v0);
        moby_list_coll_on();
        hit = coll_line_us(&obj->position, &v0, 0, w, 0);
        if (hit != 0) {
            e = coll_line_result_us.moby;
            if (e != 0 && e->oclass == 0x186D && e->state != 2 && e->state != 5) {
                e->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            p->scale = vec_distance_us(&obj->position, &coll_line_result_us.position);
            if (coll_line_result_us.surface > 0) {
                *(vu0_q *)&p->pos = *(vu0_q *)&coll_line_result_us.position;
                p->unk_24 = 1;
                p->pos.z = p->pos.z + 0.1f;
            }
            if (coll_line_result_us.moby == hero_moby[0]) {
                vec_set_length_us(&v10, obj->matrix, 0.083333336f);
                damage_queue_add((s32)coll_line_result_us.moby, (s32)obj->parent, 1, &coll_line_result_us.position, &v10, (f32)p->damage);
                moby_set_triggered((s32)obj->parent, 1);
            }
            moby_set_state(obj, 1, -1);
        } else {
            obj->state_time += 1;
            if (obj->state_time >= 0x3D) {
                moby_set_state(obj, 1, -1);
            }
        }
        draw_callback_add(beam_shot_draw, obj);
        break;
    case 1:
        if (p->unk_14 < 0.5f) {
            vec_scale_us(&v0, obj->matrix, p->scale);
            vec_add_ba(&v0, &obj->position, &v0);
            if (coll_line_us(&obj->position, &v0, 0, (s32)obj->parent, 0) != 0) {
                if ((u8 *)coll_line_result_us.moby == hero_moby[0]) {
                    vec_set_length_us(&v10, obj->matrix, 0.083333336f);
                    damage_queue_add((s32)(u8 *)coll_line_result_us.moby, (s32)obj->parent, 1, &coll_line_result_us.position, &v10, (f32)p->damage);
                    moby_set_triggered((s32)obj->parent, 1);
                }
            }
        }
        beam_shot_update_blast_us(obj);
        p->angle = angle_add_us(p->angle, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        p->unk_14 = p->unk_14 + 0.08f;
        if (p->unk_14 >= 1.0f) {
            p->unk_14 = 1.0f;
            if (p->unk_24 != 0) {
                moby_set_state(obj, 2, -1);
            } else {
                moby_set_state(obj, 3, -1);
            }
        }
        draw_callback_add(beam_shot_draw, obj);
        break;
    case 2:
        if (beam_shot_update_blast_us(obj) != 0) {
            moby_set_state(obj, 3, -1);
        }
        draw_callback_add(beam_shot_draw, obj);
        break;
    case 3:
        moby_remove_us(obj);
        break;
    }
}
/* localdecomp:end func_L07_003AFCF0 */
