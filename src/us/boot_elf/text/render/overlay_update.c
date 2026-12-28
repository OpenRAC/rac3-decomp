#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/camera_types.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/render_types.h"
#include "structs/globals_ui.h"

/* NTSC-U dialog update with 60 Hz timing. PAL counterpart `overlay_update`. */
/* localdecomp:start func_U_003E24C8 */
#ifdef VERSION_ASIA
#include "vu0.h"

extern void quick_select_pause_start_countdown_front(void);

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

extern struct Pad *D_001D52FC_003E2258;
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

__asm__(".extern D_U_001D94D0, 4");
__asm__(".extern D_U_001D94D4, 4");
__asm__(".extern D_U_001D94D8, 4");
__asm__(".extern D_U_001D94F0, 4");
__asm__(".extern D_U_001D9504, 4");
__asm__(".extern camera_orbit_turn_speed_us, 4");
__asm__(".extern D_U_001DA51C_003E2258, 4");
extern s32 quick_select_frames_left_us;
extern s32 quick_select_min_frames_us;
extern s32 unlock_state_rows_force_all_holostar_clank_us;
extern s32 quick_select_close_delay_us;
extern s32 overlay_camera_distance_us;
extern f32 camera_orbit_turn_speed_us;
extern OverlayMoby *D_U_001DA51C_003E2258;

extern struct OverlayDialog overlay_dialog_us;
extern OverlayCardState D_00142430_003E2258;
extern u16 D_001A7E18_003E2258[];
extern s32 level_1_requested_us[];
extern u8 hero_body_kind_us[];
extern OverlayCameraPose D_U_00222480_003E2258;


extern s32 front_sound_update_us(void);
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void screen_change_set_delay(s32);
extern void game_mode_pop(s32, s32);
extern void level_sound_play(s32, s32, s32);
extern void challenge_mode_reset(s32);
extern void request_level_1(void);
extern void fade_to_black(s32);
extern s32 level_name_hook_zero(void);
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
extern s32 func_00381C68(void);
extern void screen_dim_request(void);
extern s32 front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void gui_update(void);
extern void quick_select_request_reset_front(void);
extern void rotated_quad_flag_clear(void);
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

