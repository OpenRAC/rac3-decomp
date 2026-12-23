#include "common.h"

/* localdecomp:start func_L05_003619F0 */
#include "vu0.h"
__asm__(".extern D_L05_001DD9C4, 4");
__asm__(".extern D_L05_001DD9C8, 4");
__asm__(".extern D_L05_001DD9D0, 4");
__asm__(".extern D_L05_001DD9E0, 4");
__asm__(".extern D_L05_001DD9E4, 4");
__asm__(".extern D_L05_001DD9E8, 4");
__asm__(".extern D_L05_001DD9EC, 4");
__asm__(".extern D_L05_001DD9F0, 1");
__asm__(".extern D_L05_001DD9F4, 4");
__asm__(".extern D_L05_001DD9F8, 4");
__asm__(".extern D_L05_001DD9FC, 4");
__asm__(".extern D_L05_001DDA00, 4");
__asm__(".extern D_L05_001DDA04, 4");
__asm__(".extern D_L05_001DDA08, 4");
__asm__(".extern D_L05_001DDA0C, 4");
__asm__(".extern D_L05_001DDA10, 4");
__asm__(".extern D_L05_001DDA14, 4");
__asm__(".extern D_L05_001DDA18, 4");
__asm__(".extern D_L05_001DDA1C, 4");
__asm__(".extern D_L05_001DDA20, 4");
__asm__(".extern D_L05_001DDA24, 4");
extern f32 D_L05_001DD9C4;
extern f32 D_L05_001DD9C8;
extern f32 D_L05_001DD9D0;
extern f32 D_L05_001DD9E0;
extern s32 D_L05_001DD9E4;
extern s32 D_L05_001DD9E8;
extern s32 D_L05_001DD9EC;
extern u8 D_L05_001DD9F0;
extern s32 D_L05_001DD9F4;
extern f32 D_L05_001DD9F8;
extern f32 D_L05_001DD9FC;
extern f32 D_L05_001DDA00;
extern f32 D_L05_001DDA04;
extern f32 D_L05_001DDA08;
extern f32 D_L05_001DDA0C;
extern f32 D_L05_001DDA10;
extern s32 D_L05_001DDA14;
extern f32 D_L05_001DDA18;
extern f32 D_L05_001DDA1C;
extern f32 D_L05_001DDA20;
extern f32 D_L05_001DDA24;
extern u8 *D_L05_001EA6D8 __attribute__((section(".data")));
extern u8 D_L05_001D66B0[8];

