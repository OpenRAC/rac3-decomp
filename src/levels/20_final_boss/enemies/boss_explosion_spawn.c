#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/boss_explosion_spawn.h"
#include "structs/moby.h"
#include "structs/globals_enemies.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L20_003EE6E8 */
/* from rac2-decomp's func_0032C700 */
#include "vu0.h"
extern s32 current_view_index;
extern struct FinalBossGameCamera final_boss_game_camera[];
extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void moby_carry_delta(u8 *, s32, u8 *, void *);
extern s32 sphere_in_view(void *, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void boss_explosion_burst(u8 *, void *, void *, f32);

/* Spawns the boss explosion (class 0x1D46) at `pos` with its particle counts, size, damage and
   colors, shakes the camera if asked and near, and sets off the first burst. Returns the moby,
   or 0 if none was free. */
void *boss_explosion_spawn(vu0_q *pos, s32 shake_camera, s32 sprite_bursts, s32 sprite_count_b, s32 sprite_count_c, s32 smoke_count, s16 glare_count, s16 debris_count,
                        f32 scale, f32 effect_scale, f32 damage, f32 damage_radius,
                        s16 screen_flash, s16 h1C, s16 ring, s16 glow, s16 h16, s16 h3C, s32 damage_flags, s32 carrier,
                        s32 unused_0, s32 unused_1, s32 unused_2, s32 unused_3, s32 unused_4, s32 unused_5,
                        s32 w58, s32 w5C, s32 w60, s16 h36)
{
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 zero;
    vu0_v4 sphere;
    vu0_v4 diff;
    struct Moby *moby = (struct Moby *)moby_spawn(0x1D46, 0x80);
    ExplosionPvars *pvars;
    f32 view_angle;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->state = 0;
        moby->draw_dist = 0xFF;
        pvars = moby->pvar;
        *(vu0_q *)&moby->position = *pos;
        moby->position.w = 1.0f;
        vec_sub_ba(&to_camera, &final_boss_game_camera[current_view_index].pos, &moby->position);
        vec_set_length(&to_camera, &to_camera, 1.0f);
        gravity_direction(&moby->position, &up, 1);
        moby->matrix[0] = to_camera;
        vec3_cross(&moby->matrix[1], &moby->matrix[0], &up);
        vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
        vec3_cross(&moby->matrix[2], &moby->matrix[1], &moby->matrix[0]);
        moby->matrix[0].w = moby->matrix[1].w = moby->matrix[2].w = 0.0f;
        pvars->unk_20 = sprite_bursts;
        pvars->unk_24 = sprite_count_b;
        pvars->unk_28 = sprite_count_c;
        pvars->smoke_count = smoke_count;
        pvars->glare_count = glare_count;
        pvars->dome = h1C;
        pvars->scale = scale;
        pvars->debris_count = debris_count;
        pvars->unk_12 = pvars->unk_10 = 50;
        pvars->unk_00 = scale * 2.0f;
        pvars->unk_04 = scale * 4.0f;
        pvars->unk_38 = carrier;
        pvars->flame_color = 0xDF;
        pvars->flame_color2 = 0;
        pvars->unk_4C = 0;
        pvars->unk_50 = 0xDF;
        pvars->unk_1A = ring;
        pvars->unk_1E = glow;
        pvars->unk_18 = screen_flash;
        pvars->ground_burst = h16;
        pvars->spark_ring = h3C;
        pvars->unk_54 = 0xDF;
        pvars->unk_48 = 0xFF;
        pvars->unk_3E = 7;
        pvars->smoke_color = w58;
        pvars->dome_color = w5C;
        pvars->burst_color = w60;
        pvars->damage = damage;
        pvars->damage_radius = damage_radius;
        pvars->damage_flags = damage_flags;
        pvars->burst_variant = h36;
        qzero(&zero);
        if (carrier != 0) {
            moby_carry_delta((u8 *)moby, carrier, (u8 *)&moby->position, &zero);
        }
        sphere = moby->position;
        sphere.w = scale * 3.0f;
        if (sphere_in_view(&sphere, 0, 128.0f) == 1) {
            pvars->unk_14 = 8;
            pvars->unk_08 = 0.125f;
            if (shake_camera != 0 && vec_distance_squared(pos, &final_boss_game_camera[current_view_index]) < 2304.0f) {
                final_boss_game_camera[0].unk_28 = 0x21;
                final_boss_game_camera[0].unk_20 = 0.075f;
                final_boss_game_camera[0].unk_2C = 0;
            }
            if (pvars->unk_18 != 0) {
                vec_sub_ab(&diff, &moby->position, &final_boss_game_camera[current_view_index].pos);
                vec_set_length(&diff, &diff, 1.0f);
                view_angle = 1.5707964f - fast_asin(vec3_dot(&diff, &final_boss_game_camera[current_view_index].unk_380));
                pvars->unk_18 = 0;
                if (view_angle < 0.45378560f) {
                    pvars->unk_18 = 1;
                }
            }
        } else {
            pvars->unk_14 = 0;
            pvars->unk_18 = 0;
        }
        boss_explosion_burst((u8 *)moby, &up, &zero, effect_scale);
    }
    return moby;
}
/* localdecomp:end func_L20_003EE6E8 */
