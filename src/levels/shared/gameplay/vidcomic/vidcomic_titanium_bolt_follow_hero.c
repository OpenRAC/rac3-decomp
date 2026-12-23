#include "common.h"

/* localdecomp:start func_L31_003BD168 */
#include "vu0.h"
extern s32 D_001D545C;
extern u8 D_001BBB18[];
extern u8 D_001426E0[];
extern u8 D_001A4BE0[];
__asm__(".extern D_L31_001DEE28, 4");
extern s32 D_L31_001DEE28;
__asm__(".extern D_L31_001DEE30, 4");
extern f32 D_L31_001DEE30;
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00451F60(s32, s32, s32);
extern s32 func_L01_004527A0(s32);
extern s32 func_L01_004527F0(s32);
extern void func_0039EF28(void);
extern void func_L31_003BD3B0(u8 *);
extern s32 func_0038CAD0(void *);
extern f32 func_0038DB00(f32, f32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);

/* Update of a reward object that starts hidden if already taken: once triggered it shows a
   message, marks itself taken and, when every titanium bolt has been found, unlocks the related
   flag with a second message. It stays beside the hero until the hero does something (+0x360),
   then swings round and disappears. */
void func_L31_003BD168(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 found;
    s32 total;
    u8 *hero;

    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        if (*(s32 *)(vars + 4) < 0 || D_001BBB18[D_001D545C - 5] != 0) {
            func_L01_004450F0(moby, 4, -1);
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_L01_00456250(moby)) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(s32 *)vars = 0;
            func_L01_00451F60(0xC93, -1, 0);
            D_001BBB18[D_001D545C - 5] = 1;
            if (D_001426E0[0xB9] == 0) {
                found = 0;
                total = 0;
                for (i = 0; i < 0x24; i++) {
                    found += func_L01_004527A0(i);
                    total += func_L01_004527F0(i);
                }
                if (found >= total) {
                    D_001426E0[0xB9] = 1;
                    func_0039EF28();
                    func_L01_00451F60(0x12B0, -1, 0);
                }
            }
        }
        func_L31_003BD3B0(moby);
        hero = D_001A4BE0;
        if (*(s32 *)(hero + 0x360) != 0 && *(s32 *)(hero + 0x35C) == 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(vars + 8) = D_L31_001DEE28;
        }
        func_L31_003BD3B0(moby);
        if (func_0038CAD0(vars + 8)) {
            f32 error = func_0038DB00(*(f32 *)vars, D_L31_001DEE30);
            if (fabs_asm(error) < 0.031415927f) {
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
            *(u16 *)(moby + 0x34) |= 2;
        }
        break;
    }
}
/* localdecomp:end func_L31_003BD168 */

