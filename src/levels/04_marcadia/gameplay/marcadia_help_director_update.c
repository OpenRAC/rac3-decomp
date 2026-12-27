#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/globals_gameplay.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L04_003174B8 */


extern u8 story_flags[];
extern s32 D_00143964 __attribute__((section(".data")));
extern struct Hero hero;
extern u8 hero_position[];
extern UsageRecord usage_records;
extern HelpSlotTable help_slots;
extern u8 progress_flags[];
extern StreamState sound_stream_state;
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
void marcadia_help_director_update(struct Moby *moby) {
    struct MarcadiaHelpDirectorVars *pvars;
    s32 now;
    s32 message, message_slot, other_message;
    struct Moby *other;
    u16 *entry;
    s32 kill_count;
    s32 interface;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->state = 1;
        pvars->unk_18 = story_flags[0xF];
        pvars->unk_1C = story_flags[0x11];
        pvars->unk_38 = 0;
        pvars->unk_50 = 0;
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->cuboid_index, 0)) {
            if ((u32)((play_time_ticks * 5 + 2) / 6 - usage_records.unk_1C0) > 0x2BF20 && hero_camera_allowed() == 0) {
                if (!(help_slots.s[0x19].unk_08 & 0x80000000)) {
                    help_show(0xB76, 0x19);
                }
            }
        }
        if (hero_camera_allowed() == 0) {
            if (((s32 (*)(void)) ((struct OrderActorVtable *) class_vtable_get_kind0(0x19E1, 0x6C))->unk_4C)()) {
                if (usage_records.counter == 0 || (u32)((play_time_ticks * 5 + 2) / 6 - usage_records.unk_1C0) > 0xEA60) {
                    if (help_slots.s[0xCD6].unk_00 == 0) {
                        message = 0xCD6;
                        message_slot = 0x7F;
                        other_message = 0xCD7;
                    } else {
                        message = 0xCD7;
                        message_slot = 0x80;
                        other_message = 0xCD6;
                    }
                    if (!(help_slots.s[other_message].unk_08 & 0x80000000)) {
                        help_show(message, message_slot);
                        if (help_slots.s[message].unk_00 == 0) {
                            help_slots.s[message].unk_00 = 1;
                        }
                        help_slots.s[other_message].unk_00 = 0;
                        if (usage_records.counter < 0xFFFF) {
                            usage_records.counter++;
                        }
                        now = (play_time_ticks * 5 + 2) / 6;
                        if (usage_records.unk_1C0 < now) {
                            usage_records.unk_1C0 = now;
                        }
                        usage_records.unk_1C4 = usage_records.unk_1C4 | (1 << level_current) | 0x80000000;
                    }
                }
            }
        }
        if (pvars->unk_1C == 0) {
            if (progress_flags[pvars->unk_14 + level_current * 16] & 0x80) {
                story_flags[0x11] = 1;
                objectives_refresh_all();
                pvars->unk_1C = 1;
            }
        }
        if (hero_camera_allowed() == 0) {
            if (help_slots.s[0xCA6].unk_00 == 0) {
                if (moby_is_triggered(moby_array + (pvars->moby_index2 << 8))) {
                    if (help_slots.s[0xCA6].unk_00 == 0) {
                        help_slots.s[0xCA6].unk_00 = 1;
                    }
                } else if (point_in_cuboid(hero_position, pvars->cuboid_index2, 0)) {
                    if ((u32)((play_time_ticks * 5 + 2) / 6 - help_slots.s[0x69].unk_04) > 0x5DC || help_slots.s[0x69].unk_04 == 0) {
                        help_show(0xCA6, 0x69);
                    }
                    if (!(help_slots.s[0x69].unk_08 & 0x80000000)) {
                        help_show(0xCA6, 0x69);
                    }
                }
            }
        } else {
            if (help_slots.s[0x17E6].unk_00 == 0) {
                if (moby_is_triggered(moby_array + (pvars->moby_index2 << 8))) {
                    if (help_slots.s[0x17E6].unk_00 == 0) {
                        help_slots.s[0x17E6].unk_00 = 1;
                    }
                } else if (point_in_cuboid(hero_position, pvars->cuboid_index2, 0)) {
                    if ((u32)((play_time_ticks * 5 + 2) / 6 - help_slots.s[0x156].unk_04) > 0x5DC || help_slots.s[0x156].unk_04 == 0) {
                        help_show(0x17E6, 0x156);
                    }
                    if (!(help_slots.s[0x156].unk_08 & 0x80000000)) {
                        help_show(0x17E6, 0x156);
                    }
                }
            }
        }
        if (hero_camera_allowed() == 0) {
            if (help_slots.s[0xA46].unk_00 == 0) {
                if (moby_is_triggered(moby_array + (pvars->moby_index3 << 8))) {
                    if (help_slots.s[0xA46].unk_00 == 0) {
                        help_slots.s[0xA46].unk_00 = 1;
                    }
                } else if (point_in_cuboid(hero_position, pvars->cuboid_index3, 0)) {
                    if (!(help_slots.s[0x10].unk_08 & 0x80000000)) {
                        help_show(0xA46, 0x10);
                    }
                }
            }
        } else {
            if (help_slots.s[0x17E7].unk_00 == 0) {
                if (moby_is_triggered(moby_array + (pvars->moby_index3 << 8))) {
                    if (help_slots.s[0x17E7].unk_00 == 0) {
                        help_slots.s[0x17E7].unk_00 = 1;
                    }
                } else if (point_in_cuboid(hero_position, pvars->cuboid_index3, 0)) {
                    if (!(help_slots.s[0x157].unk_08 & 0x80000000)) {
                        help_show(0x17E7, 0x157);
                    }
                }
            }
        }
        if (help_slots.s[0xB8C].unk_00 == 0) {
            if (point_in_cuboid(hero_position, pvars->cuboid_index4, 0)) {
                help_show(0xB8C, 0x2F);
                if (help_slots.s[0xB8C].unk_00 == 0) {
                    help_slots.s[0xB8C].unk_00 = 1;
                }
                now = (play_time_ticks * 5 + 2) / 6;
                if (help_slots.s[0x12D].unk_04 < now) {
                    help_slots.s[0x12D].unk_04 = now;
                }
            }
        }
        if (help_slots.s[0x15F6].unk_00 == 0) {
            if (moby_is_triggered(moby_array + (pvars->moby_index << 8))) {
                if (help_slots.s[0x15F6].unk_00 == 0) {
                    help_slots.s[0x15F6].unk_00 = 1;
                }
            } else if (point_in_cuboid(hero_position, pvars->cuboid_index4, 0)) {
                if (((struct HeroPosition *)hero_position)->unk_11A8 == 0x12) {
                    if ((u32)((play_time_ticks * 5 + 2) / 6 - help_slots.s[0x12D].unk_04) > 0xBB8 || help_slots.s[0x12D].unk_04 == 0) {
                        help_show(0x15F6, 0x12D);
                    }
                }
            }
        }
        if (frame_counter == 0x28) {
            if (help_slots.s[0xB89].unk_00 == 0) {
                if (D_00143964 != 0) {
                    help_show(0xB89, 0x2C);
                    if (help_slots.s[0xB89].unk_00 == 0) {
                        help_slots.s[0xB89].unk_00 = 1;
                    }
                }
            }
        }
        if (help_slots.s[0xB8B].unk_00 == 0) {
            if (&pvars->unk_38->bsphere == 0 && hero.state == 0x37) {
                for (other = D_L04_001DFDA8; other != 0; other = other->next) {
                    if (class_vtable_get(other->oclass, 6, 4) &&
                        vec_distance_squared(&other->position, hero_position) < 9.0f) {
                        pvars->unk_38 = other;
                        break;
                    }
                }
            }
            if (&pvars->unk_38->bsphere != 0 && hero.state != 0x37) {
                interface = class_vtable_get(pvars->unk_38->oclass, 6, 4);
                if (interface != 0 && (**(f32 (**)(void *))interface)(&pvars->unk_38->bsphere) != 1.0f) {
                    kill_count = ++pvars->counter;
                    if (kill_count == 3 || kill_count == 6) {
                        help_show(0xB8B, 0x2E);
                    }
                }
                pvars->unk_38 = 0;
            }
        }
        if (pvars->unk_44 != -1) {
            if (help_slots.s[0x162E].unk_00 == 0) {
                if (pvars->unk_50 != 0) {
                    if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
                        stream_voice_play_preloaded();
                        progress_flag_set(pvars->flag);
                        pvars->unk_50 = 0;
                    }
                } else if (!(progress_flags[pvars->flag + level_current * 16] & 0x80) && sound_stream_state.channels[1].handle == 0 &&
                           sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0 &&
                           point_in_cuboid(hero_position, pvars->cuboid_index5, 0)) {
                    stream_voice_request((pvars->unk_44 & 0x3FFF) + 0x7D0, 0);
                    pvars->unk_50 = 1;
                    if (help_slots.s[0x162E].unk_00 == 0) {
                        help_slots.s[0x162E].unk_00 = 1;
                    }
                }
            }
        } else {
            if (help_slots.s[0x162E].unk_00 == 0) {
                if (point_in_cuboid(hero_position, pvars->cuboid_index5, 0)) {
                    if (!(help_slots.s[0x13A].unk_08 & (1 << level_current))) {
                        help_show(0x162E, 0x13A);
                    }
                    if (help_slots.s[0x162E].unk_00 == 0) {
                        help_slots.s[0x162E].unk_00 = 1;
                    }
                }
            }
        }
        if (point_in_cuboid(hero_position, pvars->unk_68, 0)) {
            /* Once per visit to the cuboid: every moby of the group inside the second cuboid
               takes a 9999 hit. */
            if (pvars->unk_5C == 0) {
            for (entry = moby_group_table[pvars->moby_group_index];
                 (pvars->moby_group_index & 0xFF) != 0xFF && moby_group_last_index >= pvars->moby_group_index && entry != 0 &&
                 (*(s16 *)&entry[-1] >= 0 || entry == moby_group_table[pvars->moby_group_index]);
                 entry++) {
                other = moby_array + ((entry[0] & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (point_in_cuboid(&other->position, pvars->unk_6C, 0)) {
                    damage_queue_add_unpushed(other, moby, 0x10000, hero_position, 9999.0f);
                }
            }
            pvars->unk_5C = 1;
            }
        } else {
            pvars->unk_5C = 0;
        }
        if (point_in_cuboid(hero_position, pvars->unk_74, 0)) {
            if (!(help_slots.s[0xC9].unk_08 & (1 << level_current))) {
                help_show(0x105A, 0xC9);
            }
        }
        break;
    }
    switch (moby->class_byte) {
    case 0:
        if (marcadia_music_switch == 1) {
            music_request_track(pvars->track_64, -1);
            moby->class_byte = 1;
        }
        break;
    case 1:
        if (marcadia_music_switch != 1) {
            music_request_track(pvars->track_60, -1);
            moby->class_byte = 0;
        }
        break;
    }
}
/* localdecomp:end func_L04_003174B8 */
