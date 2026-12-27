#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/mission_result_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 timer_tick(u8 *);

/* localdecomp:start func_L01_003B4FB0 */
typedef struct {
    u8 *mission;
    s32 teleport_after;
    s32 cuboid;
    s32 succeeded;
    s32 silent;
    s32 timer;
    s32 linked_moby;
    s32 bolt_reward;
    s32 item_reward;
    s32 all_missions_done;
} MissionResultVars;
extern s32 mission_reward_item_ids[2];
__asm__(".extern D_L01_001DE748, 8");
extern s32 player_bolts[];
extern u8 story_flags[];
extern s32 level_current;
__asm__(".extern D_001D545C_003B4FB0, 16");
extern s16 D_001A4DBC[];
extern f32 pickup_radius[];
extern f32 screen_fade_level[2];
extern void mission_result_init(u8 *);
extern void mission_result_teleport_hero(s32, s32, s32);
extern void challenge_terminal_finish(void *);
extern void challenge_message_set(s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 mission_reward(u8 *);
extern void hud_bolts_show(s32);
extern s32 mission_has_completion(void *);
extern s32 mission_is_completed(void *);
extern void item_give(s32);
extern void mission_complete(void *);
extern void level_sound_play(s32, s32, s32);
extern void hero_death_done(void);
extern void moby_set_triggered(u8 *, s32);
extern void hero_change_state(s32, s32);
extern MissionResultUpdateView *class_vtable_get_kind0(s32, s32);
extern s32 game_mode_in_cutscene(void);

/* Update of the mission result controller, run after a mission ends. On success it pays the bolt
   and item rewards and marks the mission completed, shows the result message, then fades the
   screen, optionally teleports the hero, and sets the mission moby to state 10. */
void mission_result_update(struct Moby *self) {
    struct MissionResultVars *result;
    struct MissionResultMissionVars *mission_vars;
    struct Moby *moby;
    s32 reward;
    s32 item;
    u32 mission_key;
    s32 was_all_done;
    MissionResultUpdateView *iface;

    result = self->pvar;
    if (self->state == 0) {
        ((void (*)(u8 *, void *))mission_result_init)(self, result);
    }
    switch (self->state) {
    case 1:
        self->mode_flags |= 2;
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            if (result->silent != 0) {
                result->timer = 2;
            } else {
                result->timer = 0xC8;
            }
            if (result->succeeded != 0) {
                if (result->linked_moby != -1) {
                    moby = moby_array + (result->linked_moby << 8);
                    moby->update_dist = 0xFF;
                    moby->mode_flags &= 0xFFFD;
                }
                mission_vars = result->mission->pvar;
                if (mission_vars->unk_54 != 0) {
                    reward = mission_reward(&result->mission->bsphere);
                    result->bolt_reward = reward;
                    player_bolts[0] += reward;
                    hud_bolts_show(0x96);
                } else {
                    result->bolt_reward = 0;
                }
                if (mission_vars->unk_52 != 0 && (mission_has_completion(&result->mission->bsphere) == 0 || mission_is_completed(&result->mission->bsphere) == 0)) {
                    item = mission_reward_item_ids[mission_vars->unk_52];
                    result->item_reward = item;
                    item_give(item);
                } else {
                    result->item_reward = 0;
                }
                if (result->linked_moby != -1) {
                    mission_key = (mission_vars->unk_00 & 0x7FF) + ((level_current & 0x1F) << 11);
                    story_flags[0xE6] = mission_key;
                    story_flags[0xE5] = mission_key >> 8;
                }
                was_all_done = story_flags[0xBD];
                mission_complete(&result->mission->bsphere);
                if (was_all_done == 0 && story_flags[0xBD] != 0) {
                    result->all_missions_done = 1;
                    level_sound_play(1, 0, 0);
                } else {
                    result->all_missions_done = 0;
                }
                D_001A4DBC[0] = 0xFA;
            }
        }
        if (result->succeeded != 0 && result->silent == 0) {
            /* A very large pickup radius, probably so that all loose bolts are collected. */
            pickup_radius[0] = 300.0f;
        }
        if (timer_tick(&result->timer) != 0) {
            if (result->succeeded == 0) {
                hero_death_done();
            }
            if (result->linked_moby != -1 && result->succeeded != 0) {
                moby_set_triggered(moby_array + (result->linked_moby << 8), 1);
                if (level_current == 0x1A) {
                    hero_change_state(0x74, 1);
                }
                ((void (*)(u8 *, s32, s32))moby_set_state)(self, 3, -1);
            } else if (result->silent != 0) {
                if (result->succeeded != 0 && result->teleport_after != 0) {
                    ((void (*)(u8 *, s32, s32))moby_set_state)(self, 5, -1);
                } else {
                    ((void (*)(u8 *, s32, s32))moby_set_state)(self, 7, -1);
                }
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(self, 4, -1);
            }
        } else if (result->silent == 0) {
            if (result->succeeded != 0) {
                challenge_message_set(0xA82, result->bolt_reward, result->item_reward, result->all_missions_done);
            } else {
                challenge_message_set(0xA83, 0, 0, 0);
            }
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            iface = class_vtable_get_kind0(0x19E1, 0x6C);
            iface->unk_18();
        }
        if (game_mode_in_cutscene() == 0) {
            story_flags[0xE5] = 0;
            story_flags[0xE6] = 0;
            if (result->succeeded != 0 && result->teleport_after != 0) {
                ((void (*)(u8 *, s32, s32))moby_set_state)(self, 5, -1);
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(self, 7, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            result->timer = 0x21;
        }
        if (result->succeeded != 0) {
            challenge_message_set(0xA82, result->bolt_reward, result->item_reward, result->all_missions_done);
        } else {
            challenge_message_set(0xA83, 0, 0, 0);
        }
        if (timer_tick(&result->timer) != 0) {
            screen_fade_level[0] = 2.0f;
            if (result->succeeded != 0 && result->teleport_after != 0) {
                ((void (*)(u8 *, s32, s32))moby_set_state)(self, 5, -1);
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(self, 7, -1);
            }
        } else {
            screen_fade_level[0] = (1.0f - (f32)result->timer / 33.0f) * 1.1f;
        }
        break;
    case 5:
        ((void (*)(u8 *, void *, s32))mission_result_teleport_hero)(self, result, result->cuboid);
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 6, -1);
        break;
    case 6:
        if (moby_state_entered(self) != 0) {
            result->timer = 0x11;
        }
        if (timer_tick(&result->timer) != 0) {
            screen_fade_level[0] = 0.0f;
            ((void (*)(u8 *, s32, s32))moby_set_state)(self, 7, -1);
        } else {
            screen_fade_level[0] = ((f32)result->timer / 17.0f) * 1.1f;
        }
        break;
    case 7:
        challenge_terminal_finish(&result->mission->bsphere);
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 1, -1);
        break;
    }
}
/* localdecomp:end func_L01_003B4FB0 */
