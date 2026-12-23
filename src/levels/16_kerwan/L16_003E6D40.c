#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L16_003E6C48.c, which this file was cut from */
extern void func_L16_003E7350(u8 *, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* localdecomp:start func_L16_003E6D40 */
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004AAC98(s32, s32, u8 *, s32);
extern u8 *func_003C4D58(u8 *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00446A70(s32, s32, s32, void *, void *, f32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L01_003C39A8(u8 *);
extern void func_003C2880(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L16_003E7C00(void *);

extern u8 *D_001A71A0[];
extern u8 D_001A4C60[];
extern u8 *D_L16_001E98D8 __attribute__((section(".data")));
extern u8 *D_L16_001ED940[];
extern s32 D_L16_001DFC40;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 D_L16_001DF4DC;
__asm__(".extern D_L16_001DF4DC, 4");
extern f32 D_L16_001DF4E0;
__asm__(".extern D_L16_001DF4E0, 4");
extern f32 D_L16_001DF4E4;
__asm__(".extern D_L16_001DF4E4, 4");
extern f32 D_L16_001DF4E8;
__asm__(".extern D_L16_001DF4E8, 4");
extern f32 D_L16_001DF4EC;
__asm__(".extern D_L16_001DF4EC, 4");
extern s32 D_L16_001DF5E0;
__asm__(".extern D_L16_001DF5E0, 4");
extern f32 D_L16_001DF5E4;
__asm__(".extern D_L16_001DF5E4, 4");
extern f32 D_L16_001DF5E8;
__asm__(".extern D_L16_001DF5E8, 4");
extern s32 D_L16_001DF5EC;
__asm__(".extern D_L16_001DF5EC, 4");
extern s32 D_L16_001DF5F0;
__asm__(".extern D_L16_001DF5F0, 4");

typedef struct {
    f32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[4];
    u8 *unk10;
    f32 unk14;
    f32 unk18;
    s32 unk1C;
    u128_t unk20;
    u128_t unk30;
} V_003E6D40;

/* A random offset from the ball's center: random yaw and pitch, with a length up to a fraction
   of its size. */
static __inline__ void dir_003E6D40(vu0_v4 *out, V_003E6D40 *pvars) {
    f32 yaw = func_00382538();
    f32 pitch = func_00382538();
    func_00382760(out, func_003824E0(0.0f, pvars->unk18 * pvars->unk0 * D_L16_001DF5E4), yaw, pitch);
}

/* Update of the boss's energy ball: held (state 0), flying until it strikes something or reaches
   the floor height (state 1, with trailing particles and a shrinking size), then an expanding
   shockwave that damages the hero once and fades out (state 2). */
void func_L16_003E6D40(u8 *ball) {
    V_003E6D40 *pvars;
    u8 *ball_pos;
    u8 *hero;
    vu0_v4 old_pos;
    vu0_v4 pos;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 *pp;
    f32 r1;
    f32 r2;
    f32 floor_z;
    f32 dist;
    f32 max_radius;
    s32 i;
    s32 hit_count;
    s32 j;
    f32 fade;

    ball_pos = ball + 0x10;
    old_pos = *(vu0_v4 *)(ball + 0x10);
    pvars = *(V_003E6D40 **)(ball + 0x68);
    switch (ball[0x20]) {
    case 0:
        vec_add_ba(ball + 0x10, ball + 0x10, &pvars->unk20);
        break;
    case 1:
        vec_add_ab(ball + 0x10, ball + 0x10, &pvars->unk20);
        if (func_L01_003FB640(ball_pos, 0, ball, pvars->unk18) != 0 && D_L16_001E98D8 == D_001A71A0[0]) {
            *(f32 *)(ball + 0x18) = *(f32 *)(pvars->unk10 + 0x18) + 1.618f + D_L16_001DF4E4;
            func_L01_004450F0(ball, 2, -1);
        }
        floor_z = *(f32 *)(pvars->unk10 + 0x18) + 1.618f + D_L16_001DF4E4;
        if (*(f32 *)(ball + 0x18) <= floor_z) {
            *(f32 *)(ball + 0x18) = floor_z;
            func_L01_004450F0(ball, 2, -1);
        }
        for (i = 0; i < D_L16_001DF5E0; i++) {
            dir_003E6D40(&pos, pvars);
            vec_add_ba(&pos, ball + 0x10, &pos);
            pp = &pos;
            qzero(&a);
            a.w = D_L16_001DF5E8;
            vec_add_ab(&a, &a, &pvars->unk30);
            qzero(&b);
            vec_add_ab(&b, &b, &pvars->unk30);
            func_L01_00463378(pp, &a, &b, D_L16_001DF5F0, D_L16_001DF5F0, 1, 0x19,
                              (func_00382498(10, 20) * 5 + 2) / 6, D_L16_001DF5EC);
        }
        if (D_L16_001DFC40 >= pvars->unk8) {
            func_003C4138((f32 *)pvars, 0.0f, 0.0099667767f);
        }
        if (pvars->unk0 <= 0.0f) {
            func_003C2880(ball);
            return;
        }
        break;
    case 2:
        if (func_L01_004561B8(ball) != 0) {
            qzero(&pvars->unk20);
            pvars->unk0 = pvars->unk18;
            *(f32 *)(ball + 0x18) = *(f32 *)(pvars->unk10 + 0x18) + 1.618f + D_L16_001DF4E4;
            ball[0x23] = 0x80;
            func_L01_004AAC98(0xB, 0, ball, 0x1A0A);
            func_L16_003E7350(ball, &pvars->unk30, 1);
        }
        max_radius = pvars->unk0 * D_L16_001DF4E8;
        func_003C4138(&pvars->unk18, max_radius, D_L16_001DF4EC);
        if (pvars->unk10 != 0) {
            pvars->unk30 = *(u128_t *)(func_003C4D58(pvars->unk10) + 0x10);
        }
        vec_add_ab(ball + 0x10, ball + 0x10, &pvars->unk30);
        if (0.0f < pvars->unk14) {
            dist = func_0038CF38(ball_pos, D_001A4C60);
            if (dist < pvars->unk18 && pvars->unk18 - D_L16_001DF4E0 < dist) {
                hero = D_001A4C60 - 0x80;
                if (*(f32 *)(hero + 0x88) < *(f32 *)(ball + 0x18)) {
                    qzero(&pos);
                    qzero(&a);
                    func_L01_00446A70(*(s32 *)(hero + 0x25C0), pvars->unk4, D_L16_001DF4DC, &pos, &a, pvars->unk14);
                    pvars->unk14 = 0.0f;
                }
            }
        }
        hit_count = func_003D4D00(ball + 0x10, 1, D_001A71A0[0], 0, pvars->unk18 + 1.5f);
        for (j = 0; j < hit_count; j++) {
            u8 *e = D_L16_001ED940[j];
            if (e != 0 && *(s16 *)(e + 0xAA) == 0x1ADA) {
                func_L01_003C39A8(e);
            }
        }
        if (max_radius * 0.9f < pvars->unk18) {
            fade = (max_radius - pvars->unk18) / (max_radius * 0.1f);
            if (1.0f < fade) {
                fade = 1.0f;
            } else if (fade < 0.0f) {
                fade = 0.0f;
            }
            ball[0x23] = fade * 128.0f;
        }
        if (ball[0x23] == 0) {
            func_003C2880(ball);
            return;
        }
        break;
    }
    vec_sub_ba(&pos, ball + 0x10, &old_pos);
    func_L16_003E7350(ball, &pos, 0);
    func_L01_00404808(func_L16_003E7C00, ball);
}
/* localdecomp:end func_L16_003E6D40 */
