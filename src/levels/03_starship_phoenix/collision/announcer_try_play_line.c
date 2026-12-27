#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/collision/announcer_try_play_line.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_system.h"
#include "structs/collision_types.h"
#include "structs/stream.h"

/* localdecomp:start func_L03_003CB5E0 */
typedef struct {
    u8 pad0[0x40];
    s32 line_timer;
    s32 quiet_cuboid;
    s32 alarm_timer;
    s32 unk_4C;
    s32 cuboid_lines[6];
    s32 cuboids[6];
    s32 played_mask;
    s32 enabled_mask;
    u8 pad88[0xC];
    s32 advance_pending;
} PhoenixAnnouncerVars;
extern u8 story_flags[];
extern u8 hero_position[];
extern s32 crew_present_mask;
__asm__(".extern D_L03_001DE858, 16");
extern s32 phoenix_announcer_line_crew_bits;
__asm__(".extern D_L03_001DEF28, 16");
extern s32 phoenix_announcer_line_slots;
__asm__(".extern D_L03_001DEEF0, 16");
extern s32 phoenix_announcer_cuboid_line_slots;
__asm__(".extern D_L03_001DEF60, 16");
extern s32 game_mode_in_cutscene(void);
extern void phoenix_alarm_fog_restore(void *a0);
extern void phoenix_announcer_update_state(struct Moby *a0);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 timer_tick(void *);
extern s32 rand_int(s32, s32);
extern s32 announcer_try_play_line(s32 a0, s32 a1);
extern f32 fast_cos(f32);
extern f32 quad_ease_out(f32);
extern void phoenix_alarm_fog_apply(void *a0, f32 t);
extern void phoenix_announcer_start_preloaded_line(void *a0);

/* Update of what is probably the ship's announcer. In state 3, after a delay, it plays the next
   of 14 lines whose bit is set in `crew_present_mask`; one kind of line also flashes the alarm tint.
   In state 4 each of six cuboids the hero enters plays its line once. Outside play
   (`game_mode_in_cutscene`) it only removes a tint in progress. */
void phoenix_announcer_update(struct Moby *moby) {
    PhoenixAnnouncerVars *pvars = moby->pvar;
    s32 i;
    s32 line_index;
    s32 unlocked_mask;
    s32 first_index;
    if (game_mode_in_cutscene() != 0) {
        if (pvars->alarm_timer != 0) {
            phoenix_alarm_fog_restore(moby);
        }
        return;
    }
    phoenix_announcer_update_state(moby);
    switch (moby->state) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (point_in_cuboid(hero_position, pvars->quiet_cuboid, 0) == 0 && timer_tick(&pvars->line_timer) != 0) {
            if (pvars->advance_pending != 0) {
                unlocked_mask = crew_present_mask;
                first_index = story_flags[0x77];
                /* Step to the next unlocked line; give up if the index comes full circle. */
                do {
                    line_index = (story_flags[0x77] + 1) % 14;
                    story_flags[0x77] = line_index;
                    if (line_index == first_index) return;
                } while ((((unlocked_mask >> (&phoenix_announcer_line_crew_bits)[story_flags[0x77]]) ^ 1) & 1) != 0);
                pvars->line_timer = (rand_int(0xE10, 0x1518) * 5 + 2) / 6;
                pvars->advance_pending = 0;
                if ((&phoenix_announcer_line_slots)[story_flags[0x77]] == 4) {
                    pvars->line_timer = 0x10B;
                } else if ((&phoenix_announcer_line_slots)[story_flags[0x77]] == 7) {
                    pvars->alarm_timer = 0xA7;
                    pvars->line_timer = 0x21;
                }
            }
            if (announcer_try_play_line((s32)moby, *(s32 *)((s32)pvars + ((&phoenix_announcer_line_slots)[story_flags[0x77]] << 2))) != 0) {
                pvars->advance_pending = 1;
            }
        }
        if (timer_tick(&pvars->alarm_timer) == 0) {
            phoenix_alarm_fog_apply(moby, quad_ease_out((1.0f - fast_cos((f32)(pvars->alarm_timer % 33) * 6.2831855f / 33.0f)) * 0.5f));
        }
        if (pvars->alarm_timer == 1) {
            phoenix_alarm_fog_restore(moby);
        }
        break;
    case 4:
        for (i = 0; i < 6; i++) {
            if ((pvars->enabled_mask >> i) & 1) {
                if (((pvars->played_mask >> i) ^ 1) & 1) {
                    if (point_in_cuboid(hero_position, pvars->cuboids[i], 0) != 0) {
                        if (announcer_try_play_line((s32)moby, pvars->cuboid_lines[(&phoenix_announcer_cuboid_line_slots)[i]]) != 0) {
                            pvars->played_mask |= 1 << i;
                        }
                    }
                }
            }
        }
        break;
    }
    phoenix_announcer_start_preloaded_line(moby);
}
/* localdecomp:end func_L03_003CB5E0 */

