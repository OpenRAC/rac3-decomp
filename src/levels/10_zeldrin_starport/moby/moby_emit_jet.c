#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_00359EA0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_359EA0;
typedef struct { u8 pad0[0x10]; u8 *f10; } S_359EA0;
__asm__(".extern D_L10_001DD760, 4");
__asm__(".extern D_L10_001DD768, 4");
__asm__(".extern D_L10_001DD76C, 4");
__asm__(".extern D_L10_001DD770, 4");
__asm__(".extern D_L10_001DD774, 4");
__asm__(".extern D_L10_001DD778, 4");
__asm__(".extern D_L10_001DD77C, 4");
__asm__(".extern D_L10_001DD780, 4");
__asm__(".extern D_L10_001DD784, 4");
__asm__(".extern D_L10_001DD788, 4");
__asm__(".extern D_L10_001DD78C, 4");
extern s32 D_L10_001DD760;
extern s32 D_L10_001DD768;
extern s32 D_L10_001DD76C;
extern s32 D_L10_001DD770;
extern s32 D_L10_001DD774;
extern s32 D_L10_001DD778;
extern f32 D_L10_001DD77C;
extern f32 D_L10_001DD780;
extern f32 D_L10_001DD784;
extern f32 D_L10_001DD788;
extern f32 D_L10_001DD78C;
extern S_359EA0 D_L10_0021EB98;
extern void func_00382580(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00470668(void *, void *, s32, f32);

/* Emits one frame of a jet from pos along direction, sized and sped by scale: several spinning
   sprites with randomized velocity and, one time in six, a glare streak. The sprites fade out
   over the last 50 frames of the moby's timer (pvars+0). */
void func_L10_00359EA0(u8 *moby, void *pos, void *direction, f32 scale) {
    V4_359EA0 origin;
    V4_359EA0 velocity;
    s32 frames_left;
    u8 alpha;
    s32 i;
    s32 color;
    s32 life;
    s32 spin;
    f32 start_size;
    f32 end_size;
    u8 *particle;

    {
        s32 *tp = *(s32 **)(moby + 0x68);
        origin = *(V4_359EA0 *)pos;
        frames_left = *tp;
    }
    if (frames_left < 50) {
        alpha = (s32)((f32)frames_left * 127.0f / 50.0f);
    } else {
        alpha = 0x7F;
    }
    for (i = 0; i < D_L10_001DD760; i++) {
        func_00382580(&velocity, D_L10_001DD784 * scale * 0.5f, D_L10_001DD784 * scale);
        vec_add_ab(&velocity, &velocity, direction);
        func_0038CF68(&velocity, &velocity, func_003824E0(D_L10_001DD788 * 0.5f * scale, D_L10_001DD788 * scale) * 0.020000001f);
        if (func_00382468(4) != 0) {
            color = D_L10_001DD778;
        } else {
            color = D_L10_001DD770;
        }
        life = (D_L10_001DD768 * 5 + 2) / 6;
        color |= alpha << 24;
        spin = func_00382498(-2, 2);
        start_size = D_L10_001DD77C * scale * 210000.0f;
        end_size = D_L10_001DD780 * scale * 210000.0f;
        particle = func_L01_00475C60(&origin, &velocity, life, spin, color, D_L10_001DD774, 0, start_size, end_size,
                              func_003824E0(D_L10_001DD78C * 0.3f, D_L10_001DD78C));
        if (particle != 0) {
            particle[2] = *D_L10_0021EB98.f10;
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
        }
    }
    if (func_00382468(6) == 0) {
        func_L01_00470668(&origin, &velocity, (func_00382498(D_L10_001DD76C - 5, D_L10_001DD76C) * 5 + 2) / 6, func_003824E0(40.0f, 80.0f) * 0.00040000002f);
    }
}
/* localdecomp:end func_L10_00359EA0 */

/* localdecomp:start func_L10_0035A158 */
typedef int u128_t_35A158 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_35A158;
__asm__(".extern D_L10_001DD764, 4");
extern s32 D_L10_001DD764;
extern u8 D_001A30B0[];
extern u8 D_L10_001D66B0[8];
extern void func_L10_00359EA0(u8 *, void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CAD0(void *);

/* Update for a breakable object that vents when damaged: it throws debris, drops bolts, is
   probably hidden, and then emits jets from two points above and below it with a looping sound
   until its timer runs out, when it deletes itself. */
void func_L10_0035A158(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_35A158 down_direction;
    V4_35A158 up_direction;
    V4_35A158 upper_point;
    V4_35A158 lower_point;
    V4_35A158 offset;
    u128_t_35A158 zero;
    f32 scale_ratio;
    s32 sound_slot_index;
    u8 *slot;

    /* States: 0 set up, 1 waiting for damage, 2 venting, 3 finished. */
    switch (moby[0x20]) {
    case 0: {
        s32 t = (D_L10_001DD764 * 5 + 2) / 6;
        pvars[2] = -1;
        pvars[0] = t;
        func_L01_004450F0(moby, 1, -1);
        break;
    }
    case 1:
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_003A52A0(0, 0, moby);
            func_L01_00451FE0(moby, 0x7FF, D_L10_001D66B0, 2.0f, 0xFF, 0xB4, 0, 3.5f, 2.0f, 0, 4.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3);
            moby[0x31] = 0;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 1;
            func_L01_00451E78(moby, 1, 0.0f);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        {
            s32 playing_slot = pvars[2];
            if (playing_slot == -1 || *(u8 **)((slot = D_001A30B0 + (playing_slot << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
                pvars[2] = func_003A52A0(1, 4, moby);
            }
        }
        zero = 0;
        *(u128_t_35A158 *)&down_direction = zero;
        *(u128_t_35A158 *)&up_direction = zero;
        *(u128_t_35A158 *)&upper_point = zero;
        *(u128_t_35A158 *)&lower_point = zero;
        down_direction.z = -1.0f;
        up_direction.z = 1.0f;
        upper_point.z = 3.0f;
        lower_point.z = -4.15f;
        scale_ratio = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        func_0038CE20(&offset, &upper_point, scale_ratio);
        vec_add_ab(&upper_point, &offset, moby + 0x10);
        func_0038CE20(&offset, &lower_point, scale_ratio);
        vec_add_ab(&lower_point, &offset, moby + 0x10);
        func_L10_00359EA0(moby, &upper_point, &down_direction, scale_ratio);
        func_L10_00359EA0(moby, &lower_point, &up_direction, scale_ratio);
        if (func_0038CAD0(pvars) != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        sound_slot_index = pvars[2];
        if (sound_slot_index != -1) {
            slot = D_001A30B0 + (sound_slot_index << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                func_003A4F28(sound_slot_index);
            }
        }
        pvars[2] = -1;
        func_003C2880(moby);
        return;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_0035A158 */
