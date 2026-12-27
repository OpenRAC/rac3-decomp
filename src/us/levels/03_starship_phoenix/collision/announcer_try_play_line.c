#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003C96D0 */
typedef struct {
    u8 pad0[0x40];
    s32 line_timer;
    s32 quiet_cuboid;
    s32 alarm_timer;
    s32 unk_4C;
    s32 arr50[6];
    s32 arr68[6];
    s32 played_mask;
    s32 enabled_mask;
    u8 pad88[0xC];
    s32 advance_pending;
} PhoenixAnnouncerVars;
extern u8 story_flags_us[];
extern u8 hero_position_us[];
extern s32 crew_present_mask_us;
__asm__(".extern D_L03_001DE898, 16");
extern s32 phoenix_announcer_line_crew_bits_us;
__asm__(".extern D_L03_001DEF68, 16");
extern s32 phoenix_announcer_line_slots_us;
__asm__(".extern D_L03_001DEF30, 16");
extern s32 phoenix_announcer_cuboid_line_slots_us;
__asm__(".extern D_L03_001DEFA0, 16");
extern s32 game_mode_in_cutscene(void);
extern void phoenix_alarm_fog_restore(void *a0);
extern void phoenix_announcer_update_state_us(void *a0);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 rand_int_us(s32, s32);
extern s32 announcer_try_play_line(s32 a0, s32 a1);
extern f32 fast_cos_us(f32);
extern f32 quad_ease_out(f32);
extern void phoenix_alarm_fog_apply(void *a0, f32 t);
extern void phoenix_announcer_start_preloaded_line(void *a0);

/* Steps a state machine on a moby: in state 3 it waits for a timer, then cycles a 14-entry global
 * index to pick the next attack and starts it, in state 4 it starts per-bit actions once their
 * conditions are met; always calls `phoenix_announcer_start_preloaded_line` at the end. */
void phoenix_announcer_update_us(struct Moby *a0) {
    PhoenixAnnouncerVars *s = a0->pvar;
    s32 i;
    s32 n;
    s32 m;
    s32 st;
    if (game_mode_in_cutscene() != 0) {
        if (s->alarm_timer != 0) {
            phoenix_alarm_fog_restore(a0);
        }
        return;
    }
    phoenix_announcer_update_state_us(a0);
    switch (a0->state) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (point_in_cuboid_us(hero_position_us, s->quiet_cuboid, 0) == 0 && timer_tick_us(&s->line_timer) != 0) {
            if (s->advance_pending != 0) {
                m = crew_present_mask_us;
                st = story_flags_us[0x77];
                do {
                    n = (story_flags_us[0x77] + 1) % 14;
                    story_flags_us[0x77] = n;
                    if (n == st) return;
                } while ((((m >> (&phoenix_announcer_line_crew_bits_us)[story_flags_us[0x77]]) ^ 1) & 1) != 0);
                s->line_timer = rand_int_us(0xE10, 0x1518);
                s->advance_pending = 0;
                if ((&phoenix_announcer_line_slots_us)[story_flags_us[0x77]] == 4) {
                    s->line_timer = 0x140;
                } else if ((&phoenix_announcer_line_slots_us)[story_flags_us[0x77]] == 7) {
                    s->alarm_timer = 0xC8;
                    s->line_timer = 0x28;
                }
            }
            if (announcer_try_play_line((s32)a0, *(s32 *)((s32)s + ((&phoenix_announcer_line_slots_us)[story_flags_us[0x77]] << 2))) != 0) {
                s->advance_pending = 1;
            }
        }
        if (timer_tick_us(&s->alarm_timer) == 0) {
            phoenix_alarm_fog_apply(a0, quad_ease_out((1.0f - fast_cos_us((f32)(s->alarm_timer % 40) * 6.2831855f / 40.0f)) * 0.5f));
        }
        if (s->alarm_timer == 1) {
            phoenix_alarm_fog_restore(a0);
        }
        break;
    case 4:
        for (i = 0; i < 6; i++) {
            if ((s->enabled_mask >> i) & 1) {
                if (((s->played_mask >> i) ^ 1) & 1) {
                    if (point_in_cuboid_us(hero_position_us, s->arr68[i], 0) != 0) {
                        if (announcer_try_play_line((s32)a0, s->arr50[(&phoenix_announcer_cuboid_line_slots_us)[i]]) != 0) {
                            s->played_mask |= 1 << i;
                        }
                    }
                }
            }
        }
        break;
    }
    phoenix_announcer_start_preloaded_line(a0);
}
/* localdecomp:end func_L03_003C96D0 */
