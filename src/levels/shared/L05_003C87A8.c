#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C87A8 */
extern void func_L05_003C8CE8(u8 *a0);
extern void func_L05_003C8B78(u8 *, void *);
extern s32 func_0038CAD0(void *);
extern void func_L05_003C9318(void *);
extern void func_003C2880(void *);
extern void func_L01_00404A10(void *, void *);

/* Update for the class 0x1C33 projectile: moves it by its velocity, checks for hits, emits a
   trail and removes it when its lifetime runs out. It also queues its draw callback. */
void func_L05_003C87A8(u8 *moby) {
    u8 *pvars;
    vu0_v4 previous_position;

    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
    case 1:
        *(vu0_q *)&previous_position = *(vu0_q *)(moby + 0x10);
        vec_add_ba(moby + 0x10, pvars, moby + 0x10);
        func_L05_003C8B78(moby, &previous_position);
        if (func_0038CAD0(pvars + 0x20)) {
            moby[0x20] = 2;
        }
        func_L05_003C9318(moby + 0x10);
        break;
    case 2:
        func_003C2880(moby);
        return;
    }
    func_L01_00404A10(func_L05_003C8CE8, moby);
}
/* localdecomp:end func_L05_003C87A8 */

/* localdecomp:start func_L05_003C8890 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C8890;
extern void func_003C5180(void *, void *, s32);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00443B88_003C8890(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_L01_0046B458_003C8890(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_00470C78_003C8890(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern u8 D_001D66B0;
__asm__(".extern D_L05_001DEC70_003C8890, 8");
extern s32 D_L05_001DEC70_003C8890[2];
__asm__(".extern D_L05_001DEC90_003C8890, 8");
extern f32 D_L05_001DEC90_003C8890[2];
__asm__(".extern D_L05_001DECB0_003C8890, 8");
extern f32 D_L05_001DECB0_003C8890[2];
__asm__(".extern D_L05_001DECD0_003C8890, 8");
extern s32 D_L05_001DECD0_003C8890[2];

/* Spawns a class 0x1C33 projectile at a position with a velocity, owner, intended target and
   damage amount, with muzzle particles. Returns the new moby, or 0. */
u8 *func_L05_003C8890(void *owner, void *target, void *position, void *velocity, f32 damage)
{
    V_3C8890 up;
    V_3C8890 unit_velocity;
    u8 *shot;
    u8 *pvars;
    f32 angle;
    s32 i;

    func_003C5180(position, &up, 1);
    shot = func_003C24B0(0x1C33, 0x80);
    if (shot != 0) {
        pvars = *(u8 **)(shot + 0x68);
        *(u16 *)(shot + 0x34) |= 0x100;
        *(s32 *)(pvars + 0x20) = 0xFA;
        shot[0x30] = 0xFF;
        *(s16 *)(shot + 0x32) = 0xFF;
        *(f32 *)(shot + 0x2C) = 0.003f;
        shot[0x20] = 0;
        *(u128_t *)(shot + 0x10) = *(u128_t *)position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(void **)(pvars + 0x34) = target;
        func_L01_00443B88_003C8890(pvars + 0x10, 0.2f, 1.0f);
        angle = func_003824E0(-1000.0f, 1000.0f) * 0.017453292f * 0.020000001f;
        func_0038CF68(pvars + 0x10, pvars + 0x10, func_0038D0B0(angle));
        *(f32 *)(pvars + 0x1C) = func_0038D098(angle);
        *(f32 *)(pvars + 0x2C) = damage;
        *(s32 *)(pvars + 0x28) = 0;
        *(s32 *)(pvars + 0x24) = 0;
        func_0038CF68(&unit_velocity, velocity, 1.0f);
        *(V_3C8890 *)(shot + 0xC0) = unit_velocity;
        func_0038CE90(shot + 0xD0, shot + 0xC0, &up);
        func_0038CF68(shot + 0xD0, shot + 0xD0, 1.0f);
        func_0038CE90(shot + 0xE0, shot + 0xD0, shot + 0xC0);
        *(f32 *)(shot + 0xCC) = *(f32 *)(shot + 0xDC) = *(f32 *)(shot + 0xEC) = 0.0f;
        *(void **)(pvars + 0x30) = owner;
        for (i = 0; i < 4; i++) {
            func_L01_0046B458_003C8890(position, 0xC, D_L05_001DEC90_003C8890[i], D_L05_001DECB0_003C8890[i], D_L05_001DEC70_003C8890[i], 2, 1, &D_001D66B0, 0.0f, 1);
        }
        for (; i < 7; i++) {
            func_L01_00470C78_003C8890(position, 0x11, D_L05_001DEC90_003C8890[i], D_L05_001DECB0_003C8890[i], D_L05_001DEC70_003C8890[i], 2, 2, &D_001D66B0, 0, D_L05_001DECD0_003C8890[i - 4], 6, 1);
        }
    }
    return shot;
}
/* localdecomp:end func_L05_003C8890 */

