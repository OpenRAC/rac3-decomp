#include "common.h"
#include "vu0.h"

__asm__(".extern D_L03_001DC4B0, 4");

/* localdecomp:start func_L03_00300AD8 */
extern s32 D_L01_001D6694;
extern s32 D_L01_001D673C;
extern s32 D_001A71A4[];
extern u8 D_001BBC40[];
extern s32 D_001D545C;
extern char *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 4");
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern void func_L03_003DA010(s32);
extern void func_L01_00451290(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, s32);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L03_003DA148(s32, void *);
extern s32 func_L03_003F6A80(void *, void *, void *, s32, s32);
extern s32 func_L01_00459590(void *, void *, f32);
extern void func_L01_004048D0_00300AD8(void *, void *);
extern void func_L03_00300DA0(u8 *);
extern void func_L03_00300F50(u8 *);

/* Updates a moby that is hidden while a progress flag is set and its linked moby is alive; once
   shown it spins (for some classes) and draws an energy effect when near the view. pvars +0x30
   is the flag index (-1 for none) and +0x3C the linked moby's index. */
void func_L03_00300AD8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 tmp;
    vu0_v4 rotation[3];
    u8 *linked;
    s32 flag_index;
    s32 linked_index;
    u16 flags;
    s16 class_id;
    if (D_L01_001D6694 == 2) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        flags = *(u16 *)(moby + 0x34) | 0x1000;
        *(u16 *)(moby + 0x34) = flags;
        flag_index = *(s32 *)(pvars + 0x30);
        if (flag_index == -1) {
            s32 c = *(s32 *)(pvars + 0x3C);
            if (c == flag_index) goto init;
            linked = D_L03_001DF99C + (c << 8);
            if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) goto init;
        }
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x34) = flags | 0x41;
        moby[0x20] = 2;
        break;
    init:
        func_L01_0043B9E8(moby, 0xC0, 0xC0, 0xC0);
        func_L03_003DA010(0);
        if (D_L01_001D673C != 0) {
            *(u16 *)(moby + 0x34) |= 0x100;
            func_L01_00451290(moby, &tmp, 1);
            func_L01_004515D8(moby + 0xC0, &tmp, 0);
        }
        moby[0x20] = 1;
        break;
    case 1:
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0x323 || class_id == 0x19C4 || class_id == 0x2F6) {
            if (D_L01_001D673C != 0) {
                qzero(&tmp);
                tmp.z = 0.0628318563f;
                func_0038D308(rotation, &tmp);
                func_0038D5F0(moby + 0xC0, moby + 0xC0, rotation);
            } else {
                *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.0628318563f);
            }
        }
        if (D_001A71A4[0] != 0x2B) {
            func_L03_003DA148(0, moby);
        }
        break;
    case 2:
        if (D_001BBC40[*(s32 *)(pvars + 0x30) + D_001D545C * 16] == 0) {
            linked_index = *(s32 *)(pvars + 0x3C);
            if (linked_index == -1) break;
            linked = D_L03_001DF99C + (linked_index << 8);
            if (linked != 0 && linked[0x20] != 0xFE && linked[0x20] != 0xFD) break;
        }
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x1000) & 0xFFBE;
        func_L03_003F6A80(moby, moby + 0x10, moby + 0xF0, 0, 0);
        *(s32 *)(pvars + 0x30) = -1;
        moby[0x20] = 0;
        break;
    }
    *(vu0_q *)&tmp = *(vu0_q *)(moby + 0x10);
    tmp.w = 2.0f;
    if (func_L01_00459590(&tmp, 0, 64.0f) > 0) {
        if (*(s16 *)(moby + 0xAA) != 0x2F6) {
            func_L01_004048D0_00300AD8(func_L03_00300DA0, moby);
        } else {
            func_L01_004048D0_00300AD8(func_L03_00300F50, moby);
        }
    }
}
/* localdecomp:end func_L03_00300AD8 */

/* localdecomp:start func_L03_00300DA0 */
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038D328(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D9740(void *, s32, s32, s32, s32, f32);
extern s32 D_L03_001DC4B0;

/* Draws the moby's scrolling ring effect at both ends of its axis (the direction at +0xD0).
   pvars +0x40 is the scroll phase, wrapping at 7. */
void func_L03_00300DA0(u8 *moby) {
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 axis;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 phase;
    if (pvars == 0 || moby[0x31] == 0) {
        return;
    }
    phase = *(f32 *)(pvars + 0x40) + 0.1f;
    *(f32 *)(pvars + 0x40) = phase;
    if (phase >= 7.0f) {
        *(f32 *)(pvars + 0x40) = phase - 7.0f;
    }
    *(vu0_q *)&axis = *(vu0_q *)(moby + 0xD0);
    angles.x = 0.0f;
    angles.y = -func_0038D160(func_0038CED8(&axis), axis.z) + -1.5707964f;
    angles.z = func_0038D160(axis.x, axis.y);
    angles.w = 1.0f;
    func_0038D328(matrix, &angles);
    func_0038CE20(&axis, &axis, 2.5f);
    vec_add_ba(&matrix[3], moby + 0x10, &axis);
    func_0038CE20(&matrix[2], &matrix[2], 2.5f);
    func_003D9740(matrix, D_L03_001DC4B0, 0x80084010, 5, 1, *(f32 *)(pvars + 0x40));
    func_0038CE20(&matrix[2], &matrix[2], -1.0f);
    *(vu0_q *)&axis = *(vu0_q *)(moby + 0xD0);
    func_0038CE20(&axis, &axis, -2.5f);
    vec_add_ab(&matrix[3], moby + 0x10, &axis);
    func_003D9740(matrix, D_L03_001DC4B0, 0x80084010, 5, 1, *(f32 *)(pvars + 0x40));
}
/* localdecomp:end func_L03_00300DA0 */

/* localdecomp:start func_L03_00300F50 */
__asm__(".extern D_L03_001DC4B4, 4");
extern f32 D_L03_001DC4B4;

/* Draws the moby's scrolling ring effect at its position, with more rings and a tunable size.
   pvars +0x40 is the scroll phase, wrapping at 7. */
void func_L03_00300F50(u8 *moby) {
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 axis;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 phase;
    if (pvars == 0 || moby[0x31] == 0) {
        return;
    }
    phase = *(f32 *)(pvars + 0x40) + 0.1f;
    *(f32 *)(pvars + 0x40) = phase;
    if (phase >= 7.0f) {
        *(f32 *)(pvars + 0x40) = phase - 7.0f;
    }
    *(vu0_q *)&axis = *(vu0_q *)(moby + 0xD0);
    angles.x = 0.0f;
    angles.y = -func_0038D160(func_0038CED8(&axis), axis.z) + -1.5707964f;
    angles.z = func_0038D160(axis.x, axis.y);
    angles.w = 1.0f;
    func_0038D328(matrix, &angles);
    func_0038CE20(&axis, &axis, D_L03_001DC4B4);
    *(vu0_q *)&matrix[3] = *(vu0_q *)(moby + 0x10);
    func_0038CE20(&matrix[2], &matrix[2], D_L03_001DC4B4);
    func_003D9740(matrix, D_L03_001DC4B0, 0x80084010, 10, 1, *(f32 *)(pvars + 0x40));
}
/* localdecomp:end func_L03_00300F50 */