/* localdecomp:start func_L31_003BD3B0 */
#include "vu0.h"
extern f32 D_L31_001DEE1C;
__asm__(".extern D_L31_001DEE1C, 4");
extern f32 D_L31_001DEE20;
__asm__(".extern D_L31_001DEE20, 4");
extern f32 D_L31_001DEE24;
__asm__(".extern D_L31_001DEE24, 4");
extern s32 D_L31_001DEE28;
__asm__(".extern D_L31_001DEE28, 4");
extern f32 D_L31_001DEE2C;
__asm__(".extern D_L31_001DEE2C, 4");
extern f32 D_L31_001DEE30;
__asm__(".extern D_L31_001DEE30, 4");
extern f32 D_L31_001DEE34;
__asm__(".extern D_L31_001DEE34, 4");
extern f32 D_L31_001DEE38;
__asm__(".extern D_L31_001DEE38, 4");
extern s32 D_L31_001DEE3C;
__asm__(".extern D_L31_001DEE3C, 4");
extern s32 D_L31_001DEE40;
__asm__(".extern D_L31_001DEE40, 4");
extern f32 D_L31_001DEE44;
__asm__(".extern D_L31_001DEE44, 4");
extern f32 D_L31_001DEE48;
__asm__(".extern D_L31_001DEE48, 4");
extern f32 D_L31_001DEE4C;
__asm__(".extern D_L31_001DEE4C, 4");
extern s32 D_L31_001DEE50;
__asm__(".extern D_L31_001DEE50, 4");
extern f32 D_L31_001DEE54;
__asm__(".extern D_L31_001DEE54, 4");
extern f32 D_L31_001DEE58;
__asm__(".extern D_L31_001DEE58, 4");
extern f32 D_L31_001DEE5C;
__asm__(".extern D_L31_001DEE5C, 4");
extern u8 D_1A4C60[];
typedef struct {
    u8 pad0[0x24];
    f32 scale;
} C_003BD3B0;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    C_003BD3B0 *pclass;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    f32 *pvar;
    u8 pad6C[0xF0 - 0x6C];
    f32 rx;
    f32 ry;
    f32 rz;
} M_003BD3B0;
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L01_00448690(void *, s32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L30_0034CE78(u8 *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_0046C470(void *, void *, s32, s32, s32, s32, s32, s32, f32);

/* Holds the object at an orbiting position next to the hero, easing its angle, distance and
   size, and emits sparkle particles around it. */
void func_L31_003BD3B0(u8 *moby_ptr) {
    M_003BD3B0 *moby = (M_003BD3B0 *)moby_ptr;
    vu0_v4 offset;
    vu0_v4 up_axis;
    vu0_v4 back_axis;
    vu0_v4 spark_pos;
    vu0_v4 spark_velocity;
    vu0_v4 jitter;
    f32 *vars = moby->pvar;
    f32 distance;
    f32 turn;
    f32 size;
    s32 i;

    if (moby->state == 2) {
        distance = D_L31_001DEE1C;
        vars[0] = func_0038DAB8(vars[0], D_L31_001DEE2C);
    } else {
        distance = func_003C4088(D_L31_001DEE20, D_L31_001DEE1C,
                          (f32)((s32 *)vars)[2] / (f32)(D_L31_001DEE28 + 1));
        if (((s32 *)vars)[2] == 0) {
            turn = fabs_asm(func_0038DB00(vars[0], D_L31_001DEE30));
            if (1.5707964f < turn) {
                turn = 1.5707964f;
            } else if (turn < -1.5707964f) {
                turn = -1.5707964f;
            }
            turn /= 1.5707964f;
            func_L01_00448690(vars, 1, D_L31_001DEE30, D_L31_001DEE2C * turn);
        } else {
            vars[0] = func_0038DAB8(vars[0], D_L31_001DEE2C);
        }
    }
    moby->scale = func_003C4088(1.0f, D_L31_001DEE24, distance / D_L31_001DEE1C) *
                         moby->pclass->scale;
    qzero(&back_axis);
    qzero(&up_axis);
    up_axis.z = 1.0f;
    back_axis.y = -1.0f;
    func_0038D890(&offset, &back_axis, &up_axis, D_L31_001DEE38);
    func_0038D890(&offset, &offset, &back_axis, vars[0]);
    func_0038CF68(&offset, &offset, distance);
    vec_add_ba(&moby->pos, D_1A4C60, &offset);
    moby->pos.z += func_L30_0034CE78(*(u8 **)(D_1A4C60 + 0x2540)) * 2;
    moby->rx = func_0038DAB8(moby->rx, D_L31_001DEE34);
    moby->ry = -vars[0];
    func_0038CE20(&spark_pos, moby, 0.0009765625f);
    func_L01_00443B88(&spark_velocity, D_L31_001DEE4C, D_L31_001DEE48);
    size = D_L31_001DEE44;
        size *= moby->scale;
        size /= moby->pclass->scale;
    func_L01_0046C470(&spark_pos, &spark_velocity, D_L31_001DEE40, D_L31_001DEE3C, func_00382468(0xFF) & 0xFF, 0, 0x40, 0, size);
    for (i = 0; i < 3; i++) {
        func_L01_00443B88(&jitter, D_L31_001DEE5C, D_L31_001DEE58);
        vec_add_ab(&spark_velocity, &spark_velocity, &jitter);
        size = D_L31_001DEE54;
        size *= moby->scale;
        size /= moby->pclass->scale;
        func_L01_0046C470(&spark_pos, &spark_velocity, D_L31_001DEE50, D_L31_001DEE3C, func_00382468(0xFF) & 0xFF, 0, 0x40, 0, size);
    }
}
/* localdecomp:end func_L31_003BD3B0 */
