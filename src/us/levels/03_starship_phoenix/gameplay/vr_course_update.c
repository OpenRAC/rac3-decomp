#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L03_0032BD00 */
extern f32 screen_dim_level_l03_us;
extern struct Moby *moby_array_us;
__asm__(".extern D_L03_001DD14A, 1");
extern u8 vr_course_reopen_menu_us;
extern struct ChallengeTable challenge_table_us[];
extern struct Hero hero_us;
extern s32 player_bolts_us[];
extern u8 vr_course_exit_transform_us[];
extern u8 D_001BBB30[];

extern void vr_course_init(struct Moby *);
extern void vr_course_frame_update_us(struct Moby *);
extern void game_mode_push_us(s32, s32, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_us(void *);
extern void challenge_hud_open(struct Moby *);
extern void challenge_set_open_sections(struct Moby *, s32);
extern void challenge_spawn_round(struct Moby *);
extern void challenge_group_apply(struct Moby *);
extern s32 challenge_animate_sections_us(struct Moby *);
extern s32 vr_course_moby_is_ready(void *);
extern s32 vr_course_update_tokens(struct Moby *);
extern void challenge_kill_strays(struct Moby *);
extern void challenge_l03_hud_update(struct Moby *);
extern s32 challenge_award_prize(struct Moby *, s32);
extern void vr_course_finish_us(struct Moby *);
extern void frame_draw_callback_add(void *, void *);
extern void challenge_draw_result(void);
extern void sound_stop_us(s32);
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
void vr_course_update_us(struct Moby *self) {
    VrCourseUpdateVars *p;
    f32 f;
    s32 ok;
    s32 z;
    struct Moby *g;

    vr_course_init(self);
    vr_course_frame_update_us(self);
    p = self->pvar;
    switch (self->state) {
    case 2:
        screen_dim_level_l03_us = screen_dim_level_l03_us - 0.1f;
        if (screen_dim_level_l03_us <= 0.0f) {
            game_mode_push_us(3, 1, 0x11, 0, 0);
            moby_set_state(self, 3, -1);
        }
        break;
    case 4:
        if (timer_tick_short_us(&p->unk_F2)) {
            challenge_hud_open(self);
            moby_set_state(self, 5, -1);
        }
        break;
    case 5: {
        s32 i = p->challenge;
        s32 j = p->unk_F0 << 2;
        struct ChallengeTable *e = &challenge_table_us[i];
        challenge_set_open_sections(self, *((u8 *)e->unk_04 + j));
        challenge_spawn_round(self);
        if (e->unk_08) {
            challenge_group_apply(self);
        }
        moby_set_state(self, 6, -1);
        break;
    }
    case 6: {
        s32 i;
        z = challenge_animate_sections_us(self) == 0;
        ok = 1;
        for (i = 0; i < 8; i++) {
            if (!vr_course_moby_is_ready((u8 *)moby_array_us + (p->unk_60[i] << 8))) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            vr_course_update_tokens(self);
            if (z) {
                moby_set_state(self, 7, -1);
            }
        }
        break;
    }
    case 7:
        challenge_kill_strays(self);
        if (vr_course_update_tokens(self) == 0) {
            moby_set_state(self, 8, -1);
        }
        break;
    case 8: {
        s32 i = p->challenge;
        s32 j = p->unk_F0;
        struct ChallengeTable *e = &challenge_table_us[i];
        if (j < e->unk_00 - 1) {
            p->unk_F8 = 0;
            p->unk_F0 = j + 1;
            challenge_l03_hud_update(self);
            moby_set_state(self, 5, -1);
        } else {
            p->unk_F4 = 1;
            if (challenge_award_prize(self, p->challenge)) {
                moby_set_state(self, 10, -1);
            } else {
                vr_course_finish_us(self);
            }
        }
        break;
    }
    case 9:
        hero_us.pickup_reach = 200.0f;
        frame_draw_callback_add(challenge_draw_result, self);
        if (timer_tick_us(&p->unk_EC)) {
            if (p->slot != -1) {
                sound_stop_us(p->slot);
                p->slot = -1;
            }
        }
        if (timer_tick_short_us(&p->unk_F2)) {
            hero_us.health = player_bolts_us[2];
            challenge_arena_reset(self);
            if (p->challenge > 8) {
                challenge_return_lent_item();
                if (vr_course_reopen_menu_us) {
                    moby_set_state(self, 11, -1);
                } else {
                    hero_teleport(vr_course_exit_transform_us, vr_course_exit_transform_us + 0x10, 0, 1);
                    weapon_objects_end(0, 0);
                    moby_set_state(self, 1, -1);
                }
            } else {
                moby_set_state(self, 11, -1);
            }
            hero_us.health = player_bolts_us[2];
        }
        break;
    case 10:
        if (D_001BBB30[0]) {
            if (hud_label_active(0) == 0) {
                vr_course_finish_us(self);
            }
        } else {
            if (moby_state_entered(self)) {
                p->unk_F6 = 0;
            }
            challenge_animate_sections_us(self);
            g = &moby_array_us[p->moby_index];
            f = self->position.z;
            if (g->position.z - f > 1.0f) {
                ((VrCourseUpdateVars *)g->pvar)->unk_18 = f * 0.01f + ((VrCourseUpdateVars *)g->pvar)->unk_18 * 0.99f;
            }
        }
        break;
    case 11:
        screen_dim_level_l03_us = screen_dim_level_l03_us + 0.1f;
        if (1.0f <= screen_dim_level_l03_us) {
            screen_dim_level_l03_us = 1.0f;
            weapon_objects_end(0, 0);
            vr_course_return_to_start(self);
        }
        break;
    case 12:
        screen_dim_level_l03_us = screen_dim_level_l03_us + 0.1f;
        if (1.0f <= screen_dim_level_l03_us) {
            screen_dim_level_l03_us = 1.0f;
            teleport_hero_to(moby_array_us + *(s32 *)&p->unk_CC, 0);
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
    case 3:
    case 13:
    default:
        break;
    }
}
/* localdecomp:end func_L03_0032BD00 */
