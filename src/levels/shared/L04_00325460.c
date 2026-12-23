#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00325460 */
typedef struct {
    s16 h0, h2, h4, pad6;
    f32 f8, fC, f10, f14;
    s32 w18, w1C, w20, w24, w28, w2C, w30, w34, w38;
    void *p3C;
} P_325460;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30, pad31;
    s16 h32;
    u8 pad34[0x68 - 0x34];
    P_325460 *vars;
    u8 pad6C[0xC0 - 0x6C];
    vu0_v4 vC0, vD0, vE0;
} M_325460;
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 w28, w2C;
    u8 pad30[0x380 - 0x30];
    vu0_v4 v380;
    u8 pad390[0x460 - 0x390];
} Player_325460;
extern M_325460 *func_003C24B0(s32, s32);
extern Player_325460 D_L04_001E2840[];
extern s32 D_001D52F0;
extern void func_0038CF68(void *, void *, f32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_L01_0044C870(void *, void *, void *, void *);
extern s32 func_0038DC20(void *, f32);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_L04_00325C08(void *, void *, void *, f32);
/* Spawns an explosion moby (class 0x13A0) at a position, sets its particle counts and flags and
   bursts its particles; returns the moby, or 0. With shake set, a fully visible blast within 48
   units of the camera also shakes it; the screen distortion is kept only when the camera faces
   the blast. */
M_325460 *func_L04_00325460(vu0_v4 *pos, s32 shake, s32 flame_count, s32 orange_count, s32 red_count, s32 smoke_count, s32 spark_count, s32 distort,
                            s32 dome, s32 screen_flash, s32 w38, void *parent, f32 scale, f32 blast_size) {
    vu0_v4 to_camera, basis, carry, bounds, aim;
    M_325460 *moby = func_003C24B0(0x13A0, 0x80);
    if (moby) {
        P_325460 *pvars;
        moby->b30 = 0xFF;
        moby->h32 = 0x1FF;
        moby->b20 = 0;
        pvars = moby->vars;
        *(vu0_q *)&moby->pos = *(vu0_q *)pos;
        moby->pos.w = 1.0f;
        vec_sub_ba(&to_camera, &D_L04_001E2840[D_001D52F0].pos, &moby->pos);
        func_0038CF68(&to_camera, &to_camera, 1.0f);
        func_003C5180(&moby->pos, &basis, 1);
        moby->vC0 = to_camera;
        func_0038CE90(&moby->vD0, &moby->vC0, &basis);
        func_0038CF68(&moby->vD0, &moby->vD0, 1.0f);
        func_0038CE90(&moby->vE0, &moby->vD0, &moby->vC0);
        moby->vC0.w = moby->vD0.w = moby->vE0.w = 0.0f;
        pvars->f14 = scale;
        pvars->h0 = 50;
        pvars->w20 = flame_count;
        pvars->w24 = orange_count;
        pvars->w28 = red_count;
        pvars->w2C = smoke_count;
        pvars->w30 = spark_count;
        pvars->w34 = dome;
        pvars->h2 = 50;
        pvars->f8 = scale + scale;
        pvars->fC = scale * 4.0f;
        pvars->w1C = screen_flash;
        pvars->w38 = w38;
        pvars->w18 = distort;
        pvars->p3C = parent;
        qzero(&carry);
        if (parent) func_L01_0044C870(moby, parent, &moby->pos, &carry);
        bounds = moby->pos;
        bounds.w = scale * 3.0f;
        if (func_0038DC20(&bounds, 511.0f) == 1) {
            pvars->h4 = 8;
            pvars->f10 = 0.125f;
            if (shake && func_L01_0040E548(pos, &D_L04_001E2840[D_001D52F0].pos) < 2304.0f) {
                D_L04_001E2840[0].w28 = 33;
                D_L04_001E2840[0].f20 = 0.075f;
                D_L04_001E2840[0].w2C = 0;
            }
            if (pvars->w18) {
                f32 angle;
                vec_sub_ab(&aim, &moby->pos, &D_L04_001E2840[D_001D52F0].pos);
                func_0038CF68(&aim, &aim, 1.0f);
                angle = func_0038D0C8(func_0038CE68(&aim, &D_L04_001E2840[D_001D52F0].v380));
                if (1.5707963705062866f - angle < 0.45378559827804565f) pvars->w18 = 1;
                else pvars->w18 = 0;
            }
        } else {
            pvars->h4 = 0;
            pvars->w18 = 0;
        }
        func_L04_00325C08(moby, &basis, &carry, blast_size);
    }
    return moby;
}
/* localdecomp:end func_L04_00325460 */
