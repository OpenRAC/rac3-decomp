#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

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

/* localdecomp:start func_L01_003E7478 */
extern u8 D_L01_001E2C10[];
extern f32 camera_stick_turn_speeds[2];
extern CameraOptionRow D_143A70[];
extern s32 D_143A10[][8];
extern u8 D_1439F4[];
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern CameraStickStats D_1A7C10;
__asm__(".extern D_L01_001DF6B4, 4");
__asm__(".extern D_L01_001DF6B8, 4");
extern s32 camera_stick_held_frames_us;
extern s32 camera_stick_use_counted_us;

/* camera_stick_input: reads the player's stick input for the camera: writes the horizontal axis to
 * *x (sign flipped by a setting, 0 when disabled) and the vertical axis to *y, falling back to
 * stored values. Also counts sustained pushes in a stats counter. */
void camera_stick_input_us(u8 *obj, f32 *x, f32 *y)
{
    CameraStickState *t = (CameraStickState *)(*(u8 **)(obj + 0x70) + 0x1E0);
    CameraStickHeroView *e = (CameraStickHeroView *)(D_L01_001E2C10 + *(s32 *)(obj + 0x94) * 0x460);
    CameraStickStats *c;
    u32 n;
    s32 cnt;
    s32 k = 0;

    if (t->flags & 1) {
        *x = 0.0f;
    } else {
        *x = e->p134[0x100 / 4];
        if (D_143A70[D_1439F4[0]].v == 0)
            *x = -*x;
    }
    if (*x == 0.0f) {
        camera_stick_held_frames_us = 0;
        camera_stick_use_counted_us = 0;
        if (t->f1C != 0.0f)
            *x = t->f1C;
    } else {
        cnt = camera_stick_held_frames_us + 1;
        t->f14 = camera_stick_turn_speeds[*(s32 *)(obj + 0x94)];
        camera_stick_held_frames_us = cnt;
        if (camera_stick_use_counted_us == 0 && cnt > 0xF) {
            c = &D_1A7C10;
            if (c->count < 0xFFFF)
                c->count++;
            n = play_time_ticks_us;
            if (c->best < n)
                c->best = n;
            c->flags = (c->flags | (1 << level_current_us)) | 0x80000000;
            camera_stick_use_counted_us = 1;
        }
    }
    if (t->flags & 2) {
        *y = 0.0f;
        *y = t->f24 / 0.6981317f;
    } else {
        f32 v = e->p134[0x104 / 4];
        *y = -v;
        if (D_143A10[D_1439F4[0]][k] == 0)
            *y = v;
        if (*y == 0.0f)
            *y = t->f24 / 0.6981317f;
    }
}
/* localdecomp:end func_L01_003E7478 */
