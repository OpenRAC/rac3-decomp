#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"


/* localdecomp:start func_L30_003417B8 */
extern s32 walker_turn_towards(struct Moby *, f32);
extern void vidcomic_beam_walker_init(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void walker_step_in_place(struct Moby *);
extern void walker_step_facing_point(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);
extern void vidcomic_beam_walker_take_hit(struct Moby *);
extern void vidcomic_beam_walker_spin_joint(struct Moby *);
extern void vidcomic_beam_walker_run_beam(struct Moby *);
extern u8 vidcomic_coll_hit_moby[];
extern s32 hero_moby[];

/* Update of a vid-comic enemy that patrols back and forth along x: after waiting in state 1 it
   walks, turning round at walls and ledges. State 3 is dying, 0x42 the explosion, after which it
   is hidden and its beam removed. */
void vidcomic_beam_walker_update(struct Moby *moby) {
    struct VidcomicBeamWalkerVars *pvars = moby->pvar;

    walker_turn_towards(moby, 3.1415927f);
    switch (moby->state) {
    case 0:
        vidcomic_beam_walker_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->walker.ground_frames != 0 && pvars->target_info.valid == 1) {
            moby_set_state(moby, 2, -1);
            break;
        }
        walker_step_in_place(moby);
        break;
    case 2: {
        f32 size_scale = moby->scale / moby->pclass->scale;
        f32 direction;
        f32 step;
        s32 turn = 0;
        vu0_v4 wall_from, wall_to, drop_from, drop_to;

        direction = -1.0f;
        if (pvars->facing_positive != 0) {
            direction = 1.0f;
        }
        step = size_scale * direction;
        wall_to = *(vu0_v4 *)&moby->position;
        drop_to = drop_from = wall_from = wall_to;
        wall_from.z += size_scale * 0.7f;
        wall_to.z += size_scale * 0.7f;
        wall_to.x += step;
        drop_from.z += size_scale * 0.7f;
        drop_from.x += size_scale * 0.8f * direction;
        drop_to.z += size_scale * -0.15f;
        drop_to.x += size_scale * 0.8f * direction;
        if (coll_line(&wall_from, &wall_to, 0x10, moby, 0) != 0) {
            turn = *(s32 *)vidcomic_coll_hit_moby != hero_moby[0];
        }
        if (coll_line(&drop_from, &drop_to, 0x12, moby, 0) == 0) {
            turn = 1;
        }
        if (turn) {
            s32 facing_positive = pvars->facing_positive == 0;
            pvars->facing_positive = facing_positive;
            if (facing_positive) {
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
            } else {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
            }
        } else {
            vu0_v4 goal = *(vu0_v4 *)&moby->position;
            goal.x += step;
            walker_step_facing_point(moby, &goal);
        }
        break;
    }
    case 3:
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 0);
        }
        moby_set_state(moby, 0x42, -1);
        break;
    case 0x42:
        if (moby_state_entered(moby)) {
            explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ((s32 (*)(s32, s32, void *))moby_play_sound)(1, 0, moby);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            if (pvars->moby != 0) {
                moby_remove(pvars->moby);
            }
            pvars->moby = 0;
            return;
        }
        break;
    }
    vidcomic_beam_walker_take_hit(moby);
    vidcomic_beam_walker_spin_joint(moby);
    vidcomic_beam_walker_run_beam(moby);
}
/* localdecomp:end func_L30_003417B8 */

/* localdecomp:start func_L30_00341BA0 */
#include "vu0.h"
extern void moby_point_position(struct Moby *, s32, u8 *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void vidcomic_beam_walker_damage_point(struct Moby *, s32, u8 *);
extern s32 vidcomic_beam_spawn(u8 *, struct Moby *, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32);
__asm__(".extern D_L30_001DCE20, 4");
extern s32 vidcomic_beam_walker_rebuild_beam;
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 pad2[0xC];
} VidcomicBeamDamage;

/* Runs the enemy's beam: damages along the line between joints 2 and 3 and in a small ball at
   joint 4, and recreates the beam moby when `vidcomic_beam_walker_rebuild_beam` is set. */
void vidcomic_beam_walker_run_beam(struct Moby *moby) {
    struct VidcomicBeamWalkerVars *pvars = moby->pvar;
    f32 size_scale = moby->scale / moby->pclass->scale;
    vu0_v4 tip_pos;
    vu0_v4 beam_dir;
    VidcomicBeamDamage damage;

    if (pvars->moby != 0) {
        moby_point_position(moby, 2, &pvars->unk_2B0);
        moby_point_position(moby, 3, &pvars->unk_2C0);
        moby_point_position(moby, 4, (u8 *)&tip_pos);
        vec_sub_ab(&beam_dir, &pvars->unk_2C0, &pvars->unk_2B0);
        damage_info_fill(&damage, moby, 1, 1.0f, &beam_dir);
        damage.flags |= 1;
        if (coll_line(&pvars->unk_2B0, &pvars->unk_2C0, 9, moby, 0) != 0) {
            vidcomic_beam_walker_damage_point(moby, (s32)&damage, (u8 *)&tip_pos);
        }
        if (ball_damage(&tip_pos, 0x10, moby, 0, size_scale * 0.3f) != 0) {
            vidcomic_beam_walker_damage_point(moby, (s32)&damage, (u8 *)&tip_pos);
        }
    }
    if (vidcomic_beam_walker_rebuild_beam != 0) {
        if (pvars->moby != 0) {
            moby_remove(pvars->moby);
        }
        *(s32 *)&pvars->moby = vidcomic_beam_spawn(&pvars->unk_2B0, moby, &pvars->unk_2C0, 0x32, 0x32, 0x14, 5, 0xFF0808,
                                                0.2f, 0.22f, 0.1f, 1.3f, 0xFF0808, 1, -1, 1);
        vidcomic_beam_walker_rebuild_beam = 0;
    }
}
/* localdecomp:end func_L30_00341BA0 */
