#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004F5810 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"

#include "vu0.h"
typedef struct { f32 v[4]; } Vec4_3A8;
typedef struct { u8 p0[0x1C]; s32 count; u8 p20[0x20]; vu0_v4 normal; } Hit_3A8;
extern Hit_3A8 D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA00");
extern u8 hero_intended_velocity_us[];
extern s32 D_L01_001EAA1C[];
typedef struct {
    u8 p0[0xF0]; vu0_v4 velocity;
    u8 p100[0x290 - 0x100]; s32 ground;
    u8 p294[0x25C0 - 0x294]; void *moby;
} Hero_004EF3A8;
extern Hero_004EF3A8 D_001A4BE0_004EF3A8;
#include "vu0.h"
extern s32 level_custom_gravity_us;
extern vu0_q hero_position_us[];
extern u8 hero_gravity_down_us[];
extern s32 hero_moby[];
extern void fe_func_0038CF68(void *, void *, f32);
extern void func_L01_0044A850(void *, void *);
typedef struct {
    u8 p0[0x18]; u8 *moby;
    s32 count;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 normal;
} CollisionHit;
typedef struct {
    u8 p0[0x80]; vu0_v4 v80;
    u8 p90[0xB0 - 0x90]; vu0_v4 vB0;
    u8 pC0[0x284 - 0xC0]; f32 f284;
    u8 p288[0x2C0 - 0x288]; vu0_v4 v2C0;
    vu0_v4 v2D0;
    vu0_v4 v2E0;
    vu0_v4 v2F0;
    vu0_v4 v300;
    vu0_v4 v310;
    f32 f320[2];
    f32 f328[2];
    f32 f330[2];
    f32 f338, f33C, f340, f344, f348, f34C, f350, f354;
    s32 f358;
    u8 *f35C;
    s32 f360;
    u8 p364[0x36A - 0x364]; s16 h36A, h36C, h36E;
    u8 p370[0x46C - 0x370]; u8 b46C;
    u8 p46D[0xBF0 - 0x46D]; u8 *fBF0;
    u8 pBF4[0x1470 - 0xBF4]; s16 h1470;
    u8 p1472[0x147F - 0x1472]; u8 b147F;
    u8 p1480[0x1B70 - 0x1480]; s32 f1B70;
    u8 p1B74[0x25C0 - 0x1B74]; void *moby;
    s32 state;
    u8 p25C8[4]; s32 stype;
    u8 p25D0[0x25F4 - 0x25D0]; u8 b25F4;
} Hero;
extern s32 level_current_us;
#include "vu0.h"
extern u8 D_001A4BE0_004F0558[];
typedef struct { u8 pad[0x364]; s32 value; } Clear_004F02D8;
extern f32 hero_position_z_us[];
extern f32 func_L01_005114B0(void *);
extern f32 fe_func_0038CF38(void *, void *);
extern void func_L01_00448340(void *, void *, void *, f32, f32, f32);
extern void func_L01_004482A0(void *, f32, void *, f32, f32, f32);
#include "vu0.h"
extern u8 D_001A4BE0_004F0558[];
extern void func_0037E4B8(void *, f32, f32, f32);
extern void fe_func_0038CE20_004F0558(void *, void *, f32);
extern f32 fe_func_0038CEA8(void *);
extern void fe_func_0038CF68(void *, void *, f32);
typedef int Q_004F05F0 __attribute__((mode(TI)));
extern void hero_offset_forward(void *, void *, f32);
extern f32 fe_func_0038CE68(void *, void *);
extern u8 D_001A4BE0_004F0640[];
extern vu0_q D_L01_001EAA30_004F0640[];
extern s32 level_custom_gravity_us;
extern void func_L01_00512490(void);
extern f32 fe_func_0038CE68(void *, void *);
extern void fe_func_0038D000(void *, void *, void *);
extern void func_L01_00511280(void *, void *, f32);
extern void func_L01_005110E8(void *, s32, f32, f32, f32);
extern s32 func_L01_003FB640(f32, void *, s32, void *);
extern s32 func_L01_003FC480(f32, f32, void *, s32, void *);
extern s32 func_L01_003FDCA0(void *, s32, f32);
extern f32 fe_func_0038CEA8(void *);
extern void fe_func_0038CF68(void *, void *, f32);
typedef int s128_004ECCD8 __attribute__((mode(TI)));
typedef struct {
    u8 pad[128];
    s128_004ECCD8 out;
    u8 pad2[9972 - 144];
    s32 idx;
    s32 count;
} St_004ECCD8;
extern St_004ECCD8 hero_us;
extern s128_004ECCD8 hero_position_history[];
extern s32 func_L01_004F0640(s32);
typedef struct {
    u8 p0[0x80]; vu0_v4 v80;
    vu0_v4 v90;
    u8 pA0[0xF0 - 0xA0]; vu0_v4 vF0;
    vu0_v4 v100;
    vu0_v4 v110;
    vu0_v4 v120;
    vu0_v4 v130;
    vu0_v4 v140;
    vu0_v4 v150;
    u8 p160[0x170 - 0x160]; f32 f170, f174, f178, f17C, f180, f184;
    u8 p188[0x1F0 - 0x188]; s16 h1F0;
    u8 p1F2[0x284 - 0x1F2]; f32 f284;
    u8 p288[0x28C - 0x288]; s32 f28C;
    u8 p290[0x2A7 - 0x290]; u8 b2A7;
    u8 p2A8[0x33C - 0x2A8]; f32 f33C;
    u8 p340[0x538 - 0x340]; s32 f538;
    u8 p53C[0x9E0 - 0x53C]; vu0_v4 v9E0;
    u8 p9F0[0x25C4 - 0x9F0]; s32 f25C4;
    u8 p25C8[0x25CC - 0x25C8]; s32 f25CC;
} Hero_004F0B78;
typedef struct {
    f32 v[4];
} Vec4f;
typedef struct {
    u8 pad0[0x1B4];
    f32 f1B4;
} Cam4ED3B8;
extern Vec4f hero_velocity[];
extern void fe_func_0038CE20(Vec4f *, Vec4f *, f32);
#include "vu0.h"
typedef struct {
    u8 p0[0xF0]; vu0_v4 velocity;
    u8 p100[0x140-0x100]; vu0_q copied;
    u8 p150[0x174-0x150]; f32 speed_a; f32 speed_b;
    u8 p17c[0x190-0x17c]; vu0_q target;
    f32 angle; u8 p1a4[0x1b0-0x1a4]; f32 target_speed; f32 speed;
    u8 p1b8[0x2a7-0x1b8]; u8 b2a7;
    u8 p2a8[0x36a-0x2a8]; s16 h36a;
    u8 p36c[0x4f4-0x36c]; s16 h4f4;
    u8 p4f6[0x9e0-0x4f6]; vu0_q q9e0;
    u8 p9f0[0x1434-0x9f0]; s16 lock;
    u8 p1436[0x16b0-0x1436]; s32 camera;
    u8 p16b4[0x25c4-0x16b4]; s32 state;
    u8 p25c8[4]; s32 state_type;
    u8 p25d0[0x25f4-0x25d0]; u8 mode;
} Hero_004F1220;
extern Hero_004F1220 D_001A4BE0_004F1220;
extern vu0_v4 D_001A4CD0_004F1220;
extern vu0_q D_001A4D70_004F1220;
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038CED8(void *);
extern void fe_func_0038CFB8(void *, void *, f32);
extern f32 func_L01_004F05F0(Q_004F05F0 *);
extern void func_L01_00511508(void *, void *, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038CE68(void *, void *);
extern f32 func_L01_00511408(void *);
extern void func_L01_00511588(void *, void *, f32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
#include "vu0.h"
typedef struct { f32 f0; f32 f4; s32 n; } HeroThrustStep;
typedef struct {
    s32 start;
    s32 end;
    u8 pad8[0xC];
    HeroThrustStep *steps;
    s32 idx;
    s32 count;
    f32 value;
} HeroThrustTable;
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0xF0 - 0x90];
    vu0_v4 vel;
    u8 pad100[0x1B8 - 0x100];
    s32 timer;
    u8 pad1BC[0x400 - 0x1BC];
    HeroThrustTable seq;
    u8 pad424[0x430 - 0x424];
    vu0_v4 anchor;
    u8 pad440[0x46C - 0x440];
    u8 b46C;
    u8 b46D;
    u8 b46E;
    u8 pad46F;
    f32 f470;
    u8 pad474[4];
    f32 f478;
    s16 h47C;
    u8 pad47E[2];
    f32 f480;
    f32 f484;
    u8 pad488[0x4D8 - 0x488];
    f32 f4D8;
    f32 f4DC;
    u8 pad4E0[8];
    s16 h4E8;
    u8 pad4EA[0x4F0 - 0x4EA];
    f32 f4F0;
    u8 pad4F4[0x25C0 - 0x4F4];
    void *moby;
    s32 state;
    u8 pad25C8[0x279C - 0x25C8];
    s32 effect;
    u8 pad27A0[0x2884 - 0x27A0];
    s16 h2884;
} Hero_4F1638_004F1638;
typedef struct { u8 pad[0xD0]; u8 active; u8 padD1[0xDC - 0xD1]; void *owner; u8 padE0[0x80 - 0xE0 + 0x80]; } SoundSlot;
typedef struct { u8 pad[0x1a0]; s32 mask; } PadState;
extern St_004ECCD8 hero_us;
extern u8 heli_pack_owned_us[];
extern u8 sound_slots_base_us[];
extern PadState *D_001D52FC_004F1638;
extern void func_L01_00511508_004F1638(void *, void *, f32);
extern void func_L01_00510F08_004F1638(void *, void *, f32);
extern f32 func_L01_005114B0_004F1638(void *);
extern s32 func_L01_004E9238_004F1638(s32);
extern void func_L01_004F4F18_004F1638(s32, s32, s32);
extern void fe_func_003A4F28(s32);
extern void func_L01_005110E8_004F1638(void *, f32, f32, f32, s32);
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 fe_func_003C4138(f32 *, f32, f32);
extern s32 fe_func_003A3BB8(s32, s32);
extern void func_L01_00511280_004F1638(void *, void *, f32);
typedef int u128_004F1C88 __attribute__((mode(TI)));
typedef union { u8 b[0x2900]; s8 c[0x2900]; s16 h[0x1480]; u16 uh[0x1480]; s32 i[0xA40]; f32 f[0xA40]; u128_004F1C88 q[0x290]; } Hero_004F1C88;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004F1C88;
typedef struct { u8 x0[0x18]; f32 x18; u8 x1C[0x364]; u128_004F1C88 x380; } S_1E22C0_004F1C88;
#include "vu0.h"
extern char D_001A4BE0_004F1C88[];
extern char D_001A4D40[];
extern char flip_speed_us[];
extern s32 D_L01_001D673C_004F1C88;
extern f32 heli_pack_anim_rows;
extern S_1E22C0_004F1C88 D_L01_001E2A40_004F1C88;
extern void func_L01_004EE850_004F1C88(s32, f32);
extern void func_L01_004F1220(f32);
extern void func_L01_004F0558_004F1C88(f32, f32);
extern void func_L01_004EF128(f32, f32);
extern void func_L01_004EEDD0_004F1C88(s32, f32, f32, f32);
extern void func_L01_004EE388(void);
extern void func_L01_004EF6F0_004F1C88(void *, void *, f32, f32, s32);
extern void func_L01_00511588(void *, void *, f32);
extern void hero_offset_forward(void *, void *, f32);
extern f32 func_L01_00511408(void *);
extern void func_L01_00511508_004F1C88(void *, void *, f32);
extern void func_L01_004E5290(f32, f32, f32);
extern void fe_func_0038CFB8(void *, void *, f32);
extern f32 fe_func_003C4138_004F1C88(f32 *, f32, f32);
extern f32 fe_func_0038D098_004F1C88(f32);
extern f32 fe_func_0038D0B0_004F1C88(f32);
extern f32 fe_func_0038CE68_004F1C88(void *, void *);
extern void fe_func_0038D000(void *, void *, void *);
extern s32 func_L01_004606E8_004F1C88(s32, s32, s32, s32);
extern f32 fe_func_0038DBA0(f32, f32);
extern void fe_func_0038CF68_004F1C88(void *, void *, f32);
extern f32 func_L01_00448728_004F1C88(f32 *, f32, void *, f32, f32, f32, s32);
extern f32 fe_func_0038DB00_004F1C88(f32, f32);
extern s32 fe_func_003D5630(void);
#include "vu0.h"
typedef struct {
    vu0_q start;
    u8 p10[0x80-0x10]; vu0_v4 pos;
    u8 p90[8]; f32 yaw;
    u8 p9c[0x190-0x9c]; vu0_q saved;
    f32 saved_yaw;
    u8 p1a4[0xba0-0x1a4]; vu0_v4 delta;
    u8 pbb0[0xbc4-0xbb0]; void *target; s32 active; f32 angle;
    u8 pbd0[0x1434-0xbd0]; s16 lock;
    u8 p1436[0x16b0-0x1436]; s32 mode;
    u8 p16b4[0x2838-0x16b4]; f32 mag;
} Hero_004F2880;
extern s32 func_L01_004606E8(s32,s32,s32,s32);
extern void func_L01_004EE850(s32,f32);
extern void *func_L01_004E9980(f32,f32,f32,f32,void *,s32,s32);
extern f32 fe_func_0038D160(f32,f32);
extern void func_L01_00511508(void *,void *,f32);
typedef int s128_4F2A08 __attribute__((mode(TI)));
typedef union {
    s128_4F2A08 q;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } v;
} V_4F2A08;
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one;
} HeroJointSpring;
typedef struct {
    HeroJointSpring root;
    HeroJointSpring waist;
    HeroJointSpring chest;
    HeroJointSpring neck;
    HeroJointSpring legs[4];
    HeroJointSpring other_clavicle;
    HeroJointSpring gun_clavicle;
    HeroJointSpring elbow;
    HeroJointSpring spring11;
    HeroJointSpring eyes;
    HeroJointSpring tail[4];
} HeroJointSprings;
typedef struct {
    u8 pad0[0x40];
    u8 matrix[0x40];
    V_4F2A08 pos;
    u8 pad90[0x35C - 0x90];
    s32 ground_moby;
    u8 pad360[0x368 - 0x360];
    s16 on_slope;
    u8 pad36A[0x25C4 - 0x36A];
    s32 state;
    u8 pad25C8[0x25EB - 0x25C8];
    u8 firing_held;
    u8 hold_type;
    u8 pad25ED[0x25F4 - 0x25ED];
    u8 b25F4;
    u8 pad25F5[0x2874 - 0x25F5];
    s16 gun_arm_raised;
} H_4F2A08;
extern s32 level_current_us;
extern HeroJointSprings D_L01_002F4540;
extern void fe_func_0038D028(f32 *out, void *a, void *b);
extern f32 fe_func_0038CF00(void *a, void *b);
extern void func_L01_004E63A8(f32 gain, f32 damping);
#include "vu0.h"
typedef struct {
    u8 pad_0[0x98];
    f32 yaw;
    u8 pad_9C[0x118 - 0x9C];
    f32 vel_z;
    u8 pad_11C[0x174 - 0x11C];
    f32 speed_own_b;
    u8 pad_178[0x1A0 - 0x178];
    f32 move_angle;
    f32 yaw_rate;
    f32 turn_left;
    u8 pad_1AC[0x1B8 - 0x1AC];
    s32 state_timer;
    u8 pad_1BC[0x3EF - 0x1BC];
    u8 skid;
    u8 pad_3F0[0x1420 - 0x3F0];
    f32 strafe_vec[4];
    u8 pad_1430[0x1434 - 0x1430];
    s16 lockon_strafing;
    u8 lockon_strafe_back;
    u8 pad_1437;
    f32 lockon_strafe_heading;
    u8 pad_143C[0x16B0 - 0x143C];
    s32 camera_mode;
    u8 pad_16B4[0x25C4 - 0x16B4];
    s32 state;
    s32 substate;
    s32 state_type;
    u8 pad_25D0[0x25EC - 0x25D0];
    u8 hold_type;
    u8 pad_25ED[0x25F4 - 0x25ED];
    u8 clavicles_near;
    u8 pad_25F5[0x2838 - 0x25F5];
    f32 stick_mag;
} H_4F2E68;
extern void func_L01_004E6390(f32 a, f32 b);
extern void func_L01_004E63C0(f32 a, f32 b);
extern void func_L01_004E63D8(f32 a, f32 b);
extern f32 fe_func_0038DB00(f32 a, f32 b);
extern f32 func_00389380(f32 a, f32 b);
extern f32 fe_func_0038D0B0(f32 a);
extern f32 fe_func_0038D098(f32 a);
extern f32 fe_func_003C4138(f32 *, f32, f32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern f32 func_L01_004F4E20_004F2E68(void *a0, void *a1);
#include "vu0.h"
extern St_004ECCD8 hero_us;
typedef struct {
    u8 p0[0x10E0]; f32 f10E0; u8 p10E4[4]; f32 f10E8;
    u8 p10EC[0x1190-0x10EC]; f32 f1190, f1194, f1198;
    u8 p119C[0x1240-0x119C]; f32 f1240;
} Springs_004F3BE0;
extern Springs_004F3BE0 D_L01_002F4540_004F3BE0;
typedef struct {
    u8 pad0[0x1A8]; f32 turn;
    u8 pad1AC[0x12F4 - 0x1AC]; u8 *clank;
    u8 pad12F8[0x25C4 - 0x12F8]; s32 state;
} H_004F3F40;
typedef struct {
    u8 pad0[0xCC8]; f32 lean;
    u8 padCCC[0xCF8 - 0xCCC]; f32 speed;
    u8 padCFC[8]; f32 gain; f32 damping; f32 reset;
} S_004F3F40;
extern u8 D_001D5464_004F3F40[16] __attribute__((section(".sdata")));
extern f32 D_L01_001DBD3C;
#include "vu0.h"
extern void fe_func_0038D328(void *, void *);
extern void fe_func_0038D5B0(void *, void *);
extern s32 hero_moby[];
extern void fe_func_0038D028(f32 *out, void *a, void *b);
extern f32 fe_func_0038D160(f32 a, f32 b);
#include "vu0.h"
extern St_004ECCD8 hero_us;
extern u8 hero_tilt_spring_rate[];
extern u8 hero_rotation_us[];
extern f32 fe_func_0038CE68(void *, void *);
extern f32 fe_func_0038D160(f32, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern void fe_func_0038D348(void *, void *);
extern void fe_func_0038D640(void *, void *, void *);
extern void fe_func_0038D028(f32 *, void *, void *);
extern f32 func_L01_00448728(f32 *, void *, s32, f32, f32, f32, f32);
extern void func_003BF360(void *, void *);
#include "vu0.h"
typedef struct { u8 pad[0x218]; s16 h218; u8 pad21A[0x2C0 - 0x21A]; vu0_v4 direction; u8 pad2D0[0x33C - 0x2D0]; f32 f33C; u8 pad340[0x36E - 0x340]; s16 h36E; u8 pad370[0x25F4 - 0x370]; u8 mode; } Hero_004F4410;
extern void fe_func_0038D028(f32 *, void *, void *);
extern void fe_func_0038CE20(Vec4f *, Vec4f *, f32);
extern void fe_func_0038D000(void *, void *, void *);
extern void func_L01_004F4148(void *, vu0_q *, void *, f32, f32, f32);
extern f32 func_L01_00448728_004F45F0(void *, f32, void *, f32, f32, f32, s32);
extern void func_L01_004EEC98(f32, f32, f32);
extern void func_L01_004F4410(void);
typedef struct {
    u8 p0[0xF0];
    vu0_q pos;
    u8 pF0[0x70 - 0x10];
    vu0_q vel;
} H_4F4730;
extern f32 func_L01_00511408(void *);
extern void func_L01_00511508(void *, void *, f32);
extern void func_L01_00511588(void *, void *, f32);
#include "vu0.h"
typedef struct {
 u8 pad0[0x88];
 f32 z;
 u8 pad8C[0xC];
 f32 yaw;
 u8 pad9C[0x54];
 vu0_v4 velocity;
 u8 pad100[0x70];
 f32 speed;
 u8 pad174[0x2C];
 f32 heading;
 u8 pad1A4[0xC];
 f32 magnitude;
 u8 pad1B4[0x4];
 s32 ticks;
 u8 pad1BC[0x104];
 vu0_v4 slope;
 u8 pad2D0[0x68];
 f32 floor;
 u8 pad33C[0x4];
 f32 slope_angle;
 f32 last_angle;
 u8 pad348[0x98];
 f32 alignment;
 f32 last_slope;
 u8 pad3E8[0x5F8];
 vu0_v4 push;
 f32 push_time;
 u8 pad9F4[0xA40];
 s16 lock;
 u8 pad1436[0x2];
 f32 lock_heading;
 u8 pad143C[0x274];
 s32 camera;
 u8 pad16B4[0xF10];
 s32 state;
 u8 pad25C8[0x270];
 f32 stick;
} Hero_004F47F0;
typedef struct { u8 pad[0x1d4]; s32 active; } State_004F47F0;
extern State_004F47F0 *hero_pad_us;
extern St_004ECCD8 hero_us;
extern u8 hero_intended_velocity_us[];
extern vu0_v4 hero_achieved_velocity_us;
extern u8 hero_rotation_matrix[];
extern void fe_func_0038D028(f32 *out, void *a, void *b);
extern f32 fe_func_0038D160(f32 a, f32 b);
extern void func_L01_004485E0(void *p, f32 a, f32 b);
extern St_004ECCD8 hero_us;
typedef int u128_4F1068 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    u128_4F1068 v10;
} S_4F1068b;
typedef struct {
    u8 pad0[0x80];
    u128_4F1068 v80;
    u8 pad90[0xBF8 - 0x90];
    S_4F1068b *pBF8;
    u8 padBFC[0x25C0 - 0xBFC];
    S_4F1068b *p25C0;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 b25E4;
} S_4F1068;
extern s32 fe_func_003A52A0(s32 a0, s32 a1, S_4F1068b *a2);
extern s32 hero_moby[];
extern void func_L01_004AA760(s32, s32);
extern void func_L01_004F4ED0(s32);
extern s32 fe_func_003A52A0(s32 a0, s32 a1, S_4F1068b *a2);
extern St_004ECCD8 hero_us;
typedef struct {
    u8 pad0[202];
    s16 idx;
    u8 pad1[4];
    u8 active;
    u8 pad2[11];
    s32 id;
    u8 pad3[52];
} Slot;
typedef struct {
    u8 pad[10124];
    s32 slot[9];
    s32 id[9];
} SlotMap;
extern u8 sound_slots_base_us[];
extern St_004ECCD8 hero_us;
typedef struct { s16 on; s16 a; s16 b; s16 c; } Slot_4F4FC0;
extern s32 fe_func_0038CB00(s16 *);
extern void func_L01_004E11C0(s32, s32, s32, s32);
typedef struct { s16 on; s16 id; s16 timer; s16 arg; } HeroDelayedSound;
typedef struct { u8 pad[0x147F]; u8 b147F; u8 pad1480[0x274C - 0x1480]; HeroDelayedSound slot[8]; } Hero_004F5010;
#include "vu0.h"
typedef struct {
    u8 pad0[0x80]; vu0_q pos; vu0_v4 rot;
    u8 padA0[0x36E - 0xA0]; s16 active;
    u8 pad370[0x3C0 - 0x370]; s32 f3C0; s32 flags;
    u8 pad3C8[0xBF8 - 0x3C8]; void *pBF8;
    u8 padBFC[0x1580 - 0xBFC]; f32 f1580;
    u8 pad1584[0x15A0 - 0x1584]; s32 f15A0;
    u8 pad15A4[0x1630 - 0x15A4]; vu0_q q1630;
    u8 pad1640[0x16CC - 0x1640]; f32 f16CC;
    u8 pad16D0[0x25C0 - 0x16D0]; u8 *moby;
    u8 pad25C4[8]; s32 state_type;
    u8 pad25D0[0x26F8 - 0x25D0]; s32 f26F8;
    u8 pad26FC[0x27FC - 0x26FC]; s32 f27FC;
    u8 pad2800[0x2877 - 0x2800]; u8 b2877;
} Hero_004F50C8;
extern St_004ECCD8 hero_us;
extern vu0_q hero_position_us[];
extern s32 D_L01_001E2E90[];
extern void func_L01_004606A8(s32);
extern void fe_func_0038D328(void *, void *);
extern void func_00388BD0(void *, void *);
extern void func_L01_004ED5F8(void);
extern void func_L01_0044E740(void *);
extern void func_L01_004EAA80(void);
extern void func_L01_004E04E8(void);
extern void func_L01_005003D0(s32, s32);
extern void func_L01_0050FDD8(s32, s32);
extern void *func_L01_004E9200(s32);
extern s32 moby_is_wrench(void *);
extern void fe_func_003C3938(void *, s32, s32);
extern void func_L01_004EF840(void);
extern f32 fe_func_0038CF00(void *, void *);
extern void func_L01_003F5AC0(s32, s32);
extern void fe_func_0038CF68(void *, void *, f32);
extern void func_L01_00412E70(void *, void *, void *, f32, f32);
extern void func_L01_00513FD8(void);
extern void func_L01_0043B260(void *);
#include "vu0.h"
extern u8 hero_intended_velocity_us[];
typedef struct {
    u8 p0[0x1C]; s32 count;
    u8 p20[0x20]; vu0_v4 normal;
} Hit_004F52E0;
extern Hit_004F52E0 D_L01_001EAA00[];
extern f32 func_L01_00511408(void *);
extern void fe_func_0038CE20(Vec4f *, Vec4f *, f32);
extern void func_L01_00511588(void *, void *, f32);
extern void hero_offset_forward(void *, void *, f32);
extern void func_L01_00511508(void *, void *, f32);
extern void func_L01_00511280(void *, void *, f32);
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_L01_00511848(void *);
extern void func_L01_004F1190(f32);
#include "vu0.h"
extern vu0_q hero_position_us[];
extern s32 level_current_us;
#include "vu0.h"
typedef struct { vu0_v4 position; f32 pad10, pitch, yaw; } CameraPose;
extern CameraPose camera_transform_us;
extern vu0_v4 D_L01_001EAA20;
extern s32 fe_func_003D3CB0_004F5730(void *,void *,s32,void *,s32);
extern void func_L01_005110E8(void *,s32,f32,f32,f32);
extern f32 fe_func_0038CED8(void *);


/* localdecomp:start func_L01_004F1A08 */
typedef struct {
    u8 p0[0x184]; f32 f184;
    u8 p188[0x1B8-0x188]; s32 timer;
    u8 p1BC[0x298-0x1BC]; f32 f298; f32 f29C; f32 f2A0; u8 b2A4;
    u8 p2A5[0xBE4-0x2A5]; f32 pitch, yaw;
    u8 pBEC[0x1200-0xBEC]; u8 *target;
    u8 p1204[0x121A-0x1204]; u8 active;
    u8 p121B[0x1228-0x121B]; s32 mode;
    u8 p122C[0x16B0-0x122C]; s32 camera_mode;
    u8 p16B4[0x1CE0-0x16B4]; u8 sound[0x100];
    u8 p1DE0[0x25C0-0x1DE0]; u8 *moby; s32 state;
} Hero_004F5810;
extern s32 D_L01_001DBD3C_004F1A08 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBD3C_004F1A08, 4");
extern s32 moby_is_wrench(void *);
extern s32 hero_camera_allowed(void);
extern void func_00388BD0(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void func_003BF360(void *, void *);
extern void initialize_moby_transform_history(void *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
void wrench_throw_us(void)
{
    vu0_v4 rotation, matrix[3], camera[3];
    s32 first_person;
    u8 *moby;
    u8 *vars;
    u8 *vel;
    if(((Hero_004F5810 *)&hero_us)->active) return;
    D_L01_001DBD3C_004F1A08=0;
    first_person=0;
    if(((Hero_004F5810 *)&hero_us)->camera_mode==2) first_person=1;
    if(((Hero_004F5810 *)&hero_us)->state==1 || ((Hero_004F5810 *)&hero_us)->state==29) {
        first_person=0;
        if(((Hero_004F5810 *)&hero_us)->timer>=21) first_person=1;
    }

    if(first_person && !hero_aim_from_camera()) {
        ((Hero_004F5810 *)&hero_us)->pitch=camera_transform_us.yaw;
        ((Hero_004F5810 *)&hero_us)->yaw=func_00389380(-camera_transform_us.pitch,0.122173049f);
    }
    moby=((Hero_004F5810 *)&hero_us)->target;
    if(moby_is_wrench(moby)) {
        ((Hero_004F5810 *)&hero_us)->active=1;
        if(first_person && ((Hero_004F5810 *)&hero_us)->mode!=127)
            hero_play_sound(17,0);
        vars=*(u8 **)(moby+0x68);
        moby[0x20]=10;
        if(hero_camera_allowed()!=2) {
            if(((Hero_004F5810 *)&hero_us)->f298<1.2f && ((Hero_004F5810 *)&hero_us)->f2A0>0.663225114f && ((Hero_004F5810 *)&hero_us)->b2A4==0)
                *(s16 *)(vars+0x76)=1;
        }
        vel=vars+0x40;
        qzero(vel);
        if(!first_person)
            hero_offset_forward(vel,vel,1.0f);
        else
            func_0037E4B8(vel,1.0f,((Hero_004F5810 *)&hero_us)->pitch,((Hero_004F5810 *)&hero_us)->yaw);
        qzero(&rotation);
        func_00388BD0(matrix,&rotation);
        if(first_person) {
            rotation.x=camera_transform_us.pad10;
            rotation.y=camera_transform_us.pitch;
            rotation.z=camera_transform_us.yaw;
            func_00388BD0(camera,&rotation);
            func_00388EB8(matrix,camera,matrix);
        } else {
            func_00388EB8(matrix,((Hero_004F5810 *)&hero_us)->moby+0xC0,matrix);
        }
        func_003BF360(matrix,moby+0xF0);
        *(s32 *)(vars+0x64)=0;
        *(f32 *)(vars+0x60)=0.383333355f;
        if(((Hero_004F5810 *)&hero_us)->f184<0.333333343f) {
            u8 *sound=((Hero_004F5810 *)&hero_us)->sound;
            initialize_moby_transform_history(moby,sound);
            moby_trail_add(sound,48,3,0.0f);
            moby_trail_add(sound,23,5,0.0f);
        }
        func_003BE4F0(moby,6,0,5);
    }
}
/* localdecomp:end func_L01_004F1A08 */
