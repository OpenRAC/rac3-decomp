#include "common.h"

/* declared by functions of L34_0034F718.c, which this file was cut from */
extern s32 func_0038CAD0(void *);

/* localdecomp:start func_L34_00350360 */
#include "vu0.h"

extern f32 D_001DD718;
extern f32 D_001DD71C;
__asm__(".extern D_001DD718, 4");
__asm__(".extern D_001DD71C, 4");
extern u8 *D_001A71A0[];
extern f32 D_001A4C60[];
extern void func_L24_0043C3B0(u8 *, s32, s32, s32, f32, f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_0044ABD0(void *, void *);
extern void func_L01_004AA760(s32, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L03_0043FC00(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void func_003C4A40(void *, void *);
extern void func_003C56E0(void *, void *, void *, s32, s32);
extern void func_0038CFB8(void *, void *, f32);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Hit handling of the armed enemy: picks its aim target, then applies any damage taken. When
   health (pvars+0x50) runs out it explodes and throws debris (state 0x42), otherwise it flashes
   and is knocked back (state 8). */
void func_L34_00350360(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    u8 *attacker;
    f32 health;
    vu0_v4 tmp_vec;
    vu0_v4 offset;
    vu0_v4 debris_vec;
    vu0_v4 *position;
    vu0_v4 *debris_velocity;
    vu0_v4 *push;
    u8 *flash;

    func_L24_0043C3B0(moby, -1, 0, 0, D_001DD718, D_001DD71C);
    pvars = *(u8 **)(moby + 0x68);
    hit = (u8 *)func_L01_00447490(moby, 0x10000, 0);
    func_0038CAD0(pvars + 0x25C);
    flash = pvars + 0x180;
    func_L01_0044ABD0(moby, flash);
    if (hit == 0) {
        return;
    }
    if (0.0f < *(f32 *)(hit + 0x2C)) {
        attacker = *(u8 **)(hit + 0x20);
        if (*(s32 *)(pvars + 0x25C) != 0) {
            if (attacker == 0 || attacker == D_001A71A0[0]) {
                goto end;
            }
        }
        if (attacker != 0) {
            if (*(s16 *)(attacker + 0xAA) == 0x15AD || *(s16 *)(attacker + 0xAA) == 0x13A1) {
                goto end;
            }
        }
        if (moby[0x20] == 0x42) {
            goto end;
        }
        *(s32 *)(pvars + 0x25C) = 12;
        func_L01_004AA760(0, moby);
        func_L01_004AA760(4, moby);
        func_L01_004AA760(5, moby);
        health = *(f32 *)(pvars + 0x50) - *(f32 *)(hit + 0x2C);
        *(f32 *)(pvars + 0x50) = health;
        if (health <= 0.0f) {
            func_003A52A0(3, 0, moby);
            position = &tmp_vec;
            *position = *(vu0_v4 *)(moby + 0x10);
            tmp_vec.z += 1.0f;
            func_0038CF68(&offset, moby + 0xC0, -0.75f);
            vec_add_ab(position, position, &offset);
            func_L01_003303B8(position, 1, 25, 20, 20, 20, 45, 2, 0.57f, 0.0f, 0.0f, 2.0f,
                1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            debris_velocity = &debris_vec;
            func_0038CF68(debris_velocity, hit + 0x10, 0.0800000057f);
            func_L03_0043FC00((s32)moby, 0xFF, (u8 *)debris_velocity, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
            func_003A52A0(1, 0, moby);
            func_L01_004450F0(moby, 0x42, -1);
        } else {
            func_003A52A0(2, 0, moby);
            pvars[0x187] = 0xFF;
            func_003C4A40(moby, flash);
            func_L01_004450F0(moby, 8, -1);
            push = &tmp_vec;
            qzero(push);
            push->x = *(f32 *)(moby + 0x10) - D_001A4C60[0];
            func_0038CF68(push, push, 0.140000015f);
            func_003C56E0(moby, pvars + 0x190, push, 2, -1);
            tmp_vec.y = 0.0f;
            func_0038CFB8(push, push, 0.380000025f);
            *(f32 *)(pvars + 0x210) = push->x;
            *(f32 *)(pvars + 0x214) = 0.0f;
            *(f32 *)(pvars + 0x218) = 0.0400000028f;
        }
    }
end:
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L34_00350360 */
