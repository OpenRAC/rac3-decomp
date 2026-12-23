#include "common.h"

typedef struct R_003E3770 {
    f32 f0;
    f32 f4;
    f32 f8;
} R_003E3770;
typedef struct S_003E3770 {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[4];
    u8 b20;
    u8 pad2[0x47];
    R_003E3770 *p68;
} S_003E3770;

/* localdecomp:start func_L07_003E3770 */
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);

/* Bobs a moby up and down by up to 0.2 on a sine wave with a random phase and rate. */
void func_L07_003E3770(S_003E3770 *moby) {
    R_003E3770 *bob;
    f32 phase;

    bob = moby->p68;
    if (moby->b20 == 0) {
        ((s32 *)bob)[1] = 0;
        bob->f0 = func_00382538();
        bob->f8 = func_003824E0(0.04188790545f, 0.0837758109f);
        moby->b20 = 1;
    }
    moby->f18 = moby->f18 - bob->f4;
    phase = func_0038DAB8(bob->f0, bob->f8);
    bob->f0 = phase;
    bob->f4 = func_0038D0B0(phase) * 0.2f;
    moby->f18 = moby->f18 + bob->f4;
}
/* localdecomp:end func_L07_003E3770 */

/* localdecomp:start func_L07_003E3820 */
struct S_003E3AB0;
typedef struct { u8 pad0[0x80]; f32 x,y; } Hero_003E3820;
extern u8 *D_L07_001DF500;
extern u8 D_001A4C60[];
extern u8 D_L07_003E3B30[];
__asm__(".extern D_L07_001DF500, 4");
/* Update for a swiveling lamp or sensor head. With the hero in range it turns toward them within
   its yaw limits and pulses its color; otherwise it sweeps to random angles. */
void func_L07_003E3820(u8 *moby) {
    extern void func_L07_003E3AB0(struct S_003E3AB0 *);
    extern s32 func_L01_004BA800(void);
    extern f32 func_L01_0040E570(void *,void *);
    extern f32 func_0038D160(f32,f32);
    extern f32 func_0038DB00(f32,f32);
    extern s32 func_0038CB00(void *);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382468(s32);
    extern f32 func_0038DB48(f32);
    extern void func_L01_00448890(f32,f32,f32,f32,f32 *,f32 *,s32);
    extern f32 func_0038D098(f32);
    extern s32 func_0038DBD8(s32,s32,f32);
    extern void func_L01_00404808(u8 *,u8 *);
    u8 *pvars;
    void *center;
    f32 turn,pulse;
    if(!moby[0x20]) func_L07_003E3AB0((struct S_003E3AB0 *)moby);
    pvars=*(u8 **)(moby+0x68);
    if(*(s32 *)pvars!=-1) center=D_L07_001DF500+(*(s32 *)pvars<<7)+0x30;
    else center=moby+0x10;
    if(func_L01_004BA800()) turn=0.0f;
    else if(func_L01_0040E570(center,D_001A4C60)<*(f32 *)(pvars+4)**(f32 *)(pvars+4)) {
        turn=func_0038DB00(func_0038D160(((Hero_003E3820 *)(D_001A4C60-0x80))->x-*(f32 *)(moby+0x10),((Hero_003E3820 *)(D_001A4C60-0x80))->y-*(f32 *)(moby+0x14)),*(f32 *)(pvars+0x10));
        if(turn>*(f32 *)(pvars+8)*0.01745329238f) turn=*(f32 *)(pvars+8)*0.01745329238f;
        else if(turn<-(*(f32 *)(pvars+0xC)*0.01745329238f)) turn=-(*(f32 *)(pvars+0xC)*0.01745329238f);
        *(f32 *)(pvars+0x20)+=0.036000002175569534f;
        if(*(f32 *)(pvars+0x20)>=2.0f) *(f32 *)(pvars+0x20)-=2.0f;
    } else {
        if(func_0038CB00(pvars+0x1C)) {
            *(f32 *)(pvars+0x18)=func_003824E0(-*(f32 *)(pvars+0xC),*(f32 *)(pvars+8))*0.01745329238f*0.75f;
            *(s16 *)(pvars+0x1C)=func_00382468(50)+100;
        }
        *(f32 *)(pvars+0x20)*=0.9880000352859497f;
        turn=*(f32 *)(pvars+0x18);
    }
    turn=func_0038DB48(*(f32 *)(pvars+0x10)+turn+3.141592741f);
    func_L01_00448890(turn,0.00031415928970091045f,0.00031415928970091045f,0.015707964f,(f32 *)(moby+0xF8),(f32 *)(pvars+0x14),0);
    pulse=*(f32 *)(pvars+0x20);
    pulse=func_0038D098(pulse>1.0f ? 2.0f-pulse : pulse);
    *(s32 *)(moby+0x78)=func_0038DBD8(0x202020,0xFF0000FF,(1.0f-pulse)*0.5f);
    if(moby[0x31]) func_L01_00404808(D_L07_003E3B30,moby);
}
/* localdecomp:end func_L07_003E3820 */

/* localdecomp:start func_L07_003E3AB0 */
typedef struct T_003E3AB0 {
    u8 pad0[0x24];
    f32 f24;
} T_003E3AB0;

typedef struct R_003E3AB0 {
    u8 pad0[0x10];
    f32 f10;
    u8 pad1[0xA];
    u8 b1E;
} R_003E3AB0;

typedef struct S_003E3AB0 {
    u8 pad0[0x24];
    T_003E3AB0 *p24;
    u8 pad1[4];
    f32 f2C;
    u8 pad2[0x38];
    R_003E3AB0 *p68;
    u8 pad3[0x8C];
    f32 fF8;
} S_003E3AB0;

extern void func_L01_004450F0(void *, s32, s32);

/* Sets up the swivel head: optionally scales it to 0.65, records its rest yaw (facing plus pi)
   and enters state 1. */
void func_L07_003E3AB0(S_003E3AB0 *moby) {
    R_003E3AB0 *pvars;

    pvars = moby->p68;
    if (pvars->b1E != 0) {
        moby->f2C = moby->p24->f24 * 0.65f;
    }
    pvars->f10 = func_0038DAB8(moby->fF8, 3.14159274f);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L07_003E3AB0 */

/* localdecomp:start func_L07_003E3B30 */
#include "vu0.h"
extern vu0_v4 D_L07_001E1EC0[];
/* Draws a glow at joints 0 to 2 of the moby, stronger the more its facing lines up with the
   direction to the camera. */
void func_L07_003E3B30(u8 *moby) {
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_003C2F58(void *, s32, void *);
    extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
    vu0_v4 to_camera, joint_position;
    f32 intensity;
    vec_sub_ab(&to_camera, moby + 0x10, &D_L07_001E1EC0[0]);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    intensity = func_0038CE68(&to_camera, (u8 *)D_L07_001E1EC0 + 0x380);
    if (intensity > 0.0f) {
        func_003C2F58(moby, 0, &joint_position);
        func_003D9508(&joint_position, 0x31, 0x40605050, 1, intensity * 0.6f, 0.08f, 0.0f);
        func_003C2F58(moby, 1, &joint_position);
        func_003D9508(&joint_position, 0x31, 0x40605050, 1, intensity * 0.15f, 0.08f, 0.0f);
        func_003C2F58(moby, 2, &joint_position);
        func_003D9508(&joint_position, 0x31, 0x40605050, 1, intensity * 0.2f, 0.08f, 0.0f);
    }
}
/* localdecomp:end func_L07_003E3B30 */
