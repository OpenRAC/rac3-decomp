#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/vr_course_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L03_0032C3A8 */
extern f32 screen_dim_level_l03;
extern struct Moby *moby_array;
__asm__(".extern D_L03_001DD10A, 1");
extern u8 vr_course_reopen_menu;
extern struct ChallengeTable challenge_table[];
extern struct Hero hero;
extern s32 player_bolts[];
extern u8 vr_course_exit_transform[];
extern u8 D_001BBB30[];

extern void vr_course_init(struct Moby *);
extern void vr_course_frame_update(struct Moby *);
extern void game_mode_push(s32, s32, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern void challenge_hud_open(struct Moby *);
extern void challenge_set_open_sections(struct Moby *, s32);
extern void challenge_spawn_round(struct Moby *);
extern void challenge_group_apply(struct Moby *);
extern s32 challenge_animate_sections(struct Moby *);
extern s32 vr_course_moby_is_ready(void *);
extern s32 vr_course_update_tokens(struct Moby *);
extern void challenge_kill_strays(struct Moby *);
extern void challenge_l03_hud_update(struct Moby *);
extern s32 challenge_award_prize(struct Moby *, s32);
extern void vr_course_finish(struct Moby *);
extern void frame_draw_callback_add(void *, void *);
extern void challenge_draw_result(void);
extern void sound_stop(s32);
extern void challenge_arena_reset(struct Moby *);
extern void challenge_return_lent_item(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void weapon_objects_end(s32, s32);
extern s32 hud_label_active(s32);
extern s32 moby_state_entered(struct Moby *);
extern void vr_course_return_to_start(struct Moby *);
extern void teleport_hero_to(void *, s32);

/* Update of the controller that runs the Starship Phoenix challenge courses (probably VR
   training): fades, spawns each enemy wave, waits for it to be cleared, then pays the reward,
   shows the result and puts the hero back. */
void vr_course_update(struct Moby *moby) {
    VrCourseUpdateVars *vars;
    f32 own_z;
    s32 all_ready;
    s32 arena_settled;
    struct Moby *platform;

    vr_course_init(moby);
    vr_course_frame_update(moby);
    vars = moby->pvar;
    switch (moby->state) {
    case 2:
        screen_dim_level_l03 = screen_dim_level_l03 - 0.1200000048f;
        if (screen_dim_level_l03 <= 0.0f) {
            game_mode_push(3, 1, 0x11, 0, 0);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 4:
        if (timer_tick_short(&vars->unk_F2)) {
            challenge_hud_open(moby);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5: {
        s32 i = vars->challenge;
        s32 j = vars->unk_F0 << 2;
        struct ChallengeTable *course = &challenge_table[i];
        challenge_set_open_sections(moby, *((u8 *)course->unk_04 + j));
        challenge_spawn_round(moby);
        if (course->unk_08) {
            challenge_group_apply(moby);
        }
        moby_set_state(moby, 6, -1);
        break;
    }
    case 6: {
        s32 i;
        arena_settled = challenge_animate_sections(moby) == 0;
        all_ready = 1;
        for (i = 0; i < 8; i++) {
            if (!vr_course_moby_is_ready((u8 *)moby_array + (vars->unk_60[i] << 8))) {
                all_ready = 0;
                break;
            }
        }
        if (all_ready) {
            vr_course_update_tokens(moby);
            if (arena_settled) {
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    }
    case 7:
        challenge_kill_strays(moby);
        if (vr_course_update_tokens(moby) == 0) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8: {
        s32 i = vars->challenge;
        s32 j = vars->unk_F0;
        struct ChallengeTable *course = &challenge_table[i];
        if (j < course->unk_00 - 1) {
            vars->unk_F8 = 0;
            vars->unk_F0 = j + 1;
            challenge_l03_hud_update(moby);
            moby_set_state(moby, 5, -1);
        } else {
            vars->unk_F4 = 1;
            if (challenge_award_prize(moby, vars->challenge)) {
                moby_set_state(moby, 10, -1);
            } else {
                vr_course_finish(moby);
            }
        }
        break;
    }
    case 9:
        hero.pickup_reach = 200.0f;
        frame_draw_callback_add(challenge_draw_result, moby);
        if (timer_tick(&vars->unk_EC)) {
            if (vars->slot != -1) {
                sound_stop(vars->slot);
                vars->slot = -1;
            }
        }
        if (timer_tick_short(&vars->unk_F2)) {
            hero.health = player_bolts[2];
            challenge_arena_reset(moby);
            if (vars->challenge > 8) {
                challenge_return_lent_item();
                if (vr_course_reopen_menu) {
                    moby_set_state(moby, 11, -1);
                } else {
                    hero_teleport(vr_course_exit_transform, vr_course_exit_transform + 0x10, 0, 1);
                    weapon_objects_end(0, 0);
                    moby_set_state(moby, 1, -1);
                }
            } else {
                moby_set_state(moby, 11, -1);
            }
            hero.health = player_bolts[2];
        }
        break;
    case 10:
        if (D_001BBB30[0]) {
            if (hud_label_active(0) == 0) {
                vr_course_finish(moby);
            }
        } else {
            if (moby_state_entered(moby)) {
                vars->unk_F6 = 0;
            }
            challenge_animate_sections(moby);
            platform = &moby_array[vars->moby_index];
            own_z = moby->position.z;
            if (platform->position.z - own_z > 1.0f) {
                ((VrCourseUpdateVars *)platform->pvar)->unk_18 = own_z * 0.01f + ((VrCourseUpdateVars *)platform->pvar)->unk_18 * 0.99f;
            }
        }
        break;
    case 11:
        screen_dim_level_l03 = screen_dim_level_l03 + 0.1200000048f;
        if (1.0f <= screen_dim_level_l03) {
            screen_dim_level_l03 = 1.0f;
            weapon_objects_end(0, 0);
            vr_course_return_to_start(moby);
        }
        break;
    case 12:
        screen_dim_level_l03 = screen_dim_level_l03 + 0.1200000048f;
        if (1.0f <= screen_dim_level_l03) {
            screen_dim_level_l03 = 1.0f;
            teleport_hero_to(moby_array + *(s32 *)&vars->unk_CC, 0);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
    case 3:
    case 13:
    default:
        break;
    }
}
/* localdecomp:end func_L03_0032C3A8 */
