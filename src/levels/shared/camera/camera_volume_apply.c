#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/pad.h"
#include "pvars/shared_gameplay.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"


/* declared by functions of L02_003C5150.c, which this file was cut from */
extern struct CameraTransform camera_transform_florana[];
extern struct LevelCameras *level_cameras_florana;
extern u8 hero_position[];

/* localdecomp:start func_L02_003C5310 */
#include "vu0.h"

extern struct Pad *hero_pad;
extern s32 camera_follow_claim(struct Moby *);
extern s32 camera_follow_release(struct Moby *);
extern f32 angle_between(f32, f32);
extern s32 pad_button_for(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void camera_lock_stick(s32, s32);
extern void camera_no_push_back(s32);
extern void camera_steer_at(s32, f32 *, f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_approach_distance(s32, f32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_look_springs_h(s32, f32, f32);
extern void camera_look_blend_on(s32);
extern void camera_look_springs_v(s32, f32, f32);


/* Applies a camera volume while its conditions hold: counts the frames active and sets this
   frame's camera steering, distance, height, tilt and spring values, by the volume's kind. When
   the conditions fail it releases the volume. */
void camera_volume_apply(struct Moby *moby) {
    struct CameraVolumeApplyRecord *vars = level_cameras_florana[*(s16 *)&moby->bsphere_class.y].unk_1C;
    struct CameraVolumeApplyHero *hero8;
    struct CameraVolumeApplyHero *hero6;
    struct CameraVolumeApplyHero *hero5;
    struct CameraVolumeApplyHero *hero10;
    struct CameraVolumeApplyHero *hero54;
    struct CameraVolumeApplyHero *hero56;
    s32 ramp_done;
    f32 ramp_frames;
    f32 turn_speed;
    s16 kind;
    vu0_v4 direction;

    if (vars->unk_2C == 8) {
        hero8 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + hero8->unk_94 * 0x460))->unk_50;
        if (((CameraVolumeApplyHeroUnk70 *)hero8->unk_70)->unk_270 == 0) return;
    }
    if (vars->unk_2C == 6) {
        hero6 = (struct CameraVolumeApplyHero *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + hero6->unk_94 * 0x460))->unk_50;
        if (((CameraVolumeApplyHeroUnk70 *)hero6->unk_70)->unk_270 != 0) return;
    }
    if (!camera_volume_triggered(moby)) {
        if (vars->counter) vars->unk_4A = 1;
        vars->counter = 0;
        camera_follow_release(moby);
        return;
    }
    if (camera_follow_claim(moby) <= 0) {
        if (vars->counter) vars->unk_4A = 1;
        vars->counter = 0;
        return;
    }
    if (vars->unk_36 &&
        angle_between((&level_cameras_florana[*(s16 *)&moby->bsphere_class.y])->angle,
                      ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + *(s32 *)&moby->prev_state * 0x460))->unk_18) >= 1.3962634f) {
        if (vars->counter) vars->unk_4A = 1;
        vars->counter = 0;
        camera_follow_release(moby);
        return;
    }
    if (vars->unk_48 && vars->unk_2C == 5 &&
        (hero_pad->held & pad_button_for(4, 0))) {
        if (vars->counter) vars->unk_4A = 1;
        vars->counter = 0;
        camera_follow_release(moby);
        return;
    }
    if (vars->counter == 0) {
        vars->unk_40 = ((struct CameraVolumeApplyRecord4 *)((CameraVolumeViewRecordUnk50 *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + *(s32 *)&moby->prev_state * 0x460))->unk_50)->unk_70)->unk_15C;
        vars->unk_44 = ((struct CameraVolumeApplyRecord4 *)((CameraVolumeViewRecordUnk50 *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + *(s32 *)&moby->prev_state * 0x460))->unk_50)->unk_70)->unk_160;
    }
    /* Kind 5 on its first frame: reset the camera's follow data around the hero. */
    if (*(s32 *)&vars->unk_2C == 5) { /* retail: one lw of 0x2C/0x2E against 5 */
        struct CameraVolumeApplyRecord2 *pv;
        struct FluxScopeBeamVars *a;
        u8 *b;
        CameraVolumeApplyDataView *c;
        struct CameraVolumeApplyRecord3 *d;

        vars->unk_00 = 0.0f;
        hero5 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + hero5->unk_94 * 0x460))->unk_50;
        pv = hero5->unk_70;
        a = (struct FluxScopeBeamVars *)&pv->unk_180;
        b = &pv->unk_60;
        vec_set_length(a, a, vars->distance);
        c = &pv->unk_1A0[112];
        a->unk_20.w = vars->distance;
        d = &pv->unk_10[16];
        a->spin_phase = vars->height_28;
        ((CameraVolumeApplyData *)b)->unk_D0 = vars->height_30;
        pv->unk_190 = pv->unk_180;
        vec_scale(&direction, hero_position + 0x260, -a->spin_phase);
        vec_add_ba(&pv->unk_B0, hero_position, &direction);
        vec_add_ba(&hero5->unk_30, &pv->unk_B0, &pv->unk_180);
        vec_scale(&direction, hero_position + 0x260, -((CameraVolumeApplyData *)b)->unk_D0);
        vec_add_ab(&pv->unk_A0, hero_position, &direction);
        pv->unk_110 = pv->unk_A0;
        pv->unk_C0 = pv->unk_60 = *(vu0_v4 *)hero_position;
        pv->unk_00 = hero5->unk_30;
        pv->unk_230 = hero5->unk_30;
        c->unk_30 = a->unk_20.w - vec_length(a);
        *(s32 *)&d->unk_14 = 0;
        d->unk_04 = ((CameraVolumeApplyData *)b)->unk_D0;
        d->spin_phase = a->spin_phase;
        d->unk_18 = d->unk_14;
        d->unk_10 = d->unk_14;
        d->unk_0C = d->unk_14;
    }
    ramp_done = 0;
    vars->counter += 1;
    ramp_frames = 167.0f;
    if (vars->unk_2C == 10) {
        camera_lock_stick(*(s32 *)&moby->prev_state, -1);
        hero10 = (struct CameraVolumeApplyHero *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + hero10->unk_94 * 0x460))->unk_50;
        ((CameraVolumeApplyHeroUnk70 *)hero10->unk_70)->unk_270 = 0x14D;
    }
    if (vars->unk_2C == 11) {
        camera_lock_stick(*(s32 *)&moby->prev_state, -1);
        ((struct CameraVolumeApplyRecord4 *)((CameraVolumeViewRecordUnk50 *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + *(s32 *)&moby->prev_state * 0x460))->unk_50)->unk_70)->unk_270 = 2;
    }
    if (vars->unk_2C == 2 || vars->unk_2C == 4) {
        {
            u8 *f = ((CameraVolumeViewRecordUnk50 *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + *(s32 *)&moby->prev_state * 0x460))->unk_50)->unk_70 + 0x1E0;
            ((CameraVolumeApplyDataView2 *)f)->unk_10 |= 3;
        }
        if (vars->counter >= 0xA8) {
            ramp_done = 1;
            vars->counter = 0xA7;
        }
        camera_no_push_back(*(s32 *)&moby->prev_state);
    } else if (vars->unk_2C == 1 || vars->unk_2C == 7 || vars->unk_2C == 10 || vars->unk_2C == 9) {
        if (hero_pad->rx != 0.0f || hero_pad->ry != 0.0f) {
            vars->counter = 0xA7;
        }
        if (vars->counter >= 0xA7) {
            ramp_done = 1;
            if (((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + *(s32 *)&moby->prev_state * 0x460))->unk_104 > 0.0f) {
                vars->counter = 0xA7;
            }
        }
        if (vars->counter >= 0x14D) {
            ramp_done = 0;
            vars->counter = 1;
        }
    } else if (vars->unk_2C == 3) {
        ramp_frames = 1.0f;
        if (vars->counter >= 2) {
            vars->counter = 1;
            ramp_done = 1;
        }
    } else {
        if (vars->counter >= 0xA8) {
            vars->counter = 0xA7;
            ramp_done = 1;
        }
    }
    direction.x = fast_cos((&level_cameras_florana[*(s16 *)&moby->bsphere_class.y])->angle);
    direction.y = fast_sin((&level_cameras_florana[*(s16 *)&moby->bsphere_class.y])->angle);
    direction.z = 0.0f;
    turn_speed = vars->unk_00 * 0.017453292f * ((f32)vars->counter / ramp_frames);
    kind = vars->unk_2C;
    if ((kind != 1 && kind != 7 && kind != 9) || !ramp_done) {
        camera_steer_at(*(s32 *)&moby->prev_state, (f32 *)&direction, turn_speed, vars->unk_20 * 0.017453292f);
    }
    if (vars->distance != 0.0f) {
        if (vars->unk_2C == 6 || vars->unk_2C == 8) {
            camera_set_distance(*(s32 *)&moby->prev_state, 0, vars->distance, 0.002f);
            camera_set_approach_distance(*(s32 *)&moby->prev_state, vars->distance + 1.36f);
        } else {
            camera_set_distance(*(s32 *)&moby->prev_state, 0, vars->distance, 0.003f);
            camera_no_push_back(*(s32 *)&moby->prev_state);
        }
    }
    if (vars->height_28 != 0.0f) {
        if (vars->unk_2C == 6 || vars->unk_2C == 8) {
            camera_set_height(*(s32 *)&moby->prev_state, vars->height_28, 0.002f);
        } else {
            camera_set_height(*(s32 *)&moby->prev_state, vars->height_28, 0.003f);
        }
    }
    if (vars->height_30 != 0.0f) {
        if (vars->unk_2C == 6 || vars->unk_2C == 8) {
            camera_set_look_height(*(s32 *)&moby->prev_state, 0, vars->height_30, 0.002f);
        } else {
            camera_set_look_height(*(s32 *)&moby->prev_state, 0, vars->height_30, 0.005f);
        }
    }
    if (vars->unk_50 != 0.0f) {
        camera_set_tilt(*(s32 *)&moby->prev_state, vars->unk_50 * 0.017453292f);
    }
    if (vars->unk_54) {
        hero54 = (struct CameraVolumeApplyHero *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + hero54->unk_94 * 0x460))->unk_50;
        {
            u8 *f = ((u8 *)hero54->unk_70) + 0x1E0;
            ((CameraVolumeApplyDataView2 *)f)->unk_10 |= 2;
        }
    }
    if (vars->unk_56) {
        hero56 = (struct CameraVolumeApplyHero *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana + hero56->unk_94 * 0x460))->unk_50;
        {
            u8 *f = ((u8 *)hero56->unk_70) + 0x1E0;
            ((CameraVolumeApplyDataView2 *)f)->unk_10 |= 1;
        }
    }
    if (vars->unk_34 == 0) {
        camera_set_arm_drag(*(s32 *)&moby->prev_state, 0);
    }
    if (vars->gain != 0.0f || vars->damping != 0.0f) {
        if (vars->counter >= 100) {
            camera_look_springs_h(*(s32 *)&moby->prev_state, vars->gain, vars->damping);
        } else {
            f32 t = (f32)vars->counter / 100.0f;
            f32 a = vars->unk_40;
            f32 b = vars->unk_44;
            camera_look_springs_h(*(s32 *)&moby->prev_state, a + (vars->gain - a) * t,
                              b + (vars->damping - b) * t);
        }
    }
    if (vars->unk_2C == 1 || vars->unk_2C == 7 || vars->unk_2C == 10) {
        camera_no_push_back(*(s32 *)&moby->prev_state);
        camera_look_blend_on(*(s32 *)&moby->prev_state);
        camera_look_springs_v(*(s32 *)&moby->prev_state, 0.01f, 0.2f);
    }
}
/* localdecomp:end func_L02_003C5310 */
