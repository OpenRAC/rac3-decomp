#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00598E80 (src/levels/shared/L39_00598E80.c) */
extern void level_sound_play_mp(s32, s32, s32);

/* localdecomp:start func_L39_00597BB0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00598E80;
typedef struct { V4_00598E80 a, b; } OverlayViewPair;
typedef struct { V4_00598E80 r[4]; } OverlayViewBasis;

typedef struct {
    V4_00598E80 f00;
    V4_00598E80 f10;
    V4_00598E80 f20;
    V4_00598E80 f30;
    s32 f40;
    s32 f44;
    u8 pad48[0x54 - 0x48];
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[0x68 - 0x64];
    s32 f68;
    f32 f6C;
    f32 f70;
    u8 pad74[0x7C - 0x74];
    s16 s7C;
    s16 s7E;
    u8 pad80[0x84 - 0x80];
    s16 s84;
    u8 pad86[0x8C - 0x86];
    u32 f8C;
    u32 f90;
    s32 f94;
} OverlayState;

typedef struct {
    u8 pad00[0x148];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1A4 - 0x150];
    u32 f1A4;
    u8 pad1A8[0x1C0 - 0x1A8];
    u32 f1C0;
    u32 f1C4;
} OverlayPad;

typedef struct {
    u8 pad00[0x64];
    void (*f64)(void *);
    u8 pad68[0xAA - 0x68];
    s16 fAA;
    u8 padAC[0x100 - 0xAC];
} OverlayMoby;

typedef struct {
    u8 pad00[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
} MemcardStatus;

extern s32 func_L39_005EF018(void);
extern void game_mode_set_apply_delay(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void func_L01_004300A8(void);
extern void mp_l39_request_first_level_us(void);
extern void save_screen_set_flag_20(void);
extern void func_00397200(void);
extern void func_L01_003EFA70_00597BB0(void);
extern s32 game_mode_pop_mp(s32, s32);
extern void func_L01_004179B8(s32);
extern f32 func_00388770(void *);
extern void func_003BEC60(f32 *, f32 *, f32, f32, f32, f32);
extern void func_00388830(void *, void *, f32);
extern void func_003DE260(void *, s32);
extern void func_003888C8(void *, void *, void *);
extern void func_003BF640(void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003DE430(void *);
extern void func_003BF360(void *, void *);
extern void func_003886C0(void *, void *, void *, f32);
extern void func_003BEA80(void *, void *);
extern void func_00388E78(void *, void *);
extern void func_00388F90(void *, void *, void *, f32);
extern void func_003890D8(void *, void *);
extern void func_003DE3A8(void *);
extern void func_L01_0041FC58(void);
extern void func_L01_00416618(void);
extern void func_L01_00416630(void);
extern void level_sound_play_mp(s32, s32, s32);
extern void func_003DBE20(void);
extern void camera_update_all_mp(void);

extern OverlayState D_L39_0025F540_00597BB0;
extern OverlayViewPair view_camera_mp_us[];
extern f32 overlay_camera_focus_mp_us;
__asm__(".extern D_L39_0024BD50, 16");
extern MemcardStatus mp_memcard_block_us;
extern OverlayPad *mp_active_pad_us;
__asm__(".extern D_L39_002412E4, 16");
extern OverlayMoby *mp_moby_instances_us;
extern OverlayMoby *mp_level_moby_end_us;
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

void overlay_update_mp(void) {
    V4_00598E80 v0;
    V4_00598E80 v10;
    OverlayViewBasis m20;
    f32 len;
    OverlayMoby *p;

    func_L39_005EF018();
    local_hero_vehicle_view_mode_us = D_L39_0025F540_00597BB0.f94;
    if (D_L39_0025F540_00597BB0.f44 != 0) {
        D_L39_0025F540_00597BB0.f44--;
    }
    if (D_L39_0025F540_00597BB0.s7C != 0) {
        D_L39_0025F540_00597BB0.s7C--;
    }
    switch (D_L39_0025F540_00597BB0.f40) {
    case 1:
        if (mp_pending_game_mode_us == -2) {
            D_L39_0025F540_00597BB0.f5C++;
            if (D_L39_0025F540_00597BB0.f5C >= 0x1F) {
                if (D_L39_0025F540_00597BB0.f60 != 0) {
                    D_L39_0025F540_00597BB0.f60--;
                }
            }
            switch (D_L39_00240578) {
            case 3:
                if (D_L39_0025F540_00597BB0.f60 == 0) {
                    if (mp_active_pad_us->f1A4 & 0x40) {
                        D_L39_0025F540_00597BB0.s84 = 2;
                        card_dialog_flags_mp_us &= ~1;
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
                if (D_L39_0025F540_00597BB0.f60 == 0) {
                    if (mp_active_pad_us->f1A4 & 0x20) {
                        D_L39_0025F540_00597BB0.s84 = 2;
                        card_dialog_flags_mp_us |= 8;
                        break;
                    }
                }
                if (D_L39_0025F540_00597BB0.f44 == 0) {
                    if (mp_active_pad_us->f1A4 & 0x10) {
                        if (D_L39_00242B2D != 0) {
                            D_L39_0025F540_00597BB0.s84 = 2;
                            mp_l39_request_first_level_us();
                        } else {
                            D_L39_0025F540_00597BB0.s84 = 1;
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
                if (D_L39_0025F540_00597BB0.f60 == 0) {
                    if (mp_active_pad_us->f1A4 & 0x20) {
                        func_L01_004300A8();
                        D_L39_0025F540_00597BB0.s84 = 2;
                        break;
                    }
                }
                if (D_L39_0025F540_00597BB0.f44 == 0) {
                    if (mp_active_pad_us->f1A4 & 0x10) {
                        if (D_L39_00242B2D != 0) {
                            D_L39_0025F540_00597BB0.s84 = 2;
                            mp_l39_request_first_level_us();
                        } else {
                            D_L39_0025F540_00597BB0.s84 = 1;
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
            case 33: {
                u32 pad = mp_active_pad_us->f1A4;
                if (pad & 0x20) {
                    func_L01_004300A8();
                } else if (pad & 0x10) {
                    save_screen_set_flag_20();
                    func_00397200();
                }
                break;
            }
            case 22:
                if (D_L39_0025F540_00597BB0.f60 == 0) {
                    if (mp_active_pad_us->f1A4 & 0x40) {
                        card_dialog_flags_mp_us &= ~0x40;
                        card_dialog_flags_mp_us &= ~0x400;
                        card_dialog_flags_mp_us &= ~2;
                        card_dialog_flags_mp_us &= ~4;
                        D_L39_0025F540_00597BB0.s84 = 2;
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
                if (D_L39_0025F540_00597BB0.f68 > 0) {
                    if (--D_L39_0025F540_00597BB0.f68 <= 0) {
                        if (mp_memcard_block_us.f8 == 2) {
                            s32 v = mp_memcard_block_us.f10;
                            if (v == 0) {
                                D_L39_00240578 = 0xB;
                            } else if (v == -1) {
                                D_L39_00240578 = 0xB;
                                mp_memcard_block_us.f10 = 0;
                            } else if (v == -2) {
                                D_L39_00240578 = 7;
                            } else {
                                D_L39_00240578 = 0xE;
                            }
                            game_mode_pop_mp(0, 0);
                        } else {
                            D_L39_0025F540_00597BB0.s84 = 2;
                            mp_l39_request_first_level_us();
                        }
                    }
                } else if (D_L39_0025F540_00597BB0.f60 == 0) {
                    if (mp_active_pad_us->f1A4 & 0x40) {
                        if (D_L39_00242B2D != 0) {
                            D_L39_0025F540_00597BB0.f68 = 0xF;
                        } else {
                            card_dialog_flags_mp_us &= ~0x40;
                            card_dialog_flags_mp_us &= ~0x400;
                            card_dialog_flags_mp_us &= ~2;
                            D_L39_0025F540_00597BB0.s84 = 2;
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
                game_mode_pop_mp(0, 0);
            case 4:
            case 5:
            case 7:
                if (D_L39_0025F540_00597BB0.f60 == 0) {
                    if (mp_active_pad_us->f1A4 & 0x40) {
                        card_dialog_flags_mp_us &= ~2;
                        D_L39_0025F540_00597BB0.s84 = 1;
                        card_dialog_flags_mp_us &= ~4;
                        game_mode_pop_mp(0, 0);
                    }
                }
                break;
            case 21:
                if (D_L39_00242B2C != 0 && memcard_load_requested_mp_us == 0) {
                    if (D_L39_0025F540_00597BB0.f60 == 0) {
                        if (mp_active_pad_us->f1A4 & 0x40) {
                            func_L01_003EFA70_00597BB0();
                            card_dialog_flags_mp_us &= ~2;
                            D_L39_0025F540_00597BB0.s84 = 2;
                            card_dialog_flags_mp_us &= ~4;
                            card_dialog_flags_mp_us |= 0x20;
                            mp_l39_request_first_level_us();
                        }
                    }
                    break;
                }
                if (D_L39_00242B2D != 0) {
                    if (D_L39_0025F540_00597BB0.f60 == 0) {
                        if (mp_active_pad_us->f1A4 & 0x40) {
                            D_L39_0025F540_00597BB0.s84 = 2;
                            mp_l39_request_first_level_us();
                        }
                    }
                } else {
                    if (D_L39_0025F540_00597BB0.f60 == 0) {
                        if (mp_active_pad_us->f1A4 & 0x40) {
                            card_dialog_flags_mp_us &= ~2;
                            D_L39_0025F540_00597BB0.s84 = 2;
                            card_dialog_flags_mp_us &= ~4;
                            game_mode_pop_mp(0, 0);
                        }
                    }
                }
                break;
            case 26:
            case 27:
                if (D_L39_0025F540_00597BB0.f60 == 0) {
                    u32 pad = mp_active_pad_us->f1A4;
                    if (pad & 0x40) {
                        func_L01_003EFA70_00597BB0();
                        card_dialog_flags_mp_us &= ~2;
                        D_L39_0025F540_00597BB0.s84 = 2;
                        card_dialog_flags_mp_us &= ~4;
                        card_dialog_flags_mp_us |= 0x20;
                        mp_l39_request_first_level_us();
                    } else if (pad & 0x10) {
                        D_L39_0025F540_00597BB0.s84 = 1;
                        card_dialog_flags_mp_us |= 0x20;
                        game_mode_pop_mp(0, 0);
                    }
                }
                break;
            case 6:
                if (D_L39_00242B2C != 0) {
                    if (memcard_load_requested_mp_us == 0) {
                        if (D_L39_0025F540_00597BB0.f60 == 0) {
                            if (mp_active_pad_us->f1A4 & 0x40) {
                                func_L01_003EFA70_00597BB0();
                                card_dialog_flags_mp_us &= ~2;
                                D_L39_0025F540_00597BB0.s84 = 2;
                                card_dialog_flags_mp_us &= ~4;
                                mp_l39_request_first_level_us();
                            }
                            if (D_L39_0025F540_00597BB0.f60 == 0) {
                                if (mp_active_pad_us->f1A4 & 0x10) {
                                    D_L39_0025F540_00597BB0.s84 = 1;
                                    card_dialog_flags_mp_us |= 0x20;
                                    card_dialog_flags_mp_us &= ~2;
                                    card_dialog_flags_mp_us &= ~4;
                                    game_mode_pop_mp(0, 0);
                                }
                            }
                        }
                    } else {
                        if (D_L39_0025F540_00597BB0.f60 == 0) {
                            if (mp_active_pad_us->f1A4 & 0x40) {
                                D_L39_0025F540_00597BB0.s84 = 1;
                                card_dialog_flags_mp_us |= 0x20;
                                card_dialog_flags_mp_us &= ~2;
                                card_dialog_flags_mp_us &= ~4;
                                game_mode_pop_mp(0, 0);
                            }
                        }
                    }
                } else if (D_L39_00242B2D != 0) {
                    if (D_L39_0025F540_00597BB0.f60 == 0) {
                        if (mp_active_pad_us->f1A4 & 0x20) {
                            D_L39_0025F540_00597BB0.s84 = 2;
                            mp_l39_request_first_level_us();
                        }
                    }
                } else {
                    if (D_L39_0025F540_00597BB0.f60 == 0) {
                        u32 pad = mp_active_pad_us->f1A4;
                        if (pad & 0x20) {
                            D_L39_0025F540_00597BB0.s84 = 1;
                            card_dialog_flags_mp_us |= 0x20;
                            card_dialog_flags_mp_us &= ~2;
                            card_dialog_flags_mp_us &= ~4;
                            game_mode_pop_mp(0, 0);
                        } else if (pad & 0x10) {
                            D_L39_0025F540_00597BB0.s84 = 1;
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
        switch (D_L39_0025F540_00597BB0.f58) {
        case 0:
            *(OverlayViewPair *)&D_L39_0025F540_00597BB0 = view_camera_mp_us[0];
            D_L39_0025F540_00597BB0.f58 = 1;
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
            len = func_00388770(&v0);
            func_003BEC60(&len, &D_L39_0025F540_00597BB0.f6C, (f32)D_001D71A4_sda_00597BB0, 0.0416666679084f, 0.0416666679084f, 5.00000047684f);
            func_00388830(&v0, &v0, len);
            vec_add_ab(&view_camera_mp_us[0], &v0, &overlay_camera_focus_mp_us);
            func_003DE260(&D_L39_0025F540_00597BB0.f70, 0);
            if ((f32)D_001D71A4_sda_00597BB0 <= len) {
                D_L39_0025F540_00597BB0.f58 = 2;
            }
            break;
        case 2:
            if (current_level_mp_us != 0xB) {
                local_hero_vehicle_view_mode_us = 3;
            }
            if (mp_active_pad_us->f148 != 0.0f || mp_active_pad_us->f14C != 0.0f) {
                v10 = (V4_00598E80){0};
                v10.y = mp_active_pad_us->f148;
                v10.z = mp_active_pad_us->f14C;
                v0 = v10;
                func_003888C8(&v0, &v0, &view_camera_mp_us[1]);
                func_003BF640(&v0, 1.0f);
                func_003886E8(&v0, &v0, (f32)-D_001D71A4_sda_00597BB0 * (D_001D71A8_sda_00597BB0 * 0.0174532924f * 0.0166666675359f));
                func_003DE430(&v0);
            }
            func_003DE260(&D_L39_0025F540_00597BB0.f70, 1);
            func_003DE3A8((u8 *)mp_active_pad_us + 0x100);
            break;
        case 3: {
            f32 a;
            f32 f20;
            V4_00598E80 *pos;
            if (current_level_mp_us != 0xB) {
                local_hero_vehicle_view_mode_us = 3;
            }
            a = (f32)D_001D71A4_sda_00597BB0;
            f20 = a * (D_001D71A8_sda_00597BB0 * 0.0174532924f * 0.0166666675359f);
            vec_sub_ab(&v10, &D_L39_0025F540_00597BB0.f00, &overlay_camera_focus_mp_us);
            func_00388830(&v10, &v10, a);
            vec_add_ab(&v10, &v10, &overlay_camera_focus_mp_us);
            vec_sub_ba(&v0, &v10, &view_camera_mp_us[0]);
            func_00388E78(&m20, &view_camera_mp_us[1]);
            func_003888C8(&v0, &v0, &m20);
            v0.x = 0.0f;
            if (v0.y == v0.x && v0.z == v0.x) {
                v0.y = 1.0f;
            }
            func_003BF640(&v0, f20);
            func_003888C8(&v0, &v0, &view_camera_mp_us[1]);
            func_003DE430(&v0);
            func_003DE260(&D_L39_0025F540_00597BB0.f70, 1);
            if (func_00388770(&v0) < f20 - 0.00999999978f) {
                level_occlusion_mode_mp_us = 2;
                pos = &D_L39_0025F540_00597BB0.f20;
                *pos = view_camera_mp_us[0].a;
                func_003BF360(&view_camera_mp_us[1], &D_L39_0025F540_00597BB0.f30);
                D_L39_0025F540_00597BB0.f58 = 4;
            }
            break;
        }
        case 4:
            if (current_level_mp_us != 0xB) {
                local_hero_vehicle_view_mode_us = 3;
            }
            func_003BEC60(&D_L39_0025F540_00597BB0.f6C, &D_L39_0025F540_00597BB0.f70, 1.0f, 0.000555555569008f, 0.000555555569008f, 0.0250000022352f);
            func_003886C0(&view_camera_mp_us[0], &D_L39_0025F540_00597BB0.f20, &D_L39_0025F540_00597BB0, D_L39_0025F540_00597BB0.f6C);
            func_003BEA80(&v0, &D_L39_0025F540_00597BB0.f30);
            func_003BEA80(&v10, &D_L39_0025F540_00597BB0.f10);
            func_00388F90(&m20, &v0, &v10, D_L39_0025F540_00597BB0.f6C);
            func_003890D8(&m20, &view_camera_mp_us[1]);
            if (1.0f <= D_L39_0025F540_00597BB0.f6C) {
                game_mode_pop_mp(0, 0);
            }
            break;
        }
        D_L39_0025F540_00597BB0.s7E = 1;
        if (mp_active_pad_us->f1A4 & 0x500) {
            if (D_L39_0025F540_00597BB0.f58 == 2) {
                D_L39_0025F540_00597BB0.f70 = 0;
                D_L39_0025F540_00597BB0.f6C = 0;
                D_L39_0025F540_00597BB0.f58 = 3;
            }
        }
        if (current_level_mp_us == 0x16 || current_level_mp_us == 0x17) {
            for (p = mp_moby_instances_us; p < mp_level_moby_end_us; p++) {
                if (p->fAA == 0xD3D) {
                    if (p->f64 != 0) {
                        p->f64(p);
                    }
                }
            }
        }
        break;
    case 7:
        if (D_L39_0025F540_00597BB0.f58 == 0) {
            D_L39_0025F540_00597BB0.s7E = 1;
            D_L39_0025F540_00597BB0.f58 = 1;
            D_001D7170_sda_00597BB0 = D_001D7174_sda_00597BB0;
            D_001D7178_sda_00597BB0 = 0;
            func_L01_0041FC58();
            func_L01_00416618();
        }
        break;
    case 8:
        if (D_L39_0025F540_00597BB0.f58 != 2) {
            if (D_L39_0025F540_00597BB0.f58 < 3) {
                if (D_L39_0025F540_00597BB0.f58 >= 0) {
                    D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
                }
            }
        } else {
            game_mode_push_mp(3, 2, D_L39_0025F540_00597BB0.f54, 0, 0);
            game_mode_set_apply_delay(3);
            D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
        }
        break;
    case 9:
        switch (D_L39_0025F540_00597BB0.f58) {
        case 1:
            if (mp_active_pad_us->f1C4 & D_L39_0025F540_00597BB0.f8C) {
                D_L39_0025F540_00597BB0.s84 = 2;
                game_mode_pop_mp(0, 0);
            } else if (mp_active_pad_us->f1C4 & D_L39_0025F540_00597BB0.f90) {
                D_L39_0025F540_00597BB0.s84 = 1;
                game_mode_pop_mp(0, 0);
            }
            break;
        case 0:
            func_L01_00416630();
            D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
            break;
        }
        break;
    case 10:
        switch (D_L39_0025F540_00597BB0.f58) {
        case 0:
            func_L01_00416630();
            D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
            break;
        case 1:
            if (mp_active_pad_us->f1C4 & D_L39_0025F540_00597BB0.f8C) {
                D_L39_0025F540_00597BB0.s84 = 2;
                level_sound_play_mp(0x12, 0, 0);
                game_mode_pop_mp(0, 0);
            }
            break;
        }
        break;
    case 11:
        switch (D_L39_0025F540_00597BB0.f58) {
        case 0:
            func_L01_00416630();
            D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
            if (video_mode_flag_mp_us != 0) {
                video_mode_flag_mp_us = !video_mode_flag_mp_us;
                func_003DBE20();
                game_mode_pop_mp(D_L39_0025F540_00597BB0.f54, 0);
            }
            break;
        case 1:
            if (mp_active_pad_us->f1C4 & 0x40) {
                D_L39_0025F540_00597BB0.s84 = 2;
                D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
            } else if (mp_active_pad_us->f1C0 & 0x10) {
                D_L39_0025F540_00597BB0.s84 = 1;
                game_mode_pop_mp(D_L39_0025F540_00597BB0.f54, 0);
            }
            break;
        case 2:
            D_L39_0025F540_00597BB0.f5C = 0x384;
            D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
            D_L39_0025F540_00597BB0.f60 = 0;
            D_L39_0025F540_00597BB0.s84 = 0;
            video_mode_flag_mp_us = !video_mode_flag_mp_us;
            func_003DBE20();
            break;
        case 3:
            if (mp_active_pad_us->f1C4 & 0x20) {
                D_L39_0025F540_00597BB0.s84 = 2;
            } else if (mp_active_pad_us->f1C4 & 0x10) {
                D_L39_0025F540_00597BB0.s84 = 1;
            }
            if (--D_L39_0025F540_00597BB0.f5C > 0) {
                if (D_L39_0025F540_00597BB0.s84 == 0) {
                    break;
                }
            }
            D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
            break;
        case 4:
            if (D_L39_0025F540_00597BB0.s84 >= 0) {
                if (D_L39_0025F540_00597BB0.s84 < 2) {
                    video_mode_flag_mp_us = !video_mode_flag_mp_us;
                    func_003DBE20();
                }
            }
            D_L39_0025F540_00597BB0.f58 = D_L39_0025F540_00597BB0.f58 + 1;
            break;
        case 5:
            game_mode_pop_mp(D_L39_0025F540_00597BB0.f54, 0);
            break;
        }
        break;
    case 12:
        camera_update_all_mp();
        break;
    }
}
/* localdecomp:end func_L39_00597BB0 */
