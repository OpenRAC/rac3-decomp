#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L10_003B4698 (src/levels/10_zeldrin_starport/L10_003B4350.c). */
#include "common.h"
extern void func_00385B60(s32);
extern void level_chunk_load(s32, s32);
extern f32 screen_fade_level_starport_us;

/* localdecomp:start func_L10_003B2688 */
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
extern StarportCuboid *cuboids_starport_us;
extern StarportStreamState sound_stream_state_us;
extern StarportHeroView hero_us;
extern StarportPopupBitsView popup_seen_bits_us;
extern u8 hero_position_us[];
extern u8 *hero_pad_us;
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
extern f32 screen_fade_level_starport_us;

extern void func_00399F90(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void level_chunk_load(s32, s32);
extern void func_003BD360(void *);
extern s32 hero_state_get(void);
extern void hero_move_to(void *, s32, f32);
extern void ship_sequence_skip(void);
extern s32 game_mode_in_cutscene(void);
extern void checkpoint_save(void *, void *);
extern void message_show(s32, s32, s32);
extern void func_0039C8A8(s32, s32, s32);
extern s32 func_00388398(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_0039DAE0(s32, s32);
extern void func_0039C710(void);
extern s32 nav_area_list_has_value(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(void *, s32);
extern s32 message_slot_release(s32, s32);
extern void func_00385B60(s32);
extern void progress_flag_set(s32);
extern void help_show(s32, s32);
extern void moby_change_class(void *, s32);
extern s32 level_chunk_is_current_at(void *);
extern void soldier_bot_destroy(void *, s32);
extern void armed_walker_remove_weapon(void *, s32);
extern void ninjabot_die(void *, s32);
extern void *func_003E16B8(void);
extern s32 list_of_four_append(void *, s32);
extern s32 func_003883C8(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 moby_state_entered(void *);
extern void func_0039CBA0(void);
extern s32 snd_queue_command_18(void);
extern void hero_death_done_us(void);
extern void galactic_ranger_shot_expire(void *);
extern void cutscene_burst_emitters_update(void *);
extern void starport_transition_start(void);
extern void screen_fade_to_white(s32, s32);
extern void countdown_timer_draw_us(void);

void starport_countdown_controller_update(StarportMoby *m) {
    StarportCountdownVars *v = (StarportCountdownVars *)m->pvar;
    StarportMoby *q;
    s32 snd;
    s32 n;
    s32 t;
    void *hud;

    if (progress_flags_us[v->w1C + level_current_us * 16] & 0x80) {
        story_flags_us[2] = 1;
        func_00399F90();
    }
    if (progress_flags_us[v->w20 + level_current_us * 16] & 0x80) {
        story_flags_us[0x20] = 1;
        func_00399F90();
        story_flags_us[0x7A] = 1;
        func_00399F90();
    }
    switch (m->state) {
    case 0:
        if ((progress_flags_us[v->w1C + level_current_us * 16] & 0x80) && !(progress_flags_us[v->w20 + level_current_us * 16] & 0x80)) {
            hero_teleport(&cuboids_starport_us[v->w10].pos, &cuboids_starport_us[v->w10].rot, 0, 1);
            if (level_chunk_current_starport_us[0] != 1) {
                level_chunk_load(1, 0);
            }
        }
        m->b95 = 0;
        if (progress_flags_us[v->w20 + level_current_us * 16] & 0x80) {
            for (q = moby_array_base_starport_us; q < moby_array_end_starport_us; q++) {
                if (q->oclass == 0x1C47) {
                    func_003BD360(q);
                }
            }
        }
        m->b30 = 0xFF;
        m->state = 1;
        break;
    case 1:
        if (level_chunk_current_starport_us[0] == 1) {
            if (game_mode_starport_us == 2) {
                moby_array_base_starport_us[v->w28].h34 |= 2;
                if (D_L10_001E5FB0[0] == 2) {
                    StarportMoby *a = &moby_array_base_starport_us[v->w28];
                    u8 *av;
                    a->b31 = 1;
                    a->h34 &= ~1;
                    av = a->pvar;
                    *(Q_3B4698 *)((u8 *)a + 0x10) = *(Q_3B4698 *)(av + 0x70);
                    *(Q_3B4698 *)((u8 *)a + 0xF0) = *(Q_3B4698 *)(av + 0x80);
                    hero_teleport(&cuboids_starport_us[v->w10].pos, &cuboids_starport_us[v->w10].rot, 0x74, 1);
                } else {
                    moby_array_base_starport_us[v->w28].h34 |= 1;
                    moby_array_base_starport_us[v->w28].b31 = 0;
                    moby_array_base_starport_us[v->w28].h34 &= ~2;
                }
            } else {
                if (hero_us.f35C == &moby_array_base_starport_us[v->w28]) {
                    if (hero_state_get() != 0x74 && !(progress_flags_us[v->w1C + level_current_us * 16] & 0x80)) {
                        hero_move_to(&moby_array_base_starport_us[v->w28].pos, 0, 1.5707964f);
                    }
                }
                moby_array_base_starport_us[v->w28].h34 &= ~1;
                moby_array_base_starport_us[v->w28].b31 = 1;
            }
            if (game_mode_starport_us == 6) {
                if ((progress_flags_us[v->w1C + level_current_us * 16] & 0x80) && !(progress_flags_us[v->w20 + level_current_us * 16] & 0x80)) {
                    ship_sequence_skip();
                }
            }
        }
        if (game_mode_in_cutscene() == 0 && game_mode_starport_us != 6) {
            if (screen_fade_level_starport_us <= 0.01f) {
                if (starport_teleport_pending_us == 1) {
                    checkpoint_save(&cuboids_starport_us[v->w04].pos, &cuboids_starport_us[v->w04].rot);
                    message_show(0x25A, 0x5A, 0);
                } else if (starport_teleport_pending_us == 2) {
                    checkpoint_save(&cuboids_starport_us[v->w84].pos, &cuboids_starport_us[v->w84].rot);
                    message_show(0x25A, 0x5A, 0);
                }
                starport_teleport_pending_us = 0;
            }
            if (level_chunk_current_starport_us[0] == 0) {
                if (sound_stream_state_us.h48 != v->w74) {
                    sound_stream_state_us.h4E = 5;
                    func_0039C8A8(v->w74, 1, 0x400);
                }
            } else if (level_chunk_current_starport_us[0] == 1) {
                if (progress_flags_us[v->w1C + level_current_us * 16] & 0x80) {
                    if (sound_stream_state_us.h48 != v->w7C) {
                        sound_stream_state_us.h4E = 5;
                        func_0039C8A8(v->w7C, 0, 0x400);
                    }
                } else {
                    if (sound_stream_state_us.h48 != v->w78) {
                        sound_stream_state_us.h4E = 5;
                        func_0039C8A8(v->w78, 1, 0x400);
                    }
                }
            }
            func_00388398(&starport_voice_line_timer_us);
            if (m->b95 == 0) {
                if (sound_stream_state_us.w6C == 0 && sound_stream_state_us.w24 == -1 && sound_stream_state_us.w94 == 0) {
                    snd = -1;
                    if (!(progress_flags_us[v->w80 + level_current_us * 16] & 0x80)) {
                        if (func_0037E0F0(hero_position_us, v->w6C, 0)) {
                            snd = v->w64;
                            v->w6C = -1;
                        } else if (func_0037E0F0(hero_position_us, v->w70, 0)) {
                            snd = v->w68;
                            v->w70 = -1;
                        }
                    }
                    if (snd == -1 && starport_voice_line_timer_us == 0 && level_chunk_current_starport_us[0] == 0) {
                        if (starport_voice_line_index_us < 8) {
                            if (starport_voice_line_index_us == 0) {
                                snd = v->w4C;
                            } else {
                                snd = v->a30[starport_voice_line_index_us - 1];
                            }
                        } else {
                            snd = v->a50[starport_voice_line_index_us - 8];
                        }
                        if (++starport_voice_line_index_us >= 13) {
                            starport_voice_line_index_us = 0;
                        }
                        starport_voice_line_timer_us = starport_voice_line_delay_us;
                    }
                    if (snd != -1) {
                        func_0039DAE0((snd & 0x3FFF) + 2000, 0);
                        m->b95 = 1;
                    }
                }
            } else if (m->b95 == 1) {
                if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 7000) {
                    func_0039C710();
                    m->b95 = 0;
                }
            }
            if (!(progress_flags_us[v->w1C + level_current_us * 16] & 0x80)) {
                if (nav_area_list_has_value(hero_us.w25C0, v->w00)) {
                    if (popup_seen_bits_us.w98 & 0x4000000) {
                        message_slot_show(0, 4, 0x855, 1, 0, 0, 0);
                        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
                            if (message_slot_owner_starport_us[0] == 4) {
                                if (popup_seen_bits_us.w9C >= 0) {
                                    starport_transition_start();
                                    {
                                        StarportMoby *o = &moby_array_base_starport_us[v->w18];
                                        moby_set_triggered(o, 1);
                                        o->b30 = 0xFF;
                                        o->h34 &= ~2;
                                        o->update(o);
                                    }
                                } else {
                                    hero_teleport(&cuboids_starport_us[v->w04].pos, &cuboids_starport_us[v->w04].rot, 0, 1);
                                    message_slot_release(0, 4);
                                    if (level_chunk_current_starport_us[0] != 1) {
                                        func_00385B60(10);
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
            if (nav_area_list_has_value(hero_us.w25C0, v->w08)) {
                if (progress_flags_us[v->w1C + level_current_us * 16] & 0x80) {
                    story_flags_us[0x20] = 1;
                    func_00399F90();
                    story_flags_us[0x7A] = 1;
                    func_00399F90();
                    progress_flag_set(v->w20);
                    starport_transition_start();
                    {
                        StarportMoby *o = &moby_array_base_starport_us[v->w2C];
                        moby_set_triggered(o, 1);
                        o->b30 = 0xFF;
                        o->h34 &= ~2;
                        o->update(o);
                    }
                } else {
                    message_slot_show(0, 4, 0x855, 1, 0, 0, 0);
                    if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
                        if (message_slot_owner_starport_us[0] == 4) {
                            hero_teleport(&cuboids_starport_us[v->w0C].pos, &cuboids_starport_us[v->w0C].rot, 0, 1);
                            message_slot_release(0, 4);
                            if (level_chunk_current_starport_us[0] != 0) {
                                func_00385B60(10);
                                screen_fade_level_starport_us = 1.0f;
                                level_chunk_load(0, 0);
                                starport_teleport_pending_us = 2;
                            }
                        }
                    }
                }
            }
            if (!(progress_flags_us[v->w1C + level_current_us * 16] & 0x80)) {
                break;
            }
            if (progress_flags_us[v->w20 + level_current_us * 16] & 0x80) {
                break;
            }
            if (v->h16 == 0) {
                if (!(D_001A8588[0] & (1 << level_current_us))) {
                    help_show(0xCF7, 0x9E);
                }
                v->h16 = (f32)v->h14 * 60.0f;
                moby_change_class(&moby_array_base_starport_us[v->w24], 0x1647);
                {
                    StarportMoby *r = &moby_array_base_starport_us[v->w28];
                    u8 *rv;
                    v->w24 = -1;
                    rv = r->pvar;
                    rv[0x9F] = 1;
                    *(Q_3B4698 *)((u8 *)r + 0x10) = cuboids_starport_us[*(s32 *)(rv + 0x90)].pos;
                    *(Q_3B4698 *)((u8 *)r + 0xF0) = cuboids_starport_us[*(s32 *)(rv + 0x90)].rot;
                    r->state = 5;
                    *(s32 *)(rv + 8) = 0;
                }
                for (q = moby_array_base_starport_us; q < moby_array_end_starport_us; q++) {
                    if (q->oclass == 0x1625 && level_chunk_is_current_at(&q->pos)) {
                        u8 *pa = q->pvar;
                        if (*(s32 *)(pa + 0x3C8)) {
                            *(s32 *)(pa + 0x3C8) = 0;
                            q->h34 &= ~2;
                            q->h34 &= ~4;
                            if (*(s32 *)(pa + 0x3A4) == -1) {
                                q->h34 &= ~0x41;
                                q->h34 |= q->pclass->h44 & 0x1000;
                                q->w98 = q->pclass->w10;
                                (*(StarportMoby **)(pa + 0x3EC))->h34 &= ~0x41;
                                (*(StarportMoby **)(pa + 0x3EC))->h34 |= (*(StarportMoby **)(pa + 0x3EC))->pclass->h44 & 0x1000;
                                (*(StarportMoby **)(pa + 0x3EC))->w98 = (*(StarportMoby **)(pa + 0x3EC))->pclass->w10;
                                (*(StarportMoby **)(pa + 0x3EC))->h34 &= ~2;
                                (*(StarportMoby **)(pa + 0x3EC))->h34 &= ~4;
                            }
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            soldier_bot_destroy(q, 1);
                            func_003BD360(q);
                        }
                    } else if (q->oclass == 0x1612 && level_chunk_is_current_at(&q->pos)) {
                        u8 *pb = q->pvar;
                        if (*(s32 *)(pb + 0x33C)) {
                            *(s32 *)(pb + 0x33C) = 0;
                            q->state = 1;
                            q->b95 = 0;
                            q->h34 &= ~0x41;
                            q->h34 |= q->pclass->h44 & 0x1000;
                            q->w98 = q->pclass->w10;
                            (*(StarportMoby **)(pb + 0x2DC))->h34 &= ~0x41;
                            (*(StarportMoby **)(pb + 0x2DC))->h34 |= (*(StarportMoby **)(pb + 0x2DC))->pclass->h44 & 0x1000;
                            (*(StarportMoby **)(pb + 0x2DC))->w98 = (*(StarportMoby **)(pb + 0x2DC))->pclass->w10;
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            armed_walker_remove_weapon(q, 1);
                            func_003BD360(q);
                        }
                    } else if (q->oclass == 0x1619 && level_chunk_is_current_at(&q->pos)) {
                        u8 *pc = q->pvar;
                        if (*(s32 *)(pc + 0x958)) {
                            *(s32 *)(pc + 0x958) = 0;
                            q->state = 1;
                            q->b95 = 0;
                            q->h34 &= ~0x41;
                            q->h34 |= q->pclass->h44 & 0x1000;
                            q->w98 = q->pclass->w10;
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            ninjabot_die(q, 1);
                            func_003BD360(q);
                        }
                    } else if (q->oclass == 0xB && level_chunk_is_current_at(&q->pos)) {
                        if (*(void **)(q->pvar + 0xC)) {
                            func_003BD360(*(void **)(q->pvar + 0xC));
                        }
                        func_003BD360(q);
                    }
                }
            }
            starport_countdown_frames_us = v->h16;
            if (gui_manager_starport_us[1] != 0) {
                hud = gui_manager_starport_us;
            } else {
                hud = func_003E16B8();
            }
            list_of_four_append(hud, (s32)countdown_timer_draw_us);
            if (func_003883C8(&v->h16)) {
                moby_set_state(m, 2, -1);
                break;
            }
            t = v->h16;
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
                cutscene_burst_emitters_update(m);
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
            func_0039CBA0();
            snd_queue_command_18();
            screen_fade_to_white(15, 120);
            hero_death_done_us();
        }
        break;
    }
}
/* localdecomp:end func_L10_003B2688 */
