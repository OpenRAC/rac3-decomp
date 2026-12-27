#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003E7C98 */
typedef struct GreenOrbGlowVarsUs {
    f32 unk_00;
    f32 unk_04;
    u8 pad8[0x2C - 0x8];
    f32 unk_2C;
    u8 pad30[0xC50 - 0x30];
    vu0_v4 vecs[12];
    f32 rot[12];
    f32 unk_D40;
} GreenOrbGlowVarsUs;
extern f32 D_001DF260_sda;
__asm__(".extern D_001DF260_sda, 4");
extern s32 D_001DF258_sda;
__asm__(".extern D_001DF258_sda, 4");
extern s32 D_001DF25C_sda;
__asm__(".extern D_001DF25C_sda, 4");
extern f32 D_001DF264_sda;
__asm__(".extern D_001DF264_sda, 4");
extern f32 D_001DF268_sda;
__asm__(".extern D_001DF268_sda, 4");
extern f32 D_001DF26C_sda;
__asm__(".extern D_001DF26C_sda, 4");
extern u32 D_001DF270_sda_003E7C98;
__asm__(".extern D_001DF270_sda_003E7C98, 4");
extern u32 D_001DF274_sda;
__asm__(".extern D_001DF274_sda, 4");
extern vu0_v4 final_boss_camera_position_us;
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void fx_billboard_us(void *, s32, u32, s32, f32, f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void fx_beam(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);

/* Draws a glowing energy effect at the moby: three fx_billboard layers with a pulsing colour and 12
 * fx_beam rays whose directions rotate around a global target and grow in length. */
void green_orb_glow_draw_us(struct Moby *obj) {
    vu0_v4 w;
    vu0_v4 p;
    vu0_v4 q;
    GreenOrbGlowVarsUs *vars;
    s32 i;
    s32 col;

    vars = obj->pvar;
    col = colour_lerp_us(D_001DF258_sda, D_001DF25C_sda, fast_sin_us(D_001DF260_sda) * 0.5f + 0.5f);
    D_001DF260_sda = angle_add_us(D_001DF260_sda, rand_range_us(D_001DF264_sda, D_001DF268_sda) * 0.017453292f * 0.016666668f);
    fx_billboard_us(&obj->position, 0x43, col, 1, 2.25f, -0.1f, vars->unk_00);
    fx_billboard_us(&obj->position, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -vars->unk_04);
    fx_billboard_us(&obj->position, 0x4B, 0xDFFFFFFF, 3, 2.0f, 0.025f, -vars->unk_00);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(&w, &final_boss_camera_position_us, &obj->position);
        vec_rotate_axis_us(&vars->vecs[i], &vars->vecs[i], &w, vars->rot[i]);
        vars->unk_2C = vars->unk_2C + 0.03f;
        if (vars->unk_2C > 2.5f) {
            vars->unk_2C = 2.5f;
        }
        vec_set_length_us(&vars->vecs[i], &vars->vecs[i], vars->unk_2C);
        vec_add_ab(&p, &vars->vecs[i], &obj->position);
        q = obj->position;
        fx_beam(&p, &q, 0x12, 1, D_001DF270_sda_003E7C98, D_001DF270_sda_003E7C98, D_001DF274_sda, D_001DF274_sda, D_001DF26C_sda, 3.0f, vars->unk_D40);
    }
    vars->unk_D40 = vars->unk_D40 - rand_range_us(0.025f, 0.035f);
    if (vars->unk_D40 <= -8.0f) {
        vars->unk_D40 = vars->unk_D40 + 8.0f;
    }
}
/* localdecomp:end func_L20_003E7C98 */
