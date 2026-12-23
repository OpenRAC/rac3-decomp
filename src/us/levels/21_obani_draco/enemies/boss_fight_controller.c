#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L21_00336EF0 (src/levels/21_obani_draco/L21_00336EF0.c): 60 Hz timers (120, 60.0f, 60, 180, 300, 600) */
/* localdecomp:start func_L21_00336538 */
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
extern s32 func_L21_00338380(void);
extern s32 func_L21_003383A8_00336538(void *arg0, u8 *arg1);
extern void boss_fight_machines_produce(void *arg0);
extern s32 obani_boss_is_defeated(void *arg0);
extern s32 obani_boss_is_hit_reacting(void *arg0);
extern void func_L01_003AF748(void *);
extern s32 func_003883C8(void *);
extern void func_00399F90(void);
extern BossFightMethods *class_vtable_get(s32, s32, s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
void moby_set_state(s32, s32, s32);
extern void moby_set_substate(u8 *a, u8 v);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_set_triggered(u8 *, s32);
extern void items_refill_ammo(void);
extern void func_0039C710(void);
extern void music_request_track(s32, s32);
extern void func_0039CBA0(void);
extern void func_0039DAE0(s32, s32);
extern s32 game_mode_in_cutscene(void);

extern u8 *const level_moby_array_base_l21_us;
__asm__(".extern D_L21_001DEE1C, 16");
extern const s32 moby_group_last_index_l21_us;
extern u16 *level_moby_groups_l21_us[];
extern u8 hero_position_us[];
extern BossFightStreamView sound_stream_state_us;
extern s32 hero_max_health_us[];
extern s32 hero_health_us[];
extern u8 story_flags_us[];
typedef struct {
    u8 pad0[0x1DC];
    s16 f1DC;
    u8 pad1DE[0x25C4 - 0x1DE];
    s32 f25C4;
    u8 pad25C8[0x2850 - 0x25C8];
    s32 f2850;
} BossFightHeroView;
extern BossFightHeroView hero_us;
extern s32 D_L21_001D6694;
extern s32 D_L21_001D6690;
extern s32 D_L21_001E06D4;
__asm__(".extern D_L21_001E06D4, 4");
extern f32 D_L21_001E06D0;
__asm__(".extern D_L21_001E06D0, 4");
extern f32 D_L21_001DEA30;

void boss_fight_controller_us(u8 *arg0) {
    BossFightVars *v;
    BossFightMethods *fn;
    u8 *base;
    u8 *m;
    u16 *p;
    s32 n;
    f32 f;

    if (boss_fight_first_frame_init(arg0)) {
        return;
    }
    v = *(BossFightVars **)(arg0 + 0x68);
    base = 0;
    fn = 0;
    if (arg0[0x20] != 8) {
        base = level_moby_array_base_l21_us + (v->f24 << 8);
        fn = class_vtable_get(0x1BC5, 0, 0x44);
        if (base == 0) {
            return;
        }
        if (fn == 0) {
            return;
        }
        boss_fight_tally_fighters(arg0);
    }

    switch (arg0[0x20]) {
    case 1:
        if (v->f20 == -1) {
            break;
        }
        if (!func_0037E0F0(hero_position_us, v->f20, 0)) {
            break;
        }
        if ((sound_stream_state_us.f3C != -1 ? sound_stream_state_us.f3C : sound_stream_state_us.f48) != v->fD8) {
            music_request_track(v->fD8, -1);
        }
        hero_health_us[0] = hero_max_health_us[0];
        if (story_flags_us[0xD5] & 1) {
            items_refill_ammo();
        }
        if (v->f58 != -1) {
            for (p = level_moby_groups_l21_us[v->f58];
                 (v->f58 & 0xFF) != 0xFF && v->f58 <= moby_group_last_index_l21_us && p != 0 &&
                 ((s16)p[-1] >= 0 || p == level_moby_groups_l21_us[v->f58]);) {
                m = level_moby_array_base_l21_us + ((*p++ & 0x7FFF) << 8);
                if (m == 0) {
                    break;
                }
                *(u16 *)(m + 0x34) |= 2;
            }
            {
            u16 *q;
            u8 *e;
            q = level_moby_groups_l21_us[v->f28];
            while ((v->f28 & 0xFF) != 0xFF && v->f28 <= moby_group_last_index_l21_us && q != 0 &&
                   ((s16)q[-1] >= 0 || q == level_moby_groups_l21_us[v->f28])) {
                e = level_moby_array_base_l21_us + ((*q & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                *(u8 **)(e + 0xB8) = arg0;
                q++;
            }
            }
            *(u8 **)(base + 0xB8) = arg0;
            {
            u16 *q;
            u8 *e;
            q = level_moby_groups_l21_us[v->f2C];
            while ((v->f2C & 0xFF) != 0xFF && v->f2C <= moby_group_last_index_l21_us && q != 0 &&
                   ((s16)q[-1] >= 0 || q == level_moby_groups_l21_us[v->f2C])) {
                e = level_moby_array_base_l21_us + ((*q & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                *(s32 *)(*(u8 **)(e + 0x68) + 0x58) = 1;
                q++;
            }
            }
        }
        moby_set_state((s32)arg0, 2, -1);
        break;
    case 2:
        if (moby_state_entered(arg0)) {
            boss_fight_machines_produce(arg0);
            v->f78 = 120;
            fn->f14(base, v->f2);
        }
        if (func_003883C8(&v->f78)) {
            boss_fight_boss_withdraw(arg0);
            boss_fight_helpers_fill_spots(arg0, v->f0);
            boss_fight_helpers_recall(arg0, v->f1);
            boss_fight_helpers_deploy_floor(arg0);
            boss_fight_helpers_order_attacks(arg0);
            if (boss_fight_helpers_cleared(arg0)) {
                moby_set_state((s32)arg0, 3, -1);
            }
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)arg0, 8, -1);
        }
        break;
    case 3:
        if (moby_state_entered(arg0)) {
            boss_fight_machines_produce(arg0);
            v->f78 = (f32)func_0037E208(0x2D, 0x37) * 60.0f;
            fn->f14(base, v->f2);
        }
        if (fn->f30(base)) {
            v->f19 = 0;
            boss_fight_boss_move_next_spot(arg0);
        } else if (fn->f40(base)) {
            if (v->f19 < v->f3) {
                v->f19++;
                fn->f0(base, 1);
            } else if (v->f19 % 2) {
                v->f19++;
                fn->f4(base);
            } else {
                boss_fight_boss_withdraw(arg0);
            }
        }
        if (!obani_boss_is_hit_reacting(base)) {
            if (func_003883C8(&v->f78) || boss_fight_health_below_percent(arg0, &v->f2) ||
                ((s32 (*)(void *))func_L21_00338380)(arg0)) {
                moby_set_state((s32)arg0, 4, -1);
            }
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)arg0, 8, -1);
        }
        break;
    case 4:
        if (moby_state_entered(arg0)) {
            v->f7D = 0;
            boss_fight_machines_produce(arg0);
            fn->f14(base, v->fA);
        }
        boss_fight_boss_withdraw(arg0);
        boss_fight_helpers_fill_spots(arg0, v->f8);
        boss_fight_helpers_recall(arg0, v->f9);
        boss_fight_helpers_deploy_floor(arg0);
        boss_fight_helpers_order_attacks(arg0);
        if (boss_fight_helpers_cleared(arg0)) {
            moby_set_state((s32)arg0, 5, -1);
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)arg0, 8, -1);
        }
        break;
    case 5:
        if (moby_state_entered(arg0)) {
            boss_fight_machines_produce(arg0);
            v->f78 = (f32)func_0037E208(0x2D, 0x37) * 60.0f;
            arg0[0xBC] = 1;
            fn->f14(base, v->fA);
        }
        if (moby_state_entered(arg0)) {
            v->f78 = func_0037E208(0x2D, 0x37);
        }
        if (fn->f30(base)) {
            v->f19 = 0;
            boss_fight_boss_move_next_spot(arg0);
        } else if (fn->f40(base)) {
            n = func_L21_003383A8_00336538(arg0, &v->fA);
            if (v->f19 < n) {
                v->f19++;
                fn->f0(base, arg0[0xBC]);
            } else if (v->f19 % 2) {
                v->f19++;
                fn->f4(base);
            } else {
                arg0[0xBC]++;
                if (arg0[0xBC] >= 3) {
                    arg0[0xBC] = 1;
                }
                boss_fight_boss_withdraw(arg0);
            }
        }
        if (func_003883C8(&v->f78) || ((s32 (*)(void *))func_L21_00338380)(arg0)) {
            moby_set_state((s32)arg0, 6, -1);
        }
        if (!obani_boss_is_hit_reacting(base) && boss_fight_health_below_percent(arg0, &v->fA)) {
            moby_set_state((s32)arg0, 7, -1);
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)arg0, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(arg0)) {
            v->f7D = 0;
            boss_fight_machines_produce(arg0);
        }
        boss_fight_helpers_fill_spots(arg0, v->f10);
        boss_fight_helpers_recall(arg0, v->f11);
        boss_fight_helpers_deploy_floor(arg0);
        boss_fight_helpers_order_attacks(arg0);
        if (!obani_boss_is_hit_reacting(base) && boss_fight_health_below_percent(arg0, &v->fA)) {
            if (boss_fight_helpers_cleared(arg0)) {
                moby_set_state((s32)arg0, 7, -1);
            } else {
                boss_fight_boss_withdraw(arg0);
            }
            break;
        }
        if (v->f7A == 0 || fn->f1C(base) == 2) {
            if (fn->f30(base)) {
                v->f18 = 0;
                boss_fight_boss_move_next_spot(arg0);
            } else if (fn->f40(base)) {
                fn->f4(base);
            }
        } else {
            boss_fight_boss_withdraw(arg0);
        }
        if (boss_fight_helpers_cleared(arg0)) {
            moby_set_state((s32)arg0, 5, -1);
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)arg0, 8, -1);
        }
        break;
    case 7:
        if (moby_state_entered(arg0)) {
            boss_fight_machines_produce(arg0);
            arg0[0xBC] = 0;
            v->f18 = 0;
            fn->f14(base, v->f12);
        }
        if (obani_boss_is_defeated(base)) {
            moby_set_state((s32)arg0, 8, -1);
        }
        n = fn->f1C(base);
        if (n == 0) {
            v->f19 = 0;
            v->f7F = 0;
            boss_fight_boss_place_opposite_hero(arg0);
            break;
        }
        if (n == 2) {
            boss_fight_boss_withdraw(arg0);
            break;
        }
        if (fn->f40(base)) {
            n = func_L21_003383A8_00336538(arg0, &v->f12);
            if (v->f19 < n) {
                v->f19 += fn->f0(base, arg0[0xBC]);
            } else if (v->f7F == 0) {
                v->f7F = fn->f0(base, 3);
            } else {
                if (((s32 (*)(void *))func_L21_00338380)(arg0)) {
                    fn->f4(base);
                }
                arg0[0xBC]++;
                if (v->f18 < arg0[0xBC]) {
                    arg0[0xBC] = 0;
                }
                v->f18++;
                if (v->f18 >= 3) {
                    v->f18 = 0;
                }
                boss_fight_boss_withdraw(arg0);
            }
        }
        break;
    case 8:
        if (moby_state_entered(arg0)) {
            v->f78 = 60;
            arg0[0xBC] = 0;
        }
        if (arg0[0xBC] == 0) {
            if (func_003883C8(&v->f78) && arg0[0x95] == 0 &&
                hero_us.f2850 > 0 && hero_us.f25C4 != 0x79) {
                arg0[0xBC] = 1;
                hero_us.f1DC = 180;
                moby_set_triggered(level_moby_array_base_l21_us + (v->f5C << 8), 1);
                func_0039CBA0();
            }
        } else if (D_L21_001D6694 != 2 && D_L21_001D6690 != 2 && !game_mode_in_cutscene()) {
            if (v->f58 != -1) {
                for (p = level_moby_groups_l21_us[v->f58];
                     (v->f58 & 0xFF) != 0xFF && v->f58 <= moby_group_last_index_l21_us && p != 0 &&
                     ((s16)p[-1] >= 0 || p == level_moby_groups_l21_us[v->f58]);) {
                    m = level_moby_array_base_l21_us + ((*p++ & 0x7FFF) << 8);
                    if (m == 0) {
                        break;
                    }
                    *(u16 *)(m + 0x34) &= ~2;
                }
            }
            n = 1;
            do {
                story_flags_us[0x2D] = n;
            } while (0);
            func_00399F90();
            if ((sound_stream_state_us.f3C != -1 ? sound_stream_state_us.f3C : sound_stream_state_us.f48) != v->fD4) {
                music_request_track(v->fD4, -1);
            }
        }
        break;
    }

    switch (arg0[0x95]) {
    case 1:
        if (moby_substate_entered(arg0)) {
            v->f1A = 300;
        } else if (func_003883C8(&v->f1A)) {
            moby_set_substate(arg0, 0);
        }
        if (sound_stream_state_us.f6C == 0 && sound_stream_state_us.f24 == -1 && sound_stream_state_us.f94 == 0) {
            func_0039DAE0(v->fCC + 2000, (s32)base);
        }
        if (sound_stream_state_us.f76 == 0 && sound_stream_state_us.f9E == 3 && sound_stream_state_us.f98 < 7000) {
            func_0039C710();
            moby_set_substate(arg0, 2);
        }
        break;
    case 2:
        if (moby_substate_entered(arg0)) {
            v->f1A = 600;
        }
        if ((sound_stream_state_us.f6C == 0 && sound_stream_state_us.f24 == -1 && sound_stream_state_us.f94 == 0) ||
            func_003883C8(&v->f1A)) {
            moby_set_substate(arg0, 0);
        }
        break;
    }

    func_L01_003AF748(arg0);
    if (D_L21_001E06D4 == 0) {
        D_L21_001E06D4 = 1;
        D_L21_001E06D0 = D_L21_001DEA30;
    }
    if (v->fD0 == -1 || !func_0037E0F0(hero_position_us, v->fD0, 0)) {
        f = D_L21_001E06D0;
    } else {
        f = 1000.0f;
    }
    D_L21_001DEA30 = f;
}
/* localdecomp:end func_L21_00336538 */
