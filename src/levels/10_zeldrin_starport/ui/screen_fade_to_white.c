#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

/* The game's HUD rounding: a screen coordinate times the screen scale, rounded, with the dead
 * compare of the video mode that retail keeps (docs/wiki/Matching-Patterns.md, "Dead compare
 * loads before a rounding expression"). */
extern s32 video_mode_starport;
extern f32 screen_y_scale;

static __inline__ s32 scale_3B5690(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;
    return (s32)((f32)(s32)v * screen_y_scale + 0.5f + (video_mode_starport == 1 ? z0 : z1));
}

/* localdecomp:start func_L10_003B4350 */
extern s32 frame_counter;
extern u32 *dma_packet_cursor;
extern u8 fade_frame_packet[];
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void packet_buffers_reset(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void gfx_queue_second_draw_env(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void level_l01_sound_play(s32, s32, void *, s32);
extern void front_sound_update(void);

/* Takes over the frame loop to fade the screen to white over fade_frames frames, then holds
   solid white for hold_frames frames. A level sound starts on the second frame of the fade. */
void screen_fade_to_white(s32 fade_frames, s32 hold_frames) {
    s32 i;
    s32 frame;
    s32 remaining;

    frame = 0;
    packet_wait_flags(1);
    i = fade_frames - 1;
    sce_gs_sync_v(0);
    frame_counter = frame_counter + 1;
    packet_buffers_reset();
    while (i >= 0) {
        frame++;
        gfx_put_draw_env();
        queue_clear_packet(1);
        gfx_queue_second_draw_env();
        packet_set_gs_register(0x42, 0x8000000044UL);
        remaining = (i << 7) / (i + 1);
        packet_set_gs_register(1, ((long)(0x80 - remaining) << 24) | 0xFFFFFF);
        dma_packet_cursor[0] = 0x30000014;
        dma_packet_cursor[1] = (u32)fade_frame_packet;
        dma_packet_cursor[2] = 0;
        dma_packet_cursor[3] = 0x50000014;
        dma_packet_cursor = dma_packet_cursor + 4;
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter = frame_counter + 1;
        packet_buffer_kick();
        packet_buffer_swap();
        if (frame == 2) {
            level_l01_sound_play(0x17, 0x110, 0, 0);
        }
        front_sound_update();
        i--;
    }
    i = hold_frames - 1;
    while (i >= 0) {
        i--;
        gfx_put_draw_env();
        queue_clear_packet(1);
        gfx_queue_second_draw_env();
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(1, 0x80FFFFFFUL);
        dma_packet_cursor[0] = 0x30000014;
        dma_packet_cursor[1] = (u32)fade_frame_packet;
        dma_packet_cursor[2] = 0;
        dma_packet_cursor[3] = 0x50000014;
        dma_packet_cursor = dma_packet_cursor + 4;
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter = frame_counter + 1;
        packet_buffer_kick();
        packet_buffer_swap();
    }
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter = frame_counter + 1;
    packet_buffers_reset();
    gfx_put_draw_env();
    queue_clear_packet(1);
}
/* localdecomp:end func_L10_003B4350 */

/* localdecomp:start func_L10_003B4600 */
extern void fade_to_black(s32);
extern void level_chunk_load(s32, s32);
extern void fog_apply(s32);
extern f32 screen_fade_level;
extern u8 starport_alarm_fog_red;
extern u8 starport_alarm_fog_green;
extern u8 starport_alarm_fog_blue;
extern f32 starport_alarm_fog_near_distance;
extern f32 starport_alarm_fog_far_distance;
extern f32 starport_alarm_fog_near_intensity;
extern f32 starport_alarm_fog_far_intensity;

/* Prepares a transition: starts a fade to black, requests level chunk 2, sets the value at
   `screen_fade_level` to 1.5 (probably a delay before the checkpoint save) and stores a near-black,
   very distant fog setting that the alarm moby applies later. */
void starport_transition_start(void) {
    fade_to_black(5);
    level_chunk_load(2, 0);
    screen_fade_level = 1.5f;
    starport_alarm_fog_red = 1;
    starport_alarm_fog_green = 1;
    starport_alarm_fog_blue = 1;
    starport_alarm_fog_near_distance = 262144.0f;
    starport_alarm_fog_far_distance = 524288.0f;
    starport_alarm_fog_near_intensity = 255.0f;
    starport_alarm_fog_far_intensity = 249.0f;
    fog_apply(0);
}
/* localdecomp:end func_L10_003B4600 */

/* localdecomp:start func_L10_003B4698 */
typedef int Q_3B4698 __attribute__((mode(TI)));

typedef struct StarportMobyClass {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x30];
    u16 h44;
} StarportMobyClass;

typedef struct StarportMoby StarportMoby;
struct StarportMoby {
    u8 pad0[0x10];
    Q_3B4698 pos;
    u8 state;
    u8 pad21[3];
    StarportMobyClass *pclass;
    u8 pad28[8];
    u8 b30;
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x2E];
    void (*update)(StarportMoby *);
    u8 *pvar;
    u8 pad6C[0x29];
    u8 b95;
    u8 pad96[2];
    s32 w98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0x44];
    Q_3B4698 rot;
};

