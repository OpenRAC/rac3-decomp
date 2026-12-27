#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L30_00340B50 */
extern s32 walker_turn_towards(struct Moby *, f32);
extern void vidcomic_beam_walker_init_us(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void walker_step_in_place(struct Moby *);
extern void walker_step_facing_point(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern s32 func_L01_0032FE90_00340B50(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove_us(void *);
extern void vidcomic_beam_walker_take_hit(struct Moby *);
extern void vidcomic_beam_walker_spin_joint_us(struct Moby *);
extern void vidcomic_beam_walker_run_beam(struct Moby *);
extern u8 D_L30_001E9018_00340B50[];
extern s32 hero_moby[];

/* Update of a vid-comic enemy that patrols back and forth along x: after waiting in state 1 it
   walks, turning round at walls and ledges. State 3 is dying, 0x42 the explosion, after which it
   is hidden and its beam removed. */
void vidcomic_beam_walker_update_us(struct Moby *o) {
    struct VidcomicBeamWalkerVars *v = o->pvar;

    walker_turn_towards(o, 3.1415927f);
    switch (o->state) {
    case 0:
        vidcomic_beam_walker_init_us(o);
        moby_set_state(o, 1, -1);
        break;
    case 1:
        if (v->walker.ground_frames != 0 && v->target_info.valid == 1) {
            moby_set_state(o, 2, -1);
            break;
        }
        walker_step_in_place(o);
        break;
    case 2: {
        f32 k = o->scale / o->pclass->scale;
        f32 s;
        f32 dx;
        s32 hit = 0;
        vu0_v4 d, a, b, c;

        s = -1.0f;
        if (v->facing_positive != 0) {
            s = 1.0f;
        }
        dx = k * s;
        a = *(vu0_v4 *)&o->position;
        c = b = d = a;
        d.z += k * 0.7f;
        a.z += k * 0.7f;
        a.x += dx;
        b.z += k * 0.7f;
        b.x += k * 0.8f * s;
        c.z += k * -0.15f;
        c.x += k * 0.8f * s;
        if (coll_line_us(&d, &a, 0x10, o, 0) != 0) {
            hit = *(s32 *)D_L30_001E9018_00340B50 != hero_moby[0];
        }
        if (coll_line_us(&b, &c, 0x12, o, 0) == 0) {
            hit = 1;
        }
        if (hit) {
            s32 t = v->facing_positive == 0;
            v->facing_positive = t;
            if (t) {
                if (o->cur_seq != 2) {
                    moby_anim_blend_us(o, 2, 0, 10);
                }
            } else {
                if (o->cur_seq != 0) {
                    moby_anim_blend_us(o, 0, 0, 10);
                }
            }
        } else {
            vu0_v4 e = *(vu0_v4 *)&o->position;
            e.x += dx;
            walker_step_facing_point(o, &e);
        }
        break;
    }
    case 3:
        if (o->cur_seq != 1) {
            moby_anim_blend_us(o, 1, 0, 0);
        }
        moby_set_state(o, 0x42, -1);
        break;
    case 0x42:
        if (moby_state_entered(o)) {
            func_L01_0032FE90_00340B50(&o->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ((s32 (*)(s32, s32, void *))moby_play_sound_us)(1, 0, o);
            o->collision = 0;
            o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(o, 1);
            if (v->moby != 0) {
                moby_remove_us(v->moby);
            }
            v->moby = 0;
            return;
        }
        break;
    }
    vidcomic_beam_walker_take_hit(o);
    vidcomic_beam_walker_spin_joint_us(o);
    vidcomic_beam_walker_run_beam(o);
}
/* localdecomp:end func_L30_00340B50 */
