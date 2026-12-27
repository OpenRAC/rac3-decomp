#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00351DC8 */
void twin_blade_enemy_set_state_us(s32 arg, s32 state)
{
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void twin_blade_enemy_trail_reset();
    struct Moby *obj = (struct Moby *)arg;
    struct TwinBladeEnemy2Vars *p = obj->pvar;
    switch (state) {
    case 1: case 3: case 5: break;
    case 2:
        if (obj->cur_seq) moby_anim_blend_us(obj, 0, 0, 0);
        break;
    case 4:
        obj->mode_flags |= 0x5000;
        p->unk_174 = p->unk_170 = 0.0033333334f;
        p->unk_178 = 0.083333336f;
        if (obj->cur_seq != 3) moby_anim_blend_us(obj, 3, 0, 8);
        break;
    case 6: case 7:
        if (obj->cur_seq) moby_anim_blend_us(obj, 0, 0, 5);
        break;
    case 8: case 24:
        p->unk_178 = 0.041666668f;
        p->unk_174 = p->unk_170 = 0.0022222223f;
        if (p->unk_200 > p->unk_178) {
            vec_set_length_us(&p->unk_1F0, &p->unk_1F0, p->unk_178);
            p->unk_200 = p->unk_178;
        }
        if (obj->cur_seq != 2) moby_anim_blend_us(obj, 2, 0, 3);
        break;
    case 9:
        p->unk_178 = 0.083333336f;
        p->unk_174 = p->unk_170 = 0.0033333334f;
        if (p->unk_200 > p->unk_178) {
            vec_set_length_us(&p->unk_1F0, &p->unk_1F0, p->unk_178);
            p->unk_200 = p->unk_178;
        }
        if (obj->cur_seq != 3) moby_anim_blend_us(obj, 3, 0, 3);
        break;
    case 10:
        p->unk_174 = p->unk_170 = 0.005f;
        p->unk_178 = 0.13333334f;
        if (obj->cur_seq != 4) moby_anim_blend_us(obj, 4, 0, 3);
        break;
    case 11:
        if (obj->cur_seq != 5) moby_anim_blend_us(obj, 5, 0, 3);
        break;
    case 12:
        if (obj->cur_seq != 6) moby_anim_blend_us(obj, 6, 0, 8);
        break;
    case 13:
        if (obj->cur_seq != 10) moby_anim_blend_us(obj, 10, 8, 8);
        break;
    case 14:
        if (obj->cur_seq != 11) moby_anim_blend_us(obj, 11, 8, 8);
        break;
    case 15:
        twin_blade_enemy_trail_reset(obj);
        p->unk_467 = 1;
        if (obj->cur_seq != 12) moby_anim_blend_us(obj, 12, 10, 8);
        break;
    case 16:
        twin_blade_enemy_trail_reset(obj);
        p->unk_467 = 1;
        if (obj->cur_seq != 13) moby_anim_blend_us(obj, 13, 4, 3);
        break;
    case 17:
        if (obj->cur_seq != 14) moby_anim_blend_us(obj, 14, 0, 3);
        break;
    case 18:
        if (obj->cur_seq != 8) moby_anim_blend_us(obj, 8, 0, 3);
        break;
    case 19:
        if (obj->cur_seq != 7) moby_anim_blend_us(obj, 7, 0, 3);
        break;
    case 20:
        if (obj->cur_seq != 9) moby_anim_blend_us(obj, 9, 5, 6);
        break;
    case 21:
        twin_blade_enemy_trail_reset(obj);
        p->unk_467 = 1;
        if (obj->cur_seq != 15) moby_anim_blend_us(obj, 15, 10, 6);
        break;
    case 22:
        if (obj->cur_seq != 16) moby_anim_blend_us(obj, 16, 9, 7);
        break;
    case 23:
        if (obj->cur_seq != 17) moby_anim_blend_us(obj, 17, 0, 2);
        break;
    }
    moby_set_state(obj, state, -1);
}
/* localdecomp:end func_L07_00351DC8 */
