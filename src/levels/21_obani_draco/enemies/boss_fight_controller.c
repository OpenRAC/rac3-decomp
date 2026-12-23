#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_controller.h"

/* localdecomp:start func_L21_00336EF0 */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[4];
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[5];
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13[5];
    u8 f18;
    u8 f19;
    s16 f1A;
    u8 pad1C[4];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    u8 pad30[0x28];
    s32 f58;
    s32 f5C;
    u8 pad60[0x18];
    s16 f78;
    u8 f7A;
    u8 pad7B[2];
    u8 f7D;
    u8 pad7E;
    u8 f7F;
    u8 pad80[0x4C];
    s32 fCC;
    s32 fD0;
    s32 fD4;
    s32 fD8;
} BossFightVars;

typedef struct {
    s32 (*f0)(u8 *, s32);
    s32 (*f4)(u8 *);
    u8 pad8[0xC];
    void (*f14)(u8 *, s32);
    u8 pad18[4];
    s32 (*f1C)(u8 *);
    u8 pad20[0x10];
    s32 (*f30)(u8 *);
    u8 pad34[0xC];
    s32 (*f40)(u8 *);
} BossFightMethods;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x14];
    s16 f3C;
    u8 pad3E[0xA];
    s16 f48;
    u8 pad4A[0x22];
    s32 f6C;
    u8 pad70[6];
    s16 f76;
    u8 pad78[0x1C];
    s32 f94;
    s16 f98;
    u8 pad9A[4];
    s16 f9E;
} BossFightStreamView;

