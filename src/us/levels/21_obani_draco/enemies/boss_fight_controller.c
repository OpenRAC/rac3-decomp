#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"
#include "structs/enemies_types.h"
#include "structs/stream.h"

/* NTSC-U version of `boss_fight_controller`: 60 Hz timers (120, 60.0f, 60, 180, 300, 600). */
/* localdecomp:start func_L21_00336538 */


extern s32 boss_fight_first_frame_init(void *arg0);
extern void boss_fight_tally_fighters(void *arg0);
extern void boss_fight_boss_move_next_spot(void *arg0);
extern void boss_fight_boss_withdraw(void *arg0);
extern void boss_fight_boss_place_opposite_hero(void *arg0);
extern void boss_fight_helpers_fill_spots(void *arg0, s32 count);
extern void boss_fight_helpers_recall(void *arg0, s32 arg1);
extern void boss_fight_helpers_deploy_floor(void *arg0);
extern void boss_fight_helpers_order_attacks(struct Moby *arg0);
extern s32 boss_fight_helpers_cleared(void *arg0);
extern s32 boss_fight_health_below_percent(void *arg0, u8 *arg1);
extern s32 obani_boss_target_is_boss_class(void);
extern s32 func_L21_003383A8_00336538(void *arg0, u8 *arg1);
extern void boss_fight_machines_produce(void *arg0);
extern s32 obani_boss_is_defeated(void *arg0);
extern s32 obani_boss_is_hit_reacting(void *arg0);
extern void carrier_glows_draw(void *);
extern s32 timer_tick_short_us(void *);
extern void objectives_refresh_all_us(void);
extern BossFightMethods *class_vtable_get(s32, s32, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
void moby_set_state(s32, s32, s32);
extern void moby_set_substate(struct Moby *a, u8 v);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_set_triggered(u8 *, s32);
extern void items_refill_ammo(void);
extern void stream_voice_play_preloaded_us(void);
extern void music_request_track(s32, s32);
extern void stream_stop_all_us(void);
extern void stream_voice_request_us(s32, s32);
extern s32 game_mode_in_cutscene(void);

extern u8 *const level_moby_array_base_l21_us;
__asm__(".extern D_L21_001DEE1C, 16");
extern const s32 moby_group_last_index_l21_us;
extern u16 *level_moby_groups_l21_us[];
extern u8 hero_position_us[];
extern StreamState sound_stream_state_us;
extern s32 hero_max_health_us[];
extern s32 hero_health_us[];
extern u8 story_flags_us[];
extern struct Hero hero_us;
extern s32 D_L21_001D6694;
extern s32 D_L21_001D6690;
extern s32 D_L21_001E06D4;
__asm__(".extern D_L21_001E06D4, 4");
extern f32 D_L21_001E06D0;
__asm__(".extern D_L21_001E06D0, 4");
extern f32 D_L21_001DEA30;


/* Controller for a staged fight: it drives one class 0x1BC5 boss moby and a group of helpers
   through states 1 to 8 (waiting for the hero, attack phases, defeat) and handles phase music and
   dialogue. It also sets D_L21_001DE9B0 to 1000 while the hero is in a given cuboid, and
   otherwise restores its first value. */
void boss_fight_controller_us(struct Moby *moby) {
    struct BossFightVars *v;
    BossFightMethods *fn;
    struct Moby *base;
    struct Moby *m;
    u16 *p;
    s32 n;
    f32 f;

    if (boss_fight_first_frame_init(moby)) {
        return;
    }
    v = moby->pvar;
    base = 0;
    fn = 0;
    if (moby->state != 8) {
        base = (struct Moby *)(level_moby_array_base_l21_us + (v->moby_index << 8));
        fn = class_vtable_get(0x1BC5, 0, 0x44);
        if (base == 0) {
            return;
        }
        if (fn == 0) {
            return;
        }
        boss_fight_tally_fighters(moby);
    }

    switch (moby->state) {
    case 1:
        if (v->cuboid_index == -1) {
            break;
        }
        if (!point_in_cuboid_us(hero_position_us, v->cuboid_index, 0)) {
            break;
        }
        if ((sound_stream_state_us.queued_track != -1 ? sound_stream_state_us.queued_track : sound_stream_state_us.channels[0].track) != v->track_D8) {
            music_request_track(v->track_D8, -1);
        }
        hero_health_us[0] = hero_max_health_us[0];
        if (story_flags_us[0xD5] & 1) {
            items_refill_ammo();
        }
        if (v->unk_58 != -1) {
            for (p = level_moby_groups_l21_us[v->unk_58];
                 (v->unk_58 & 0xFF) != 0xFF && v->unk_58 <= moby_group_last_index_l21_us && p != 0 &&
                 ((s16)p[-1] >= 0 || p == level_moby_groups_l21_us[v->unk_58]);) {
                m = (struct Moby *)(level_moby_array_base_l21_us + ((*p++ & 0x7FFF) << 8));
                if (m == 0) {
                    break;
                }
                m->mode_flags |= 2;
            }
            {
            u16 *q;
            struct BossFightControllerRecord *e;
            q = level_moby_groups_l21_us[v->idx];
            while ((v->idx & 0xFF) != 0xFF && v->idx <= moby_group_last_index_l21_us && q != 0 &&
                   ((s16)q[-1] >= 0 || q == level_moby_groups_l21_us[v->idx])) {
                e = (struct BossFightControllerRecord *)(level_moby_array_base_l21_us + ((*q & 0x7FFF) << 8));
                if (e == 0) {
                    break;
                }
                e->moby = moby;
                q++;
            }
            }
            base->parent = moby;
            {
            u16 *q;
            struct BossFightControllerRecord *e;
            q = level_moby_groups_l21_us[v->unk_2C];
            while ((v->unk_2C & 0xFF) != 0xFF && v->unk_2C <= moby_group_last_index_l21_us && q != 0 &&
                   ((s16)q[-1] >= 0 || q == level_moby_groups_l21_us[v->unk_2C])) {
                e = (struct BossFightControllerRecord *)(level_moby_array_base_l21_us + ((*q & 0x7FFF) << 8));
                if (e == 0) {
                    break;
                }
                ((BossFightControllerRecordUnk68 *)e->unk_68)->unk_58 = 1;
                q++;
            }
            }
        }
        moby_set_state((s32)moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            boss_fight_machines_produce(moby);
            v->timer_78 = 120;
            fn->unk_14(base, v->percent_2);
        }
        if (timer_tick_short_us(&v->timer_78)) {
            boss_fight_boss_withdraw(moby);
            boss_fight_helpers_fill_spots(moby, v->wanted_0);
            boss_fight_helpers_recall(moby, v->wanted_1);
            boss_fight_helpers_deploy_floor(moby);
            boss_fight_helpers_order_attacks(moby);
            if (boss_fight_helpers_cleared(moby)) {
                moby_set_state((s32)moby, 3, -1);
            }
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            boss_fight_machines_produce(moby);
            v->timer_78 = (f32)rand_int_us(0x2D, 0x37) * 60.0f;
            fn->unk_14(base, v->percent_2);
        }
        if (fn->unk_30(base)) {
            v->counter2 = 0;
            boss_fight_boss_move_next_spot(moby);
        } else if (fn->unk_40(base)) {
            if (v->counter2 < v->unk_03) {
                v->counter2++;
                fn->unk_00(base, 1);
            } else if (v->counter2 % 2) {
                v->counter2++;
                fn->unk_04(base);
            } else {
                boss_fight_boss_withdraw(moby);
            }
        }
        if (!obani_boss_is_hit_reacting(base)) {
            if (timer_tick_short_us(&v->timer_78) || boss_fight_health_below_percent(moby, &v->percent_2) ||
                ((s32 (*)(void *))obani_boss_target_is_boss_class)(moby)) {
                moby_set_state((s32)moby, 4, -1);
            }
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            v->unk_7D = 0;
            boss_fight_machines_produce(moby);
            fn->unk_14(base, v->percent_A);
        }
        boss_fight_boss_withdraw(moby);
        boss_fight_helpers_fill_spots(moby, v->wanted_8);
        boss_fight_helpers_recall(moby, v->wanted_9);
        boss_fight_helpers_deploy_floor(moby);
        boss_fight_helpers_order_attacks(moby);
        if (boss_fight_helpers_cleared(moby)) {
            moby_set_state((s32)moby, 5, -1);
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            boss_fight_machines_produce(moby);
            v->timer_78 = (f32)rand_int_us(0x2D, 0x37) * 60.0f;
            moby->class_byte = 1;
            fn->unk_14(base, v->percent_A);
        }
        if (moby_state_entered(moby)) {
            v->timer_78 = rand_int_us(0x2D, 0x37);
        }
        if (fn->unk_30(base)) {
            v->counter2 = 0;
            boss_fight_boss_move_next_spot(moby);
        } else if (fn->unk_40(base)) {
            n = func_L21_003383A8_00336538(moby, &v->percent_A);
            if (v->counter2 < n) {
                v->counter2++;
                fn->unk_00(base, moby->class_byte);
            } else if (v->counter2 % 2) {
                v->counter2++;
                fn->unk_04(base);
            } else {
                moby->class_byte++;
                if (moby->class_byte >= 3) {
                    moby->class_byte = 1;
                }
                boss_fight_boss_withdraw(moby);
            }
        }
        if (timer_tick_short_us(&v->timer_78) || ((s32 (*)(void *))obani_boss_target_is_boss_class)(moby)) {
            moby_set_state((s32)moby, 6, -1);
        }
        if (!obani_boss_is_hit_reacting(base) && boss_fight_health_below_percent(moby, &v->percent_A)) {
            moby_set_state((s32)moby, 7, -1);
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            v->unk_7D = 0;
            boss_fight_machines_produce(moby);
        }
        boss_fight_helpers_fill_spots(moby, v->wanted_10);
        boss_fight_helpers_recall(moby, v->wanted_11);
        boss_fight_helpers_deploy_floor(moby);
        boss_fight_helpers_order_attacks(moby);
        if (!obani_boss_is_hit_reacting(base) && boss_fight_health_below_percent(moby, &v->percent_A)) {
            if (boss_fight_helpers_cleared(moby)) {
                moby_set_state((s32)moby, 7, -1);
            } else {
                boss_fight_boss_withdraw(moby);
            }
            break;
        }
        if (v->unk_7A == 0 || fn->unk_1C(base) == 2) {
            if (fn->unk_30(base)) {
                v->counter = 0;
                boss_fight_boss_move_next_spot(moby);
            } else if (fn->unk_40(base)) {
                fn->unk_04(base);
            }
        } else {
            boss_fight_boss_withdraw(moby);
        }
        if (boss_fight_helpers_cleared(moby)) {
            moby_set_state((s32)moby, 5, -1);
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            boss_fight_machines_produce(moby);
            moby->class_byte = 0;
            v->counter = 0;
            fn->unk_14(base, v->counts);
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)moby, 8, -1);
        }
        n = fn->unk_1C(base);
        if (n == 0) {
            v->counter2 = 0;
            v->unk_7F = 0;
            boss_fight_boss_place_opposite_hero(moby);
            break;
        }
        if (n == 2) {
            boss_fight_boss_withdraw(moby);
            break;
        }
        if (fn->unk_40(base)) {
            n = func_L21_003383A8_00336538(moby, &v->counts);
            if (v->counter2 < n) {
                v->counter2 += fn->unk_00(base, moby->class_byte);
            } else if (v->unk_7F == 0) {
                v->unk_7F = fn->unk_00(base, 3);
            } else {
                if (((s32 (*)(void *))obani_boss_target_is_boss_class)(moby)) {
                    fn->unk_04(base);
                }
                moby->class_byte++;
                if (v->counter < moby->class_byte) {
                    moby->class_byte = 0;
                }
                v->counter++;
                if (v->counter >= 3) {
                    v->counter = 0;
                }
                boss_fight_boss_withdraw(moby);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            v->timer_78 = 60;
            moby->class_byte = 0;
        }
        if (moby->class_byte == 0) {
            if (timer_tick_short_us(&v->timer_78) && moby->behavior == 0 &&
                hero_us.health > 0 && hero_us.state != 0x79) {
                moby->class_byte = 1;
                hero_us.invulnerable_frames = 180;
                moby_set_triggered(level_moby_array_base_l21_us + (v->moby_index2 << 8), 1);
                stream_stop_all_us();
            }
        } else if (D_L21_001D6694 != 2 && D_L21_001D6690 != 2 && !game_mode_in_cutscene()) {
            if (v->unk_58 != -1) {
                for (p = level_moby_groups_l21_us[v->unk_58];
                     (v->unk_58 & 0xFF) != 0xFF && v->unk_58 <= moby_group_last_index_l21_us && p != 0 &&
                     ((s16)p[-1] >= 0 || p == level_moby_groups_l21_us[v->unk_58]);) {
                    m = (struct Moby *)(level_moby_array_base_l21_us + ((*p++ & 0x7FFF) << 8));
                    if (m == 0) {
                        break;
                    }
                    m->mode_flags &= ~2;
                }
            }
            n = 1;
            do {
                story_flags_us[0x2D] = n;
            } while (0);
            objectives_refresh_all_us();
            if ((sound_stream_state_us.queued_track != -1 ? sound_stream_state_us.queued_track : sound_stream_state_us.channels[0].track) != v->track_D4) {
                music_request_track(v->track_D4, -1);
            }
        }
        break;
    }

    switch (moby->behavior) {
    case 1:
        if (moby_substate_entered(moby)) {
            v->timer_1A = 300;
        } else if (timer_tick_short_us(&v->timer_1A)) {
            moby_set_substate(moby, 0);
        }
        if (sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
            stream_voice_request_us(v->unk_CC + 2000, (s32)base);
        }
        if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 7000) {
            stream_voice_play_preloaded_us();
            moby_set_substate(moby, 2);
        }
        break;
    case 2:
        if (moby_substate_entered(moby)) {
            v->timer_1A = 600;
        }
        if ((sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) ||
            timer_tick_short_us(&v->timer_1A)) {
            moby_set_substate(moby, 0);
        }
        break;
    }

    carrier_glows_draw(moby);
    if (D_L21_001E06D4 == 0) {
        D_L21_001E06D4 = 1;
        D_L21_001E06D0 = D_L21_001DEA30;
    }
    if (v->cuboid_index2 == -1 || !point_in_cuboid_us(hero_position_us, v->cuboid_index2, 0)) {
        f = D_L21_001E06D0;
    } else {
        f = 1000.0f;
    }
    D_L21_001DEA30 = f;
}
/* localdecomp:end func_L21_00336538 */