/* localdecomp:start func_L03_003CB910 */
extern s16 armor_worn[];
__asm__(".extern D_001426A0, 16");
extern void skill_point_award(s32);

/* Awards three skill points from the level's update: index 2 when five counters are all at least
   100 and five flag bits are set, index 3 when the hero reaches the cuboid at pvars+0x7C within
   2500 ticks spent in the one at pvars+0x8C, and index 4 while armor 4 is worn. */
void phoenix_announcer_check_skill_points(struct Moby *moby) {
    struct PhoenixAnnouncerVars *pvars = moby->pvar;
    struct StoryFlag *t = story_flags;
    s32 r;
    if (t->unk_4B >= 100 && t->unk_4C >= 100 && t->unk_4D >= 100 && t->unk_4E >= 100 && t->unk_4F >= 100 && (t->unk_51 & 0x3E) == 0x3E) {
        skill_point_award(2);
    }
    if (point_in_cuboid(hero_position, pvars->timing_cuboid, 0) != 0) {
        pvars->ticks_inside = pvars->ticks_inside + 1;
        if (pvars->ticks_inside < 0x9C4) {
            if (point_in_cuboid(hero_position, pvars->goal_cuboid, 0) != 0) {
                skill_point_award(3);
            }
        }
    } else {
        pvars->ticks_inside = 0;
    }
    if (armor_worn[0] == 4) {
        skill_point_award(4);
    }
}
/* localdecomp:end func_L03_003CB910 */

/* localdecomp:start func_L03_003CBA20 */
extern u8 phoenix_announcer_line_index[];
extern u8 item_owned_1e_us[];
__asm__(".extern D_L03_001DEF28, 16");
__asm__(".extern D_L03_001DE858, 16");
__asm__(".extern D_00142757, 16");
__asm__(".extern D_00142CBE, 16");
extern void moby_set_state(void *, s32, s32);
extern void moby_change_state(void *, s32, s32);
extern void phoenix_announcer_check_skill_points(struct Moby *);

/*
 * Picks the moby's state from where the hero is: 4 inside the cuboid at pvars+0x8C, else (only
 * with the flag at `item_owned_1e_us`) 2 or 3 inside the cuboids or +0x88, else 1. On the first
 * run it also sets up the line timer. Then checks the skill points.
 */
void phoenix_announcer_update_state(struct Moby *moby) {
    struct PhoenixAnnouncerVars *pvars;
    s32 state;
    s32 i;
    pvars = moby->pvar;
    if (*(&moby->state) == 0) {
        *(&moby->update_dist) = 0xFF;
        pvars->enabled_mask = 0x3F;
        i = phoenix_announcer_line_index[0];
        if ((((crew_present_mask >> (&phoenix_announcer_line_crew_bits)[i]) ^ 1) & 1) != 0) {
            pvars->advance_pending = 1;
        }
        moby_set_state(moby, 1, -1);
        state = rand_int(0x4B0, 0x960);
        pvars->line_timer = (state * 5 + 2) / 6;
    }
    state = 1;
    if (item_owned_1e_us[0] != 0) {
        if (point_in_cuboid(hero_position, pvars->quiet_cuboid, 0) != 0) {
            state = 2;
        } else if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
            state = 3;
        }
    }
    if (point_in_cuboid(hero_position, pvars->timing_cuboid, 0) != 0) {
        state = 4;
    }
    moby_change_state(moby, state, -1);
    phoenix_announcer_check_skill_points(moby);
}
/* localdecomp:end func_L03_003CBA20 */

/* localdecomp:start func_L03_003CBB68 */
extern StreamState sound_stream_state;
extern void stream_voice_request(s32, s32);

/* Starts speech line (a1 & 0x3FFF) + 2000 if the game is in play and no message is busy; returns
   1 if it did, 0 if not. a0 is unused. */
s32 announcer_try_play_line(s32 a0, s32 line) {
    if (game_mode_in_cutscene() != 0) {
        return 0;
    }
    if (sound_stream_state.channels[1].handle != 0) {
        return 0;
    }
    if (sound_stream_state.voice_request != -1) {
        return 0;
    }
    if (sound_stream_state.channels[2].handle != 0) {
        return 0;
    }
    stream_voice_request((line & 0x3FFF) + 0x7D0, 0);
    return 1;
}
/* localdecomp:end func_L03_003CBB68 */