typedef struct StarportCountdownVars {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s16 h14;
    s16 h16;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 a30[7];
    s32 w4C;
    s32 a50[5];
    s32 w64;
    s32 w68;
    s32 w6C;
    s32 w70;
    s32 w74;
    s32 w78;
    s32 w7C;
    s32 w80;
    s32 w84;
} StarportCountdownVars;

typedef struct StarportCuboid {
    u8 pad0[0x30];
    Q_3B4698 pos;
    u8 pad40[0x30];
    Q_3B4698 rot;
} StarportCuboid;

typedef struct StarportStreamState {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x20];
    s16 h48;
    u8 pad4A[4];
    s16 h4E;
    u8 pad50[0x1C];
    s32 w6C;
    u8 pad70[6];
    s16 h76;
    u8 pad78[0x1C];
    s32 w94;
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} StarportStreamState;

typedef struct StarportHeroView {
    u8 pad0[0x35C];
    StarportMoby *f35C;
    u8 pad360[0x2260];
    s32 w25C0;
} StarportHeroView;

typedef struct StarportPopupBitsView {
    u8 pad0[0x98];
    s32 w98;
    s32 w9C;
} StarportPopupBitsView;

extern u8 progress_flags[];
extern s32 level_current;
extern u8 story_flags[];
extern s32 game_mode_starport;
extern s32 D_L10_001E5F30[];
extern s32 level_chunk_current[];
extern s32 message_slot_owner[];
extern s32 starport_teleport_pending;
extern StarportMoby *moby_array;
extern StarportMoby *moby_array_end;
extern StarportCuboid *cuboids;
extern StarportStreamState sound_stream_state;
extern StarportHeroView hero;
extern StarportPopupBitsView popup_seen_bits;
extern u8 hero_position[];
extern u8 *hero_pad;
extern u32 D_001A8588[];
extern u32 D_001A8594[];
extern s32 gui_manager_starport[];
__asm__(".extern D_L10_001DE740, 4");
__asm__(".extern D_L10_001DE744, 4");
__asm__(".extern D_L10_001DE74C, 4");
extern s32 starport_voice_line_delay;
extern s32 starport_voice_line_timer;
extern s32 starport_countdown_frames;
extern s32 starport_voice_line_index;
extern f32 screen_fade_level;

