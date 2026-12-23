#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003B2698 */
#include "vu0.h"
typedef int q_003B2698 __attribute__((mode(TI)));
typedef struct { vu0_v4 pos; u8 pad1[0x1910 - 0x10]; u8 *x1910; } BeamHeroTargetView;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad1[0xE0]; } BeamTargetMoby;
extern BeamHeroTargetView hero_beam_target_block;
extern BeamTargetMoby *moby_array;
__asm__(".extern D_L20_001E029C, 16");
extern vu0_v4 final_boss_coll_hit_point;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 rand_range(f32, f32);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern f32 rand_angle(void);
extern void fx_billboard(void *p, s32 a, u32 color, s32 b, f32 f0, f32 f1, f32 f2);

/* Draw callback that moves and draws the boss's beam: its end swings toward the hero's vehicle,
   or toward another chosen moby when the hero is not in one, stops at the first thing it hits,
   and is drawn as two beam layers with a glow at the end. The end point is kept in the pvars. */
void final_boss_beam_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 origin;
    vu0_v4 joint_matrix[4];
    vu0_v4 joint_offset;
    vu0_v4 end;
    vu0_v4 aim;
    vu0_v4 to_target;
    vu0_v4 target_pos;
    u8 *vehicle;
    f32 glow_size;

    moby_joint_matrix(*(void **)(pvars + 0x2E0), 1, joint_matrix);
    vec_set_length(&joint_offset, joint_matrix, 3.0f);
    vec_add_ab(&origin, &joint_matrix[3], &joint_offset);
    target_pos = hero_beam_target_block.pos;
    vehicle = hero_beam_target_block.x1910;
    if (vehicle == 0) {
        BeamTargetMoby *target_moby = &moby_array[*(s32 *)(pvars + 0x2DC)];
        target_pos = target_moby->pos;
    }
    vec_sub_ba(&aim, pvars + 0x300, &origin);
    vec_sub_ab(&to_target, &target_pos, &origin);
    if (vehicle != 0 && *(s16 *)(vehicle + 0xAA) == 0x107E) {
        math_lerp_vec4(&aim, &aim, &to_target, 0.06f);
    } else {
        math_lerp_vec4(&aim, &aim, &to_target, 0.1f);
    }
    vec_set_length(&aim, &aim, *(f32 *)(pvars + 0x2F8) * 120.0f);
    vec_add_ab(&aim, &aim, &origin);
    if (coll_line(&origin, &aim, 2, moby, 0)) {
        end = final_boss_coll_hit_point;
        *(vu0_v4 *)(pvars + 0x300) = end;
    } else {
        end = aim;
        *(vu0_v4 *)(pvars + 0x300) = end;
    }
    *(f32 *)(pvars + 0x2F0) -= rand_range(0.025f, 0.035f);
    if (*(f32 *)(pvars + 0x2F0) <= -8.0f) {
        *(f32 *)(pvars + 0x2F0) += 8.0f;
    }
    fx_beam(&origin, &end, 14, 0, *(f32 *)(pvars + 0x2FC), 0.5f, *(f32 *)(pvars + 0x2F0),
                      0x4F802060, 0x4F802060, 0x4F802060, 0x4F802060);
    fx_beam(&origin, &end, 14, 3, *(f32 *)(pvars + 0x2FC) * 0.5f, 0.5f, -*(f32 *)(pvars + 0x2F0),
                      0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF);
    glow_size = *(f32 *)(pvars + 0x2F4) * 0.5f;
    fx_billboard(&end, 0x31, 0x60808080, 3, glow_size, 0.08f, rand_angle());
    *(vu0_v4 *)(pvars + 0x310) = end;
}
/* localdecomp:end func_L20_003B2698 */