extern void func_L01_004450F0(s32, s32, s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_003C2880(void *);
extern void func_003C4C18(void *, f32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_00445208(void *, void *, void *, void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_L01_00404A10(void *, void *);
extern void func_L05_003622D0(u8 *);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);

typedef struct {
    s32 owner;
    u8 *target;
    s16 timer;
    s16 pad_a;
    f32 t_per_frame;
    vu0_v4 end_point;
    vu0_v4 start_point;
    vu0_v4 p30;
    vu0_v4 p40;
    f32 spin;
    s32 burst_at_end;
    f32 damage;
} V_3619F0;

/* Update of the lobbed shot (class 0x169C): it flies along a cubic curve to its end point,
   trailing smoke and testing for collisions. On a hit, or on arrival when it has a target or the
   burst flag, it explodes into embers and sprites, damages what is around it and is removed. */
void func_L05_003619F0(u8 *moby) {
    vu0_v4 point;
    vu0_v4 delta;
    vu0_v4 trail_point;
    vu0_v4 drift_axis; /* never written: retail reads its stack slot (sp+0x30) uninitialised too */
    vu0_v4 smoke_velocity;
    vu0_v4 random_dir;
    V_3619F0 *shot;
    u8 *struck;
    s32 owner;
    s32 hit;
    s32 i;
    s32 j;

    shot = *(V_3619F0 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        func_L01_004450F0((s32)moby, 1, -1);
        func_L01_004AAC98(0, 4, moby, 0x169C);
        break;
    case 1:
        if (*(f32 *)(moby + 0x18) < 0.0f) {
            func_003C2880(moby);
        }
        if (--shot->timer <= 0 && (shot->target != 0 || shot->burst_at_end == 1)) {
            *(vu0_q *)&point = *(vu0_q *)&shot->end_point;
            func_003C4C18(&point, 0.045f);
            if (shot->target != 0) {
                func_L01_00456230(shot->target, 1);
            }
            func_L01_004450F0((s32)moby, 2, -1);
            break;
        }
        *(vu0_q *)&point = *(vu0_q *)(moby + 0x10);
        func_L01_00445208(moby + 0x10, &shot->end_point, &shot->start_point, &shot->p30, &shot->p40,
                          (f32)shot->timer * shot->t_per_frame);
        vec_sub_ba(&delta, moby + 0x10, &point);
        shot->spin = func_0038DAB8(shot->spin, D_L05_001DD9C8 * 0.017453292f * 0.020000001f);
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), D_L05_001DD9C4 * 0.017453292f * 0.020000001f);
        *(f32 *)(moby + 0xF8) = func_0038D160(delta.x, delta.y);
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CF38(&point, moby + 0x10), delta.z);
        *(vu0_q *)&random_dir = 0;
        random_dir.x = func_003824E0(-1.0f, 1.0f);
        random_dir.y = func_003824E0(-1.0f, 1.0f);
        random_dir.z = func_003824E0(-1.0f, 1.0f);
        *(vu0_q *)&smoke_velocity = *(vu0_q *)&random_dir;
        func_0038CF68(&smoke_velocity, &smoke_velocity, func_003824E0(0.1f, 0.2f) * 0.020000001f);
        func_0038CF68(&trail_point, &drift_axis, -func_003824E0(0.002f, 0.020000001f));
        vec_add_ba(&smoke_velocity, &smoke_velocity, &trail_point);
        func_0038CF68(&trail_point, &drift_axis, func_003824E0(0.0f, 1.0f) * func_0038CEA8(&delta));
        vec_add_ab(&trail_point, &trail_point, moby + 0x10);
        func_L01_004637C8(&trail_point, &smoke_velocity, 0x6F00AFFF, 0x100000FF, (func_00382498(0x1C, 0x28) * 5 + 2) / 6, 0x28, func_00382498(0x28, 0x46), 1);
        owner = shot->owner;
        func_L01_004CB320();
        hit = func_003D3CB0(&point, moby + 0x10, 0, owner, 0);
        if (hit != 0) {
            struck = D_L05_001EA6D8;
            if (struck != 0 && *(s16 *)(struck + 0xAA) == 0x186D && struck[0x20] != 2 && struck[0x20] != 5) {
                struck[0x20] = 4;
            }
        }
        func_L01_004CB358();
        if (hit != 0) {
            if (shot->target != 0 && D_L05_001EA6D8 == shot->target) {
                func_L01_00456230(D_L05_001EA6D8, 1);
            }
            func_L01_004450F0((s32)moby, 2, -1);
        } else if (shot->target != 0 || shot->burst_at_end == 1) {
            func_L01_00404A10(func_L05_003622D0, moby);
        }
        break;
    case 2:
        /* State 2 is the explosion. */
        func_L01_004AAC98(1, 0, moby, 0x169C);
        *(vu0_q *)&point = *(vu0_q *)(moby + 0x10);
        point.z += D_L05_001DD9E0;
        func_L01_0046A610(&point, D_L05_001D66B0, (D_L05_001DD9E4 * 5 + 2) / 6, D_L05_001DD9F0, D_L05_001DD9F4, 0,
                          D_L05_001DD9F8 * 210000.0f, D_L05_001DD9F8 * D_L05_001DD9FC, 0.0f,
                          D_L05_001DDA04 * 0.00040000002f, 0.0f);
        for (i = 0; i < D_L05_001DD9E8; i++) {
            *(vu0_q *)&delta = *(vu0_q *)&point;
            func_003C4C18(&delta, D_L05_001DDA20);
            func_00382760(&trail_point, D_L05_001DDA0C * 0.020000001f, func_00382538(), func_003824E0(D_L05_001DDA24 * 3.1415927f, 3.1415927f));
            func_L01_0046A610(&delta, &trail_point, (D_L05_001DDA14 * 5 + 2) / 6, D_L05_001DD9F0, D_L05_001DD9F4, func_00382468(2) ? -1 : 1,
                              D_L05_001DDA18 * 210000.0f, 0.0f, D_L05_001DDA00, D_L05_001DDA04 * 0.00040000002f, 0.0f);
        }
        for (j = 0; j < D_L05_001DD9EC; j++) {
            *(vu0_q *)&delta = *(vu0_q *)&point;
            func_003C4C18(&delta, D_L05_001DDA20);
            func_00382760(&trail_point, D_L05_001DDA10 * 0.020000001f, func_00382538(), func_003824E0(D_L05_001DDA24 * 3.1415927f, 3.1415927f));
            func_L01_004713C8(&delta, &trail_point, (D_L05_001DDA14 * 5 + 2) / 6, D_L05_001DD9F4, func_00382468(2) ? -1 : 1, D_L05_001DD9F0, 0, D_L05_001DDA1C * 210000.0f,
                              D_L05_001DDA1C * 0.5f * 210000.0f, D_L05_001DDA08 * 0.00040000002f, 0);
        }
        func_L01_00446780(moby, moby + 0x10, 0x08000001, D_L05_001DD9D0, shot->damage, 1.0f, 0, 1, 0);
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L05_003619F0 */

/* localdecomp:start func_L05_00362148 */
#include "vu0.h"
__asm__(".extern D_L05_001DD9C0, 4");
__asm__(".extern D_L05_001DD9D4, 4");
typedef struct { u8 pad[0x32]; s16 f32; } M_362148;
extern f32 D_L05_001DD9C0;
extern f32 D_L05_001DD9D4;
extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(u8 *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);

/* Spawns a lobbed shot from start to end that takes flight_frames frames, shaping the two
   control points of its curve from the horizontal and vertical offsets. Returns the new moby, or
   0. */
u8 *func_L05_00362148(u8 *owner, vu0_v4 *start, vu0_v4 *end, s32 target, s32 flight_frames, u8 burst_at_end, f32 damage) {
    u8 *moby;
    u8 *pvars;
    vu0_v4 offset;
    moby = func_003C24B0(0x169C, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        moby[0x30] = 0xFF;
        moby[0x20] = 0;
        ((M_362148 *)moby)->f32 = 0xFF;
        moby[0x31] = 1;
        *(s32 *)(pvars + 4) = target;
        *(s32 *)(pvars + 0) = (s32)owner;
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)start;
        *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(owner + 0xF0);
        *(f32 *)(moby + 0x2C) = D_L05_001DD9C0;
        *(f32 *)(pvars + 0xC) = 1.0f / (f32)flight_frames;
        *(s32 *)(pvars + 0x54) = burst_at_end;
        *(f32 *)(pvars + 0x58) = damage;
        *(s16 *)(pvars + 8) = flight_frames;
        *(s32 *)(pvars + 0x50) = 0;
        *(vu0_q *)(pvars + 0x20) = *(vu0_q *)start;
        *(vu0_q *)(pvars + 0x10) = *(vu0_q *)end;
        vec_sub_ba(&offset, pvars + 0x10, pvars + 0x20);
        offset.z = 0;
        func_0038CE20(&offset, &offset, D_L05_001DD9D4);
        vec_add_ba(pvars + 0x40, pvars + 0x20, &offset);
        func_0038CF68(&offset, &offset, -1.0f);
        offset.z = *(f32 *)(pvars + 0x18) - *(f32 *)(pvars + 0x28);
        vec_add_ab(pvars + 0x30, pvars + 0x10, &offset);
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L05_00362148 */

/* localdecomp:start func_L05_003622D0 */
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} S_3622D0;
__asm__(".extern D_L05_001DD9CC, 4");
__asm__(".extern D_L05_001DD9D8, 4");
__asm__(".extern D_L05_001DD9DC, 4");
extern f32 D_L05_001DD9CC;
extern s32 D_L05_001DD9D8;
extern s32 D_L05_001DD9DC;
extern void func_0038D2A0(void *);
extern long func_00389598(s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback of the lobbed shot: draws a spinning square around its end point, whose size is
   fixed and whose color blends as the shot gets closer. */
void func_L05_003622D0(u8 *moby) {
    S_3622D0 quad;
    vu0_v4 matrix[4];
    u8 *pvars;
    s32 i;
    f32 progress;
    f32 sin_spin;
    f32 cos_spin;
    f32 blend;
    f32 x;
    f32 y;

    pvars = *(u8 **)(moby + 0x68);
    progress = 1.0f - (f32)*(s16 *)(pvars + 8) * *(f32 *)(pvars + 0xC);
    func_0038D2A0(matrix);
    quad.x78 = func_00389598(0x27);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    sin_spin = func_0038D098(*(f32 *)(pvars + 0x50));
    cos_spin = func_0038D0B0(*(f32 *)(pvars + 0x50));
    for (i = 0; i < 4; i++) {
        blend = progress * 1.5f;
        quad.x50 = 0.0f;
        quad.x54 = 0.0f;
        quad.x58 = 0.0f;
        quad.x5C = 1.0f;
        quad.x60 = 1.0f;
        quad.x64 = 0.0f;
        quad.x68 = 1.0f;
        quad.x6C = 1.0f;
        if (blend > 1.0f) {
            blend = 1.0f;
        }
        quad.c[i] = func_0038DBD8(D_L05_001DD9D8, D_L05_001DD9DC, blend);
        x = -1.0f;
        *(vu0_q *)&quad.m[i] = *(vu0_q *)(pvars + 0x10);
        if ((i & 1) == 0) {
            x = 1.0f;
        }
        y = (i >= 2) ? -1.0f : 1.0f;
        quad.m[i].x += (x * sin_spin - y * cos_spin) * D_L05_001DD9CC;
        quad.m[i].y += (y * sin_spin + x * cos_spin) * D_L05_001DD9CC;
    }
    func_003D2DA0(&quad, matrix, 0);
}
/* localdecomp:end func_L05_003622D0 */

/* localdecomp:start func_L05_003624B0 */
__asm__(".extern D_L05_001DDA28, 4");
__asm__(".extern D_L05_001DDA2C, 4");
__asm__(".extern D_L05_001DDA30, 4");
__asm__(".extern D_L05_001DDA34, 4");
extern f32 D_L05_001DDA28;
extern f32 D_L05_001DDA2C;
extern f32 D_L05_001DDA30;
extern f32 D_L05_001DDA34;
void func_L05_003627A0(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);

/* Update of a moby placed between the two mobys linked in its pvars. Depending on the flag at
   pvars +0x10 it either rides on the second linked moby's source (or is pulled toward a fixed
   distance from both, sagging), turning toward the other one, or it copies the placement of
   whichever linked moby has class 0x16C7. */
void func_L05_003624B0(u8 *moby) {
    vu0_v4 offset_a;
    vu0_v4 offset_b;
    vu0_v4 step;
    u8 *pvars;
    u8 *linked;
    f32 horizontal;
    f32 angle;

    func_L05_003627A0(moby);
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] != 1) {
        return;
    }
    if (pvars[0x10] == 0) {
        linked = *(u8 **)(pvars + 8);
        if ((*(u8 **)(linked + 0x68))[0x10] == 1) {
            func_0038CF68(&offset_a, linked + 0xC0, D_L05_001DDA28);
            vec_add_ba(moby + 0x10, *(u8 **)(pvars + 8) + 0x10, &offset_a);
            horizontal = func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0xC) + 0x10);
            angle = func_0038D160(horizontal, *(f32 *)(*(u8 **)(pvars + 0xC) + 0x18) - *(f32 *)(moby + 0x18));
            *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), func_0038DB00(-angle, *(f32 *)(moby + 0xF4)) * 0.1f);
            angle = func_0038D160(*(f32 *)(*(u8 **)(pvars + 0xC) + 0x10) - *(f32 *)(moby + 0x10),
                                *(f32 *)(*(u8 **)(pvars + 0xC) + 0x14) - *(f32 *)(moby + 0x14));
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), func_0038DB00(angle, *(f32 *)(moby + 0xF8)) * 0.1f);
        } else {
            vec_sub_ba(&offset_a, *(u8 **)(pvars + 0xC) + 0x10, moby + 0x10);
            func_0038CF68(&offset_a, &offset_a, (func_0038CEA8(&offset_a) - D_L05_001DDA28) * D_L05_001DDA34);
            vec_sub_ba(&offset_b, *(u8 **)(pvars + 8) + 0x10, moby + 0x10);
            func_0038CF68(&offset_b, &offset_b, (func_0038CEA8(&offset_b) - D_L05_001DDA28) * D_L05_001DDA30);
            vec_add_ba(&step, &offset_a, &offset_b);
            step.z -= D_L05_001DDA2C * 0.00040000002f;
            vec_add_ab(moby + 0x10, moby + 0x10, &step);
            horizontal = func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0xC) + 0x10);
            angle = func_0038D160(horizontal, *(f32 *)(*(u8 **)(pvars + 0xC) + 0x18) - *(f32 *)(moby + 0x18));
            *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), func_0038DB00(-angle, *(f32 *)(moby + 0xF4)) * 0.1f);
            angle = func_0038D160(*(f32 *)(*(u8 **)(pvars + 0xC) + 0x10) - *(f32 *)(moby + 0x10),
                                *(f32 *)(*(u8 **)(pvars + 0xC) + 0x14) - *(f32 *)(moby + 0x14));
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), func_0038DB00(angle, *(f32 *)(moby + 0xF8)) * 0.1f);
        }
    } else {
        linked = *(u8 **)(pvars + 0xC);
        if (*(s16 *)(linked + 0xAA) == 0x16C7) {
            func_0038CF68(&offset_a, linked + 0xD0, D_L05_001DDA28);
            vec_add_ba(moby + 0x10, *(u8 **)(pvars + 0xC) + 0x10, &offset_a);
            *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(*(u8 **)(pvars + 0xC) + 0xF0);
            *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 1.5707964f);
        }
        if (*(s16 *)(*(u8 **)(pvars + 8) + 0xAA) == 0x16C7) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(*(u8 **)(pvars + 8) + 0x10);
            *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(*(u8 **)(pvars + 8) + 0xF0);
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 1.5707964f);
        }
    }
}
/* localdecomp:end func_L05_003624B0 */

