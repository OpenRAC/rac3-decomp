#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"
#include "structs/moby.h"
#include "structs/enemy.h"
extern void camera_set_height(s32, f32, f32);
extern void camera_look_springs_h(s32, f32, f32);


/* localdecomp:start func_L01_003E42C0 */
#include "vu0.h"


typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ s16 timer;
    /* 0x14 */ s16 timer2;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 pad18[0x130 - 0x18];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 unk_134[0xDC];
    /* 0x210 */ u8 unk_210[0x10];
} Cam;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
} C20;

typedef struct {
    u8 pad_00[0x30];
    vu0_v4 unk_30;
    u8 pad_40[0x30];
    Cam *cam;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Obj;

extern CameraFollowParamsView camera_transform_us[];
extern s32 D_L01_001DF890_003E42C0[] __attribute__((section(".sdata")));
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern f32 camera_arm_drag_blends[] __attribute__((section(".sdata")));
extern s32 ball_touched_mobys_us[];
extern f32 D_L01_001DF6A8;
extern s32 D_L01_001DF6C4;
extern f32 D_L01_001DF6C8_003E42C0;
extern f32 D_L01_001DF6CC;
extern f32 D_L01_001DF6D0;
extern f32 D_L01_001DF6D4;
extern f32 D_L01_001DF6D8;
extern f32 D_L01_001DF6DC;
extern f32 D_L01_001DF6EC;
extern f32 D_L01_001DF6F0;
__asm__(".extern D_L01_001DF6A8, 4");
__asm__(".extern D_L01_001DF6C4, 4");
__asm__(".extern D_L01_001DF6C8_003E42C0, 4");
__asm__(".extern D_L01_001DF6CC, 4");
__asm__(".extern D_L01_001DF6D0, 4");
__asm__(".extern D_L01_001DF6D4, 4");
__asm__(".extern D_L01_001DF6D8, 4");
__asm__(".extern D_L01_001DF6DC, 4");
__asm__(".extern D_L01_001DF6EC, 4");
__asm__(".extern D_L01_001DF6F0, 4");
extern struct Hero hero_us;

extern s32 camera_volumes_update(s32 player);
extern void camera_set_distance(s32 player, s32 both, f32 distance, f32 gain);
extern void camera_set_height(s32 player, f32 height, f32 gain);
extern void camera_set_look_height(s32 idx, s32 flag, f32 a, f32 b);
extern void camera_follow_snap(s32 player, s32 a);
extern void camera_set_arm_drag(s32 player, s32 a);
extern void camera_look_springs_h(s32 player, f32 spring, f32 damping);
extern void camera_look_springs_v(s32 player, f32 spring, f32 damping);
extern void camera_no_push_back(s32 player);
extern void camera_look_blend_on(s32 player);
extern void camera_set_collision_mask(s32 player, s32 a);
extern void camera_set_arm_sweep(s32 player, f32 x, f32 y, f32 z);
extern void camera_steer_at(s32 player, void *direction, f32 speed, f32 a);
extern void camera_lock_on_turn(s32 player, void *direction, f32 speed, f32 a);
extern s32 ball_damage_us(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(s16 *count);
extern void vec_scale_us(void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern struct DamageRecord *moby_damage_record_us(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x230];
    /* 0x230 */ vu0_v4 unk_230;
} CameraFollowParamsData;

typedef struct {
    /* 0x000 */ u8 pad_00[0x454];
    /* 0x454 */ s32 unk_454;
} CameraFollowParamsEnt;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
} CameraFollowParamsS210;


static __inline__ u8 state_003E6120(struct Moby *m)
{
    return m->state;
}

/* Chooses the follow camera's targets for this frame from the hero's state and camera volumes:
   distance, height, look height, spring gains, stick locks and arm drag. It also turns the camera
   towards a lock-on moby, and notes whether a moby with a damage record is within 15 units of the
   hero. */
void camera_follow_params_us(Obj *a)
{
    s32 player = a->player;
    CameraFollowParamsView *ent = &camera_transform_us[player];
    CameraHeroData *st = &ent->ratchet;
    struct CameraFollowParamsRecord *cam = (struct CameraFollowParamsRecord *)a->cam;
    CameraFollowSettingsView *p60 = (CameraFollowSettingsView *)&cam->point;
    P210 *p210 = (P210 *)(cam->unk_210);
    P260 *p260 = (P260 *)(cam->unk_260);
    s32 flag = 0;
    s32 camvol;
    s32 i;
    f32 t;
    f32 v[4] __attribute__((aligned(16)));
    f32 sum;
    void *pos;
    s32 n;
    s32 k;
    CameraFollowParamsView *e;
    CameraFollowParamsView *e2;

    if (st->unk_12B == 2) {
        if (p260->unk_10 < 2) {
            camera_set_look_height(player, 0, D_L01_001DF6D4 * 0.75f, 0.005f);
            camera_set_distance(player, 1, D_L01_001DF6D8 * 0.75f, 0.003f);
            camera_set_height(player, D_L01_001DF6DC * 0.75f, 0.003f);
            if (((CameraFollowParamsEnt *)ent)->unk_454 < 2) {
                f32 t1, t2, t3;
                u8 *e1D0 = (u8 *)ent + 0x1D0;
                struct CameraFollowParamsRecord2 *c1 = a->cam;
                struct CameraFollowParamsRecord3 *dd = &c1->unk_180;
                u8 *c2;
                CameraFollowParamsS210 *s210;
                C20 *c20;
                t1 = D_L01_001DF6D8 * 0.75f;
                t2 = D_L01_001DF6DC * 0.75f;
                t3 = D_L01_001DF6D4 * 0.75f;
                dd->unk_2C = t1;
                dd->unk_30 = t2;
                p60->unk_D0 = t3;
                camera_follow_snap(player, 1);
                c2 = (u8 *)a->cam;
                vec_scale_us(v, e1D0, -dd->unk_30);
                c20 = (C20 *)(c2 + 0x20);
                s210 = c2 + 0x210;
                vec_add_ab(&cam->unk_B0, (u8 *)ent + 0x190, v);
                vec_sub_ab(&c1->unk_180, &a->unk_30, &cam->unk_B0);
                c1->unk_190 = c1->unk_180;
                vec_scale_us(v, e1D0, -p60->unk_D0);
                vec_add_ab(&cam->unk_A0, (u8 *)ent + 0x190, v);
                *(vu0_v4 *)&cam->unk_110 = *(vu0_v4 *)&cam->unk_A0;
                *(vu0_v4 *)&cam->unk_C0 = *(vu0_v4 *)&cam->point = *(vu0_v4 *)ent->ratchet.pos;
                *(vu0_v4 *)c2 = a->unk_30;
                ((CameraFollowParamsData *)c2)->unk_230 = a->unk_30;
                s210->unk_30 = 0;
                c20->unk_14 = 0.0f;
                c20->unk_04 = p60->unk_D0;
                c20->unk_08 = dd->unk_30;
                c20->unk_02 = 0;
                c20->unk_18 = c20->unk_14;
                c20->unk_10 = c20->unk_14;
                c20->unk_0C = c20->unk_14;
            }
        }
        camera_no_push_back(player);
        {
            Q210 *q = (Q210 *)(a->cam->unk_210);
            q->unk_3C = D_L01_001DF6F0 * 0.75f;
            q->unk_44 = D_L01_001DF6EC * 0.75f;
        }
    }
    camvol = camera_volumes_update(player);
    if (st->unk_100 == 0x81 || st->unk_100 == 0x7D || st->unk_100 == 0x7E || st->unk_100 == 0x7F || st->unk_100 == 0x50) {
        p210->unk_4E = 1;
    }
    if (st->unk_11C == 0 || p60->timer != 0) {
        t = p60->unk_110;
        if (t > 2.0f) {
            t = 2.0f;
        }
#ifdef VERSION_KR
        {
            f32 half = t * 0.5f;
            p60->unk_104 = (D_L01_001DF6A8 - 0.002f) * half + 0.002f;
        }
#else
        p60->unk_104 = (D_L01_001DF6A8 - 0.002f) * (t * 0.5f) + 0.002f;
#endif
        if (st->unk_11C != 0) {
            timer_tick_us(&p60->timer);
        } else {
            p60->timer = 15;
        }
    }
    if (st->unk_104 == 0x1E) {
        a->cam->unk_130 = 0.75f;
        camera_look_springs_v(player, 0.04f, 0.2f);
    }
    if (st->unk_FC == 0xD && st->unk_144 != 0) {
        f32 ang = angle_add_us(st->angle, DEG_TO_RAD(180.0f));
        v[0] = fast_cos_us(ang);
        v[1] = fast_sin_us(ang);
        v[2] = 0.0f;
        camera_steer_at(player, v, DEG_TO_RAD(12.0f), v[2]);
        camera_look_blend_on(player);
    }
    if (st->unk_104 == 0x11) {
        p60->unk_D0 = 0.25f;
        camera_set_height(player, 0.5f, 0.003f);
        D_L01_001DF890_003E42C0[player] = 0xB4;
    } else {
        camera_set_collision_mask(player, 0x14);
        D_L01_001DF890_003E42C0[player] = 0x94;
    }
    if (st->unk_104 == 5 && level_custom_gravity_us == 0) {
        CameraFollowSettingsView *q60;
        flag = 1;
        q60 = (CameraFollowSettingsView *)&((struct CameraFollowParamsRecord *) a->cam)->point;
        if (st->unk_12B == 1 && camvol == -1) {
            q60->unk_D0 = 0.25f;
            camera_set_height(player, 1.5f, 0.003f);
        } else {
            q60->unk_D0 = 0.25f;
            camera_set_height(player, 2.5f, 0.003f);
        }
    }
    if (st->unk_104 == 0x10) {
        p60->unk_D0 = 0.25f;
    }
    if (st->unk_12B == 1) {
        if (p260->unk_00 == 0 && camvol == -1) {
            camera_set_distance(player, 1, D_L01_001DF6CC, 0.003f);
            if (flag == 0) {
                p60->unk_D0 = D_L01_001DF6C8_003E42C0;
                camera_set_height(player, D_L01_001DF6D0, 0.003f);
            }
        }
        ((ObjCam *)a->cam)->unk_24C = 0.6f;
    }
    if (ent->fn400 != 0) {
        ent->fn400(player);
    }
    e = &camera_transform_us[player];
    if (e->unk_144.w144 != 0) {
        if (p260->unk_10 < 2) {
            if (state_003E6120(e->unk_144.w144) == 0xFE || state_003E6120(e->unk_144.w144) == 0xFD) {
                e->unk_144.w144 = 0;
            } else {
                if (__builtin_fabsf(st->unk_134->unk_100) >= 0.3f || __builtin_fabsf(st->unk_134->unk_104) >= 0.3f) {
                    e->unk_144.w148 = 0x280;
                }
                e2 = &camera_transform_us[player];
                if (e2->unk_144.w148 >= 0x191) {
                    timer_tick_us(&camera_transform_us[player].unk_144.w148);
                    if (e2->unk_144.w148 < 0x191) {
                        e2->unk_144.w148 = 0;
                    }
                } else {
                    e2->unk_144.w148 = e2->unk_144.w148 + 1;
                    if (e2->unk_144.w148 >= 0x191) {
                        e2->unk_144.w148 = 0x190;
                    }
#ifdef VERSION_KR
                    {
                        f32 part = (f32)e2->unk_144.w148 / 400.0f;
                        camera_lock_on_turn(player, e2->unk_144.w144 + 0x10, part * DEG_TO_RAD(90.0f), 0.0f);
                    }
#else
                    camera_lock_on_turn(player, e2->unk_144.w144 + 0x10, (f32)e2->unk_144.w148 / 400.0f * DEG_TO_RAD(90.0f), 0.0f);
#endif
                    camera_look_blend_on(player);
                    camera_look_springs_h(player, 0.03f, 0.2f);
                }
            }
        }
    }
    if (hero_us.lockon_target != 0) {
        if ((s8)(((u8 *)hero_us.lockon_target))[0x20] >= 0) {
            e = &camera_transform_us[player];
            e->unk_144.w148 = e->unk_144.w148 + 1;
            if (e->unk_144.w148 >= 0x191) {
                e->unk_144.w148 = 0x190;
            }
#ifdef VERSION_KR
            {
                f32 part = (f32)e->unk_144.w148 / 400.0f;
                camera_lock_on_turn(player, ((u8 *)hero_us.lockon_target) + 0x10, part * DEG_TO_RAD(90.0f), 0.0f);
            }
#else
            camera_lock_on_turn(player, ((u8 *)hero_us.lockon_target) + 0x10, (f32)e->unk_144.w148 / 400.0f * DEG_TO_RAD(90.0f), 0.0f);
#endif
            camera_look_blend_on(player);
            camera_look_springs_h(player, 0.03f, 0.2f);
        }
    }
    e = &camera_transform_us[player];
    if (e->unk_144.w144 == 0 && hero_us.lockon_target == 0) {
        e->unk_144.w148 = 0;
    }
    if (st->unk_100 == 0x86) {
        camera_look_blend_on(player);
        camera_look_springs_h(player, 1.0f, 1.0f);
        camera_look_springs_v(player, 0.06f, 0.2f);
        camera_no_push_back(player);
    }
    if (st->unk_100 == 0x80) {
        camera_look_springs_h(player, 0.04f, 0.2f);
        camera_steer_at(player, st->unk_F0 + 0xC0, DEG_TO_RAD(45.0f), DEG_TO_RAD(1.0f));
        camera_set_distance(player, 0, 3.0f, 0.003f);
        camera_set_arm_sweep(player, -1.0f, -1.0f, 0.18f);
        camera_no_push_back(player);
    }
    if (p260->unk_10 < 2 && st->unk_100 != 0x86 && st->unk_100 != 0x80 &&
        (st->unk_100 == 0x83 || st->unk_100 == 0x87 || st->unk_126 != 0) && (st->unk_134->unk_1A0 & 3) != 0) {
        camera_set_arm_drag(player, 0);
        pos = st->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.04f, 0.2f);
        {
            Cam *c = a->cam;
            c->unk_16 = 0;
            c->timer = 0;
            c->timer2 = 0;
        }
    } else if (st->unk_104 == 0x25) {
        camera_set_arm_drag(player, 0);
        pos = st->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.005f, 0.025f);
        {
            Cam *c = a->cam;
            c->unk_16 = 0;
            c->timer = 0;
            c->timer2 = 0;
        }
    } else {
        pos = st->pos;
        if (D_L01_001DF6C4 != 0) {
            Cam *c = a->cam;
            f32 t;
            sum = 0.0f;
            for (i = 0; i < 4; i++) {
                v[i] = angle_between_us(ent->unk_108[i + 1], ent->unk_108[i + 2]);
                sum += v[i];
            }
            sum *= 0.25f;
            t = sum * 5.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            t = 1.0f - t;
            if (t < 0.3f) {
                c->timer = 0x20;
            }
            if (c->timer != 0) {
                if (timer_tick_short_us(&c->timer)) {
                    c->timer2 = 0x2d;
                }
                camera_look_blend_on(player);
                c->unk_16 = c->unk_16 + 1;
                if (c->unk_16 >= 0x1f) {
                    c->unk_16 = 0x1e;
                }
                camera_look_springs_h(player, (f32)c->unk_16 / 30.0f * (0.04f - 0.015f) + 0.015f, 0.2f);
                camera_arm_drag_blends[player] = 0.0f;
            } else if (c->timer2 != 0) {
                timer_tick_short_us(&c->timer2);
                camera_arm_drag_blends[player] = (f32)c->timer2 / 45.0f * BY_VERSION(-0.85f, -0.7f, -0.85f) + BY_VERSION(0.85f, 0.7f, 0.85f);
                c->unk_16 = 0;
            } else {
                c->unk_16 = 0;
                camera_arm_drag_blends[player] = BY_VERSION(0.85f, 0.7f, 0.85f);
            }
        }
    }
    p260->unk_10 = 0;
    n = ball_damage_us(pos, 15.0f, 1, st->unk_F0, 0);
    if (n > 0) {
        for (k = 0; k < n; k++) {
            struct DamageRecord *o = moby_damage_record_us(ball_touched_mobys_us[k]);
            if (o != 0 && (f32)o->steers_camera != 0.0f) {
                p260->unk_10 = 1;
                break;
            }
        }
    }
}
/* localdecomp:end func_L01_003E42C0 */