/* localdecomp:start func_L03_003CBBD8 */
extern StreamState sound_stream_state_003CBBD8;
extern s32 stream_voice_play_preloaded(void);

/* Calls `stream_voice_play_preloaded` when the message state is at kind 3 with its counter below 7000, probably
   to end the line being spoken. a0 is unused. */
void phoenix_announcer_start_preloaded_line(void *a0) {
    if (sound_stream_state_003CBBD8.channels[1].state == 0 && sound_stream_state_003CBBD8.channels[2].state == 3 && sound_stream_state_003CBBD8.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded();
    }
}
/* localdecomp:end func_L03_003CBBD8 */

/* localdecomp:start func_L03_003CBC28 */
extern u8 phoenix_saved_fog_red;
__asm__(".extern D_L03_001DF364, 16");
extern u8 phoenix_saved_fog_green;
__asm__(".extern D_L03_001DF365, 16");
extern u8 phoenix_saved_fog_blue;
__asm__(".extern D_L03_001DF366, 16");
extern f32 phoenix_saved_fog_near_distance;
__asm__(".extern D_L03_001DF368, 16");
extern f32 phoenix_saved_fog_far_distance;
__asm__(".extern D_L03_001DF36C, 16");
extern f32 phoenix_saved_fog_near_intensity;
__asm__(".extern D_L03_001DF370, 16");
extern f32 phoenix_saved_fog_far_intensity;
__asm__(".extern D_L03_001DF374, 16");
extern struct ViewFogSettings view_fog_settings_phoenix_003CBC28;
extern f32 lerp(f32 a, f32 b, f32 c);
extern void view_projection_setup();

/* Blends seven view settings from their saved values towards the alarm look by t (0 to 1):
   probably the fog color, turning red (240, 30, 20), and the fog distances. Then rebuilds the
   view projection. a0 is unused. */
void phoenix_alarm_fog_apply(void *a0, f32 t) {
    view_fog_settings_phoenix_003CBC28.unk_250 = lerp(phoenix_saved_fog_red, 240.0f, t);
    view_fog_settings_phoenix_003CBC28.unk_254 = lerp(phoenix_saved_fog_green, 30.0f, t);
    view_fog_settings_phoenix_003CBC28.unk_258 = lerp(phoenix_saved_fog_blue, 20.0f, t);
    view_fog_settings_phoenix_003CBC28.fog_near_dist = lerp(phoenix_saved_fog_near_distance, 0.0f, t);
    view_fog_settings_phoenix_003CBC28.fog_far_dist = lerp(phoenix_saved_fog_far_distance, 20480.0f, t);
    view_fog_settings_phoenix_003CBC28.fog_near_int = lerp(phoenix_saved_fog_near_intensity, 172.0f, t);
    view_fog_settings_phoenix_003CBC28.fog_far_int = lerp(phoenix_saved_fog_far_intensity, 171.0f, t);
    view_projection_setup();
}
/* localdecomp:end func_L03_003CBC28 */

/* localdecomp:start func_L03_003CBD50 */

extern struct ViewFogSettings view_fog_settings_phoenix;
__asm__(".extern D_L03_001DF364, 16");
__asm__(".extern D_L03_001DF365, 16");
__asm__(".extern D_L03_001DF366, 16");
__asm__(".extern D_L03_001DF368, 16");
__asm__(".extern D_L03_001DF36C, 16");
__asm__(".extern D_L03_001DF370, 16");
__asm__(".extern D_L03_001DF374, 16");
extern void view_projection_setup(void);

/* Restores the seven view settings that `phoenix_alarm_fog_apply` tints to their saved values and
   rebuilds the view projection. a0 is unused. */
void phoenix_alarm_fog_restore(void *a0) {
    view_fog_settings_phoenix.unk_250 = phoenix_saved_fog_red;
    view_fog_settings_phoenix.unk_254 = phoenix_saved_fog_green;
    view_fog_settings_phoenix.unk_258 = phoenix_saved_fog_blue;
    view_fog_settings_phoenix.fog_far_dist = phoenix_saved_fog_far_distance;
    view_fog_settings_phoenix.fog_near_dist = phoenix_saved_fog_near_distance;
    view_fog_settings_phoenix.fog_far_int = phoenix_saved_fog_far_intensity;
    view_fog_settings_phoenix.fog_near_int = phoenix_saved_fog_near_intensity;
    view_projection_setup();
}
/* localdecomp:end func_L03_003CBD50 */
