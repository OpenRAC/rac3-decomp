#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_00348FE8 */

extern f32 vidcomic_enemy_attack_anim_speed;
extern s32 vidcomic_enemy_death_anim_blend_frames;
extern f32 vidcomic_enemy_death_anim_frame;
extern s32 vidcomic_enemy_anim_blend_frames;
extern s32 vidcomic_enemy_hurt_anim_blend_frames;
extern f32 vidcomic_enemy_hurt_anim_frame;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);

/* Puts a vid-comic enemy into state a1 and starts the matching animation, speed and sound. */
void vidcomic_l31_enemy_set_state(struct Moby *moby, s32 state) {
    struct Moby *m = moby;

    moby_set_state(m, state, -1);
    switch (m->state) {
    case 0:
        break;
    case 1:
        if (m->cur_seq != 3) {
            moby_anim_blend(m, 3, 7, 2);
        }
        m->anim_speed = vidcomic_enemy_attack_anim_speed;
        break;
    case 2:
        if (m->cur_seq != 10) {
            moby_anim_blend(m, 10, vidcomic_enemy_death_anim_frame, (vidcomic_enemy_death_anim_blend_frames * 5 + 2) / 6);
        }
        moby_play_sound(2, 0, m);
        m->anim_speed = 1.0f;
        m->anim_time += m->anim_step;
        break;
    case 3:
        if (m->cur_seq != 4) {
            moby_anim_blend(m, 4, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        m->anim_speed = 1.0f;
        break;
    case 4:
        if (m->cur_seq != 7) {
            moby_anim_blend(m, 7, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        m->anim_speed = 1.0f;
        break;
    case 5:
        if (m->cur_seq != 2) {
            moby_anim_blend(m, 2, 0, vidcomic_enemy_anim_blend_frames);
        }
        break;
    case 7:
        if (m->cur_seq != 5) {
            moby_anim_blend(m, 5, 3, 2);
        }
        m->anim_speed = 1.0f;
        break;
    case 6:
    case 8:
        if (m->cur_seq != 6) {
            moby_anim_blend(m, 6, 0, (vidcomic_enemy_anim_blend_frames * 5 + 2) / 6);
        }
        break;
    case 9:
        if (m->cur_seq != 8) {
            moby_anim_blend(m, 8, vidcomic_enemy_hurt_anim_frame, (vidcomic_enemy_hurt_anim_blend_frames * 5 + 2) / 6);
        }
        m->anim_speed = 1.0f;
        moby_play_sound(2, 0, m);
        m->anim_time += m->anim_step;
        break;
    case 10:
        if (m->cur_seq != 1) {
            moby_anim_blend(m, 1, 0, vidcomic_enemy_anim_blend_frames);
        }
        break;
    case 0x42:
        break;
    }
}
/* localdecomp:end func_L31_00348FE8 */
