#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00348488 */

extern f32 D_L31_001DD048_00348488;
extern s32 vidcomic_enemy_death_anim_blend_frames_us;
extern f32 D_L31_001DD074_00348488;
extern s32 vidcomic_enemy_anim_blend_frames_us;
extern s32 D_L31_001DD05C_00348488;
extern f32 vidcomic_enemy_hurt_anim_frame_us;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);

/* Calls moby_set_state with the given state, then for the moby's current state 1-10 plays the
 * matching animation with moby_anim_blend (only if not already playing) and sets its speed fields,
 * playing a sound in two of them. */
void vidcomic_l31_enemy_set_state_us(void *moby, s32 a1) {
    struct Moby *m = moby;

    moby_set_state(m, a1, -1);
    switch (m->state) {
    case 0:
        break;
    case 1:
        if (m->cur_seq != 3) {
            moby_anim_blend_us(m, 3, 7, 2);
        }
        m->anim_speed = D_L31_001DD048_00348488;
        break;
    case 2:
        if (m->cur_seq != 10) {
            moby_anim_blend_us(m, 10, D_L31_001DD074_00348488, vidcomic_enemy_death_anim_blend_frames_us);
        }
        moby_play_sound_us(2, 0, m);
        m->anim_speed = 1.0f;
        m->anim_time += m->anim_step;
        break;
    case 3:
        if (m->cur_seq != 4) {
            moby_anim_blend_us(m, 4, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        m->anim_speed = 1.0f;
        break;
    case 4:
        if (m->cur_seq != 7) {
            moby_anim_blend_us(m, 7, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        m->anim_speed = 1.0f;
        break;
    case 5:
        if (m->cur_seq != 2) {
            moby_anim_blend_us(m, 2, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        break;
    case 7:
        if (m->cur_seq != 5) {
            moby_anim_blend_us(m, 5, 3, 3);
        }
        m->anim_speed = 1.0f;
        break;
    case 6:
    case 8:
        if (m->cur_seq != 6) {
            moby_anim_blend_us(m, 6, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        break;
    case 9:
        if (m->cur_seq != 8) {
            moby_anim_blend_us(m, 8, vidcomic_enemy_hurt_anim_frame_us, D_L31_001DD05C_00348488);
        }
        m->anim_speed = 1.0f;
        moby_play_sound_us(2, 0, m);
        m->anim_time += m->anim_step;
        break;
    case 10:
        if (m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, vidcomic_enemy_anim_blend_frames_us);
        }
        break;
    case 0x42:
        break;
    }
}
/* localdecomp:end func_L31_00348488 */