/* localdecomp:start func_L05_003627A0 */
extern void func_L01_004450F0(s32, s32, s32);
extern u8 *D_L05_001DFB9C;
extern u8 *D_001DFB9C_sda;
__asm__(".extern D_L05_001DFB9C, 16");
__asm__(".extern D_001DFB9C_sda, 4");

/* On the first frame, turns the two moby indices in the pvars into moby pointers at +8 and +0xC
   (0 for index -1) and moves to state 1. */
void func_L05_003627A0(void *moby) {
    u8 *pvars;
    s32 index;

    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        pvars = *(u8 **)((u8 *)moby + 0x68);
        index = *(s32 *)pvars;
        *(s32 *)(pvars + 0x8) = 0;
        *(s32 *)(pvars + 0xC) = 0;
        if (index != -1) {
            *(u8 **)(pvars + 0x8) = D_L05_001DFB9C + (index << 8);
        }
        index = *(s32 *)(pvars + 0x4);
        if (index != -1) {
            *(u8 **)(pvars + 0xC) = D_001DFB9C_sda + (index << 8);
        }
        func_L01_004450F0((s32) moby, 1, -1);
    }
}
/* localdecomp:end func_L05_003627A0 */

/* localdecomp:start func_L05_00362810 */
typedef struct P_362810 {
    f32 goal_z;
    s32 z_speed;
    f32 rise_height;
    s32 sound_slot;
} P_362810;

