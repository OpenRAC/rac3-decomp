#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/overlay_update_mp.h"
#include "structs/globals_save.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"

/* declared by functions of L39_00598780.c, which this file was cut from */
extern void level_sound_play_mp(s32, s32, s32);

/* localdecomp:start func_L39_00598E80 */
#include "vu0.h"


typedef struct {
    vu0_v4 unk_00;
    vu0_v4 angles;
    vu0_v4 start_position;
    vu0_v4 angles2;
    s32 state;
    s32 timer;
    u8 pad48[0x54 - 0x48];
    s32 arg;
    s32 step;
    s32 frame_count;
    s32 input_delay;
    u8 pad64[0x68 - 0x64];
    s32 timer2;
    f32 blend;
    f32 vel_x;
    u8 pad74[0x7C - 0x74];
    s16 hide_frames;
    s16 no_dim;
    u8 pad80[0x84 - 0x80];
    s16 result;
    u8 pad86[0x8C - 0x86];
    u32 confirm_buttons;
    u32 cancel_buttons;
    s32 unk_94;
} OverlayState;


extern s32 sound_update_mp(void);
extern void game_mode_set_apply_delay(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void save_screen_flags_set_2000(void);
extern void mp_l39_request_first_level(void);
extern void save_screen_set_flag_20(void);
extern void save_card_clear_requests(void);
extern void func_L01_003F19B0_00598E80(void);
extern s32 game_mode_pop_mp(s32, s32);
extern void func_L01_0041A008(s32);
extern f32 vec_length(void *);
extern void approach_eased(f32 *, f32 *, f32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void camera_turn_toward_focus(void *, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_clamp_length(void *, f32);
extern void vec_scale(void *, void *, f32);
extern void camera_orbit_offset(void *);
extern void matrix_to_angles(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern void camera_roll_by_input(void *);
extern void func_L01_00422388(void);
extern void screen_request_set_3(void);
extern void weapon_level_up_halfword_clear(void);
extern void video_mode_apply(void);
extern void camera_update_all_mp(void);

extern OverlayState mp_dialog_overlay;
extern OverlayViewPair view_camera_mp[];
extern f32 overlay_camera_focus_mp;
__asm__(".extern D_L39_0024BC50, 16");
extern struct MpMemcardBlock mp_memcard_block;
extern struct Pad *mp_active_pad;
__asm__(".extern D_L39_00241164, 16");
extern struct Moby *mp_moby_instances;
extern OverlayUpdateOverlayMoby *mp_level_moby_end;
__asm__(".extern D_L39_0024BF60, 16");
extern s32 card_dialog_state_mp;
__asm__(".extern D_L39_002403F8, 16");
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_002403FC, 16");
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern s32 video_mode_flag_mp;
__asm__(".extern D_L39_002413A0, 16");
extern s32 mp_menu_entry_mode;
__asm__(".extern D_L39_00241440, 16");
extern s32 mp_pending_game_mode;
extern u8 D_L39_002429AC;
__asm__(".extern D_L39_002429AC, 16");
extern u8 D_L39_002429AD;
__asm__(".extern D_L39_002429AD, 16");
extern u8 D_L39_002439FC;
__asm__(".extern D_L39_002439FC, 16");
extern u8 memcard_load_requested_mp;
__asm__(".extern D_L39_0024BE70, 16");
extern s32 local_hero_vehicle_view_mode;
__asm__(".extern D_L39_0024BB90, 16");
extern s32 level_occlusion_mode;
__asm__(".extern D_L39_0024BB94, 16");
extern s32 overlay_camera_distance;
__asm__(".extern D_001D71A4_sda, 4");
extern f32 D_001D71A8_sda;
__asm__(".extern D_001D71A8_sda, 4");
extern s32 D_001D7170_sda;
__asm__(".extern D_001D7170_sda, 4");
extern s32 D_001D7174_sda;
__asm__(".extern D_001D7174_sda, 4");
extern s32 D_001D7178_sda;
__asm__(".extern D_001D7178_sda, 4");

/* Per-frame update of the overlay: counts down its timers and acts on the current state. Message
   states answer button presses according to the prompt step, state 6 flies the camera to a
   preset view, and state 11 asks to confirm a display mode change and reverts it when 750 frames
   pass without an answer. */
void overlay_update_mp(void) {
    vu0_v4 offset;
    vu0_v4 target;
    OverlayViewBasis basis;
    f32 distance;
    OverlayUpdateOverlayMoby *moby;

    sound_update_mp();
    local_hero_vehicle_view_mode = mp_dialog_overlay.unk_94;
    if (mp_dialog_overlay.timer != 0) {
        mp_dialog_overlay.timer--;
    }
    if (mp_dialog_overlay.hide_frames != 0) {
        mp_dialog_overlay.hide_frames--;
    }
    switch (mp_dialog_overlay.state) {
    case 1:
        if (mp_pending_game_mode == -2) {
            mp_dialog_overlay.frame_count++;
            if (mp_dialog_overlay.frame_count >= 0x1A) {
                if (mp_dialog_overlay.input_delay != 0) {
                    mp_dialog_overlay.input_delay--;
                }
            }
            switch (card_dialog_state_mp) {
            case 3:
                if (mp_dialog_overlay.input_delay == 0) {
                    if (mp_active_pad->pressed & 0x40) {
                        mp_dialog_overlay.result = 2;
                        card_dialog_flags_mp &= ~1;
                        if (D_L39_002429AD != 0) {
                            game_mode_set_apply_delay(5);
                            game_mode_push_mp(3, 2, 7, 0, 0);
                        } else {
                            game_mode_pop_mp(0, 0);
                        }
                    }
                }
                break;
            case 8:
                if (mp_dialog_overlay.input_delay == 0) {
                    if (mp_active_pad->pressed & 0x20) {
                        mp_dialog_overlay.result = 2;
                        card_dialog_flags_mp |= 8;
                        break;
                    }
                }
                if (mp_dialog_overlay.timer == 0) {
                    if (mp_active_pad->pressed & 0x10) {
                        if (D_L39_002429AD != 0) {
                            mp_dialog_overlay.result = 2;
                            mp_l39_request_first_level();
                        } else {
                            mp_dialog_overlay.result = 1;
                            card_dialog_flags_mp |= 0x20;
                            card_dialog_flags_mp &= ~2;
                            card_dialog_flags_mp &= ~4;
                            if (D_L39_002429AC == 0) {
                                game_mode_pop_mp(6, 0);
                            }
                        }
                    }
                }
                break;
            case 15:
                if (mp_dialog_overlay.input_delay == 0) {
                    if (mp_active_pad->pressed & 0x20) {
                        save_screen_flags_set_2000();
                        mp_dialog_overlay.result = 2;
                        break;
                    }
                }
                if (mp_dialog_overlay.timer == 0) {
                    if (mp_active_pad->pressed & 0x10) {
                        if (D_L39_002429AD != 0) {
                            mp_dialog_overlay.result = 2;
                            mp_l39_request_first_level();
                        } else {
                            mp_dialog_overlay.result = 1;
                            card_dialog_flags_mp |= 0x20;
                            card_dialog_flags_mp &= ~2;
                            card_dialog_flags_mp &= ~4;
                            if (D_L39_002429AC == 0) {
                                game_mode_pop_mp(0, 0);
                            }
                        }
                    }
                }
                break;
            case 33: {
                u32 pad = mp_active_pad->pressed;
                if (pad & 0x20) {
                    save_screen_flags_set_2000();
                } else if (pad & 0x10) {
                    save_screen_set_flag_20();
                    save_card_clear_requests();
                }
                break;
            }
            case 22:
                if (mp_dialog_overlay.input_delay == 0) {
                    if (mp_active_pad->pressed & 0x40) {
                        card_dialog_flags_mp &= ~0x40;
                        card_dialog_flags_mp &= ~0x400;
                        card_dialog_flags_mp &= ~2;
                        card_dialog_flags_mp &= ~4;
                        mp_dialog_overlay.result = 2;
                        {
                            u8 online = D_L39_002429AC;
                            if (online != 0) {
                                game_mode_pop_mp(0, 0);
                            } else {
                                game_mode_pop_mp(online, 0);
                            }
                        }
                    }
                }
                break;
            case 19:
            case 20:
            case 24:
                if (mp_dialog_overlay.timer2 > 0) {
                    if (--mp_dialog_overlay.timer2 <= 0) {
                        if (mp_memcard_block.type == 2) {
                            s32 v = mp_memcard_block.result;
                            if (v == 0) {
                                card_dialog_state_mp = 0xB;
                            } else if (v == -1) {
                                card_dialog_state_mp = 0xB;
                                mp_memcard_block.result = 0;
                            } else if (v == -2) {
                                card_dialog_state_mp = 7;
                            } else {
                                card_dialog_state_mp = 0xE;
                            }
                            game_mode_pop_mp(0, 0);
                        } else {
                            mp_dialog_overlay.result = 2;
                            mp_l39_request_first_level();
                        }
                    }
                } else if (mp_dialog_overlay.input_delay == 0) {
                    if (mp_active_pad->pressed & 0x40) {
                        if (D_L39_002429AD != 0) {
                            mp_dialog_overlay.timer2 = 0xC;
                        } else {
                            card_dialog_flags_mp &= ~0x40;
                            card_dialog_flags_mp &= ~0x400;
                            card_dialog_flags_mp &= ~2;
                            mp_dialog_overlay.result = 2;
                            card_dialog_flags_mp &= ~4;
                            game_mode_pop_mp(0, 0);
                            if (D_L39_002439FC != 0) {
                                func_L01_0041A008(1);
                            } else {
                                func_L01_0041A008(7);
                            }
                        }
                    }
                }
                break;
            case 1:
            case 18:
                if ((card_dialog_flags_mp & 6) == 0) {
                    game_mode_pop_mp(0, 0);
                }
                break;
            case 14:
                game_mode_pop_mp(0, 0);
            case 4:
            case 5:
            case 7:
                if (mp_dialog_overlay.input_delay == 0) {
                    if (mp_active_pad->pressed & 0x40) {
                        card_dialog_flags_mp &= ~2;
                        mp_dialog_overlay.result = 1;
                        card_dialog_flags_mp &= ~4;
                        game_mode_pop_mp(0, 0);
                    }
                }
                break;
            case 21:
                if (D_L39_002429AC != 0 && memcard_load_requested_mp == 0) {
                    if (mp_dialog_overlay.input_delay == 0) {
                        if (mp_active_pad->pressed & 0x40) {
                            func_L01_003F19B0_00598E80();
                            card_dialog_flags_mp &= ~2;
                            mp_dialog_overlay.result = 2;
                            card_dialog_flags_mp &= ~4;
                            card_dialog_flags_mp |= 0x20;
                            mp_l39_request_first_level();
                        }
                    }
                    break;
                }
                if (D_L39_002429AD != 0) {
                    if (mp_dialog_overlay.input_delay == 0) {
                        if (mp_active_pad->pressed & 0x40) {
                            mp_dialog_overlay.result = 2;
                            mp_l39_request_first_level();
                        }
                    }
                } else {
                    if (mp_dialog_overlay.input_delay == 0) {
                        if (mp_active_pad->pressed & 0x40) {
                            card_dialog_flags_mp &= ~2;
                            mp_dialog_overlay.result = 2;
                            card_dialog_flags_mp &= ~4;
                            game_mode_pop_mp(0, 0);
                        }
                    }
                }
                break;
            case 26:
            case 27:
                if (mp_dialog_overlay.input_delay == 0) {
                    u32 pad = mp_active_pad->pressed;
                    if (pad & 0x40) {
                        func_L01_003F19B0_00598E80();
                        card_dialog_flags_mp &= ~2;
                        mp_dialog_overlay.result = 2;
                        card_dialog_flags_mp &= ~4;
                        card_dialog_flags_mp |= 0x20;
                        mp_l39_request_first_level();
                    } else if (pad & 0x10) {
                        mp_dialog_overlay.result = 1;
                        card_dialog_flags_mp |= 0x20;
                        game_mode_pop_mp(0, 0);
                    }
                }
                break;
            case 6:
                if (D_L39_002429AC != 0) {
                    if (memcard_load_requested_mp == 0) {
                        if (mp_dialog_overlay.input_delay == 0) {
                            if (mp_active_pad->pressed & 0x40) {
                                func_L01_003F19B0_00598E80();
                                card_dialog_flags_mp &= ~2;
                                mp_dialog_overlay.result = 2;
                                card_dialog_flags_mp &= ~4;
                                mp_l39_request_first_level();
                            }
                            if (mp_dialog_overlay.input_delay == 0) {
                                if (mp_active_pad->pressed & 0x10) {
                                    mp_dialog_overlay.result = 1;
                                    card_dialog_flags_mp |= 0x20;
                                    card_dialog_flags_mp &= ~2;
                                    card_dialog_flags_mp &= ~4;
                                    game_mode_pop_mp(0, 0);
                                }
                            }
                        }
                    } else {
                        if (mp_dialog_overlay.input_delay == 0) {
                            if (mp_active_pad->pressed & 0x40) {
                                mp_dialog_overlay.result = 1;
                                card_dialog_flags_mp |= 0x20;
                                card_dialog_flags_mp &= ~2;
                                card_dialog_flags_mp &= ~4;
                                game_mode_pop_mp(0, 0);
                            }
                        }
                    }
                } else if (D_L39_002429AD != 0) {
                    if (mp_dialog_overlay.input_delay == 0) {
                        if (mp_active_pad->pressed & 0x20) {
                            mp_dialog_overlay.result = 2;
                            mp_l39_request_first_level();
                        }
                    }
                } else {
                    if (mp_dialog_overlay.input_delay == 0) {
                        u32 pad = mp_active_pad->pressed;
                        if (pad & 0x20) {
                            mp_dialog_overlay.result = 1;
                            card_dialog_flags_mp |= 0x20;
                            card_dialog_flags_mp &= ~2;
                            card_dialog_flags_mp &= ~4;
                            game_mode_pop_mp(0, 0);
                        } else if (pad & 0x10) {
                            mp_dialog_overlay.result = 1;
                            card_dialog_flags_mp |= 0x20;
                            card_dialog_flags_mp &= ~2;
                            card_dialog_flags_mp &= ~4;
                            game_mode_pop_mp(0, 0);
                            mp_menu_entry_mode = 7;
                        }
                    }
                }
                break;
            case 11:
                if ((card_dialog_flags_mp & 6) == 0) {
                    game_mode_pop_mp(0, 0);
                }
                break;
            }
        }
        break;
    /* struct CameraTransform flight: eases out to distance `overlay_camera_distance` from `overlay_camera_focus_mp`, turns, then blends
       into the stored view. */
    case 6:
        switch (mp_dialog_overlay.step) {
        case 0:
            *(OverlayViewPair *)&mp_dialog_overlay = view_camera_mp[0];
            mp_dialog_overlay.step = 1;
            if (current_level_mp == 0xB) {
                if (overlay_camera_focus_mp == 200.0f) {
                    overlay_camera_distance = 0xAF;
                } else {
                    overlay_camera_distance = 0x7D;
                }
            }
            break;
        case 1:
            if (current_level_mp != 0xB) {
                local_hero_vehicle_view_mode = 3;
            }
            vec_sub_ba(&offset, &view_camera_mp[0], &overlay_camera_focus_mp);
            distance = vec_length(&offset);
            approach_eased(&distance, &mp_dialog_overlay.blend, (f32)overlay_camera_distance, 0.0600000024f, 0.0600000024f, 6.00000048f);
            vec_set_length(&offset, &offset, distance);
            vec_add_ab(&view_camera_mp[0], &offset, &overlay_camera_focus_mp);
            camera_turn_toward_focus(&mp_dialog_overlay.vel_x, 0);
            if ((f32)overlay_camera_distance <= distance) {
                mp_dialog_overlay.step = 2;
            }
            break;
        case 2:
            if (current_level_mp != 0xB) {
                local_hero_vehicle_view_mode = 3;
            }
            if (mp_active_pad->lx_unblocked != 0.0f || mp_active_pad->ly_unblocked != 0.0f) {
                target = (vu0_v4){0};
                target.y = mp_active_pad->lx_unblocked;
                target.z = mp_active_pad->ly_unblocked;
                offset = target;
                vec_rotate_by_matrix(&offset, &offset, &view_camera_mp[1]);
                vec_clamp_length(&offset, 1.0f);
                vec_scale(&offset, &offset, (f32)-overlay_camera_distance * (D_001D71A8_sda * 0.0174532924f * 0.0200000014f));
                camera_orbit_offset(&offset);
            }
            camera_turn_toward_focus(&mp_dialog_overlay.vel_x, 1);
            camera_roll_by_input(mp_active_pad->analog);
            break;
        case 3: {
            f32 a;
            f32 turn_step;
            vu0_v4 *start_position;
            if (current_level_mp != 0xB) {
                local_hero_vehicle_view_mode = 3;
            }
            a = (f32)overlay_camera_distance;
            turn_step = a * (D_001D71A8_sda * 0.0174532924f * 0.0200000014f);
            vec_sub_ab(&target, &mp_dialog_overlay.unk_00, &overlay_camera_focus_mp);
            vec_set_length(&target, &target, a);
            vec_add_ab(&target, &target, &overlay_camera_focus_mp);
            vec_sub_ba(&offset, &target, &view_camera_mp[0]);
            matrix_transpose_rotation(&basis, &view_camera_mp[1]);
            vec_rotate_by_matrix(&offset, &offset, &basis);
            offset.x = 0.0f;
            if (offset.y == offset.x && offset.z == offset.x) {
                offset.y = 1.0f;
            }
            vec_clamp_length(&offset, turn_step);
            vec_rotate_by_matrix(&offset, &offset, &view_camera_mp[1]);
            camera_orbit_offset(&offset);
            camera_turn_toward_focus(&mp_dialog_overlay.vel_x, 1);
            if (vec_length(&offset) < turn_step - 0.00999999978f) {
                level_occlusion_mode = 2;
                start_position = &mp_dialog_overlay.start_position;
                *start_position = view_camera_mp[0].a;
                matrix_to_angles(&view_camera_mp[1], &mp_dialog_overlay.angles2);
                mp_dialog_overlay.step = 4;
            }
            break;
        }
        case 4:
            if (current_level_mp != 0xB) {
                local_hero_vehicle_view_mode = 3;
            }
            approach_eased(&mp_dialog_overlay.blend, &mp_dialog_overlay.vel_x, 1.0f, 0.000800000038f, 0.000800000038f, 0.0300000012f);
            vec3_lerp(&view_camera_mp[0], &mp_dialog_overlay.start_position, &mp_dialog_overlay, mp_dialog_overlay.blend);
            matrix_from_angles_xyz(&offset, &mp_dialog_overlay.angles2);
            matrix_from_angles_xyz(&target, &mp_dialog_overlay.angles);
            quat_nlerp_shortest(&basis, &offset, &target, mp_dialog_overlay.blend);
            front_mat3_from_quat(&basis, &view_camera_mp[1]);
            if (1.0f <= mp_dialog_overlay.blend) {
                game_mode_pop_mp(0, 0);
            }
            break;
        }
        mp_dialog_overlay.no_dim = 1;
        if (mp_active_pad->pressed & 0x500) {
            if (mp_dialog_overlay.step == 2) {
                mp_dialog_overlay.vel_x = 0;
                mp_dialog_overlay.blend = 0;
                mp_dialog_overlay.step = 3;
            }
        }
        if (current_level_mp == 0x16 || current_level_mp == 0x17) {
            for (moby = mp_moby_instances; moby < mp_level_moby_end; moby++) {
                if (moby->oclass == 0xD3D) {
                    if (moby->update != 0) {
                        moby->update(moby);
                    }
                }
            }
        }
        break;
    case 7:
        if (mp_dialog_overlay.step == 0) {
            mp_dialog_overlay.no_dim = 1;
            mp_dialog_overlay.step = 1;
            D_001D7170_sda = D_001D7174_sda;
            D_001D7178_sda = 0;
            func_L01_00422388();
            screen_request_set_3();
        }
        break;
    case 8:
        if (mp_dialog_overlay.step != 2) {
            if (mp_dialog_overlay.step < 3) {
                if (mp_dialog_overlay.step >= 0) {
                    mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
                }
            }
        } else {
            game_mode_push_mp(3, 2, mp_dialog_overlay.arg, 0, 0);
            game_mode_set_apply_delay(3);
            mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
        }
        break;
    case 9:
        switch (mp_dialog_overlay.step) {
        case 1:
            if (mp_active_pad->menu_pressed & mp_dialog_overlay.confirm_buttons) {
                mp_dialog_overlay.result = 2;
                game_mode_pop_mp(0, 0);
            } else if (mp_active_pad->menu_pressed & mp_dialog_overlay.cancel_buttons) {
                mp_dialog_overlay.result = 1;
                game_mode_pop_mp(0, 0);
            }
            break;
        case 0:
            weapon_level_up_halfword_clear();
            mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
            break;
        }
        break;
    case 10:
        switch (mp_dialog_overlay.step) {
        case 0:
            weapon_level_up_halfword_clear();
            mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
            break;
        case 1:
            if (mp_active_pad->menu_pressed & mp_dialog_overlay.confirm_buttons) {
                mp_dialog_overlay.result = 2;
                level_sound_play_mp(0x12, 0, 0);
                game_mode_pop_mp(0, 0);
            }
            break;
        }
        break;
    case 11:
        switch (mp_dialog_overlay.step) {
        case 0:
            weapon_level_up_halfword_clear();
            mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
            if (video_mode_flag_mp != 0) {
                video_mode_flag_mp = !video_mode_flag_mp;
                video_mode_apply();
                game_mode_pop_mp(mp_dialog_overlay.arg, 0);
            }
            break;
        case 1:
            if (mp_active_pad->menu_pressed & 0x40) {
                mp_dialog_overlay.result = 2;
                mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
            } else if (mp_active_pad->menu_held & 0x10) {
                mp_dialog_overlay.result = 1;
                game_mode_pop_mp(mp_dialog_overlay.arg, 0);
            }
            break;
        case 2:
            mp_dialog_overlay.frame_count = 0x2EE;
            mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
            mp_dialog_overlay.input_delay = 0;
            mp_dialog_overlay.result = 0;
            video_mode_flag_mp = !video_mode_flag_mp;
            video_mode_apply();
            break;
        case 3:
            if (mp_active_pad->menu_pressed & 0x20) {
                mp_dialog_overlay.result = 2;
            } else if (mp_active_pad->menu_pressed & 0x10) {
                mp_dialog_overlay.result = 1;
            }
            if (--mp_dialog_overlay.frame_count > 0) {
                if (mp_dialog_overlay.result == 0) {
                    break;
                }
            }
            mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
            break;
        case 4:
            if (mp_dialog_overlay.result >= 0) {
                if (mp_dialog_overlay.result < 2) {
                    video_mode_flag_mp = !video_mode_flag_mp;
                    video_mode_apply();
                }
            }
            mp_dialog_overlay.step = mp_dialog_overlay.step + 1;
            break;
        case 5:
            game_mode_pop_mp(mp_dialog_overlay.arg, 0);
            break;
        }
        break;
    case 12:
        camera_update_all_mp();
        break;
    }
}
/* localdecomp:end func_L39_00598E80 */
