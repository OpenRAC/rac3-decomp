#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_idle_character_look_at.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003B8570 */
extern s32 D_00142C5C[];
extern s32 game_mode_current;
__asm__(".extern D_L03_001D6694, 16");
__asm__(".extern D_00142C5C, 16");
extern s32 game_mode_current_sda;
__asm__(".extern D_001D6694_sda, 4");
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_remove(struct Moby *);
extern s32 game_mode_in_cutscene();
extern s32 timer_tick(s32 *);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void phoenix_idle_character_look_at(struct Moby *);
extern void moby_colour_pulse(f32, struct Moby *, char *, s32, s32);

/* Update of a character that idles, plays one of two fidget animations every 10 to 20 seconds
   and turns to look at things. In state 0 it removes itself unless a flag at D_00142C5C is set;
   it is hidden while the word at 0x1D6694 (probably the game mode) is 2. */
void phoenix_idle_character_update(struct Moby *moby) {
    PhoenixIdleCharacterVars *pvars = moby->pvar;
    s32 mode;
    if (moby->state == 0) {
        if (D_00142C5C[0] & 0x40000000) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
            moby_set_state(moby, 1, -1);
            mode = game_mode_current_sda;
        } else {
            moby_remove(moby);
            return;
        }
    } else {
        mode = game_mode_current;
    }
    if (mode == 2) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        moby->in_view = 1;
        moby->mode_flags &= 0xFFFE;
    }
    switch (moby->state) {
    case 1:
        if (timer_tick(&pvars->a)) {
            s32 fidget_sequence;
            pvars->a = (s32)((rand_range(600.0f, 1200.0f) * 5.0f + 2.0f) / 6.0f);
            fidget_sequence = rand_below(3) ? 2 : 3;
            if (moby->cur_seq != fidget_sequence) moby_anim_blend(moby, fidget_sequence, 0, 8);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    phoenix_idle_character_look_at(moby);
    moby_colour_pulse(0.06283186f, moby, pvars->b, 0x80A0A0A0, 0x80404040);
}
/* localdecomp:end func_L03_003B8570 */

/* localdecomp:start func_L03_003B8770 */
extern struct Hero hero;
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Drives the character's two look-at joint layers (pvars and pvars+0x80). In state 1 it watches
   the hero when he is within 8 units in front of it and has moved in the last 100 ticks;
   otherwise it looks at random points it picks every few seconds. The turn is split 60/40
   between the layers and limited to 90 degrees of yaw and 30 of pitch. */
void phoenix_idle_character_look_at(struct Moby *moby) {
    struct CrewVars *pvars = moby->pvar;
    s32 has_target = 0;
    f32 gain = 0.02f;
    f32 damping = 0.3f;
    f32 look_target[4];
    f32 eye_position[4];
    f32 to_target[4];
    struct Hero *ratchet;
    f32 hero_angle;
    f32 yaw;
    f32 pitch;
    f32 random_yaw;
    f32 random_pitch;
    if (moby->state == 1) {
        has_target = 1;
        if (vec_distance_xy(&moby->position, &hero.pos) < 8.0f) {
            ratchet = &hero;
            hero_angle = fast_atan2(ratchet->pickup_point.x - moby->position.x, ratchet->pickup_point.y - moby->position.y);
            if (angle_between(moby->rotation.z, hero_angle) < 1.5707964f) {
                if (vec_length(&hero.vel) > 0.01f) {
                    pvars->timer_114 = 100;
                } else {
                    timer_tick(&pvars->timer_114);
                }
                goto timer;
            }
        }
        if (pvars->timer_114 != 0) {
            pvars->timer_114 = 0;
            *(vu0_q *)&pvars->unk_100 = *(vu0_q *)&hero.pickup_point;
        }
    timer:
        if (timer_tick(&pvars->timer_118)) {
            pvars->timer_118 = (s32)((rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f);
            random_yaw = angle_add(moby->rotation.z, rand_range(-90.0f, 90.0f) * 0.017453292f);
            random_pitch = rand_range(0.0f, 30.0f) * 0.017453292f;
            dir_from_angles(&pvars->unk_100, 6.0f, random_yaw, random_pitch);
            vec_add_ab(&pvars->unk_100, &pvars->unk_100, &moby->position);
        }
        if (pvars->timer_114 != 0) {
            gain = 0.04f;
            damping = 0.3f;
            *(vu0_q *)look_target = *(vu0_q *)&hero.pickup_point;
        } else {
            *(vu0_q *)look_target = *(vu0_q *)&pvars->unk_100;
        }
    }
    if (has_target) {
        *(vu0_q *)eye_position = *(vu0_q *)&moby->position;
        eye_position[2] += 2.0f;
        vec_sub_ab(to_target, look_target, eye_position);
        yaw = angle_sub(fast_atan2(to_target[0], to_target[1]), moby->rotation.z);
        pitch = -fast_atan2(vec_length_xy(to_target), to_target[2]);
        if (yaw > 1.5707964f) yaw = 1.5707964f;
        else if (yaw < -1.5707964f) yaw = -1.5707964f;
        if (pitch > 0.5235988f) pitch = 0.5235988f;
        else if (pitch < -0.5235988f) pitch = -0.5235988f;
        pvars->layer_0.target.y = pitch;
        pvars->layer_0.target.z = yaw * 0.6f;
        pvars->layer_80.target.z = yaw * 0.4f;
    }
    joint_layer_drive(moby, pvars, 0, gain * 1.44f, damping * 1.44f);
    joint_layer_drive(moby, &pvars->layer_80, 1, gain * 1.44f, damping * 1.44f);
}
/* localdecomp:end func_L03_003B8770 */
