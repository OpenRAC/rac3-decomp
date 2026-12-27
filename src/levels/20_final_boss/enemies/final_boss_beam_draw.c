#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003B2698 */
#include "vu0.h"
typedef struct {
    /* 0x0000 */ vu0_v4 pos;
    /* 0x0010 */ u8 pad1[0x1910 - 0x10];
    /* 0x1910 */ u8 *unk_1910;
} BeamHeroTargetView;
extern BeamHeroTargetView hero_beam_target_block;
extern struct Moby *moby_array;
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
void final_boss_beam_draw(struct Moby *moby) {
    struct FinalBossBeamVars *pvars = moby->pvar;
    vu0_v4 origin;
    vu0_v4 joint_matrix[4];
    vu0_v4 joint_offset;
    vu0_v4 end;
    vu0_v4 aim;
    vu0_v4 to_target;
    vu0_v4 target_pos;
    struct Moby *vehicle;
    f32 glow_size;

    moby_joint_matrix(pvars->moby, 1, joint_matrix);
    vec_set_length(&joint_offset, joint_matrix, 3.0f);
    vec_add_ab(&origin, &joint_matrix[3], &joint_offset);
    target_pos = hero_beam_target_block.pos;
    vehicle = hero_beam_target_block.unk_1910;
    if (vehicle == 0) {
        struct Moby *target_moby = &moby_array[pvars->moby_index];
        target_pos = target_moby->position;
    }
    vec_sub_ba(&aim, &pvars->unk_300, &origin);
    vec_sub_ab(&to_target, &target_pos, &origin);
    if (vehicle != 0 && vehicle->oclass == 0x107E) {
        math_lerp_vec4(&aim, &aim, &to_target, 0.06f);
    } else {
        math_lerp_vec4(&aim, &aim, &to_target, 0.1f);
    }
    vec_set_length(&aim, &aim, pvars->unk_2F8 * 120.0f);
    vec_add_ab(&aim, &aim, &origin);
    if (coll_line(&origin, &aim, 2, moby, 0)) {
        end = final_boss_coll_hit_point;
        pvars->unk_300 = end;
    } else {
        end = aim;
        pvars->unk_300 = end;
    }
    pvars->scroll -= rand_range(0.025f, 0.035f);
    if (pvars->scroll <= -8.0f) {
        pvars->scroll += 8.0f;
    }
    fx_beam(&origin, &end, 14, 0, pvars->width, 0.5f, pvars->scroll,
                      0x4F802060, 0x4F802060, 0x4F802060, 0x4F802060);
    fx_beam(&origin, &end, 14, 3, pvars->width * 0.5f, 0.5f, -pvars->scroll,
                      0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF);
    glow_size = pvars->unk_2F4 * 0.5f;
    fx_billboard(&end, 0x31, 0x60808080, 3, glow_size, 0.08f, rand_angle());
    pvars->unk_310 = end;
}
/* localdecomp:end func_L20_003B2698 */
