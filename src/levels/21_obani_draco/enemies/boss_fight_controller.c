#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_controller.h"
#include "pvars/obani_draco.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"
#include "structs/enemies_types.h"
#include "structs/stream.h"

/* localdecomp:start func_L21_00336EF0 */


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
extern s32 boss_fight_count_for_substate(void *arg0, u8 *arg1);
extern void boss_fight_machines_produce(void *arg0);
extern s32 obani_boss_is_defeated(void *arg0);
extern s32 obani_boss_is_hit_reacting(void *arg0);
extern void carrier_glows_draw(void *);
extern s32 timer_tick_short(void *);
extern void objectives_refresh_all(void);
extern BossFightMethods *class_vtable_get(s32, s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_int(s32, s32);
void moby_set_state(s32, s32, s32);
extern void moby_set_substate(struct Moby *a, u8 v);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_set_triggered(u8 *, s32);
extern void items_refill_ammo(void);
extern void stream_voice_play_preloaded(void);
extern void music_request_track(s32, s32);
extern void stream_stop_all(void);
extern void stream_voice_request(s32, s32);
extern s32 game_mode_in_cutscene(void);

extern u8 *const level_moby_array_base;
__asm__(".extern D_L21_001DED9C_00336EF0, 16");
extern const s32 moby_group_last_index;
extern u16 *level_moby_groups[];
extern u8 hero_position[];
extern StreamState sound_stream_state;
extern s32 hero_max_health[];
extern s32 hero_health[];
extern u8 story_flags[];
extern struct Hero hero;
extern s32 D_L21_001D6694;
extern s32 D_L21_001D6690;
extern s32 D_L21_001E0654;
__asm__(".extern D_L21_001E0654, 4");
extern f32 D_L21_001E0650;
__asm__(".extern D_L21_001E0650, 4");
extern f32 D_L21_001DE9B0;


/* Controller for a staged fight: it drives one class 0x1BC5 boss moby and a group of helpers
   through states 1 to 8 (waiting for the hero, attack phases, defeat) and handles phase music
   and dialogue. It also sets D_L21_001DE9B0 to 1000 while the hero is in a given cuboid, and
   otherwise restores its first value. */
void boss_fight_controller(struct Moby *moby) {
    struct BossFightVars *pvars;
    BossFightMethods *boss_funcs;
    struct Moby *boss;
    struct Moby *member;
    u16 *member_ref;
    s32 count;
    f32 f;

    if (boss_fight_first_frame_init(moby)) {
        return;
    }
    pvars = moby->pvar;
    boss = 0;
    boss_funcs = 0;
    if (moby->state != 8) {
        boss = level_moby_array_base + (pvars->moby_index << 8);
        boss_funcs = class_vtable_get(0x1BC5, 0, 0x44);
        if (boss == 0) {
            return;
        }
        if (boss_funcs == 0) {
            return;
        }
        boss_fight_tally_fighters(moby);
    }

    switch (moby->state) {
    case 1:
        if (pvars->cuboid_index == -1) {
            break;
        }
        if (!point_in_cuboid(hero_position, pvars->cuboid_index, 0)) {
            break;
        }
        if ((sound_stream_state.queued_track != -1 ? sound_stream_state.queued_track : sound_stream_state.channels[0].track) != pvars->track_D8) {
            music_request_track(pvars->track_D8, -1);
        }
        hero_health[0] = hero_max_health[0];
        if (story_flags[0xD5] & 1) {
            items_refill_ammo();
        }
        if (pvars->unk_58 != -1) {
            for (member_ref = level_moby_groups[pvars->unk_58];
                 (pvars->unk_58 & 0xFF) != 0xFF && pvars->unk_58 <= moby_group_last_index && member_ref != 0 &&
                 ((s16)member_ref[-1] >= 0 || member_ref == level_moby_groups[pvars->unk_58]);) {
                member = (struct Moby *)(level_moby_array_base + ((*member_ref++ & 0x7FFF) << 8));
                if (member == 0) {
                    break;
                }
                member->mode_flags |= 2;
            }
            {
            u16 *q;
            struct BossFightControllerRecord *e;
            q = level_moby_groups[pvars->idx];
            while ((pvars->idx & 0xFF) != 0xFF && pvars->idx <= moby_group_last_index && q != 0 &&
                   ((s16)q[-1] >= 0 || q == level_moby_groups[pvars->idx])) {
                e = (struct BossFightControllerRecord *)(level_moby_array_base + ((*q & 0x7FFF) << 8));
                if (e == 0) {
                    break;
                }
                e->moby = moby;
                q++;
            }
            }
            boss->parent = moby;
            {
            u16 *q;
            struct BossFightControllerRecord *e;
            q = level_moby_groups[pvars->unk_2C];
            while ((pvars->unk_2C & 0xFF) != 0xFF && pvars->unk_2C <= moby_group_last_index && q != 0 &&
                   ((s16)q[-1] >= 0 || q == level_moby_groups[pvars->unk_2C])) {
                e = (struct BossFightControllerRecord *)(level_moby_array_base + ((*q & 0x7FFF) << 8));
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
            pvars->timer_78 = 100;
            boss_funcs->unk_14(boss, pvars->percent_2);
        }
        if (timer_tick_short(&pvars->timer_78)) {
            boss_fight_boss_withdraw(moby);
            boss_fight_helpers_fill_spots(moby, pvars->wanted_0);
            boss_fight_helpers_recall(moby, pvars->wanted_1);
            boss_fight_helpers_deploy_floor(moby);
            boss_fight_helpers_order_attacks(moby);
            if (boss_fight_helpers_cleared(moby)) {
                moby_set_state((s32)moby, 3, -1);
            }
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            boss_fight_machines_produce(moby);
            pvars->timer_78 = (f32)rand_int(0x2D, 0x37) * 50.0f;
            boss_funcs->unk_14(boss, pvars->percent_2);
        }
        if (boss_funcs->unk_30(boss)) {
            pvars->counter2 = 0;
            boss_fight_boss_move_next_spot(moby);
        } else if (boss_funcs->unk_40(boss)) {
            if (pvars->counter2 < pvars->unk_03) {
                pvars->counter2++;
                boss_funcs->unk_00(boss, 1);
            } else if (pvars->counter2 % 2) {
                pvars->counter2++;
                boss_funcs->unk_04(boss);
            } else {
                boss_fight_boss_withdraw(moby);
            }
        }
        if (!obani_boss_is_hit_reacting(boss)) {
            if (timer_tick_short(&pvars->timer_78) || boss_fight_health_below_percent(moby, &pvars->percent_2) ||
                ((s32 (*)(void *))obani_boss_target_is_boss_class)(moby)) {
                moby_set_state((s32)moby, 4, -1);
            }
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            pvars->unk_7D = 0;
            boss_fight_machines_produce(moby);
            boss_funcs->unk_14(boss, pvars->percent_A);
        }
        boss_fight_boss_withdraw(moby);
        boss_fight_helpers_fill_spots(moby, pvars->wanted_8);
        boss_fight_helpers_recall(moby, pvars->wanted_9);
        boss_fight_helpers_deploy_floor(moby);
        boss_fight_helpers_order_attacks(moby);
        if (boss_fight_helpers_cleared(moby)) {
            moby_set_state((s32)moby, 5, -1);
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            boss_fight_machines_produce(moby);
            pvars->timer_78 = (f32)rand_int(0x2D, 0x37) * 50.0f;
            moby->class_byte = 1;
            boss_funcs->unk_14(boss, pvars->percent_A);
        }
        if (moby_state_entered(moby)) {
            pvars->timer_78 = rand_int(0x2D, 0x37);
        }
        if (boss_funcs->unk_30(boss)) {
            pvars->counter2 = 0;
            boss_fight_boss_move_next_spot(moby);
        } else if (boss_funcs->unk_40(boss)) {
            count = boss_fight_count_for_substate(moby, &pvars->percent_A);
            if (pvars->counter2 < count) {
                pvars->counter2++;
                boss_funcs->unk_00(boss, moby->class_byte);
            } else if (pvars->counter2 % 2) {
                pvars->counter2++;
                boss_funcs->unk_04(boss);
            } else {
                moby->class_byte++;
                if (moby->class_byte >= 3) {
                    moby->class_byte = 1;
                }
                boss_fight_boss_withdraw(moby);
            }
        }
        if (timer_tick_short(&pvars->timer_78) || ((s32 (*)(void *))obani_boss_target_is_boss_class)(moby)) {
            moby_set_state((s32)moby, 6, -1);
        }
        if (!obani_boss_is_hit_reacting(boss) && boss_fight_health_below_percent(moby, &pvars->percent_A)) {
            moby_set_state((s32)moby, 7, -1);
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            pvars->unk_7D = 0;
            boss_fight_machines_produce(moby);
        }
        boss_fight_helpers_fill_spots(moby, pvars->wanted_10);
        boss_fight_helpers_recall(moby, pvars->wanted_11);
        boss_fight_helpers_deploy_floor(moby);
        boss_fight_helpers_order_attacks(moby);
        if (!obani_boss_is_hit_reacting(boss) && boss_fight_health_below_percent(moby, &pvars->percent_A)) {
            if (boss_fight_helpers_cleared(moby)) {
                moby_set_state((s32)moby, 7, -1);
            } else {
                boss_fight_boss_withdraw(moby);
            }
            break;
        }
        if (pvars->unk_7A == 0 || boss_funcs->unk_1C(boss) == 2) {
            if (boss_funcs->unk_30(boss)) {
                pvars->counter = 0;
                boss_fight_boss_move_next_spot(moby);
            } else if (boss_funcs->unk_40(boss)) {
                boss_funcs->unk_04(boss);
            }
        } else {
            boss_fight_boss_withdraw(moby);
        }
        if (boss_fight_helpers_cleared(moby)) {
            moby_set_state((s32)moby, 5, -1);
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            boss_fight_machines_produce(moby);
            moby->class_byte = 0;
            pvars->counter = 0;
            boss_funcs->unk_14(boss, pvars->counts);
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        count = boss_funcs->unk_1C(boss);
        if (count == 0) {
            pvars->counter2 = 0;
            pvars->unk_7F = 0;
            boss_fight_boss_place_opposite_hero(moby);
            break;
        }
        if (count == 2) {
            boss_fight_boss_withdraw(moby);
            break;
        }
        if (boss_funcs->unk_40(boss)) {
            count = boss_fight_count_for_substate(moby, &pvars->counts);
            if (pvars->counter2 < count) {
                pvars->counter2 += boss_funcs->unk_00(boss, moby->class_byte);
            } else if (pvars->unk_7F == 0) {
                pvars->unk_7F = boss_funcs->unk_00(boss, 3);
            } else {
                if (((s32 (*)(void *))obani_boss_target_is_boss_class)(moby)) {
                    boss_funcs->unk_04(boss);
                }
                moby->class_byte++;
                if (pvars->counter < moby->class_byte) {
                    moby->class_byte = 0;
                }
                pvars->counter++;
                if (pvars->counter >= 3) {
                    pvars->counter = 0;
                }
                boss_fight_boss_withdraw(moby);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            pvars->timer_78 = 50;
            moby->class_byte = 0;
        }
        if (moby->class_byte == 0) {
            if (timer_tick_short(&pvars->timer_78) && moby->behavior == 0 &&
                hero.health > 0 && hero.state != 0x79) {
                moby->class_byte = 1;
                hero.invulnerable_frames = 150;
                moby_set_triggered(level_moby_array_base + (pvars->moby_index2 << 8), 1);
                stream_stop_all();
            }
        } else if (D_L21_001D6694 != 2 && D_L21_001D6690 != 2 && !game_mode_in_cutscene()) {
            if (pvars->unk_58 != -1) {
                for (member_ref = level_moby_groups[pvars->unk_58];
                     (pvars->unk_58 & 0xFF) != 0xFF && pvars->unk_58 <= moby_group_last_index && member_ref != 0 &&
                     ((s16)member_ref[-1] >= 0 || member_ref == level_moby_groups[pvars->unk_58]);) {
                    member = (struct Moby *)(level_moby_array_base + ((*member_ref++ & 0x7FFF) << 8));
                    if (member == 0) {
                        break;
                    }
                    member->mode_flags &= ~2;
                }
            }
            count = 1;
            do {
                story_flags[0x2D] = count;
            } while (0);
            objectives_refresh_all();
            if ((sound_stream_state.queued_track != -1 ? sound_stream_state.queued_track : sound_stream_state.channels[0].track) != pvars->track_D4) {
                music_request_track(pvars->track_D4, -1);
            }
        }
        break;
    }

    switch (moby->behavior) {
    case 1:
        if (moby_substate_entered(moby)) {
            pvars->timer_1A = 250;
        } else if (timer_tick_short(&pvars->timer_1A)) {
            moby_set_substate(moby, 0);
        }
        if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
            stream_voice_request(pvars->unk_CC + 2000, (s32)boss);
        }
        if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 7000) {
            stream_voice_play_preloaded();
            moby_set_substate(moby, 2);
        }
        break;
    case 2:
        if (moby_substate_entered(moby)) {
            pvars->timer_1A = 500;
        }
        if ((sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) ||
            timer_tick_short(&pvars->timer_1A)) {
            moby_set_substate(moby, 0);
        }
        break;
    }

    carrier_glows_draw(moby);
    if (D_L21_001E0654 == 0) {
        D_L21_001E0654 = 1;
        D_L21_001E0650 = D_L21_001DE9B0;
    }
    if (pvars->cuboid_index2 == -1 || !point_in_cuboid(hero_position, pvars->cuboid_index2, 0)) {
        f = D_L21_001E0650;
    } else {
        f = 1000.0f;
    }
    D_L21_001DE9B0 = f;
}
/* localdecomp:end func_L21_00336EF0 */
