#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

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

extern s32 fe_func_0038CAD0(s32);
extern void fe_func_003C2880(Moby_0031BEF0 *);
void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);
#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)
extern void fe_func_003C2880(Moby_0031BEF0 *);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_0038CF68(f32 *, s32, f32);
/* localdecomp:start func_L01_0031D6C0 */
extern void func_0039FE80(s32, s32, u8 *);
extern void func_L01_0032FE90(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern void gravity_up(u8 *, float *);
extern void func_00388830(f32 *, s32, f32);
extern void func_00388758(float *, float *, float *);
extern float func_0037E2A8(void);
extern float func_0037E250(float, float);
extern void func_0037E4B8(float *, float, float, float);
extern void func_003888C8(float *, float *, float *);
extern u8 *bouncer_bomblet_spawn_us(u8 *, float *, s32, s32, s32);
extern void projectile_curve_release(s32);
extern s32 carry_platform_us;
__asm__(".extern D_L01_001DC8B4, 4");
extern s32 bouncer_bomblet_count_us;

/* bouncer_canister_burst: plays a sound, spawns two bursts of effect particles, then fires a ring
 * of bouncer_bomblet_spawn fragments in random directions around the up axis, finishing with a call
 * that takes the state's value at +0x30. */
void bouncer_canister_burst_us(u8 *object) {
    int i;
    float basis[3][4];
    float perpendicular[4];
    float direction[4];
    u8 *state = *(u8 **)(object + 0x68);
    u8 *fragment;
    float strength;
    float heading;
    float elevation;
    float speed;
    int j;

    func_0039FE80(0, 0, object);
    strength = 0.7f;
    for (j = 0; j < 2; j++) {
        func_L01_0032FE90(strength, object + 0x10, 1, 14, 10, 15, 10, 20, 0,
                          1, 0, 1, 0, 0, 0, 0, carry_platform_us, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0.0f, 0.0f, 0.0f);
        strength += 0.3f;
    }
    gravity_up(object + 0x10,basis[2]);
    perpendicular[0] = basis[2][2];
    perpendicular[1] = basis[2][2];
    perpendicular[2] = -(basis[2][0] + basis[2][1]);
    func_00388830(basis[0], (s32)perpendicular, 1.0f);
    func_00388758(basis[1], basis[0], basis[2]);
    basis[0][3] = basis[1][3] = basis[2][3] = 0.0f;
    for (i = 0; i < bouncer_bomblet_count_us; i++) {
        heading = func_0037E2A8();
        if (*(s32 *)(state + 0x2C) != 0) {
            elevation = func_0037E250(0.69813168f, 1.30899692f);
            speed = func_0037E250(4.0f, 12.0f) * 0.0166666675f;
        } else {
            elevation = func_0037E250(0.87266463f, 1.57079637f);
            speed = func_0037E250(4.0f, 9.0f) * 0.0166666675f;
        }
        func_0037E4B8(direction, speed, heading, elevation);
        direction[3] = 0.0f;
        func_003888C8(direction, direction, basis[0]);
        fragment = bouncer_bomblet_spawn_us(object + 0x10,direction, i, *(s32 *)(state + 0x2C), 0);
        if (fragment != 0) *(s32 *)(fragment + 0xB8) = *(s32 *)(object + 0xB8);
    }
    projectile_curve_release(*(s32 *)(state + 0x30));
}
/* localdecomp:end func_L01_0031D6C0 */
