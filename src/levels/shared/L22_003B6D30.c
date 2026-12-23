#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L22_003B6D30 */
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_L01_0040E548(void *, void *);
typedef struct { u8 p0[0x80]; f32 x; f32 y; u8 p1[0x25C0 - 0x88]; u8 *hero; } G_003B6D30;
extern G_003B6D30 D_1A4BE0;
typedef struct { u8 p[0x30]; f32 x; f32 y; u8 q[0x48]; } R_003B6D30;
extern R_003B6D30 *D_L22_001DFE80;
__asm__(".extern D_L22_001DFE80, 16");

/* Returns 1 when a conversation can start: the hero moby is the disguise, the target is within 5
   units and playing sequence 18 or 23, and, while the creature still has phrases to give, the
   hero is within 120 degrees of the direction the creature will face. */
s32 func_L22_003B6D30(u8 *moby, u8 *target) {
    u8 *pvars;
    u8 *hero_moby;
    f32 talk_yaw;
    s32 r;
    s32 r2;

    pvars = *(u8 **)(moby + 0x68);
    if (target == 0 || moby == 0 || *(s32 *)(pvars + 0x460) != 0) {
        return 0;
    }
    hero_moby = D_1A4BE0.hero;
    if (hero_moby == 0) {
        return 0;
    }
    if (*(s16 *)(hero_moby + 0xAA) != 0x173B && *(s16 *)(hero_moby + 0xAA) != 0x1A4E) {
        return 0;
    }
    if (*(s32 *)(pvars + 0x4C0) > 0 && *(s32 *)(pvars + 0x4A0) == 0) {
        r = 0;
        talk_yaw = func_0038D160(D_L22_001DFE80[*(s32 *)(pvars + 0x4B8)].x - *(f32 *)(moby + 0x10), D_L22_001DFE80[*(s32 *)(pvars + 0x4B8)].y - *(f32 *)(moby + 0x14));
        if (func_0038DBA0(func_0038D160(D_1A4BE0.x - *(f32 *)(moby + 0x10),
                                        D_1A4BE0.y - *(f32 *)(moby + 0x14)), talk_yaw) < 2.0943952f) {
            if (func_L01_0040E548(target + 0x10, moby + 0x10) < 25.0f) {
                if (target[0x43] == 0x12 || target[0x43] == 0x17) {
                    r = 1;
                }
            }
        }
        return r;
    }
    r2 = 0;
    if (func_L01_0040E548(target + 0x10, moby + 0x10) < 25.0f) {
        if (target[0x43] == 0x12 || target[0x43] == 0x17) {
            r2 = 1;
        }
    }
    return r2;
}
/* localdecomp:end func_L22_003B6D30 */

/* localdecomp:start func_L22_003B6EE8 */
#include "vu0.h"

typedef struct { u8 pad[0x30]; vu0_q v; u8 pad2[0x40]; } E_003B6EE8;
extern E_003B6EE8 *D_L22_001DFE80_003B6EE8;
extern vu0_v4 D_L22_001E2A80[];
extern s32 D_001D52FC;
__asm__(".extern D_001D52FC, 4");
extern f32 func_0038D160(f32, f32);
extern f32 func_L05_00441508(f32, f32, f32);
extern void func_L01_00511A40(void *, s32, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L22_003F21E8(s32, f32, f32, f32, f32, f32, f32);
extern void func_L22_003B7380(void *);
extern void func_L22_003B8100(void *);
extern void func_L01_00460200(f32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_L01_005003D0(s32, s32);
extern void func_L03_00503D00(void *);
extern void func_L01_004606A8(s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Starts (start != 0) or ends the conversation view. Starting moves the hero to face the
   creature, places the camera from three cuboids and builds the conversation GUI; ending removes
   the camera, returns the hero to normal control and puts the creature back in its idle state.
   Does nothing unless the creature is in state group 5. */
void func_L22_003B6EE8(u8 *moby, s32 start) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 hero_cuboid __attribute__((aligned(16)));
    vu0_v4 mid_cuboid __attribute__((aligned(16)));
    vu0_v4 camera_cuboid __attribute__((aligned(16)));
    vu0_v4 camera_rotation __attribute__((aligned(16)));
    vu0_v4 look_at __attribute__((aligned(16)));
    f32 a, b, d;

    if (moby[0x95] != 5) {
        return;
    }
    if (start != 0) {
        *(vu0_q *)&hero_cuboid = D_L22_001DFE80_003B6EE8[*(s32 *)(pvars + 0x4B4)].v;
        *(vu0_q *)&mid_cuboid = D_L22_001DFE80_003B6EE8[*(s32 *)(pvars + 0x4B8)].v;
        *(vu0_q *)&camera_cuboid = D_L22_001DFE80_003B6EE8[*(s32 *)(pvars + 0x4BC)].v;
        a = func_0038D160(hero_cuboid.x - mid_cuboid.x, hero_cuboid.y - mid_cuboid.y);
        b = func_0038D160(camera_cuboid.x - mid_cuboid.x, camera_cuboid.y - mid_cuboid.y);
        a = func_L05_00441508(a, b, 0.25f);
        func_L01_00511A40(&mid_cuboid, 0, a);
        func_003C4098(&look_at, &hero_cuboid, &mid_cuboid, 0.5f);
        qzero(&camera_rotation);
        look_at.z += 0.25f;
        d = func_0038CF38(&camera_cuboid, &look_at);
        camera_rotation.y = -func_0038D160(d, look_at.z - camera_cuboid.z);
        camera_rotation.z = func_0038D160(look_at.x - camera_cuboid.x, look_at.y - camera_cuboid.y);
        func_L01_003EB438(0, &D_L22_001E2A80[0], &D_L22_001E2A80[1], 0, 0, 0);
        func_L01_003EB350(0, &camera_cuboid);
        func_L01_003EB3C0(0, &camera_rotation);
        func_L22_003F21E8(0, 0.75f, 0.025f, 0.1f, 0.5f, 0.015f, 0.017453292f);
        func_L22_003B7380(moby);
        func_L22_003B8100(moby);
        func_L01_00460200(0.5f);
    } else {
        func_L01_003EB5E0(0, 2);
        func_L01_005003D0(0x51, 1);
        func_L03_00503D00(moby);
        func_L01_004606A8(D_001D52FC);
        func_L01_004450F0(moby, 4, 1);
        func_L01_00460200(1.0f);
    }
}
/* localdecomp:end func_L22_003B6EE8 */

/* localdecomp:start func_L22_003B7150 */
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback: when the pvars value at +0x46C is not negative, draws item 100 + that value
   above the moby (probably a prompt over its head). */
void func_L22_003B7150(u8 *moby) {
    vu0_v4 pos;
    u8 *pvars;
    f32 height = *(f32 *)(moby + 0xC) / 500.0f;

    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    pos.z += height;
    pvars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(pvars + 0x46C) >= 0) {
        func_003D9508(&pos, *(s32 *)(pvars + 0x46C) + 100, 0x7F7F7F7F, 0, 0.3f, 0.08f, 0.0f);
    }
}
/* localdecomp:end func_L22_003B7150 */
