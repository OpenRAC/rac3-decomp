/* NTSC-U counterpart of func_L01_003D9FD0 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"

typedef int s128_3D8F20 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x6C]; f32 scale; u8 pad70[0x80]; } Row_003DD9C8;

extern s32 D_L01_001D6740;
extern s16 D_001A4F48[];
extern s32 D_L01_001D673C_003D9540;
typedef struct Moby_003D9548 Moby_003D9548;
typedef struct {
    u8 pad0[0x46];
    u8 type;
} Class_003D9548;
struct Moby_003D9548 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    Class_003D9548 *cls;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x42 - 0x36];
    u8 anim_state;
    u8 anim;
    u8 pad44[0x68 - 0x44];
    struct Vars_003D9548 *vars;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    u8 pad9C[0xC0 - 0x9C];
    u128_t m[3];
    u8 padF0[8];
    f32 rot;
};
typedef struct Vars_003D9548 {
    u8 pad0[0x14];
    f32 speed;
    Moby_003D9548 *home;
    f32 turn;
    u8 pad20[0x28 - 0x20];
    Moby_003D9548 *target;
    u8 pad2C[0x3C - 0x2C];
    s32 count;
    u8 pad40[0x48 - 0x40];
    s32 synced;
    s32 sound;
} Vars_003D9548;
typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x25C0 - 0x88];
    Moby_003D9548 *ride;
} Hero_003D9548;
extern Hero_003D9548 D_001A4BE0_003D9548;
extern f32 D_001A4C60[];
extern s32 D_001A71A0[];
extern u8 D_001425C0[];
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} Row_003D9548;
extern Row_003D9548 D_L01_002C5600_003D9548[];
extern vu0_v4 D_L01_001E2420 __attribute__((section(".sdata")));
extern u8 D_L01_001E2430[] __attribute__((section(".sdata")));
extern s32 func_L01_003D9540_003D9548(void);
extern s32 func_L01_003D9510(void);
extern s32 func_L01_003D8420(void *);
extern void func_L01_003DB588(u8 *);
extern void func_L01_003DAAE0(void *);
extern s32 func_00388398(void *);
extern void func_L01_004450F0_003D9548(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *fe_func_00382348_003D9548(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_00448340(void *, void *, void *, f32, f32, f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 fe_func_003A52A0(s32, s32, void *);
extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern Moby_003D9548 *func_L01_0044CD90(void *, f32, f32, f32, f32, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_L01_004395E0(void *);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038CF00(void *, void *);
extern void func_L01_00404808(void (*)(u8 *), void *);


/* localdecomp:start func_L01_003D8420 */
typedef struct { f32 r,g,b,padC,x,y,z,radius; } Light_003D9FD0;
extern Light_003D9FD0 D_L01_001F1BC0[];
s32 func_L01_003D8420(void *self) {
    u8 *obj = self;
    extern void func_L01_00444070(void *, f32);
    extern s32 func_L01_00421DE0(void *, f32, f32, u32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388978(f32);
    extern s32 func_003894A0(s32, s32, f32);
    extern u8 *func_0037E0B8(void *);
    extern void func_L01_00441FB8(void *, s32, s32);
    extern void func_L01_003D8B38(void *);
    extern void func_L01_003D9008(void *);
    vu0_v4 pos;
    vu0_v4 targetpos;
    u8 *state = *(u8 **)(obj + 0x68);
    u8 *objpos;
    f32 phase, bob;
    s32 color;
    if (!state) return 1;
    objpos = obj+0x10;
    func_L01_00444070(obj, 0.6f);
    func_00388398(state + 0x4C);
    if (*(s32 *)(state + 0x30) == -1)
        *(s32 *)(state + 0x30) = func_L01_00421DE0(objpos, 5.5f, 0.0f, 0x4080FF);
    *(vu0_q *)&pos = *(vu0_q *)(obj + 0x10);
    if (*(s32 *)(state + 0x30) >= 0) {
        ((Light_003D9FD0 *)((*(s32 *)(state+0x30)<<5)+(s32)D_L01_001F1BC0))->x = pos.x;
        ((Light_003D9FD0 *)((*(s32 *)(state+0x30)<<5)+(s32)D_L01_001F1BC0))->y = pos.y;
        ((Light_003D9FD0 *)((*(s32 *)(state+0x30)<<5)+(s32)D_L01_001F1BC0))->z = pos.z;
        phase = func_0037E250(800.0f,160.0f) * 0.01745329238474369f;
        phase = func_00389380(*(f32 *)(state+0x34), phase * 0.0166666675f);
        *(f32 *)(state+0x34) = phase;
        ((Light_003D9FD0 *)((*(s32 *)(state+0x30)<<5)+(s32)D_L01_001F1BC0))->radius = (func_00388978(phase * 0.1f) * 0.5f + 0.5f) + 3.5f;
        color = func_003894A0(0x3065FF,0x5585FF,func_00388978(*(f32 *)(state+0x34))*0.5f+0.5f);
        ((Light_003D9FD0 *)((*(s32 *)(state+0x30)<<5)+(s32)D_L01_001F1BC0))->r = (color & 255) * 0.0078125f;
        ((Light_003D9FD0 *)((*(s32 *)(state+0x30)<<5)+(s32)D_L01_001F1BC0))->g = ((color >> 8) & 255) * 0.0078125f;
        ((Light_003D9FD0 *)((*(s32 *)(state+0x30)<<5)+(s32)D_L01_001F1BC0))->b = ((color >> 16) & 255) * 0.0078125f;
    }
    if (obj[0x20] != 2 && obj[0x20] != 3 && obj[0x20] != 0) {
        u8 *target;
        *(vu0_q *)&targetpos = *(vu0_q *)(obj+0x10);
        target = (u8 *)func_L01_0044CD90(&targetpos,1.0471975803375244f,30.0f,-1.0f,-1.0f,0);
        *(u8 **)(state+0x28) = target;
        if (!target || (*(u16 *)(target+0x34)&2) || target[0x20] == 0xFE || target[0x20] == 0xFD ||
            !*(u8 **)(target+0x24) || (*(u8 **)(target+0x24))[0x46] != 5) goto clear_target;
        {
            u8 *data;
            *(vu0_q *)&targetpos = *(vu0_q *)(target+0x10);
            data = func_0037E0B8(*(u8 **)(state+0x28));
            if (data) {
                func_003886E8(&targetpos, *(u8 **)(state+0x28)+0xE0, *(f32 *)(data+0x10));
                vec_add_ab(&targetpos,&targetpos,*(u8 **)(state+0x28)+0x10);
            }
            if (func_003CE740(objpos,&targetpos,2,obj,0)) {
                *(u8 **)(state+0x28) = 0;
                func_L01_00441FB8(obj,3,-1);
                if (obj[0x43] != 3) func_003BE4F0(obj,3,0,0);
            } else {
                func_L01_00441FB8(obj,2,-1);
                func_003BE4F0(obj,5,0,10);
            }
        }
        goto search_done;
clear_target:
        *(u8 **)(state+0x28) = 0;
    }
search_done:
    if (obj[0x20] == 2) {
        *(f32 *)(state+0xC) = func_00389380(*(f32 *)(state+0xC),*(f32 *)(state+8));
        bob = func_00388978(*(f32 *)(state+0xC));
        bob *= func_0037E250(0.01f,0.03f);
        *(f32 *)(obj+0x18) += bob;
    } else {
        *(f32 *)(state+0xC) = func_00389380(*(f32 *)(state+0xC),*(f32 *)(state+8));
        bob = func_00388978(*(f32 *)(state+0xC));
        bob *= func_0037E250(0.0025f,0.0075f);
        *(f32 *)(obj+0x18) += bob;
    }
    func_L01_003D8B38(obj);
    if (*(s32 *)(state+0x3C) >= 11) func_L01_003D9008(obj);
    return 0;
}
/* localdecomp:end func_L01_003D8420 */
