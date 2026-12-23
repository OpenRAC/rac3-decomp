#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U dialog update with 60 Hz timing. PAL counterpart func_003E2258. */
/* localdecomp:start func_U_003DCD08 */
#include "vu0.h"

extern void quick_select_pause_start_countdown_front(void);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E2258;
typedef struct {
    V4_003E2258 v0;
    V4_003E2258 v10;
    V4_003E2258 v20;
    V4_003E2258 v30;
    s32 f40;
    s32 f44;
    s32 f48, f4C, f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    f32 f6C;
    f32 f70;
    s32 f74, f78;
    s16 f7C, f7E;
    s32 f80;
    s16 f84, f86;
    s32 f88, f8C, f90, f94;
} GameModeOverlayState;
typedef struct {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x148 - 0x104];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1A4 - 0x150];
    s32 f1A4;
    u8 pad1A8[0x1C0 - 0x1A8];
    s32 f1C0;
    s32 f1C4;
} OverlayPad;
typedef struct { u8 pad[0x64]; void (*f64)(void *); u8 pad68[0xAA - 0x68]; s16 fAA; u8 padAC[0x100 - 0xAC]; } OverlayMoby;
typedef struct { u8 pad[8]; s32 f8; s32 fC; s32 f10; } OverlayCardState;

/* globals the retail reaches with lui (or $gp in a delay slot) */
__asm__(".extern D_001D52FC_003E2258, 16");
__asm__(".extern D_001D4CE8_003E2258, 16");
__asm__(".extern D_001D4CEC_003E2258, 16");
__asm__(".extern D_001D545C_003E2258, 16");
__asm__(".extern D_001D5520_003E2258, 16");
__asm__(".extern D_U_001D5B90_003E2258, 16");
__asm__(".extern D_U_001D5BDC_003E2258, 16");
__asm__(".extern D_U_001D5BDD_003E2258, 16");
__asm__(".extern D_U_001DA020_003E2258, 16");
__asm__(".extern D_U_001DA268_003E2258, 16");
__asm__(".extern D_U_001D9DD0_003E2258, 16");
__asm__(".extern D_U_001D9DD4_003E2258, 16");
__asm__(".extern D_U_001D9E90_003E2258, 16");
__asm__(".extern D_U_001DA520_003E2258, 16");

extern OverlayPad *D_001D52FC_003E2258;
extern s32 D_001D4CE8_003E2258;
extern s32 D_001D4CEC_003E2258;
extern s32 D_001D545C_003E2258;
extern s32 D_001D5520_003E2258;
extern s32 D_U_001D5B90_003E2258;
extern u8 D_U_001D5BDC_003E2258;
extern u8 D_U_001D5BDD_003E2258;
extern u8 D_U_001DA020_003E2258;
extern u8 D_U_001DA268_003E2258;
extern s32 D_U_001D9DD0_003E2258;
extern s32 D_U_001D9DD4_003E2258;
extern f32 D_U_001D9E90_003E2258;
extern OverlayMoby *D_U_001DA520_003E2258;

/* $gp in retail */
__asm__(".extern D_U_001D94D0, 4");
__asm__(".extern D_U_001D94D4, 4");
__asm__(".extern D_U_001D94D8, 4");
__asm__(".extern D_U_001D94F0, 4");
__asm__(".extern D_U_001D9504, 4");
__asm__(".extern D_U_001D9508, 4");
__asm__(".extern D_U_001DA51C_003E2258, 4");
extern s32 quick_select_frames_left_us;
extern s32 quick_select_min_frames_us;
extern s32 unlock_state_rows_force_all_holostar_clank_us;
extern s32 quick_select_close_delay_us;
extern s32 overlay_camera_distance_us;
extern f32 camera_orbit_turn_speed_us;
extern OverlayMoby *D_U_001DA51C_003E2258;

