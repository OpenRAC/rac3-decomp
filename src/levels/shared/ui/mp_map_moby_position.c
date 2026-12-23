#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_map_moby_position.h"

/* localdecomp:start func_L39_005DC4C0 */
extern u8 *mp_moby_instances;
extern void moby_level_up(u8 *, s32 *, s32 *);

/* Gives the map screen position of the moby with the given index. Returns 0, with the position
   zeroed, when the index is negative. */
s32 mp_map_moby_position(s32 moby_index, s32 *out_x, s32 *out_y) {
    s32 found;

    *out_x = 0;
    found = 0;
    *out_y = 0;
    if (moby_index >= 0) {
        found = 1;
        moby_level_up(mp_moby_instances + (moby_index << 8), out_x, out_y);
    }
    return found;
}
/* localdecomp:end func_L39_005DC4C0 */

/* localdecomp:start func_L39_005DC508 */
typedef struct {
    u8 pad60[0x60];
    s32 f60[8];
    u8 pad80[0x28];
    s32 fA8[8];
} S_005DC508_e;

typedef struct {
    u8 pad[0x20C];
    S_005DC508_e *f20C;
} S_005DC508_t;

extern S_005DC508_t mp_score_table_005DC508;
extern u8 *mp_moby_instances;
extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern f32 vec_distance_squared(void *, void *);

/* Returns whether something of the given team at this position appears on the viewing team's
   map: always for its own team, otherwise only within 35 units of a hero of that team or 50
   units of a node the team owns. */
s32 mp_map_is_visible_to_team(void *position, s32 team, s32 viewer_team) {
    s32 visible;
    s32 i;
    s32 j;

    visible = team == viewer_team;
    if (visible == 0) {
        for (j = 0; j < 8; j++) {
            u8 *ratchet = mp_player_objects[j];
            if (ratchet != 0 && *(s32 *)(ratchet + 0x2548) == viewer_team) {
                if (vec_distance_squared(ratchet + 0xA0, position) < 1225.0f) {
                    visible = 1;
                    break;
                }
            }
        }
        for (i = 0; i < 8; i++) {
            if (mp_score_table_005DC508.f20C->f60[i] >= 0 && mp_score_table_005DC508.f20C->fA8[i] == viewer_team) {
                if (vec_distance_squared(mp_moby_instances + (mp_score_table_005DC508.f20C->f60[i] << 8) + 0x10, position) < 2500.0f) {
                    visible = 1;
                    break;
                }
            }
        }
    }
    return visible;
}
/* localdecomp:end func_L39_005DC508 */

/* localdecomp:start func_L39_005DC648 */
typedef struct {
    u8 p0[0x40]; s32 f40; s32 f44; u8 p48[0x18]; s32 f60[8]; u8 p80[8]; s32 f88; s32 f8C;
} S_005DC648_inner;
typedef struct { u8 p0[0x20C]; S_005DC648_inner *f20C; } S_005DC648_t;
typedef struct { u8 p0[8]; struct { u8 p0[0x10]; s32 (*f10)(void *, s32); } *f8; u8 p0C[0x44]; s32 f50; } S_005DC648_obj;
typedef struct { u8 p0[4]; s32 f4; u8 p8[8]; } S_005DC648_g;
typedef struct { u8 r, g, b, a; u8 pad[12]; } S_005DC648_c;

extern S_005DC648_t mp_score_table_005DC648;
extern S_005DC648_g mp_gui_manager[];
extern u8 mp_map_image_colour[];
extern u8 mp_map_cursor_colour[];
extern u8 mp_map_self_colour[];
extern u8 mp_map_team0_colour[];
extern u8 mp_map_team1_colour[];
extern u8 mp_map_open;
extern s32 mp_sprite_type_id;

