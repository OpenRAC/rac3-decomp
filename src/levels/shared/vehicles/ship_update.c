#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/vehicles/ship_update.h"

/* localdecomp:start func_L01_004AC1C0 */
#include "vu0.h"
extern s32 game_mode_current;
extern s16 D_L01_001D6706;
extern s32 ship_part_mobys_l01[];
extern u8 camera_position[];
extern u8 hero[];
extern u8 hero_position[];
extern s32 level_current;
extern u8 ship_board_prompt_enabled;
extern u8 *hero_pad;
extern s32 level_custom_gravity;
extern u8 ship_sequence_matrix[];
extern s16 ship_sequence_skip_request[];
extern s32 ship_sequence_mode_requested;
extern s32 level_chunk_is_current_at(void *);
extern void update_ship_moby();
extern void draw_callback_add(void (*)(u8 *), u8 *);
extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void draw_ship_glass(u8 *);
void ship_shadow_draw(u8 *obj);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_cos(f32);
extern s32 hero_move_to_status(void);
extern s32 game_mode_in_cutscene(void);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void matrix_to_angles(void *, void *);
extern s32 message_slot_release(s32, s32);

/* Update function of the object the player boards (probably the ship): pulses the matching
   marker object, registers its draw callbacks, and when the hero is close and the prompt is
   accepted, places the camera or hero and requests the next step. */
void ship_update(u8 *ship)
{
    u8 *pvars;
    u8 *ground_moby;
    u8 *ground_moby_near;
    u8 *ground_moby_close;
    u8 *ratchet;
    s32 i;
    s32 brightness;
    s32 ratchet_state;
    s32 prompt_accepted;
    s16 marker_class;
    f32 wave;
    vu0_v4 view_position;
    vu0_v4 local_offset;

    if (level_chunk_is_current_at(ship + 0x10) == 0) {
        return;
    }
    pvars = *(u8 **)(ship + 0x68);
    if (game_mode_current == 0) {
        update_ship_moby(ship, 0);
    }
    if (ship[0x31] != 0) {
        pvars[0xE] += 2;
        marker_class = D_L01_001D6706;
        for (i = 0; ship_part_mobys_l01[i] != 0; i++) {
            if (*(s16 *)(ship_part_mobys_l01[i] + 0xAA) == marker_class) {
                wave = fast_cos((f32)(pvars[0xE] - 0x80) * 0.024543693f);
                brightness = (s32)(wave * 50.0f) + 0x8C;
                *(s32 *)(ship_part_mobys_l01[i] + 0x78) = brightness | (brightness << 8) | (brightness << 16);
                *(u16 *)(ship_part_mobys_l01[i] + 0x34) |= 0x10;
                break;
            }
        }
        draw_callback_add(draw_ship_glass, ship);
        if (vec_distance_xy(ship + 0x10, camera_position) < 32.0f) {
            draw_callback2_add(ship_shadow_draw, ship);
        }
    }
    if (*(s16 *)(pvars + 0xC) != 0) {
        if (6.1f < vec_distance(ship + 0x10, hero_position)) {
            ground_moby = *(u8 **)(hero_position + 0x2DC);
            if (ground_moby == 0 || *(s16 *)(ground_moby + 0xAA) != 0xD54 || ground_moby[0x20] == 0xFE || ground_moby[0x20] == 0xFD) {
                *(s16 *)(pvars + 0xC) = 0;
            }
        }
    } else if (level_current != 1 && hero_move_to_status() == 0) {
        ratchet = hero;
        ratchet_state = *(s32 *)(ratchet + 0x25C4);
        if (ratchet_state != 0x74 && ratchet_state != 0x31) {
            if (vec_distance_xy(ship + 0x10, ratchet + 0x80) < 8.0f
                || ((ground_moby_near = *(u8 **)(ratchet + 0x35C)) != 0 && *(s16 *)(ground_moby_near + 0xAA) == 0xD54
                    && ground_moby_near[0x20] != 0xFE && ground_moby_near[0x20] != 0xFD)) {
                if (vec_distance(ship + 0x10, ratchet + 0x80) < 6.0f
                    || ((ground_moby_close = *(u8 **)(ratchet + 0x35C)) != 0 && *(s16 *)(ground_moby_close + 0xAA) == 0xD54
                        && ground_moby_close[0x20] != 0xFE && ground_moby_close[0x20] != 0xFD)) {
                    *(s16 *)(pvars + 0xC) = 1;
                }
            }
        }
    }
    if (*(u16 *)(ship + 0x34) & 1) {
        *(s16 *)(pvars + 0xC) = 0;
    } else if (*(s32 *)(hero + 0x25C4) == 0x31) {
        *(s16 *)(pvars + 0xC) = 0;
    }
    if (*(s16 *)(pvars + 0xC) == 0) {
        return;
    }
    if (game_mode_in_cutscene() != 0) {
        return;
    }
    prompt_accepted = 0;
    if (ship_board_prompt_enabled != 0) {
        prompt_accepted = (u32)message_slot_show(0, 2, 0x855, 1, 0, 0, 0) != 0;
    }
    if (moby_is_triggered(ship) == 0) {
        if (!(*(s32 *)(hero_pad + 0x1A4) & 0x10)) {
            return;
        }
        if (prompt_accepted == 0) {
            return;
        }
    }
    moby_set_triggered(ship, 0);
    if (level_custom_gravity == 0) {
        *(vu0_q *)&local_offset = 0;
        local_offset.x = 1.48f;
        local_offset.y = 2.64f;
        vec_rotate_by_matrix(&view_position, &local_offset, ship_sequence_matrix);
        vec_add_ab(&view_position, &view_position, ship + 0x10);
        view_position.z = raycast_down_height_front(&view_position, 0, 0, 0.5f);
        *(vu0_v4 *)(ship_sequence_matrix - 0x60) = view_position;
        *(vu0_v4 *)(ship_sequence_matrix - 0x50) = *(vu0_v4 *)(ship + 0xF0);
    } else {
        matrix_to_angles(ship_sequence_matrix, ship + 0xF0);
    }
    message_slot_release(0, 2);
    ship_sequence_mode_requested = 1;
    ship_sequence_skip_request[0] = 0;
}
/* localdecomp:end func_L01_004AC1C0 */

