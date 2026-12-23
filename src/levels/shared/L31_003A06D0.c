#include "common.h"

/* localdecomp:start func_L31_003A06D0 */
#include "vu0.h"
extern f32 D_L31_001DE740; __asm__(".extern D_L31_001DE740, 4");
extern f32 D_L31_001DE744; __asm__(".extern D_L31_001DE744, 4");
extern f32 D_L31_001DE74C; __asm__(".extern D_L31_001DE74C, 4");
extern f32 D_L31_001DE754; __asm__(".extern D_L31_001DE754, 4");
extern f32 D_L31_001DE758; __asm__(".extern D_L31_001DE758, 4");
extern s32 D_L31_001DE6E0; __asm__(".extern D_L31_001DE6E0, 4");
extern s32 D_L31_001DE6E4; __asm__(".extern D_L31_001DE6E4, 4");
extern u8 D_L31_001E9180[];
extern u8 D_001A30B0[];
extern s32 func_L01_00456250(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038DB48(f32);
extern s32 func_L01_004561B8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_003FB640(void *, f32, s32, void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00456230(void *, s32);
extern void func_L31_003A0D30(u8 *);
extern void func_L31_003A11E0(u8 *);
extern void func_L31_003A1270(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L31_003A0C88(u8 *);
extern s32 func_L31_003A12B0(void *m, void *a, void *b, void *c, s32 i4, s32 i5, s32 i6, s32 i7, s32 i8, f32 x, f32 y, f32 z);

/* Update of the vid-comic shot (class 0x18C5): flies under its acceleration, damaging what it
   passes, and bursts when it hits something or its timer runs out. A primary shot then throws
   off a fan of small shots before the moby is removed. */
void func_L31_003A06D0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 next_pos;
    f32 radius = D_L31_001DE740;
    f32 end_radius;
    if (*(s32 *)(vars + 0x3C) == 0) {
        radius *= *(f32 *)(vars + 0x60);
    }
    end_radius = D_L31_001DE744;
    if (*(s32 *)(vars + 0x3C) == 0) {
        end_radius *= *(f32 *)(vars + 0x60);
    }
    switch (moby[0x20]) {
    case 0:
        func_L31_003A11E0(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1: {
        s32 sound_slot;
        u8 *sound;
        if (func_L01_00456250(moby)) {
            func_L01_004450F0(moby, 2, -1);
        }
        func_L31_003A0D30(moby);
        *(f32 *)(moby + 0xF0) = func_0038DB48(0.0f);
        *(f32 *)(moby + 0xF8) = -1.5707964f;
        func_L01_0043B9E8(moby, 0xFF, 0xFF, 0xFF);
        sound_slot = *(s32 *)(vars + 0x34);
        if (sound_slot == -1 || *(u8 **)((sound = D_001A30B0 + (sound_slot << 7)) + 0xDC) != moby || sound[0xD0] == 0) {
            *(s32 *)(vars + 0x34) = func_003A52A0(1, 4, moby);
        }
        break;
    }
    case 2: {
        s32 sound_slot;
        u8 *sound;
        if (func_L01_004561B8(moby) && moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, 4);
        }
        *(u16 *)(moby + 0x96) += 1;
        *(f32 *)(vars + 0x10) += *(f32 *)(vars + 0x20);
        *(f32 *)(vars + 0x18) += *(f32 *)(vars + 0x24);
        vec_add_ba(&next_pos, moby + 0x10, vars + 0x10);
        if (func_L01_003FB640(&next_pos, radius, 0x12, moby) != 0 || func_0038CAD0(vars + 0x28) != 0) {
            u8 *g = D_L31_001E9180;
            if (*(s32 *)(g + 0x18) != 0) {
                *(s32 *)(vars + 0x40) = *(s32 *)(g + 0x18);
            }
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(g + 0x20);
            func_L01_004450F0(moby, 3, -1);
        } else {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&next_pos;
        }
        if (*(s32 *)(vars + 0x3C) != 0) {
            func_L01_00446780(moby, moby + 0x10, 1, 0, 1, 0, radius, *(f32 *)(vars + 0x2C), 1.0f);
        }
        func_L31_003A0D30(moby);
        if (*(f32 *)(vars + 0x18) == 0.0f) {
            break;
        }
        if (*(f32 *)(vars + 0x10) == 0.0f) {
            *(f32 *)(moby + 0xF0) = 0.0f;
        } else {
            *(f32 *)(moby + 0xF0) = func_0038D160(*(f32 *)(vars + 0x10), *(f32 *)(vars + 0x18));
            *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0),
                                               *(f32 *)(vars + 0x10) < 0.0f ? D_L31_001DE754 : D_L31_001DE758);
        }
        *(f32 *)(moby + 0xF8) = -1.5707964f;
        func_L01_0043B9E8(moby, 0xFF, 0xFF, 0xFF);
        sound_slot = *(s32 *)(vars + 0x34);
        if (sound_slot == -1 || *(u8 **)((sound = D_001A30B0 + (sound_slot << 7)) + 0xDC) != moby || sound[0xD0] == 0) {
            *(s32 *)(vars + 0x34) = func_003A52A0(1, 4, moby);
        }
        break;
    }
    case 3: {
        vu0_v4 spread_velocity, spread_accel, up_axis;
        u8 *carrier_motion = 0;
        u8 *hit_moby = *(u8 **)(vars + 0x40);
        s32 i;
        f32 blend;
        if (hit_moby != 0 && (*(u16 *)(hit_moby + 0x34) & 0x20)) {
            carrier_motion = *(u8 **)(*(u8 **)(hit_moby + 0x68) + 8);
        }
        if (func_L01_004561B8(moby)) {
            if (*(s32 *)(vars + 0x3C) != 0) {
                func_003A52A0(0, 0, moby);
            }
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            *(s32 *)(vars + 0x28) = D_L31_001DE6E4;
            if (*(s32 *)(vars + 0x3C) != 0) {
                for (i = 0; i < D_L31_001DE6E0; i++) {
                    vu0_v4 *velocity = &spread_velocity;
                    vu0_v4 *axis = &up_axis;
                    *(vu0_q *)&up_axis = 0;
                    up_axis.y = 1.0f;
                    up_axis.w = 1.0f;
                    func_0038CF68(velocity, vars + 0x10, *(f32 *)(vars + 0x38));
                    blend = func_003C4088(2.0420351f, 4.2411504f, (f32)i / (f32)D_L31_001DE6E0);
                    func_0038D890(velocity, velocity, axis, blend);
                    if (carrier_motion != 0) {
                        vec_add_ab(velocity, velocity, carrier_motion + 0x10);
                    }
                    func_0038CE20(&next_pos, velocity, D_L31_001DE74C);
                    vec_add_ba(&next_pos, moby + 0x10, &next_pos);
                    qzero(&spread_accel);
                    spread_accel.x = *(f32 *)(vars + 0x20);
                    spread_accel.z = *(f32 *)(vars + 0x24);
                    func_L01_00456230((void *)func_L31_003A12B0(*(void **)(vars + 0x30), velocity, &next_pos, &spread_accel,
                                                        *(s32 *)(vars + 0x44), *(s32 *)(vars + 0x48),
                                                        *(s32 *)(vars + 0x4C), *(s32 *)(vars + 0x50), 0,
                                                        1.0f, *(f32 *)(vars + 0x38), *(f32 *)(vars + 0x60)), 1);
                }
            }
        }
        if (carrier_motion != 0) {
            vec_add_ab(moby + 0x10, moby + 0x10, carrier_motion + 0x10);
            if (*(f32 *)(carrier_motion + 0x18) < 0.0f) {
                *(f32 *)(moby + 0x18) -= *(f32 *)(carrier_motion + 0x18);
            }
        }
        blend = (f32)(D_L31_001DE6E4 - *(s32 *)(vars + 0x28)) / (f32)D_L31_001DE6E4;
        func_L31_003A0D30(moby);
        if (*(s32 *)(vars + 0x3C) != 0) {
            blend = func_003C4088(radius, end_radius, 1.0f - blend);
            func_L01_00446780(moby, moby + 0x10, 1, 0, 1, 0, blend, 20.0f, 1.0f);
        }
        if (func_0038CAD0(vars + 0x28)) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    }
    case 4:
        func_L31_003A1270(moby);
        return;
    }
    if (*(s32 *)(vars + 0x3C) > 0) {
        func_L31_003A0C88(moby);
    }
}
/* localdecomp:end func_L31_003A06D0 */
