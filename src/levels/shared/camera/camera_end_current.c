#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[1120];
} Ent1120;
typedef int q128 __attribute__((mode(TI)));
typedef struct { u8 pad[0x120]; f32 x120[3]; } SpringFollowData;
typedef struct { u8 pad[0x70]; SpringFollowData *x70; } SpringCameraObject;
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} CameraCurrentView;
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} CameraClaimView;
typedef struct {
    u8 pad[28];
    u8 *p1C;
} CameraClaimRecord;
typedef struct {
    u8 pad[80];
    u8 *p;
    u8 pad2[1120 - 84];
} CameraTurnSlot;
typedef struct {
    u8 pad[588];
    s32 v;
    u8 pad2[1120 - 592];
} CameraRequestView;
typedef int s128_003E8C50 __attribute__((mode(TI)));
typedef struct {
    u8 pad[512];
    u8 data[48];
    s128_003E8C50 q;
    u8 pad2[1120 - 576];
} CameraSavedPoseView;
typedef struct {
    u8 pad[56];
    u8 a38[4];
    u8 a3C[4];
} LookRestoreFlags;
typedef struct {
    u8 pad[28];
    LookRestoreFlags *p;
} CameraInstancePvarsEntry;
typedef struct {
    u8 pad[48];
    s128_003E8C50 q30;
    u8 pad2[112 - 64];
    s32 *f70;
    u8 pad3[10];
    s16 h7E;
    u8 pad4[4];
    s16 h84;
    u8 pad5[14];
    s32 f94;
} CameraObject;
typedef int u128_3E8D18 __attribute__((mode(TI)));
typedef struct { u8 pad[0x200]; u8 x200[0x30]; u128_3E8D18 x230; u8 pad240[0x2A0 - 0x240]; s16 x2A0; u8 pad2A2[0x2C0 - 0x2A2]; f32 x2C0; u8 pad2C4[1120 - 0x2C4]; } CameraLookBlendView;
typedef struct { u8 pad[0x25E5]; u8 x25E5; } LookHeroView;
typedef struct { u8 pad[0x30]; u128_3E8D18 x30; u8 pad40[0x94 - 0x40]; s32 x94; } LookCameraPoseView;
typedef struct {
    u8 pad0[292];
    s32 w124;
    u8 pad128[672 - 296];
    s16 h2A0;
    u8 b2A2;
    u8 b2A3;
    u8 pad2A4[696 - 676];
    f32 f2B8;
    u8 pad2BC[712 - 700];
    f32 f2C8;
    u8 pad2CC[1120 - 716];
} CameraBlendRates;
typedef int u128_003E94A0 __attribute__((mode(TI)));
typedef struct { u8 pad[80]; u8 *o; u8 pad2[1036]; } CameraScriptedPositionView;
typedef int u128_003E9510 __attribute__((mode(TI)));
typedef struct { u8 pad[80]; u8 *o; u8 pad2[1036]; } CameraScriptedAnglesView;

typedef struct {
    u8 pad[0x70];
    u8 *x70;
    u8 pad2[0x86 - 0x74];
    s16 h86;
} ArmSweepCamera;

typedef struct {
    u8 pad00[0x10];
    u32 flags;
    f32 f14;
    u8 pad18[4];
    f32 f1C;
    u8 pad20[4];
    f32 f24;
} CameraStickState;
typedef struct {
    u8 pad00[0x134];
    f32 *p134;
} CameraStickHeroView;
typedef struct {
    u8 pad00[0x60];
    u16 count;
    u8 pad62[2];
    u32 best;
    u32 flags;
} CameraStickStats;
typedef struct {
    s32 v;
    u8 pad[0x1C];
} CameraOptionRow;

typedef struct {
    u8 pad0[0x24C];
    s32 x24C;
    u8 pad1[0x2A0 - 0x250];
    s16 h2A0;
    u8 pad2[0x2A3 - 0x2A2];
    u8 b2A3;
    u8 pad3[0x2B8 - 0x2A4];
    f32 f2B8;
    f32 f2BC;
    f32 f2C0;
    f32 f2C4;
    f32 f2C8;
    f32 f2CC;
    u8 pad4[1120 - 0x2D0];
} CameraLookEndView;

/* declared by functions of L01_003E3930.c, which this file was cut from */
extern CameraCurrentView camera_transform[];
extern void vec_set_length(f32 *, f32 *, f32);

/* localdecomp:start func_L01_003EB5E0 */
#include "vu0.h"
extern CameraCurrentView camera_transform[];
/* Ends the player's current camera in one of five ways. State 0 moves it just behind and above
   the hero, facing as he does, and flags it; states 1 to 4 set ending values 3, 2, 4 and 5, with
   2 and 5 also staging slow blend rates. */
void camera_end_current(s32 player, s32 state)
{
    extern void camera_current_end(s32);
    extern void matrix_from_angles(f32 *, f32 *);
    extern void copy_matrix_rows3(u8 *, f32 *);
    extern void vec_set_length(f32 *, f32 *, f32);
    f32 up_offset[4], back_offset[4], matrix[16];
    s32 flag;
    CameraCurrentView *camera = &camera_transform[player];
    u8 *camera_obj = camera->p50;
    camera_current_end(player);
    switch(state) {
    case 0:
        matrix_from_angles(matrix,(f32 *)((u8 *)camera+0x1A0));
        copy_matrix_rows3(camera_obj,matrix);
        vec_set_length(back_offset,matrix,-1.0f);
        vec_set_length(up_offset,matrix+8,1.2f);
        __asm__ volatile ("lqc2 vf1, %0" : : "m"(*(vu0_v4 *)up_offset) : "vf1");
        __asm__ volatile ("lqc2 vf2, %0" : : "m"(*(vu0_v4 *)((u8 *)camera+0x190)) : "vf2");
        __asm__ volatile ("vadd.xyz vf2, vf2, vf1" : : : "vf2");
        flag = 1;
        __asm__ volatile ("sqc2 vf2, %0" : "=m"(*(vu0_v4 *)(camera_obj+0x30)) : : "vf2");
        __asm__ volatile ("lqc2 vf1, %0" : : "m"(*(vu0_v4 *)(camera_obj+0x30)) : "vf1");
        __asm__ volatile ("lqc2 vf2, %0" : : "m"(*(vu0_v4 *)back_offset) : "vf2");
        __asm__ volatile ("vadd.xyz vf1, vf1, vf2" : : : "vf1");
        __asm__ volatile ("sqc2 vf1, %0" : "=m"(*(vu0_v4 *)(camera_obj+0x30)) : : "vf1");
        *(s16 *)(camera->p50+0x8A)=flag;
        break;
    case 1:
        *(s16 *)(camera_obj+0x7E)=3;
        break;
    case 2:
        ((CameraBlendRates *)camera)->b2A3=0;
        *(s16 *)(camera_obj+0x7E)=2;
        ((CameraBlendRates *)camera_transform)[player].f2C8=0.018f;
        ((CameraBlendRates *)camera_transform)[player].f2B8=0.018f;
        break;
    case 3:
        *(s16 *)(camera_obj+0x7E)=4;
        break;
    case 4:
        ((CameraBlendRates *)camera)->b2A3=0;
        *(s16 *)(camera_obj+0x7E)=5;
        ((CameraBlendRates *)camera_transform)[player].f2C8=0.018f;
        ((CameraBlendRates *)camera_transform)[player].f2B8=0.018f;
        break;
    }
}
/* localdecomp:end func_L01_003EB5E0 */

LINKER_REMNANT("asm/levels", func_L01_003EB748);