LINKER_REMNANT("asm/levels", func_L01_004AC610);

/* localdecomp:start func_L01_004AC618 */
/* localdecomp:start func_L01_004AC618 */
#include "vu0.h"
typedef struct {
    vu0_v4 verts[4];
    u32 colors[4];
    u8 tag[0x20];
    long q0, q1, q2, q3;
} ShipShadowQuad;
extern s32 level_custom_gravity_004AC618;
extern s32 game_mode_current_004AC618;
typedef struct { u8 pad[0x20]; s16 h20, h22; } T_16C580_4AC618_004AC618;
extern T_16C580_4AC618_004AC618 D_0016C580_004AC618;
extern u8 D_L01_001D9940_004AC618[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9940_004AC618, 8");
extern f32 D_L01_001D9960_004AC618[][4] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9960_004AC618, 8");
extern void vec4_scale(void *, void *, f32);
extern s32 bsphere_check_alpha(void *, s32 *, f32);
extern long fx_tex0(s32);
extern void copy_qwords(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draws a textured quad on the ground under `obj`, rotated with it and faded by the visibility
   check; probably the ship's shadow. */
void ship_shadow_draw(u8 *obj)
{
    f32 sphere[4];
    ShipShadowQuad quad;
    f32 scaled_position[4];
    s32 alpha;
    f32 ground_z;
    s32 i;

    if (level_custom_gravity_004AC618 != 0) {
        return;
    }
    alpha = 0;
    vec4_scale(sphere, obj, 0.0009765625f);
    if (bsphere_check_alpha(sphere, &alpha, 32.0f) < 0) {
        return;
    }
    if (game_mode_current_004AC618 == 6 && D_0016C580_004AC618.h20 == 1
        && D_0016C580_004AC618.h22 >= 0x7E) {
        alpha -= D_0016C580_004AC618.h22;
        if (alpha <= 0) {
            return;
        }
    }
    quad.q1 = fx_tex0(0);
    quad.q2 = 0xFF9000000260L;
    quad.q3 = 0x8000000044L;
    quad.q0 = 0;
    copy_qwords(quad.tag, D_L01_001D9940_004AC618, 0x20);
    vec_scale(scaled_position, obj, 0.0009765625f);
    ground_z = *(f32 *)(obj + 0x18) + 0.1f;
    if (game_mode_current_004AC618 == 6 || game_mode_current_004AC618 == 0 || game_mode_current_004AC618 == 4) {
        ground_z = raycast_down_height_front(obj + 0x10, 0, 0, 0.5f) + 0.1f;
    }
    for (i = 0; i < 4; i++) {
        quad.colors[i] = ((alpha >> 1) << 24) | 0x808080;
        vec_rotate_by_matrix(&quad.verts[i], D_L01_001D9960_004AC618[i], obj + 0xC0);
        vec_add_ab(&quad.verts[i], &quad.verts[i], obj + 0x10);
        quad.verts[i].z = ground_z;
    }
    fx_quad_draw(quad.verts, 0, 0);
}
/* localdecomp:end func_L01_004AC618 */
/* localdecomp:end func_L01_004AC618 */

LINKER_REMNANT("asm/levels", func_L01_004AC838);

/* localdecomp:start func_L01_004AC840 */
extern s32 D_0016C580_s __attribute__((section(".data")));
extern s32 ship_part_mobys_l01[];

/* from rac2-decomp's func_L08_0036EFC8, renamed */
void sequence_mobys_hide(void)
{
    s32 i;

    if (D_0016C580_s != 0) {
        *(u16 *)(D_0016C580_s + 0x34) |= 3;
        *(s32 *)(D_0016C580_s + 0x98) = 0;
        for (i = 0; ship_part_mobys_l01[i] != 0; i++) {
            *(u16 *)(ship_part_mobys_l01[i] + 0x34) |= 3;
            *(s32 *)(ship_part_mobys_l01[i] + 0x98) = 0;
        }
    }
}
/* localdecomp:end func_L01_004AC840 */

/* localdecomp:start func_L01_004AC8A8 */
typedef struct {
    u8 pad0[16];
    s32 f10;
} ShipMobyClass;
typedef struct {
    u8 pad0[36];
    ShipMobyClass *p24;
    u8 pad28[12];
    u16 h34;
    u8 pad36[98];
    s32 f98;
} ShipSequenceMoby;
extern ShipSequenceMoby *D_0016C580[];
extern void ship_parts_remove_front(void);
extern void update_ship_moby(ShipSequenceMoby *, s32);
/* Shows the sequence's main object again and restores its update state from its class; does
   nothing without one. */
void sequence_ship_show(void) {
    ShipSequenceMoby *ship = D_0016C580[0];
    if (ship != 0) {
        ship->h34 &= 0xFFFC;
        ship_parts_remove_front();
        update_ship_moby(D_0016C580[0], 0);
        D_0016C580[0]->f98 = D_0016C580[0]->p24->f10;
    }
}
/* localdecomp:end func_L01_004AC8A8 */

/* localdecomp:start func_L01_004AC900 */
typedef struct {
    u8 *p0;
    u8 pad4[4];
    s32 w8;
    u8 padC[0x14];
    s16 h20;
    s16 h22;
    u8 pad24[6];
    s16 h2A;
    u8 pad2C[0x40];
    s32 w6C;
} ShipState;
typedef struct {
    u8 pad0[0x68];
    s32 w68;
    s32 w6C;
} ShipSequenceBuffers;
typedef struct {
    u8 pad0[0xC];
    s32 wC;
    s32 w10;
} ShipLoadContext;
typedef struct {
    u8 pad0[4];
    s16 h4;
    u8 pad6[0x70];
    s16 h76;
    u8 pad78[0x20];
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} ShipStreamState;
typedef struct {
    u8 pad0[0x25E5];
    u8 b25E5;
} ShipHeroFields;
extern ShipState D_0016C580_004AC900;
extern ShipSequenceBuffers playing_scene_004AC900;
extern s32 hero_model_scale_layer;
extern u8 hero_model_shrink_layers[][64];
extern s32 big_clank_joint_layer;
extern s32 dma_packet_buffer_size_veldin;
extern ShipLoadContext level_load_context;
extern f32 screen_fade_level_004AC900[1];
extern s32 D_L01_001DF958_004AC900[1];
extern ShipHeroFields hero_004AC900;
extern ShipStreamState sound_stream_state_004AC900;
extern void fill_words(void *, s32, s32);
extern void packet_buffers_set_size(void);
extern s32 hero_change_state(s32, s32);
extern void set_hero_item_moby_flag_bit0(s32);
extern void whip_rope_set_hidden(s32);
extern void fade_to_black(s32);
extern void disc_read_update(s32);
extern void cutscene_data_load(s32, s32);
extern void stream_voice_request(s32, s32);
extern void front_scene_load_set(s32);
extern void front_sound_update(void);
extern s32 sce_gs_sync_v(s32);
extern void stream_voice_play_preloaded(void);

/* Sets up the departure sequence in mode `mode`: clears its buffers, loads the data and streamed
   audio, and waits until the stream is ready. */
void ship_sequence_load(s32 mode)
{
    s32 i;
    s32 stream_id;

    D_0016C580_004AC900.h20 = mode;
    D_0016C580_004AC900.h22 = -1;
    D_0016C580_004AC900.w8 = 0;
    D_0016C580_004AC900.w6C = 0;
    fill_words(&playing_scene_004AC900, 0, 0x1E0);
    fill_words(&hero_model_scale_layer, 0, 0x40);
    fill_words(hero_model_shrink_layers[0], 0, 0x40);
    fill_words(hero_model_shrink_layers[1], 0, 0x40);
    fill_words(&big_clank_joint_layer, 0, 0x40);
    packet_buffers_set_size();
    dma_packet_buffer_size_veldin -= 0x60000;
    playing_scene_004AC900.w68 = level_load_context.wC + dma_packet_buffer_size_veldin;
    playing_scene_004AC900.w6C = level_load_context.w10 + dma_packet_buffer_size_veldin;
    for (i = 0; i < 1; i++) {
        screen_fade_level_004AC900[i] = 1.0f;
        D_L01_001DF958_004AC900[i] = 0;
    }
    hero_change_state(0x65, 2);
    hero_004AC900.b25E5 = 1;
    set_hero_item_moby_flag_bit0(0);
    whip_rope_set_hidden(1);
    *(u16 *)(D_0016C580_004AC900.p0 + 0x34) |= 1;
    if (sound_stream_state_004AC900.h4 != 0) {
        fade_to_black(5);
        disc_read_update(1);
    }
    if (mode == 0) {
        stream_id = 2;
        cutscene_data_load(1, 5);
    } else {
        s32 variant = D_0016C580_004AC900.h2A;
        cutscene_data_load(0, variant ? 0 : 2);
        stream_id = variant == 0;
    }
    stream_voice_request(stream_id + 5000, 0);
    front_scene_load_set(0);
    while (sound_stream_state_004AC900.h76 != 0 || sound_stream_state_004AC900.h9E != 3 || sound_stream_state_004AC900.h98 >= 7000) {
        front_sound_update();
        sce_gs_sync_v(0);
    }
    stream_voice_play_preloaded();
}
/* localdecomp:end func_L01_004AC900 */

/* localdecomp:start func_L01_004ACB38 */
extern u8 hero[];
extern u8 sound_stream_state[];
extern u16 D_0016C5AA[];
extern void music_Pause(s32);
extern void front_sound_update(void);
extern void help_reset(void);
extern void ship_sequence_load(s32);

/* Starts the departure sequence in mode 0: makes sure the hero's word at +0x2850 is at least 1,
   stops the music and streams, and loads the sequence. */
void ship_boarding_sequence_start(void)
{
    u8 *ratchet = hero;
    u8 *stream_state;

    if (*(s32 *)(ratchet + 10320) <= 0) {
        *(s32 *)(ratchet + 10320) = 1;
    }
    music_Pause(0);
    stream_state = sound_stream_state;
    if (*(u16 *)(stream_state + 118) != 6 && *(u16 *)(stream_state + 118) != 7) {
        *(u16 *)(stream_state + 118) = 5;
    }
    if (*(u16 *)(stream_state + 158) != 6 && *(u16 *)(stream_state + 158) != 7) {
        *(u16 *)(stream_state + 158) = 5;
    }
    front_sound_update();
    help_reset();
    ship_sequence_load(0);
    D_0016C5AA[0] = 0;
}
/* localdecomp:end func_L01_004ACB38 */

/* localdecomp:start func_L01_004ACBC8 */
extern f32 screen_fade_level_004ACBC8[1];
extern s32 D_L01_001DF958_004ACBC8[1];
typedef struct { u8 pad[0x20]; s16 h20, h22; } T_16C580_004ACBC8;
extern T_16C580_004ACBC8 D_0016C580_004ACBC8;
extern s32 level_current;
extern s32 display_is_50hz __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x34];
    s32 frame;
    s32 tick;
    s32 chunk;
} ShipSequenceClock;
extern ShipSequenceClock playing_scene_004ACBC8;
extern s32 level_custom_gravity;
extern s32 travel_destination_level;
extern s32 level_exit_requested;
extern u8 save_load_just_completed;
extern s32 dma_packet_buffer_size_veldin;
extern u8 *dma_packet_buffers_veldin[];
extern void front_scene_load_set(s32);
extern void autosave_request(s32, s32);
extern s32 hero_change_state(s32, s32);
extern void set_hero_item_moby_flag_bit0(s32);
extern void whip_rope_set_hidden(s32);
extern void packet_buffers_set_size(void);
extern void init_particle_pool(void *);