/* localdecomp:start func_L05_003C8B78 */
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_003CD248_003C8B78(void *, s32, s32, s32, void *);
extern void func_L01_00446BC8(void *, void *, s32, void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern u8 *D_L05_001EA6D8_003C8B78[];
extern s32 D_001D545C;

/* Checks the projectile's path since the previous position. On a hit it damages a valid moby
   (flag 0x4000, not the owner, and of another class unless it is the intended target), otherwise
   plays a sound, and switches the projectile to its removal state. */
void func_L05_003C8B78(u8 *moby, void *previous_position) {
    u8 *pvars;
    u8 *hit_moby;
    s32 hit;
    u8 *position;

    position = moby + 0x10;
    pvars = *(u8 **)(moby + 0x68);
    func_L01_004CB320();
    hit = func_003D3CB0(previous_position, position, 0, moby, 0);
    if (hit != 0) {
        hit_moby = D_L05_001EA6D8_003C8B78[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit != 0) {
        func_L01_003CD248_003C8B78(moby + 0x10, 10, 3, 0, moby);
        hit_moby = D_L05_001EA6D8_003C8B78[0];
        if (hit_moby != 0 && hit_moby != *(u8 **)(pvars + 0x30) && (*(u16 *)(hit_moby + 0x34) & 0x4000) &&
            (*(s16 *)(hit_moby + 0xAA) != *(s16 *)(*(u8 **)(pvars + 0x30) + 0xAA) || hit_moby == *(u8 **)(pvars + 0x34))) {
            if (D_001D545C != 0x14) {
                func_L01_00446BC8(hit_moby, moby, 0x10001, moby + 0x10, *(f32 *)(pvars + 0x2C));
            } else {
                func_L01_00446BC8(hit_moby, moby, 1, moby + 0x10, *(f32 *)(pvars + 0x2C));
            }
        } else {
            func_003A52A0(0, 0, moby);
        }
        moby[0x20] = 2;
    }
}
/* localdecomp:end func_L05_003C8B78 */

/* localdecomp:start func_L05_003C8CE8 */
extern f32 func_0038CEA8(void *);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
__asm__(".extern D_L05_001DECE0, 8");
extern f32 D_L05_001DECE0[2];
__asm__(".extern D_L05_001DECF0, 8");
extern s32 D_L05_001DECF0[2];
__asm__(".extern D_L05_001DED00, 8");
extern s32 D_L05_001DED00[2];
__asm__(".extern D_L05_001DED10, 8");
extern s32 D_L05_001DED10[2];

/* Draw callback for the class 0x1C33 projectile: scrolls its texture offset, advances an angle
   by the speed and draws two billboards. */
void func_L05_003C8CE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 scroll;
    s32 i;
    scroll = *(f32 *)(pvars + 0x24) - 0.1f;
    *(f32 *)(pvars + 0x24) = scroll;
    if (scroll <= -8.0f) {
        *(f32 *)(pvars + 0x24) = scroll + 8.0f;
    }
    *(f32 *)(pvars + 0x28) = *(f32 *)(pvars + 0x28) + func_0038CEA8(pvars);
    for (i = 0; i < 2; i++) {
        func_003D9508(moby + 0x10, D_L05_001DED00[i], D_L05_001DECF0[i], D_L05_001DED10[i], D_L05_001DECE0[i], 0.0f, func_00382538());
    }
}
/* localdecomp:end func_L05_003C8CE8 */
