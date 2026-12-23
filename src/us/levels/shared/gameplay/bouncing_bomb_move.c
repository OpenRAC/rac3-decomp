#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0031FD50 (src/levels/shared/L01_0031C1D0.c). */
#include "common.h"

typedef struct {
    u8 pad[104];
    s32 f68;
} Moby_0031BEF0;
typedef struct {
    u8 pad0[0x24];
    u8 *x24;
    u8 pad28[0xC];
    u16 h34;
} ShotHitMoby;
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 pad1C[0x14];
} ShotDamageHeaderView;
typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} WeaponDamageRow;
typedef struct {
    u8 pad0[0x18];
    ShotHitMoby *x18;
} ShotCollResult;
typedef struct { u8 b[320]; } HydraChargeArcPoints;
typedef struct { u8 b[160]; } HydraSparkArcPoints;
typedef struct { u8 x0; u8 x1; u8 pad[238]; } HydraChargeWeaponRow;
typedef struct { u8 pad[80]; s32 idx; } HydraSoundVars;
typedef struct { u8 pad[104]; HydraSoundVars *sub; } HydraSoundMoby;

typedef int Q_0031C1D0 __attribute__((mode(TI)));
typedef struct {
    s32 life;
    f32 reciprocal;
    s32 elapsed;
    s32 unused;
    f32 x, y, z, w;
    s32 a, b, c, d;
    f32 velocity[3];
    s32 e;
} P_0031C1D0;
typedef struct {
    u8 pad0[0x10];
    Q_0031C1D0 pos;
    u8 state;
    u8 pad21[0xF];
    u8 opacity;
    u8 enabled;
    u16 alpha;
    u16 flags;
    u8 pad36[0x32];
    P_0031C1D0 *p;
} BeamEffectMoby;
extern s32 func_00388398(s32);
extern void func_003BD360(Moby_0031BEF0 *);
extern void func_L01_00404A10_0031C348(void *, Moby_0031BEF0 *);
extern void func_L01_0031C398();
#include "vu0.h"
typedef struct { s32 ticks; float rate,scroll,pad; float scale[4]; u32 colors[4]; float start[3]; u32 endcolor; } BeamEffectVars;
extern vu0_v4 D_L01_001E29C0;
void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);
#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)
extern void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);
extern short *D_L01_0021DE20[];
extern int D_L01_001E001C;
#include "vu0.h"
extern vu0_v4 hero_position_us;
extern s32 func_L01_00456500(vu0_v4 *, s32);
extern void func_003BD360(Moby_0031BEF0 *);
extern s32 func_L01_003F7EE8(u8 *a0);
extern void func_L01_004450F0(u8 *a0, s32 a1, s32 a2);
typedef struct {
 u8 pad0[0xBD8]; u8 *lockTarget;
 u8 padBDC[0x1210-0xBDC]; s32 fireButton;
 u8 pad1214[0x1220-0x1214]; s32 handTicks;
 u8 pad1224[0x1430-0x1224]; u8 *target;
 u8 pad1434[0x16B0-0x1434]; s32 f16B0;
 u8 pad16B4[0x16D4-0x16B4]; s32 f16D4; s32 f16D8;
 u8 pad16DC[0x25C0-0x16DC]; u8 *moby; s32 state;
 u8 pad25C8[0x25E9-0x25C8]; u8 firing;
 u8 pad25EA[3]; u8 noFiring;
 u8 pad25EE[0x28BC-0x25EE]; s32 aimingWait;
} N90HeroView;
typedef struct {
 u8 pad0; u8 level; u8 pad2[0x50-2]; f32 cooldown; u8 pad54[0xF0-0x54];
} BouncerWeaponRow;
extern N90HeroView hero_us;
extern u8 item_weapon_rows_us[],item_flags_us[];
extern WeaponDamageRow weapon_table_l01_us_l01[];
extern s32 storm_gun_core_position_us;
extern s32 game_mode_current_us;
extern u8 *hero_pad_us;
extern u8 D_L01_002AE840[];
#include "vu0.h"
extern u8 D_L01_001DC860[8];
extern void fe_func_0038D000_0031D188(void *, void *, void *);
extern u8 *func_L01_0031D3D0(s32, s32, s32);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern void func_L01_00443B88(f32 *, f32, f32);
extern u8 *func_L01_004669B0(f32, f32, f32, f32, u8 *, s32, f32 *, u32, s32);
extern void func_00388830(f32 *, s32, f32);
extern void func_L01_003006C0(u8 *, u8 *, s32, s32);
extern u8 bouncer_fire_rumble_us[];
extern void func_L01_004C70A8(u8 *, u8 *, s32, s32, float);
typedef int Q_0031D3D0 __attribute__((mode(TI)));
extern f32 D_L01_001DC888;
extern f32 D_L01_001DC87C;
extern s32 fe_func_003A52A0(s32, s32, u8 *);
extern void func_L01_0032FE90(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern void func_L01_004C7D98(u8 *, float *);
extern void func_00388830(f32 *, s32, f32);
extern void fe_func_0038CE90(float *, float *, float *);
extern float fe_func_00382538(void);
extern float fe_func_003824E0(float, float);
extern void fe_func_00382760(float *, float, float, float);
extern void fe_func_0038D000(float *, float *, float *);
extern u8 *func_L01_0031E788(u8 *, float *, s32, s32, s32);
extern void func_L01_004C8668(s32);
extern s32 D_L01_001DAFEC;
extern s32 D_L01_001DC874;
typedef int Q_0031DE80 __attribute__((mode(TI)));
typedef union { Q_0031DE80 q; f32 f[4]; } V_0031DE80;
extern ShotCollResult coll_result_us[];
extern ShotHitMoby *hero_moby[];
extern u8 arcing_shot_weapon_row_us[];
extern WeaponDamageRow weapon_table_l01_us_l01[];
extern s32 func_003CE740(void *, void *, s32, u8 *, s32);
extern void func_00388830(f32 *, s32, f32);
extern void func_L01_00446760(ShotDamageHeaderView *, u8 *, s32, f32, f32 *);
extern void func_L01_00446978(ShotHitMoby *, ShotDamageHeaderView *);
extern void func_L01_0031E3B8(u8 *, s32, s32, u8 *);
typedef int Q_0031E148 __attribute__((mode(TI)));
typedef union { Q_0031E148 q; f32 f[4]; } V_0031E148;
typedef struct { u8 pad0[0x14]; f32 phase, growth; } ArcingShotDrawVars;
extern u8 arcing_shot_weapon_row_us[];
extern WeaponDamageRow weapon_table_l01_us_l01[];
typedef int s128_0031E788 __attribute__((mode(TI)));
typedef struct {
    f32 velocity[4];
    f32 spin[4];
    s16 life;
    s16 arm;
    s32 heavy;
    s32 x28;
    s32 annihilator;
} BouncerBombletVars;
extern s32 D_L01_001DC8A4;
extern s32 D_L01_001DC8A8;
extern f32 bouncer_bomblet_count_us;
extern f32 bouncer_canister_radius_us;
extern s32 bouncer_canister_heavy_radius_scale_us;
extern u8 *fe_func_003C24B0(s32, s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_00382538(void);
extern void fe_func_0038D308(u8 *matrix, u8 *rotation);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_003C4840(f32 *out, u8 *axis, f32 angle);
extern s32 func_L01_004C85C8(u8 *moby, s32 a1, f32 x, f32 y, f32 z);
extern void func_L01_00445F40(u8 *moby, s32 class_id);
extern void fe_func_003C7C38(u8 *moby);
#include "vu0.h"
typedef struct { s16 age, life, active; s16 pad6; f32 start, end, fade; s32 pad14; s32 glow, background; u8 pad20[0x18]; s32 beam; } FlashEffectVars;
typedef struct { u8 pad[0x150]; s16 width, height; } ScreenSizeView;
typedef struct { f32 position[4][4]; u32 color[4]; f32 uv[8]; u8 pad[0x20]; } __attribute__((aligned(16))) Packet_0031F2E8;
extern ScreenSizeView screen_state_us;
extern s32 D_001D545C_sda;
extern s32 current_view_index_us;
typedef struct { vu0_v4 position; u8 pad[0x450]; } Camera_0031F2E8;
extern Camera_0031F2E8 D_L01_001E2A40[];
#include "vu0.h"
typedef struct { f32 u, v; } DistortionQuadUv;
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    DistortionQuadUv uv[4];
    long x70, x78, x80, x88;
} DistortionQuad;
typedef struct { vu0_v4 pos; u8 p10[0x1C0]; vu0_v4 up; u8 p1E0[0x460 - 0x1E0]; } CameraTransformView;
extern s32 current_view_index_us;
extern CameraTransformView D_L01_001E2A40_0031F688[];
extern vu0_v4 billboard_quad_corners_us[4];
extern void fe_func_003D93B0(void *, s32, s32, s32);
extern void fe_func_0038D5F0(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void fe_func_0038D028(void *, void *, void *);
extern void fe_func_003D2DA0_0031F688(void *, s32, s32);
extern void fe_func_00389478(void *, f32 *, f32 *);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_003A9440(s32, unsigned long);
extern void bouncing_bomb_move(u8 *a0);
extern u8 *func_L01_0046CA28(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void func_L01_0031FC60(u8 *a0);
extern f32 fe_func_0038DAB8(f32, f32);
typedef int Q_0031FC60 __attribute__((mode(TI)));
typedef union { Q_0031FC60 q; f32 f[4]; } V_0031FC60;


/* localdecomp:start func_L01_0031F858 */
/* The position and the unit z vector live in VU0 registers (p, z); with only vf1/vf2 in the "j"
 * class, reload spills them to 0xC0/0xD0(sp) as retail does. */
typedef int Q_0031FD50 __attribute__((mode(TI)));
typedef union { Q_0031FD50 q; f32 f[4]; } V_0031FD50 __attribute__((aligned(16)));
void bouncing_bomb_move(u8 *obj) {
    extern s32 coll_sphere_push(void *, f32, s32, void *);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern void vec_reflect(void *, void *, void *);
    extern f32 func_00388770(void *);
    V_0031FD50 old, drag, correction;
    vu0_q p, z, a, r;
    u8 *vars = *(u8 **)(obj + 0x68);
    u8 *collision;
    u8 *hit;
    V_0031FD50 *prev;

    if (vars == 0) {
        return;
    }
    prev = &old;
    old.q = *(Q_0031FD50 *)(obj + 0x10);
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(vu0_v4 *)(obj + 0x10)));
    __asm__("vmr32.xyzw %0, vf0" : "=j"(z));
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)vars));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(p));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(obj + 0x10)) : "j"(r));
    __asm__("sqc2 %1, %0" : "=m"(drag) : "j"(z));
    func_003886E8(&drag, &drag, 0.00305555575f);
    vec_sub_ab(vars, vars, &drag);
    if (coll_sphere_push(obj + 0x10, 0.1f, 0, obj)) {
        class_sound_play(2, 0, obj, *(s16 *)(obj + 0xAA));
        collision = (u8 *)coll_result_us;
        hit = *(u8 **)(collision + 0x18);
        if (hit != 0) {
            goto hit_test;
        }
        goto reflect;
    } else if (func_003CE740(prev, obj + 0x10, 0x10, obj, 0)) {
        class_sound_play(2, 0, obj, *(s16 *)(obj + 0xAA));
        collision = (u8 *)coll_result_us;
        hit = *(u8 **)(collision + 0x18);
        if (hit != 0) {
        hit_test:
            if ((u32)(*(u16 *)(hit + 0xAA) - 0x109E) < 2) {
                goto finish;
            }
            if (hit == *(u8 **)(obj + 0xB8)) {
                goto finish;
            }
        reflect:
            *(Q_0031FD50 *)(obj + 0x10) = *(Q_0031FD50 *)(collision + 0x30);
            vec_reflect(vars, vars, collision + 0x40);
            *(f32 *)(vars + 8) += *(f32 *)(vars + 8);
            func_003886E8(vars, vars, 0.208333343f);
        } else {
            *(Q_0031FD50 *)(obj + 0x10) = *(Q_0031FD50 *)(collision + 0x20);
            func_00388830(correction.f, (s32)(collision + 0x40), 0.1f);
            vec_add_ab(obj + 0x10, obj + 0x10, &correction);
            vec_reflect(vars, vars, collision + 0x40);
            *(f32 *)(vars + 8) += *(f32 *)(vars + 8);
            func_003886E8(vars, vars, 0.208333343f);
        }
    }
finish:
    if (func_00388398((s32)(vars + 0x18)) || func_00388770(vars) < 0.00833333377f) {
        class_sound_play(1, 0, obj, *(s16 *)(obj + 0xAA));
        func_L01_0032FE90(1.5f, obj + 0x10, 1, 10, 10, 10, 10, 30, 0,
                          0, 1, 0, 0, 0, 0, 0x10001, 0, 0x804020, 0x806040, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F804020, 0x28802020, 0xFF6020, 0,
                          0.0f, *(f32 *)(vars + 0x20), 2.0f);
        func_003BD360((Moby_0031BEF0 *)obj);
    }
}
/* localdecomp:end func_L01_0031F858 */
