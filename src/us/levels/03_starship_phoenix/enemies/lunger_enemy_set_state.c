#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L03_0039E708 */


extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void func_L03_0032D348_0039E708(void *);
extern void enemy_group_spread_angle(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void initialize_moby_transform_history(void *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);

/* Enters a state of a walker moby: for each state plays the matching animation via moby_anim_blend
 * and sets speed, acceleration and limit, then records the state with moby_set_state. */
void lunger_enemy_set_state_us(struct Moby *obj, s32 state) {
    LungerVars *v = obj->pvar;
    vu0_v4 vec;
    void *list;
    switch (state) {
    case 1:
        if (obj->cur_seq != 2) moby_anim_blend_us(obj, 2, 0, 0);
        break;
    case 2:
        if (obj->cur_seq != 2) moby_anim_blend_us(obj, 2, 0, 0);
    case 3:
        obj->mode_flags |= 0x5000;
        break;
    case 4:
        break;
    case 5:
        func_L03_0032D348_0039E708(obj);
        if (obj->cur_seq != 2) moby_anim_blend_us(obj, 2, 0, 3);
        break;
    case 6: {
        LungerMoveParams *m = &v->move;
        m->speed = 0.011111111380159855f;
        m->limit = 0.13333334028720856f;
        m->acceleration = 0.011111111380159855f;
        m->flags &= ~0x10;
        if (obj->cur_seq != 3) moby_anim_blend_us(obj, 3, 0, 3);
        break;
    }
    case 7:
        enemy_group_spread_angle(obj);
        if (obj->cur_seq != 4) moby_anim_blend_us(obj, 4, 0, 3);
        break;
    case 8:
        if (obj->cur_seq != 5) moby_anim_blend_us(obj, 5, 0, 3);
        break;
    case 9: {
        LungerMoveParams *m;
        enemy_group_spread_angle(obj);
        m = &v->move;
        m->speed = 0.0008333333535119891f;
        m->limit = 0.05000000447034836f;
        m->acceleration = 0.0008333333535119891f;
        m->flags |= 0x10;
        if (obj->cur_seq != 0) moby_anim_blend_us(obj, 0, 0, 8);
        break;
    }
    case 10:
        v->flag = 0;
        if (obj->cur_seq != 6) moby_anim_blend_us(obj, 6, 0, 8);
        break;
    case 11:
        vec_set_length_us(&vec, &obj->matrix[0], 6.0f);
        list = v->list;
        vec_add_ba(&v->destination, &obj->position, &vec);
        walker_set_params(obj, 0.0833333358168602f, 0.8333333730697632f,
                         DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        v->move.flags |= 0x10;
        initialize_moby_transform_history(obj, list);
        moby_trail_add(list, 0x40, 1, 1.1f);
        moby_trail_add(list, 0x30, 2, 1.1f);
        moby_trail_add(list, 0x20, 3, 1.1f);
        moby_trail_add(list, 0x10, 4, 1.1f);
        if (obj->cur_seq != 7) moby_anim_blend_us(obj, 7, 0, 3);
        break;
    case 12:
        if (obj->cur_seq != 8) moby_anim_blend_us(obj, 8, 0, 3);
        break;
    case 13: {
        LungerMoveParams *m = &v->move;
        m->speed = 0.0008333333535119891f;
        m->limit = 0.05000000447034836f;
        m->acceleration = 0.0008333333535119891f;
        m->flags |= 0x10;
        if (obj->cur_seq != 1) moby_anim_blend_us(obj, 1, 5, 3);
        break;
    }
    case 14: {
        LungerMoveParams *m = &v->move;
        m->speed = 0.0005555555690079927f;
        m->limit = 0.03333333507180214f;
        m->acceleration = 0.0005555555690079927f;
        m->flags |= 0x10;
        if (obj->cur_seq != 0) moby_anim_blend_us(obj, 0, 0, 3);
        break;
    }
    }
    moby_set_state(obj, state, -1);
}
/* localdecomp:end func_L03_0039E708 */
