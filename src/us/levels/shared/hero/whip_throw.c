/* NTSC-U counterpart of func_L01_004F5AE8 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_L01_0050D1A0(void *, void *, f32);
typedef int s128_004ECCD8 __attribute__((mode(TI)));
typedef struct {
    u8 pad[128];
    s128_004ECCD8 out;
    u8 pad2[9972 - 144];
    s32 idx;
    s32 count;
} St_004ECCD8;
extern St_004ECCD8 D_001A4BE0;
#include "vu0.h"
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
#include "vu0.h"
extern void func_L01_0050D1A0(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
#include "vu0.h"
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
#include "vu0.h"
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
extern St_004ECCD8 D_001A4BE0;
extern St_004ECCD8 D_001A4BE0;
extern St_004ECCD8 D_001A4BE0;
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
#include "vu0.h"
extern void func_L01_0050D1A0(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
typedef struct { vu0_v4 position; f32 pad10, pitch, yaw; } Camera_004F5730;
extern Camera_004F5730 D_L01_001E2AC0;
extern s32 D_L01_001DBD3C_004F1CE0 __attribute__((section(".sdata")));
extern void func_L01_0044B090(void *, void *);
extern void func_L01_0044B0B8(void *, s32, s32, f32);

/* localdecomp:start func_L01_004F1CE0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x184]; f32 speed;
    u8 pad188[0x1B8-0x188]; s32 timer;
    u8 pad1BC[0x298-0x1BC]; f32 wall_height; f32 pad29C; f32 wall_normal; u8 blocked;
    u8 pad2A5[0xBE4-0x2A5]; f32 yaw, pitch;
    u8 padBEC[0x1200-0xBEC]; u8 *moby;
    u8 pad1204[0x121A-0x1204]; u8 active;
    u8 pad121B[0x1228-0x121B]; s32 trigger;
    u8 pad122C[0x16B0-0x122C]; s32 camera;
    u8 pad16B4[0x1CE0-0x16B4]; u8 effect_state[0x30];
    u8 pad1D10[0x25C0-0x1D10]; u8 *hero_moby; s32 state;
} Hero_004F5AE8;
extern s32 D_L01_001DBD3C_004F1CE0;
__asm__(".extern D_L01_001DBD3C_004F1CE0, 4");
void func_L01_004F1CE0(void) {
    extern void func_L01_0050D8F8(s32, s32);
    extern s32 func_L01_004F1928(void);
    extern f32 func_00389380(f32, f32);
    extern u8 *func_003BCFB0(s32, s32);
    extern void func_L01_00452E70(u8 *, u8 *);
    extern void func_L01_004A6DF8(u8 *, s32);
    extern void func_L01_0050D1A0(void *, void *, f32);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern void func_00388BD0(void *, void *);
    extern void func_00388EB8(void *, void *, void *);
    extern void func_003BF360(void *, void *);
    extern void func_L01_0044B090(void *, void *);
    extern void func_L01_0044B0B8(void *, s32, s32, f32);
    vu0_v4 rotation;
    vu0_v4 matrix[3], camera_matrix[3];
    s32 aiming;
    u8 *vars, *moby, *effect_vars;
    if ((*(Hero_004F5AE8 *)&D_001A4BE0).active) return;
    func_L01_0050D8F8(-1, 1);
    D_L01_001DBD3C_004F1CE0 = 0;
    if ((*(Hero_004F5AE8 *)&D_001A4BE0).camera == 2) aiming = 1; else aiming = 0;
    if ((*(Hero_004F5AE8 *)&D_001A4BE0).state == 1 || (*(Hero_004F5AE8 *)&D_001A4BE0).state == 29) {
        if ((*(Hero_004F5AE8 *)&D_001A4BE0).timer >= 21) aiming = 1; else aiming = 0;
    }
    if (aiming && !func_L01_004F1928()) {
        (*(Hero_004F5AE8 *)&D_001A4BE0).yaw = D_L01_001E2AC0.yaw;
        (*(Hero_004F5AE8 *)&D_001A4BE0).pitch = func_00389380(-D_L01_001E2AC0.pitch, 0.12217304855585098f);
    }
    moby = (*(Hero_004F5AE8 *)&D_001A4BE0).moby;
    if ((*(Hero_004F5AE8 *)&D_001A4BE0).trigger == 127) {
        vars = *(u8 **)(moby + 0x68);
        *(u8 **)(vars + 0x20) = func_003BCFB0(71, 0x80);
        func_L01_00452E70(*(u8 **)(vars + 0x20), moby);
        moby = *(u8 **)(vars + 0x20);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004A6DF8(moby, 1);
        (*(Hero_004F5AE8 *)&D_001A4BE0).active = 1;
        moby[0x20] = 10;
        effect_vars = *(u8 **)(moby + 0x68);
        if ((*(Hero_004F5AE8 *)&D_001A4BE0).wall_height < 1.2f && (*(Hero_004F5AE8 *)&D_001A4BE0).wall_normal > 0.6632251143455505f && !(*(Hero_004F5AE8 *)&D_001A4BE0).blocked)
            *(s16 *)(effect_vars + 0x76) = 1;
        {
            u8 *dir = effect_vars + 0x40;
            qzero(effect_vars + 0x40);
            if (!aiming) func_L01_0050D1A0(dir, dir, 1.0f);
            else func_0037E4B8(dir, 1.0f, (*(Hero_004F5AE8 *)&D_001A4BE0).yaw, (*(Hero_004F5AE8 *)&D_001A4BE0).pitch);
        }
        qzero(&rotation);
        func_00388BD0(matrix, &rotation);
        if (aiming) {
            rotation.x = D_L01_001E2AC0.pad10;
            rotation.y = D_L01_001E2AC0.pitch;
            rotation.z = D_L01_001E2AC0.yaw;
            func_00388BD0(camera_matrix, &rotation);
            func_00388EB8(matrix, camera_matrix, matrix);
        } else func_00388EB8(matrix, (*(Hero_004F5AE8 *)&D_001A4BE0).hero_moby + 0xC0, matrix);
        func_003BF360(matrix, moby + 0xF0);
        *(s32 *)(effect_vars + 0x64) = 0;
        *(f32 *)(effect_vars + 0x60) = 0.383333355f;
        if ((*(Hero_004F5AE8 *)&D_001A4BE0).speed < 0.333333343f) {
            u8 *sound = (*(Hero_004F5AE8 *)&D_001A4BE0).effect_state;
            func_L01_0044B090(moby, sound);
            func_L01_0044B0B8(sound, 48, 3, 0.0f);
            func_L01_0044B0B8(sound, 23, 5, 0.0f);
        }
    }
}
/* localdecomp:end func_L01_004F1CE0 */
