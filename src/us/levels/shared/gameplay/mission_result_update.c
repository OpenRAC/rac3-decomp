#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array_base_veldin_us;
extern s32 timer_tick_us(u8 *);

/* localdecomp:start func_L01_003B37B0 */
typedef struct {
    u8 *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
} MissionResultVars;
extern s32 mission_reward_item_ids_us[2];
__asm__(".extern D_L01_001DE788, 8");
extern s32 player_bolts_us[];
extern u8 story_flags_us[];
extern s32 D_001D545C_003B37B0;
__asm__(".extern D_001D545C_003B37B0, 16");
extern s16 D_001A4DBC[];
extern f32 pickup_radius_us[];
extern f32 screen_fade_level_us[2];
extern void mission_result_init(u8 *);
extern void mission_result_teleport_hero(s32, s32, s32);
extern void challenge_terminal_finish(void *);
extern void challenge_message_set(s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 mission_reward(u8 *);
extern void hud_bolts_show_us(s32);
extern s32 mission_has_completion(void *);
extern s32 mission_is_completed(void *);
extern void item_give(s32);
extern void mission_complete(void *);
extern void level_sound_play_us(s32, s32, s32);
extern void hero_death_done_us(void);
extern void moby_set_triggered(u8 *, s32);
extern void hero_change_state_us(s32, s32);
extern MissionResultUpdateView *class_vtable_get_kind0(s32, s32);
extern s32 game_mode_in_cutscene(void);

/* Update of the mission result controller, run after a mission ends. On success it pays the bolt
   and item rewards and marks the mission completed, shows the result message, then fades the
   screen, optionally teleports the hero, and sets the mission moby to state 10. */
void mission_result_update_us(struct Moby *o) {
    struct MissionResultVars *s1;
    struct MissionResultMissionVars *s0;
    struct MissionResultRecord *t;
    s32 v;
    s32 k;
    u32 x;
    s32 b;
    MissionResultUpdateView *r;

    s1 = o->pvar;
    if (o->state == 0) {
        ((void (*)(u8 *, void *))mission_result_init)(o, s1);
    }
    switch (o->state) {
    case 1:
        o->mode_flags |= 2;
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            if (s1->silent != 0) {
                s1->timer = 2;
            } else {
                s1->timer = 0xF0;
            }
            if (s1->succeeded != 0) {
                if (s1->linked_moby != -1) {
                    t = moby_array_base_veldin_us + (s1->linked_moby << 8);
                    t->update_dist = 0xFF;
                    t->mode_flags &= 0xFFFD;
                }
                s0 = s1->mission->pvar;
                if (s0->unk_54 != 0) {
                    v = mission_reward(&s1->mission->bsphere);
                    s1->bolt_reward = v;
                    player_bolts_us[0] += v;
                    hud_bolts_show_us(0xB4);
                } else {
                    s1->bolt_reward = 0;
                }
                if (s0->unk_52 != 0 && (mission_has_completion(&s1->mission->bsphere) == 0 || mission_is_completed(&s1->mission->bsphere) == 0)) {
                    k = mission_reward_item_ids_us[s0->unk_52];
                    s1->item_reward = k;
                    item_give(k);
                } else {
                    s1->item_reward = 0;
                }
                if (s1->linked_moby != -1) {
                    x = (s0->unk_00 & 0x7FF) + ((D_001D545C_003B37B0 & 0x1F) << 11);
                    story_flags_us[0xE6] = x;
                    story_flags_us[0xE5] = x >> 8;
                }
                b = story_flags_us[0xBD];
                mission_complete(&s1->mission->bsphere);
                if (b == 0 && story_flags_us[0xBD] != 0) {
                    s1->all_missions_done = 1;
                    level_sound_play_us(1, 0, 0);
                } else {
                    s1->all_missions_done = 0;
                }
                D_001A4DBC[0] = 0x12C;
            }
        }
        if (s1->succeeded != 0 && s1->silent == 0) {
            pickup_radius_us[0] = 300.0f;
        }
        if (timer_tick_us(&s1->timer) != 0) {
            if (s1->succeeded == 0) {
                hero_death_done_us();
            }
            if (s1->linked_moby != -1 && s1->succeeded != 0) {
                moby_set_triggered(moby_array_base_veldin_us + (s1->linked_moby << 8), 1);
                if (D_001D545C_003B37B0 == 0x1A) {
                    hero_change_state_us(0x74, 1);
                }
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 3, -1);
            } else if (s1->silent != 0) {
                if (s1->succeeded != 0 && s1->teleport_after != 0) {
                    ((void (*)(u8 *, s32, s32))moby_set_state)(o, 5, -1);
                } else {
                    ((void (*)(u8 *, s32, s32))moby_set_state)(o, 7, -1);
                }
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 4, -1);
            }
        } else if (s1->silent == 0) {
            if (s1->succeeded != 0) {
                challenge_message_set(0xA82, s1->bolt_reward, s1->item_reward, s1->all_missions_done);
            } else {
                challenge_message_set(0xA83, 0, 0, 0);
            }
        }
        break;
    case 3:
        if (moby_state_entered(o) != 0) {
            r = class_vtable_get_kind0(0x19E1, 0x6C);
            r->unk_18();
        }
        if (game_mode_in_cutscene() == 0) {
            story_flags_us[0xE5] = 0;
            story_flags_us[0xE6] = 0;
            if (s1->succeeded != 0 && s1->teleport_after != 0) {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 5, -1);
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 7, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(o) != 0) {
            s1->timer = 0x28;
        }
        if (s1->succeeded != 0) {
            challenge_message_set(0xA82, s1->bolt_reward, s1->item_reward, s1->all_missions_done);
        } else {
            challenge_message_set(0xA83, 0, 0, 0);
        }
        if (timer_tick_us(&s1->timer) != 0) {
            screen_fade_level_us[0] = 2.0f;
            if (s1->succeeded != 0 && s1->teleport_after != 0) {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 5, -1);
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 7, -1);
            }
        } else {
            screen_fade_level_us[0] = (1.0f - (f32)s1->timer / 40.0f) * 1.1f;
        }
        break;
    case 5:
        ((void (*)(u8 *, void *, s32))mission_result_teleport_hero)(o, s1, s1->cuboid);
        ((void (*)(u8 *, s32, s32))moby_set_state)(o, 6, -1);
        break;
    case 6:
        if (moby_state_entered(o) != 0) {
            s1->timer = 0x14;
        }
        if (timer_tick_us(&s1->timer) != 0) {
            screen_fade_level_us[0] = 0.0f;
            ((void (*)(u8 *, s32, s32))moby_set_state)(o, 7, -1);
        } else {
            screen_fade_level_us[0] = ((f32)s1->timer / 20.0f) * 1.1f;
        }
        break;
    case 7:
        challenge_terminal_finish(&s1->mission->bsphere);
        ((void (*)(u8 *, s32, s32))moby_set_state)(o, 1, -1);
        break;
    }
}
/* localdecomp:end func_L01_003B37B0 */
