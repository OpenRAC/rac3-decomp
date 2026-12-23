#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003241A0 (src/levels/shared/L01_003241A0.c). */
#include "common.h"

/* localdecomp:start func_L01_00323C98 */
#include "vu0.h"

typedef struct { u8 p0[0x68]; s32 *p68; } MissionMoby;
typedef struct {
    u8 p0[8];
    MissionMoby *f8;
    u8 pC[4];
    s32 f10;
    s32 f14;
    s32 f18;
    u8 p1C[0x28 - 0x1C];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 p34[8];
    s32 f3C;
    s32 f40;
    s32 f44;
    u8 p48[0x54 - 0x48];
    s32 f54;
    u8 p58[0x64 - 0x58];
    s32 f64;
    s32 f68;
} MissionControllerVars;
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *, void *);
    void (*f8)(void *, void *);
    void (*fC)(void *, void *);
    void (*f10)(void *, s32);
    u8 p14[0x30 - 0x14];
    void (*f30)(void *);
    s32 (*f34)(void *);
    void (*f38)(void *, void *, f32);
    u8 p3C[0x50 - 0x3C];
    s32 (*f50)(void);
    s32 (*f54)(void *);
    void (*f58)(void *);
} MissionLinkedVtable;
typedef struct {
    u8 p0[0x20];
    s32 (*f20)(void);
} Iface2_3241A0;

extern s32 level_current_us;
extern u8 story_flags_us[];
extern u8 progress_flags_us[];
extern u8 hero_position_us[];
extern u8 hero_us[];
extern u8 *moby_array_base_veldin_us;
extern u8 *level_cuboids_l01_us;
extern f32 screen_fade_level_us __attribute__((section(".sdata")));
extern s32 D_L01_001DFBC0_00323C98;
extern s32 game_mode_current_us;
extern s32 game_mode_previous_l01_us;
extern s32 game_mode_requested_us;
extern u8 D_L01_001DFF00_00323C98[8];
extern s32 message_slots_us[];

