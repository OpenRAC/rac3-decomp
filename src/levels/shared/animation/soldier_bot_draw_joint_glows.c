#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "pvars/shared_animation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/soldier_bot.h"
/* localdecomp:start func_L05_0035B1A0 */
/* VU0 helper: stores a + b (x, y, z) in d and copies the vector at cs to cd. */
static __inline__ void vec_add_copy_0035B1A0(void *sum, void *a, void *b, void *copy_dest, void *copy_source) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)copy_source));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)copy_dest) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)sum) : "j"(y));
}
/* VU0 helper: stores a - b (x, y, z) in d. */
static __inline__ void vec_sub_l_0035B1A0(void *difference, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %0" : "+j"(qb) : "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)difference) : "j"(qb));
}
extern void moby_point_position(s32, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_billboard_draw(void *, s32, f32, f32);
extern vu0_v4 view_position_daxx;
__asm__(".extern D_L05_001DD6D0, 8");
extern s32 soldier_bot_joint_glow_points[2];
__asm__(".extern D_L05_001DD6A0, 8");
extern u8 soldier_bot_joint_glow_offsets[8];
__asm__(".extern D_L05_001DD698, 8");
extern f32 soldier_bot_joint_glow_scales[2];
__asm__(".extern D_L05_001DD690, 8");
extern f32 soldier_bot_joint_glow_camera_pulls[2];
__asm__(".extern D_L05_001DD6C0, 4");
extern f32 soldier_bot_joint_glow_min_facing;
__asm__(".extern D_L05_001DD6C8, 4");
extern s32 soldier_bot_joint_glow_side_color;
__asm__(".extern D_L05_001DD6C4, 4");
extern s32 soldier_bot_joint_glow_front_color;

/* Draws callback for two glows on the torso, each only while it faces the viewpoint
   (`view_position_daxx`); color and strength follow the square of the facing dot product. */
void soldier_bot_draw_joint_glows(struct Moby *moby)
{
    struct SoldierBotVars *pvars;
    s32 i;
    vu0_v4 position;
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    vu0_v4 to_view;
    vu0_v4 facing;
    vu0_v4 view_position;
    f32 facing_dot;
    vu0_v4 *dp;

    pvars = moby->pvar;
    dp = &to_view;
    for (i = 0; i < 2; i++) {
        moby_point_position(*(s32 *)&pvars->torso, soldier_bot_joint_glow_points[i], &position);
        moby_joint_matrix((void *)*(s32 *)&pvars->torso, soldier_bot_joint_glow_points[i], joint_matrix);
        vec4_transform(&offset, soldier_bot_joint_glow_offsets + i * 0x10, joint_matrix);
        vec_add_copy_0035B1A0(&position, &position, &offset, &view_position, &view_position_daxx);
        vec_sub_l_0035B1A0(&to_view, &view_position, &position);
        vec_set_length(dp, dp, 1.0f);
        facing = joint_matrix[0];
        facing_dot = vec3_dot(dp, &facing);
        if (soldier_bot_joint_glow_min_facing < facing_dot) {
            facing_dot = facing_dot * facing_dot;
            fx_billboard_draw(&position, colour_lerp(soldier_bot_joint_glow_side_color, soldier_bot_joint_glow_front_color, facing_dot), soldier_bot_joint_glow_scales[i], soldier_bot_joint_glow_camera_pulls[i]);
        }
    }
}
/* localdecomp:end func_L05_0035B1A0 */
