#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_effects_records.h"
#include "structs/camera_types.h"

/*
 * NTSC-U version of `camera_arm_sweep_mp`. Constants changed from PAL to NTSC-U: 1817 -> 2180;
 * 0.09 -> 0.075.
 */
/* localdecomp:start func_L39_0056BF58 */
#include "vu0.h"


extern u8 mp_game_cameras_us[];
extern s32 camera_sphere_coll_flags_mp_us[2];
extern vu0_v4 coll_hit_point_mp_us;
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 point_in_camera_collider(void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 camera_arm_contact_behind(void *, s32, void *, f32);
extern s32 camera_arm_push(void *, void *, s32, f32, f32);


/* Steps along the camera arm testing collision spheres and pushes the arm in where it hits
   scenery, shortening it for sharp walls. Returns 1 if it was pushed. */
s32 camera_arm_sweep_mp_us(struct CameraArmSweepRecord3 *a0) {
    vu0_v4 dir0;
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 step;
    vu0_v4 old;
    vu0_v4 d;
    struct CameraArmSweepFollow *m;
    struct DebrisBallStepRecord *cam;
    struct CameraArmSweepRecord *st;
    u8 *pl;
    struct CameraArmSweepRatchet *pls;
    CameraArmSweepMpLookState *sub;
    s32 ret;
    s32 flag;
    s32 i;
    f32 sp;
    f32 dist;
    s32 *q;

    ret = 0;
    m = a0->unk_70;
    sub = m->unk_60;
    cam = &m->dir;
    dir0 = m->dir;
    st = (u8 *)m + 0x210;
    pl = mp_game_cameras_us + a0->unk_94 * 0x460;
    dist = 0.0f;
    pos = m->pos;
    pls = pl + 0x150;
    vec_set_length_us(&dir, &dir0, 1.0f);
    sp = 0.35f;
    flag = 0;
    if (current_level_mp_us == 0x30 || current_level_mp_us == 0x1C) {
        if (!(camera_sphere_coll_flags_mp_us[a0->unk_94] & 0x20)) {
            flag = 1;
            camera_sphere_coll_flags_mp_us[a0->unk_94] |= 0x20;
        }
    }
    for (i = 0; i < (s32)(st->unk_40 - 1.0f); i++) {
        if (i > 0 && point_in_camera_collider(&pos) == 0
            && coll_sphere_push(&pos, camera_sphere_coll_flags_mp_us[a0->unk_94], pls->unk_F0, sp) != 0
            && camera_arm_contact_behind(a0, i, &pos, sp) == 0) {
            step = coll_hit_point_mp_us;
            old = pos;
            if (camera_arm_push(a0, &pos, i, dist, sp) != 0) {
                ret = 1;
                if (fabs_asm(((CameraArmSweepRatchetUnk134 *)pls->unk_134)->unk_100) > 0.05f) {
                    {
                        vu0_q qa, qb;
                        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(step));
                        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(old));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                        __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
                    }
                    vec_set_length_us(&d, &d, 1.0f);
                    if (fabs_asm(vec3_dot_us(pl + 0x90, &d)) < 0.75f) {
                        st->unk_34 = 0x884;
                        st->unk_30 += 0.075000003f;
                        if (cam->unk_2C - st->unk_30 < 0.2f) {
                            st->unk_30 = cam->unk_2C - 0.2f;
                        }
                    }
                }
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(sub->unk_50));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
                }
                vec_set_length_us(cam, &d, cam->unk_2C - st->unk_30);
                vec_set_length_us(&dir, cam, 1.0f);
            }
        }
        sp += st->unk_44 * st->unk_3C;
        dist += sp;
        vec_scale_us(&step, &dir, sp * ((cam->unk_2C - st->unk_30) / cam->unk_2C));
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        }
    }
    if (current_level_mp_us == 0x30 || current_level_mp_us == 0x1C) {
        if (flag) {
            q = &camera_sphere_coll_flags_mp_us[a0->unk_94];
            *q &= ~0x20;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_0056BF58 */