extern void objectives_refresh_all(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void level_chunk_load(s32, s32);
extern void moby_remove(void *);
extern s32 hero_state_get(void);
extern void hero_move_to(void *, s32, f32);
extern void ship_sequence_skip(void);
extern s32 game_mode_in_cutscene(void);
extern void checkpoint_save(void *, void *);
extern void message_show(s32, s32, s32);
extern void music_restart_track(s32, s32, s32);
extern s32 timer_tick(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);
extern s32 nav_area_list_has_value(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(void *, s32);
extern s32 message_slot_release(s32, s32);
extern void fade_to_black(s32);
extern void progress_flag_set(s32);
extern void help_show(s32, s32);
extern void moby_change_class(void *, s32);
extern s32 level_chunk_is_current_at(void *);
extern void soldier_bot_destroy(void *, s32);
extern void armed_walker_remove_weapon(void *, s32);
extern void ninjabot_die(void *, s32);
extern void *gui_manager_init(void);
extern s32 list_of_four_append(void *, s32);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 moby_state_entered(void *);
extern void stream_stop_all(void);
extern s32 snd_queue_command_18(void);
extern void hero_death_done(void);
extern void galactic_ranger_shot_expire(void *);
extern void cutscene_burst_emitters_update(void *);
extern void starport_transition_start(void);
extern void screen_fade_to_white(s32, s32);
extern void countdown_timer_draw(void);

/* Update for the moby that runs the level's chunk transitions and timed escape: handles the
   terminal prompts and teleports, music and voice lines, and the countdown with its beeps,
   restoring nearby enemies when it starts. When the countdown runs out the screen goes white and
   the hero dies. */
void starport_countdown_controller_update(StarportMoby *moby) {
    StarportCountdownVars *pvars = (StarportCountdownVars *)moby->pvar;
    StarportMoby *other;
    s32 voice_line;
    s32 seconds;
    s32 frames_left;
    void *hud;

    if (progress_flags[pvars->w1C + level_current * 16] & 0x80) {
        story_flags[2] = 1;
        objectives_refresh_all();
    }
    if (progress_flags[pvars->w20 + level_current * 16] & 0x80) {
        story_flags[0x20] = 1;
        objectives_refresh_all();
        story_flags[0x7A] = 1;
        objectives_refresh_all();
    }
    switch (moby->state) {
    case 0:
        if ((progress_flags[pvars->w1C + level_current * 16] & 0x80) && !(progress_flags[pvars->w20 + level_current * 16] & 0x80)) {
            hero_teleport(&cuboids[pvars->w10].pos, &cuboids[pvars->w10].rot, 0, 1);
            if (level_chunk_current[0] != 1) {
                level_chunk_load(1, 0);
            }
        }
        moby->b95 = 0;
        if (progress_flags[pvars->w20 + level_current * 16] & 0x80) {
            for (other = moby_array; other < moby_array_end; other++) {
                if (other->oclass == 0x1C47) {
                    moby_remove(other);
                }
            }
        }
        moby->b30 = 0xFF;
        moby->state = 1;
        break;
    case 1:
        if (level_chunk_current[0] == 1) {
            if (game_mode_starport == 2) {
                moby_array[pvars->w28].h34 |= 2;
                if (D_L10_001E5F30[0] == 2) {
                    StarportMoby *a = &moby_array[pvars->w28];
                    u8 *av;
                    a->b31 = 1;
                    a->h34 &= ~1;
                    av = a->pvar;
                    *(Q_3B4698 *)((u8 *)a + 0x10) = *(Q_3B4698 *)(av + 0x70);
                    *(Q_3B4698 *)((u8 *)a + 0xF0) = *(Q_3B4698 *)(av + 0x80);
                    hero_teleport(&cuboids[pvars->w10].pos, &cuboids[pvars->w10].rot, 0x74, 1);
                } else {
                    moby_array[pvars->w28].h34 |= 1;
                    moby_array[pvars->w28].b31 = 0;
                    moby_array[pvars->w28].h34 &= ~2;
                }
            } else {
                if (hero.f35C == &moby_array[pvars->w28]) {
                    if (hero_state_get() != 0x74 && !(progress_flags[pvars->w1C + level_current * 16] & 0x80)) {
                        hero_move_to(&moby_array[pvars->w28].pos, 0, 1.5707964f);
                    }
                }
                moby_array[pvars->w28].h34 &= ~1;
                moby_array[pvars->w28].b31 = 1;
            }
            if (game_mode_starport == 6) {
                if ((progress_flags[pvars->w1C + level_current * 16] & 0x80) && !(progress_flags[pvars->w20 + level_current * 16] & 0x80)) {
                    ship_sequence_skip();
                }
            }
        }
        if (game_mode_in_cutscene() == 0 && game_mode_starport != 6) {
            if (screen_fade_level <= 0.01f) {
                if (starport_teleport_pending == 1) {
                    checkpoint_save(&cuboids[pvars->w04].pos, &cuboids[pvars->w04].rot);
                    message_show(0x25A, 0x4B, 0);
                } else if (starport_teleport_pending == 2) {
                    checkpoint_save(&cuboids[pvars->w84].pos, &cuboids[pvars->w84].rot);
                    message_show(0x25A, 0x4B, 0);
                }
                starport_teleport_pending = 0;
            }
            if (level_chunk_current[0] == 0) {
                if (sound_stream_state.h48 != pvars->w74) {
                    sound_stream_state.h4E = 5;
                    music_restart_track(pvars->w74, 1, 0x400);
                }
            } else if (level_chunk_current[0] == 1) {
                if (progress_flags[pvars->w1C + level_current * 16] & 0x80) {
                    if (sound_stream_state.h48 != pvars->w7C) {
                        sound_stream_state.h4E = 5;
                        music_restart_track(pvars->w7C, 0, 0x400);
                    }
                } else {
                    if (sound_stream_state.h48 != pvars->w78) {
                        sound_stream_state.h4E = 5;
                        music_restart_track(pvars->w78, 1, 0x400);
                    }
                }
            }
            timer_tick(&starport_voice_line_timer);
            if (moby->b95 == 0) {
                if (sound_stream_state.w6C == 0 && sound_stream_state.w24 == -1 && sound_stream_state.w94 == 0) {
                    voice_line = -1;
                    if (!(progress_flags[pvars->w80 + level_current * 16] & 0x80)) {
                        if (point_in_cuboid(hero_position, pvars->w6C, 0)) {
                            voice_line = pvars->w64;
                            pvars->w6C = -1;
                        } else if (point_in_cuboid(hero_position, pvars->w70, 0)) {
                            voice_line = pvars->w68;
                            pvars->w70 = -1;
                        }
                    }
                    if (voice_line == -1 && starport_voice_line_timer == 0 && level_chunk_current[0] == 0) {
                        if (starport_voice_line_index < 8) {
                            if (starport_voice_line_index == 0) {
                                voice_line = pvars->w4C;
                            } else {
                                voice_line = pvars->a30[starport_voice_line_index - 1];
                            }
                        } else {
                            voice_line = pvars->a50[starport_voice_line_index - 8];
                        }
                        if (++starport_voice_line_index >= 13) {
                            starport_voice_line_index = 0;
                        }
                        starport_voice_line_timer = starport_voice_line_delay;
                    }
                    if (voice_line != -1) {
                        stream_voice_request((voice_line & 0x3FFF) + 2000, 0);
                        moby->b95 = 1;
                    }
                }
            } else if (moby->b95 == 1) {
                if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 7000) {
                    stream_voice_play_preloaded();
                    moby->b95 = 0;
                }
            }
            if (!(progress_flags[pvars->w1C + level_current * 16] & 0x80)) {
                if (nav_area_list_has_value(hero.w25C0, pvars->w00)) {
                    if (popup_seen_bits.w98 & 0x4000000) {
                        message_slot_show(0, 4, 0x855, 1, 0, 0, 0);
                        if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
                            if (message_slot_owner[0] == 4) {
                                if (popup_seen_bits.w9C >= 0) {
                                    starport_transition_start();
                                    {
                                        StarportMoby *o = &moby_array[pvars->w18];
                                        moby_set_triggered(o, 1);
                                        o->b30 = 0xFF;
                                        o->h34 &= ~2;
                                        o->update(o);
                                    }
                                } else {
                                    hero_teleport(&cuboids[pvars->w04].pos, &cuboids[pvars->w04].rot, 0, 1);
                                    message_slot_release(0, 4);
                                    if (level_chunk_current[0] != 1) {
                                        fade_to_black(8);
                                        screen_fade_level = 1.0f;
                                        level_chunk_load(1, 0);
                                        starport_teleport_pending = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (nav_area_list_has_value(hero.w25C0, pvars->w08)) {
                if (progress_flags[pvars->w1C + level_current * 16] & 0x80) {
                    story_flags[0x20] = 1;
                    objectives_refresh_all();
                    story_flags[0x7A] = 1;
                    objectives_refresh_all();
                    progress_flag_set(pvars->w20);
                    starport_transition_start();
                    {
                        StarportMoby *o = &moby_array[pvars->w2C];
                        moby_set_triggered(o, 1);
                        o->b30 = 0xFF;
                        o->h34 &= ~2;
                        o->update(o);
                    }
                } else {
                    message_slot_show(0, 4, 0x855, 1, 0, 0, 0);
                    if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
                        if (message_slot_owner[0] == 4) {
                            hero_teleport(&cuboids[pvars->w0C].pos, &cuboids[pvars->w0C].rot, 0, 1);
                            message_slot_release(0, 4);
                            if (level_chunk_current[0] != 0) {
                                fade_to_black(8);
                                screen_fade_level = 1.0f;
                                level_chunk_load(0, 0);
                                starport_teleport_pending = 2;
                            }
                        }
                    }
                }
            }
            if (!(progress_flags[pvars->w1C + level_current * 16] & 0x80)) {
                break;
            }
            if (progress_flags[pvars->w20 + level_current * 16] & 0x80) {
                break;
            }
            if (pvars->h16 == 0) {
                if (!(D_001A8588[0] & (1 << level_current))) {
                    help_show(0xCF7, 0x9E);
                }
                /* The limit is in seconds; the timer counts 50 frames a second. */
                pvars->h16 = (f32)pvars->h14 * 50.0f;
                moby_change_class(&moby_array[pvars->w24], 0x1647);
                {
                    StarportMoby *r = &moby_array[pvars->w28];
                    u8 *rv;
                    pvars->w24 = -1;
                    rv = r->pvar;
                    rv[0x9F] = 1;
                    *(Q_3B4698 *)((u8 *)r + 0x10) = cuboids[*(s32 *)(rv + 0x90)].pos;
                    *(Q_3B4698 *)((u8 *)r + 0xF0) = cuboids[*(s32 *)(rv + 0x90)].rot;
                    r->state = 5;
                    *(s32 *)(rv + 8) = 0;
                }
                for (other = moby_array; other < moby_array_end; other++) {
                    if (other->oclass == 0x1625 && level_chunk_is_current_at(&other->pos)) {
                        u8 *pa = other->pvar;
                        if (*(s32 *)(pa + 0x3C8)) {
                            *(s32 *)(pa + 0x3C8) = 0;
                            other->h34 &= ~2;
                            other->h34 &= ~4;
                            if (*(s32 *)(pa + 0x3A4) == -1) {
                                other->h34 &= ~0x41;
                                other->h34 |= other->pclass->h44 & 0x1000;
                                other->w98 = other->pclass->w10;
                                (*(StarportMoby **)(pa + 0x3EC))->h34 &= ~0x41;
                                (*(StarportMoby **)(pa + 0x3EC))->h34 |= (*(StarportMoby **)(pa + 0x3EC))->pclass->h44 & 0x1000;
                                (*(StarportMoby **)(pa + 0x3EC))->w98 = (*(StarportMoby **)(pa + 0x3EC))->pclass->w10;
                                (*(StarportMoby **)(pa + 0x3EC))->h34 &= ~2;
                                (*(StarportMoby **)(pa + 0x3EC))->h34 &= ~4;
                            }
                        } else if (moby && moby->state != 0xFE && moby->state != 0xFD) {
                            soldier_bot_destroy(other, 1);
                            moby_remove(other);
                        }
                    } else if (other->oclass == 0x1612 && level_chunk_is_current_at(&other->pos)) {
                        u8 *pb = other->pvar;
                        if (*(s32 *)(pb + 0x33C)) {
                            *(s32 *)(pb + 0x33C) = 0;
                            other->state = 1;
                            other->b95 = 0;
                            other->h34 &= ~0x41;
                            other->h34 |= other->pclass->h44 & 0x1000;
                            other->w98 = other->pclass->w10;
                            (*(StarportMoby **)(pb + 0x2DC))->h34 &= ~0x41;
                            (*(StarportMoby **)(pb + 0x2DC))->h34 |= (*(StarportMoby **)(pb + 0x2DC))->pclass->h44 & 0x1000;
                            (*(StarportMoby **)(pb + 0x2DC))->w98 = (*(StarportMoby **)(pb + 0x2DC))->pclass->w10;
                        } else if (moby && moby->state != 0xFE && moby->state != 0xFD) {
                            armed_walker_remove_weapon(other, 1);
                            moby_remove(other);
                        }
                    } else if (other->oclass == 0x1619 && level_chunk_is_current_at(&other->pos)) {
                        u8 *pc = other->pvar;
                        if (*(s32 *)(pc + 0x958)) {
                            *(s32 *)(pc + 0x958) = 0;
                            other->state = 1;
                            other->b95 = 0;
                            other->h34 &= ~0x41;
                            other->h34 |= other->pclass->h44 & 0x1000;
                            other->w98 = other->pclass->w10;
                        } else if (moby && moby->state != 0xFE && moby->state != 0xFD) {
                            ninjabot_die(other, 1);
                            moby_remove(other);
                        }
                    } else if (other->oclass == 0xB && level_chunk_is_current_at(&other->pos)) {
                        if (*(void **)(other->pvar + 0xC)) {
                            moby_remove(*(void **)(other->pvar + 0xC));
                        }
                        moby_remove(other);
                    }
                }
            }
            starport_countdown_frames = pvars->h16;
            if (gui_manager_starport[1] != 0) {
                hud = gui_manager_starport;
            } else {
                hud = gui_manager_init();
            }
            list_of_four_append(hud, (s32)countdown_timer_draw);
            if (timer_tick_short(&pvars->h16)) {
                moby_set_state(moby, 2, -1);
                break;
            }
            frames_left = pvars->h16;
            seconds = (frames_left + 1) / 50;
            if (frames_left / 50 != seconds) {
                switch (seconds) {
                case 10:
                    if (!(D_001A8594[0] & (1 << level_current))) {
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
                    class_sound_play(2, 0x110, moby, 0x1C88);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    class_sound_play(7 - seconds, 0x110, moby, 0x1C88);
                    break;
                }
            }
        } else if (game_mode_starport == 2) {
            switch (D_L10_001E5F30[0]) {
            case 5:
                galactic_ranger_shot_expire(moby);
                break;
            case 6:
                cutscene_burst_emitters_update(moby);
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            for (other = moby_array; other < moby_array_end; other++) {
                if (other->oclass == 0x1C88) {
                    moby_set_triggered(other, 1);
                }
            }
            stream_stop_all();
            snd_queue_command_18();
            screen_fade_to_white(12, 100);
            hero_death_done();
        }
        break;
    }
}
/* localdecomp:end func_L10_003B4698 */

/* localdecomp:start func_L10_003B5690 */
extern s32 hud_get_texture(void *, s32);
extern void hud_draw_sprite_gradient(s32, s32, s32, s32, s32, s32 *);

/* Draws HUD icon 0xED1C + digit (the countdown's digit glyphs) stretched between two rows and
   two columns, in one color. The rows are scaled for the video mode. */
void countdown_draw_digit(u8 *digit, s32 color, f32 top, f32 bottom, f32 left, f32 right) {
    s32 colors[4];
    f32 height = bottom - top;
    f32 width = right - left;

    colors[0] = color;
    colors[1] = color;
    colors[2] = color;
    colors[3] = color;
    hud_draw_sprite_gradient(hud_get_texture(digit + 0xED1C, 0), (s32)left, scale_3B5690(top), (s32)width,
                  scale_3B5690(height), colors);
}
/* localdecomp:end func_L10_003B5690 */

/* localdecomp:start func_L10_003B57A8 */
__asm__(".extern D_L10_001DE748, 4");
extern s32 starport_countdown_frames;
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern void countdown_draw_digit(u8 *, s32, f32, f32, f32, f32);

/* Draws the countdown from the frame count at `starport_countdown_frames` as seconds and hundredths (capped
   at 99 seconds), two digits each side of a two-dot separator, on a dark box. The digits swell
   briefly just after the seconds change. */
void countdown_timer_draw(void) {
    s32 frames_left = starport_countdown_frames;
    s32 seconds;
    s32 hundredths;
    f32 pulse;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    f32 w;
    f32 widening;
    s32 seconds_ones;
    s32 seconds_tens;
    s32 hundredths_tens;
    s32 hundredths_ones;

    seconds = frames_left / 50;
    hundredths = (frames_left - seconds * 50) * 100;
    hundredths = hundredths / 50;
    if (seconds >= 100) {
        seconds = 99;
    }
    pulse = 0.0f;
    if (hundredths > 80) {
        pulse = (f32)(hundredths - 80) / 20.0f;
    }
    seconds_ones = seconds % 10;
    seconds_tens = seconds / 10 % 10;
    hundredths_tens = hundredths / 10 % 10;
    hundredths_ones = hundredths % 10;
    draw_rounded_box(scale_3B5690(71.0f), scale_3B5690(105.0f), 200, 307, 30, 0);
    hud_box_frame_draw(0x60, 0x462299DE, (f32)scale_3B5690(71.0f), (f32)scale_3B5690(105.0f), 200.0f, 307.0f);
    left = 251.0f;
    right = 255.0f;
    countdown_draw_digit((u8 *)0, 0x802020D0, 82.0f, 86.0f, left, right);
    countdown_draw_digit((u8 *)0, 0x802020D0, 92.0f, 96.0f, left, right);
    widening = pulse + pulse;
    right = 250.0f - pulse;
    top = 75.0f - pulse * 3.0f;
    bottom = pulse * 3.0f + 103.0f;
    left = (right - 22.0f) - widening;
    countdown_draw_digit((u8 *)seconds_ones, 0x802020D0, top, bottom, left, right);
    right = (left - 2.0f) - pulse;
    countdown_draw_digit((u8 *)seconds_tens, 0x802020D0, top, bottom, (right - 22.0f) - widening, right);
    left = pulse + 258.0f;
    right = (left + 22.0f) + widening;
    countdown_draw_digit((u8 *)hundredths_tens, 0x802020D0, top, bottom, left, right);
    left = (right + 2.0f) + pulse;
    countdown_draw_digit((u8 *)hundredths_ones, 0x802020D0, top, bottom, left, (left + 22.0f) + widening);
}
/* localdecomp:end func_L10_003B57A8 */
