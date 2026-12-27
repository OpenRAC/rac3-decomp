#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"

extern struct Hero hero_us;
extern void hero_anim_set(s32, s32, f32);
extern s32 hero_play_sound(s32, s32);

/* localdecomp:start func_L30_004E2FD8 */


extern f32 vidcomic_melee_sound_frame_us;
__asm__(".extern D_L30_001DC014, 4");
extern void vec_scale_us(void *, void *, f32);
extern s32 anim_frame_crossed(f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 vidcomic_armed_sequence(s32);

/* Per-frame hero check while a special animation (0x3A) is active: spawns an effect at certain
 * times, switches the hero animation by hero_anim_set on frame thresholds and flags, and clears its
 * flag when the animation changes. */
void vidcomic_swing_update_us(void) {
    vu0_v4 v;

    if (hero_us.unk_1B3C == 0) {
        return;
    }
    *(vu0_q *)&v = 0;
    v.x = 1.0f;
    v.w = 1.0f;
    if (hero_us.body_moby->mode_flags & 0x8000) {
        vec_scale_us(&v, &v, -1.0f);
    }
    if (anim_frame_crossed(vidcomic_melee_sound_frame_us) != 0) {
        hero_play_sound(7, 0);
    }
    if (hero_us.anim_changing == 0 && 11.0f < hero_us.anim_frame
        && hero_us.anim_frame < 19.0f) {
        vidcomic_ball_damage(hero_us.body_moby, &v, 0, 0, 0, 0, hero_us.unk_1AE4, 0.75f);
    }
    if (hero_us.state_type == 2 && hero_us.body_moby->cur_seq == 0x3A
        && 27.5f <= hero_us.anim_frame && hero_us.anim_changing == 0) {
        hero_anim_set(0x2D, 0, 7.0f);
    }
    if (hero_us.state_type == 0 && hero_us.body_moby->cur_seq == 0x3A
        && (hero_us.anim_flags & 2)) {
        hero_anim_set(vidcomic_armed_sequence(1), 0, 5.0f);
    }
    if (hero_us.body_moby->cur_seq != 0x3A) {
        hero_us.unk_1B3C = 0;
    }
}
/* localdecomp:end func_L30_004E2FD8 */
