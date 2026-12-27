#include "common.h"
#include "structs/globals_vehicles.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern u8 *mp_moby_instances_us;
extern void moby_level_up(u8 *, s32 *, s32 *);
typedef struct {
    u8 pad40[0x40];
    s32 unk_40[8];
    s32 unk_60[8];
    u8 pad80[0x28];
    s32 unk_A8[8];
} S_005DD290_e;
typedef struct {
    u8 pad[0x20C];
    S_005DD290_e *unk_20C;
} S_005DD290_t;
extern S_005DD290_t D_L39_00352A40;
extern long mp_team_base_index(u8 *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/ui_types.h"
#include "structs/gui.h"
extern s32 D_L39_0024C500_005DB268[2];

/* localdecomp:start func_L39_005DB268 */


extern u8 hero_value_decode_table_us[];
__asm__(".extern D_001D8180_sda, 4");
__asm__(".extern D_001D8190_sda, 1");
extern s32 D_001D8180_sda[] __attribute__((section(".sdata")));
extern u8 D_001D8190_sda[] __attribute__((section(".sdata")));
extern s32 D_001DA5F0_sda_005DB268;
extern s32 D_001D5A1C_sda_005DB268;
__asm__(".extern D_L39_0024C4F8_005DB268, 16");
extern u8 D_L39_0024C4F8_005DB268[8];
__asm__(".extern D_L39_0024C520_005DB268, 16");
__asm__(".extern D_L39_0024C530, 16");
extern u32 D_L39_0024C520_005DB268[2];
extern u32 mp_map_self_pulse_step_us[2];
extern CardScreenRecheckGuiManager mp_gui_manager_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
extern u8 mp_map_neutral_colour_us[];
extern u8 mp_map_cursor_colour_us[];
extern u8 mp_map_self_colour_us[];
extern u8 mp_map_team0_colour_us[];
extern u8 mp_map_team1_colour_us[];
extern u8 D_L39_002B59B0_005DB268[];
extern u8 mp_map_respawn_format_us[];
__asm__(".extern D_L39_0024CF20, 32");
extern struct MpHero *mp_player_objects_us[] __attribute__((section(".sdata")));

extern void mp_map_move_selection_us(u8 *);
extern s32 gui_context_index(void);
extern void mp_map_screen_hide(s32);
extern s32 hud_weapon_screen(s32);
extern s32 func_L39_0060DD90_005DB268(void *);
extern struct MpHero *hero_local_get_us(s32);
extern f32 mp_map_icon_rotation(void *);
extern s32 mp_map_moby_position(s32, s32 *, s32 *);
extern s32 timer_tick_us(void *);
extern void *gui_manager_init_us(void *);
extern s32 gui_manager_current_page_us(void *);
extern s32 gui_page_find_element_us(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 text_get_us(s32);
extern s32 func_001321C8(f32);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern s32 mp_map_is_visible_to_team(void *, s32, s32);
extern struct MpVehicles *vehicle_get(s32);
extern s32 staging_player_row_count_get(void);
extern s32 func_L08_004EA298_005DB268(s32);


static __inline__ u32 Dec_005DD810(u8 *q) {
    MpMapDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Decodes an obfuscated 16-bit value at the given address, using the shared key table. */
static __inline__ s16 Dec16_005DD810(u8 *q) {
    MpMapDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns the GUI element with the given id if its type check accepts it, else 0. */
static __inline__ MpMapGuiElement *Find_005DD810(s32 id) {
    CardScreenRecheckGuiManager *q;
    MpMapGuiElement *p;
    s32 *base;

    q = &mp_gui_manager_us;
    if (q->unk_04 != 0) {
        base = (s32 *)q;
    } else {
        base = gui_manager_init_us(q);
    }
    p = (MpMapGuiElement *)gui_page_find_element_us(gui_manager_current_page_us(base), id);
    return (p != 0 && (((struct GuiElementMethods *) p->vt)->is_kind)(p, D_001DA5F0_sda_005DB268) != 0) ? p : 0;
}

/* Places the element just off the given map position, shows it and sets its size. */
static __inline__ void Mark_005DD810(s32 id, f32 x, f32 y) {
    gui_element_set_position(id, x + 0.002f, y + 0.001f);
    gui_element_set_flags(id, 1, 1);
    gui_element_set_size(id, 0.075f, 0.093f);
}

/* Sets the element's size, smaller the more local players there are. */
static __inline__ void Size_005DD810(s32 id) {
    s32 lv;

    lv = *mp_local_player_count_us;
    if (lv >= 3) {
        gui_element_set_size(id, 0.6f, 0.6f);
    } else if (lv >= 2) {
        gui_element_set_size(id, 0.8f, 0.8f);
    } else {
        gui_element_set_size(id, 1.0f, 1.0f);
    }
}

/* Update callback of the multiplayer map screen: runs its visibility timer and selection input,
   shows the respawn countdown or prompt, pulses the cursor and own marker, and places and colors
   the node, player and vehicle icons. */
void mp_map_screen_update_us(void) {
    s32 i;
    struct MpHero *g;
    struct MpHero *g2;
    struct MpHero *e;
    struct MpHero *e2;
    struct MpHero *nv;
    s32 id;
    s32 k;
    s32 c;
    s32 idx;
    s32 fp;
    f32 f;
    f32 v10, v14, v18, v1C, v20, v24, v28, v2C, v30, v34, v38, v3C;

    i = gui_context_index();
    if (D_001D8180_sda[i] != 0) {
        D_001D8180_sda[i]--;
    } else {
        mp_map_screen_hide(-1);
        D_001D8190_sda[i] = 1;
    }
    if (D_001D8190_sda[i] != 0) {
        return;
    }
    if (func_L39_0060DD90_005DB268((void *)hud_weapon_screen(i)) != 1) {
        return;
    }
    g = hero_local_get_us(i);
    if (*(long *)&((MpMapSelection *)g->net_data)->unk_C60 == -1) {
        ((MpMapSelection *)g->net_data)->unk_C60 = ((s32 (*)(u8 *))mp_team_base_index)((u8 *)g);
    }
    if (D_L39_0024C4F8_005DB268[i] != 0) {
        timer_tick_us(&D_L39_0024C500_005DB268[i]);
        if (D_L39_0024C500_005DB268[i] == 0) {
            mp_map_move_selection_us((u8 *)g);
        }
        if ((Dec_005DD810(&g->state) ^ 0x90) == 0) {
            gui_element_set_flags(0x50023, 1, 1);
            if (Dec16_005DD810(&g->unk_31C[0]) <= 0) {
                gui_element_set_text(0x50023, text_get_us(0x12A5));
                Size_005DD810(0x50023);
            } else {
                s16 y = Dec16_005DD810(&g->unk_31C[0]);
                u8 *buf = D_L39_002B59B0_005DB268 + (i << 6);
                s32 v = func_001321C8((f32)y / 60.0f);
                mp_sprintf_us(buf, mp_map_respawn_format_us, v, text_get_us(0x12BD));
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
                D_L39_0024C520_005DB268[i] = 7;
            } else if (b >= 0x80) {
                D_L39_0024C520_005DB268[i] = -7;
            }
            b += D_L39_0024C520_005DB268[i];
            gui_element_set_colour(0x50007, (b << 24) | (mp_map_cursor_colour_us[2] << 16) |
                                           (mp_map_cursor_colour_us[1] << 8) | mp_map_cursor_colour_us[0]);
        }
        }
        idx = ((MpMapSelection *)g->net_data)->unk_C64;
        if (idx != -1) {
            moby_level_up(mp_moby_instances_us + (D_L39_00352A40.unk_20C->unk_60[idx] << 8), (s32 *)&v10, (s32 *)&v14);
            Mark_005DD810(0x50007, v10, v14);
        } else {
            c = ((MpMapSelection *)g->net_data)->unk_C60;
            if (c != -1) {
                moby_level_up(mp_moby_instances_us + (D_L39_00352A40.unk_20C->unk_40[c] << 8), (s32 *)&v18, (s32 *)&v1C);
                Mark_005DD810(0x50007, v18, v1C);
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
            mp_map_self_pulse_step_us[i] = 7;
        } else if (b >= 0x80) {
            mp_map_self_pulse_step_us[i] = -7;
        }
        b += mp_map_self_pulse_step_us[i];
        gui_element_set_colour(0x50008, (b << 24) | (mp_map_self_colour_us[2] << 16) |
                                       (mp_map_self_colour_us[1] << 8) | mp_map_self_colour_us[0]);
    }
    }
    for (id = 0x5000B; id <= 0x50012; id++) {
        s32 j = id - 0x5000B;
        u32 col;

        if (mp_map_moby_position(D_L39_00352A40.unk_20C->unk_60[j], (s32 *)&v20, (s32 *)&v24)) {
            col = 0x60000000 | (mp_map_neutral_colour_us[2] << 16) | (mp_map_neutral_colour_us[1] << 8) | mp_map_neutral_colour_us[0];
            if (func_L08_004EA298_005DB268(j)) {
                if (D_001D5A1C_sda_005DB268 & 0x10) {
                    col = 0x60000000 | (mp_map_team0_colour_us[2] << 16) | (mp_map_team0_colour_us[1] << 8) | mp_map_team0_colour_us[0];
                } else {
                    col = 0x60000000 | (mp_map_team1_colour_us[2] << 16) | (mp_map_team1_colour_us[1] << 8) | mp_map_team1_colour_us[0];
                }
            } else if (D_L39_00352A40.unk_20C->unk_A8[j] == 0) {
                col = 0x60000000 | (mp_map_team0_colour_us[2] << 16) | (mp_map_team0_colour_us[1] << 8) | mp_map_team0_colour_us[0];
            } else if (D_L39_00352A40.unk_20C->unk_A8[j] == 1) {
                col = 0x60000000 | (mp_map_team1_colour_us[2] << 16) | (mp_map_team1_colour_us[1] << 8) | mp_map_team1_colour_us[0];
            }
            gui_element_set_position(id, v20, v24);
            gui_element_set_flags(id, 1, 1);
            gui_element_set_size(id, 0.05f, 0.062000003f);
            gui_element_set_colour(id, col);
        } else {
            gui_element_set_flags(id, 1, 0);
        }
    }
    g2 = hero_local_get_us(i);
    if (g2->vehicle == 0) {
        moby_level_up((u8 *)g2->body_moby, (s32 *)&v28, (s32 *)&v2C);
    } else {
        moby_level_up((u8 *)((struct MpVehicles *)g2->vehicle)->moby, (s32 *)&v28, (s32 *)&v2C);
    }
    gui_element_set_position(0x50008, v28 + 0.0035f, v2C + 0.002f);
    gui_element_set_flags(0x50008, 1, 1);
    gui_element_set_size(0x50008, 0.05f, 0.062000003f);
    fp = g2->team;
    for (id = 0x50013; id <= 0x5001A; id++) {
        s32 j = id - 0x50013;
        s32 t = 0;
        u32 col;

        e = mp_player_objects_us[j];
        if (e != 0 && e->vehicle == 0) {
            t = mp_map_is_visible_to_team(&e->position, e->team, fp);
            if (mp_player_objects_us[j]->team != g2->team) {
                if (Dec_005DD810(&mp_player_objects_us[j]->state_type[0]) == 3) {
                    t = 0;
                }
            }
            if (t != 0) {
                u32 alpha = 0x70000000;
                if (mp_player_objects_us[j]->team == 0) {
                    col = (mp_map_team0_colour_us[2] << 16) | (alpha | (mp_map_team0_colour_us[1] << 8)) | mp_map_team0_colour_us[0];
                } else {
                    u8 g = mp_map_team1_colour_us[1]; u8 b = mp_map_team1_colour_us[2]; col = (b << 16) | (alpha | (g << 8)) | mp_map_team1_colour_us[0];
                }
                moby_level_up((u8 *)mp_player_objects_us[j]->body_moby, (s32 *)&v30, (s32 *)&v34);
                gui_element_set_position(id, v30, v34);
                gui_element_set_size(id, 0.035f, 0.0434f);
                gui_element_set_colour(id, col);
                f = mp_map_icon_rotation((u8 *)mp_player_objects_us[j]->body_moby);
                if ((Dec_005DD810(&mp_player_objects_us[j]->state_type[0]) ^ 0x14) == 0) {
                    gui_element_set_sprite(id, 0xED3B);
                    gui_element_set_rotation(id, 0.0f);
                } else {
                    gui_element_set_sprite(id, 0xED35);
                    gui_element_set_rotation(id, f);
                }
            }
        }
        gui_element_set_flags(id, 1, t);
    }
    for (id = 0x5001B; id <= 0x50022; id++) {
        s32 j = id - 0x5001B;
        s32 t = 0;
        u32 col;

        if (j < staging_player_row_count_get()) {
            e = vehicle_get(j);
            nv = e;
            if (nv != 0 && (*(struct Moby **)&nv->ground_frames)->class_byte != 8 && (*(struct Moby **)&nv->ground_frames)->class_byte != 7) {
                k = -1;
                e2 = *(struct MpHero **)&nv->magnet_mode;
                if (e2 == 0) {
                    e2 = *(struct MpHero **)&nv->frames_off_ground;
                }
                if (e2 != 0) {
                    k = e2->team;
                }
                t = mp_map_is_visible_to_team((u8 *)nv->ground_frames + 0x10, k, fp);
                if (t != 0) {
                    col = 0x70000000 | (mp_map_neutral_colour_us[2] << 16) | (mp_map_neutral_colour_us[1] << 8) | mp_map_neutral_colour_us[0];
                    if (k == 0) {
                        col = 0x70000000 | (mp_map_team0_colour_us[2] << 16) | (mp_map_team0_colour_us[1] << 8) | mp_map_team0_colour_us[0];
                    } else if (k == 1) {
                        col = 0x70000000 | (mp_map_team1_colour_us[2] << 16) | (mp_map_team1_colour_us[1] << 8) | mp_map_team1_colour_us[0];
                    }
                    moby_level_up((u8 *)nv->ground_frames, (s32 *)&v38, (s32 *)&v3C);
                    gui_element_set_position(id, v38, v3C);
                    gui_element_set_size(id, 0.05f, 0.062000003f);
                    gui_element_set_colour(id, col);
                    f = mp_map_icon_rotation(*(struct Moby **)&nv->ground_frames);
                    gui_element_set_rotation(id, f);
                    switch ((*(struct Moby **)&nv->ground_frames)->oclass) {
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
        gui_element_set_flags(id, 1, t);
    }
}
/* localdecomp:end func_L39_005DB268 */
