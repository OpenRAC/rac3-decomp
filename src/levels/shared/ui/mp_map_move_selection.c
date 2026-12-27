#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_map_move_selection.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"

/* declared by functions of L39_005DC4C0.c, which this file was cut from */
extern u8 *mp_moby_instances;
extern void moby_level_up(struct Moby *, s32 *, s32 *);
extern struct TeamCodeTable *team_code_table[];
extern struct MpScoreTable mp_score_table;
extern long mp_team_base_index(u8 *);

/* localdecomp:start func_L39_005DD3C0 */
#include "vu0.h"


__asm__(".extern D_L39_0024C400, 16");
extern s32 mp_map_input_delay[2];
extern s32 func_L06_004F7AC8_005DD3C0(s32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern f32 vec_distance_squared(void *, void *);
extern void vec_set_length(void *, void *, f32);


/* Moves the hero's map selection with the direction buttons: picks the team-owned node, or the
   team's base, that lies best in the pressed direction, scoring by distance weighted with the
   angle off that direction. */
void mp_map_move_selection(struct MpMapRatchet *ratchet)
{
    vu0_v4 input_dir;
    vu0_v4 selected_pos;
    vu0_v4 candidate_pos;
    vu0_v4 to_candidate;
    s32 has_input;
    s32 i;
    s32 best_node;
    s32 best_base;
    f32 best_score;
    u32 buttons;

    qzero(&input_dir);
    buttons = ((MpMapRatchetUnk2534 *)ratchet->unk_2534)->buttons;
    if (buttons & 0x4000) {
        input_dir.y = 1.0f;
    } else if (buttons & 0x1000) {
        input_dir.y = -1.0f;
    }
    buttons = ((MpMapRatchetUnk2534 *)ratchet->unk_2534)->buttons;
    if (buttons & 0x8000) {
        input_dir.x = -1.0f;
    } else if (buttons & 0x2000) {
        input_dir.x = 1.0f;
    }
    has_input = 0;
    if (input_dir.x != 0.0f || input_dir.y != 0.0f) {
        has_input = 1;
    }
    qzero(&selected_pos);
    mp_map_selection_position(ratchet, &selected_pos.x, &selected_pos.y);
    if (has_input) {
        mp_map_input_delay[ratchet->unk_24C9] = 10;
    }
    if (!has_input && func_L06_004F7AC8_005DD3C0(((MpMapMoveSelectionView *)ratchet->selection)->unk_C64) == 0) {
        return;
    }
    if (has_input) {
        vec_set_length(&input_dir, &input_dir, 1.0f);
    }
    best_score = 100000.0f;
    best_node = -1;
    best_base = -1;
    for (i = 0; i < 8; i++) {
        struct MpScoreTableTbl *nodes;
        s32 moby_index;
        struct Moby *moby;
        if (i == ((MpMapMoveSelectionView *)ratchet->selection)->unk_C64) {
            continue;
        }
        nodes = mp_score_table.tbl;
        moby_index = nodes->unk_60[i];
        if (moby_index < 0) {
            continue;
        }
        if (nodes->unk_A8[i] != ratchet->team) {
            continue;
        }
        moby = mp_moby_instances + (moby_index << 8);
        if (func_L06_004F7AC8_005DD3C0(i) != 0) {
            continue;
        }
        qzero(&candidate_pos);
        moby_level_up(moby, (s32 *)&candidate_pos.x, (s32 *)&candidate_pos.y);
        vec_sub_ab(&to_candidate, &candidate_pos, &selected_pos);
        vec_set_length(&to_candidate, &to_candidate, 1.0f);
        {
            f32 dot = vec3_dot(&input_dir, &to_candidate);
            if (dot > 0.0f || !has_input) {
                f32 angle = fabs_asm(1.5707964f - fast_asin(dot));
                f32 dist = vec_distance_squared(&selected_pos, &candidate_pos);
                f32 score;
                dist *= 100.0f;
                angle *= 100.0f;
                score = dist + dist * angle;
                if (best_node == -1 || score < best_score) {
                    best_score = score;
                    best_node = i;
                }
            }
        }
    }
    if (((MpMapMoveSelectionView *)ratchet->selection)->unk_C60 == -1) {
        s32 base = ((s32 (*)(u8 *))mp_team_base_index)(ratchet);
        struct Moby *moby = mp_moby_instances + (((struct MpScoreTableTbl *)team_code_table[0])->unk_40[base] << 8);
        qzero(&candidate_pos);
        moby_level_up(moby, (s32 *)&candidate_pos.x, (s32 *)&candidate_pos.y);
        vec_sub_ab(&to_candidate, &candidate_pos, &selected_pos);
        vec_set_length(&to_candidate, &to_candidate, 1.0f);
        {
            f32 dot = vec3_dot(&input_dir, &to_candidate);
            if (dot > 0.0f) {
                f32 angle = fabs_asm(1.5707964f - fast_asin(dot));
                f32 dist = vec_distance_squared(&selected_pos, &candidate_pos);
                f32 score;
                dist *= 100.0f;
                angle *= 100.0f;
                score = dist + dist * angle;
                if (best_node == -1 || score < best_score) {
                    best_base = base;
                    best_node = -1;
                }
            }
        }
    }
    if (func_L06_004F7AC8_005DD3C0(((MpMapMoveSelectionView *)ratchet->selection)->unk_C64) != 0) {
        ((MpMapMoveSelectionView *)ratchet->selection)->unk_C64 = -1;
        ((MpMapMoveSelectionView *)ratchet->selection)->unk_C60 = best_base;
    }
    if (best_node != -1) {
        ((MpMapMoveSelectionView *)ratchet->selection)->unk_C64 = best_node;
        ((MpMapMoveSelectionView *)ratchet->selection)->unk_C60 = -1;
    } else if (best_base != best_node) {
        ((MpMapMoveSelectionView *)ratchet->selection)->unk_C64 = best_node;
        ((MpMapMoveSelectionView *)ratchet->selection)->unk_C60 = best_base;
    }
}
/* localdecomp:end func_L39_005DD3C0 */

/* localdecomp:start func_L39_005DD810 */


extern u8 hero_value_decode_table[];
__asm__(".extern D_001D81C8_sda, 4");
__asm__(".extern D_001D81D8_sda, 1");
extern s32 D_001D81C8_sda[] __attribute__((section(".sdata")));
extern u8 D_001D81D8_sda[] __attribute__((section(".sdata")));
extern s32 mp_sprite_type_id;
extern s32 D_001D5A1C_sda;
__asm__(".extern D_L39_0024C3F8, 16");
extern u8 mp_map_choosing[8];
__asm__(".extern D_L39_0024C420, 16");
__asm__(".extern D_L39_0024C430, 16");
extern u32 mp_map_cursor_pulse_step[2];
extern u32 mp_map_self_pulse_step[2];
extern CardScreenRecheckGuiManager mp_gui_manager;
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern u8 mp_map_neutral_colour[];
extern u8 mp_map_cursor_colour[];
extern u8 mp_map_self_colour[];
extern u8 mp_map_team0_colour[];
extern u8 mp_map_team1_colour[];
extern u8 mp_map_respawn_text_buffers[];
extern u8 mp_map_respawn_format[];
__asm__(".extern D_L39_0024CE20, 32");
extern struct MpHero *mp_player_objects[] __attribute__((section(".sdata")));

extern void mp_map_move_selection(struct MpMapRatchet *);
extern s32 gui_context_index(void);
extern void mp_map_screen_hide(s32);
extern s32 hud_weapon_screen(s32);
extern s32 gui_screen_get_state_mp(void *);
extern struct MpHero *hero_local_get(s32);
extern f32 mp_map_icon_rotation(void *);
extern s32 mp_map_moby_position(s32, s32 *, s32 *);
extern s32 timer_tick(void *);
extern void *gui_manager_init(void *);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 text_get(s32);
extern s32 func_001321C8(f32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 mp_map_is_visible_to_team(void *, s32, s32);
extern struct MpHero *vehicle_get(s32);
extern s32 staging_player_row_count_get(void);
extern s32 func_L06_004F7AC8_005DD810(s32);


/* Decodes the obfuscated value held in the 8 bytes around the given address, using the shared
   key table. Returns 0 when the byte at the address is 0. */
static __inline__ u32 Dec_005DD810(u8 *encoded) {
    MpMapDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*encoded == 0) {
        return 0;
    }
    n = *encoded;
    k = ((u32)encoded - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)encoded;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Decodes an obfuscated 16-bit value at the given address, using the shared key table. Returns 0
   when the byte at the address is 0. */
static __inline__ s16 Dec16_005DD810(u8 *encoded) {
    MpMapDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*encoded == 0) {
        return 0;
    }
    n = *encoded;
    k = ((u32)encoded - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)encoded;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns the GUI element with the given id if its type check accepts it, else 0. */
static __inline__ MpMapGuiElement *Find_005DD810(s32 id) {
    CardScreenRecheckGuiManager *manager;
    MpMapGuiElement *element;
    s32 *base;

    manager = &mp_gui_manager;
    if (manager->unk_04 != 0) {
        base = (s32 *)manager;
    } else {
        base = (s32 *)gui_manager_init(manager);
    }
    element = (MpMapGuiElement *)gui_page_find_element(gui_manager_current_page(base), id);
    return (element != 0 && (*(s32 (**)(void *, s32))(element->vt + 0x10))(element, mp_sprite_type_id) != 0) ? element : 0;
}

/* Places the element just off the given map position, shows it and sets its size. */
static __inline__ void Mark_005DD810(s32 id, f32 x, f32 y) {
    gui_element_set_position(id, x + 0.002f, y + 0.001f);
    gui_element_set_flags(id, 1, 1);
    gui_element_set_size(id, 0.075f, 0.093f);
}

/* Sets the element's size, smaller the more local players there are. */
static __inline__ void Size_005DD810(s32 id) {
    s32 player_count;

    player_count = *mp_local_player_count;
    if (player_count >= 3) {
        gui_element_set_size(id, 0.6f, 0.6f);
    } else if (player_count >= 2) {
        gui_element_set_size(id, 0.8f, 0.8f);
    } else {
        gui_element_set_size(id, 1.0f, 1.0f);
    }
}

/* Update callback of the multiplayer map screen: runs its visibility timer and selection input,
   shows the respawn countdown or prompt, pulses the cursor and own marker, and places and colors
   the node, player and vehicle icons. */
void mp_map_screen_update(void) {
    s32 context;
    struct MpHero *g;
    struct MpHero *self;
    struct MpHero *e;
    struct MpHero *occupant;
    struct MpHero *vehicle;
    s32 id;
    s32 occupant_team;
    s32 selected_base;
    s32 selected_node;
    s32 my_team;
    f32 rotation;
    f32 node_x, node_y, base_x, base_y, icon_x, icon_y, self_x, self_y, player_x, player_y, vehicle_x, vehicle_y;

    context = gui_context_index();
    if (D_001D81C8_sda[context] != 0) {
        D_001D81C8_sda[context]--;
    } else {
        mp_map_screen_hide(-1);
        D_001D81D8_sda[context] = 1;
    }
    if (D_001D81D8_sda[context] != 0) {
        return;
    }
    if (gui_screen_get_state_mp((void *)hud_weapon_screen(context)) != 1) {
        return;
    }
    g = hero_local_get(context);
    if (*(long *)&((MpMapSelection *)g->net_data)->unk_C60 == -1) {
        ((MpMapSelection *)g->net_data)->unk_C60 = ((s32 (*)(u8 *))mp_team_base_index)((u8 *)g);
    }
    if (mp_map_choosing[context] != 0) {
        timer_tick(&mp_map_input_delay[context]);
        if (mp_map_input_delay[context] == 0) {
            mp_map_move_selection((u8 *)g);
        }
        if ((Dec_005DD810(&g->state) ^ 0x90) == 0) {
            gui_element_set_flags(0x50023, 1, 1);
            /* A positive value is a count of frames at 50 per second, shown as seconds. */
            if (Dec16_005DD810(&g->unk_31C[0]) <= 0) {
                gui_element_set_text(0x50023, text_get(0x12A5));
                Size_005DD810(0x50023);
            } else {
                s16 y = Dec16_005DD810(&g->unk_31C[0]);
                u8 *buf = mp_map_respawn_text_buffers + (context << 6);
                s32 v = func_001321C8((f32)y / 50.0f);
                mp_sprintf(buf, mp_map_respawn_format, v, text_get(0x12BD));
                gui_element_set_text(0x50023, (s32)buf);
                Size_005DD810(0x50023);
            }
        } else {
            gui_element_set_flags(0x50023, 1, 0);
        }
        {
        MpMapGuiElement *o = Find_005DD810(0x50007);
        if (o != 0) {
            u32 b = o->unk_3B;
            if (b == 0) {
                mp_map_cursor_pulse_step[context] = 7;
            } else if (b >= 0x80) {
                mp_map_cursor_pulse_step[context] = -7;
            }
            b += mp_map_cursor_pulse_step[context];
            gui_element_set_colour(0x50007, (b << 24) | (mp_map_cursor_colour[2] << 16) |
                                           (mp_map_cursor_colour[1] << 8) | mp_map_cursor_colour[0]);
        }
        }
        selected_node = ((MpMapSelection *)g->net_data)->unk_C64;
        if (selected_node != -1) {
            moby_level_up(mp_moby_instances + (mp_score_table.tbl->unk_60[selected_node] << 8), (s32 *)&node_x, (s32 *)&node_y);
            Mark_005DD810(0x50007, node_x, node_y);
        } else {
            selected_base = ((MpMapSelection *)g->net_data)->unk_C60;
            if (selected_base != -1) {
                moby_level_up(mp_moby_instances + (mp_score_table.tbl->unk_40[selected_base] << 8), (s32 *)&base_x, (s32 *)&base_y);
                Mark_005DD810(0x50007, base_x, base_y);
            }
        }
    } else {
        gui_element_set_flags(0x50023, 1, 0);
        gui_element_set_flags(0x50007, 1, 0);
    }
    {
    MpMapGuiElement *o = Find_005DD810(0x50008);
    if (o != 0) {
        u32 b = o->unk_3B;
        if (b == 0) {
            mp_map_self_pulse_step[context] = 7;
        } else if (b >= 0x80) {
            mp_map_self_pulse_step[context] = -7;
        }
        b += mp_map_self_pulse_step[context];
        gui_element_set_colour(0x50008, (b << 24) | (mp_map_self_colour[2] << 16) |
                                       (mp_map_self_colour[1] << 8) | mp_map_self_colour[0]);
    }
    }
    for (id = 0x5000B; id <= 0x50012; id++) {
        s32 j = id - 0x5000B;
        u32 colour;

        if (mp_map_moby_position(mp_score_table.tbl->unk_60[j], (s32 *)&icon_x, (s32 *)&icon_y)) {
            colour = 0x60000000 | (mp_map_neutral_colour[2] << 16) | (mp_map_neutral_colour[1] << 8) | mp_map_neutral_colour[0];
            if (func_L06_004F7AC8_005DD810(j)) {
                if (D_001D5A1C_sda & 0x10) {
                    colour = 0x60000000 | (mp_map_team0_colour[2] << 16) | (mp_map_team0_colour[1] << 8) | mp_map_team0_colour[0];
                } else {
                    colour = 0x60000000 | (mp_map_team1_colour[2] << 16) | (mp_map_team1_colour[1] << 8) | mp_map_team1_colour[0];
                }
            } else if (mp_score_table.tbl->unk_A8[j] == 0) {
                colour = 0x60000000 | (mp_map_team0_colour[2] << 16) | (mp_map_team0_colour[1] << 8) | mp_map_team0_colour[0];
            } else if (mp_score_table.tbl->unk_A8[j] == 1) {
                colour = 0x60000000 | (mp_map_team1_colour[2] << 16) | (mp_map_team1_colour[1] << 8) | mp_map_team1_colour[0];
            }
            gui_element_set_position(id, icon_x, icon_y);
            gui_element_set_flags(id, 1, 1);
            gui_element_set_size(id, 0.05f, 0.062000003f);
            gui_element_set_colour(id, colour);
        } else {
            gui_element_set_flags(id, 1, 0);
        }
    }
    self = hero_local_get(context);
    if ((struct MpHero *)self->vehicle == 0) {
        moby_level_up((u8 *)self->body_moby, (s32 *)&self_x, (s32 *)&self_y);
    } else {
        moby_level_up((u8 *)((struct MpHero *)self->vehicle)->unk_2D0, (s32 *)&self_x, (s32 *)&self_y);
    }
    gui_element_set_position(0x50008, self_x + 0.0035f, self_y + 0.002f);
    gui_element_set_flags(0x50008, 1, 1);
    gui_element_set_size(0x50008, 0.05f, 0.062000003f);
    my_team = self->team;
    for (id = 0x50013; id <= 0x5001A; id++) {
        s32 j = id - 0x50013;
        s32 visible = 0;
        u32 colour;

        e = mp_player_objects[j];
        if (e != 0 && (struct MpHero *)e->vehicle == 0) {
            visible = mp_map_is_visible_to_team(&e->position, e->team, my_team);
            if (mp_player_objects[j]->team != self->team) {
                if (Dec_005DD810(&mp_player_objects[j]->state_type[0]) == 3) {
                    visible = 0;
                }
            }
            if (visible != 0) {
                u32 alpha = 0x70000000;
                if (mp_player_objects[j]->team == 0) {
                    colour = (mp_map_team0_colour[2] << 16) | (alpha | (mp_map_team0_colour[1] << 8)) | mp_map_team0_colour[0];
                } else {
                    u8 g = mp_map_team1_colour[1]; u8 b = mp_map_team1_colour[2]; colour = (b << 16) | (alpha | (g << 8)) | mp_map_team1_colour[0];
                }
                moby_level_up((u8 *)mp_player_objects[j]->body_moby, (s32 *)&player_x, (s32 *)&player_y);
                gui_element_set_position(id, player_x, player_y);
                gui_element_set_size(id, 0.035f, 0.0434f);
                gui_element_set_colour(id, colour);
                rotation = mp_map_icon_rotation((u8 *)mp_player_objects[j]->body_moby);
                if ((Dec_005DD810(&mp_player_objects[j]->state_type[0]) ^ 0x14) == 0) {
                    gui_element_set_sprite(id, 0xED3B);
                    gui_element_set_rotation(id, 0.0f);
                } else {
                    gui_element_set_sprite(id, 0xED35);
                    gui_element_set_rotation(id, rotation);
                }
            }
        }
        gui_element_set_flags(id, 1, visible);
    }
    for (id = 0x5001B; id <= 0x50022; id++) {
        s32 j = id - 0x5001B;
        s32 visible = 0;
        u32 colour;

        if (j < staging_player_row_count_get()) {
            e = vehicle_get(j);
            vehicle = e;
            if (vehicle != 0 && (*(struct Moby **)&vehicle->unk_2D0)->class_byte != 8 && (*(struct Moby **)&vehicle->unk_2D0)->class_byte != 7) {
                occupant_team = -1;
                occupant = *(struct MpHero **)&vehicle->magnet_mode;
                if (occupant == 0) {
                    occupant = *(struct MpHero **)&vehicle->frames_off_ground;
                }
                if (occupant != 0) {
                    occupant_team = occupant->team;
                }
                visible = mp_map_is_visible_to_team((u8 *)vehicle->unk_2D0 + 0x10, occupant_team, my_team);
                if (visible != 0) {
                    colour = 0x70000000 | (mp_map_neutral_colour[2] << 16) | (mp_map_neutral_colour[1] << 8) | mp_map_neutral_colour[0];
                    if (occupant_team == 0) {
                        colour = 0x70000000 | (mp_map_team0_colour[2] << 16) | (mp_map_team0_colour[1] << 8) | mp_map_team0_colour[0];
                    } else if (occupant_team == 1) {
                        colour = 0x70000000 | (mp_map_team1_colour[2] << 16) | (mp_map_team1_colour[1] << 8) | mp_map_team1_colour[0];
                    }
                    moby_level_up((u8 *)vehicle->unk_2D0, (s32 *)&vehicle_x, (s32 *)&vehicle_y);
                    gui_element_set_position(id, vehicle_x, vehicle_y);
                    gui_element_set_size(id, 0.05f, 0.062000003f);
                    gui_element_set_colour(id, colour);
                    rotation = mp_map_icon_rotation(*(struct Moby **)&vehicle->unk_2D0);
                    gui_element_set_rotation(id, rotation);
                    switch ((*(struct Moby **)&vehicle->unk_2D0)->oclass) {
                    case 0x107C:
                        gui_element_set_sprite(id, 0xED36);
                        break;
                    case 0x107E:
                        gui_element_set_sprite(id, 0xED37);
                        break;
                    case 0x10C2:
                        gui_element_set_sprite(id, 0xED4B);
                        break;
                    }
                }
            }
        }
        gui_element_set_flags(id, 1, visible);
    }
}
/* localdecomp:end func_L39_005DD810 */
