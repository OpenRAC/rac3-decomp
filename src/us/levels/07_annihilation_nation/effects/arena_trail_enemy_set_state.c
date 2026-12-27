#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

#include "vu0.h"
void arena_trail_enemy_set_state_us(void *, s32);
void arena_trail_enemy_set_state_us(void *, s32);

/* localdecomp:start func_L07_003AB238 */
void arena_trail_enemy_set_state_us(void *obj, s32 state) {
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern void arena_trail_enemy_clear_trails(void *);
    extern f32 rand_range_us(f32, f32);
    extern void moby_set_state(void *, s32, s32);
    struct Moby *p = obj;
    struct ArenaTrailEnemyVars *s = p->pvar;
    f32 r;
    switch (state) {
    case 1: break;
    case 2:
        if (p->cur_seq != 0) moby_anim_blend_us(obj, 0, 0, 0);
        break;
    case 4:
        if (p->cur_seq != 4) moby_anim_blend_us(obj, 4, 0, 5);
        s->accel = 0.0018055555410683155f;
        s->brake = 0.0018055555410683155f;
        s->max_speed = 0.10833334177732468f;
        p->mode_flags |= 0x5000;
        break;
    case 6:
        if (p->cur_seq != 3) moby_anim_blend_us(obj, 3, 0, 5);
        break;
    case 7:
        s->accel = 0.0018055555410683155f;
        s->brake = 0.0018055555410683155f;
        s->max_speed = 0.10833334177732468f;
        if (p->cur_seq != 4) moby_anim_blend_us(obj, 4, 0, 5);
        break;
    case 8:
        s->walker_flags |= 0x10;
        s->accel = 0.0009722222457639873f;
        s->brake = 0.0009722222457639873f;
        s->max_speed = 0.05833333730697632f;
        if (p->cur_seq != 3) moby_anim_blend_us(obj, 3, 0, 5);
        break;
    case 10:
        s->timer = 0;
        arena_trail_enemy_clear_trails(obj);
        s->unk_566 = 0;
        r = rand_range_us(0.0f, 1.0f);
        if (r < 0.5f) {
            s->unk_567 = 1;
            if (p->cur_seq != 5) moby_anim_blend_us(obj, 5, 0, 3);
        } else if (r < 1.0f) {
            s->unk_567 = 2;
            if (p->cur_seq != 6) moby_anim_blend_us(obj, 6, 0, 3);
        } else {
            s->unk_567 = 3;
            if (p->cur_seq != 7) moby_anim_blend_us(obj, 7, 0, 3);
            state = 11;
        }
        break;
    case 12:
        if (p->cur_seq != 8) moby_anim_blend_us(obj, 8, 0, 3);
        break;
    case 13:
        s->walker_flags |= 0x10;
        s->accel = 0.0009722222457639873f;
        s->brake = 0.0009722222457639873f;
        s->max_speed = 0.05833333730697632f;
        if (p->cur_seq != 3) moby_anim_blend_us(obj, 3, 0, 5);
        break;
    }
    moby_set_state(obj, state, -1);
}
/* localdecomp:end func_L07_003AB238 */