void mission_controller_update(u8 *m) {
    extern void mission_controller_init(u8 *, u8 *);
    extern s32 class_vtable_get(s32, s32, s32);
    extern Iface2_3241A0 *class_vtable_get_kind0(s32, s32);
    extern void mission_level_story_flag_set(void);
    extern s32 game_mode_in_cutscene(void);
    extern void ship_sequence_skip(void);
    extern void hero_teleport(void *, void *, s32, s32);
    extern s32 mission_select_by_id(void *, void *, s32);
    extern void moby_set_state(void *, s32, s32);
    extern s32 mission_hero_can_start(void *, void *);
    extern s32 mission_request_consume(void *, void *);
    extern s32 mission_has_completion(void *);
    extern s32 mission_is_completed(void *);
    extern void mission_linked_value_set(s32, s32);
    extern void func_L01_00327228(s32);
    extern s32 moby_is_triggered(void *);
    extern s32 func_0037E0F0(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern s32 func_L01_004FC518_00323C98(s32, s32);
    extern void items_refill_ammo(void);
    extern void func_00388398(s32 *);
    extern void func_00388830(void *, void *, f32);
    extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
    extern void func_0039FF28(s32, s32, s32);
    extern void func_0039BEC0(s32, s32, s32, s32, s32);
    extern void camera_scripted_set_position(s32, void *);
    extern void camera_end_current(s32, s32);
    extern void checkpoint_reached(void *, void *, void *);
    extern void mission_hud_elements_create(void *, void *);
    extern s32 challenge_terminal_is_finished(s32);
    extern void mission_end(void *, void *, void *, void *);
    extern void mission_challenge_start(void *, void *);
    extern void mission_hud_update(void *, void *);
    extern void mission_camera_update(void *, void *);
    extern void mission_voice_queue_update(void *, void *);
    extern void mission_select_unfinished(void *, void *);
    extern s32 hero_move_to_status(void);
    extern void frame_draw_callback_add(void *, void *);
    extern void mission_controller_draw(void);
    MissionControllerVars *v = *(MissionControllerVars **)(m + 0x68);
    u8 *obj;
    MissionLinkedVtable *vt;
    vu0_v4 a, b, pos, c;
    s32 idx;

    if (m[0x20] == 0) {
        mission_controller_init(m, (u8 *)v);
        return;
    }
    idx = v->f14;
    if (idx != -1) {
        obj = moby_array_base_veldin_us + (idx << 8);
        vt = (MissionLinkedVtable *)class_vtable_get(0x1ADD, 0, 0x68);
    } else {
        obj = 0;
        vt = 0;
    }
    switch (m[0x20]) {
    case 1: {
        f32 s;
        s32 f;
        if (level_current_us == 12 && story_flags_us[0xCF] == 0) {
            u8 hi = 0x64;
            u8 lo = 0x60;
            story_flags_us[0x71] = lo;
            story_flags_us[0x72] = hi;
            mission_level_story_flag_set();
        }
        if ((story_flags_us[0x71] != 0 || story_flags_us[0x72] != 0) && game_mode_in_cutscene() == 0) {
            s32 t = (story_flags_us[0x71] << 8) + story_flags_us[0x72];
            s32 k = (t >> 11) & 0x1F;
            s = 2.0f;
            screen_fade_level_us = s;
            if (D_L01_001DFBC0_00323C98 < 3) {
                if (k == level_current_us) {
                    ship_sequence_skip();
                    break;
                }
                story_flags_us[0x71] = 0;
                story_flags_us[0x72] = 0;
            } else {
                if (k == level_current_us) {
                    t &= 0x7FF;
                    if (t == 0x7FF) {
                        u8 *p;
                        ship_sequence_skip();
                        p = level_cuboids_l01_us + (v->f28 << 7);
                        hero_teleport(p + 0x30, p + 0x70, 0x74, 1);
                    } else if (mission_select_by_id(m, v, t) != 0) {
                        if (obj != 0) v->f54 = 1;
                        moby_set_state(m, 6, -1);
                        screen_fade_level_us = s;
                    }
                }
                story_flags_us[0x71] = 0;
                story_flags_us[0x72] = 0;
                if (m[0x20] != 1) {
                    mission_level_story_flag_set();
                    break;
                }
            }
        }
        if (mission_hero_can_start(m, v) != 0) {
            mission_level_story_flag_set();
            if ((story_flags_us[0xE5] != 0 || story_flags_us[0xE6] != 0) && mission_request_consume(m, v) != 0) break;
            f = 1;
            if (v->f40 != 0 && v->f8 != 0) {
                if (mission_has_completion(v->f8) != 0) {
                    if (mission_is_completed(v->f8) != 0) f = 0;
                }
                if (f != 0) screen_fade_level_us = 2.0f;
            }
            if (f != 0) {
                if (obj != 0) {
                    if (v->f40 != 0) {
                        s32 r = vt->f50();
                        if (r == v->f18) {
                            mission_linked_value_set(r, 0);
                            func_L01_00327228(0);
                        }
                    } else if (vt->f50() >= 0 && vt->f54(obj) == 0) {
                        s32 r = vt->f50();
                        mission_linked_value_set(r, 0);
                        func_L01_00327228(0);
                        if (vt->f50() != v->f18) vt->f58(obj);
                    } else {
                        Iface2_3241A0 *o2 = class_vtable_get_kind0(0x19E1, 0x6C);
                        if (o2->f20() != v->f18) {
                            mission_linked_value_set(v->f18, 0);
                            func_L01_00327228(0);
                        }
                    }
                }
                v->f54 = 1;
                moby_set_state(m, 3, -1);
                break;
            }
        }
        if (v->f54 == 0 && ((obj != 0 && moby_is_triggered(obj) != 0) || (v->f10 != -1 && func_0037E0F0(hero_position_us, v->f10, 0) != 0))) {
            if (obj != 0) v->f54 = 1;
            mission_level_story_flag_set();
            moby_set_state(m, 2, -1);
        } else {
            if (obj != 0) {
                if (moby_is_triggered(obj) == 0) v->f54 = 0;
            }
            break;
        }
    }
    case 2:
        if (moby_state_entered(m) != 0) {
            v->f3C = 30;
            func_L01_004FC518_00323C98(0x74, 1);
            items_refill_ammo();
        }
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) == 0) {
            screen_fade_level_us = (1.0f - (f32)v->f3C / 30.0f) * 1.1f;
            break;
        }
        screen_fade_level_us = 2.0f;
        moby_set_state(m, 3, -1);
    case 3: {
        f32 s;
        if (v->f40 != 0) {
            mission_select_unfinished(m, v);
            moby_set_state(m, 6, -1);
            screen_fade_level_us = 2.0f;
            break;
        }
        if (obj != 0 && v->f2C == -1) {
            vt->f4(obj, &b);
            vt->f8(obj, &c);
            vt->fC(obj, &a);
            s = 5.0f;
        } else {
            u8 *p = level_cuboids_l01_us + (v->f2C << 7);
            s = 5.0f;
            *(vu0_q *)&c = *(vu0_q *)(p + 0x70);
            *(vu0_q *)&b = *(vu0_q *)(p + 0);
            *(vu0_q *)&a = *(vu0_q *)(p + 0x30);
            if (obj != 0) s = 1.13f;
        }
        if (moby_state_entered(m) != 0) {
            if (v->f40 == 0) {
                if (obj != 0 && v->f2C == -1) {
                    vt->f0(obj);
                } else {
                    u8 *p = level_cuboids_l01_us + (v->f28 << 7);
                    if (obj != 0) hero_teleport(p + 0x30, p + 0x70, 0x31, 1);
                    else hero_teleport(p + 0x30, p + 0x70, 0x74, 1);
                }
                func_00388830(&pos, &b, -s);
                vec_add_ab(&pos, &pos, &a);
                camera_scripted_set(0, &pos, &c, 1, 0, 0);
                func_0039FF28(0x12, 0, 0);
            }
            v->f3C = 30;
        }
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            screen_fade_level_us = 0;
            if (message_slots_us[0] != 0xF) moby_set_state(m, 4, -1);
            qzero(&pos);
        } else {
            f32 t = (f32)v->f3C / 30.0f * 1.1f;
            screen_fade_level_us = t;
            if (1.0f < t) screen_fade_level_us = 1.0f;
            func_00388830(&pos, &b, -s * screen_fade_level_us * screen_fade_level_us);
        }
        vec_add_ab(&pos, &pos, &a);
        camera_scripted_set_position(0, &pos);
        break;
    }
    case 4:
        if (moby_state_entered(m) != 0) {
            if (v->f8 == 0) mission_select_unfinished(m, v);
            v->f3C = 0;
            v->f44 = 6;
            func_0039BEC0(3, 1, 0xE, 0, 0);
        }
        if (v->f8 == 0) mission_select_unfinished(m, v);
        v->f3C = 0;
        v->f44 = 6;
        if (game_mode_current_us == 5) break;
        if (game_mode_previous_l01_us == 5) break;
        if (game_mode_requested_us == 5) break;
        func_0039BEC0(3, 1, 0xE, 0, 0);
        break;
    case 5: {
        f32 s;
        if (obj != 0 && v->f2C == -1) {
            vt->f4(obj, &b);
            vt->f8(obj, &c);
            vt->fC(obj, &a);
            s = 5.0f;
        } else {
            u8 *p = level_cuboids_l01_us + (v->f2C << 7);
            s = 5.0f;
            *(vu0_q *)&c = *(vu0_q *)(p + 0x70);
            *(vu0_q *)&b = *(vu0_q *)(p + 0);
            *(vu0_q *)&a = *(vu0_q *)(p + 0x30);
            if (obj != 0) s = 1.13f;
        }
        s *= 0.6666667f;
        if (moby_state_entered(m) != 0) {
            if (obj != 0 && moby_is_triggered(obj) != 0) vt->f30(obj);
            v->f3C = 20;
        }
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            screen_fade_level_us = 2.0f;
            moby_set_state(m, 6, -1);
            break;
        } else {
            f32 t = (1.0f - (f32)v->f3C / 20.0f) * 1.1f;
            screen_fade_level_us = t;
            if (1.0f < t) screen_fade_level_us = 1.0f;
            func_00388830(&pos, &b, -s * screen_fade_level_us * screen_fade_level_us);
        }
        vec_add_ab(&pos, &pos, &a);
        camera_scripted_set_position(0, &pos);
        break;
    }
    case 6:
        if (moby_state_entered(m) != 0) {
            s32 a1 = v->f64;
            if (a1 != 0 && v->f68 != -1 && a1 != *v->f8->p68) {
                progress_flags_us[v->f68 + (level_current_us << 4)] &= 0x7F;
                D_L01_001DFF00_00323C98[v->f68] &= 0x7F;
            }
        }
        camera_end_current(0, 2);
        checkpoint_reached(m, v, v->f8);
        mission_hud_elements_create(m, v);
        moby_set_state(m, 7, -1);
        break;
    case 7:
        if (challenge_terminal_is_finished(v->f30) != 0) {
            mission_end(m, v, obj, vt);
            break;
        }
        mission_challenge_start(m, v);
        mission_hud_update(m, v);
        if (obj == 0 || vt->f34(obj) == 0) mission_camera_update(m, v);
        mission_voice_queue_update(m, v);
        break;
    case 8:
        if (moby_state_entered(m) != 0) v->f3C = 20;
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            screen_fade_level_us = 2.0f;
            moby_set_state(m, 9, -1);
            break;
        }
        screen_fade_level_us = (1.0f - (f32)v->f3C / 20.0f) * 1.1f;
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            if (obj != 0) {
                vt->f10(obj, 0);
                vt->f38(obj, hero_us, -100.0f);
            }
            v->f3C = 30;
        }
        if (hero_move_to_status() == 0) vt->f38(obj, 0, -100.0f);
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            screen_fade_level_us = 0;
            moby_set_state(m, 10, -1);
            break;
        }
        screen_fade_level_us = (f32)v->f3C / 30.0f * 1.1f;
        break;
    case 10:
        if (moby_state_entered(m) != 0) v->f3C = 10;
        if (hero_move_to_status() == 0) vt->f38(obj, 0, -100.0f);
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            vt->f38(obj, hero_us, -8.0f);
            moby_set_state(m, 1, -1);
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) v->f3C = 0;
        if (game_mode_in_cutscene() != 0) goto clr;
        v->f3C++;
        if (v->f3C >= 2) {
            moby_set_state(m, 1, -1);
        } else {
            screen_fade_level_us = 2.0f;
        }
        break;
    default:
        break;
    clr:
        v->f3C = 0;
        break;
    }
    frame_draw_callback_add(mission_controller_draw, m);
}
/* localdecomp:end func_L01_00323C98 */