extern s32 boss_fight_first_frame_init(void *arg0);
extern void boss_fight_tally_fighters(void *arg0);
extern void boss_fight_boss_move_next_spot(void *arg0);
extern void boss_fight_boss_withdraw(void *arg0);
extern void boss_fight_boss_place_opposite_hero(void *arg0);
extern void boss_fight_helpers_fill_spots(void *arg0, s32 count);
extern void boss_fight_helpers_recall(void *arg0, s32 arg1);
extern void boss_fight_helpers_deploy_floor(void *arg0);
extern void boss_fight_helpers_order_attacks(u8 *arg0);
extern s32 boss_fight_helpers_cleared(void *arg0);
extern s32 boss_fight_health_below_percent(void *arg0, u8 *arg1);
extern s32 func_L21_00338D38(void);
extern s32 boss_fight_count_for_substate(void *arg0, u8 *arg1);
extern void boss_fight_machines_produce(void *arg0);
extern s32 obani_boss_is_defeated(void *arg0);
extern s32 obani_boss_is_hit_reacting(void *arg0);
extern void func_L01_003B0F18(void *);
extern s32 timer_tick_short(void *);
extern void objectives_refresh_all(void);
extern BossFightMethods *class_vtable_get(s32, s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_int(s32, s32);
void moby_set_state(s32, s32, s32);
extern void moby_set_substate(u8 *a, u8 v);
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
extern BossFightStreamView sound_stream_state;
extern s32 hero_max_health[];
extern s32 hero_health[];
extern u8 story_flags[];
typedef struct {
    u8 pad0[0x1DC];
    s16 f1DC;
    u8 pad1DE[0x25C4 - 0x1DE];
    s32 f25C4;
    u8 pad25C8[0x2850 - 0x25C8];
    s32 f2850;
} BossFightHeroView;
extern BossFightHeroView hero;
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
void boss_fight_controller(u8 *moby) {
    BossFightVars *pvars;
    BossFightMethods *boss_funcs;
    u8 *boss;
    u8 *member;
    u16 *member_ref;
    s32 count;
    f32 f;

    if (boss_fight_first_frame_init(moby)) {
        return;
    }
    pvars = *(BossFightVars **)(moby + 0x68);
    boss = 0;
    boss_funcs = 0;
    if (moby[0x20] != 8) {
        boss = level_moby_array_base + (pvars->f24 << 8);
        boss_funcs = class_vtable_get(0x1BC5, 0, 0x44);
        if (boss == 0) {
            return;
        }
        if (boss_funcs == 0) {
            return;
        }
        boss_fight_tally_fighters(moby);
    }

    switch (moby[0x20]) {
    case 1:
        if (pvars->f20 == -1) {
            break;
        }
        if (!point_in_cuboid(hero_position, pvars->f20, 0)) {
            break;
        }
        if ((sound_stream_state.f3C != -1 ? sound_stream_state.f3C : sound_stream_state.f48) != pvars->fD8) {
            music_request_track(pvars->fD8, -1);
        }
        hero_health[0] = hero_max_health[0];
        if (story_flags[0xD5] & 1) {
            items_refill_ammo();
        }
        if (pvars->f58 != -1) {
            for (member_ref = level_moby_groups[pvars->f58];
                 (pvars->f58 & 0xFF) != 0xFF && pvars->f58 <= moby_group_last_index && member_ref != 0 &&
                 ((s16)member_ref[-1] >= 0 || member_ref == level_moby_groups[pvars->f58]);) {
                member = level_moby_array_base + ((*member_ref++ & 0x7FFF) << 8);
                if (member == 0) {
                    break;
                }
                *(u16 *)(member + 0x34) |= 2;
            }
            {
            u16 *q;
            u8 *e;
            q = level_moby_groups[pvars->f28];
            while ((pvars->f28 & 0xFF) != 0xFF && pvars->f28 <= moby_group_last_index && q != 0 &&
                   ((s16)q[-1] >= 0 || q == level_moby_groups[pvars->f28])) {
                e = level_moby_array_base + ((*q & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                *(u8 **)(e + 0xB8) = moby;
                q++;
            }
            }
            *(u8 **)(boss + 0xB8) = moby;
            {
            u16 *q;
            u8 *e;
            q = level_moby_groups[pvars->f2C];
            while ((pvars->f2C & 0xFF) != 0xFF && pvars->f2C <= moby_group_last_index && q != 0 &&
                   ((s16)q[-1] >= 0 || q == level_moby_groups[pvars->f2C])) {
                e = level_moby_array_base + ((*q & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                *(s32 *)(*(u8 **)(e + 0x68) + 0x58) = 1;
                q++;
            }
            }
        }
        moby_set_state((s32)moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            boss_fight_machines_produce(moby);
            pvars->f78 = 100;
            boss_funcs->f14(boss, pvars->f2);
        }
        if (timer_tick_short(&pvars->f78)) {
            boss_fight_boss_withdraw(moby);
            boss_fight_helpers_fill_spots(moby, pvars->f0);
            boss_fight_helpers_recall(moby, pvars->f1);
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
            pvars->f78 = (f32)rand_int(0x2D, 0x37) * 50.0f;
            boss_funcs->f14(boss, pvars->f2);
        }
        if (boss_funcs->f30(boss)) {
            pvars->f19 = 0;
            boss_fight_boss_move_next_spot(moby);
        } else if (boss_funcs->f40(boss)) {
            if (pvars->f19 < pvars->f3) {
                pvars->f19++;
                boss_funcs->f0(boss, 1);
            } else if (pvars->f19 % 2) {
                pvars->f19++;
                boss_funcs->f4(boss);
            } else {
                boss_fight_boss_withdraw(moby);
            }
        }
        if (!obani_boss_is_hit_reacting(boss)) {
            if (timer_tick_short(&pvars->f78) || boss_fight_health_below_percent(moby, &pvars->f2) ||
                ((s32 (*)(void *))func_L21_00338D38)(moby)) {
                moby_set_state((s32)moby, 4, -1);
            }
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            pvars->f7D = 0;
            boss_fight_machines_produce(moby);
            boss_funcs->f14(boss, pvars->fA);
        }
        boss_fight_boss_withdraw(moby);
        boss_fight_helpers_fill_spots(moby, pvars->f8);
        boss_fight_helpers_recall(moby, pvars->f9);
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
            pvars->f78 = (f32)rand_int(0x2D, 0x37) * 50.0f;
            moby[0xBC] = 1;
            boss_funcs->f14(boss, pvars->fA);
        }
        if (moby_state_entered(moby)) {
            pvars->f78 = rand_int(0x2D, 0x37);
        }
        if (boss_funcs->f30(boss)) {
            pvars->f19 = 0;
            boss_fight_boss_move_next_spot(moby);
        } else if (boss_funcs->f40(boss)) {
            count = boss_fight_count_for_substate(moby, &pvars->fA);
            if (pvars->f19 < count) {
                pvars->f19++;
                boss_funcs->f0(boss, moby[0xBC]);
            } else if (pvars->f19 % 2) {
                pvars->f19++;
                boss_funcs->f4(boss);
            } else {
                moby[0xBC]++;
                if (moby[0xBC] >= 3) {
                    moby[0xBC] = 1;
                }
                boss_fight_boss_withdraw(moby);
            }
        }
        if (timer_tick_short(&pvars->f78) || ((s32 (*)(void *))func_L21_00338D38)(moby)) {
            moby_set_state((s32)moby, 6, -1);
        }
        if (!obani_boss_is_hit_reacting(boss) && boss_fight_health_below_percent(moby, &pvars->fA)) {
            moby_set_state((s32)moby, 7, -1);
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            pvars->f7D = 0;
            boss_fight_machines_produce(moby);
        }
        boss_fight_helpers_fill_spots(moby, pvars->f10);
        boss_fight_helpers_recall(moby, pvars->f11);
        boss_fight_helpers_deploy_floor(moby);
        boss_fight_helpers_order_attacks(moby);
        if (!obani_boss_is_hit_reacting(boss) && boss_fight_health_below_percent(moby, &pvars->fA)) {
            if (boss_fight_helpers_cleared(moby)) {
                moby_set_state((s32)moby, 7, -1);
            } else {
                boss_fight_boss_withdraw(moby);
            }
            break;
        }
        if (pvars->f7A == 0 || boss_funcs->f1C(boss) == 2) {
            if (boss_funcs->f30(boss)) {
                pvars->f18 = 0;
                boss_fight_boss_move_next_spot(moby);
            } else if (boss_funcs->f40(boss)) {
                boss_funcs->f4(boss);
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
            moby[0xBC] = 0;
            pvars->f18 = 0;
            boss_funcs->f14(boss, pvars->f12);
        }
        if (obani_boss_is_defeated(boss)) {
            moby_set_state((s32)moby, 8, -1);
        }
        count = boss_funcs->f1C(boss);
        if (count == 0) {
            pvars->f19 = 0;
            pvars->f7F = 0;
            boss_fight_boss_place_opposite_hero(moby);
            break;
        }
        if (count == 2) {
            boss_fight_boss_withdraw(moby);
            break;
        }
        if (boss_funcs->f40(boss)) {
            count = boss_fight_count_for_substate(moby, &pvars->f12);
            if (pvars->f19 < count) {
                pvars->f19 += boss_funcs->f0(boss, moby[0xBC]);
            } else if (pvars->f7F == 0) {
                pvars->f7F = boss_funcs->f0(boss, 3);
            } else {
                if (((s32 (*)(void *))func_L21_00338D38)(moby)) {
                    boss_funcs->f4(boss);
                }
                moby[0xBC]++;
                if (pvars->f18 < moby[0xBC]) {
                    moby[0xBC] = 0;
                }
                pvars->f18++;
                if (pvars->f18 >= 3) {
                    pvars->f18 = 0;
                }
                boss_fight_boss_withdraw(moby);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            pvars->f78 = 50;
            moby[0xBC] = 0;
        }
        if (moby[0xBC] == 0) {
            if (timer_tick_short(&pvars->f78) && moby[0x95] == 0 &&
                hero.f2850 > 0 && hero.f25C4 != 0x79) {
                moby[0xBC] = 1;
                hero.f1DC = 150;
                moby_set_triggered(level_moby_array_base + (pvars->f5C << 8), 1);
                stream_stop_all();
            }
        } else if (D_L21_001D6694 != 2 && D_L21_001D6690 != 2 && !game_mode_in_cutscene()) {
            if (pvars->f58 != -1) {
                for (member_ref = level_moby_groups[pvars->f58];
                     (pvars->f58 & 0xFF) != 0xFF && pvars->f58 <= moby_group_last_index && member_ref != 0 &&
                     ((s16)member_ref[-1] >= 0 || member_ref == level_moby_groups[pvars->f58]);) {
                    member = level_moby_array_base + ((*member_ref++ & 0x7FFF) << 8);
                    if (member == 0) {
                        break;
                    }
                    *(u16 *)(member + 0x34) &= ~2;
                }
            }
            count = 1;
            do {
                story_flags[0x2D] = count;
            } while (0);
            objectives_refresh_all();
            if ((sound_stream_state.f3C != -1 ? sound_stream_state.f3C : sound_stream_state.f48) != pvars->fD4) {
                music_request_track(pvars->fD4, -1);
            }
        }
        break;
    }

    switch (moby[0x95]) {
    case 1:
        if (moby_substate_entered(moby)) {
            pvars->f1A = 250;
        } else if (timer_tick_short(&pvars->f1A)) {
            moby_set_substate(moby, 0);
        }
        if (sound_stream_state.f6C == 0 && sound_stream_state.f24 == -1 && sound_stream_state.f94 == 0) {
            stream_voice_request(pvars->fCC + 2000, (s32)boss);
        }
        if (sound_stream_state.f76 == 0 && sound_stream_state.f9E == 3 && sound_stream_state.f98 < 7000) {
            stream_voice_play_preloaded();
            moby_set_substate(moby, 2);
        }
        break;
    case 2:
        if (moby_substate_entered(moby)) {
            pvars->f1A = 500;
        }
        if ((sound_stream_state.f6C == 0 && sound_stream_state.f24 == -1 && sound_stream_state.f94 == 0) ||
            timer_tick_short(&pvars->f1A)) {
            moby_set_substate(moby, 0);
        }
        break;
    }

    func_L01_003B0F18(moby);
    if (D_L21_001E0654 == 0) {
        D_L21_001E0654 = 1;
        D_L21_001E0650 = D_L21_001DE9B0;
    }
    if (pvars->fD0 == -1 || !point_in_cuboid(hero_position, pvars->fD0, 0)) {
        f = D_L21_001E0650;
    } else {
        f = 1000.0f;
    }
    D_L21_001DE9B0 = f;
}
/* localdecomp:end func_L21_00336EF0 */
