#include "common.h"
#include "vu0.h"

typedef struct LaunchState_0042CC70 {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ f32 horizontal_speed;
    /* 0x1C */ f32 vertical_speed;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ s32 flags;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ s16 lifetime;
    /* 0x2E */ u8 pad2E[0x0E];
    /* 0x3C */ u8 active;
    /* 0x3D */ u8 pad3D;
    /* 0x3E */ s16 phase;
    /* 0x40 */ f32 target_yaw;
    /* 0x44 */ s32 turn_rate;
} LaunchState_0042CC70;

/* localdecomp:start func_L08_0042CC70 */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_00382348(u8 *);
extern void func_L01_00444F38(u8 *, s32, s32, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Starts a moby flying through the air: sets its velocity from the launch angle and the stored
   horizontal and vertical speeds, resets the launch phase and starts the animation. A moby with
   no health left also loses its collision. */
void func_L08_0042CC70(u8 *moby, LaunchState_0042CC70 *launch, s32 animation, s32 ticks, s32 keyframe, f32 angle)
{
    s32 damage_record;
    s32 active;
    launch->velocity[0] = func_0038D098(angle) * launch->horizontal_speed;
    launch->velocity[1] = func_0038D0B0(angle) * launch->horizontal_speed;
    launch->velocity[2] = launch->vertical_speed;
    launch->velocity[3] = 1.0f;
    {
        f32 heading = func_0038DAB8(angle, 3.1415927f);
        s16 lifetime = 250;
        active = 1;
        launch->turn_rate = 0;
        launch->phase = 0;
        launch->target_yaw = heading;
        launch->lifetime = lifetime;
        launch->active = active;
    }
    damage_record = func_00382348(moby);
    if (damage_record && *(f32 *)damage_record == 0.0f) {
        launch->flags |= 0x20;
        *(s32 *)(moby + 0x98) = 0;
    }
    if (launch->flags & 2)
        func_L01_00444F38(moby, animation, keyframe, ticks, active);
    else
        func_003C3A10(moby, animation, keyframe, ticks);
}
/* localdecomp:end func_L08_0042CC70 */

/* localdecomp:start func_L08_0042CDA8 */
typedef struct { u8 p0[0x18]; s32 w18; s32 w1C; vu0_v4 v20; vu0_v4 v30; vu0_v4 v40; } G_42CDA8;
extern G_42CDA8 D_L08_001E8A80;
extern u8 *D_L08_001ECB00[];
extern void func_L01_00449088(void *, void *, s32);
extern void func_L01_0044A030(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_L01_00449BA8(void *, void *, s32, s32, s32, s32);
extern void func_L01_004495F0(void *, void *, s32);
extern f32 func_0038CED8(void *);
extern f32 func_0038CEA8(void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_0038CFB8(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_003D5630(void);
extern void func_L01_003016B0(void *, s32, f32, f32);
extern f32 func_L01_004463D0(void *);
extern f32 func_L01_004395E0(void *);
extern s32 func_L01_004461B8(f32 *, f32 *, f32, f32, f32);
extern void func_L01_004455E8(void *, void *, f32, f32, f32, f32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_003C4B50(void *);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);

/* Steps a launched moby by one frame: gravity, drag, water splash, animation timing, turning,
   damage to what it hits and bouncing off the world. Returns flags: 1 landed, 2 touched the
   world, 0x40 animation flag set, 0x100 out of bounds. */
s32 func_L08_0042CDA8(u8 *moby, u8 *launch) {
    s32 flags = 0;
    vu0_v4 old_center, v20, v30, v40, normal, correction;
    f32 ground_speed, speed, fall_time, t78;
    f32 ground_z;
    f32 ahead_z;
    f32 frames_left, radius_scale;
    f32 impact;
    f32 tmp;
    f32 sub;
    s32 hit_count;
    vu0_v4 *line_hit, *pushed_center;

    *(f32 *)(launch + 8) -= *(f32 *)(launch + 0x10);
    if (launch[0x2E] == 1 && launch[0x2F] != 0) func_L01_00449088(moby, launch, launch[0x2F]);
    if (launch[0x2E] == 2 && launch[0x2F] != 0) func_L01_0044A030(moby, launch, launch[0x2F], 0x4F804020, 10, 16, 94, 0, 0, 1.2f);
    if (launch[0x2E] == 3 && launch[0x2F] != 0) func_L01_00449BA8(moby, launch, launch[0x2F], 0x4F804020, 2, 3);
    if (launch[0x2E] == 4 && launch[0x2F] != 0) func_L01_004495F0(moby, launch, launch[0x2F]);
    ground_speed = func_0038CED8(launch);
    {
        f32 ka = *(s16 *)(launch + 0x3E) == 2 ? 0.0f : *(f32 *)(launch + 0x4C);
        f32 kb = *(f32 *)(launch + 0x14);
        func_003C4138(&ground_speed, ka, kb);
    }
    func_0038CFB8(launch, launch, ground_speed);
    if (*(f32 *)(launch + 0x1C) < *(f32 *)(launch + 8)) *(f32 *)(launch + 8) = *(f32 *)(launch + 0x1C);
    v20 = *(vu0_v4 *)(moby + 0x10);
    v20.z += *(f32 *)(launch + 0x28);
    ground_z = func_003C3D30(&v20, 0, 0, 0.5f);
    if (func_003D5630() == 0) {
        if (*(f32 *)(launch + 0x5C) == 0.0f && ground_z <= v20.z && v20.z + *(f32 *)(launch + 8) < ground_z) {
            *(f32 *)(launch + 0x5C) = 1.0f;
            v20.z = ground_z;
            func_L01_003016B0(&v20, 3, 3.0f, 1.025f);
        }
        ground_z = func_L01_004463D0(moby + 0x10);
    } else {
        if (!(*(u32 *)(launch + 0x24) & 0x10) && *(s16 *)(launch + 0x3E) != 2) goto after;
        vec_add_ab(&v30, moby + 0x10, launch);
        ahead_z = func_L01_004463D0(&v30);
        if (ahead_z < ground_z - 0.25f) func_0038CFB8(launch, launch, 0.0f);
    }
after:
    if (*(f32 *)(launch + 0x5C) != 0.0f) {
        if (*(f32 *)(launch + 0x5C) < 4.0f) func_0038CE20(launch, launch, 0.7f);
        if (*(f32 *)(launch + 0x5C) < 7.0f) {
            *(f32 *)(launch + 0x5C) += 1.0f;
            *(f32 *)(launch + 0x10) *= 0.75f;
        }
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10) || *(f32 *)(moby + 0x14) < 2.0f ||
        1021.0f < *(f32 *)(moby + 0x14) || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        flags = 0x100;
    }
    if (*(f32 *)(launch + 0x54) != -1.0f && *(f32 *)(launch + 0x50) != -1.0f) {
        switch (*(s16 *)(launch + 0x3E)) {
        case 0:
            frames_left = fabs_asm(*(f32 *)(launch + 8) / *(f32 *)(launch + 0x10));
            if (2.0f < frames_left) {
                f32 q = (*(f32 *)(launch + 0x50) - func_L01_004395E0(moby)) / frames_left;
                if (0.0f < q) func_003C4138((f32 *)(moby + 0x48), q, 0.120000005f);
            }
            break;
        case 1:
            if (*(f32 *)(launch + 0x54) <= func_L01_004395E0(moby)) {
                *(s32 *)(moby + 0x48) = 0;
            } else {
                f32 a = *(f32 *)(launch + 0x10) * -0.5f;
                f32 q;
                frames_left = 60.0f;
                if (func_L01_004461B8(&fall_time, &t78, a, *(f32 *)(launch + 8) - a, *(f32 *)(moby + 0x18) - ground_z) > 0) {
                    if (0.0f < fall_time && fall_time < frames_left) frames_left = fall_time;
                }
                if (frames_left < 0.0001f) frames_left = 0.0001f;
                q = (*(f32 *)(launch + 0x54) - func_L01_004395E0(moby)) / frames_left;
                if (q > 2.0f) q = 2.0f;
                else if (q < 0.0f) q = 0.0f;
                func_003C4138((f32 *)(moby + 0x48), q, 0.120000005f);
            }
            break;
        case 2:
            *(f32 *)(moby + 0x48) = 1.0f;
            break;
        }
    }
    if (moby[0x60] & 2) flags |= 0x40;
    if (!(*(u32 *)(launch + 0x24) & 4)) {
        func_L01_004455E8(moby, launch + 0x44, *(f32 *)(launch + 0x40), 0.02f, 0.3f, *(f32 *)(launch + 0x48));
    }
    old_center = *(vu0_v4 *)(moby + 0x10);
    old_center.z += *(f32 *)(launch + 0x28);
    vec_add_ab(moby + 0x10, moby + 0x10, launch);
    v30 = *(vu0_v4 *)(moby + 0x10);
    v30.z += *(f32 *)(launch + 0x28);
    vec_add_ab(&v40, &v30, launch);
    hit_count = func_003D4D00(&v40, 0x10, moby, 0, (f32)*(s32 *)(launch + 0x20) * 0.0010742188f);
    if (hit_count > 0) {
        u8 **hit_list = D_L08_001ECB00;
        s32 i = hit_count;
        do {
            if (func_003C4B50(*hit_list) != 0) func_L01_00446A70(*hit_list, moby, 0x10000, moby + 0x10, launch, 1.0f);
            i--;
            hit_list++;
        } while (i != 0);
    }
    radius_scale = 0.0009765625f;
    if (func_0038CEA8(launch) > (f32)*(s32 *)(launch + 0x20) * radius_scale) {
        func_003D3CB0(&old_center, &v30, 0x24, moby, 0);
        line_hit = &D_L08_001E8A80.v20;
        v30 = *line_hit;
    }
    if (func_L01_003FB640(&v30, 0x24, moby, (f32)*(s32 *)(launch + 0x20) * radius_scale) != 0) {
        pushed_center = &D_L08_001E8A80.v30;
        *(vu0_v4 *)(moby + 0x10) = *pushed_center;
        flags |= 2;
        sub = *(f32 *)(launch + 0x28);
        tmp = *(f32 *)(moby + 0x18) - sub;
        *(f32 *)(moby + 0x18) = tmp;
        func_0038CF68(&normal, pushed_center + 1, 1.0f);
        if (0.707f <= normal.z) {
            impact = func_0038CE68(launch, &normal);
            if (impact < 0.0f) {
                if (D_L08_001E8A80.w18 == 0 || D_L08_001E8A80.w1C > 0) {
                    flags |= 1;
                    *(s16 *)(launch + 0x3E) = 2;
                }
                func_0038CF68(&correction, &normal, impact);
                vec_sub_ab(launch, launch, &correction);
                if (*(s16 *)(launch + 0x3E) == 2) {
                    speed = func_0038CEA8(launch);
                    func_003C4138(&speed, 0.0f, *(f32 *)(launch + 0x10));
                    func_0038CF68(launch, launch, speed);
                }
            }
        } else {
            tmp = func_0038CE68(launch, &normal);
            if (tmp < 0.0f) {
                func_0038CF68(&correction, &normal, tmp * -(*(f32 *)(launch + 0x30) + 1.0f));
                vec_add_ab(launch, launch, &correction);
            }
        }
    }
    if (*(s16 *)(launch + 0x3E) == 0 && *(f32 *)(launch + 8) < 0.0f) *(s16 *)(launch + 0x3E) = 1;
    return flags;
}
/* localdecomp:end func_L08_0042CDA8 */
