#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_003417B8 */
extern s32 walker_turn_towards(u8 *, f32);
extern void vidcomic_beam_walker_init(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void walker_step_in_place(u8 *);
extern void walker_step_facing_point(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(u8 *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);
extern void vidcomic_beam_walker_take_hit(u8 *);
extern void vidcomic_beam_walker_spin_joint(u8 *);
extern void vidcomic_beam_walker_run_beam(u8 *);
extern u8 vidcomic_coll_hit_moby[];
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003417B8;
extern s32 hero_moby[];

/* Update of a vid-comic enemy that patrols back and forth along x: after waiting in state 1 it
   walks, turning round at walls and ledges. State 3 is dying, 0x42 the explosion, after which it
   is hidden and its beam removed. */
void vidcomic_beam_walker_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    walker_turn_towards(moby, 3.1415927f);
    switch (moby[0x20]) {
    case 0:
        vidcomic_beam_walker_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (*(s16 *)(pvars + 0x130) != 0 && *(s16 *)(pvars + 0x234) == 1) {
            moby_set_state(moby, 2, -1);
            break;
        }
        walker_step_in_place(moby);
        break;
    case 2: {
        f32 size_scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        f32 direction;
        f32 step;
        s32 turn = 0;
        V4_003417B8 wall_from, wall_to, drop_from, drop_to;

        direction = -1.0f;
        if (*(s32 *)(pvars + 0x298) != 0) {
            direction = 1.0f;
        }
        step = size_scale * direction;
        wall_to = *(V4_003417B8 *)(moby + 0x10);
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
            s32 facing_positive = *(s32 *)(pvars + 0x298) == 0;
            *(s32 *)(pvars + 0x298) = facing_positive;
            if (facing_positive) {
                if (moby[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
            } else {
                if (moby[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
            }
        } else {
            V4_003417B8 goal = *(V4_003417B8 *)(moby + 0x10);
            goal.x += step;
            walker_step_facing_point(moby, &goal);
        }
        break;
    }
    case 3:
        if (moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, 0);
        }
        moby_set_state(moby, 0x42, -1);
        break;
    case 0x42:
        if (moby_state_entered(moby)) {
            explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ((s32 (*)(s32, s32, void *))moby_play_sound)(1, 0, moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            if (*(void **)(pvars + 0x2A0) != 0) {
                moby_remove(*(void **)(pvars + 0x2A0));
            }
            *(void **)(pvars + 0x2A0) = 0;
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
extern void moby_point_position(u8 *, s32, u8 *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void vidcomic_beam_walker_damage_point(u8 *, s32, u8 *);
extern void moby_remove(void *);
extern s32 vidcomic_beam_spawn(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32);
__asm__(".extern D_L30_001DCE20, 4");
extern s32 vidcomic_beam_walker_rebuild_beam;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00341BA0;
typedef struct { u8 pad[0x20]; s32 flags; u8 pad2[0xC]; } VidcomicBeamDamage;

/* Runs the enemy's beam: damages along the line between joints 2 and 3 and in a small ball at
   joint 4, and recreates the beam moby when `vidcomic_beam_walker_rebuild_beam` is set. */
void vidcomic_beam_walker_run_beam(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 size_scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    V4_00341BA0 tip_pos;
    V4_00341BA0 beam_dir;
    VidcomicBeamDamage damage;

    if (*(s32 *)(pvars + 0x2A0) != 0) {
        moby_point_position(moby, 2, pvars + 0x2B0);
        moby_point_position(moby, 3, pvars + 0x2C0);
        moby_point_position(moby, 4, (u8 *)&tip_pos);
        vec_sub_ab(&beam_dir, pvars + 0x2C0, pvars + 0x2B0);
        damage_info_fill(&damage, moby, 1, 1.0f, &beam_dir);
        damage.flags |= 1;
        if (coll_line(pvars + 0x2B0, pvars + 0x2C0, 9, moby, 0) != 0) {
            vidcomic_beam_walker_damage_point(moby, (s32)&damage, (u8 *)&tip_pos);
        }
        if (ball_damage(&tip_pos, 0x10, moby, 0, size_scale * 0.3f) != 0) {
            vidcomic_beam_walker_damage_point(moby, (s32)&damage, (u8 *)&tip_pos);
        }
    }
    if (vidcomic_beam_walker_rebuild_beam != 0) {
        if (*(void **)(pvars + 0x2A0) != 0) {
            moby_remove(*(void **)(pvars + 0x2A0));
        }
        *(s32 *)(pvars + 0x2A0) = vidcomic_beam_spawn(pvars + 0x2B0, moby, pvars + 0x2C0, 0x32, 0x32, 0x14, 5, 0xFF0808,
                                                0.2f, 0.22f, 0.1f, 1.3f, 0xFF0808, 1, -1, 1);
        vidcomic_beam_walker_rebuild_beam = 0;
    }
}
/* localdecomp:end func_L30_00341BA0 */