extern s32 image_unpacker_get(s32);
extern s32 image_unpacker_set_source_mp(s32, s32, s32);
extern s32 mp_gui_image_buffer_get(s32);
extern s32 func_L01_004D2110(s32);
extern s32 gui_l01_container_create(s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, u32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void *gui_manager_init();
extern void *gui_manager_current_page(void *);
extern S_005DC648_obj *gui_page_find_element(void *, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_screen_set_state(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern f32 mp_map_moby_icon_rotation(s32);
extern s32 mp_map_moby_position(s32, s32 *, s32 *);
extern s32 mp_map_screen_hide(s32);

/* Start callback of the multiplayer map screen: creates its containers, background, texts and
   the icons for the two bases, eight nodes, eight players and eight vehicles, then hides it. */
void mp_map_screen_start(s32 screen) {
    f32 base0_x, base0_y, base1_x, base1_y, node_x, node_y;
    S_005DC648_obj *element;
    void *g;
    S_005DC648_g *list;
    s32 i;

    image_unpacker_set_source_mp(image_unpacker_get(0), mp_gui_image_buffer_get(0), 0);
    mp_map_open = 1;
    func_L01_004D2110(1);
    image_unpacker_set_source_mp(image_unpacker_get(0), mp_gui_image_buffer_get(0), 0);
    gui_l01_container_create(0x50000);
    gui_container_create(0x50001);
    gui_container_create(0x50002);
    gui_container_create(0x50003);
    gui_container_create(0x50004);
    gui_container_create(0x50005);
    gui_create_sprite(0x50006);
    gui_create_sprite(0x50007);
    gui_create_sprite(0x50009);
    gui_create_sprite(0x5000A);
    gui_create_sprite(0x5000B);
    gui_create_sprite(0x5000C);
    gui_create_sprite(0x5000D);
    gui_create_sprite(0x5000E);
    gui_create_sprite(0x5000F);
    gui_create_sprite(0x50010);
    gui_create_sprite(0x50011);
    gui_create_sprite(0x50012);
    gui_create_sprite(0x50008);
    gui_create_sprite(0x50013);
    gui_create_sprite(0x50014);
    gui_create_sprite(0x50015);
    gui_create_sprite(0x50016);
    gui_create_sprite(0x50017);
    gui_create_sprite(0x50018);
    gui_create_sprite(0x50019);
    gui_create_sprite(0x5001A);
    gui_create_sprite(0x5001B);
    gui_create_sprite(0x5001C);
    gui_create_sprite(0x5001D);
    gui_create_sprite(0x5001E);
    gui_create_sprite(0x5001F);
    gui_create_sprite(0x50020);
    gui_create_sprite(0x50021);
    gui_create_sprite(0x50022);
    gui_create_text(0x50023);
    gui_create_text(0x50024);
    gui_element_set_position(0x50006, 0.5f, 0.52f);
    gui_element_set_colour(0x50006, (mp_map_image_colour[3] << 24) | (mp_map_image_colour[2] << 16) | (mp_map_image_colour[1] << 8) | mp_map_image_colour[0]);
    gui_element_set_size(0x50006, 0.8f, 0.7f);
    list = mp_gui_manager;
    if (list->f4) g = list;
    else g = gui_manager_init();
    element = gui_page_find_element(gui_manager_current_page(g), 0x50006);
    if (element == 0 || element->f8->f10(element, mp_sprite_type_id) == 0) {
        element = 0;
    }
    element->f50 = image_unpacker_get(0);
    gui_element_set_sprite(0x50006, 1);
    gui_element_set_text(0x50023, text_get(0x12A5));
    gui_element_set_text(0x50024, text_get(0x12A6));
    gui_element_set_colour(0x50023, 0x8066CCFF);
    gui_element_set_colour(0x50024, 0x8066CCFF);
    gui_element_set_position(0x50023, 0.5f, 0.9f);
    gui_element_set_position(0x50024, 0.5f, 0.14f);
    gui_element_set_flags(0x50023, 1, 0);
    gui_element_set_flags(0x50024, 1, 0);
    gui_element_set_flags(0x50023, 0x40, 1);
    gui_element_set_flags(0x50024, 0x40, 1);
    gui_element_set_position(0x50007, 0.0f, 0.0f);
    gui_element_set_colour(0x50007, (mp_map_cursor_colour[3] << 24) | (mp_map_cursor_colour[2] << 16) | (mp_map_cursor_colour[1] << 8) | mp_map_cursor_colour[0]);
    gui_element_set_size(0x50007, 0.075f, 0.093f);
    gui_element_set_sprite(0x50007, 0xED1C);
    gui_element_set_flags(0x50007, 1, 1);
    gui_element_set_position(0x50008, 0.0f, 0.0f);
    gui_element_set_colour(0x50008, (mp_map_self_colour[3] << 24) | (mp_map_self_colour[2] << 16) | (mp_map_self_colour[1] << 8) | mp_map_self_colour[0]);
    gui_element_set_size(0x50008, 0.05f, 0.062000003f);
    gui_element_set_sprite(0x50008, 0xED1C);
    gui_element_set_flags(0x50008, 1, 1);
    mp_map_moby_position(mp_score_table_005DC648.f20C->f40, (s32 *)&base0_x, (s32 *)&base0_y);
    gui_element_set_position(0x50009, base0_x, base0_y);
    gui_element_set_size(0x50009, 0.05f, 0.062000003f);
    gui_element_set_flags(0x50009, 1, 1);
    gui_element_set_flags(0x50009, 0x40, 1);
    gui_element_set_shadow_offset(0x50009, 0.002f, 0.002f);
    gui_l01_element_set_alignment(0x50009, 3, 3);
    gui_element_set_sprite(0x50009, 0xED33);
    gui_element_set_rotation(0x50009, mp_map_moby_icon_rotation(mp_score_table_005DC648.f20C->f40));
    if (mp_score_table_005DC648.f20C->f88 == 0) {
        gui_element_set_colour(0x50009, 0x60000000 | (mp_map_team0_colour[2] << 16) | (mp_map_team0_colour[1] << 8) | mp_map_team0_colour[0]);
    } else {
        gui_element_set_colour(0x50009, 0x60000000 | (mp_map_team1_colour[2] << 16) | (mp_map_team1_colour[1] << 8) | mp_map_team1_colour[0]);
    }
    mp_map_moby_position(mp_score_table_005DC648.f20C->f44, (s32 *)&base1_x, (s32 *)&base1_y);
    gui_element_set_position(0x5000A, base1_x, base1_y);
    gui_element_set_size(0x5000A, 0.05f, 0.062000003f);
    gui_element_set_flags(0x5000A, 1, 1);
    gui_element_set_flags(0x5000A, 0x40, 1);
    gui_element_set_shadow_offset(0x5000A, 0.002f, 0.002f);
    gui_l01_element_set_alignment(0x5000A, 3, 3);
    gui_element_set_sprite(0x5000A, 0xED33);
    gui_element_set_rotation(0x5000A, mp_map_moby_icon_rotation(mp_score_table_005DC648.f20C->f44));
    gui_element_set_colour(0x5000A, 0x60000000 | (mp_map_team1_colour[2] << 16) | (mp_map_team1_colour[1] << 8) | mp_map_team1_colour[0]);
    if (mp_score_table_005DC648.f20C->f8C == 0) {
        gui_element_set_colour(0x5000A, 0x60000000 | (mp_map_team0_colour[2] << 16) | (mp_map_team0_colour[1] << 8) | mp_map_team0_colour[0]);
    } else {
        gui_element_set_colour(0x5000A, 0x60000000 | (mp_map_team1_colour[2] << 16) | (mp_map_team1_colour[1] << 8) | mp_map_team1_colour[0]);
    }
    i = 0x5000B;
    do {
        if (mp_map_moby_position(mp_score_table_005DC648.f20C->f60[i - 0x5000B], (s32 *)&node_x, (s32 *)&node_y) != 0) {
            gui_element_set_position(i, node_x, node_y);
            gui_element_set_flags(i, 1, 1);
        } else {
            gui_element_set_flags(i, 1, 0);
        }
        gui_element_set_size(i, 0.05f, 0.062000003f);
        gui_l01_element_set_alignment(i, 3, 3);
        gui_element_set_flags(i, 0x40, 1);
        gui_element_set_shadow_offset(i, 0.002f, 0.002f);
        gui_element_set_sprite(i, 0xED34);
        i++;
    } while (i <= 0x50012);
    i = 0x5001B;
    do {
        gui_element_set_size(i, 0.05f, 0.062000003f);
        gui_element_set_flags(i, 1, 0);
        gui_element_set_flags(i, 0x40, 1);
        gui_element_set_shadow_offset(i, 0.002f, 0.002f);
        gui_l01_element_set_alignment(i, 3, 3);
        gui_element_set_sprite(i, 0xED36);
        i++;
    } while (i <= 0x50022);
    i = 0x50013;
    do {
        gui_element_set_size(i, 0.035f, 0.0434f);
        gui_element_set_flags(i, 1, 0);
        gui_element_set_flags(i, 0x40, 1);
        gui_element_set_shadow_offset(i, 0.002f, 0.002f);
        gui_l01_element_set_alignment(i, 3, 3);
        gui_element_set_sprite(i, 0xED35);
        i++;
    } while (i <= 0x5001A);
    gui_container_add(0x50001, 0x50006);
    gui_container_add(0x50001, 0x50007);
    gui_container_add(0x50001, 0x50008);
    gui_container_add(0x50001, 0x50009);
    gui_container_add(0x50001, 0x5000A);
    for (i = 0x5000B; i <= 0x50012; i++) {
        gui_container_add(0x50002, i);
    }
    for (i = 0x5001B; i <= 0x50022; i++) {
        gui_container_add(0x50003, i);
    }
    for (i = 0x50013; i <= 0x5001A; i++) {
        gui_container_add(0x50004, i);
    }
    gui_container_add(0x50005, 0x50023);
    gui_container_add(0x50005, 0x50024);
    gui_container_add(0x50000, 0x50001);
    gui_container_add(0x50000, 0x50002);
    gui_container_add(0x50000, 0x50003);
    gui_container_add(0x50000, 0x50004);
    gui_container_add(0x50000, 0x50005);
    gui_slot_assign(0x17, 0x50000);
    gui_screen_set_state(screen, 1);
    mp_map_screen_hide(-1);
    func_L01_004D2110(0);
}
/* localdecomp:end func_L39_005DC648 */

/* localdecomp:start func_L39_005DD258 */
typedef struct {
    u8 pad[136];
    s32 f88[2];
} MpTeamBaseTable;

extern MpTeamBaseTable *team_code_table[];

/* Returns the index, 0 or 1, of the base that belongs to the hero's team. */
long mp_team_base_index(u8 *ratchet) {
    s32 team = *(s32 *)(ratchet + 0x2548);
    MpTeamBaseTable *bases = team_code_table[0];
    long index;

    if (bases->f88[0] == team) {
        index = 0;
    } else if (bases->f88[1] == team) {
        index = 1;
    } else if (team) {
        index = 1;
    } else {
        index = 0;
    }
    return index;
}
/* localdecomp:end func_L39_005DD258 */

/* localdecomp:start func_L39_005DD290 */
typedef struct {
    u8 pad40[0x40];
    s32 f40[8];
    s32 f60[8];
    u8 pad80[0x28];
    s32 fA8[8];
} S_005DD290_e;

typedef struct {
    u8 pad[0x20C];
    S_005DD290_e *f20C;
} S_005DD290_t;

typedef struct {
    u8 pad[0xC60];
    s32 fC60;
    s32 fC64;
} S_005DD290_g;

extern S_005DD290_t mp_score_table;
extern u8 *mp_moby_instances;
extern long mp_team_base_index(u8 *);
extern void moby_level_up(u8 *, s32 *, s32 *);

/* Gives the map position of what the hero has selected: the chosen node if the hero's team still
   owns it, otherwise the chosen base, after resetting the selection to the team's own base. */
void mp_map_selection_position(u8 *ratchet, s32 *out_x, s32 *out_y) {
    S_005DD290_g *selection = *(S_005DD290_g **)(ratchet + 0x2558);
    s32 node = selection->fC64;
    u8 *moby;

    if (node >= 0 && mp_score_table.f20C->fA8[node] == *(s32 *)(ratchet + 0x2548)) {
        moby = mp_moby_instances + (mp_score_table.f20C->f60[node] << 8);
    } else {
        (*(S_005DD290_g **)(ratchet + 0x2558))->fC64 = -1;
        (*(S_005DD290_g **)(ratchet + 0x2558))->fC60 = ((s32 (*)(u8 *))mp_team_base_index)(ratchet);
        moby = mp_moby_instances + (mp_score_table.f20C->f40[(*(S_005DD290_g **)(ratchet + 0x2558))->fC60] << 8);
    }
    moby_level_up(moby, out_x, out_y);
}
/* localdecomp:end func_L39_005DD290 */

/* localdecomp:start func_L39_005DD370 */
__asm__(".extern D_001D81E0_sda, 4");
extern float D_001D81E0_sda;
extern float angle_add(float, float);

/* Returns the map icon rotation for a moby: its yaw (+0xF8) plus a constant offset. */
float mp_map_icon_rotation(void *moby) {
    return angle_add(*(float *)((char *)moby + 0xF8), D_001D81E0_sda);
}
/* localdecomp:end func_L39_005DD370 */

/* localdecomp:start func_L39_005DD390 */
extern u8 *mp_moby_instances;
extern float mp_map_icon_rotation(void *);
/* Returns the map icon rotation of the moby with the given index, or 0 when the index is
   negative. */
float mp_map_moby_icon_rotation(s32 moby_index) {
    float rotation = 0.0f;
    if (moby_index >= 0) rotation = mp_map_icon_rotation(mp_moby_instances + (moby_index << 8));
    return rotation;
}
/* localdecomp:end func_L39_005DD390 */