extern GameModeOverlayState overlay_dialog_us;
extern OverlayCardState D_00142430_003E2258;
extern u16 D_001A7E18_003E2258[];
extern s32 level_1_requested_us[];
extern u8 hero_body_kind_us[];
typedef struct { V4_003E2258 position; V4_003E2258 angles; f32 matrix[16]; } CameraPose;
extern CameraPose D_U_00222480_003E2258;


extern s32 front_sound_update_us(void);
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void screen_change_set_delay(s32);
extern void game_mode_pop(s32, s32);
extern void level_sound_play(s32, s32, s32);
extern void challenge_mode_reset(s32);
extern void request_level_1(void);
extern void fade_to_black(s32);
extern s32 func_U_003B6198(void);
extern void save_card_answer_yes(void);
extern void save_card_answer_no(void);
extern void save_card_clear_requests(void);
extern void game_reset_to_new(void);
extern f32 vec_length(void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_clamp_length(void *, f32);
extern void vec_scale(void *, void *, f32);
extern void camera_roll_by_input_us(f32 *);
extern void camera_turn_toward_focus(f32 *, s32);
extern void camera_orbit_offset(f32 *);
extern void video_mode_apply(void);
extern void matrix_transpose_rotation(void *, void *);
extern void matrix_to_angles(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern s32 func_U_0037DD00(void);
extern void screen_dim_request(void);
extern s32 front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void gui_update(void);
extern void quick_select_request_reset_front(void);
extern void func_U_00393420(void);
extern void camera_manager_update(void);
extern void quick_select_camera_orbit(void);
extern void quick_select_ring_init(void);
extern void quick_select_ring_update(void);
extern void quick_select_ring_draw(void);
extern void clank_ring_init_frontbin_us(void);
extern void clank_ring_update_frontbin_us(void);
extern void clank_ring_draw(void);
extern void hud_health_show(s32);
extern void hud_bolts_show(s32);
extern void overlay_answer_clear(void);

void overlay_update(void) {
    f32 delta[4] __attribute__((aligned(16)));
    f32 target[4] __attribute__((aligned(16)));
    f32 transform[16];
    f32 distance;
    GameModeOverlayState *dlg, *dlg3;

    front_sound_update_us();
    D_U_001D9DD0_003E2258 = overlay_dialog_us.f94;
    if (overlay_dialog_us.f44)
        --overlay_dialog_us.f44;
    if (overlay_dialog_us.f7C)
        --overlay_dialog_us.f7C;
    switch (overlay_dialog_us.f40) {
    case 2:
        ++overlay_dialog_us.f5C;
        if (overlay_dialog_us.f5C > 0x5A && overlay_dialog_us.f60)
            --overlay_dialog_us.f60;
        if (D_001D4CE8_003E2258 == 3) {
            game_mode_push(4, 2, 1, 0, 0);
            break;
        }
        if (overlay_dialog_us.f5C >= 0x79 && (D_001D52FC_003E2258->f1A4 & 0x40)) {
            if (!D_001A7E18_003E2258[0x120 / 2])
                D_001A7E18_003E2258[0x120 / 2] = 1;
            level_sound_play(4, 0, 0);
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 5:
        ++overlay_dialog_us.f5C;
        if (overlay_dialog_us.f5C > 0x1E && overlay_dialog_us.f60)
            --overlay_dialog_us.f60;
        if (!overlay_dialog_us.f60 && (D_001D52FC_003E2258->f1A4 & 0x40)) {
            D_001D4CEC_003E2258 &= ~0x40;
            level_1_requested_us[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 4:
        ++overlay_dialog_us.f5C;
        if (overlay_dialog_us.f5C > 0x1E && overlay_dialog_us.f60)
            --overlay_dialog_us.f60;
        if (!overlay_dialog_us.f60 && (D_001D52FC_003E2258->f1A4 & 0x40)) {
            level_1_requested_us[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 3:
        switch (overlay_dialog_us.f58) {
        case 0:
            if (!overlay_dialog_us.f44)
                overlay_dialog_us.f58 = 1;
            break;
        case 1:
            if (D_001D52FC_003E2258->f1A4 & 0x10) {
                game_mode_pop(0, 0);
                break;
            }
            if (D_001D52FC_003E2258->f1A4 & 0x40) {
                fade_to_black(4);
                D_U_001DA268_003E2258 = 0;
                overlay_dialog_us.f58 = 2;
                overlay_dialog_us.f5C = 0x258;
            }
            break;
        case 2:
            if (!overlay_dialog_us.f5C || --overlay_dialog_us.f5C == 0) {
                D_U_001DA268_003E2258 = 1;
                overlay_dialog_us.f58 = 3;
                break;
            }
            if (D_001D52FC_003E2258->f1A4 & 0x10) {
                fade_to_black(4);
                D_U_001DA268_003E2258 = 1;
                game_mode_pop(0, 0);
                break;
            } else if (D_001D52FC_003E2258->f1A4 & 0x40) {
                D_U_001DA268_003E2258 = 0;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 3:
            if (!(D_001D52FC_003E2258->f1A4 & 0x40))
                break;
        default:
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 1:
        if (D_U_001D5B90_003E2258 != -2)
            break;
        ++overlay_dialog_us.f5C;
        if (overlay_dialog_us.f5C > 0x1E && overlay_dialog_us.f60)
            --overlay_dialog_us.f60;
        switch (D_001D4CE8_003E2258) {
        case 3:
            if (overlay_dialog_us.f60 || !(D_001D52FC_003E2258->f1A4 & 0x40))
                break;
            D_001D4CEC_003E2258 &= ~1;
            overlay_dialog_us.f84 = 2;
            if (D_U_001D5BDD_003E2258) {
                screen_change_set_delay(5);
                game_mode_push(3, 2, 7, 0, 0);
                break;
            }
            game_mode_pop(0, 0);
            break;
        case 8:
            if (!overlay_dialog_us.f60 && (D_001D52FC_003E2258->f1A4 & 0x20)) {
                D_001D4CEC_003E2258 |= 8;
                overlay_dialog_us.f84 = 2;
                break;
            }
            if (overlay_dialog_us.f44 || !(D_001D52FC_003E2258->f1A4 & 0x10))
                break;
            if (D_U_001D5BDD_003E2258) {
                overlay_dialog_us.f84 = 2;
                request_level_1();
                break;
            }
            D_001D4CEC_003E2258 |= 0x20;
            if (!func_U_003B6198())
                D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.f84 = 1;
            if (!D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 15:
            if (!overlay_dialog_us.f60 && (D_001D52FC_003E2258->f1A4 & 0x20)) {
                save_card_answer_yes();
                overlay_dialog_us.f84 = 2;
                break;
            }
            if (overlay_dialog_us.f44 || !(D_001D52FC_003E2258->f1A4 & 0x10))
                break;
            if (D_U_001D5BDD_003E2258) {
                overlay_dialog_us.f84 = 2;
                request_level_1();
                break;
            }
            D_001D4CEC_003E2258 |= 0x20;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.f84 = 1;
            if (!D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 33:
            if (D_001D52FC_003E2258->f1A4 & 0x20) {
                save_card_answer_yes();
                break;
            }
            if (D_001D52FC_003E2258->f1A4 & 0x10) {
                save_card_answer_no();
                save_card_clear_requests();
            }
            break;
        case 22:
            if (overlay_dialog_us.f60 || !(D_001D52FC_003E2258->f1A4 & 0x40))
                break;
            D_001D4CEC_003E2258 &= ~0x40;
            D_001D4CEC_003E2258 &= ~0x400;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.f84 = 2;
            if (D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
            } else {
                game_mode_pop(0, 0);
            }
            break;
        case 19:
        case 20:
        case 24:
            if (overlay_dialog_us.f68 > 0) {
                if (--overlay_dialog_us.f68 <= 0) {
                    if (D_00142430_003E2258.f8 == 2) {
                        if (!D_00142430_003E2258.f10) {
                            D_001D4CE8_003E2258 = 0xB;
                        } else if (D_00142430_003E2258.f10 == -1) {
                            D_001D4CE8_003E2258 = 0xB;
                            D_00142430_003E2258.f10 = 0;
                        } else if (D_00142430_003E2258.f10 == -2) {
                            D_001D4CE8_003E2258 = 7;
                        } else {
                            D_001D4CE8_003E2258 = 0xE;
                        }
                        game_mode_pop(0, 0);
                    } else {
                        overlay_dialog_us.f84 = 2;
                        request_level_1();
                    }
                    break;
                }
            } else {
                if (overlay_dialog_us.f60 || !(D_001D52FC_003E2258->f1A4 & 0x40))
                    break;
                if (D_U_001D5BDD_003E2258) {
                    overlay_dialog_us.f68 = 0xF;
                } else {
                    D_001D4CEC_003E2258 &= ~0x40;
                    D_001D4CEC_003E2258 &= ~0x400;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    overlay_dialog_us.f84 = 2;
                    game_mode_pop(0, 0);
                }
            }
            break;
        case 1:
        case 18:
            if (!(D_001D4CEC_003E2258 & 6))
                game_mode_pop(0, 0);
            break;
        case 14:
            if (!D_U_001DA020_003E2258)
                break;
        case 4:
        case 5:
        case 7:
            if (!overlay_dialog_us.f60 && (D_001D52FC_003E2258->f1A4 & 0x10)) {
                overlay_dialog_us.f84 = 1;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 21:
            if (D_U_001D5BDC_003E2258 && !D_U_001DA020_003E2258) {

                if (overlay_dialog_us.f60)
                    break;
                if (D_001D52FC_003E2258->f1A4 & 0x40) {
                    game_reset_to_new();
                    overlay_dialog_us.f84 = 2;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    D_001D4CEC_003E2258 |= 0x20;
                    request_level_1();
                    break;
                }
                if (!(D_001D52FC_003E2258->f1A4 & 0x10))
                    break;
                overlay_dialog_us.f84 = 1;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            if (D_U_001D5BDD_003E2258) {
                if (!overlay_dialog_us.f60 && (D_001D52FC_003E2258->f1A4 & 0x40)) {
                    overlay_dialog_us.f84 = 2;
                    request_level_1();
                }
                break;
            }
            if (overlay_dialog_us.f60)
                break;
            if (!(D_001D52FC_003E2258->f1A4 & 0x10))
                break;
            overlay_dialog_us.f84 = 1;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            game_mode_pop(0, 0);
            break;
        case 26:
        case 27:
            dlg = &overlay_dialog_us;
            if (dlg->f60)
                break;
            if (D_001D52FC_003E2258->f1A4 & 0x40) {
                game_reset_to_new();
                dlg->f84 = 2;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                D_001D4CEC_003E2258 |= 0x20;
                request_level_1();
                break;
            }
            if (D_001D52FC_003E2258->f1A4 & 0x10) {
                dlg->f84 = 1;
                D_001D4CEC_003E2258 |= 0x20;
                game_mode_pop(0, 0);
            }
            break;
        case 6:
            if (D_U_001D5BDC_003E2258) {
                if (!D_U_001DA020_003E2258) {
                    dlg3 = &overlay_dialog_us;
                    if (dlg3->f60)
                        break;
                    if (D_001D52FC_003E2258->f1A4 & 0x40) {
                        game_reset_to_new();
                        dlg3->f84 = 2;
                        D_001D4CEC_003E2258 &= ~2;
                        D_001D4CEC_003E2258 &= ~4;
                        request_level_1();
                    }
                    if (!dlg3->f60 && (D_001D52FC_003E2258->f1A4 & 0x10)) {
                        dlg3->f84 = 1;
                        D_001D4CEC_003E2258 |= 0x20;
                        D_001D4CEC_003E2258 &= ~2;
                        D_001D4CEC_003E2258 &= ~4;
                        game_mode_pop(0, 0);
                    }
                    break;
                }
            } else if (D_U_001D5BDD_003E2258) {
                if (!overlay_dialog_us.f60 && (D_001D52FC_003E2258->f1A4 & 0x20)) {
                    overlay_dialog_us.f84 = 2;
                    request_level_1();
                }
                break;
            }
            if (!overlay_dialog_us.f60 && (D_001D52FC_003E2258->f1A4 & 0x10)) {
                overlay_dialog_us.f84 = 1;
                D_001D4CEC_003E2258 |= 0x20;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                game_mode_pop(0, 0);
            }
            break;
        case 11:
            if (!(D_001D4CEC_003E2258 & 6))
                game_mode_pop(0, 0);
            break;
        }
        break;
    case 6:
        switch (overlay_dialog_us.f58) {
        case 0:
            overlay_dialog_us.v0 = D_U_00222480_003E2258.position;
            overlay_dialog_us.v10 = D_U_00222480_003E2258.angles;
            overlay_dialog_us.f58 = 1;
            if (D_001D545C_003E2258 == 0xB) {
                if (D_U_001D9E90_003E2258 == 200.0f)
                    overlay_camera_distance_us = 0xAF;
                else
                    overlay_camera_distance_us = 0x7D;
            }
            break;
        case 1:
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            /* VU0 in retail: vsub.xyz */
            vec_sub_ab(delta, &D_U_00222480_003E2258.position, &D_U_001D9E90_003E2258);
            distance = vec_length(delta);
            approach_eased(&distance, &overlay_dialog_us.f6C, (f32)overlay_camera_distance_us, 0.041666668f, 0.041666668f, 5.0000005f);
            vec_set_length(delta, delta, distance);
            /* VU0 in retail: vadd.xyz */
            vec_add_ab(&D_U_00222480_003E2258.position, delta, &D_U_001D9E90_003E2258);
            camera_turn_toward_focus(&overlay_dialog_us.f70, 0);
            if ((f32)overlay_camera_distance_us <= distance)
                overlay_dialog_us.f58 = 2;
            break;
        case 2:
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            if (D_001D52FC_003E2258->f148 != 0.0f || D_001D52FC_003E2258->f14C != 0.0f) {
                *(vu0_q *)target = 0;
                target[1] = D_001D52FC_003E2258->f148;
                target[2] = D_001D52FC_003E2258->f14C;
                *(vu0_q *)delta = *(vu0_q *)target;
                vec_rotate_by_matrix(delta, delta, D_U_00222480_003E2258.matrix);
                vec_clamp_length(delta, 1.0f);
                vec_scale(delta, delta, (f32)-overlay_camera_distance_us * (camera_orbit_turn_speed_us * 0.017453292f * 0.016666668f));
                camera_orbit_offset(delta);
            }
            camera_turn_toward_focus(&overlay_dialog_us.f70, 1);
            camera_roll_by_input_us((f32 *)((u8 *)D_001D52FC_003E2258 + 0x100));
            break;
        case 3: {
            f32 speed;
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            speed = (f32)overlay_camera_distance_us * (camera_orbit_turn_speed_us * 0.017453292f * 0.016666668f);
            /* VU0 in retail: vsub.xyz */
            vec_sub_ab(target, &overlay_dialog_us, &D_U_001D9E90_003E2258);
            vec_set_length(target, target, (f32)overlay_camera_distance_us);
            /* vadd.xyz, vsub.xyz */
            vec_add_ab(target, target, &D_U_001D9E90_003E2258);
            vec_sub_ab(delta, target, &D_U_00222480_003E2258.position);
            matrix_transpose_rotation(transform, D_U_00222480_003E2258.matrix);
            vec_rotate_by_matrix(delta, delta, transform);
            delta[0] = 0.0f;
            if (delta[1] == 0.0f && delta[2] == 0.0f)
                delta[1] = 1.0f;
            vec_clamp_length(delta, speed);
            vec_rotate_by_matrix(delta, delta, D_U_00222480_003E2258.matrix);
            camera_orbit_offset(delta);
            camera_turn_toward_focus(&overlay_dialog_us.f70, 1);
            if (vec_length(delta) < speed - 0.01f) {
                D_U_001D9DD4_003E2258 = 2;
                *(vu0_q *)&overlay_dialog_us.v20 = *(vu0_q *)&D_U_00222480_003E2258.position;
                matrix_to_angles(D_U_00222480_003E2258.matrix, &overlay_dialog_us.v30);
                overlay_dialog_us.f58 = 4;
            }
            break;
        }
        case 4:
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            approach_eased(&overlay_dialog_us.f6C, &overlay_dialog_us.f70, 1.0f, 0.00055555557f, 0.00055555557f, 0.025000002f);
            vec3_lerp(&D_U_00222480_003E2258, &overlay_dialog_us.v20, &overlay_dialog_us, overlay_dialog_us.f6C);
            matrix_from_angles_xyz(delta, &overlay_dialog_us.v30);
            matrix_from_angles_xyz(target, &overlay_dialog_us.v10);
            quat_nlerp_shortest(transform, delta, target, overlay_dialog_us.f6C);
            front_mat3_from_quat(transform, D_U_00222480_003E2258.matrix);
            if (overlay_dialog_us.f6C >= 1.0f)
                game_mode_pop(0, 0);
            break;
        }
        overlay_dialog_us.f7E = 1;
        if ((D_001D52FC_003E2258->f1A4 & 0x500) && overlay_dialog_us.f58 == 2) {
            overlay_dialog_us.f6C = 0.0f;
            overlay_dialog_us.f58 = 3;
            overlay_dialog_us.f70 = 0.0f;
        }
        if ((unsigned)(D_001D545C_003E2258 - 22) < 2) {
            OverlayMoby *object = D_U_001DA51C_003E2258;
            if (object < D_U_001DA520_003E2258) {
                do {
                    if (object->fAA == 0xD3D && object->f64)
                        object->f64(object);
                    ++object;
                } while (object < D_U_001DA520_003E2258);
            }
        }
        break;
    case 7:
        switch (overlay_dialog_us.f58) {
        case 0:
            overlay_dialog_us.f7E = 1;
            overlay_dialog_us.f58 = 1;
            if (hero_body_kind_us[0] != 1)
                func_U_0037DD00();
            unlock_state_rows_force_all_holostar_clank_us = 0;
            quick_select_frames_left_us = quick_select_min_frames_us;
            screen_dim_request();
            quick_select_pause_start_countdown_front();
            break;
        case 1:
            if (hero_body_kind_us[0] != 1) {
                func_U_0037DD00();
                front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
            } else {
                front_hud_widget_set(0x23, 0, clank_ring_init_frontbin_us, clank_ring_update_frontbin_us, clank_ring_draw, 0, 0);
            }
            gui_update();
            quick_select_camera_orbit();
            hud_health_show(0x168);
            hud_bolts_show(0xB4);
            screen_dim_request();
            {
                int remaining = quick_select_frames_left_us;
                if (remaining > 0) {
                    quick_select_frames_left_us = remaining - 1;
                    remaining = quick_select_frames_left_us;
                }
                quick_select_frames_left_us = remaining;
            }
            --quick_select_close_delay_us;
            if (quick_select_close_delay_us < 0)
                quick_select_close_delay_us = 0;
            if (!quick_select_close_delay_us)
                ++overlay_dialog_us.f58;
            break;
        case 2:
            if (hero_body_kind_us[0] != 1) {
                func_U_0037DD00();
                front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
            } else {
                front_hud_widget_set(0x23, 0, clank_ring_init_frontbin_us, clank_ring_update_frontbin_us, clank_ring_draw, 0, 0);
            }
            gui_update();
            hud_health_show(0x168);
            hud_bolts_show(0xB4);
            screen_dim_request();
            {
                int remaining = quick_select_frames_left_us;
                if (remaining > 0) {
                    quick_select_frames_left_us = remaining - 1;
                    remaining = quick_select_frames_left_us;
                }
                quick_select_frames_left_us = remaining;
            }
            if (quick_select_frames_left_us <= 0) {
                quick_select_frames_left_us = 0;
                ++overlay_dialog_us.f58;
            }
            break;
        case 3:
            if (hero_body_kind_us[0] != 1)
                func_U_0037DD00();
            quick_select_request_reset_front();
            func_U_00393420();
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 8:
        dlg = &overlay_dialog_us;
        if (dlg->f58 != 2) {
            if (dlg->f58 >= 3)
                break;
            if (dlg->f58 < 0)
                break;
            ++dlg->f58;
            break;
        }
        game_mode_push(3, 2, dlg->f54, 0, 0);
        screen_change_set_delay(3);
        goto advance;
    case 9:
        dlg = &overlay_dialog_us;
        switch (dlg->f58) {
        case 1:
            if (D_001D52FC_003E2258->f1C4 & dlg->f8C) {
                dlg->f84 = 2;
                game_mode_pop(0, 0);
            } else if (D_001D52FC_003E2258->f1C4 & dlg->f90) {
                dlg->f84 = 1;
                game_mode_pop(0, 0);
            }
            break;
        case 0:
            goto initialize;
        }
        break;
    case 10:
        dlg = &overlay_dialog_us;
        switch (dlg->f58) {
        case 0:
initialize:
            overlay_answer_clear();
advance:
            ++dlg->f58;
            break;
        case 1:
            if (D_001D52FC_003E2258->f1C4 & dlg->f8C) {
                dlg->f84 = 2;
                level_sound_play(0x12, 0, 0);
                game_mode_pop(0, 0);
            }
            break;
        default:
            break;
        }
        break;
    case 11:
        switch (overlay_dialog_us.f58) {
        case 0:
            overlay_answer_clear();
            ++overlay_dialog_us.f58;
            if (D_001D5520_003E2258) {
                D_001D5520_003E2258 = !D_001D5520_003E2258;
                video_mode_apply();
                game_mode_pop(overlay_dialog_us.f54, 0);
                break;
            }
            break;
        case 1:
            if (D_001D52FC_003E2258->f1C4 & 0x40) {
                overlay_dialog_us.f84 = 2;
                ++overlay_dialog_us.f58;
            } else if (D_001D52FC_003E2258->f1C0 & 0x10) {
                overlay_dialog_us.f84 = 1;
                game_mode_pop(overlay_dialog_us.f54, 0);
                break;
            }
            break;
        case 2:
            overlay_dialog_us.f5C = 0x384;
            overlay_dialog_us.f60 = 0;
            ++overlay_dialog_us.f58;
            overlay_dialog_us.f84 = 0;
            D_001D5520_003E2258 = !D_001D5520_003E2258;
            video_mode_apply();
            break;
        case 3:
            if (D_001D52FC_003E2258->f1C4 & 0x20)
                overlay_dialog_us.f84 = 2;
            else if (D_001D52FC_003E2258->f1C4 & 0x10)
                overlay_dialog_us.f84 = 1;
            --overlay_dialog_us.f5C;
            if (overlay_dialog_us.f5C <= 0)
                goto advanceConfirm;
            if (!overlay_dialog_us.f84)
                break;
            goto advanceConfirm;
        case 4:
            if (overlay_dialog_us.f84 < 0)
                goto advanceConfirm;
            if (overlay_dialog_us.f84 < 2) {
                D_001D5520_003E2258 = !D_001D5520_003E2258;
                video_mode_apply();
            }
advanceConfirm:
            ++overlay_dialog_us.f58;
            break;
        case 5:
            game_mode_pop(overlay_dialog_us.f54, 0);
            break;
        }
        break;
    case 12:
        camera_manager_update();
        break;
    }
}
/* localdecomp:end func_U_003DCD08 */
