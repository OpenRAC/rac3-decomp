#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"

#include "vu0.h"
#include "structs/enemies_types.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_state_entered();
extern void vec_set_length_us(void *, void *, f32);
extern f32 moby_anim_frame_number(void *);

/* localdecomp:start func_L04_003650A8 */
extern s32 walker_jump_step_us(void *, f32, f32, f32);
extern void walker_step_in_place(void *);
__asm__(".extern D_L04_001DD778, 4");
__asm__(".extern D_L04_001DD77C, 4");
__asm__(".extern D_L04_001DD780, 4");
__asm__(".extern D_L04_001DD784, 4");
__asm__(".extern D_L04_001DD794, 4");
__asm__(".extern D_L04_001DD798, 4");
__asm__(".extern D_L04_001DD79C, 4");
__asm__(".extern D_L04_001DD7A0, 4");
extern s32 tyhrranoid_three_eyed_leap_sequence_us;
extern f32 tyhrranoid_three_eyed_leap_takeoff_frame_us;
extern f32 tyhrranoid_three_eyed_leap_apex_frame_us;
extern f32 tyhrranoid_three_eyed_leap_land_frame_us;
extern f32 tyhrranoid_three_eyed_air_grow_rate_us;
extern f32 tyhrranoid_three_eyed_air_drag_us;
extern f32 tyhrranoid_three_eyed_air_gravity_switch_speed_us;
extern f32 tyhrranoid_three_eyed_air_fade_in_rate_us;


/* Per-frame update of a moby with a growth scale and fade-in: eases its size field and alpha toward
 * full, damps its velocity, runs `walker_jump_step_us`, and on its hit result sets animations and
 * returns 1; else may snap its height and returns 0. */
s32 tyhrranoid_three_eyed_airborne_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    struct Moby *c;
    struct TyhrranoidThreeEyedRecord *c1;
    struct TyhrranoidThreeEyedRecord *c2;
    u8 a;
    f32 lim;
    s32 t;
    f32 y;
    f32 s;
    if (moby_state_entered(a0) != 0) {
        pv->heavy_hit_share = pv->light_hit_share = 2.0f;
    }
    if (pv->appear_scale < 1.0f) {
        pv->appear_scale += tyhrranoid_three_eyed_air_grow_rate_us * 0.0166666675f;
        if (1.0f < pv->appear_scale) {
            pv->appear_scale = 1.0f;
        }
        a0->scale = a0->pclass->scale * pv->appear_scale;
        c1 = pv->gun;
        if (c1 != 0) {
            c1->scale = ((TyhrranoidThreeEyedRecordUnk24 *)c1->pclass)->unk_24 * pv->appear_scale;
        }
    }
    a = a0->opacity;
    if (a < 0x7F) {
        t = a + (s32)(tyhrranoid_three_eyed_air_fade_in_rate_us * 0.0166666675f * 127.0f);
        a0->opacity = t;
        if ((s8)a0->opacity < 0) {
            a0->opacity = 0x7F;
        }
        if (a0->opacity == 0x7F) {
            a0->mode_flags &= 0xD7FF;
        }
        c2 = pv->gun;
        if (c2 != 0) {
            c2->opacity = a0->opacity;
            c2 = pv->gun;
            if (c2->opacity == 0x7F) {
                c2->mode_flags &= 0xD7FF;
            }
        }
    }
    s = tyhrranoid_three_eyed_air_drag_us;
    y = pv->walker.velocity.z;
    pv->walker.velocity.z = 0.0f;
    pv->walker.speed *= s;
    vec_set_length_us(&pv->walker.velocity, &pv->walker.velocity, pv->walker.speed);
    lim = tyhrranoid_three_eyed_air_gravity_switch_speed_us * 0.0166666675f;
    pv->walker.velocity.z = y;
    pv->walker.gravity = 0.0111111114f;
    if (lim < y) {
        pv->walker.gravity = 0.00277777785f;
    }
    if (pv->launcher != 0) {
        ((struct Moby *)pv->launcher)->collision = 0;
    }
    if (walker_jump_step_us(a0, tyhrranoid_three_eyed_leap_takeoff_frame_us, tyhrranoid_three_eyed_leap_apex_frame_us, tyhrranoid_three_eyed_leap_land_frame_us) != 0) {
        a0->anim_speed = 1.0f;
        walker_step_in_place(a0);
        pv->heavy_hit_share = 0.75f;
        pv->light_hit_share = 0.200000003f;
        pv->walker.gravity = 0.0055555557f;
        if (pv->unk_380 != 0) {
            moby_set_state(a0, 0xA, -1);
        } else {
            moby_set_state(a0, 1, 1);
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 10);
            }
            if (pv->blocker_index != -1) {
                moby_set_state(a0, 5, 6);
            } else if (pv->path_index != -1) {
                moby_set_state(a0, 2, -1);
            } else if (pv->unk_318 == 0) {
                moby_set_state(a0, 4, -1);
            }
        }
        if (pv->path_index2 != -1) {
            moby_set_state(a0, 9, -1);
        }
        c = pv->launcher;
        if (c != 0) {
            c->collision = c->pclass->collision;
        }
        return 1;
    }
    if (tyhrranoid_three_eyed_leap_land_frame_us < moby_anim_frame_number(a0)) {
        pv->heavy_hit_share = 0.75f;
        pv->light_hit_share = 0.200000003f;
    }
    c = pv->launcher;
    if (c != 0) {
        c->collision = c->pclass->collision;
    }
    if (anim_frame_reached_us(a0, 18.0f) != 0 && a0->prev_seq == tyhrranoid_three_eyed_leap_sequence_us) {
        a0->position.z = pv->walker.ground_z;
        qzero(&pv->walker.velocity);
    }
    return 0;
}
/* localdecomp:end func_L04_003650A8 */
