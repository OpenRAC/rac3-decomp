#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003174B8 (src/levels/04_marcadia/L04_003174B8.c) */
/* localdecomp:start func_L04_00317198 */
typedef struct {
    s32 w00;
    s32 w04, w08, w0C, w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
    u8 *w38;
    s32 w3C, w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    s32 w58;
    s32 w5C;
    s32 w60;
    s32 w64;
    s32 w68;
    s32 w6C;
    s32 w70;
    s32 w74;
} MarcadiaHelpDirectorVars;

typedef struct {
    u16 h0;
    u16 h2;
    u32 w4;
    u32 w8;
} HelpSlot;

typedef struct {
    u8 pad0[0x1BC];
    u16 h1BC;
    u8 pad1BE[2];
    u32 w1C0;
    u32 w1C4;
} UsageRecord;

typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x6C - 0x28];
    s32 w6C;
    u8 pad70[0x76 - 0x70];
    s16 h76;
    u8 pad78[0x94 - 0x78];
    s32 w94;
    s16 h98;
    u8 pad9A[0x9E - 0x9A];
    s16 h9E;
} SoundStreamState;

extern u8 story_flags_us[];
extern s32 D_00143964 __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x25C4];
    s32 w25C4;
} HelpDirectorHero;
extern HelpDirectorHero hero_us;
extern u8 hero_position_us[];
extern UsageRecord usage_records_us;
typedef struct { HelpSlot s[0x1800]; } HelpSlotTable;
extern HelpSlotTable help_slots_us;
extern u8 progress_flags_us[];
extern SoundStreamState sound_stream_state_us;
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern s32 frame_counter_marcadia_us;
extern u8 *moby_array_base_marcadia_us;
extern u8 *moby_list_head_marcadia_us;
extern s32 moby_group_last_index_marcadia_us;
extern s32 marcadia_music_switch_us __attribute__((section(".data")));
extern u16 *moby_group_table_marcadia_us[];

