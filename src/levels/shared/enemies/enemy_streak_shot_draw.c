#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_00350CB0 */
#include "vu0.h"
typedef struct { f32 x, y; } StreakShotUv;
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    StreakShotUv uv[4];
    long f70;
    u8 pad78[8];
    unsigned long tag;
} StreakShotQuad;
typedef struct {
    vu0_v4 velocity;
    f32 p10[3];
    f32 roll;
    u8 p20[8];
    f32 scroll;
} StreakShotVars;
typedef struct {
    u8 p00[0x10];
    vu0_v4 pos;
    u8 p20[0x48];
    StreakShotVars *vars;
} StreakShotMoby;
extern vu0_v4 camera_position;
extern f32 enemy_streak_shot_head_offset __attribute__((section(".data")));
extern void fx_quad_set_unit(void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draws the shot: textured streaks trailing behind it along its velocity, a spinning quad, and
   two camera-facing glows. Only the moby argument is used. */
void enemy_streak_shot_draw(u8 *a0, s32 a1, f32 a2, s32 a3, f32 a4, f32 a5, s32 a6, s32 a7, u8 *moby)
{
    StreakShotQuad quad;
    vu0_v4 view_dir, trail, tail, side, head;
    StreakShotMoby *shot = (StreakShotMoby *)moby;
    StreakShotVars *pvars = shot->vars;
    f32 roll, cos_roll, sin_roll;
    s32 i;
    s32 j;

    fx_quad_set_unit(&quad);
    fx_quad_setup(&quad, 0x1C, 1, 0x80);
    quad.col[0] = quad.col[1] = 0xFF1414FF;
    quad.col[2] = quad.col[3] = 0x80204080;
    quad.uv[0].x = 0; quad.uv[0].y = 0;
    quad.uv[1].x = 0; quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f; quad.uv[2].y = 0;
    quad.uv[3].x = 1.0f; quad.uv[3].y = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].x -= pvars->scroll;
        if (quad.uv[i].x <= 7.0f) {
            quad.uv[i].x += 7.0f;
        }
    }
    pvars->scroll += 0.1f;
    if (4.0f <= pvars->scroll) {
        pvars->scroll -= 4.0f;
    }
    vec_sub_ab(&view_dir, &shot->pos, &camera_position);
    vec_set_length(&trail, pvars, -2.0f);
    vec_add_ba(&tail, &shot->pos, &trail);
    vec3_cross(&side, &view_dir, &trail);
    vec_set_length(&side, &side, 0.2f);
    vec_set_length(&head, pvars, enemy_streak_shot_head_offset);
    vec_add_ba(&head, &shot->pos, &head);
    vec_add_ab(&quad.pos[0], &head, &side);
    vec_sub_ab(&quad.pos[1], &head, &side);
    vec_add_ab(&quad.pos[2], &tail, &side);
    vec_sub_ba(&quad.pos[3], &tail, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.col[0] = quad.col[2];
    quad.col[1] = quad.col[3];
    quad.col[2] = quad.col[3] = 0x801010;
    quad.pos[0] = quad.pos[2];
    quad.pos[1] = quad.pos[3];
    vec_add_ba(&quad.pos[2], &quad.pos[2], &trail);
    vec_add_ab(&quad.pos[3], &quad.pos[3], &trail);
    fx_quad_draw(&quad, 0, 0);
    vec_set_length(&trail, pvars, -4.0f);
    quad.uv[0].x = 0; quad.uv[0].y = 0;
    quad.uv[1].x = 0; quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f; quad.uv[2].y = 0;
    quad.uv[3].x = 1.0f; quad.uv[3].y = 1.0f;
    roll = pvars->roll;
    cos_roll = fast_cos(roll);
    sin_roll = fast_sin(roll);
    for (j = 0; j < 4; j++) {
        f32 uv[2];
        uv[0] = quad.uv[j].x - 0.5f;
        uv[1] = quad.uv[j].y - 0.5f;
        quad.uv[j].x = uv[0] * cos_roll - uv[1] * sin_roll;
        quad.uv[j].y = uv[0] * sin_roll + uv[1] * cos_roll;
        quad.uv[j].x += 0.5f;
        quad.uv[j].y += 0.5f;
    }
    pvars->roll = angle_add(pvars->roll, 0.17453292f);
    fx_quad_setup(&quad, 8, 1, 0x80);
    quad.f70 = 5;
    quad.col[0] = quad.col[1] = 0x5A141480;
    quad.col[2] = quad.col[3] = 0x808080;
    vec_set_length(&side, &side, 0.2f);
    vec_set_length(&head, pvars, enemy_streak_shot_head_offset);
    vec_add_ba(&head, &shot->pos, &head);
    vec_add_ab(&quad.pos[0], &head, &side);
    vec_sub_ab(&quad.pos[1], &head, &side);
    vec_add_ab(&tail, &head, &trail);
    vec_add_ab(&tail, &tail, &trail);
    vec_add_ab(&quad.pos[2], &tail, &side);
    vec_sub_ba(&quad.pos[3], &tail, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.col[0] = quad.col[1] = 0x5A141480;
    quad.col[2] = quad.col[3] = 0x808080;
    vec_set_length(&side, &side, 0.1f);
    vec_set_length(&head, pvars, 0.75f);
    vec_add_ba(&head, &shot->pos, &head);
    vec_add_ab(&quad.pos[0], &head, &side);
    vec_sub_ab(&quad.pos[1], &head, &side);
    vec_add_ab(&tail, &head, &trail);
    vec_add_ab(&tail, &tail, &trail);
    vec_add_ab(&quad.pos[2], &tail, &side);
    vec_sub_ba(&quad.pos[3], &tail, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.col[0] = quad.col[1] = 0x3C141480;
    quad.col[2] = quad.col[3] = 0x808080;
    vec_set_length(&side, &side, 0.4f);
    vec_set_length(&head, pvars, 0.75f);
    vec_add_ba(&head, &shot->pos, &head);
    vec_add_ab(&quad.pos[0], &head, &side);
    vec_sub_ab(&quad.pos[1], &head, &side);
    vec_add_ab(&tail, &head, &trail);
    vec_add_ab(&tail, &tail, &trail);
    vec_add_ab(&quad.pos[2], &tail, &side);
    vec_sub_ba(&quad.pos[3], &tail, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.col[0] = quad.col[1] = 0x64FFFFFF;
    quad.col[2] = quad.col[3] = 0x808080;
    vec_set_length(&side, &side, 0.2f);
    vec_set_length(&head, pvars, 0.0f);
    vec_add_ba(&head, &shot->pos, &head);
    vec_add_ab(&quad.pos[0], &head, &side);
    vec_sub_ab(&quad.pos[1], &head, &side);
    vec_set_length(&trail, pvars, -0.6f);
    vec_add_ab(&tail, &head, &trail);
    vec_add_ab(&tail, &tail, &trail);
    vec_add_ab(&quad.pos[2], &tail, &side);
    vec_sub_ab(&quad.pos[3], &tail, &side);
    fx_quad_draw(&quad, 0, 0);
    fx_billboard(&shot->pos, 0x10, 0x202020B0, 1, 1.0f, 0.08f, rand_angle());
    fx_billboard(&shot->pos, 0x10, 0x80808080, 1, 0.4f, 0.08f, rand_angle());
}
/* localdecomp:end func_L09_00350CB0 */
