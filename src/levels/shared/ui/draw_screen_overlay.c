#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/draw_screen_overlay.h"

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

/* localdecomp:start func_L01_003EB750 */
typedef struct { u8 pad[0x150]; s16 width, height; } ScreenSizeView;
extern ScreenSizeView screen_state_l01;
extern s32 video_wide_buffer;
__asm__(".extern D_L01_001DF718, 4");
__asm__(".extern D_L01_001DF710, 4");
__asm__(".extern D_L01_001DF714, 4");
extern s32 screen_overlay_texture_id;
extern s32 screen_overlay_u_max;
extern s32 screen_overlay_v_max;
/* Draws a full-screen overlay: one texture (0x42) mirrored into the four quarters of the screen,
   then a second texture stretched over the whole of it. */
void draw_screen_overlay(void) {
    extern void gs_alpha_blend_state_add(void);
    extern void packet_set_gs_register(s32, unsigned long);
    extern unsigned long fx_tex0(s32);
    extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, unsigned long, unsigned long);
    unsigned long quarter_texture, overlay_texture;
    gs_alpha_blend_state_add();
    if (video_wide_buffer) {
        screen_overlay_texture_id = -1;
        screen_overlay_u_max = 236;
        screen_overlay_v_max = 240;
    }
    packet_set_gs_register(0x47, 0x513F1);
    packet_set_gs_register(0x42, 0x800000006AUL);
    quarter_texture = fx_tex0(0x42);
    fx_screen_rect_textured(0, 0, (s32)(screen_state_l01.width * 0.5f), (s32)(screen_state_l01.height * 0.5f), 0, 0, 255, 255, 0x647F7F7F, quarter_texture);
    fx_screen_rect_textured(screen_state_l01.width, 0, -(s32)(screen_state_l01.width * 0.5f), (s32)(screen_state_l01.height * 0.5f), 0, 0, 255, 255, 0x647F7F7F, quarter_texture);
    fx_screen_rect_textured(0, screen_state_l01.height, (s32)(screen_state_l01.width * 0.5f), -(s32)(screen_state_l01.height * 0.5f), 0, 0, 255, 255, 0x647F7F7F, quarter_texture);
    fx_screen_rect_textured(screen_state_l01.width, screen_state_l01.height, -(s32)(screen_state_l01.width * 0.5f), -(s32)(screen_state_l01.height * 0.5f), 0, 0, 255, 255, 0x647F7F7F, quarter_texture);
    packet_set_gs_register(0x42, 0x800000006AUL);
    packet_set_gs_register(0x42, 0x8000000054UL);
    overlay_texture = fx_tex0(screen_overlay_texture_id);
    fx_screen_rect_textured(0, 0, screen_state_l01.width, screen_state_l01.height, 10, 8, screen_overlay_u_max, screen_overlay_v_max, 0x7F6F6F6F, overlay_texture);
}
/* localdecomp:end func_L01_003EB750 */
