#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

extern void level_sound_play_mp(s32, s32, s32);

/* localdecomp:start func_L39_00597BB0 */
#include "vu0.h"


typedef struct {
    vu0_v4 unk_00;
    vu0_v4 unk_10;
    vu0_v4 pos;
    vu0_v4 unk_30;
    s32 state;
    s32 unk_44;
    u8 pad48[0x54 - 0x48];
    s32 online;
    s32 state2;
    s32 unk_5C;
    s32 unk_60;
    u8 pad64[0x68 - 0x64];
    s32 unk_68;
    f32 unk_6C;
    f32 unk_70;
    u8 pad74[0x7C - 0x74];
    s16 unk_7C;
    s16 unk_7E;
    u8 pad80[0x84 - 0x80];
    s16 unk_84;
    u8 pad86[0x8C - 0x86];
    u32 unk_8C;
    u32 unk_90;
    s32 unk_94;
} OverlayState;


extern s32 sound_update_mp_us(void);
extern void game_mode_set_apply_delay(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void save_screen_flags_set_2000(void);
extern void mp_l39_request_first_level_us(void);
extern void save_screen_set_flag_20(void);
extern void save_card_clear_requests_us(void);
extern void func_L01_003EFA70_00597BB0(void);
extern s32 game_mode_pop_mp(s32, s32);
extern void func_L01_004179B8(s32);
extern f32 vec_length_us(void *);
extern void approach_eased_us(f32 *, f32 *, f32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void camera_turn_toward_focus_us(void *, s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_clamp_length_us(void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void camera_orbit_offset_us(void *);
extern void matrix_to_angles_us(void *, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void matrix_from_angles_xyz_us(void *, void *);
extern void matrix_transpose_rotation_us(void *, void *);
extern void quat_nlerp_shortest_us(void *, void *, void *, f32);
extern void front_mat3_from_quat_us(void *, void *);
extern void func_003DE3A8(void *);
extern void func_L01_0041FC58(void);
extern void screen_request_set_3(void);
extern void weapon_level_up_halfword_clear(void);
extern void video_mode_apply_us(void);
extern void camera_update_all_mp(void);

extern OverlayState D_L39_0025F540_00597BB0;
extern OverlayViewPair view_camera_mp_us[];
extern f32 overlay_camera_focus_mp_us;
__asm__(".extern D_L39_0024BD50, 16");
extern struct MpMemcardBlock mp_memcard_block_us;
extern struct Pad *mp_active_pad_us;
__asm__(".extern D_L39_002412E4, 16");
extern struct Moby *mp_moby_instances_us;
extern OverlayUpdateOverlayMoby *mp_level_moby_end_us;
__asm__(".extern D_L39_0024C060, 16");
extern s32 D_L39_00240578;
__asm__(".extern D_L39_00240578, 16");
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024057C, 16");
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern s32 video_mode_flag_mp_us;
__asm__(".extern D_L39_00241520, 16");
extern s32 mp_profiles_start_state_us;
__asm__(".extern D_L39_002415C0, 16");
extern s32 mp_pending_game_mode_us;
extern u8 D_L39_00242B2C;
__asm__(".extern D_L39_00242B2C, 16");
extern u8 D_L39_00242B2D;
__asm__(".extern D_L39_00242B2D, 16");
extern u8 D_L39_00243B34;
__asm__(".extern D_L39_00243B34, 16");
extern u8 memcard_load_requested_mp_us;
__asm__(".extern D_L39_0024BF70, 16");
extern s32 local_hero_vehicle_view_mode_us;
__asm__(".extern D_L39_0024BC90, 16");
extern s32 level_occlusion_mode_mp_us;
__asm__(".extern D_L39_0024BC94, 16");
extern s32 D_001D71A4_sda_00597BB0;
__asm__(".extern D_001D71A4_sda_00597BB0, 4");
extern f32 D_001D71A8_sda_00597BB0;
__asm__(".extern D_001D71A8_sda_00597BB0, 4");
extern s32 D_001D7170_sda_00597BB0;
__asm__(".extern D_001D7170_sda_00597BB0, 4");
extern s32 D_001D7174_sda_00597BB0;
__asm__(".extern D_001D7174_sda_00597BB0, 4");
extern s32 D_001D7178_sda_00597BB0;
__asm__(".extern D_001D7178_sda_00597BB0, 4");

/* Per-frame update of the overlay: counts down its timers and acts on the current state. Message
   states answer button presses according to the prompt step, state 6 flies the camera to a preset
   view, and state 11 asks to confirm a display mode change and reverts it when 900 frames pass
   without an answer. */
void overlay_update_mp_us(void) {
    vu0_v4 v0;
    vu0_v4 v10;
    OverlayViewBasis m20;
    f32 len;
    OverlayUpdateOverlayMoby *p;

    sound_update_mp_us();
    local_hero_vehicle_view_mode_us = D_L39_0025F540_00597BB0.unk_94;
    if (D_L39_0025F540_00597BB0.unk_44 != 0) {
        D_L39_0025F540_00597BB0.unk_44--;
    }
    if (D_L39_0025F540_00597BB0.unk_7C != 0) {
        D_L39_0025F540_00597BB0.unk_7C--;
    }
    switch (D_L39_0025F540_00597BB0.state) {
    case 1:
        if (mp_pending_game_mode_us == -2) {
            D_L39_0025F540_00597BB0.unk_5C++;
            if (D_L39_0025F540_00597BB0.unk_5C >= 0x1F) {
                if (D_L39_0025F540_00597BB0.unk_60 != 0) {
                    D_L39_0025F540_00597BB0.unk_60--;
                }
            }
            switch (D_L39_00240578) {
            case 3:
                if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                    if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                        D_L39_0025F540_00597BB0.unk_84 = 2;
                        card_dialog_flags_mp_us &= ~1;
#ifdef VERSION_ASIA
                        card_dialog_flags_mp_us &= ~0x400;
#endif
                        if (D_L39_00242B2D != 0) {
                            game_mode_set_apply_delay(5);
                            game_mode_push_mp(3, 2, 7, 0, 0);
                        } else {
                            game_mode_pop_mp(0, 0);
                        }
                    }
                }
                break;
            case 8:
                if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                    if (mp_active_pad_us->pressed & 0x20) {
                        D_L39_0025F540_00597BB0.unk_84 = 2;
                        card_dialog_flags_mp_us |= 8;
                        break;
                    }
                }
                if (D_L39_0025F540_00597BB0.unk_44 == 0) {
                    if (mp_active_pad_us->pressed & 0x10) {
                        if (D_L39_00242B2D != 0) {
                            D_L39_0025F540_00597BB0.unk_84 = 2;
                            mp_l39_request_first_level_us();
                        } else {
                            D_L39_0025F540_00597BB0.unk_84 = 1;
                            card_dialog_flags_mp_us |= 0x20;
                            card_dialog_flags_mp_us &= ~2;
                            card_dialog_flags_mp_us &= ~4;
                            if (D_L39_00242B2C == 0) {
                                game_mode_pop_mp(6, 0);
                            }
                        }
                    }
                }
                break;
            case 15:
                if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                    if (mp_active_pad_us->pressed & 0x20) {
                        save_screen_flags_set_2000();
                        D_L39_0025F540_00597BB0.unk_84 = 2;
                        break;
                    }
                }
                if (D_L39_0025F540_00597BB0.unk_44 == 0) {
                    if (mp_active_pad_us->pressed & 0x10) {
                        if (D_L39_00242B2D != 0) {
                            D_L39_0025F540_00597BB0.unk_84 = 2;
                            mp_l39_request_first_level_us();
                        } else {
                            D_L39_0025F540_00597BB0.unk_84 = 1;
                            card_dialog_flags_mp_us |= 0x20;
                            card_dialog_flags_mp_us &= ~2;
                            card_dialog_flags_mp_us &= ~4;
                            if (D_L39_00242B2C == 0) {
                                game_mode_pop_mp(0, 0);
                            }
                        }
                    }
                }
                break;
            case ASIA_OR(31, 33): {
                u32 pad = mp_active_pad_us->pressed;
                if (pad & 0x20) {
                    save_screen_flags_set_2000();
                } else if (pad & 0x10) {
                    save_screen_set_flag_20();
                    save_card_clear_requests_us();
                }
                break;
            }
            case 22:
                if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                    if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                        card_dialog_flags_mp_us &= ~0x40;
                        card_dialog_flags_mp_us &= ~0x400;
                        card_dialog_flags_mp_us &= ~2;
                        card_dialog_flags_mp_us &= ~4;
                        D_L39_0025F540_00597BB0.unk_84 = 2;
                        {
                            u8 online = D_L39_00242B2C;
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
                if (D_L39_0025F540_00597BB0.unk_68 > 0) {
                    if (--D_L39_0025F540_00597BB0.unk_68 <= 0) {
                        if (mp_memcard_block_us.type == 2) {
                            s32 v = mp_memcard_block_us.result;
                            if (v == 0) {
                                D_L39_00240578 = 0xB;
                            } else if (v == -1) {
                                D_L39_00240578 = 0xB;
                                mp_memcard_block_us.result = 0;
                            } else if (v == -2) {
                                D_L39_00240578 = 7;
                            } else {
                                D_L39_00240578 = 0xE;
                            }
                            game_mode_pop_mp(0, 0);
                        } else {
                            D_L39_0025F540_00597BB0.unk_84 = 2;
                            mp_l39_request_first_level_us();
                        }
                    }
                } else if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                    if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                        if (D_L39_00242B2D != 0) {
                            D_L39_0025F540_00597BB0.unk_68 = 0xF;
                        } else {
                            card_dialog_flags_mp_us &= ~0x40;
                            card_dialog_flags_mp_us &= ~0x400;
                            card_dialog_flags_mp_us &= ~2;
                            D_L39_0025F540_00597BB0.unk_84 = 2;
                            card_dialog_flags_mp_us &= ~4;
                            game_mode_pop_mp(0, 0);
                            if (D_L39_00243B34 != 0) {
                                func_L01_004179B8(1);
                            } else {
                                func_L01_004179B8(7);
                            }
                        }
                    }
                }
                break;
            case 1:
            case 18:
                if ((card_dialog_flags_mp_us & 6) == 0) {
                    game_mode_pop_mp(0, 0);
                }
                break;
            case 14:
#ifdef VERSION_ASIA
                if (D_L39_0025F540_00597BB0.unk_5C < 0x1F) break;
#endif
                game_mode_pop_mp(0, 0);
            case 4:
            case 5:
            case 7:
                if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                    if (mp_active_pad_us->pressed & 0x40) {
                        card_dialog_flags_mp_us &= ~2;
                        D_L39_0025F540_00597BB0.unk_84 = 1;
                        card_dialog_flags_mp_us &= ~4;
                        game_mode_pop_mp(0, 0);
                    }
                }
                break;
            case 21:
                if (D_L39_00242B2C != 0 && memcard_load_requested_mp_us == 0) {
                    if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                        if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                            func_L01_003EFA70_00597BB0();
                            card_dialog_flags_mp_us &= ~2;
                            D_L39_0025F540_00597BB0.unk_84 = 2;
                            card_dialog_flags_mp_us &= ~4;
                            card_dialog_flags_mp_us |= 0x20;
                            mp_l39_request_first_level_us();
                        }
#ifdef VERSION_ASIA
                        else if (mp_active_pad_us->pressed & 0x40) {
                            card_dialog_flags_mp_us &= ~2;
                            D_L39_0025F540_00597BB0.unk_84 = 1;
                            card_dialog_flags_mp_us &= ~4;
                            game_mode_pop_mp(0, 0);
                        }
#endif
                    }
                    break;
                }
                if (D_L39_00242B2D != 0) {
                    if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                        if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                            D_L39_0025F540_00597BB0.unk_84 = 2;
                            mp_l39_request_first_level_us();
                        }
                    }
                } else {
                    if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                        if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                            card_dialog_flags_mp_us &= ~2;
                            D_L39_0025F540_00597BB0.unk_84 = 2;
                            card_dialog_flags_mp_us &= ~4;
                            game_mode_pop_mp(0, 0);
                        }
                    }
                }
                break;
            case 26:
            case 27:
                if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                    u32 pad = mp_active_pad_us->pressed;
                    if (pad & ASIA_OR(0x20, 0x40)) {
                        func_L01_003EFA70_00597BB0();
                        card_dialog_flags_mp_us &= ~2;
                        D_L39_0025F540_00597BB0.unk_84 = 2;
                        card_dialog_flags_mp_us &= ~4;
                        card_dialog_flags_mp_us |= 0x20;
                        mp_l39_request_first_level_us();
                    } else if (pad & 0x10) {
                        D_L39_0025F540_00597BB0.unk_84 = 1;
                        card_dialog_flags_mp_us |= 0x20;
                        game_mode_pop_mp(0, 0);
                    }
                }
                break;
            case 6:
                if (D_L39_00242B2C != 0) {
                    if (memcard_load_requested_mp_us == 0) {
                        if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                            if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                                func_L01_003EFA70_00597BB0();
                                card_dialog_flags_mp_us &= ~2;
                                D_L39_0025F540_00597BB0.unk_84 = 2;
                                card_dialog_flags_mp_us &= ~4;
                                mp_l39_request_first_level_us();
                            }
                            if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                                if (mp_active_pad_us->pressed & 0x10) {
                                    D_L39_0025F540_00597BB0.unk_84 = 1;
                                    card_dialog_flags_mp_us |= 0x20;
                                    card_dialog_flags_mp_us &= ~2;
                                    card_dialog_flags_mp_us &= ~4;
                                    game_mode_pop_mp(0, 0);
                                }
                            }
                        }
                    } else {
                        if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                            if (mp_active_pad_us->pressed & 0x40) {
                                D_L39_0025F540_00597BB0.unk_84 = 1;
                                card_dialog_flags_mp_us |= 0x20;
                                card_dialog_flags_mp_us &= ~2;
                                card_dialog_flags_mp_us &= ~4;
#ifdef VERSION_ASIA
                                card_dialog_flags_mp_us &= ~1;
#endif
                                game_mode_pop_mp(0, 0);
                            }
                        }
                    }
                } else if (D_L39_00242B2D != 0) {
                    if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                        if (mp_active_pad_us->pressed & 0x20) {
                            D_L39_0025F540_00597BB0.unk_84 = 2;
                            mp_l39_request_first_level_us();
                        }
                    }
                } else {
                    if (D_L39_0025F540_00597BB0.unk_60 == 0) {
                        u32 pad = mp_active_pad_us->pressed;
                        if (pad & 0x20) {
                            D_L39_0025F540_00597BB0.unk_84 = 1;
                            card_dialog_flags_mp_us |= 0x20;
                            card_dialog_flags_mp_us &= ~2;
                            card_dialog_flags_mp_us &= ~4;
                            game_mode_pop_mp(0, 0);
                        } else if (pad & 0x10) {
                            D_L39_0025F540_00597BB0.unk_84 = 1;
                            card_dialog_flags_mp_us |= 0x20;
                            card_dialog_flags_mp_us &= ~2;
                            card_dialog_flags_mp_us &= ~4;
                            game_mode_pop_mp(0, 0);
                            mp_profiles_start_state_us = 7;
                        }
                    }
                }
                break;
            case 11:
                if ((card_dialog_flags_mp_us & 6) == 0) {
                    game_mode_pop_mp(0, 0);
                }
                break;
            }
        }
        break;
    case 6:
        switch (D_L39_0025F540_00597BB0.state2) {
        case 0:
            *(OverlayViewPair *)&D_L39_0025F540_00597BB0 = view_camera_mp_us[0];
            D_L39_0025F540_00597BB0.state2 = 1;
            if (current_level_mp_us == 0xB) {
                if (overlay_camera_focus_mp_us == 200.0f) {
                    D_001D71A4_sda_00597BB0 = 0xAF;
                } else {
                    D_001D71A4_sda_00597BB0 = 0x7D;
                }
            }
            break;
        case 1:
            if (current_level_mp_us != 0xB) {
                local_hero_vehicle_view_mode_us = 3;
            }
            vec_sub_ba(&v0, &view_camera_mp_us[0], &overlay_camera_focus_mp_us);
            len = vec_length_us(&v0);
            approach_eased_us(&len, &D_L39_0025F540_00597BB0.unk_6C, (f32)D_001D71A4_sda_00597BB0, 0.0416666679084f, 0.0416666679084f, 5.00000047684f);
            vec_set_length_us(&v0, &v0, len);
            vec_add_ab(&view_camera_mp_us[0], &v0, &overlay_camera_focus_mp_us);
            camera_turn_toward_focus_us(&D_L39_0025F540_00597BB0.unk_70, 0);
            if ((f32)D_001D71A4_sda_00597BB0 <= len) {
                D_L39_0025F540_00597BB0.state2 = 2;
            }
            break;
        case 2:
            if (current_level_mp_us != 0xB) {
                local_hero_vehicle_view_mode_us = 3;
            }
            if (mp_active_pad_us->lx_unblocked != 0.0f || mp_active_pad_us->ly_unblocked != 0.0f) {
                v10 = (vu0_v4){0};
                v10.y = mp_active_pad_us->lx_unblocked;
                v10.z = mp_active_pad_us->ly_unblocked;
                v0 = v10;
                vec_rotate_by_matrix_us(&v0, &v0, &view_camera_mp_us[1]);
                vec_clamp_length_us(&v0, 1.0f);
                vec_scale_us(&v0, &v0, (f32)-D_001D71A4_sda_00597BB0 * (D_001D71A8_sda_00597BB0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME));
                camera_orbit_offset_us(&v0);
            }
            camera_turn_toward_focus_us(&D_L39_0025F540_00597BB0.unk_70, 1);
            func_003DE3A8(mp_active_pad_us->analog);
            break;
        case 3: {
            f32 a;
            f32 f20;
            vu0_v4 *pos;
            if (current_level_mp_us != 0xB) {
                local_hero_vehicle_view_mode_us = 3;
            }
            a = (f32)D_001D71A4_sda_00597BB0;
            f20 = a * (D_001D71A8_sda_00597BB0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
            vec_sub_ab(&v10, &D_L39_0025F540_00597BB0.unk_00, &overlay_camera_focus_mp_us);
            vec_set_length_us(&v10, &v10, a);
            vec_add_ab(&v10, &v10, &overlay_camera_focus_mp_us);
            vec_sub_ba(&v0, &v10, &view_camera_mp_us[0]);
            matrix_transpose_rotation_us(&m20, &view_camera_mp_us[1]);
            vec_rotate_by_matrix_us(&v0, &v0, &m20);
            v0.x = 0.0f;
            if (v0.y == v0.x && v0.z == v0.x) {
                v0.y = 1.0f;
            }
            vec_clamp_length_us(&v0, f20);
            vec_rotate_by_matrix_us(&v0, &v0, &view_camera_mp_us[1]);
            camera_orbit_offset_us(&v0);
            camera_turn_toward_focus_us(&D_L39_0025F540_00597BB0.unk_70, 1);
            if (vec_length_us(&v0) < f20 - 0.00999999978f) {
                level_occlusion_mode_mp_us = 2;
                pos = &D_L39_0025F540_00597BB0.pos;
                *pos = view_camera_mp_us[0].a;
                matrix_to_angles_us(&view_camera_mp_us[1], &D_L39_0025F540_00597BB0.unk_30);
                D_L39_0025F540_00597BB0.state2 = 4;
            }
            break;
        }
        case 4:
            if (current_level_mp_us != 0xB) {
                local_hero_vehicle_view_mode_us = 3;
            }
            approach_eased_us(&D_L39_0025F540_00597BB0.unk_6C, &D_L39_0025F540_00597BB0.unk_70, 1.0f, 0.000555555569008f, 0.000555555569008f, 0.0250000022352f);
            vec3_lerp_us(&view_camera_mp_us[0], &D_L39_0025F540_00597BB0.pos, &D_L39_0025F540_00597BB0, D_L39_0025F540_00597BB0.unk_6C);
            matrix_from_angles_xyz_us(&v0, &D_L39_0025F540_00597BB0.unk_30);
            matrix_from_angles_xyz_us(&v10, &D_L39_0025F540_00597BB0.unk_10);
            quat_nlerp_shortest_us(&m20, &v0, &v10, D_L39_0025F540_00597BB0.unk_6C);
            front_mat3_from_quat_us(&m20, &view_camera_mp_us[1]);
            if (1.0f <= D_L39_0025F540_00597BB0.unk_6C) {
                game_mode_pop_mp(0, 0);
            }
            break;
        }
        D_L39_0025F540_00597BB0.unk_7E = 1;
        if (mp_active_pad_us->pressed & 0x500) {
            if (D_L39_0025F540_00597BB0.state2 == 2) {
                D_L39_0025F540_00597BB0.unk_70 = 0;
                D_L39_0025F540_00597BB0.unk_6C = 0;
                D_L39_0025F540_00597BB0.state2 = 3;
            }
        }
        if (current_level_mp_us == 0x16 || current_level_mp_us == 0x17) {
            for (p = mp_moby_instances_us; p < mp_level_moby_end_us; p++) {
                if (p->oclass == 0xD3D) {
                    if (p->update != 0) {
                        p->update(p);
                    }
                }
            }
        }
        break;
    case 7:
        if (D_L39_0025F540_00597BB0.state2 == 0) {
            D_L39_0025F540_00597BB0.unk_7E = 1;
            D_L39_0025F540_00597BB0.state2 = 1;
            D_001D7170_sda_00597BB0 = D_001D7174_sda_00597BB0;
            D_001D7178_sda_00597BB0 = 0;
            func_L01_0041FC58();
            screen_request_set_3();
        }
        break;
    case 8:
        if (D_L39_0025F540_00597BB0.state2 != 2) {
            if (D_L39_0025F540_00597BB0.state2 < 3) {
                if (D_L39_0025F540_00597BB0.state2 >= 0) {
                    D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
                }
            }
        } else {
            game_mode_push_mp(3, 2, D_L39_0025F540_00597BB0.online, 0, 0);
            game_mode_set_apply_delay(3);
            D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
        }
        break;
    case 9:
        switch (D_L39_0025F540_00597BB0.state2) {
        case 1:
            if (mp_active_pad_us->menu_pressed & D_L39_0025F540_00597BB0.unk_8C) {
                D_L39_0025F540_00597BB0.unk_84 = 2;
                game_mode_pop_mp(0, 0);
            } else if (mp_active_pad_us->menu_pressed & D_L39_0025F540_00597BB0.unk_90) {
                D_L39_0025F540_00597BB0.unk_84 = 1;
                game_mode_pop_mp(0, 0);
            }
            break;
        case 0:
            weapon_level_up_halfword_clear();
            D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
            break;
        }
        break;
    case 10:
        switch (D_L39_0025F540_00597BB0.state2) {
        case 0:
            weapon_level_up_halfword_clear();
            D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
            break;
        case 1:
            if (mp_active_pad_us->menu_pressed & D_L39_0025F540_00597BB0.unk_8C) {
                D_L39_0025F540_00597BB0.unk_84 = 2;
                level_sound_play_mp(0x12, 0, 0);
                game_mode_pop_mp(0, 0);
            }
            break;
        }
        break;
    case 11:
        switch (D_L39_0025F540_00597BB0.state2) {
        case 0:
            weapon_level_up_halfword_clear();
            D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
            if (video_mode_flag_mp_us != 0) {
                video_mode_flag_mp_us = !video_mode_flag_mp_us;
                video_mode_apply_us();
                game_mode_pop_mp(D_L39_0025F540_00597BB0.online, 0);
            }
            break;
        case 1:
            if (mp_active_pad_us->menu_pressed & 0x40) {
                D_L39_0025F540_00597BB0.unk_84 = 2;
                D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
            } else if (mp_active_pad_us->menu_held & 0x10) {
                D_L39_0025F540_00597BB0.unk_84 = 1;
                game_mode_pop_mp(D_L39_0025F540_00597BB0.online, 0);
            }
            break;
        case 2:
            D_L39_0025F540_00597BB0.unk_5C = 0x384;
            D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
            D_L39_0025F540_00597BB0.unk_60 = 0;
            D_L39_0025F540_00597BB0.unk_84 = 0;
            video_mode_flag_mp_us = !video_mode_flag_mp_us;
            video_mode_apply_us();
            break;
        case 3:
            if (mp_active_pad_us->menu_pressed & 0x20) {
                D_L39_0025F540_00597BB0.unk_84 = 2;
            } else if (mp_active_pad_us->menu_pressed & 0x10) {
                D_L39_0025F540_00597BB0.unk_84 = 1;
            }
            if (--D_L39_0025F540_00597BB0.unk_5C > 0) {
                if (D_L39_0025F540_00597BB0.unk_84 == 0) {
                    break;
                }
            }
            D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
            break;
        case 4:
            if (D_L39_0025F540_00597BB0.unk_84 >= 0) {
                if (D_L39_0025F540_00597BB0.unk_84 < 2) {
                    video_mode_flag_mp_us = !video_mode_flag_mp_us;
                    video_mode_apply_us();
                }
            }
            D_L39_0025F540_00597BB0.state2 = D_L39_0025F540_00597BB0.state2 + 1;
            break;
        case 5:
            game_mode_pop_mp(D_L39_0025F540_00597BB0.online, 0);
            break;
        }
        break;
    case 12:
        camera_update_all_mp();
        break;
    }
}
/* localdecomp:end func_L39_00597BB0 */
