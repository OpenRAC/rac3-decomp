#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"


extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
#include "structs/effects_types.h"
extern f32 vec_length_xy_us(HeroFacingVector *);
extern void set_vector_length_xy_us(f32 *, f32 *, f32);
extern f32 fast_atan2_us(f32, f32);


/* localdecomp:start func_L01_0050DB78 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 collision_flags;
} HeroPlatformCarryObj;


static __inline__ u8 *hero_00511B50(void)
{
    return (u8 *)&hero_us;
}

/* Carries the hero with the moving platform he stands on or last left: adds its move this frame
   to his velocity and its turn to his yaw, pinning him in the platform's frame while he stands
   still. Off the platform the last carry dies away. */
void hero_platform_carry_us(void)
{
    extern u8 *moby_moving_collision_us();
    extern f32 vec_length_us(void *);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_sub_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 approach_float_us(f32 *, f32, f32);
    extern void set_vector_length_xy_us(f32 *, f32 *, f32);
    extern s32 moby_carry_pose(void *, void *, void *, void *, void *, void *);
    extern s32 moby_pin_set(void *, void *, void *, void *, void *, void *);
    extern s32 moby_pin_apply(void *, void *, void *, void *, void *, void *);
    GatlingVec4 t0, t10, t20, t30, t40, t50, t60, t70, t80, t90, tA0;
    f32 b0, b4;
    HeroPlatformCarryObj *obj;
    s32 mode = 0;
    s32 check = 0;
    f32 dist = 0.0f;
    f32 old98 = ((struct Hero *)hero_00511B50())->rot.z;

    if (((struct Hero *)hero_00511B50())->state_type == 0 || ((struct Hero *)hero_00511B50())->state_type == 12) {
        check = ((struct Hero *)hero_00511B50())->state != 0x68;
    }
    if (((struct Hero *)hero_00511B50())->state_type == 4) {
        if (hero_00511B50()[0x46C] != 0) {
            check = 1;
        }
    }
    if (((struct Hero *)hero_00511B50())->air_frames == 0) {
        if (((struct Hero *)hero_00511B50())->ground_moby != 0) {
            mode = 1;
            if (((struct Hero *)hero_00511B50())->platform != ((struct Hero *)hero_00511B50())->ground_moby) {
                ((CarryPinFlags *)(hero_00511B50() + 0x3C4))->unk_00 = 0;
            }
            ((struct Hero *)hero_00511B50())->platform = ((struct Hero *)hero_00511B50())->ground_moby;
        } else {
            ((struct Hero *)hero_00511B50())->platform = 0;
            ((struct Hero *)hero_00511B50())->platform_flags &= ~1;
            ((struct Hero *)hero_00511B50())->platform_flags &= ~2;
        }
    } else if (((struct Hero *)hero_00511B50())->state == 0x1B && ((struct Hero *)hero_00511B50())->ledge_moby != 0) {
        ((struct Hero *)hero_00511B50())->platform = ((struct Hero *)hero_00511B50())->ledge_moby;
        mode = 1;
    } else if (((struct Hero *)hero_00511B50())->state_type == 3 && ((struct Hero *)hero_00511B50())->ledge_moby != 0) {
        ((struct Hero *)hero_00511B50())->platform = ((struct Hero *)hero_00511B50())->ledge_moby;
        mode = 1;
    } else if (((struct Hero *)hero_00511B50())->platform != 0) {
        dist = (f32)((struct Hero *)hero_00511B50())->air_frames;
        mode = 1;
        if (((struct Hero *)hero_00511B50())->state_type == 4) {
            if (((struct Hero *)hero_00511B50())->state_timer >= ((struct Hero *)hero_00511B50())->jump_push_frames - 1) {
                if (dist < 2.0f) {
                    dist = 2.0f;
                }
            }
        }
    } else {
        ((struct Hero *)hero_00511B50())->platform = 0;
        ((struct Hero *)hero_00511B50())->platform_flags &= ~1;
        ((struct Hero *)hero_00511B50())->platform_flags &= ~2;
    }

    if (mode == 0) {
        return;
    }
    obj = moby_moving_collision_us(((struct Hero *)hero_00511B50())->platform);
    if (obj == 0) {
        return;
    }

    if ((check && vec_length_us(hero_00511B50() + 0x160) == 0.0f && ((struct Hero *)hero_00511B50())->air_frames == 0 && ((struct Hero *)hero_00511B50())->unk_216 == 0)
        || ((struct Hero *)hero_00511B50())->state_type == 3) {
        if ((hero_00511B50()[0x3C4] ^ 1) & 1) {
            if (((struct Hero *)hero_00511B50())->state_type == 3) {
                f32 pi;

                t20.q = *(vu0_q *)&((struct Hero *)hero_00511B50())->ledge_hang;
                pi = 3.1415925f;
                t20.f[0] += fast_cos_us(angle_add_us(((struct Hero *)hero_00511B50())->ledge_wall_yaw, pi)) * ((struct Hero *)hero_00511B50())->radius;
                t20.f[1] += fast_sin_us(angle_add_us(((struct Hero *)hero_00511B50())->ledge_wall_yaw, pi)) * ((struct Hero *)hero_00511B50())->radius;
                if (hero_00511B50()[0x25E4] == 0) {
                    t20.f[2] -= -1.43f;
                } else {
                    t20.f[2] -= -2.5f;
                }
                moby_carry_pose(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x500, hero_00511B50() + 0x90, &t30, &t40);
                moby_carry_pose(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, &t20, hero_00511B50() + 0x90, &t20, &t40);
                moby_pin_set(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x500, hero_00511B50() + 0x90, hero_00511B50() + 0x370, &t40);
                moby_pin_set(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, &t20, hero_00511B50() + 0x90, hero_00511B50() + 0x390, &t40);
            } else if (obj->collision_flags & 4) {
                moby_pin_set(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x80, hero_00511B50() + 0x90, hero_00511B50() + 0x370, &t20);
            } else {
                moby_carry_pose(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t30, &t40);
                moby_pin_set(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, &t30, &t40, hero_00511B50() + 0x370, &t20);
            }
            ((struct Hero *)hero_00511B50())->platform_flags |= 1;
        }
    } else {
        ((struct Hero *)hero_00511B50())->platform_flags &= ~1;
    }

    if (check && ((struct Hero *)hero_00511B50())->yaw_rate == 0.0f && ((struct Hero *)hero_00511B50())->air_frames == 0) {
        if (!(((struct Hero *)hero_00511B50())->platform_flags & 2)) {
            moby_pin_set(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t20, hero_00511B50() + 0x380);
            ((struct Hero *)hero_00511B50())->platform_flags |= 2;
        }
    } else {
        ((struct Hero *)hero_00511B50())->platform_flags &= ~2;
    }

    if (((struct Hero *)hero_00511B50())->platform_flags & 3) {
        mode = 2;
    }
    qzero(&t20);
    qzero(&t30);
    if (dist != 0.0f) {
        s32 fl;
        f32 len = vec_length_xy_us((void *)(hero_00511B50() + 0x3B0));

        fl = obj->collision_flags;
        b0 = ((struct Hero *)hero_00511B50())->platform_last_carry.z;
        b4 = len;
        if (!(fl & 2)) {
            f32 k = 2.0f;

            if (fl & 0x10) {
                k = 20.0f;
            }
            if (hero_00511B50()[0x25E4] == 5) {
                if (k < 23.0f) {
                    k = 23.0f;
                }
            }
            k *= 0.000277777785f;
            approach_float_us(&b0, 0.0f, dist * 0.0069444445f);
            approach_float_us(&b4, 0.0f, k * dist);
            if (hero_00511B50()[0x25E4] == 5 && ((struct Hero *)hero_00511B50())->state_type == 4) {
                if (b0 < 0.0f) {
                    b0 = 0.0f;
                }
            }
            set_vector_length_xy_us(t20.f, &hero_us.platform_last_carry.x, b4);
            t20.f[2] = b0;
        } else if (((struct Hero *)hero_00511B50())->platform != 0) {
            moby_carry_pose(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t0, &t10);
            if (((struct Hero *)hero_00511B50())->unk_226 == 0) {
                *(vu0_q *)&((struct Hero *)hero_00511B50())->rot = t10.q;
            }
            vec_sub_ab(&t20, &t0, &hero_us.pos);
            *(vu0_q *)&((struct Hero *)hero_00511B50())->platform_last_carry = t20.q;
        } else {
            t20.q = *(vu0_q *)&((struct Hero *)hero_00511B50())->platform_last_carry;
        }
        t30.q = t20.q;
    } else if (mode == 1) {
        moby_carry_pose(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t0, &t10);
        if (((struct Hero *)hero_00511B50())->unk_226 == 0) {
            *(vu0_q *)&((struct Hero *)hero_00511B50())->rot = t10.q;
        }
        vec_sub_ab(&t20, &t0, &hero_us.pos);
        *(vu0_q *)&((struct Hero *)hero_00511B50())->platform_last_carry = t20.q;
    } else if (mode == 2) {
        moby_carry_pose(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t40, &t50);
        moby_pin_apply(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x370, hero_00511B50() + 0x380, &t60, &t70);
        moby_pin_apply(((struct Hero *)hero_00511B50())->body_moby, ((struct Hero *)hero_00511B50())->platform, hero_00511B50() + 0x390, hero_00511B50() + 0x380, &t80, &t90);
        if (((struct Hero *)hero_00511B50())->unk_226 == 0) {
            s32 s = ((struct Hero *)hero_00511B50())->state;

            if ((s == 1 || s == 0x1D) && hero_00511B50()[0x25E5] != 0) {
                ((struct Hero *)hero_00511B50())->rot.z = t50.f[2];
            } else if (((struct Hero *)hero_00511B50())->platform_flags & 2) {
                ((struct Hero *)hero_00511B50())->rot.z = t70.f[2];
            } else {
                ((struct Hero *)hero_00511B50())->rot.z = t50.f[2];
            }
        }
        if (((struct Hero *)hero_00511B50())->platform_flags & 1) {
            if (((struct Hero *)hero_00511B50())->state_type == 3) {
                tA0.f[0] = fast_cos_us(((struct Hero *)hero_00511B50())->ledge_wall_yaw) * 0.45f;
                tA0.f[1] = fast_sin_us(((struct Hero *)hero_00511B50())->ledge_wall_yaw) * 0.45f;
                tA0.f[2] = 0.0f;
                vec_add_ab(&tA0, &tA0, &t80);
                if (hero_00511B50()[0x25E4] == 0) {
                    tA0.f[2] += -1.43f;
                } else {
                    tA0.f[2] += -2.5f;
                }
                vec_sub_ab(&t20, &t40, &hero_us.pos);
                *(vu0_q *)&hero_us.ledge_hang = tA0.q;
                hero_us.ledge_wall_yaw = fast_atan2_us(t60.f[0] - t80.f[0], t60.f[1] - t80.f[1]);
            } else {
                f32 len;

                vec_sub_ab(&t20, &t60, &hero_us.pos);
                len = vec_length_us(&t20);
                if (len < 0.0001f) {
                    *(vu0_q *)&((struct Hero *)hero_00511B50())->pos = t60.q;
                    qzero(&t20);
                } else if (2.0f < len) {
                    ((struct Hero *)hero_00511B50())->platform_flags &= ~2;
                    ((struct Hero *)hero_00511B50())->platform_flags &= ~1;
                    qzero(&t20);
                }
                vec_add_ba(&hero_us.ledge_hang, &hero_us.ledge_hang, &t20);
                vec_sub_ab(&tA0, &t20, &hero_us.carried);
                if (0.1f < vec_length_us(&tA0)) {
                    ((struct Hero *)hero_00511B50())->platform_flags &= ~1;
                }
            }
        } else {
            vec_sub_ba(&t20, &t40, &hero_us.pos);
            t30.q = t20.q;
        }
        *(vu0_q *)&hero_us.platform_last_carry = t20.q;
    }
    vec_add_ba(&hero_us.carry_accum, &hero_us.carry_accum, &t20);
    ((struct Hero *)hero_00511B50())->carry_accum.w = angle_sub_us(((struct Hero *)hero_00511B50())->rot.z, old98);
}
/* localdecomp:end func_L01_0050DB78 */
