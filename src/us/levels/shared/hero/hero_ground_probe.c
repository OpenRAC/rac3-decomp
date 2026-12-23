#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004EF840 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"

#include "vu0.h"
typedef struct { f32 v[4]; } Vec4_3A8;
typedef struct { u8 p0[0x1C]; s32 count; u8 p20[0x20]; vu0_v4 normal; } Hit_3A8;
extern Hit_3A8 D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA80");
extern u8 hero_intended_velocity_us[];
extern s32 D_L01_001EAA1C[];
typedef struct {
    u8 p0[0xF0]; vu0_v4 velocity;
    u8 p100[0x290 - 0x100]; s32 ground;
    u8 p294[0x25C0 - 0x294]; void *moby;
} Hero_004EF3A8;
extern Hero_004EF3A8 hero_us;
#include "vu0.h"
extern s32 level_custom_gravity_us;
extern vu0_q hero_position_us[];
extern u8 hero_gravity_down_us[];
extern s32 hero_moby[];
extern void func_00388830(void *, void *, f32);
extern void func_L01_0044A850(void *, void *);


/* localdecomp:start func_L01_004EBA68 */
typedef struct {
    u8 p0[0x18]; u8 *moby;
    s32 count;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 normal;
} CollisionHit;
typedef struct {
    u8 p0[0x80]; vu0_v4 v80;
    u8 p90[0xB0 - 0x90]; vu0_v4 vB0;
    u8 pC0[0x284 - 0xC0]; f32 f284;
    u8 p288[0x2C0 - 0x288]; vu0_v4 v2C0;
    vu0_v4 v2D0;
    vu0_v4 v2E0;
    vu0_v4 v2F0;
    vu0_v4 v300;
    vu0_v4 v310;
    f32 f320[2];
    f32 f328[2];
    f32 f330[2];
    f32 f338, f33C, f340, f344, f348, f34C, f350, f354;
    s32 f358;
    u8 *f35C;
    s32 f360;
    u8 p364[0x36A - 0x364]; s16 h36A, h36C, h36E;
    u8 p370[0x46C - 0x370]; u8 b46C;
    u8 p46D[0xBF0 - 0x46D]; u8 *fBF0;
    u8 pBF4[0x1470 - 0xBF4]; s16 h1470;
    u8 p1472[0x147F - 0x1472]; u8 b147F;
    u8 p1480[0x1B70 - 0x1480]; s32 f1B70;
    u8 p1B74[0x25C0 - 0x1B74]; void *moby;
    s32 state;
    u8 p25C8[4]; s32 stype;
    u8 p25D0[0x25F4 - 0x25D0]; u8 b25F4;
} Hero;
extern s32 level_current_us;
static __inline__ void vec_sub_ba_004EF840(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %3\n\tlqc2 %0, %2\n\tvsub.xyz %0, %0, %1"
            : "=&j"(qa), "=&j"(qb)
            : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qa));
}
void hero_ground_probe_us(void) {
    extern s32 hero_hand_blocks_firing(void);
    extern void func_L01_004EB918_004EBA68(vu0_v4 *, vu0_v4 *, s32, f32, f32);
    extern s32 func_003CE740(void *, void *, s32, void *, void *);
    extern s32 coll_hit_footstep_set(void);
    extern s32 func_003D00C0(void);
    extern f32 func_003BE988(void *, void *);
    extern s32 func_003BF5E0(void *);
    extern void *func_0037E0B8(void *);
    extern void *func_003BF7E8(void *);
    extern f32 gravity_height_at(void *);
    extern f32 func_003887C8(void *, void *);
    extern void func_0012FE98(void *, void *);
    extern f32 hero_frame_angle_from_up(void *);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00388730(void *, void *);
    extern s32 hero_was_in_state_within(s32, s32);
    extern void func_003BEBF8(f32 *, f32, f32);
    extern void func_003886E8(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern void hero_local_tilt_angles(vu0_v4 *, f32 *);
    extern void hero_point_in_front(void *, f32, f32, f32, s32);
    vu0_v4 low, high, tmp20, probeA, probeB, ang50, norm60;
    f32 height;
    ((Hero *)&hero_us)->h36E++;
    ((Hero *)&hero_us)->h36C++;
    qzero(&((Hero *)&hero_us)->v2F0);
    ((Hero *)&hero_us)->v2C0.x = 0.0f;
    ((Hero *)&hero_us)->v2C0.y = 0.0f;
    ((Hero *)&hero_us)->v2C0.z = 1.0f;
    ((Hero *)&hero_us)->f340 = 0.0f;
    ((Hero *)&hero_us)->f338 = 0.0f;
    ((Hero *)&hero_us)->f33C = 32.0f;
    ((Hero *)&hero_us)->h36A = 0;
    ((Hero *)&hero_us)->f35C = 0;
    if (((Hero *)&hero_us)->f358 != 0)
        ((Hero *)&hero_us)->f358++;
    height = ((Hero *)&hero_us)->f284 * 2.2f;
    if (((Hero *)&hero_us)->stype == 2)
        height = ((Hero *)&hero_us)->f284 * 2.9f;
    if (hero_hand_blocks_firing()) height = 0.0f;
    func_L01_004EB918_004EBA68(&high, &low, 1, height, -48.0f);
    if (func_003CE740(&high, &low, 2, ((Hero *)&hero_us)->moby, 0)) {
        ((Hero *)&hero_us)->b147F = coll_hit_footstep_set();
        if (((CollisionHit *)D_L01_001EAA00_3A8)->moby != 0) {
            ((Hero *)&hero_us)->b147F = 0;
            if (level_current_us == 2) {
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x18C6)
                    ((Hero *)&hero_us)->b147F = 2;
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x18AF)
                    ((Hero *)&hero_us)->b147F = 2;
            }
            if (level_current_us == 5) {
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1607)
                    ((Hero *)&hero_us)->b147F = 2;
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1681)
                    ((Hero *)&hero_us)->b147F = 2;
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x15F7)
                    ((Hero *)&hero_us)->b147F = 2;
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x16BB)
                    ((Hero *)&hero_us)->b147F = 3;
            }
            if (level_current_us == 8) {
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1A44)
                    ((Hero *)&hero_us)->b147F = 2;
            }
            if (level_current_us == 10) {
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1645)
                    ((Hero *)&hero_us)->b147F = 3;
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x162E)
                    ((Hero *)&hero_us)->b147F = 1;
            }
            if (level_current_us == 21) {
                if (*(s16 *)(((CollisionHit *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1BA9)
                    ((Hero *)&hero_us)->b147F = 3;
            }
        }
        ((Hero *)&hero_us)->h1470 = func_003D00C0();
        if (((Hero *)&hero_us)->h1470 == 0) {
            ((Hero *)&hero_us)->f350 = func_003BE988(&((CollisionHit *)D_L01_001EAA00_3A8)->pos, &((Hero *)&hero_us)->v2D0);
            if (((Hero *)&hero_us)->v80.z < ((Hero *)&hero_us)->f350 && ((Hero *)&hero_us)->f358 <= 0)
                ((Hero *)&hero_us)->f358 = 1;
            if (!func_003CE740(&high, &low, 0x24, ((Hero *)&hero_us)->moby, 0))
                goto after_hit;
            ((Hero *)&hero_us)->b147F = coll_hit_footstep_set();
        }
        if (((Hero *)&hero_us)->h1470 == 13) {
            ((Hero *)&hero_us)->f350 = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z;
            high.z = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z - 0.01f;
            if (!func_003CE740(&high, &low, 4, ((Hero *)&hero_us)->moby, 0))
                goto after_hit;
        }
        if (((Hero *)&hero_us)->h1470 == 3) {
            ((Hero *)&hero_us)->f354 = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z;
            high.z = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z - 0.01f;
            if (!func_003CE740(&high, &low, 4, ((Hero *)&hero_us)->moby, 0))
                goto after_hit;
        }
        if (((Hero *)&hero_us)->h1470 == 11) {
            ((Hero *)&hero_us)->f354 = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z;
            goto after_hit;
        }
        if (((Hero *)&hero_us)->h1470 == 1) {
            if (((Hero *)&hero_us)->state == 126 || ((Hero *)&hero_us)->state == 127)
                goto after_hit;
        }
        if (((CollisionHit *)D_L01_001EAA00_3A8)->moby != 0) {
            void *p;
            if (func_003BF5E0(((CollisionHit *)D_L01_001EAA00_3A8)->moby))
                ((Hero *)&hero_us)->h36A = 1;
            p = func_0037E0B8(((CollisionHit *)D_L01_001EAA00_3A8)->moby);
            if (p != 0 && (*(u16 *)((u8 *)p + 0x1E) & 8))
                ((Hero *)&hero_us)->h36A = 1;
            p = func_003BF7E8(((CollisionHit *)D_L01_001EAA00_3A8)->moby);
            if (p != 0 && (*(u32 *)((u8 *)p + 0x3C) & 8))
                ((Hero *)&hero_us)->h36A = 1;
        }
        if (((CollisionHit *)D_L01_001EAA00_3A8)->count > 0) {
            *(vu0_q *)&((Hero *)&hero_us)->v2F0 = *(vu0_q *)&((CollisionHit *)D_L01_001EAA00_3A8)->pos;
            ((Hero *)&hero_us)->f338 = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z;
            if (level_custom_gravity_us)
                ((Hero *)&hero_us)->f338 = gravity_height_at(&((CollisionHit *)D_L01_001EAA00_3A8)->pos);
            ((Hero *)&hero_us)->f33C = func_003887C8(&((Hero *)&hero_us)->v80, &((Hero *)&hero_us)->v2F0);
            ((Hero *)&hero_us)->f35C = ((CollisionHit *)D_L01_001EAA00_3A8)->moby;
            func_0012FE98(&((Hero *)&hero_us)->v2C0, &((CollisionHit *)D_L01_001EAA00_3A8)->normal);
            ((Hero *)&hero_us)->f340 = hero_frame_angle_from_up(&((CollisionHit *)D_L01_001EAA00_3A8)->normal);
            ((Hero *)&hero_us)->f34C = func_00388A28(((CollisionHit *)D_L01_001EAA00_3A8)->normal.x, ((CollisionHit *)D_L01_001EAA00_3A8)->normal.y);
            vec_sub_ba(&tmp20, &((Hero *)&hero_us)->v2F0, &((Hero *)&hero_us)->v80);
            if (func_00388730(&tmp20, &((Hero *)&hero_us)->v2C0) > 0.0f)
                ((Hero *)&hero_us)->f33C = -((Hero *)&hero_us)->f33C;
            if (((Hero *)&hero_us)->f33C < 0.02f) {
                ((Hero *)&hero_us)->h36C = 0;
                if (((Hero *)&hero_us)->f340 <= 0.87266463f || ((Hero *)&hero_us)->b25F4 != 0) {
                    ((Hero *)&hero_us)->h36E = 0;
                    ((Hero *)&hero_us)->fBF0 = ((CollisionHit *)D_L01_001EAA00_3A8)->moby;
                }
            }
        }
    }
after_hit:
    if (((Hero *)&hero_us)->v80.z > ((Hero *)&hero_us)->f350)
        ((Hero *)&hero_us)->f358 = 0;
    if (((Hero *)&hero_us)->h36E != 0) {
        ((Hero *)&hero_us)->f360 = 0;
    } else {
        ((Hero *)&hero_us)->f360++;
        *(vu0_q *)&((Hero *)&hero_us)->v300 = *(vu0_q *)&((Hero *)&hero_us)->v2F0;
        if (!hero_was_in_state_within(0x38, 120))
            ((Hero *)&hero_us)->f1B70 = 0;
    }
    qzero(&((Hero *)&hero_us)->v2E0);
    switch (((Hero *)&hero_us)->b25F4) {
    case 0:
        ((Hero *)&hero_us)->v2E0.z = -1.0f;
        break;
    case 1:
        if (((Hero *)&hero_us)->v310.w != 0.0f) {
            func_003BEBF8(&((Hero *)&hero_us)->v310.w, 0.0f, 1.0f);
            *(vu0_q *)&((Hero *)&hero_us)->v2E0 = *(vu0_q *)&((Hero *)&hero_us)->v310;
            func_003886E8((Vec4_3A8 *)&((Hero *)&hero_us)->v2C0, (Vec4_3A8 *)&((Hero *)&hero_us)->v2E0, -1.0f);
        } else {
            *(vu0_q *)&((Hero *)&hero_us)->v2E0 = *(vu0_q *)&((Hero *)&hero_us)->v2C0;
            func_003886E8((Vec4_3A8 *)&((Hero *)&hero_us)->v2E0, (Vec4_3A8 *)&((Hero *)&hero_us)->v2E0, -1.0f);
        }
        break;
    case 2:
        {
            f32 s = (((Hero *)&hero_us)->vB0.w > 0.0f) ? 1.0f : -1.0f;
            vec_sub_ba_004EF840(&((Hero *)&hero_us)->v2E0, &((Hero *)&hero_us)->vB0, &((Hero *)&hero_us)->v80);
            func_00388830(&((Hero *)&hero_us)->v2E0, &((Hero *)&hero_us)->v2E0, s);
        }
        break;
    }
    ((Hero *)&hero_us)->f344 = 0.0f;
    ((Hero *)&hero_us)->f348 = 0.0f;
    ((Hero *)&hero_us)->f330[0] = 0.0f;
    ((Hero *)&hero_us)->f330[1] = 0.0f;
    ((Hero *)&hero_us)->f328[0] = 0.0f;
    ((Hero *)&hero_us)->f328[1] = 0.0f;
    ((Hero *)&hero_us)->f320[0] = 0.0f;
    ((Hero *)&hero_us)->f320[1] = 0.0f;
    if (((Hero *)&hero_us)->f33C < 0.25f) {
        s32 stype = ((Hero *)&hero_us)->stype;
        if (stype == 0 || stype == 12 || stype == 9 || stype == 7 || (stype == 4 && ((Hero *)&hero_us)->b46C != 0) || stype == 1) {
            s32 i;
            hero_local_tilt_angles(&((Hero *)&hero_us)->v2C0, (f32 *)&tmp20);
            if (tmp20.y > -0.7853981852531433f && tmp20.y < 0.7853981852531433f)
                ((Hero *)&hero_us)->f344 = tmp20.y;
            if (tmp20.x > -0.7853981852531433f && tmp20.x < 0.7853981852531433f)
                ((Hero *)&hero_us)->f348 = tmp20.x;
            for (i = 0; i < 2; i++) {
                f32 yaw = 1.5707963705062866f;
                if (i == 1) yaw = -yaw;
                hero_point_in_front(&probeA, 0.2f, yaw, 0.45f, 1);
                hero_point_in_front(&probeB, 0.2f, yaw, -0.45f, 1);
                if (func_003CE740(&probeA, &probeB, 0x22, ((Hero *)&hero_us)->moby, 0)) {
                    if (level_custom_gravity_us)
                        ((Hero *)&hero_us)->f320[i] = gravity_height_at(&((CollisionHit *)D_L01_001EAA00_3A8)->pos) - gravity_height_at(&((Hero *)&hero_us)->v2F0);
                    else
                        ((Hero *)&hero_us)->f320[i] = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z - ((Hero *)&hero_us)->f338;
                    if (fabs_asm(((Hero *)&hero_us)->f320[i]) > 0.4f)
                        ((Hero *)&hero_us)->f320[i] = 0.0f;
                    func_0012FE98(&norm60, &((CollisionHit *)D_L01_001EAA00_3A8)->normal);
                    hero_local_tilt_angles(&norm60, (f32 *)&ang50);
                    if (ang50.y > -0.7853981852531433f && ang50.y < 0.7853981852531433f)
                        ((Hero *)&hero_us)->f328[i] = ang50.y;
                    if (ang50.x > -0.7853981852531433f && ang50.x < 0.7853981852531433f)
                        ((Hero *)&hero_us)->f330[i] = ang50.x;
                } else {
                    ((Hero *)&hero_us)->f320[i] = 0.0f;
                    ((Hero *)&hero_us)->f328[i] = ((Hero *)&hero_us)->f344;
                    ((Hero *)&hero_us)->f330[i] = ((Hero *)&hero_us)->f348;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004EBA68 */
