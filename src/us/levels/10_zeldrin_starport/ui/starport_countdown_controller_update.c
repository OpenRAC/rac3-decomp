#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/zeldrin_starport_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/stream.h"
#include "structs/moby.h"
extern void fade_to_black_us(s32);
extern void level_chunk_load(s32, s32);
extern f32 screen_fade_level_starport_us;

/* localdecomp:start func_L10_003B2688 */


typedef struct StarportMoby StarportMoby;


extern u8 progress_flags_us[];
extern s32 level_current_us;
extern u8 story_flags_us[];
extern s32 game_mode_starport_us;
extern s32 D_L10_001E5FB0[];
extern s32 level_chunk_current_starport_us[];
extern s32 message_slot_owner_starport_us[];
extern s32 starport_teleport_pending_us;
extern StarportMoby *moby_array_base_starport_us;
extern StarportMoby *moby_array_end_starport_us;
extern struct CuboidsStarport *cuboids_starport_us;
extern StreamState sound_stream_state_us;
extern struct Hero hero_us;
extern struct PopupSeenBits popup_seen_bits_us;
extern u8 hero_position_us[];
extern struct Pad *hero_pad_us;
extern u32 D_001A8588[];
extern u32 D_001A8594[];
extern s32 gui_manager_starport_us[];
__asm__(".extern D_L10_001DE770, 4");
__asm__(".extern D_L10_001DE774, 4");
__asm__(".extern D_L10_001DE77C, 4");
extern s32 starport_voice_line_delay_us;
extern s32 starport_voice_line_timer_us;
extern s32 starport_countdown_frames_us;
extern s32 starport_voice_line_index_us;