extern s32 func_0037E0F0(void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern s32 help_show(s32, s32);
extern void *class_vtable_get_kind0(s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 func_00399F90(void);
extern s32 class_vtable_get(s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 func_0039C710(void);
extern void progress_flag_set(s32);
extern void func_0039DAE0(s32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern void music_request_track(s32, s32);

void marcadia_help_director_update_us(u8 *a0) {
    MarcadiaHelpDirectorVars *s;
    s32 t;
    s32 a, b, c;
    u8 *m;
    u16 *p;
    s32 n;
    s32 r;

    s = *(MarcadiaHelpDirectorVars **)(a0 + 0x68);
    switch (a0[0x20]) {
    case 0:
        a0[0x30] = 0xFF;
        a0[0x20] = 1;
        s->w18 = story_flags_us[0xF];
        s->w1C = story_flags_us[0x11];
        s->w38 = 0;
        s->w50 = 0;
        break;
    case 1:
        if (func_0037E0F0(hero_position_us, s->w00, 0)) {
            if ((u32)(play_time_ticks_us - usage_records_us.w1C0) > 0x34BC0 && hero_camera_allowed() == 0) {
                if (!(help_slots_us.s[0x19].w8 & 0x80000000)) {
                    help_show(0xB76, 0x19);
                }
            }
        }
        if (hero_camera_allowed() == 0) {
            if ((*(s32 (**)(void))((u8 *)class_vtable_get_kind0(0x19E1, 0x6C) + 0x4C))()) {
                if (usage_records_us.h1BC == 0 || (u32)(play_time_ticks_us - usage_records_us.w1C0) > 0x11940) {
                    if (help_slots_us.s[0xCD6].h0 == 0) {
                        a = 0xCD6;
                        b = 0x7F;
                        c = 0xCD7;
                    } else {
                        a = 0xCD7;
                        b = 0x80;
                        c = 0xCD6;
                    }
                    if (!(help_slots_us.s[c].w8 & 0x80000000)) {
                        help_show(a, b);
                        if (help_slots_us.s[a].h0 == 0) {
                            help_slots_us.s[a].h0 = 1;
                        }
                        help_slots_us.s[c].h0 = 0;
                        if (usage_records_us.h1BC < 0xFFFF) {
                            usage_records_us.h1BC++;
                        }
                        t = play_time_ticks_us;
                        if (usage_records_us.w1C0 < t) {
                            usage_records_us.w1C0 = t;
                        }
                        usage_records_us.w1C4 = usage_records_us.w1C4 | (1 << level_current_us) | 0x80000000;
                    }
                }
            }
        }
        if (s->w1C == 0) {
            if (progress_flags_us[s->w14 + level_current_us * 16] & 0x80) {
                story_flags_us[0x11] = 1;
                func_00399F90();
                s->w1C = 1;
            }
        }
        if (hero_camera_allowed() == 0) {
            if (help_slots_us.s[0xCA6].h0 == 0) {
                if (moby_is_triggered(moby_array_base_marcadia_us + (s->w54 << 8))) {
                    if (help_slots_us.s[0xCA6].h0 == 0) {
                        help_slots_us.s[0xCA6].h0 = 1;
                    }
                } else if (func_0037E0F0(hero_position_us, s->w20, 0)) {
                    if ((u32)(play_time_ticks_us - help_slots_us.s[0x69].w4) > 0x708 || help_slots_us.s[0x69].w4 == 0) {
                        help_show(0xCA6, 0x69);
                    }
                    if (!(help_slots_us.s[0x69].w8 & 0x80000000)) {
                        help_show(0xCA6, 0x69);
                    }
                }
            }
        } else {
            if (help_slots_us.s[0x17E6].h0 == 0) {
                if (moby_is_triggered(moby_array_base_marcadia_us + (s->w54 << 8))) {
                    if (help_slots_us.s[0x17E6].h0 == 0) {
                        help_slots_us.s[0x17E6].h0 = 1;
                    }
                } else if (func_0037E0F0(hero_position_us, s->w20, 0)) {
                    if ((u32)(play_time_ticks_us - help_slots_us.s[0x156].w4) > 0x708 || help_slots_us.s[0x156].w4 == 0) {
                        help_show(0x17E6, 0x156);
                    }
                    if (!(help_slots_us.s[0x156].w8 & 0x80000000)) {
                        help_show(0x17E6, 0x156);
                    }
                }
            }
        }
        if (hero_camera_allowed() == 0) {
            if (help_slots_us.s[0xA46].h0 == 0) {
                if (moby_is_triggered(moby_array_base_marcadia_us + (s->w58 << 8))) {
                    if (help_slots_us.s[0xA46].h0 == 0) {
                        help_slots_us.s[0xA46].h0 = 1;
                    }
                } else if (func_0037E0F0(hero_position_us, s->w28, 0)) {
                    if (!(help_slots_us.s[0x10].w8 & 0x80000000)) {
                        help_show(0xA46, 0x10);
                    }
                }
            }
        } else {
            if (help_slots_us.s[0x17E7].h0 == 0) {
                if (moby_is_triggered(moby_array_base_marcadia_us + (s->w58 << 8))) {
                    if (help_slots_us.s[0x17E7].h0 == 0) {
                        help_slots_us.s[0x17E7].h0 = 1;
                    }
                } else if (func_0037E0F0(hero_position_us, s->w28, 0)) {
                    if (!(help_slots_us.s[0x157].w8 & 0x80000000)) {
                        help_show(0x17E7, 0x157);
                    }
                }
            }
        }
        if (help_slots_us.s[0xB8C].h0 == 0) {
            if (func_0037E0F0(hero_position_us, s->w2C, 0)) {
                help_show(0xB8C, 0x2F);
                if (help_slots_us.s[0xB8C].h0 == 0) {
                    help_slots_us.s[0xB8C].h0 = 1;
                }
                t = play_time_ticks_us;
                if (help_slots_us.s[0x12D].w4 < t) {
                    help_slots_us.s[0x12D].w4 = t;
                }
            }
        }
        if (help_slots_us.s[0x15F6].h0 == 0) {
            if (moby_is_triggered(moby_array_base_marcadia_us + (s->w30 << 8))) {
                if (help_slots_us.s[0x15F6].h0 == 0) {
                    help_slots_us.s[0x15F6].h0 = 1;
                }
            } else if (func_0037E0F0(hero_position_us, s->w2C, 0)) {
                if (*(s32 *)(hero_position_us + 0x11A8) == 0x12) {
                    if ((u32)(play_time_ticks_us - help_slots_us.s[0x12D].w4) > 0xE10 || help_slots_us.s[0x12D].w4 == 0) {
                        help_show(0x15F6, 0x12D);
                    }
                }
            }
        }
        if (frame_counter_marcadia_us == 0x28) {
            if (help_slots_us.s[0xB89].h0 == 0) {
                if (D_00143964 != 0) {
                    help_show(0xB89, 0x2C);
                    if (help_slots_us.s[0xB89].h0 == 0) {
                        help_slots_us.s[0xB89].h0 = 1;
                    }
                }
            }
        }
        if (help_slots_us.s[0xB8B].h0 == 0) {
            if (s->w38 == 0 && hero_us.w25C4 == 0x37) {
                for (m = moby_list_head_marcadia_us; m != 0; m = *(u8 **)(m + 0x28)) {
                    if (class_vtable_get(*(s16 *)(m + 0xAA), 6, 4) &&
                        vec_distance_squared(m + 0x10, hero_position_us) < 9.0f) {
                        s->w38 = m;
                        break;
                    }
                }
            }
            if (s->w38 != 0 && hero_us.w25C4 != 0x37) {
                r = class_vtable_get(*(s16 *)(s->w38 + 0xAA), 6, 4);
                if (r != 0 && (**(f32 (**)(void *))r)(s->w38) != 1.0f) {
                    n = ++s->w34;
                    if (n == 3 || n == 6) {
                        help_show(0xB8B, 0x2E);
                    }
                }
                s->w38 = 0;
            }
        }
        if (s->w44 != -1) {
            if (help_slots_us.s[0x162E].h0 == 0) {
                if (s->w50 != 0) {
                    if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
                        func_0039C710();
                        progress_flag_set(s->w4C);
                        s->w50 = 0;
                    }
                } else if (!(progress_flags_us[s->w4C + level_current_us * 16] & 0x80) && sound_stream_state_us.w6C == 0 &&
                           sound_stream_state_us.w24 == -1 && sound_stream_state_us.w94 == 0 &&
                           func_0037E0F0(hero_position_us, s->w48, 0)) {
                    func_0039DAE0((s->w44 & 0x3FFF) + 0x7D0, 0);
                    s->w50 = 1;
                    if (help_slots_us.s[0x162E].h0 == 0) {
                        help_slots_us.s[0x162E].h0 = 1;
                    }
                }
            }
        } else {
            if (help_slots_us.s[0x162E].h0 == 0) {
                if (func_0037E0F0(hero_position_us, s->w48, 0)) {
                    if (!(help_slots_us.s[0x13A].w8 & (1 << level_current_us))) {
                        help_show(0x162E, 0x13A);
                    }
                    if (help_slots_us.s[0x162E].h0 == 0) {
                        help_slots_us.s[0x162E].h0 = 1;
                    }
                }
            }
        }
        if (func_0037E0F0(hero_position_us, s->w68, 0)) {
            if (s->w5C == 0) {
            for (p = moby_group_table_marcadia_us[s->w70];
                 (s->w70 & 0xFF) != 0xFF && moby_group_last_index_marcadia_us >= s->w70 && p != 0 &&
                 (*(s16 *)(p - 1) >= 0 || p == moby_group_table_marcadia_us[s->w70]);
                 p++) {
                m = moby_array_base_marcadia_us + ((p[0] & 0x7FFF) << 8);
                if (m == 0) {
                    break;
                }
                if (func_0037E0F0(m + 0x10, s->w6C, 0)) {
                    damage_queue_add_unpushed(m, a0, 0x10000, hero_position_us, 9999.0f);
                }
            }
            s->w5C = 1;
            }
        } else {
            s->w5C = 0;
        }
        if (func_0037E0F0(hero_position_us, s->w74, 0)) {
            if (!(help_slots_us.s[0xC9].w8 & (1 << level_current_us))) {
                help_show(0x105A, 0xC9);
            }
        }
        break;
    }
    switch (a0[0xBC]) {
    case 0:
        if (marcadia_music_switch_us == 1) {
            music_request_track(s->w64, -1);
            a0[0xBC] = 1;
        }
        break;
    case 1:
        if (marcadia_music_switch_us != 1) {
            music_request_track(s->w60, -1);
            a0[0xBC] = 0;
        }
        break;
    }
}
/* localdecomp:end func_L04_00317198 */
