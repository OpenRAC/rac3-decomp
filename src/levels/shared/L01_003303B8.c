#include "common.h"
/* localdecomp:start func_L01_003303B8 */
#include "vu0.h"
typedef struct { vu0_v4 pos; u8 pad10[0x10]; f32 f20; u8 pad24[4]; s32 w28; s32 w2C; u8 pad30[0x350]; vu0_v4 v380; u8 pad390[0xD0]; } C_003303B8;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
    s16 h1C;
    s16 h1E;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s16 h30;
    s16 h32;
    u8 pad34[2];
    s16 h36;
    s32 w38;
    s16 h3C;
    s16 h3E;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    s32 w58;
    s32 w5C;
    s32 w60;
    s32 w64;
    f32 f68;
    f32 f6C;
} V_003303B8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 pad31;
    s16 h32;
    u8 pad34[0x68 - 0x34];
    V_003303B8 *vars;
    u8 pad6C[0xC0 - 0x6C];
    vu0_v4 m[3];
} M_003303B8;
extern s32 D_L01_001D52F0;
extern C_003303B8 D_L01_001E2A40[];
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_L01_0044C870(u8 *, s32, u8 *, void *);
extern s32 func_L01_00459590(void *, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_L01_00331230(u8 *, void *, void *, f32);

/* Spawns an explosion moby (class 0x13A1) at a point and its first burst of effects. The
   arguments give particle counts, colors, damage and which extras to show; nearby in view it can
   also shake the camera. Returns the moby, or 0 if none was free. */
void *func_L01_003303B8(vu0_q *pos, s32 shake, s32 spark_count, s32 spark_count2, s32 spark_count3, s32 smoke_count, s16 glare_count, s16 debris_count,
                        f32 scale, f32 light_size, f32 damage, f32 damage_radius,
                        s16 ring, s16 dome, s16 screen_flash, s16 beam, s16 ground_burst, s16 spark_ring, s32 damage_flags, s32 platform,
                        s32 flame_color, s32 flame_color2, s32 spark_color, s32 spark_color2, s32 spark_color3, s32 spark_color4,
                        s32 smoke_color, s32 dome_color, s32 burst_color, s16 burst_variant)
{
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 drift;
    vu0_v4 sphere;
    vu0_v4 diff;
    M_003303B8 *moby = (M_003303B8 *)func_003C24B0(0x13A1, 0x80);
    V_003303B8 *vars;
    f32 view_angle;

    if (moby != 0) {
        moby->b30 = 0xFF;
        moby->state = 0;
        moby->h32 = 0xFF;
        vars = moby->vars;
        *(vu0_q *)&moby->pos = *pos;
        moby->pos.w = 1.0f;
        vec_sub_ba(&to_camera, &D_L01_001E2A40[D_L01_001D52F0].pos, &moby->pos);
        func_0038CF68(&to_camera, &to_camera, 1.0f);
        func_003C5180(&moby->pos, &up, 1);
        *(vu0_q *)&moby->m[0] = *(vu0_q *)&to_camera;
        func_0038CE90(&moby->m[1], &moby->m[0], &up);
        func_0038CF68(&moby->m[1], &moby->m[1], 1.0f);
        func_0038CE90(&moby->m[2], &moby->m[1], &moby->m[0]);
        moby->m[0].w = moby->m[1].w = moby->m[2].w = 0.0f;
        vars->w20 = spark_count;
        vars->w24 = spark_count2;
        vars->w28 = spark_count3;
        vars->w2C = smoke_count;
        vars->h32 = glare_count;
        vars->h1C = dome;
        vars->fC = scale;
        vars->h30 = debris_count;
        vars->h12 = vars->h10 = 50;
        vars->f0 = scale * 2.0f;
        vars->f4 = scale * 4.0f;
        vars->w38 = platform;
        vars->h1A = screen_flash;
        vars->h1E = beam;
        vars->h18 = ring;
        vars->h16 = ground_burst;
        vars->h3C = spark_ring;
        vars->h3E = 7;
        vars->w40 = flame_color;
        vars->w44 = flame_color2;
        vars->w48 = spark_color;
        vars->w4C = spark_color2;
        vars->w50 = spark_color3;
        vars->w54 = spark_color4;
        vars->w58 = smoke_color;
        vars->w5C = dome_color;
        vars->w60 = burst_color;
        vars->f6C = damage;
        vars->f68 = damage_radius;
        vars->w64 = damage_flags;
        vars->h36 = burst_variant;
        qzero(&drift);
        if (platform != 0) {
            func_L01_0044C870((u8 *)moby, platform, (u8 *)&moby->pos, &drift);
        }
        *(vu0_q *)&sphere = *(vu0_q *)&moby->pos;
        sphere.w = scale * 3.0f;
        if (func_L01_00459590(&sphere, 0, 128.0f) == 1) {
            vars->h14 = 8;
            vars->f8 = 0.125f;
            if (shake != 0 && func_L01_0040E548(pos, &D_L01_001E2A40[D_L01_001D52F0]) < 2304.0f) {
                D_L01_001E2A40[0].w28 = 0x21;
                D_L01_001E2A40[0].f20 = 0.075f;
                D_L01_001E2A40[0].w2C = 0;
            }
            if (vars->h18 != 0) {
                vec_sub_ab(&diff, &moby->pos, &D_L01_001E2A40[D_L01_001D52F0].pos);
                func_0038CF68(&diff, &diff, 1.0f);
                /* The ring is kept only when the explosion is within 26 degrees of where the
                   camera looks. */
                view_angle = 1.5707964f - func_0038D0C8(func_0038CE68(&diff, &D_L01_001E2A40[D_L01_001D52F0].v380));
                vars->h18 = 0;
                if (view_angle < 0.45378560f) {
                    vars->h18 = 1;
                }
            }
        } else {
            vars->h14 = 0;
            vars->h18 = 0;
        }
        func_L01_00331230((u8 *)moby, &up, &drift, light_size);
    }
    return moby;
}
/* localdecomp:end func_L01_003303B8 */