/* Takes the player to `level`. From that same level it plays sequence mode 3; otherwise it
   starts the take-off sequence (mode 1) with it as destination, or, when `level_custom_gravity` is set,
   only requests the level load. */
void level_travel_start(s32 level)
{
    s32 i;
    s32 heap_top;

    for (i = 0; i < 1; i++) {
        screen_fade_level_004ACBC8[i] = 1.0f;
        D_L01_001DF958_004ACBC8[i] = 0;
    }
    D_0016C580_004ACBC8.h20 = 0;
    D_0016C580_004ACBC8.h22 = -1;
    if (level_current == level) {
        s32 chunk_length;
        ship_sequence_load(3);
        chunk_length = display_is_50hz ? 0x50 : 0x60;
        playing_scene_004ACBC8.frame = 0;
        playing_scene_004ACBC8.chunk = playing_scene_004ACBC8.frame / chunk_length;
        front_scene_load_set(playing_scene_004ACBC8.chunk);
        playing_scene_004ACBC8.tick = playing_scene_004ACBC8.frame % chunk_length;
        return;
    }
    if (level_custom_gravity != 0) {
        travel_destination_level = level;
        level_exit_requested = 1;
        return;
    }
    if (save_load_just_completed != 0) {
        save_load_just_completed = 0;
    } else {
        autosave_request(0, level);
    }
    hero_change_state(0x65, 2);
    hero[0x25E5] = 1;
    set_hero_item_moby_flag_bit0(0);
    whip_rope_set_hidden(1);
    travel_destination_level = level;
    D_0016C580_004ACBC8.h20 = 1;
    D_0016C580_004ACBC8.h22 = -1;
    packet_buffers_set_size();
    heap_top = dma_packet_buffer_size_veldin - 0x60000;
    dma_packet_buffer_size_veldin = heap_top;
    init_particle_pool(dma_packet_buffers_veldin[0] + heap_top);
}
/* localdecomp:end func_L01_004ACBC8 */

/* localdecomp:start func_L01_004ACD40 */
typedef struct { u8 pad[0x20]; s16 h20, h22; } T_16C580;
extern T_16C580 D_0016C580_004ACD40;
extern f32 screen_fade_level_004ACD40[] __attribute__((section(".sdata")));
extern s32 playing_scene_004ACD40[];
extern void ship_sequence_load(s32);

/* Loads the departure sequence in mode 3 with the screen fully faded and sets the sequence
   scene's frame to 1. */
void ship_disembark_sequence_start(void) {
    s32 i;

    for (i = 0; i >= 0; i--) {
        screen_fade_level_004ACD40[i] = 1.0f;
    }
    D_0016C580_004ACD40.h20 = 0;
    D_0016C580_004ACD40.h22 = -1;
    ship_sequence_load(3);
    playing_scene_004ACD40[13] = 1;
}
/* localdecomp:end func_L01_004ACD40 */
