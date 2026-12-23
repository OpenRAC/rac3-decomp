#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0036B440 (src/levels/shared/L01_00363E68.c). */
#include "common.h"

#include "vu0.h"
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    u8 pad70[0x18]; unsigned long tag;
} SuckRefractQuad;
typedef struct {
    SuckRefractQuad draw;
    vu0_v4 basis[3]; vu0_v4 pos; vu0_v4 delta; vu0_v4 matrix[3];
} SuckRefractWork;
typedef int u128_00363E68 __attribute__((mode(TI)));
extern u128_00363E68 D_L01_001E2A40_00363E68[];
extern vu0_v4 hero_gravity_down_us;
extern vu0_v4 billboard_quad_corners_us[];
extern void fe_func_003D93B0(void *, s32, s32, s32);
extern void fe_func_0038CF68_00376178(void *, void *, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern void fe_func_0038D308(void *, void *);
extern void fe_func_0038D5F0(void *, void *, void *);
extern void fe_func_0038CE20_00363E68(u128_00363E68 *, u128_00363E68 *, f32);
extern void fe_func_0038D028(void *, void *, void *);
extern s32 fe_func_003A9440(s32, unsigned long);
extern void fe_func_003D2DA0(void *, s32, s32);
extern void fe_func_00389478(void *, f32 *, f32 *);
#include "vu0.h"
typedef struct { vu0_v4 r[3]; } AimBasis;
typedef struct {
    u8 pad0[0x34];
    u16 x34;
} SuckHeroMoby;
typedef struct {
    u8 pad0[0x6C0];
    AimBasis m6C0;
    u8 pad6F0[0x25C0 - 0x6F0];
    SuckHeroMoby *p25C0;
    s32 state;
    u8 pad25C8[0x2874 - 0x25C8];
    s16 x2874;
} SuckHeroView;
typedef struct {
    u8 pad0[0xC0];
    vu0_v4 xC0;
    vu0_v4 xD0;
    vu0_v4 xE0;
} SuckCannonMoby;
typedef struct {
    u8 pad0[0xC];
    s32 active;
    u8 pad10[0x1C - 0x10];
    void *part;
} Bolt_003649E8;
extern SuckHeroView D_001A4BE0_003649E8;
extern AimBasis D_L01_001E29E0_003649E8;
extern vu0_v4 D_L01_001E1AC0_003649E8 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1AD0_003649E8 __attribute__((section(".sdata")));
extern f32 D_L01_001E1AE0;
extern f32 D_L01_001E1AE4;
extern s16 D_L01_001E1B10_003649E8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_0028E3A0_003649E8[];
extern Bolt_003649E8 D_L01_0028CAA0_003649E8[];
extern s32 nitro_dome_blend_b;
extern s32 nitro_dome_blend_c;
extern f32 nitro_dome_texture;
extern s32 nitro_dome_colour;
extern f32 D_L01_001DD78C;
typedef struct {
    s16 ring;
    s16 seg;
    f32 dist;
    u8 pad8[4];
    s32 fast;
    f32 t;
    f32 rate;
    f32 speed;
    u8 *part;
} SuckVortexBolt;
extern SuckVortexBolt D_L01_0028CAA0_00364C20[];
extern vu0_v4 suck_vortex_test_points[][20];
extern vu0_v4 D_L01_002B3730[];
extern f32 D_L01_001E1AE8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001EAA20;
typedef struct {
    u8 pad0;
    u8 level;
    u8 pad2[0xEE];
} WeaponUpgradeRow;
extern WeaponUpgradeRow D_L01_002C5600_00364C20[];
extern u8 *D_L01_00221098_00364C20[];
extern u8 item_weapon_rows_us[];
void func_L01_00364180(void);
typedef int s128_365E28 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_365E28;
typedef struct { f32 x, y, z; } SuckArcPoint;
typedef struct { f32 u, v; } SuckArcUv;
extern SuckArcPoint D_L01_0028F1B0[];
extern s32 D_L01_0028F3A8[];
extern SuckArcUv D_L01_0028F450[];
extern s32 fe_func_003A9440(s32 a, unsigned long b);
extern s32 fe_func_00389598(s32 a);
extern void fe_func_0038C750(void);
extern f32 fe_func_0038DB48(f32 a);
extern f32 fe_func_0038D098(f32 a);
extern void func_0037E4B8(V4_365E28 *v, f32 a, f32 b, f32 c);
extern void fe_func_0038D028(void *a, void *b, void *c);
extern void fe_func_003D3A24(s32 n, void *a, void *b, void *c, s32 d);
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
extern void fe_func_0038D328(s128 *, S_38C110v *);
extern void fe_func_0038D640(s128 *, void *, s128 *);
extern void fe_func_0038CE20(s128 *, s128 *, f32);
extern void func_L01_00365E28(s128 *, f32, f32, f32, s32, f32, s32, s32);
extern s16 D_L01_001E1B10;
extern void func_L01_00364180();
extern void func_L01_00404808(void *, void *);
#include "vu0.h"
typedef struct {
    s16 idx;
    s16 pad2;
    f32 len;
    u8 pad8[4];
    s32 flag;
    u8 pad10[12];
    u8 *obj;
} Rope_00366240;
extern f32 nitro_dome_texture;
extern s32 nitro_dome_blend_c;
extern s32 D_L01_001DD7DC;
extern s32 nitro_dome_blend_b;
extern Rope_00366240 D_L01_0028CAA0[];
extern vu0_v4 D_L01_0028E390[];
typedef int Q_00366400 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x1224];
    s32 x1224;
    u8 pad1228[0x25C0 - 0x1228];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x27D4 - 0x25C8];
    s32 x27D4;
    s32 x27D8;
    s32 x27DC;
} RefractorHeroView;
extern RefractorHeroView D_001A4BE0_00366400;
extern u8 sound_slots_base_us[];
extern u8 *D_L01_001E1CC4;
extern s32 D_L01_001E1CC0, D_L01_001E1CC8, D_L01_001E1CCC, D_L01_001E1CD0, D_L01_001E1CD4, D_L01_001E1D00;
extern s32 D_L01_001E1B60[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B70[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B80_00366400[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1C20, D_L01_001E1C28, D_L01_001E1C68;
extern s32 D_L01_001E1C24, D_L01_001E1C60, D_L01_001E1C6C;
extern u8 D_L01_001E1C70_00366400[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1C74_00366400[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1C80_00366400[] __attribute__((section(".sdata")));
extern Q_00366400 D_L01_001E1CE0_00366400 __attribute__((section(".sdata")));
extern Q_00366400 D_L01_001E1CF0_00366400 __attribute__((section(".sdata")));
extern void fe_func_003A4F28(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        fe_func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
#include "vu0.h"
extern vu0_v4 D_L01_001E1C40_00366BE0[1] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1C50_00366BE0[1] __attribute__((section(".sdata")));
typedef struct { u8 pad0[0x80]; vu0_v4 v80; u8 pad1[0x25C0 - 0x90]; u8 *object; } RefractorMuzzleHeroView;
extern RefractorMuzzleHeroView D_001A4BE0_00366BE0;
extern s128 hero_position_us;
extern f32 D_L01_001E1C64;
extern s128 D_L01_001E1C30_00366CD0 __attribute__((section(".sdata")));
extern s128 D_L01_001E1C40 __attribute__((section(".sdata")));
extern s128 D_L01_001E1C50 __attribute__((section(".sdata")));
extern s32 hero_state_us[];
extern s32 D_L01_001E1C60;
extern f32 D_L01_001E1C64;
extern void fe_func_0038CB78(void *, s32, s32);
extern void func_L01_0043A430(s32, s32, void *);
typedef struct {
    u8 pad[0x1200];
    u8 *p1200;
    u8 pad2[0x24];
    s32 mode1228;
} RefractorHeldItemView;
extern RefractorHeldItemView hero_us;
extern s128 D_L01_001E1C30[1] __attribute__((section(".sdata")));
extern f32 D_L01_001E1C28;
#include "vu0.h"
#include "vu0.h"
extern s32 D_L01_001E1B60[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B70[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B80[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1B90[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1BD0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1C10[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1C24;
extern s32 D_L01_001E1CD4;
extern s32 D_L01_001DFB40;
extern f32 D_L01_001E1C20;
extern s32 D_L01_001E1CD0;
extern s32 level_current_us;
extern f32 D_L01_002B3870[];
#include "vu0.h"
extern s32 level_current_us;
extern s32 D_L01_001E1CE0;
extern s32 D_L01_001E1CF0;
extern f32 fe_func_0038CF00(void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 D_L01_001E1C70;
#include "vu0.h"
typedef struct { u8 p0[0x10]; s32 x10; } Obj24_00367688;
typedef struct { u8 p0[0x24]; Obj24_00367688 *p24; u8 p28[0x70]; s32 x98; } BeamTraceHeroMoby;
typedef struct { u8 pad[0x25C0]; BeamTraceHeroMoby *hero; } BeamTraceHeroView;
extern BeamTraceHeroView D_001A4BE0_00367688;
extern s32 level_current_us;
extern vu0_q D_L01_001EAA20_00367688;
extern void fe_func_0038CE20(s128 *, s128 *, f32);
extern void func_L01_0040BE10_00367688(void *, void *);
extern void fe_func_003C7C38(void *);
extern void func_L01_003F3740_00367688(s32);
extern void func_L01_003F3768_00367688(s32);
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 D_L01_002B3870_00367780[];
extern s32 D_L01_001E1CD0_00367780;
extern s32 D_L01_001E1C24_00367780;
extern f32 D_L01_001E1C20_00367780;
extern s32 D_L01_001DFB40_00367780;
#include "vu0.h"
typedef struct BeamHitMoby {
    u8 pad0[0x24];
    struct { u8 pad[0x46]; u8 x46; } *p24;
    u8 pad28[0x34 - 0x28];
    u16 flags34;
    u8 pad36[0x68 - 0x36];
    s32 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 oclass;
    u8 padAC[0xB8 - 0xAC];
    struct BeamHitMoby *pB8;
    u8 padBC[0x100 - 0xBC];
} BeamHitMoby;
typedef struct {
    u8 pad[0x25C0];
    struct BeamUpdateHeroMoby *p25C0;
    s32 x25C4;
} BeamUpdateHeroView;
typedef struct BeamUpdateHeroMoby {
    u8 pad0[0x24];
    struct { u8 pad[0x10]; s32 x10; } *p24;
    u8 pad28[0x98 - 0x28];
    s32 x98;
} BeamUpdateHeroMoby;
typedef struct {
    void (*f0)(void *, void *);
    void (*f4)(void *, void *, s32);
} BeamReceiverOps;
typedef struct {
    BeamHitMoby *(*f0)(void *, void *);
    s32 (*f4)(void *, void *, void *);
} BeamSourceOps;
typedef struct {
    u8 pad0[0x18];
    BeamHitMoby *m18;
    u8 pad1C[4];
    vu0_v4 v20;
} BeamCollHit;
typedef struct {
    u8 pad0[0x18];
    BeamHitMoby *m18;
    s16 x1C;
} BeamDamageRecord;
typedef struct {
    s128 v;
    u8 pad10[8];
    u8 x18;
    s16 x1A;
    u8 pad1C[0x14];
} BeamDamageInfo;
extern BeamHitMoby *D_L01_001E1CC4_00367780;
extern vu0_v4 D_L01_001E1C40_00367780[1] __attribute__((section(".sdata")));
typedef struct {
    vu0_v4 pos;
    vu0_v4 v;
    s32 state;
    s32 timer;
} RefractorBeam;
extern RefractorBeam D_L01_001E1CE0_00367780 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1C50_00367780[1] __attribute__((section(".sdata")));
extern u8 D_L01_001E29C0_00367780[];
extern BeamCollHit D_L01_001EAA00_00367780;
extern BeamHitMoby *D_L01_001E001C_00367780;
extern BeamHitMoby *D_L01_001E1CC8_00367780;
extern s32 D_L01_001E1CCC_00367780;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 D_L01_002F1510_00367780[];
extern f32 D_L01_001DAA30_00367780;
extern BeamReceiverOps *func_L01_0043B568_00367780(s32, s32, s32);
extern BeamSourceOps *func_L01_0043B548_00367780(s32, s32);
extern void func_L01_00367688_00367780(void *, void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void func_L01_0040BE10_00367780(void *, void *);
extern void fe_func_003C7C38(void *);
extern void func_L01_003F3740_00367780(s32);
extern void func_L01_003F3768_00367780(s32);
extern void func_L01_00367590_00367780(void);
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_0041A4F0_00367780(void);
extern void fe_func_0038CE90(void *, void *, void *);
extern f32 func_L01_00443A18_00367780(f32, f32);
extern void func_L01_00446760_00367780(void *, void *, s32, f32, void *);
extern s32 fe_func_003D4D00(void *, s32, f32, s32, void *);
extern s32 fe_func_003C4B50(void *);
extern BeamDamageRecord *fe_func_00382348(void *);
extern s32 func_L01_004AAC98_00367780(s32, s32, void *, s32);
extern s32 fe_func_0038CAD0(void *);
extern s32 D_L01_001E1D00;
extern f32 D_L01_001E1C64;
extern f32 D_L01_001E1C70;
extern f32 D_L01_001E1C68;
extern f32 D_L01_001E1C20;
#include "vu0.h"
extern s32 D_L01_001DFB40;
extern f32 D_L01_001E1C28;
#include "vu0.h"
typedef struct {
    s32 mode;
    f32 width;
    u32 color0, color1;
    s32 count;
    u8 pad[12];
    vu0_v4 origin, target;
} RefractorBeamRibbon;
extern s32 D_L01_001E1B80_003687C8[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1C10_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1B90_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1BD0_003687C8[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1C28_003687C8;
extern f32 D_L01_001E1C64;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_368B30;
typedef struct {
    V4_368B30 pos[4];
    u32 rgba[4];
    f32 uv[4][2];
    unsigned long count;
    unsigned long tex;
    unsigned long tex0;
    unsigned long alpha;
} RefractorFlashQuad;
typedef struct { u8 pad0[0x150]; s16 x150; s16 x152; } FlashScreenSize;
extern s128 hero_position_us;
extern FlashScreenSize screen_state_us;
extern s32 D_L01_001DFB40;
extern f32 D_L01_001E1C28_00368B30;
extern V4_368B30 D_L01_001E1C40_00368B30 __attribute__((section(".sdata")));
extern V4_368B30 D_L01_001E1C50_00368B30 __attribute__((section(".sdata")));
extern f32 D_L01_001E1C64;
extern f32 D_L01_001E1C68;
extern s32 D_L01_001E1CC0;
extern s32 D_L01_001E1CE0;
extern s32 D_L01_001E1CF0;
extern s32 D_L01_001E1D00;
extern f32 D_L01_002B3870[];
extern V4_368B30 D_L01_001E2A40_00368B30;
typedef struct { u8 pad0[0x24]; f32 scale; } RedGlowClass;
typedef struct {
 u8 pad0[0x10]; s128 pos; u8 state; u8 pad21[3]; RedGlowClass *cls;
 u8 pad28[4]; f32 scale; u8 pad30[4]; u16 flags;
 u8 pad36[0x62]; s32 data; u8 pad9C[0x24]; s128 rot[3]; f32 angles[4];
} RedGlowMoby;
extern s128 D_L01_001E2A40[];
#include "vu0.h"
#include "vu0.h"
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } InfectorSprayWeaponRow;
typedef struct { u8 pad0[0x1A4]; u8 *table; } ParticleTextureTable;
extern s32 D_L01_001E1D10;
extern u16 D_001A8BB0[];
extern u8 item_weapon_rows_us[];
extern InfectorSprayWeaponRow weapon_table_l01_us_l01[];
extern s128 D_L01_001DD7F0[] __attribute__((section(".sdata")));
extern s32 game_mode_current_us;
extern u8 *hero_pad_us;
extern s128 D_L01_001E29E0[];
extern ParticleTextureTable D_L01_00221098;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
typedef struct {
    u8 p0[0x80];
    s128 x80;
    u8 p90[0x1210 - 0x90];
    s32 x1210;
    u8 p1214[0x1220 - 0x1214];
    s32 x1220;
    u8 p1224[0x16B0 - 0x1224];
    s32 x16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *x25C0;
    s32 x25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 p25EE[0x2874 - 0x25EE];
    s16 x2874;
} H_00369700;
#define H369700 (*(H_00369700 *)&D_001A4BE0)
#include "vu0.h"
typedef int Q_00369C48 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x1C];
    s32 f1C;
} S_00369D80_1C;
typedef struct {
    u8 pad[0x68];
    S_00369D80_1C *f68;
    u8 pad2[0x4C];
    s32 fB8;
} S_00369D80;
extern s32 fe_func_00382498(s32, s32);
extern void *func_L01_003E0058(void *, void *, s32);
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; s128 pos; u8 state; u8 p21[15];
    u8 opacity; u8 mode; u16 distance; u16 flags; u8 p36[0x32];
    void *data;
} ShockRayMoby;
typedef struct {
    s128 pos; u8 p10[0x10]; s128 velocity; s32 p30;
    s32 arg; s32 time; f32 step; u8 p40[0x10]; s128 target; f32 value;
} ShockRayVars;
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u8 *sparkle_textures_us_l01[];
extern u8 *D_L01_00221098_0036AB88[];
#include "vu0.h"
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) V_0036B078;
typedef struct { V_0036B078 pos[4]; u32 color[4]; float uv[8]; u8 tail[0x20]; } ShockRayQuad;
extern s32 suck_refract_roll_third_a, suck_refract_roll_third_b;
extern V_0036B078 D_L01_001E2A40_0036A560;


/* localdecomp:start func_L01_0036A560 */
#include "vu0.h"
extern f32 func_00388A28(f32, f32);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

void shock_blaster_ray_end_us(V4_365E28 *origin) {
    V4_365E28 delta, velocity, position;
    f32 angle, speed, tilt, yaw;
    f32 life;
    s32 type, i;

    vec_sub_ab(&delta, &D_L01_001E2A40_0036A560, origin);
    angle = func_00388A28(delta.x, delta.y);
    for (i = 14; i >= 0; i--) {
        speed = func_0037E250(0.5f, 1.0f);
        type = rand_range_signed(1.0f, 2.0f);
        func_0037E250(0.05f, 0.2f);
        life = 210000.0f;
        tilt = func_0037E250(0.0f, 1.3962634f);
        yaw = func_00389380(angle, rand_range_signed(0.0f, 1.3962634f));
        func_0037E4B8(&velocity, speed * 0.0166666675f, yaw, tilt);
        position.x = origin->x + rand_range_signed(0.0f, 0.1f);
        position.y = origin->y + rand_range_signed(0.0f, 0.1f);
        position.z = origin->z + rand_range_signed(0.0f, 0.1f);
        particle_spawn_ember_us(&position, &velocity, 30, 127, 0x7F7F7F, type,
            func_0037E250(0.05f, 0.2f) * life, 500.0f, 1.0f, 0.0f, 2.0f);
    }
}
/* localdecomp:end func_L01_0036A560 */
