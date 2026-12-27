#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_005024B8 */
__asm__(".extern D_L01_001DBD90, 4");
__asm__(".extern D_L01_001DBE40, 4");
__asm__(".extern D_L01_001DBE60, 4");
extern f32 hero_disguise_anim_rate_scale_us;
extern struct HeroWalkSpeedBands hero_walk_speed_bands_us[] __attribute__((section(".sdata")));
extern s32 hero_walk_keyframe_offsets_us[][2] __attribute__((section(".sdata")));
extern struct Hero hero_us;
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);



/*
 * Sets the hero's walk animation and playback rate from his speed. Body kinds 3 (disguise) and 1
 * (Clank) only scale the rate; strafing backwards plays sequence 20; otherwise the substate picks
 * set-off (sequence 3) or run (4), switching by the speed bands in `hero_walk_speed_bands`.
 */
void hero_walk_anim_us(void) {
    s32 old;
    if (hero_us.body_kind == 3) {
        hero_us.anim_rate = hero_us.speed_own_a * hero_disguise_anim_rate_scale_us;
        if (hero_us.anim_rate < 0.7f) hero_us.anim_rate = 0.7f;
        return;
    }
    if (hero_us.body_kind == 1) {
        hero_us.anim_rate = hero_us.speed_own_a * 90.0f;
        if (hero_us.anim_rate < 0.5f) hero_us.anim_rate = 0.5f;
        return;
    }
    if (hero_us.lockon_strafing != 0 || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
        if (hero_us.lockon_strafe_back != 0) {
            if (hero_us.body_moby->cur_seq != 20)
                hero_anim_set(20, 0, 11.0f);
            hero_us.anim_rate = hero_us.speed * 25.0f;
            if (hero_us.anim_rate < 0.7f) hero_us.anim_rate = 0.7f;
            if (2.2f < hero_us.anim_rate) hero_us.anim_rate = 2.2f;
            return;
        }
    }
    if (hero_us.body_moby->cur_seq == 20) {
        hero_anim_set(hero_us.substate + 3, 0, 7.0f);
    } else if (hero_us.substate_frames > 4 && hero_us.run_start_blending == 0) {
        f32 time = hero_us.speed;
        f32 start;
        s32 before_range;
        start = hero_walk_speed_bands_us[((struct Hero *)&hero_us)->substate].start * 0.0166666675f;
        before_range = time < start;
        if (before_range || hero_walk_speed_bands_us[((struct Hero *)&hero_us)->substate].unk_04 * 0.0166666675f < time) {
            old = hero_us.substate;
            if (before_range) {
                if (time < start) {
                    do {
                        --hero_us.substate;
                    } while (time < hero_walk_speed_bands_us[((struct Hero *)&hero_us)->substate].start * 0.0166666675f);
                }
            } else {
                while (hero_walk_speed_bands_us[((struct Hero *)&hero_us)->substate].unk_04 * 0.0166666675f < time) hero_us.substate++;
            }
            if (hero_us.substate < 0) hero_us.substate = 0;
            if (hero_us.substate > 1) hero_us.substate = 1;
            if (old != hero_us.substate) {
                struct Moby *object = hero_us.body_moby;
                MobyClassSequences *frames = object->pclass;
                s32 before = frames->entry[old + 3][0x10];
                s32 after = frames->entry[hero_us.substate + 3][0x10];
                s32 offset = hero_walk_keyframe_offsets_us[old][((struct Hero *)&hero_us)->substate];
                hero_anim_set(hero_us.substate + 3, (object->cur_key * after / before + offset) % after, 8.0f);
            }
        }
    }
    switch (hero_us.substate) {
    case 0:
        hero_us.anim_rate = hero_us.speed * 157.0f;
        if (hero_us.anim_rate < 0.6f) hero_us.anim_rate = 0.6f;
        if (4.0f < hero_us.anim_rate) hero_us.anim_rate = 4.0f;
        break;
    case 1:
        hero_us.anim_rate = hero_us.speed * 13.0f;
        if (hero_us.anim_rate < 0.6f) hero_us.anim_rate = 0.6f;
        if (2.2f < hero_us.anim_rate) hero_us.anim_rate = 2.2f;
        break;
    }
}
/* localdecomp:end func_L01_005024B8 */
