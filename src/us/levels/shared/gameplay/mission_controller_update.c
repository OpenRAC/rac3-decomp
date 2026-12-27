#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_00323C98 */
#include "vu0.h"


extern s32 level_current_us;
extern u8 story_flags_us[];
extern u8 progress_flags_us[];
extern u8 hero_position_us[];
extern struct Hero hero_us;
extern u8 *moby_array_base_veldin_us;
extern u8 *level_cuboids_l01_us;
extern f32 screen_fade_level_us __attribute__((section(".sdata")));
extern s32 D_L01_001DFBC0_00323C98;
extern s32 game_mode_current_us;
extern s32 game_mode_previous_l01_us;
extern s32 game_mode_requested_us;
extern u8 D_L01_001DFF00_00323C98[8];
extern s32 message_slots_us[];

/*
 * Update of what is probably the mission controller moby: a state machine (state byte) that waits
 * for the hero in its area, shows the mission menu with a scripted camera and a screen fade,
 * starts the chosen mission and handles it while it runs.
 */
void mission_controller_update_us(struct Moby *m) {
    extern void mission_controller_init(struct Moby *, u8 *);
    extern s32 class_vtable_get(s32, s32, s32);
    extern Iface2 *class_vtable_get_kind0(s32, s32);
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
    extern void mission_link_call_10(s32);
    extern s32 moby_is_triggered(void *);
    extern s32 point_in_cuboid_us(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern s32 func_L01_004FC518_00323C98(s32, s32);
    extern void items_refill_ammo(void);
    extern void timer_tick_us(s32 *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
    extern void level_sound_play_us(s32, s32, s32);
    extern void game_mode_push_us(s32, s32, s32, s32, s32);
    extern void camera_scripted_set_position(s32, void *);
    extern void camera_end_current(s32, s32);
    extern void checkpoint_reached(void *, void *, void *);
    extern void mission_hud_elements_create(void *, void *);
    extern s32 challenge_terminal_is_finished(s32);
    extern void mission_end(void *, void *, void *, void *);
    extern void mission_challenge_start(void *, void *);
    extern void mission_hud_update_us(void *, void *);
    extern void mission_camera_update(void *, void *);
    extern void mission_voice_queue_update(void *, void *);
    extern void mission_select_unfinished(void *, void *);
    extern s32 hero_move_to_status(void);
    extern void frame_draw_callback_add(void *, void *);
    extern void mission_controller_draw(void);
    struct MissionVars *v = m->pvar;
    u8 *obj;
    MissionLinkedVtable *vt;
    vu0_v4 a, b, pos, c;
    s32 idx;

    if (m->state == 0) {
        mission_controller_init(m, (u8 *)v);
        return;
    }
    idx = v->linked_index;
    if (idx != -1) {
        obj = moby_array_base_veldin_us + (idx << 8);
        vt = (MissionLinkedVtable *)class_vtable_get(0x1ADD, 0, 0x68);
    } else {
        obj = 0;
        vt = 0;
    }
    switch (m->state) {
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
                        struct MissionControllerRecord *p;
                        ship_sequence_skip();
                        p = level_cuboids_l01_us + (v->cuboid_index2 << 7);
                        hero_teleport(&p->position, &p->angles, 0x74, 1);
                    } else if (mission_select_by_id(m, v, t) != 0) {
                        if (obj != 0) v->triggered = 1;
                        moby_set_state(m, 6, -1);
                        screen_fade_level_us = s;
                    }
                }
                story_flags_us[0x71] = 0;
                story_flags_us[0x72] = 0;
                if (m->state != 1) {
                    mission_level_story_flag_set();
                    break;
                }
            }
        }
        if (mission_hero_can_start(m, v) != 0) {
            mission_level_story_flag_set();
            if ((story_flags_us[0xE5] != 0 || story_flags_us[0xE6] != 0) && mission_request_consume(m, v) != 0) break;
            f = 1;
            if (v->unk_40 != 0 && &v->mission->bsphere != 0) {
                if (mission_has_completion(&v->mission->bsphere) != 0) {
                    if (mission_is_completed(&v->mission->bsphere) != 0) f = 0;
                }
                if (f != 0) screen_fade_level_us = 2.0f;
            }
            if (f != 0) {
                if (obj != 0) {
                    if (v->unk_40 != 0) {
                        s32 r = vt->unk_50();
                        if (r == v->unk_18) {
                            mission_linked_value_set(r, 0);
                            mission_link_call_10(0);
                        }
                    } else if (vt->unk_50() >= 0 && vt->unk_54(obj) == 0) {
                        s32 r = vt->unk_50();
                        mission_linked_value_set(r, 0);
                        mission_link_call_10(0);
                        if (vt->unk_50() != v->unk_18) vt->unk_58(obj);
                    } else {
                        Iface2 *o2 = class_vtable_get_kind0(0x19E1, 0x6C);
                        if (o2->unk_20() != v->unk_18) {
                            mission_linked_value_set(v->unk_18, 0);
                            mission_link_call_10(0);
                        }
                    }
                }
                v->triggered = 1;
                moby_set_state(m, 3, -1);
                break;
            }
        }
        if (v->triggered == 0 && ((obj != 0 && moby_is_triggered(obj) != 0) || (v->cuboid_index != -1 && point_in_cuboid_us(hero_position_us, v->cuboid_index, 0) != 0))) {
            if (obj != 0) v->triggered = 1;
            mission_level_story_flag_set();
            moby_set_state(m, 2, -1);
        } else {
            if (obj != 0) {
                if (moby_is_triggered(obj) == 0) v->triggered = 0;
            }
            break;
        }
    }
    case 2:
        if (moby_state_entered(m) != 0) {
            v->counter = 30;
            func_L01_004FC518_00323C98(0x74, 1);
            items_refill_ammo();
        }
        if (((s32 (*)(s32 *))timer_tick_us)(&v->counter) == 0) {
            screen_fade_level_us = (1.0f - (f32)v->counter / 30.0f) * 1.1f;
            break;
        }
        screen_fade_level_us = 2.0f;
        moby_set_state(m, 3, -1);
    case 3: {
        f32 s;
        if (v->unk_40 != 0) {
            mission_select_unfinished(m, v);
            moby_set_state(m, 6, -1);
            screen_fade_level_us = 2.0f;
            break;
        }
        if (obj != 0 && v->cuboid_index3 == -1) {
            vt->unk_04(obj, &b);
            vt->unk_08(obj, &c);
            vt->unk_0C(obj, &a);
            s = 5.0f;
        } else {
            struct MissionControllerRecord *p = level_cuboids_l01_us + (v->cuboid_index3 << 7);
            s = 5.0f;
            c = p->angles;
            b = p->view_dir;
            a = p->position;
            if (obj != 0) s = 1.13f;
        }
        if (moby_state_entered(m) != 0) {
            if (v->unk_40 == 0) {
                if (obj != 0 && v->cuboid_index3 == -1) {
                    vt->unk_00(obj);
                } else {
                    struct MissionControllerRecord *p = level_cuboids_l01_us + (v->cuboid_index2 << 7);
                    if (obj != 0) hero_teleport(&p->position, &p->angles, 0x31, 1);
                    else hero_teleport(&p->position, &p->angles, 0x74, 1);
                }
                vec_set_length_us(&pos, &b, -s);
                vec_add_ab(&pos, &pos, &a);
                camera_scripted_set(0, &pos, &c, 1, 0, 0);
                level_sound_play_us(0x12, 0, 0);
            }
            v->counter = 30;
        }
        if (((s32 (*)(s32 *))timer_tick_us)(&v->counter) != 0) {
            screen_fade_level_us = 0;
            if (message_slots_us[0] != 0xF) moby_set_state(m, 4, -1);
            qzero(&pos);
        } else {
            f32 t = (f32)v->counter / 30.0f * 1.1f;
            screen_fade_level_us = t;
            if (1.0f < t) screen_fade_level_us = 1.0f;
            vec_set_length_us(&pos, &b, -s * screen_fade_level_us * screen_fade_level_us);
        }
        vec_add_ab(&pos, &pos, &a);
        camera_scripted_set_position(0, &pos);
        break;
    }
    case 4:
        if (moby_state_entered(m) != 0) {
            if (&v->mission->bsphere == 0) mission_select_unfinished(m, v);
            v->counter = 0;
            v->unk_44 = 6;
            game_mode_push_us(3, 1, 0xE, 0, 0);
        }
        if (&v->mission->bsphere == 0) mission_select_unfinished(m, v);
        v->counter = 0;
        v->unk_44 = 6;
        if (game_mode_current_us == 5) break;
        if (game_mode_previous_l01_us == 5) break;
        if (game_mode_requested_us == 5) break;
        game_mode_push_us(3, 1, 0xE, 0, 0);
        break;
    case 5: {
        f32 s;
        if (obj != 0 && v->cuboid_index3 == -1) {
            vt->unk_04(obj, &b);
            vt->unk_08(obj, &c);
            vt->unk_0C(obj, &a);
            s = 5.0f;
        } else {
            struct MissionControllerRecord *p = level_cuboids_l01_us + (v->cuboid_index3 << 7);
            s = 5.0f;
            c = p->angles;
            b = p->view_dir;
            a = p->position;
            if (obj != 0) s = 1.13f;
        }
        s *= 0.6666667f;
        if (moby_state_entered(m) != 0) {
            if (obj != 0 && moby_is_triggered(obj) != 0) vt->unk_30(obj);
            v->counter = 20;
        }
        if (((s32 (*)(s32 *))timer_tick_us)(&v->counter) != 0) {
            screen_fade_level_us = 2.0f;
            moby_set_state(m, 6, -1);
            break;
        } else {
            f32 t = (1.0f - (f32)v->counter / 20.0f) * 1.1f;
            screen_fade_level_us = t;
            if (1.0f < t) screen_fade_level_us = 1.0f;
            vec_set_length_us(&pos, &b, -s * screen_fade_level_us * screen_fade_level_us);
        }
        vec_add_ab(&pos, &pos, &a);
        camera_scripted_set_position(0, &pos);
        break;
    }
    case 6:
        if (moby_state_entered(m) != 0) {
            s32 a1 = v->unk_64;
            if (a1 != 0 && v->unk_68 != -1 && a1 != *(s32 *)v->mission->pvar) {
                progress_flags_us[v->unk_68 + (level_current_us << 4)] &= 0x7F;
                D_L01_001DFF00_00323C98[v->unk_68] &= 0x7F;
            }
        }
        camera_end_current(0, 2);
        checkpoint_reached(m, v, &v->mission->bsphere);
        mission_hud_elements_create(m, v);
        moby_set_state(m, 7, -1);
        break;
    case 7:
        if (challenge_terminal_is_finished(v->moby) != 0) {
            mission_end(m, v, obj, vt);
            break;
        }
        mission_challenge_start(m, v);
        mission_hud_update_us(m, v);
        if (obj == 0 || vt->unk_34(obj) == 0) mission_camera_update(m, v);
        mission_voice_queue_update(m, v);
        break;
    case 8:
        if (moby_state_entered(m) != 0) v->counter = 20;
        if (((s32 (*)(s32 *))timer_tick_us)(&v->counter) != 0) {
            screen_fade_level_us = 2.0f;
            moby_set_state(m, 9, -1);
            break;
        }
        screen_fade_level_us = (1.0f - (f32)v->counter / 20.0f) * 1.1f;
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            if (obj != 0) {
                vt->unk_10(obj, 0);
                vt->unk_38(obj, &hero_us, -100.0f);
            }
            v->counter = 30;
        }
        if (hero_move_to_status() == 0) vt->unk_38(obj, 0, -100.0f);
        if (((s32 (*)(s32 *))timer_tick_us)(&v->counter) != 0) {
            screen_fade_level_us = 0;
            moby_set_state(m, 10, -1);
            break;
        }
        screen_fade_level_us = (f32)v->counter / 30.0f * 1.1f;
        break;
    case 10:
        if (moby_state_entered(m) != 0) v->counter = 10;
        if (hero_move_to_status() == 0) vt->unk_38(obj, 0, -100.0f);
        if (((s32 (*)(s32 *))timer_tick_us)(&v->counter) != 0) {
            vt->unk_38(obj, &hero_us, -8.0f);
            moby_set_state(m, 1, -1);
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) v->counter = 0;
        if (game_mode_in_cutscene() != 0) goto clr;
        v->counter++;
        if (v->counter >= 2) {
            moby_set_state(m, 1, -1);
        } else {
            screen_fade_level_us = 2.0f;
        }
        break;
    default:
        break;
    clr:
        v->counter = 0;
        break;
    }
    frame_draw_callback_add(mission_controller_draw, m);
}
/* localdecomp:end func_L01_00323C98 */
