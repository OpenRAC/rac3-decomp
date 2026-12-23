#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"

/* localdecomp:start func_L04_003174B8 */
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

extern u8 story_flags[];
extern s32 D_00143964 __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x25C4];
    s32 w25C4;
} HelpDirectorHero;
extern HelpDirectorHero hero;
extern u8 hero_position[];
extern UsageRecord usage_records;
typedef struct { HelpSlot s[0x1800]; } HelpSlotTable;
extern HelpSlotTable help_slots;
extern u8 progress_flags[];
extern SoundStreamState sound_stream_state;
extern s32 play_time_ticks;
extern s32 level_current;
extern s32 frame_counter;
extern u8 *moby_array;
extern u8 *D_L04_001DFDA8;
extern s32 moby_group_last_index;
extern s32 marcadia_music_switch __attribute__((section(".data")));
extern u16 *moby_group_table[];

extern s32 point_in_cuboid(void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern s32 help_show(s32, s32);
extern void *class_vtable_get_kind0(s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 objectives_refresh_all(void);
extern s32 class_vtable_get(s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 stream_voice_play_preloaded(void);
extern void progress_flag_set(s32);
extern void stream_voice_request(s32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern void music_request_track(s32, s32);

/* Update of Marcadia's event moby. While the hero is in the cuboids its pvars name, or other
   conditions hold, it asks for help messages (noting them in help_slots so they are not
   repeated), starts a voice stream, and hits the mobys of one group that stand in a cuboid. It
   also switches between two music tracks as `marcadia_music_switch` changes. */
void marcadia_help_director_update(u8 *moby) {
    MarcadiaHelpDirectorVars *pvars;
    s32 now;
    s32 message, message_slot, other_message;
    u8 *other;
    u16 *entry;
    s32 kill_count;
    s32 interface;

    pvars = *(MarcadiaHelpDirectorVars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        moby[0x20] = 1;
        pvars->w18 = story_flags[0xF];
        pvars->w1C = story_flags[0x11];
        pvars->w38 = 0;
        pvars->w50 = 0;
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->w00, 0)) {
            if ((u32)((play_time_ticks * 5 + 2) / 6 - usage_records.w1C0) > 0x2BF20 && hero_camera_allowed() == 0) {
                if (!(help_slots.s[0x19].w8 & 0x80000000)) {
                    help_show(0xB76, 0x19);
                }
            }
        }
        if (hero_camera_allowed() == 0) {
            if ((*(s32 (**)(void))((u8 *)class_vtable_get_kind0(0x19E1, 0x6C) + 0x4C))()) {
                if (usage_records.h1BC == 0 || (u32)((play_time_ticks * 5 + 2) / 6 - usage_records.w1C0) > 0xEA60) {
                    if (help_slots.s[0xCD6].h0 == 0) {
                        message = 0xCD6;
                        message_slot = 0x7F;
                        other_message = 0xCD7;
                    } else {
                        message = 0xCD7;
                        message_slot = 0x80;
                        other_message = 0xCD6;
                    }
                    if (!(help_slots.s[other_message].w8 & 0x80000000)) {
                        help_show(message, message_slot);
                        if (help_slots.s[message].h0 == 0) {
                            help_slots.s[message].h0 = 1;
                        }
                        help_slots.s[other_message].h0 = 0;
                        if (usage_records.h1BC < 0xFFFF) {
                            usage_records.h1BC++;
                        }
                        now = (play_time_ticks * 5 + 2) / 6;
                        if (usage_records.w1C0 < now) {
                            usage_records.w1C0 = now;
                        }
                        usage_records.w1C4 = usage_records.w1C4 | (1 << level_current) | 0x80000000;
                    }
                }
            }
        }
        if (pvars->w1C == 0) {
            if (progress_flags[pvars->w14 + level_current * 16] & 0x80) {
                story_flags[0x11] = 1;
                objectives_refresh_all();
                pvars->w1C = 1;
            }
        }
        if (hero_camera_allowed() == 0) {
            if (help_slots.s[0xCA6].h0 == 0) {
                if (moby_is_triggered(moby_array + (pvars->w54 << 8))) {
                    if (help_slots.s[0xCA6].h0 == 0) {
                        help_slots.s[0xCA6].h0 = 1;
                    }
                } else if (point_in_cuboid(hero_position, pvars->w20, 0)) {
                    if ((u32)((play_time_ticks * 5 + 2) / 6 - help_slots.s[0x69].w4) > 0x5DC || help_slots.s[0x69].w4 == 0) {
                        help_show(0xCA6, 0x69);
                    }
                    if (!(help_slots.s[0x69].w8 & 0x80000000)) {
                        help_show(0xCA6, 0x69);
                    }
                }
            }
        } else {
            if (help_slots.s[0x17E6].h0 == 0) {
                if (moby_is_triggered(moby_array + (pvars->w54 << 8))) {
                    if (help_slots.s[0x17E6].h0 == 0) {
                        help_slots.s[0x17E6].h0 = 1;
                    }
                } else if (point_in_cuboid(hero_position, pvars->w20, 0)) {
                    if ((u32)((play_time_ticks * 5 + 2) / 6 - help_slots.s[0x156].w4) > 0x5DC || help_slots.s[0x156].w4 == 0) {
                        help_show(0x17E6, 0x156);
                    }
                    if (!(help_slots.s[0x156].w8 & 0x80000000)) {
                        help_show(0x17E6, 0x156);
                    }
                }
            }
        }
        if (hero_camera_allowed() == 0) {
            if (help_slots.s[0xA46].h0 == 0) {
                if (moby_is_triggered(moby_array + (pvars->w58 << 8))) {
                    if (help_slots.s[0xA46].h0 == 0) {
                        help_slots.s[0xA46].h0 = 1;
                    }
                } else if (point_in_cuboid(hero_position, pvars->w28, 0)) {
                    if (!(help_slots.s[0x10].w8 & 0x80000000)) {
                        help_show(0xA46, 0x10);
                    }
                }
            }
        } else {
            if (help_slots.s[0x17E7].h0 == 0) {
                if (moby_is_triggered(moby_array + (pvars->w58 << 8))) {
                    if (help_slots.s[0x17E7].h0 == 0) {
                        help_slots.s[0x17E7].h0 = 1;
                    }
                } else if (point_in_cuboid(hero_position, pvars->w28, 0)) {
                    if (!(help_slots.s[0x157].w8 & 0x80000000)) {
                        help_show(0x17E7, 0x157);
                    }
                }
            }
        }
        if (help_slots.s[0xB8C].h0 == 0) {
            if (point_in_cuboid(hero_position, pvars->w2C, 0)) {
                help_show(0xB8C, 0x2F);
                if (help_slots.s[0xB8C].h0 == 0) {
                    help_slots.s[0xB8C].h0 = 1;
                }
                now = (play_time_ticks * 5 + 2) / 6;
                if (help_slots.s[0x12D].w4 < now) {
                    help_slots.s[0x12D].w4 = now;
                }
            }
        }
        if (help_slots.s[0x15F6].h0 == 0) {
            if (moby_is_triggered(moby_array + (pvars->w30 << 8))) {
                if (help_slots.s[0x15F6].h0 == 0) {
                    help_slots.s[0x15F6].h0 = 1;
                }
            } else if (point_in_cuboid(hero_position, pvars->w2C, 0)) {
                if (*(s32 *)(hero_position + 0x11A8) == 0x12) {
                    if ((u32)((play_time_ticks * 5 + 2) / 6 - help_slots.s[0x12D].w4) > 0xBB8 || help_slots.s[0x12D].w4 == 0) {
                        help_show(0x15F6, 0x12D);
                    }
                }
            }
        }
        if (frame_counter == 0x28) {
            if (help_slots.s[0xB89].h0 == 0) {
                if (D_00143964 != 0) {
                    help_show(0xB89, 0x2C);
                    if (help_slots.s[0xB89].h0 == 0) {
                        help_slots.s[0xB89].h0 = 1;
                    }
                }
            }
        }
        if (help_slots.s[0xB8B].h0 == 0) {
            if (pvars->w38 == 0 && hero.w25C4 == 0x37) {
                for (other = D_L04_001DFDA8; other != 0; other = *(u8 **)(other + 0x28)) {
                    if (class_vtable_get(*(s16 *)(other + 0xAA), 6, 4) &&
                        vec_distance_squared(other + 0x10, hero_position) < 9.0f) {
                        pvars->w38 = other;
                        break;
                    }
                }
            }
            if (pvars->w38 != 0 && hero.w25C4 != 0x37) {
                interface = class_vtable_get(*(s16 *)(pvars->w38 + 0xAA), 6, 4);
                if (interface != 0 && (**(f32 (**)(void *))interface)(pvars->w38) != 1.0f) {
                    kill_count = ++pvars->w34;
                    if (kill_count == 3 || kill_count == 6) {
                        help_show(0xB8B, 0x2E);
                    }
                }
                pvars->w38 = 0;
            }
        }
        if (pvars->w44 != -1) {
            if (help_slots.s[0x162E].h0 == 0) {
                if (pvars->w50 != 0) {
                    if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
                        stream_voice_play_preloaded();
                        progress_flag_set(pvars->w4C);
                        pvars->w50 = 0;
                    }
                } else if (!(progress_flags[pvars->w4C + level_current * 16] & 0x80) && sound_stream_state.w6C == 0 &&
                           sound_stream_state.w24 == -1 && sound_stream_state.w94 == 0 &&
                           point_in_cuboid(hero_position, pvars->w48, 0)) {
                    stream_voice_request((pvars->w44 & 0x3FFF) + 0x7D0, 0);
                    pvars->w50 = 1;
                    if (help_slots.s[0x162E].h0 == 0) {
                        help_slots.s[0x162E].h0 = 1;
                    }
                }
            }
        } else {
            if (help_slots.s[0x162E].h0 == 0) {
                if (point_in_cuboid(hero_position, pvars->w48, 0)) {
                    if (!(help_slots.s[0x13A].w8 & (1 << level_current))) {
                        help_show(0x162E, 0x13A);
                    }
                    if (help_slots.s[0x162E].h0 == 0) {
                        help_slots.s[0x162E].h0 = 1;
                    }
                }
            }
        }
        if (point_in_cuboid(hero_position, pvars->w68, 0)) {
            /* Once per visit to the cuboid: every moby of the group inside the second cuboid
               takes a 9999 hit. */
            if (pvars->w5C == 0) {
            for (entry = moby_group_table[pvars->w70];
                 (pvars->w70 & 0xFF) != 0xFF && moby_group_last_index >= pvars->w70 && entry != 0 &&
                 (*(s16 *)(entry - 1) >= 0 || entry == moby_group_table[pvars->w70]);
                 entry++) {
                other = moby_array + ((entry[0] & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (point_in_cuboid(other + 0x10, pvars->w6C, 0)) {
                    damage_queue_add_unpushed(other, moby, 0x10000, hero_position, 9999.0f);
                }
            }
            pvars->w5C = 1;
            }
        } else {
            pvars->w5C = 0;
        }
        if (point_in_cuboid(hero_position, pvars->w74, 0)) {
            if (!(help_slots.s[0xC9].w8 & (1 << level_current))) {
                help_show(0x105A, 0xC9);
            }
        }
        break;
    }
    switch (moby[0xBC]) {
    case 0:
        if (marcadia_music_switch == 1) {
            music_request_track(pvars->w64, -1);
            moby[0xBC] = 1;
        }
        break;
    case 1:
        if (marcadia_music_switch != 1) {
            music_request_track(pvars->w60, -1);
            moby[0xBC] = 0;
        }
        break;
    }
}
/* localdecomp:end func_L04_003174B8 */
