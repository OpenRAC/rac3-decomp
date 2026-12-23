#include "common.h"

/* declared by functions of L39_00639350.c, which this file was cut from */
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_0063B970 */
#include "vu0.h"
typedef struct V_0063B970 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0063B970;

extern V_0063B970 D_L39_0025F760;
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L39_00632180(void *, void *, s32, f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);

/* Casts 10 units from the camera along its view; on a hit, stores the yaw and pitch from the
   hero's hand point to it (+0x1084, +0x1088) and returns 1. */
s32 func_L39_0063B970(u8 *hero) {
    V_0063B970 ray_end;
    V_0063B970 muzzle;
    V_0063B970 to_hit;

    func_00382760(&ray_end, 10.0f, *(f32 *)(hero + 0x23B8), -*(f32 *)(hero + 0x23B4));
    vec_add_ab(&ray_end, &ray_end, hero + 0x23A0);
    if (func_003D3CB0(hero + 0x23A0, &ray_end, 4, *(void **)(hero + 0x2524), 0) != 0) {
        func_L39_00632180(hero, &muzzle, 1, 0.5f, 0.0f, 0.5f);
        vec_sub_ba(&to_hit, &D_L39_0025F760, &muzzle);
        *(f32 *)(hero + 0x1084) = func_0038D160(to_hit.x, to_hit.y);
        *(f32 *)(hero + 0x1088) = func_0038D160(func_0038CED8(&to_hit), to_hit.z);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0063B970 */

/* localdecomp:start func_L39_0063BA40 */
#include "vu0.h"
typedef union Buf_0063BA40 {
    u8 b[8];
    u32 w[2];
} Buf_0063BA40;

typedef struct V_0063BA40 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0063BA40;

typedef struct M_0063BA40 {
    V_0063BA40 r[3];
} M_0063BA40;

extern u8 D_L39_004997E0[];
extern void func_L39_0063D240(void *arg0, s32 arg1);
extern s32 func_L39_0063B970(u8 *);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L39_0063BDE0();
extern void func_L39_00632888(void *, void *, void *, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_L01_0044E318(void *, char *);
extern void func_L01_0044E340(void *, int, int, float);
extern void func_003C3A10(void *, s32, s32, s32);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ u32 get_state_0063BA40(u8 *handle) {
    Buf_0063BA40 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Throws the held item if it is of class 0x18AB (probably the wrench): sets its flight state,
   direction (from the camera aim or the hero's facing) and orientation, starts its trail and
   animation. If +0x251C is set it closes that instead. */
void func_L39_0063BA40(u8 *hero) {
    s32 camera_aim;
    u8 *item;
    u8 *item_vars;
    u8 *direction;

    if (hero[0x46A] != 0) {
        return;
    }
    *(s16 *)(hero + 0x24A0) = 0;
    if (*(s32 *)(hero + 0x251C) != 0) {
        func_L39_0063D240(hero, 0);
        return;
    }
    camera_aim = *(s32 *)(hero + 0x1310) == 2;
    if ((get_state_0063BA40(hero + 0x19E4) ^ 1) == 0 || (get_state_0063BA40(hero + 0x19E4) ^ 0x1D) == 0 ||
        hero[0x24FE] != 0) {
        camera_aim = *(s32 *)(hero + 0x2F0) >= 18;
    }
    if (camera_aim && func_L39_0063B970(hero) == 0) {
        *(f32 *)(hero + 0x1084) = *(f32 *)(hero + 0x23B8);
        *(f32 *)(hero + 0x1088) = func_0038DAB8(-*(f32 *)(hero + 0x23B4), 0.12217305f);
    }
    item = *(u8 **)(hero + 0x450);
    if (func_L39_0063BDE0(hero, item) != 0) {
        V_0063BA40 angles;
        M_0063BA40 rot;
        M_0063BA40 aim_rot;

        hero[0x46A] = 1;
        item[0x20] = 10;
        *(s16 *)(item + 0x96) = 0;
        item_vars = *(u8 **)(item + 0x68);
        if (*(f32 *)(hero + 0x208) < 1.2f && 0.663225114f < *(f32 *)(hero + 0x210) && hero[0x214] == 0) {
            *(s16 *)(item_vars + 0x76) = 1;
        }
        direction = item_vars + 0x40;
        qzero(direction);
        if (!camera_aim) {
            func_L39_00632888(hero, direction, direction, 1.0f);
        } else {
            func_00382760(direction, 1.0f, *(f32 *)(hero + 0x1084), *(f32 *)(hero + 0x1088));
        }
        qzero(&angles);
        func_0038D308(&rot, &angles);
        if (camera_aim) {
            angles.x = *(f32 *)(hero + 0x23B0);
            angles.y = *(f32 *)(hero + 0x23B4);
            angles.z = *(f32 *)(hero + 0x23B8);
            func_0038D308(&aim_rot, &angles);
            func_0038D5F0(&rot, &aim_rot, &rot);
        } else {
            func_0038D5F0(&rot, *(u8 **)(hero + 0x2524) + 0xC0, &rot);
        }
        func_003C48A8(&rot, item + 0xF0);
        *(u16 *)(item + 0x34) &= ~0x100;
        *(f32 *)(item_vars + 0x60) = 0.460000038f;
        *(s32 *)(item_vars + 0x64) = 0;
        if (*(f32 *)(hero + 0x1B4) < 0.400000036f) {
            func_L01_0044E318(item, (char *)(hero + 0x1780));
            func_L01_0044E340(hero + 0x1780, 0x30, 3, 0.0f);
            func_L01_0044E340(hero + 0x1780, 0x17, 5, 0.0f);
        }
        func_003C3A10(item, 6, 0, 4);
    }
}
/* localdecomp:end func_L39_0063BA40 */