typedef struct S_362810 {
    char pad0[0x18];
    f32 z;
    char pad1[0x20 - 0x1C];
    u8 state;
    char pad2[0x68 - 0x21];
    P_362810 *pvars;
} S_362810;

struct S_362968;
void func_L05_00362968(struct S_362968 *a0);
s32 func_003A52A0(void *, s32, void *);
void func_003A4F28(s32);
void func_003C41A0(f32 *, void *, f32, f32, f32, f32);

extern u8 D_001A30B0[];
__asm__(".extern D_001A30B0, 16");
extern f32 D_001DDA38_sda;
extern f32 D_001DDA3C_sda;
__asm__(".extern D_001DDA38_sda, 4");
__asm__(".extern D_001DDA3C_sda, 4");

/* Update of a rising moby: in state 2 it accelerates its height toward the goal while holding a
   looping sound, then stops the sound and moves to state 3. */
void func_L05_00362810(S_362810 *moby) {
    P_362810 *pvars;
    u8 *slot;
    s32 sound;
    s32 state;
    f32 acceleration;
    f32 max_speed;

    func_L05_00362968(moby);
    pvars = moby->pvars;
    state = moby->state;
    if (state != 2) {
        if (state < 3) {
            if (state == 1) {
                func_L01_004450F0((s32) moby, 2, -1);
            }
        }
    } else {
        if (moby->z < pvars->goal_z) {
            if (pvars->sound_slot == -1) {
                pvars->sound_slot = func_003A52A0(0, 4, moby);
            } else {
                slot = D_001A30B0 + (pvars->sound_slot << 7);
                if (*(void **) (slot + 0xDC) != moby || slot[0xD0] == 0) {
                    pvars->sound_slot = func_003A52A0(0, 4, moby);
                }
            }
            acceleration = D_001DDA38_sda * 1.44f;
            max_speed = D_001DDA3C_sda * 1.2f;
            func_003C41A0(&moby->z, &pvars->z_speed, pvars->goal_z, acceleration, acceleration, max_speed);
        } else {
            sound = pvars->sound_slot;
            if (sound != -1) {
                slot = D_001A30B0 + (sound << 7);
                if (*(void **) (slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(sound);
                }
            }
            pvars->sound_slot = -1;
            func_L01_004450F0((s32) moby, 3, -1);
        }
    }
}
/* localdecomp:end func_L05_00362810 */

/* localdecomp:start func_L05_00362968 */
typedef struct P_362968 {
    f32 goal_z;
    s32 z_speed;
    f32 rise_height;
    s32 sound_slot;
} P_362968;

typedef struct S_362968 {
    char pad0[0x18];
    f32 z;
    char pad1[0x20 - 0x1C];
    u8 state;
    char pad2[0x68 - 0x21];
    P_362968 *pvars;
} S_362968;

s32 func_L01_004450F0_00362968(void *, s32, s32);

/* First-frame setup of the rising moby: the goal height is the current height plus the rise in
   its pvars, with no speed and no sound yet; moves to state 1. */
void func_L05_00362968(S_362968 *moby) {
    P_362968 *pvars;
    f32 goal;
    f32 rise;

    pvars = moby->pvars;
    if (moby->state == 0) {
        rise = pvars->rise_height;
        pvars->sound_slot = -1;
        goal = moby->z + rise;
        pvars->z_speed = 0;
        pvars->goal_z = goal;
        func_L01_004450F0_00362968(moby, 1, -1);
    }
}
/* localdecomp:end func_L05_00362968 */
