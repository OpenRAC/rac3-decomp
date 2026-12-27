#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003A3FC0 */
void green_gladiator_set_state_us(void *arg, s32 state)
{
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void green_gladiator_set_speed(void *, f32, f32);
    extern void rope_set_state(s32, s32);
    extern void green_gladiator_trail_reset(void *);
    extern f32 rand_range_us(f32, f32);
    struct Moby *obj = arg;
    struct GreenGladiatorVars *p = obj->pvar;
    switch (state) {
    case 1: case 3: case 5: break;
    case 2:
        if (obj->cur_seq) moby_anim_blend_us(obj, 0, 0, 0);
        break;
    case 4:
        obj->mode_flags |= 0x5000;
        green_gladiator_set_speed(obj, 0.100000009f, 0.0025f);
        if (obj->cur_seq != 5) moby_anim_blend_us(obj, 5, 0, 4);
        break;
    case 6:
        p->walker_flags &= ~0x10;
        if (obj->cur_seq) moby_anim_blend_us(obj, 0, 0, 8);
        rope_set_state(p->rope, 0);
        break;
    case 7:
        green_gladiator_set_speed(obj, 0.100000009f, 0.0025f);
        p->acceleration_174 = p->acceleration_170 = 0.0025f;
        p->top_speed = 0.100000009f;
        if (obj->cur_seq != 5) moby_anim_blend_us(obj, 5, 0, 8);
        break;
    case 8:
        p->walker_flags &= ~0x10;
        green_gladiator_set_speed(obj, 0.036666669f, 0.0013888889f);
        if (obj->cur_seq != 4) moby_anim_blend_us(obj, 4, 0, 8);
        break;
    case 9:
        p->timer = 20;
        if (obj->cur_seq != 3) moby_anim_blend_us(obj, 3, 0, 12);
        break;
    case 10:
        p->walker_flags |= 0x10;
        p->acceleration_174 = p->acceleration_170 = 0.0055555557f;
        p->top_speed = 0.033333335f;
        if (obj->cur_seq != 7) moby_anim_blend_us(obj, 7, 0, 6);
        break;
    case 11:
        p->walker_flags |= 0x10;
        p->acceleration_174 = p->acceleration_170 = 0.0055555557f;
        p->top_speed = 0.033333335f;
        if (obj->cur_seq != 6) moby_anim_blend_us(obj, 6, 0, 6);
        break;
    case 12:
        if (obj->cur_seq != 12) moby_anim_blend_us(obj, 12, 0, 5);
        break;
    case 13:
        p->timer = 5;
        if (obj->cur_seq != 13) moby_anim_blend_us(obj, 13, 0, 3);
        break;
    case 14:
        green_gladiator_set_speed(obj, 0.012500001f, 0.00027777778f);
        p->top_speed2 = p->top_speed;
        rope_set_state(p->rope, 1);
        if (obj->cur_seq != 15) moby_anim_blend_us(obj, 15, 0, 3);
        obj->anim_speed = 0.75f;
        break;
    case 15:
        if (obj->cur_seq != 8) moby_anim_blend_us(obj, 8, 0, 5);
        break;
    case 16:
        p->timer = 5;
        if (obj->cur_seq != 9) moby_anim_blend_us(obj, 9, 0, 3);
        break;
    case 17:
        green_gladiator_set_speed(obj, 0.012500001f, 0.00027777778f);
        p->top_speed2 = p->top_speed;
        green_gladiator_trail_reset(obj);
        if (obj->cur_seq != 10) moby_anim_blend_us(obj, 10, 0, 3);
        break;
    case 18:
        p->unk_49C = rand_range_us(6.0f, 7.5f);
        p->walker_flags &= ~0x10;
        green_gladiator_set_speed(obj, 0.036666669f, 0.0013888889f);
        if (obj->cur_seq != 4) moby_anim_blend_us(obj, 4, 0, 6);
        break;
    case 19:
        p->unk_49C = rand_range_us(6.0f, 7.5f);
        p->walker_flags &= ~0x10;
        green_gladiator_set_speed(obj, 0.100000009f, 0.0025f);
        if (obj->cur_seq != 5) moby_anim_blend_us(obj, 5, 0, 8);
        break;
    case 20:
        p->walker_flags |= 0x10;
        green_gladiator_set_speed(obj, 0.033333335f, 0.0055555557f);
        if (obj->cur_seq != 7) moby_anim_blend_us(obj, 7, 0, 6);
        break;
    case 21:
        p->walker_flags |= 0x10;
        green_gladiator_set_speed(obj, 0.033333335f, 0.0055555557f);
        if (obj->cur_seq != 6) moby_anim_blend_us(obj, 6, 0, 6);
        break;
    }
    moby_set_state(obj, state, -1);
}
/* localdecomp:end func_L07_003A3FC0 */