extern void objectives_refresh_all_us(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_remove_us(void *);
extern s32 hero_state_get(void);
extern void hero_move_to(void *, s32, f32);
extern void ship_sequence_skip(void);
extern s32 game_mode_in_cutscene(void);
extern void checkpoint_save(void *, void *);
extern void message_show(s32, s32, s32);
extern void music_restart_track_us(s32, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void stream_voice_request_us(s32, s32);
extern void stream_voice_play_preloaded_us(void);
extern s32 nav_area_list_has_value(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(void *, s32);
extern s32 message_slot_release(s32, s32);
extern void progress_flag_set(s32);
extern void help_show(s32, s32);
extern void moby_change_class(void *, s32);
extern s32 level_chunk_is_current_at(void *);
extern void soldier_bot_destroy(void *, s32);
extern void armed_walker_remove_weapon(void *, s32);
extern void ninjabot_die(void *, s32);
extern void *gui_manager_init_us(void);
extern s32 list_of_four_append(void *, s32);
extern s32 timer_tick_short_us(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 moby_state_entered(void *);
extern void stream_stop_all_us(void);
extern s32 snd_queue_command_18(void);
extern void hero_death_done_us(void);
extern void galactic_ranger_shot_expire(void *);
extern void cutscene_burst_emitters_update_us(void *);
extern void starport_transition_start(void);
extern void screen_fade_to_white(s32, s32);
extern void countdown_timer_draw_us(void);


/* Update for the moby that runs the level's chunk transitions and timed escape: handles the
   terminal prompts and teleports, music and voice lines, and the countdown with its beeps,
   restoring nearby enemies when it starts. When the countdown runs out the screen goes white and
   the hero dies. */
void starport_countdown_controller_update_us(struct Moby *m) {
    StarportCountdownVars *v = (StarportCountdownVars *)m->pvar;
    StarportMoby *q;
    s32 snd;
    s32 n;
    s32 t;
    void *hud;

    if (progress_flags_us[v->unk_1C + level_current_us * 16] & 0x80) {
        story_flags_us[2] = 1;
        objectives_refresh_all_us();
    }
    if (progress_flags_us[v->flag + level_current_us * 16] & 0x80) {
        story_flags_us[0x20] = 1;
        objectives_refresh_all_us();
        story_flags_us[0x7A] = 1;
        objectives_refresh_all_us();
    }
    switch (m->state) {
    case 0:
        if ((progress_flags_us[v->unk_1C + level_current_us * 16] & 0x80) && !(progress_flags_us[v->flag + level_current_us * 16] & 0x80)) {
            hero_teleport(&cuboids_starport_us[v->cuboid_index5].pos, &cuboids_starport_us[v->cuboid_index5].rot, 0, 1);
            if (level_chunk_current_starport_us[0] != 1) {
                level_chunk_load(1, 0);
            }
        }
        m->behavior = 0;
        if (progress_flags_us[v->flag + level_current_us * 16] & 0x80) {
            for (q = moby_array_base_starport_us; q < moby_array_end_starport_us; q++) {
                if (q->oclass == 0x1C47) {
                    moby_remove_us(q);
                }
            }
        }
        m->update_dist = 0xFF;
        m->state = 1;
        break;
    case 1:
        if (level_chunk_current_starport_us[0] == 1) {
            if (game_mode_starport_us == 2) {
                moby_array_base_starport_us[v->moby_index3].mode_flags |= 2;
                if (D_L10_001E5FB0[0] == 2) {
                    StarportMoby *a = &moby_array_base_starport_us[v->moby_index3];
                    struct StarportCountdownControllerRecord *av;
                    a->in_view = 1;
                    a->mode_flags &= ~1;
                    av = a->pvar;
                    a->pos = *(vu0_q *)&av->unk_70;
                    *(vu0_q *)&a->rot = *(vu0_q *)&av->unk_80;
                    hero_teleport(&cuboids_starport_us[v->cuboid_index5].pos, &cuboids_starport_us[v->cuboid_index5].rot, 0x74, 1);
                } else {
                    moby_array_base_starport_us[v->moby_index3].mode_flags |= 1;
                    moby_array_base_starport_us[v->moby_index3].in_view = 0;
                    moby_array_base_starport_us[v->moby_index3].mode_flags &= ~2;
                }
            } else {
                if ((struct StarportMoby *)hero_us.ground_moby == &moby_array_base_starport_us[v->moby_index3]) {
                    if (hero_state_get() != 0x74 && !(progress_flags_us[v->unk_1C + level_current_us * 16] & 0x80)) {
                        hero_move_to(&moby_array_base_starport_us[v->moby_index3].pos, 0, 1.5707964f);
                    }
                }
                moby_array_base_starport_us[v->moby_index3].mode_flags &= ~1;
                moby_array_base_starport_us[v->moby_index3].in_view = 1;
            }
            if (game_mode_starport_us == 6) {
                if ((progress_flags_us[v->unk_1C + level_current_us * 16] & 0x80) && !(progress_flags_us[v->flag + level_current_us * 16] & 0x80)) {
                    ship_sequence_skip();
                }
            }
        }
        if (game_mode_in_cutscene() == 0 && game_mode_starport_us != 6) {
            if (screen_fade_level_starport_us <= 0.01f) {
                if (starport_teleport_pending_us == 1) {
                    checkpoint_save(&cuboids_starport_us[v->cuboid_index3].pos, &cuboids_starport_us[v->cuboid_index3].rot);
                    message_show(0x25A, 0x5A, 0);
                } else if (starport_teleport_pending_us == 2) {
                    checkpoint_save(&cuboids_starport_us[v->unk_84].pos, &cuboids_starport_us[v->unk_84].rot);
                    message_show(0x25A, 0x5A, 0);
                }
                starport_teleport_pending_us = 0;
            }
            if (level_chunk_current_starport_us[0] == 0) {
                if (sound_stream_state_us.channels[0].track != v->track) {
                    sound_stream_state_us.channels[0].state = 5;
                    music_restart_track_us(v->track, 1, 0x400);
                }
            } else if (level_chunk_current_starport_us[0] == 1) {
                if (progress_flags_us[v->unk_1C + level_current_us * 16] & 0x80) {
                    if (sound_stream_state_us.channels[0].track != v->track3) {
                        sound_stream_state_us.channels[0].state = 5;
                        music_restart_track_us(v->track3, 0, 0x400);
                    }
                } else {
                    if (sound_stream_state_us.channels[0].track != v->track2) {
                        sound_stream_state_us.channels[0].state = 5;
                        music_restart_track_us(v->track2, 1, 0x400);
                    }
                }
            }
            timer_tick_us(&starport_voice_line_timer_us);
            if (m->behavior == 0) {
                if (sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
                    snd = -1;
                    if (!(progress_flags_us[v->unk_80 + level_current_us * 16] & 0x80)) {
                        if (point_in_cuboid_us(hero_position_us, v->cuboid_index, 0)) {
                            snd = v->unk_64;
                            v->cuboid_index = -1;
                        } else if (point_in_cuboid_us(hero_position_us, v->cuboid_index2, 0)) {
                            snd = v->unk_68;
                            v->cuboid_index2 = -1;
                        }
                    }
                    if (snd == -1 && starport_voice_line_timer_us == 0 && level_chunk_current_starport_us[0] == 0) {
                        if (starport_voice_line_index_us < 8) {
                            if (starport_voice_line_index_us == 0) {
                                snd = v->unk_4C;
                            } else {
                                snd = v->unk_30[starport_voice_line_index_us - 1];
                            }
                        } else {
                            snd = v->unk_50[starport_voice_line_index_us - 8];
                        }
                        if (++starport_voice_line_index_us >= 13) {
                            starport_voice_line_index_us = 0;
                        }
                        starport_voice_line_timer_us = starport_voice_line_delay_us;
                    }
                    if (snd != -1) {
                        stream_voice_request_us((snd & 0x3FFF) + 2000, 0);
                        m->behavior = 1;
                    }
                }
            } else if (m->behavior == 1) {
                if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 7000) {
                    stream_voice_play_preloaded_us();
                    m->behavior = 0;
                }
            }
            if (!(progress_flags_us[v->unk_1C + level_current_us * 16] & 0x80)) {
                if (nav_area_list_has_value((s32)hero_us.body_moby, v->unk_00)) {
                    if (popup_seen_bits_us.unk_98 & 0x4000000) {
                        message_slot_show(0, 4, 0x855, 1, 0, 0, 0);
                        if (hero_pad_us->pressed & 0x10) {
                            if (message_slot_owner_starport_us[0] == 4) {
                                if (popup_seen_bits_us.unk_9C >= 0) {
                                    starport_transition_start();
                                    {
                                        StarportMoby *o = &moby_array_base_starport_us[v->moby_index];
                                        moby_set_triggered(o, 1);
                                        o->update_dist = 0xFF;
                                        o->mode_flags &= ~2;
                                        o->update(o);
                                    }
                                } else {
                                    hero_teleport(&cuboids_starport_us[v->cuboid_index3].pos, &cuboids_starport_us[v->cuboid_index3].rot, 0, 1);
                                    message_slot_release(0, 4);
                                    if (level_chunk_current_starport_us[0] != 1) {
                                        fade_to_black_us(10);
                                        screen_fade_level_starport_us = 1.0f;
                                        level_chunk_load(1, 0);
                                        starport_teleport_pending_us = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (nav_area_list_has_value((s32)hero_us.body_moby, v->unk_08)) {
                if (progress_flags_us[v->unk_1C + level_current_us * 16] & 0x80) {
                    story_flags_us[0x20] = 1;
                    objectives_refresh_all_us();
                    story_flags_us[0x7A] = 1;
                    objectives_refresh_all_us();
                    progress_flag_set(v->flag);
                    starport_transition_start();
                    {
                        StarportMoby *o = &moby_array_base_starport_us[v->moby_index4];
                        moby_set_triggered(o, 1);
                        o->update_dist = 0xFF;
                        o->mode_flags &= ~2;
                        o->update(o);
                    }
                } else {
                    message_slot_show(0, 4, 0x855, 1, 0, 0, 0);
                    if (hero_pad_us->pressed & 0x10) {
                        if (message_slot_owner_starport_us[0] == 4) {
                            hero_teleport(&cuboids_starport_us[v->cuboid_index4].pos, &cuboids_starport_us[v->cuboid_index4].rot, 0, 1);
                            message_slot_release(0, 4);
                            if (level_chunk_current_starport_us[0] != 0) {
                                fade_to_black_us(10);
                                screen_fade_level_starport_us = 1.0f;
                                level_chunk_load(0, 0);
                                starport_teleport_pending_us = 2;
                            }
                        }
                    }
                }
            }
            if (!(progress_flags_us[v->unk_1C + level_current_us * 16] & 0x80)) {
                break;
            }
            if (progress_flags_us[v->flag + level_current_us * 16] & 0x80) {
                break;
            }
            if (v->frames_left == 0) {
                if (!(D_001A8588[0] & (1 << level_current_us))) {
                    help_show(0xCF7, 0x9E);
                }
                v->frames_left = (f32)v->unk_14 * 60.0f;
                moby_change_class(&moby_array_base_starport_us[v->moby_index2], 0x1647);
                {
                    StarportMoby *r = &moby_array_base_starport_us[v->moby_index3];
                    struct StarportCountdownControllerRecord *rv;
                    v->moby_index2 = -1;
                    rv = r->pvar;
                    rv->unk_9F = 1;
                    *(vu0_q *)&r->pos = cuboids_starport_us[rv->cuboid_index].pos;
                    *(vu0_q *)&r->rot = cuboids_starport_us[rv->cuboid_index].rot;
                    r->state = 5;
                    rv->unk_08 = 0;
                }
                for (q = moby_array_base_starport_us; q < moby_array_end_starport_us; q++) {
                    if (q->oclass == 0x1625 && level_chunk_is_current_at(&q->pos)) {
                        struct StarportCountdownControllerRecord *pa = q->pvar;
                        if (pa->unk_3C8) {
                            pa->unk_3C8 = 0;
                            q->mode_flags &= ~2;
                            q->mode_flags &= ~4;
                            if (pa->unk_3A4 == -1) {
                                q->mode_flags &= ~0x41;
                                q->mode_flags |= q->pclass->unk_44 & 0x1000;
                                q->collision = q->pclass->collision;
                                (*(StarportMoby **)&pa->unk_3EC)->mode_flags &= ~0x41;
                                (*(StarportMoby **)&pa->unk_3EC)->mode_flags |= (*(StarportMoby **)&pa->unk_3EC)->pclass->unk_44 & 0x1000;
                                (*(StarportMoby **)&pa->unk_3EC)->collision = (*(StarportMoby **)&pa->unk_3EC)->pclass->collision;
                                (*(StarportMoby **)&pa->unk_3EC)->mode_flags &= ~2;
                                (*(StarportMoby **)&pa->unk_3EC)->mode_flags &= ~4;
                            }
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            soldier_bot_destroy(q, 1);
                            moby_remove_us(q);
                        }
                    } else if (q->oclass == 0x1612 && level_chunk_is_current_at(&q->pos)) {
                        struct StarportCountdownControllerRecord *pb = q->pvar;
                        if (pb->unk_33C) {
                            pb->unk_33C = 0;
                            q->state = 1;
                            q->behavior = 0;
                            q->mode_flags &= ~0x41;
                            q->mode_flags |= q->pclass->unk_44 & 0x1000;
                            q->collision = q->pclass->collision;
                            (*(StarportMoby **)&pb->unk_2DC)->mode_flags &= ~0x41;
                            (*(StarportMoby **)&pb->unk_2DC)->mode_flags |= (*(StarportMoby **)&pb->unk_2DC)->pclass->unk_44 & 0x1000;
                            (*(StarportMoby **)&pb->unk_2DC)->collision = (*(StarportMoby **)&pb->unk_2DC)->pclass->collision;
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            armed_walker_remove_weapon(q, 1);
                            moby_remove_us(q);
                        }
                    } else if (q->oclass == 0x1619 && level_chunk_is_current_at(&q->pos)) {
                        struct StarportCountdownControllerRecord *pc = q->pvar;
                        if (pc->unk_958) {
                            pc->unk_958 = 0;
                            q->state = 1;
                            q->behavior = 0;
                            q->mode_flags &= ~0x41;
                            q->mode_flags |= q->pclass->unk_44 & 0x1000;
                            q->collision = q->pclass->collision;
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            ninjabot_die(q, 1);
                            moby_remove_us(q);
                        }
                    } else if (q->oclass == 0xB && level_chunk_is_current_at(&q->pos)) {
                        if (((StarportMobyPvar *)q->pvar)->moby) {
                            moby_remove_us(((StarportMobyPvar *)q->pvar)->moby);
                        }
                        moby_remove_us(q);
                    }
                }
            }
            starport_countdown_frames_us = v->frames_left;
            if (gui_manager_starport_us[1] != 0) {
                hud = gui_manager_starport_us;
            } else {
                hud = gui_manager_init_us();
            }
            list_of_four_append(hud, (s32)countdown_timer_draw_us);
            if (timer_tick_short_us(&v->frames_left)) {
                moby_set_state(m, 2, -1);
                break;
            }
            t = v->frames_left;
            n = (t + 1) / 60;
            if (t / 60 != n) {
                switch (n) {
                case 10:
                    if (!(D_001A8594[0] & (1 << level_current_us))) {
                        help_show(0xCF8, 0x9F);
                    }
                case 6:
                case 7:
                case 8:
                case 9:
                case 20:
                case 30:
                case 40:
                case 50:
                    class_sound_play(2, 0x110, m, 0x1C88);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    class_sound_play(7 - n, 0x110, m, 0x1C88);
                    break;
                }
            }
        } else if (game_mode_starport_us == 2) {
            switch (D_L10_001E5FB0[0]) {
            case 5:
                galactic_ranger_shot_expire(m);
                break;
            case 6:
                cutscene_burst_emitters_update_us(m);
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(m)) {
            for (q = moby_array_base_starport_us; q < moby_array_end_starport_us; q++) {
                if (q->oclass == 0x1C88) {
                    moby_set_triggered(q, 1);
                }
            }
            stream_stop_all_us();
            snd_queue_command_18();
            screen_fade_to_white(15, 120);
            hero_death_done_us();
        }
        break;
    }
}
/* localdecomp:end func_L10_003B2688 */
