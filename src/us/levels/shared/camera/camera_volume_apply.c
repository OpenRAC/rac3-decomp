#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/pad.h"
#include "pvars/shared_gameplay.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

extern struct CameraTransform camera_transform_florana_us[];
extern struct LevelCameras *level_cameras_florana_us;
extern u8 hero_position_us[];

/* localdecomp:start func_L02_003C2F90 */
#include "vu0.h"

extern struct Pad *hero_pad_us;
extern s32 camera_follow_claim(struct Moby *);
extern s32 camera_follow_release(struct Moby *);
extern f32 angle_between_us(f32, f32);
extern s32 pad_button_for_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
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
void camera_volume_apply_us(struct Moby *moby) {
    struct CameraVolumeApplyRecord *st = level_cameras_florana_us[*(s16 *)&moby->bsphere_class.y].unk_1C;
    struct CameraVolumeApplyHero *hero8;
    struct CameraVolumeApplyHero *hero6;
    struct CameraVolumeApplyHero *hero5;
    struct CameraVolumeApplyHero *hero10;
    struct CameraVolumeApplyHero *hero54;
    struct CameraVolumeApplyHero *hero56;
    s32 flag;
    f32 scale;
    f32 ang;
    s16 type;
    vu0_v4 v;

    if (st->unk_2C == 8) {
        hero8 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + hero8->unk_94 * 0x460))->unk_50;
        if (((CameraVolumeApplyHeroUnk70 *)hero8->unk_70)->unk_270 == 0) return;
    }
    if (st->unk_2C == 6) {
        hero6 = (struct CameraVolumeApplyHero *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + hero6->unk_94 * 0x460))->unk_50;
        if (((CameraVolumeApplyHeroUnk70 *)hero6->unk_70)->unk_270 != 0) return;
    }
    if (!camera_volume_triggered(moby)) {
        if (st->counter) st->unk_4A = 1;
        st->counter = 0;
        camera_follow_release(moby);
        return;
    }
    if (camera_follow_claim(moby) <= 0) {
        if (st->counter) st->unk_4A = 1;
        st->counter = 0;
        return;
    }
    if (st->unk_36 &&
        angle_between_us((&level_cameras_florana_us[*(s16 *)&moby->bsphere_class.y])->angle,
                      ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)&moby->prev_state * 0x460))->unk_18) >= DEG_TO_RAD(80.0f)) {
        if (st->counter) st->unk_4A = 1;
        st->counter = 0;
        camera_follow_release(moby);
        return;
    }
    if (st->unk_48 && st->unk_2C == 5 &&
        (hero_pad_us->held & pad_button_for_us(4, 0))) {
        if (st->counter) st->unk_4A = 1;
        st->counter = 0;
        camera_follow_release(moby);
        return;
    }
    if (st->counter == 0) {
        st->unk_40 = ((struct CameraVolumeApplyRecord4 *)((CameraVolumeViewRecordUnk50 *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)&moby->prev_state * 0x460))->unk_50)->unk_70)->unk_15C;
        st->unk_44 = ((struct CameraVolumeApplyRecord4 *)((CameraVolumeViewRecordUnk50 *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)&moby->prev_state * 0x460))->unk_50)->unk_70)->unk_160;
    }
    if (*(s32 *)&st->unk_2C == 5) { /* retail: one lw of 0x2C/0x2E against 5 */
        struct CameraVolumeApplyRecord2 *pv;
        struct BeamVars *a;
        u8 *b;
        CameraVolumeApplyDataView *c;
        struct CameraVolumeApplyRecord3 *d;

        st->unk_00 = 0.0f;
        hero5 = ((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + hero5->unk_94 * 0x460))->unk_50;
        pv = hero5->unk_70;
        a = (struct BeamVars *)&pv->unk_180;
        b = &pv->unk_60;
        vec_set_length_us(a, a, st->distance);
        c = &pv->unk_1A0[112];
        a->width = st->distance;
        d = &pv->unk_10[16];
        a->length = st->height_28;
        ((CameraVolumeApplyData *)b)->unk_D0 = st->height_30;
        pv->unk_190 = pv->unk_180;
        vec_scale_us(&v, hero_position_us + 0x260, -a->length);
        vec_add_ba(&pv->unk_B0, hero_position_us, &v);
        vec_add_ba(&hero5->unk_30, &pv->unk_B0, &pv->unk_180);
        vec_scale_us(&v, hero_position_us + 0x260, -((CameraVolumeApplyData *)b)->unk_D0);
        vec_add_ab(&pv->unk_A0, hero_position_us, &v);
        pv->unk_110 = pv->unk_A0;
        pv->unk_C0 = pv->unk_60 = *(vu0_v4 *)hero_position_us;
        pv->unk_00 = hero5->unk_30;
        pv->unk_230 = hero5->unk_30;
        c->unk_30 = a->width - vec_length_us(a);
        *(s32 *)&d->unk_14 = 0;
        d->unk_04 = ((CameraVolumeApplyData *)b)->unk_D0;
        d->spin_phase = a->length;
        d->unk_18 = d->unk_14;
        d->unk_10 = d->unk_14;
        d->unk_0C = d->unk_14;
    }
    flag = 0;
    st->counter += 1;
    scale = 200.0f;
    if (st->unk_2C == 10) {
        camera_lock_stick(*(s32 *)&moby->prev_state, -1);
        hero10 = (struct CameraVolumeApplyHero *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + hero10->unk_94 * 0x460))->unk_50;
        ((CameraVolumeApplyHeroUnk70 *)hero10->unk_70)->unk_270 = 0x14D;
    }
    if (st->unk_2C == 11) {
        camera_lock_stick(*(s32 *)&moby->prev_state, -1);
        ((struct CameraVolumeApplyRecord4 *)((CameraVolumeViewRecordUnk50 *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)&moby->prev_state * 0x460))->unk_50)->unk_70)->unk_270 = 2;
    }
    if (st->unk_2C == 2 || st->unk_2C == 4) {
        {
            u8 *f = ((CameraVolumeViewRecordUnk50 *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)&moby->prev_state * 0x460))->unk_50)->unk_70 + 0x1E0;
            ((CameraVolumeApplyDataView2 *)f)->unk_10 |= 3;
        }
        if (st->counter >= 0xC9) {
            flag = 1;
            st->counter = 0xC8;
        }
        camera_no_push_back(*(s32 *)&moby->prev_state);
    } else if (st->unk_2C == 1 || st->unk_2C == 7 || st->unk_2C == 10 || st->unk_2C == 9) {
        if (hero_pad_us->rx != 0.0f || hero_pad_us->ry != 0.0f) {
            st->counter = 0xC8;
        }
        if (st->counter >= 0xC8) {
            flag = 1;
            if (((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + *(s32 *)&moby->prev_state * 0x460))->unk_104 > 0.0f) {
                st->counter = 0xC8;
            }
        }
        if (st->counter >= 0x190) {
            flag = 0;
            st->counter = 1;
        }
    } else if (st->unk_2C == 3) {
        scale = 1.0f;
        if (st->counter >= 2) {
            st->counter = 1;
            flag = 1;
        }
    } else {
        if (st->counter >= 0xC9) {
            st->counter = 0xC8;
            flag = 1;
        }
    }
    v.x = fast_cos_us((&level_cameras_florana_us[*(s16 *)&moby->bsphere_class.y])->angle);
    v.y = fast_sin_us((&level_cameras_florana_us[*(s16 *)&moby->bsphere_class.y])->angle);
    v.z = 0.0f;
    ang = st->unk_00 * DEG_TO_RAD(1.0f) * ((f32)st->counter / scale);
    type = st->unk_2C;
    if ((type != 1 && type != 7 && type != 9) || !flag) {
        camera_steer_at(*(s32 *)&moby->prev_state, (f32 *)&v, ang, st->unk_20 * DEG_TO_RAD(1.0f));
    }
    if (st->distance != 0.0f) {
        if (st->unk_2C == 6 || st->unk_2C == 8) {
            camera_set_distance(*(s32 *)&moby->prev_state, 0, st->distance, 0.002f);
            camera_set_approach_distance(*(s32 *)&moby->prev_state, st->distance + 1.36f);
        } else {
            camera_set_distance(*(s32 *)&moby->prev_state, 0, st->distance, 0.003f);
            camera_no_push_back(*(s32 *)&moby->prev_state);
        }
    }
    if (st->height_28 != 0.0f) {
        if (st->unk_2C == 6 || st->unk_2C == 8) {
            camera_set_height(*(s32 *)&moby->prev_state, st->height_28, 0.002f);
        } else {
            camera_set_height(*(s32 *)&moby->prev_state, st->height_28, 0.003f);
        }
    }
    if (st->height_30 != 0.0f) {
        if (st->unk_2C == 6 || st->unk_2C == 8) {
            camera_set_look_height(*(s32 *)&moby->prev_state, 0, st->height_30, 0.002f);
        } else {
            camera_set_look_height(*(s32 *)&moby->prev_state, 0, st->height_30, 0.005f);
        }
    }
    if (st->unk_50 != 0.0f) {
        camera_set_tilt(*(s32 *)&moby->prev_state, st->unk_50 * DEG_TO_RAD(1.0f));
    }
    if (st->unk_54) {
        hero54 = (struct CameraVolumeApplyHero *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + hero54->unk_94 * 0x460))->unk_50;
        {
            u8 *f = ((u8 *)hero54->unk_70) + 0x1E0;
            ((CameraVolumeApplyDataView2 *)f)->unk_10 |= 2;
        }
    }
    if (st->unk_56) {
        hero56 = (struct CameraVolumeApplyHero *)((CameraVolumeViewRecord *)((u8 *)camera_transform_florana_us + hero56->unk_94 * 0x460))->unk_50;
        {
            u8 *f = ((u8 *)hero56->unk_70) + 0x1E0;
            ((CameraVolumeApplyDataView2 *)f)->unk_10 |= 1;
        }
    }
    if (st->unk_34 == 0) {
        camera_set_arm_drag(*(s32 *)&moby->prev_state, 0);
    }
    if (st->gain != 0.0f || st->damping != 0.0f) {
        if (st->counter >= 120) {
            camera_look_springs_h(*(s32 *)&moby->prev_state, st->gain, st->damping);
        } else {
            f32 t = (f32)st->counter / 120.0f;
            f32 a = st->unk_40;
            f32 b = st->unk_44;
            camera_look_springs_h(*(s32 *)&moby->prev_state, a + (st->gain - a) * t,
                              b + (st->damping - b) * t);
        }
    }
    if (st->unk_2C == 1 || st->unk_2C == 7 || st->unk_2C == 10) {
        camera_no_push_back(*(s32 *)&moby->prev_state);
        camera_look_blend_on(*(s32 *)&moby->prev_state);
        camera_look_springs_v(*(s32 *)&moby->prev_state, 0.01f, 0.2f);
    }
}
/* localdecomp:end func_L02_003C2F90 */