void overlay_update_boot_us(void) {
    f32 delta[4] __attribute__((aligned(16)));
    f32 target[4] __attribute__((aligned(16)));
    f32 transform[16];
    f32 distance;
    struct OverlayDialog *dlg, *dlg3;

    front_sound_update_us();
    D_U_001D9DD0_003E2258 = overlay_dialog_us.unk_94;
    if (overlay_dialog_us.input_delay)
        --overlay_dialog_us.input_delay;
    if (overlay_dialog_us.unk_7C)
        --overlay_dialog_us.unk_7C;
    switch (overlay_dialog_us.state) {
    case 2:
        ++overlay_dialog_us.unk_5C;
        if (overlay_dialog_us.unk_5C > 0x5A && overlay_dialog_us.unk_60)
            --overlay_dialog_us.unk_60;
        if (D_001D4CE8_003E2258 == 3) {
            game_mode_push(4, 2, 1, 0, 0);
            break;
        }
        if (overlay_dialog_us.unk_5C >= 0x79 && (D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40))) {
            if (!D_001A7E18_003E2258[0x120 / 2])
                D_001A7E18_003E2258[0x120 / 2] = 1;
            level_sound_play(4, 0, 0);
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 5:
        ++overlay_dialog_us.unk_5C;
        if (overlay_dialog_us.unk_5C > 0x1E && overlay_dialog_us.unk_60)
            --overlay_dialog_us.unk_60;
        if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40))) {
            D_001D4CEC_003E2258 &= ~0x40;
            level_1_requested_us[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 4:
        ++overlay_dialog_us.unk_5C;
        if (overlay_dialog_us.unk_5C > 0x1E && overlay_dialog_us.unk_60)
            --overlay_dialog_us.unk_60;
        if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40))) {
            level_1_requested_us[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 3:
        switch (overlay_dialog_us.state2) {
        case 0:
            if (!overlay_dialog_us.input_delay)
                overlay_dialog_us.state2 = 1;
            break;
        case 1:
            if (D_001D52FC_003E2258->pressed & 0x10) {
                game_mode_pop(0, 0);
                break;
            }
            if (D_001D52FC_003E2258->pressed & PAD_CONFIRM) {
                fade_to_black(4);
                D_U_001DA268_003E2258 = 0;
                overlay_dialog_us.state2 = 2;
                overlay_dialog_us.unk_5C = 0x258;
            }
            break;
        case 2:
            if (!overlay_dialog_us.unk_5C || --overlay_dialog_us.unk_5C == 0) {
                D_U_001DA268_003E2258 = 1;
                overlay_dialog_us.state2 = 3;
                break;
            }
            if (D_001D52FC_003E2258->pressed & 0x10) {
                fade_to_black(4);
                D_U_001DA268_003E2258 = 1;
                game_mode_pop(0, 0);
                break;
            } else if (D_001D52FC_003E2258->pressed & PAD_CONFIRM) {
                D_U_001DA268_003E2258 = 0;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 3:
            if (!(D_001D52FC_003E2258->pressed & PAD_CONFIRM))
                break;
        default:
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 1:
        if (D_U_001D5B90_003E2258 != -2)
            break;
        ++overlay_dialog_us.unk_5C;
        if (overlay_dialog_us.unk_5C > 0x1E && overlay_dialog_us.unk_60)
            --overlay_dialog_us.unk_60;
        switch (D_001D4CE8_003E2258) {
        case 3:
            if (overlay_dialog_us.unk_60 || !(D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40)))
                break;
            D_001D4CEC_003E2258 &= ~1;
            D_001D4CEC_003E2258 &= ~0x400;
            overlay_dialog_us.answer = 2;
            if (D_U_001D5BDD_003E2258) {
                screen_change_set_delay(5);
                game_mode_push(3, 2, 7, 0, 0);
                break;
            }
            game_mode_pop(0, 0);
            break;
        case 8:
            if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x20)) {
                D_001D4CEC_003E2258 |= 8;
                overlay_dialog_us.answer = 2;
                break;
            }
            if (overlay_dialog_us.input_delay || !(D_001D52FC_003E2258->pressed & 0x10))
                break;
            if (D_U_001D5BDD_003E2258) {
                overlay_dialog_us.answer = 2;
                request_level_1();
                break;
            }
            D_001D4CEC_003E2258 |= 0x20;
            if (!level_name_hook_zero())
                D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.answer = 1;
            if (!D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 15:
            if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x20)) {
                save_card_answer_yes();
                overlay_dialog_us.answer = 2;
                break;
            }
            if (overlay_dialog_us.input_delay || !(D_001D52FC_003E2258->pressed & 0x10))
                break;
            if (D_U_001D5BDD_003E2258) {
                overlay_dialog_us.answer = 2;
                request_level_1();
                break;
            }
            D_001D4CEC_003E2258 |= 0x20;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.answer = 1;
            if (!D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case ASIA_OR(31, 33):
            if (D_001D52FC_003E2258->pressed & 0x20) {
                save_card_answer_yes();
                break;
            }
            if (D_001D52FC_003E2258->pressed & 0x10) {
                save_card_answer_no();
                save_card_clear_requests();
            }
            break;
        case 22:
            if (overlay_dialog_us.unk_60 || !(D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40)))
                break;
            D_001D4CEC_003E2258 &= ~0x40;
            D_001D4CEC_003E2258 &= ~0x400;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.answer = 2;
                        if (D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
            } else {
                game_mode_pop(0, 0);
            }
            break;
        case 19:
        case 20:
        case 24:
            if (overlay_dialog_us.unk_68 > 0) {
                if (--overlay_dialog_us.unk_68 <= 0) {
                    if (D_00142430_003E2258.unk_08 == 2) {
                        if (!D_00142430_003E2258.unk_10) {
                            D_001D4CE8_003E2258 = 0xB;
                        } else if (D_00142430_003E2258.unk_10 == -1) {
                            D_001D4CE8_003E2258 = 0xB;
                            D_00142430_003E2258.unk_10 = 0;
                        } else if (D_00142430_003E2258.unk_10 == -2) {
                            D_001D4CE8_003E2258 = 7;
                        } else {
                            D_001D4CE8_003E2258 = 0xE;
                        }
                        game_mode_pop(0, 0);
                    } else {
                        overlay_dialog_us.answer = 2;
                        request_level_1();
                    }
                    break;
                }
            } else {
                if (overlay_dialog_us.unk_60 || !(D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40)))
                    break;
                if (D_U_001D5BDD_003E2258) {
                    overlay_dialog_us.unk_68 = 0xF;
                } else {
                    D_001D4CEC_003E2258 &= ~0x40;
                    D_001D4CEC_003E2258 &= ~0x400;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    overlay_dialog_us.answer = 2;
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
            if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x10)) {
                overlay_dialog_us.answer = 1;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 21:
            if (D_U_001D5BDC_003E2258 && !D_U_001DA020_003E2258) {

                if (overlay_dialog_us.unk_60)
                    break;
                if (D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40)) {
                    game_reset_to_new();
                    overlay_dialog_us.answer = 2;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    D_001D4CEC_003E2258 |= 0x20;
                    request_level_1();
                    break;
                }
                if (!(D_001D52FC_003E2258->pressed & 0x10))
                    break;
                overlay_dialog_us.answer = 1;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            if (D_U_001D5BDD_003E2258) {
                if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40))) {
                    overlay_dialog_us.answer = 2;
                    request_level_1();
                }
                break;
            }
            if (overlay_dialog_us.unk_60)
                break;
            if (!(D_001D52FC_003E2258->pressed & 0x10))
                break;
            overlay_dialog_us.answer = 1;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            game_mode_pop(0, 0);
            break;
        case 26:
        case 27:
            dlg = &overlay_dialog_us;
            if (dlg->unk_60)
                break;
            if (D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40)) {
                game_reset_to_new();
                dlg->answer = 2;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                D_001D4CEC_003E2258 |= 0x20;
                request_level_1();
                break;
            }
            if (D_001D52FC_003E2258->pressed & 0x10) {
                dlg->answer = 1;
                D_001D4CEC_003E2258 |= 0x20;
                game_mode_pop(0, 0);
            }
            break;
        case 6:
            if (D_U_001D5BDC_003E2258) {
                if (!D_U_001DA020_003E2258) {
                    dlg3 = &overlay_dialog_us;
                    if (dlg3->unk_60)
                        break;
                    if (D_001D52FC_003E2258->pressed & ASIA_OR(0x20, 0x40)) {
                        game_reset_to_new();
                        dlg3->answer = 2;
                        D_001D4CEC_003E2258 &= ~2;
                        D_001D4CEC_003E2258 &= ~4;
                        request_level_1();
                    }
                    if (!dlg3->unk_60 && (D_001D52FC_003E2258->pressed & 0x10)) {
                        dlg3->answer = 1;
                        D_001D4CEC_003E2258 |= 0x20;
                        D_001D4CEC_003E2258 &= ~2;
                        D_001D4CEC_003E2258 &= ~4;
                        game_mode_pop(0, 0);
                    }
                    break;
                }
                if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x10)) {
                    overlay_dialog_us.answer = 1;
                    D_001D4CEC_003E2258 |= 0x20;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    D_001D4CEC_003E2258 &= ~1;
                    game_mode_pop(0, 0);
                }
                break;
            } else if (D_U_001D5BDD_003E2258) {
                if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x20)) {
                    overlay_dialog_us.answer = 2;
                    request_level_1();
                }
                break;
            }
            if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x10)) {
                overlay_dialog_us.answer = 1;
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
        switch (overlay_dialog_us.state2) {
        case 0:
            overlay_dialog_us.position = D_U_00222480_003E2258.position;
            overlay_dialog_us.angles = D_U_00222480_003E2258.angles;
            overlay_dialog_us.state2 = 1;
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
                        vec_sub_ab(delta, &D_U_00222480_003E2258.position, &D_U_001D9E90_003E2258);
            distance = vec_length(delta);
            approach_eased(&distance, &overlay_dialog_us.unk_6C, (f32)overlay_camera_distance_us, 0.041666668f, 0.041666668f, 5.0000005f);
            vec_set_length(delta, delta, distance);
                        vec_add_ab(&D_U_00222480_003E2258.position, delta, &D_U_001D9E90_003E2258);
            camera_turn_toward_focus(&overlay_dialog_us.vel_x, 0);
            if ((f32)overlay_camera_distance_us <= distance)
                overlay_dialog_us.state2 = 2;
            break;
        case 2:
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            if (D_001D52FC_003E2258->analog_unblocked[2] != 0.0f || D_001D52FC_003E2258->analog_unblocked[3] != 0.0f) {
                *(vu0_q *)target = 0;
                target[1] = D_001D52FC_003E2258->analog_unblocked[2];
                target[2] = D_001D52FC_003E2258->analog_unblocked[3];
                *(vu0_q *)delta = *(vu0_q *)target;
                vec_rotate_by_matrix(delta, delta, D_U_00222480_003E2258.matrix);
                vec_clamp_length(delta, 1.0f);
                vec_scale(delta, delta, (f32)-overlay_camera_distance_us * (camera_orbit_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME));
                camera_orbit_offset(delta);
            }
            camera_turn_toward_focus(&overlay_dialog_us.vel_x, 1);
            camera_roll_by_input_us((f32 *)(D_001D52FC_003E2258->analog));
            break;
        case 3: {
            f32 speed;
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            speed = (f32)overlay_camera_distance_us * (camera_orbit_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                        vec_sub_ab(target, &overlay_dialog_us, &D_U_001D9E90_003E2258);
            vec_set_length(target, target, (f32)overlay_camera_distance_us);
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
            camera_turn_toward_focus(&overlay_dialog_us.vel_x, 1);
            if (vec_length(delta) < speed - 0.01f) {
                D_U_001D9DD4_003E2258 = 2;
                *(vu0_q *)&overlay_dialog_us.unk_20 = *(vu0_q *)&D_U_00222480_003E2258.position;
                matrix_to_angles(D_U_00222480_003E2258.matrix, &overlay_dialog_us.angles2);
                overlay_dialog_us.state2 = 4;
            }
            break;
        }
        case 4:
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            approach_eased(&overlay_dialog_us.unk_6C, &overlay_dialog_us.vel_x, 1.0f, 0.00055555557f, 0.00055555557f, 0.025000002f);
            vec3_lerp(&D_U_00222480_003E2258, &overlay_dialog_us.unk_20, &overlay_dialog_us, overlay_dialog_us.unk_6C);
            matrix_from_angles_xyz(delta, &overlay_dialog_us.angles2);
            matrix_from_angles_xyz(target, &overlay_dialog_us.angles);
            quat_nlerp_shortest(transform, delta, target, overlay_dialog_us.unk_6C);
            front_mat3_from_quat(transform, D_U_00222480_003E2258.matrix);
            if (overlay_dialog_us.unk_6C >= 1.0f)
                game_mode_pop(0, 0);
            break;
        }
        overlay_dialog_us.unk_7E = 1;
        if ((D_001D52FC_003E2258->pressed & 0x500) && overlay_dialog_us.state2 == 2) {
            overlay_dialog_us.unk_6C = 0.0f;
            overlay_dialog_us.state2 = 3;
            overlay_dialog_us.vel_x = 0.0f;
        }
        if ((unsigned)(D_001D545C_003E2258 - 22) < 2) {
            OverlayMoby *object = D_U_001DA51C_003E2258;
            if (object < D_U_001DA520_003E2258) {
                do {
                    if (object->oclass == 0xD3D && object->update)
                        object->update(object);
                    ++object;
                } while (object < D_U_001DA520_003E2258);
            }
        }
        break;
    case 7:
        switch (overlay_dialog_us.state2) {
        case 0:
            overlay_dialog_us.unk_7E = 1;
            overlay_dialog_us.state2 = 1;
            if (hero_body_kind_us[0] != 1)
                func_00381C68();
            unlock_state_rows_force_all_holostar_clank_us = 0;
            quick_select_frames_left_us = quick_select_min_frames_us;
            screen_dim_request();
            quick_select_pause_start_countdown_front();
            break;
        case 1:
            if (hero_body_kind_us[0] != 1) {
                func_00381C68();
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
                ++overlay_dialog_us.state2;
            break;
        case 2:
            if (hero_body_kind_us[0] != 1) {
                func_00381C68();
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
                ++overlay_dialog_us.state2;
            }
            break;
        case 3:
            if (hero_body_kind_us[0] != 1)
                func_00381C68();
            quick_select_request_reset_front();
            rotated_quad_flag_clear();
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 8:
        dlg = &overlay_dialog_us;
        if (dlg->state2 != 2) {
            if (dlg->state2 >= 3)
                break;
            if (dlg->state2 < 0)
                break;
            ++dlg->state2;
            break;
        }
        game_mode_push(3, 2, dlg->mode, 0, 0);
        screen_change_set_delay(3);
        goto advance;
    case 9:
        dlg = &overlay_dialog_us;
        switch (dlg->state2) {
        case 1:
            if (D_001D52FC_003E2258->menu_pressed & dlg->unk_8C) {
                dlg->answer = 2;
                game_mode_pop(0, 0);
            } else if (D_001D52FC_003E2258->menu_pressed & dlg->unk_90) {
                dlg->answer = 1;
                game_mode_pop(0, 0);
            }
            break;
        case 0:
            goto initialize;
        }
        break;
    case 10:
        dlg = &overlay_dialog_us;
        switch (dlg->state2) {
        case 0:
initialize:
            overlay_answer_clear();
advance:
            ++dlg->state2;
            break;
        case 1:
            if (D_001D52FC_003E2258->menu_pressed & dlg->unk_8C) {
                dlg->answer = 2;
                level_sound_play(0x12, 0, 0);
                game_mode_pop(0, 0);
            }
            break;
        default:
            break;
        }
        break;
    case 11:
        switch (overlay_dialog_us.state2) {
        case 0:
            overlay_answer_clear();
            ++overlay_dialog_us.state2;
            if (D_001D5520_003E2258) {
                D_001D5520_003E2258 = !D_001D5520_003E2258;
                video_mode_apply();
                game_mode_pop(overlay_dialog_us.mode, 0);
                break;
            }
            break;
        case 1:
            if (D_001D52FC_003E2258->menu_pressed & 0x40) {
                overlay_dialog_us.answer = 2;
                ++overlay_dialog_us.state2;
            } else if (D_001D52FC_003E2258->menu_held & 0x10) {
                overlay_dialog_us.answer = 1;
                game_mode_pop(overlay_dialog_us.mode, 0);
                break;
            }
            break;
        case 2:
            overlay_dialog_us.unk_5C = 0x384;
            overlay_dialog_us.unk_60 = 0;
            ++overlay_dialog_us.state2;
            overlay_dialog_us.answer = 0;
            D_001D5520_003E2258 = !D_001D5520_003E2258;
            video_mode_apply();
            break;
        case 3:
            if (D_001D52FC_003E2258->menu_pressed & 0x20)
                overlay_dialog_us.answer = 2;
            else if (D_001D52FC_003E2258->menu_pressed & 0x10)
                overlay_dialog_us.answer = 1;
            --overlay_dialog_us.unk_5C;
            if (overlay_dialog_us.unk_5C <= 0)
                goto advanceConfirm;
            if (!overlay_dialog_us.answer)
                break;
            goto advanceConfirm;
        case 4:
            if (overlay_dialog_us.answer < 0)
                goto advanceConfirm;
            if (overlay_dialog_us.answer < 2) {
                D_001D5520_003E2258 = !D_001D5520_003E2258;
                video_mode_apply();
            }
advanceConfirm:
            ++overlay_dialog_us.state2;
            break;
        case 5:
            game_mode_pop(overlay_dialog_us.mode, 0);
            break;
        }
        break;
    case 12:
        camera_manager_update();
        break;
    }
}
#else
#include "vu0.h"

extern void quick_select_pause_start_countdown_front(void);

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

extern struct Pad *D_001D52FC_003E2258;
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
extern f32 D_U_001D9508;
extern OverlayMoby *D_U_001DA51C_003E2258;

extern struct OverlayDialog overlay_dialog_us;
extern OverlayCardState D_00142430_003E2258;
extern u16 D_001A7E18_003E2258[];
extern s32 level_1_requested_us[];
extern u8 hero_body_kind_us[];
extern OverlayCameraPose D_U_00222480_003E2258;


extern s32 sound_update_boot_us(void);
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void screen_change_set_delay(s32);
extern void game_mode_pop(s32, s32);
extern void level_sound_play(s32, s32, s32);
extern void challenge_mode_reset(s32);
extern void request_level_1(void);
extern void fade_to_black(s32);
extern s32 level_name_hook_zero(void);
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
extern void camera_roll_us(f32 *);
extern void camera_turn_to_focus_us(f32 *, s32);
extern void camera_orbit_offset(f32 *);
extern void video_mode_apply(void);
extern void matrix_transpose_rotation(void *, void *);
extern void matrix_to_angles(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern s32 func_U_00381C90(void);
extern void screen_dim_request(void);
extern s32 front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void gui_update(void);
extern void quick_select_request_reset_front(void);
extern void rotated_quad_flag_clear(void);
extern void camera_manager_update(void);
extern void quick_select_camera_orbit_boot_us(void);
extern void quick_select_ring_init_boot_us(void);
extern void quick_select_ring_update_boot_us(void);
extern void quick_select_ring_draw(void);
extern void clank_ring_init_us(void);
extern void clank_ring_update_us(void);
extern void clank_ring_draw(void);
extern void hud_health_show(s32);
extern void hud_bolts_show(s32);
extern void overlay_answer_clear(void);

/* Per-frame update of the overlay state machine: counts down its timers and, by state, handles
   button presses on dialogs, moves the camera for the look-around state, runs the quick-select
   pause and the display mode confirmation. */
void overlay_update_boot_us(void) {
    f32 delta[4] __attribute__((aligned(16)));
    f32 target[4] __attribute__((aligned(16)));
    f32 transform[16];
    f32 distance;
    struct OverlayDialog *dlg, *dlg3;

    sound_update_boot_us();
    D_U_001D9DD0_003E2258 = overlay_dialog_us.unk_94;
    if (overlay_dialog_us.input_delay)
        --overlay_dialog_us.input_delay;
    if (overlay_dialog_us.unk_7C)
        --overlay_dialog_us.unk_7C;
    switch (overlay_dialog_us.state) {
    case 2:
        ++overlay_dialog_us.unk_5C;
        if (overlay_dialog_us.unk_5C > 0x5A && overlay_dialog_us.unk_60)
            --overlay_dialog_us.unk_60;
        if (D_001D4CE8_003E2258 == 3) {
            game_mode_push(4, 2, 1, 0, 0);
            break;
        }
        if (overlay_dialog_us.unk_5C >= 0x79 && (D_001D52FC_003E2258->pressed & 0x40)) {
            if (!D_001A7E18_003E2258[0x120 / 2])
                D_001A7E18_003E2258[0x120 / 2] = 1;
            level_sound_play(4, 0, 0);
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 5:
        ++overlay_dialog_us.unk_5C;
        if (overlay_dialog_us.unk_5C > 0x1E && overlay_dialog_us.unk_60)
            --overlay_dialog_us.unk_60;
        if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x40)) {
            D_001D4CEC_003E2258 &= ~0x40;
            level_1_requested_us[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 4:
        ++overlay_dialog_us.unk_5C;
        if (overlay_dialog_us.unk_5C > 0x1E && overlay_dialog_us.unk_60)
            --overlay_dialog_us.unk_60;
        if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x40)) {
            level_1_requested_us[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 3:
        switch (overlay_dialog_us.state2) {
        case 0:
            if (!overlay_dialog_us.input_delay)
                overlay_dialog_us.state2 = 1;
            break;
        case 1:
            if (D_001D52FC_003E2258->pressed & 0x10) {
                game_mode_pop(0, 0);
                break;
            }
            if (D_001D52FC_003E2258->pressed & 0x40) {
                fade_to_black(4);
                D_U_001DA268_003E2258 = 0;
                overlay_dialog_us.state2 = 2;
                overlay_dialog_us.unk_5C = 0x258;
            }
            break;
        case 2:
            if (!overlay_dialog_us.unk_5C || --overlay_dialog_us.unk_5C == 0) {
                D_U_001DA268_003E2258 = 1;
                overlay_dialog_us.state2 = 3;
                break;
            }
            if (D_001D52FC_003E2258->pressed & 0x10) {
                fade_to_black(4);
                D_U_001DA268_003E2258 = 1;
                game_mode_pop(0, 0);
                break;
            } else if (D_001D52FC_003E2258->pressed & 0x40) {
                D_U_001DA268_003E2258 = 0;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 3:
            if (!(D_001D52FC_003E2258->pressed & 0x40))
                break;
        default:
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 1:
        if (D_U_001D5B90_003E2258 != -2)
            break;
        ++overlay_dialog_us.unk_5C;
        if (overlay_dialog_us.unk_5C > 0x1E && overlay_dialog_us.unk_60)
            --overlay_dialog_us.unk_60;
        switch (D_001D4CE8_003E2258) {
        case 3:
            if (overlay_dialog_us.unk_60 || !(D_001D52FC_003E2258->pressed & 0x40))
                break;
            D_001D4CEC_003E2258 &= ~1;
            overlay_dialog_us.answer = 2;
            if (D_U_001D5BDD_003E2258) {
                screen_change_set_delay(5);
                game_mode_push(3, 2, 7, 0, 0);
                break;
            }
            game_mode_pop(0, 0);
            break;
        case 8:
            if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x20)) {
                D_001D4CEC_003E2258 |= 8;
                overlay_dialog_us.answer = 2;
                break;
            }
            if (overlay_dialog_us.input_delay || !(D_001D52FC_003E2258->pressed & 0x10))
                break;
            if (D_U_001D5BDD_003E2258) {
                overlay_dialog_us.answer = 2;
                request_level_1();
                break;
            }
            D_001D4CEC_003E2258 |= 0x20;
            if (!level_name_hook_zero())
                D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.answer = 1;
            if (!D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 15:
            if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x20)) {
                save_card_answer_yes();
                overlay_dialog_us.answer = 2;
                break;
            }
            if (overlay_dialog_us.input_delay || !(D_001D52FC_003E2258->pressed & 0x10))
                break;
            if (D_U_001D5BDD_003E2258) {
                overlay_dialog_us.answer = 2;
                request_level_1();
                break;
            }
            D_001D4CEC_003E2258 |= 0x20;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.answer = 1;
            if (!D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 33:
            if (D_001D52FC_003E2258->pressed & 0x20) {
                save_card_answer_yes();
                break;
            }
            if (D_001D52FC_003E2258->pressed & 0x10) {
                save_card_answer_no();
                save_card_clear_requests();
            }
            break;
        case 22:
            if (overlay_dialog_us.unk_60 || !(D_001D52FC_003E2258->pressed & 0x40))
                break;
            D_001D4CEC_003E2258 &= ~0x40;
            D_001D4CEC_003E2258 &= ~0x400;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            overlay_dialog_us.answer = 2;
            /* BUG: both branches do the same. */
            if (D_U_001D5BDC_003E2258) {
                game_mode_pop(0, 0);
            } else {
                game_mode_pop(0, 0);
            }
            break;
        case 19:
        case 20:
        case 24:
            if (overlay_dialog_us.unk_68 > 0) {
                if (--overlay_dialog_us.unk_68 <= 0) {
                    if (D_00142430_003E2258.unk_08 == 2) {
                        if (!D_00142430_003E2258.unk_10) {
                            D_001D4CE8_003E2258 = 0xB;
                        } else if (D_00142430_003E2258.unk_10 == -1) {
                            D_001D4CE8_003E2258 = 0xB;
                            D_00142430_003E2258.unk_10 = 0;
                        } else if (D_00142430_003E2258.unk_10 == -2) {
                            D_001D4CE8_003E2258 = 7;
                        } else {
                            D_001D4CE8_003E2258 = 0xE;
                        }
                        game_mode_pop(0, 0);
                    } else {
                        overlay_dialog_us.answer = 2;
                        request_level_1();
                    }
                    break;
                }
            } else {
                if (overlay_dialog_us.unk_60 || !(D_001D52FC_003E2258->pressed & 0x40))
                    break;
                if (D_U_001D5BDD_003E2258) {
                    overlay_dialog_us.unk_68 = 0xF;
                } else {
                    D_001D4CEC_003E2258 &= ~0x40;
                    D_001D4CEC_003E2258 &= ~0x400;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    overlay_dialog_us.answer = 2;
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
            if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x10)) {
                overlay_dialog_us.answer = 1;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 21:
            if (D_U_001D5BDC_003E2258 && !D_U_001DA020_003E2258) {

                if (overlay_dialog_us.unk_60)
                    break;
                if (D_001D52FC_003E2258->pressed & 0x40) {
                    game_reset_to_new();
                    overlay_dialog_us.answer = 2;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    D_001D4CEC_003E2258 |= 0x20;
                    request_level_1();
                    break;
                }
                if (!(D_001D52FC_003E2258->pressed & 0x10))
                    break;
                overlay_dialog_us.answer = 1;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            if (D_U_001D5BDD_003E2258) {
                if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x40)) {
                    overlay_dialog_us.answer = 2;
                    request_level_1();
                }
                break;
            }
            if (overlay_dialog_us.unk_60)
                break;
            if (!(D_001D52FC_003E2258->pressed & 0x10))
                break;
            overlay_dialog_us.answer = 1;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            game_mode_pop(0, 0);
            break;
        case 26:
        case 27:
            dlg = &overlay_dialog_us;
            if (dlg->unk_60)
                break;
            if (D_001D52FC_003E2258->pressed & 0x40) {
                game_reset_to_new();
                dlg->answer = 2;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                D_001D4CEC_003E2258 |= 0x20;
                request_level_1();
                break;
            }
            if (D_001D52FC_003E2258->pressed & 0x10) {
                dlg->answer = 1;
                D_001D4CEC_003E2258 |= 0x20;
                game_mode_pop(0, 0);
            }
            break;
        case 6:
            if (D_U_001D5BDC_003E2258) {
                if (!D_U_001DA020_003E2258) {
                    dlg3 = &overlay_dialog_us;
                    if (dlg3->unk_60)
                        break;
                    if (D_001D52FC_003E2258->pressed & 0x40) {
                        game_reset_to_new();
                        dlg3->answer = 2;
                        D_001D4CEC_003E2258 &= ~2;
                        D_001D4CEC_003E2258 &= ~4;
                        request_level_1();
                    }
                    if (!dlg3->unk_60 && (D_001D52FC_003E2258->pressed & 0x10)) {
                        dlg3->answer = 1;
                        D_001D4CEC_003E2258 |= 0x20;
                        D_001D4CEC_003E2258 &= ~2;
                        D_001D4CEC_003E2258 &= ~4;
                        game_mode_pop(0, 0);
                    }
                    break;
                }
            } else if (D_U_001D5BDD_003E2258) {
                if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x20)) {
                    overlay_dialog_us.answer = 2;
                    request_level_1();
                }
                break;
            }
            if (!overlay_dialog_us.unk_60 && (D_001D52FC_003E2258->pressed & 0x10)) {
                overlay_dialog_us.answer = 1;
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
        switch (overlay_dialog_us.state2) {
        case 0:
            overlay_dialog_us.position = D_U_00222480_003E2258.position;
            overlay_dialog_us.angles = D_U_00222480_003E2258.angles;
            overlay_dialog_us.state2 = 1;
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
            approach_eased(&distance, &overlay_dialog_us.unk_6C, (f32)overlay_camera_distance_us, 0.041666668f, 0.041666668f, 5.0000005f);
            vec_set_length(delta, delta, distance);
            /* VU0 in retail: vadd.xyz */
            vec_add_ab(&D_U_00222480_003E2258.position, delta, &D_U_001D9E90_003E2258);
            camera_turn_to_focus_us(&overlay_dialog_us.vel_x, 0);
            if ((f32)overlay_camera_distance_us <= distance)
                overlay_dialog_us.state2 = 2;
            break;
        case 2:
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            if (D_001D52FC_003E2258->analog_unblocked[2] != 0.0f || D_001D52FC_003E2258->analog_unblocked[3] != 0.0f) {
                *(vu0_q *)target = 0;
                target[1] = D_001D52FC_003E2258->analog_unblocked[2];
                target[2] = D_001D52FC_003E2258->analog_unblocked[3];
                *(vu0_q *)delta = *(vu0_q *)target;
                vec_rotate_by_matrix(delta, delta, D_U_00222480_003E2258.matrix);
                vec_clamp_length(delta, 1.0f);
                vec_scale(delta, delta, (f32)-overlay_camera_distance_us * (D_U_001D9508 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME));
                camera_orbit_offset(delta);
            }
            camera_turn_to_focus_us(&overlay_dialog_us.vel_x, 1);
            camera_roll_us((f32 *)(D_001D52FC_003E2258->analog));
            break;
        case 3: {
            f32 speed;
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            speed = (f32)overlay_camera_distance_us * (D_U_001D9508 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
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
            camera_turn_to_focus_us(&overlay_dialog_us.vel_x, 1);
            if (vec_length(delta) < speed - 0.01f) {
                D_U_001D9DD4_003E2258 = 2;
                *(vu0_q *)&overlay_dialog_us.unk_20 = *(vu0_q *)&D_U_00222480_003E2258.position;
                matrix_to_angles(D_U_00222480_003E2258.matrix, &overlay_dialog_us.angles2);
                overlay_dialog_us.state2 = 4;
            }
            break;
        }
        case 4:
            if (D_001D545C_003E2258 != 0xB)
                D_U_001D9DD0_003E2258 = 3;
            approach_eased(&overlay_dialog_us.unk_6C, &overlay_dialog_us.vel_x, 1.0f, 0.00055555557f, 0.00055555557f, 0.025000002f);
            vec3_lerp(&D_U_00222480_003E2258, &overlay_dialog_us.unk_20, &overlay_dialog_us, overlay_dialog_us.unk_6C);
            matrix_from_angles_xyz(delta, &overlay_dialog_us.angles2);
            matrix_from_angles_xyz(target, &overlay_dialog_us.angles);
            quat_nlerp_shortest(transform, delta, target, overlay_dialog_us.unk_6C);
            front_mat3_from_quat(transform, D_U_00222480_003E2258.matrix);
            if (overlay_dialog_us.unk_6C >= 1.0f)
                game_mode_pop(0, 0);
            break;
        }
        overlay_dialog_us.unk_7E = 1;
        if ((D_001D52FC_003E2258->pressed & 0x500) && overlay_dialog_us.state2 == 2) {
            overlay_dialog_us.unk_6C = 0.0f;
            overlay_dialog_us.state2 = 3;
            overlay_dialog_us.vel_x = 0.0f;
        }
        if ((unsigned)(D_001D545C_003E2258 - 22) < 2) {
            OverlayMoby *object = D_U_001DA51C_003E2258;
            if (object < D_U_001DA520_003E2258) {
                do {
                    if (object->oclass == 0xD3D && object->update)
                        object->update(object);
                    ++object;
                } while (object < D_U_001DA520_003E2258);
            }
        }
        break;
    case 7:
        switch (overlay_dialog_us.state2) {
        case 0:
            overlay_dialog_us.unk_7E = 1;
            overlay_dialog_us.state2 = 1;
            if (hero_body_kind_us[0] != 1)
                func_U_00381C90();
            unlock_state_rows_force_all_holostar_clank_us = 0;
            quick_select_frames_left_us = quick_select_min_frames_us;
            screen_dim_request();
            quick_select_pause_start_countdown_front();
            break;
        case 1:
            if (hero_body_kind_us[0] != 1) {
                func_U_00381C90();
                front_hud_widget_set(0x23, 0, quick_select_ring_init_boot_us, quick_select_ring_update_boot_us, quick_select_ring_draw, 0, 0);
            } else {
                front_hud_widget_set(0x23, 0, clank_ring_init_us, clank_ring_update_us, clank_ring_draw, 0, 0);
            }
            gui_update();
            quick_select_camera_orbit_boot_us();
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
                ++overlay_dialog_us.state2;
            break;
        case 2:
            if (hero_body_kind_us[0] != 1) {
                func_U_00381C90();
                front_hud_widget_set(0x23, 0, quick_select_ring_init_boot_us, quick_select_ring_update_boot_us, quick_select_ring_draw, 0, 0);
            } else {
                front_hud_widget_set(0x23, 0, clank_ring_init_us, clank_ring_update_us, clank_ring_draw, 0, 0);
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
                ++overlay_dialog_us.state2;
            }
            break;
        case 3:
            if (hero_body_kind_us[0] != 1)
                func_U_00381C90();
            quick_select_request_reset_front();
            rotated_quad_flag_clear();
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 8:
        dlg = &overlay_dialog_us;
        if (dlg->state2 != 2) {
            if (dlg->state2 >= 3)
                break;
            if (dlg->state2 < 0)
                break;
            ++dlg->state2;
            break;
        }
        game_mode_push(3, 2, dlg->mode, 0, 0);
        screen_change_set_delay(3);
        goto advance;
    case 9:
        dlg = &overlay_dialog_us;
        switch (dlg->state2) {
        case 1:
            if (D_001D52FC_003E2258->menu_pressed & dlg->unk_8C) {
                dlg->answer = 2;
                game_mode_pop(0, 0);
            } else if (D_001D52FC_003E2258->menu_pressed & dlg->unk_90) {
                dlg->answer = 1;
                game_mode_pop(0, 0);
            }
            break;
        case 0:
            goto initialize;
        }
        break;
    case 10:
        dlg = &overlay_dialog_us;
        switch (dlg->state2) {
        case 0:
initialize:
            overlay_answer_clear();
advance:
            ++dlg->state2;
            break;
        case 1:
            if (D_001D52FC_003E2258->menu_pressed & dlg->unk_8C) {
                dlg->answer = 2;
                level_sound_play(0x12, 0, 0);
                game_mode_pop(0, 0);
            }
            break;
        default:
            break;
        }
        break;
    case 11:
        switch (overlay_dialog_us.state2) {
        case 0:
            overlay_answer_clear();
            ++overlay_dialog_us.state2;
            if (D_001D5520_003E2258) {
                D_001D5520_003E2258 = !D_001D5520_003E2258;
                video_mode_apply();
                game_mode_pop(overlay_dialog_us.mode, 0);
                break;
            }
            break;
        case 1:
            if (D_001D52FC_003E2258->menu_pressed & 0x40) {
                overlay_dialog_us.answer = 2;
                ++overlay_dialog_us.state2;
            } else if (D_001D52FC_003E2258->menu_held & 0x10) {
                overlay_dialog_us.answer = 1;
                game_mode_pop(overlay_dialog_us.mode, 0);
                break;
            }
            break;
        case 2:
            overlay_dialog_us.unk_5C = 0x384;
            overlay_dialog_us.unk_60 = 0;
            ++overlay_dialog_us.state2;
            overlay_dialog_us.answer = 0;
            D_001D5520_003E2258 = !D_001D5520_003E2258;
            video_mode_apply();
            break;
        case 3:
            if (D_001D52FC_003E2258->menu_pressed & 0x20)
                overlay_dialog_us.answer = 2;
            else if (D_001D52FC_003E2258->menu_pressed & 0x10)
                overlay_dialog_us.answer = 1;
            --overlay_dialog_us.unk_5C;
            if (overlay_dialog_us.unk_5C <= 0)
                goto advanceConfirm;
            if (!overlay_dialog_us.answer)
                break;
            goto advanceConfirm;
        case 4:
            if (overlay_dialog_us.answer < 0)
                goto advanceConfirm;
            if (overlay_dialog_us.answer < 2) {
                D_001D5520_003E2258 = !D_001D5520_003E2258;
                video_mode_apply();
            }
advanceConfirm:
            ++overlay_dialog_us.state2;
            break;
        case 5:
            game_mode_pop(overlay_dialog_us.mode, 0);
            break;
        }
        break;
    case 12:
        camera_manager_update();
        break;
    }
}
#endif
/* localdecomp:end func_U_003E24C8 */
