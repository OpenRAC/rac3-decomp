#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/marcadia_records.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/globals_gameplay.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L04_00317198 */


extern u8 story_flags_us[];
extern s32 D_00143964 __attribute__((section(".data")));
extern struct Hero hero_us;
extern u8 hero_position_us[];
extern UsageRecord usage_records_us;
extern HelpSlotTable help_slots_us;
extern u8 progress_flags_us[];
extern StreamState sound_stream_state_us;
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern s32 frame_counter_marcadia_us;
extern u8 *moby_array_base_marcadia_us;
extern u8 *moby_list_head_marcadia_us;
extern s32 moby_group_last_index_marcadia_us;
extern s32 marcadia_music_switch_us __attribute__((section(".data")));
extern u16 *moby_group_table_marcadia_us[];

extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern s32 help_show(s32, s32);
extern void *class_vtable_get_kind0(s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 objectives_refresh_all_us(void);
extern s32 class_vtable_get(s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 stream_voice_play_preloaded_us(void);
extern void progress_flag_set(s32);
extern void stream_voice_request_us(s32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern void music_request_track(s32, s32);

/* Update of Marcadia's event moby. While the hero is in the cuboids its pvars name, or other
   conditions hold, it asks for help messages (noting them in help_slots so they are not
   repeated), starts a voice stream, and hits the mobys of one group that stand in a cuboid. It
   also switches between two music tracks as `marcadia_music_switch` changes. */
void marcadia_help_director_update_us(struct Moby *a0) {
    struct MarcadiaHelpDirectorVars *s;
    s32 t;
    s32 a, b, c;
    struct MarcadiaHelpDirectorRecord *m;
    u16 *p;
    s32 n;
    s32 r;

    s = a0->pvar;
    switch (a0->state) {
    case 0:
        a0->update_dist = 0xFF;
        a0->state = 1;
        s->unk_18 = story_flags_us[0xF];
        s->unk_1C = story_flags_us[0x11];
        s->unk_38 = 0;
        s->unk_50 = 0;
        break;
    case 1:
        if (point_in_cuboid_us(hero_position_us, s->cuboid_index, 0)) {
            if ((u32)(play_time_ticks_us - usage_records_us.unk_1C0) > 0x34BC0 && hero_camera_allowed() == 0) {
                if (!(help_slots_us.s[0x19].unk_08 & 0x80000000)) {
                    help_show(0xB76, 0x19);
                }
            }
        }
        if (hero_camera_allowed() == 0) {
            if (((s32 (*)(void)) ((struct OrderActorVtable *) class_vtable_get_kind0(0x19E1, 0x6C))->unk_4C)()) {
                if (usage_records_us.counter == 0 || (u32)(play_time_ticks_us - usage_records_us.unk_1C0) > 0x11940) {
                    if (help_slots_us.s[0xCD6].unk_00 == 0) {
                        a = 0xCD6;
                        b = 0x7F;
                        c = 0xCD7;
                    } else {
                        a = 0xCD7;
                        b = 0x80;
                        c = 0xCD6;
                    }
                    if (!(help_slots_us.s[c].unk_08 & 0x80000000)) {
                        help_show(a, b);
                        if (help_slots_us.s[a].unk_00 == 0) {
                            help_slots_us.s[a].unk_00 = 1;
                        }
                        help_slots_us.s[c].unk_00 = 0;
                        if (usage_records_us.counter < 0xFFFF) {
                            usage_records_us.counter++;
                        }
                        t = play_time_ticks_us;
                        if (usage_records_us.unk_1C0 < t) {
                            usage_records_us.unk_1C0 = t;
                        }
                        usage_records_us.unk_1C4 = usage_records_us.unk_1C4 | (1 << level_current_us) | 0x80000000;
                    }
                }
            }
        }
        if (s->unk_1C == 0) {
            if (progress_flags_us[s->unk_14 + level_current_us * 16] & 0x80) {
                story_flags_us[0x11] = 1;
                objectives_refresh_all_us();
                s->unk_1C = 1;
            }
        }
        if (hero_camera_allowed() == 0) {
            if (help_slots_us.s[BY_VERSION(0xCA6, 0xCA6, 0x1FF0)].unk_00 == 0) {
                if (moby_is_triggered(moby_array_base_marcadia_us + (s->moby_index2 << 8))) {
                    if (help_slots_us.s[BY_VERSION(0xCA6, 0xCA6, 0x1FF0)].unk_00 == 0) {
                        help_slots_us.s[BY_VERSION(0xCA6, 0xCA6, 0x1FF0)].unk_00 = 1;
                    }
                } else if (point_in_cuboid_us(hero_position_us, s->cuboid_index2, 0)) {
                    if ((u32)(play_time_ticks_us - help_slots_us.s[BY_VERSION(0x69, 0x69, 0x165)].unk_04) > 0x708 || help_slots_us.s[BY_VERSION(0x69, 0x69, 0x165)].unk_04 == 0) {
                        help_show(BY_VERSION(0xCA6, 0xCA6, 0x1FF0), BY_VERSION(0x69, 0x69, 0x165));
                    }
                    if (!(help_slots_us.s[BY_VERSION(0x69, 0x69, 0x165)].unk_08 & 0x80000000)) {
                        help_show(BY_VERSION(0xCA6, 0xCA6, 0x1FF0), BY_VERSION(0x69, 0x69, 0x165));
                    }
                }
            }
        } else {
            if (help_slots_us.s[0x17E6].unk_00 == 0) {
                if (moby_is_triggered(moby_array_base_marcadia_us + (s->moby_index2 << 8))) {
                    if (help_slots_us.s[0x17E6].unk_00 == 0) {
                        help_slots_us.s[0x17E6].unk_00 = 1;
                    }
                } else if (point_in_cuboid_us(hero_position_us, s->cuboid_index2, 0)) {
                    if ((u32)(play_time_ticks_us - help_slots_us.s[0x156].unk_04) > 0x708 || help_slots_us.s[0x156].unk_04 == 0) {
                        help_show(0x17E6, 0x156);
                    }
                    if (!(help_slots_us.s[0x156].unk_08 & 0x80000000)) {
                        help_show(0x17E6, 0x156);
                    }
                }
            }
        }
        if (hero_camera_allowed() == 0) {
            if (help_slots_us.s[0xA46].unk_00 == 0) {
                if (moby_is_triggered(moby_array_base_marcadia_us + (s->moby_index3 << 8))) {
                    if (help_slots_us.s[0xA46].unk_00 == 0) {
                        help_slots_us.s[0xA46].unk_00 = 1;
                    }
                } else if (point_in_cuboid_us(hero_position_us, s->cuboid_index3, 0)) {
                    if (!(help_slots_us.s[0x10].unk_08 & 0x80000000)) {
                        help_show(0xA46, 0x10);
                    }
                }
            }
        } else {
            if (help_slots_us.s[0x17E7].unk_00 == 0) {
                if (moby_is_triggered(moby_array_base_marcadia_us + (s->moby_index3 << 8))) {
                    if (help_slots_us.s[0x17E7].unk_00 == 0) {
                        help_slots_us.s[0x17E7].unk_00 = 1;
                    }
                } else if (point_in_cuboid_us(hero_position_us, s->cuboid_index3, 0)) {
                    if (!(help_slots_us.s[0x157].unk_08 & 0x80000000)) {
                        help_show(0x17E7, 0x157);
                    }
                }
            }
        }
        if (help_slots_us.s[0xB8C].unk_00 == 0) {
            if (point_in_cuboid_us(hero_position_us, s->cuboid_index4, 0)) {
                help_show(0xB8C, 0x2F);
                if (help_slots_us.s[0xB8C].unk_00 == 0) {
                    help_slots_us.s[0xB8C].unk_00 = 1;
                }
                t = play_time_ticks_us;
                if (help_slots_us.s[0x12D].unk_04 < t) {
                    help_slots_us.s[0x12D].unk_04 = t;
                }
            }
        }
        if (help_slots_us.s[0x15F6].unk_00 == 0) {
            if (moby_is_triggered(moby_array_base_marcadia_us + (s->moby_index << 8))) {
                if (help_slots_us.s[0x15F6].unk_00 == 0) {
                    help_slots_us.s[0x15F6].unk_00 = 1;
                }
            } else if (point_in_cuboid_us(hero_position_us, s->cuboid_index4, 0)) {
                if (((struct HeroPosition *)hero_position_us)->unk_11A8 == 0x12) {
                    if ((u32)(play_time_ticks_us - help_slots_us.s[0x12D].unk_04) > 0xE10 || help_slots_us.s[0x12D].unk_04 == 0) {
                        help_show(0x15F6, 0x12D);
                    }
                }
            }
        }
        if (frame_counter_marcadia_us == 0x28) {
            if (help_slots_us.s[0xB89].unk_00 == 0) {
                if (D_00143964 != 0) {
                    help_show(0xB89, 0x2C);
                    if (help_slots_us.s[0xB89].unk_00 == 0) {
                        help_slots_us.s[0xB89].unk_00 = 1;
                    }
                }
            }
        }
        if (help_slots_us.s[0xB8B].unk_00 == 0) {
            if (&s->unk_38->bsphere == 0 && hero_us.state == 0x37) {
                for (m = moby_list_head_marcadia_us; m != 0; m = m->next) {
                    if (class_vtable_get(m->class_id, 6, 4) &&
                        vec_distance_squared(&m->unk_10, hero_position_us) < 9.0f) {
                        s->unk_38 = m;
                        break;
                    }
                }
            }
            if (&s->unk_38->bsphere != 0 && hero_us.state != 0x37) {
                r = class_vtable_get(s->unk_38->oclass, 6, 4);
                if (r != 0 && (**(f32 (**)(void *))r)(&s->unk_38->bsphere) != 1.0f) {
                    n = ++s->counter;
                    if (n == 3 || n == 6) {
                        help_show(0xB8B, 0x2E);
                    }
                }
                s->unk_38 = 0;
            }
        }
        if (s->unk_44 != -1) {
            if (help_slots_us.s[0x162E].unk_00 == 0) {
                if (s->unk_50 != 0) {
                    if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
                        stream_voice_play_preloaded_us();
                        progress_flag_set(s->flag);
                        s->unk_50 = 0;
                    }
                } else if (!(progress_flags_us[s->flag + level_current_us * 16] & 0x80) && sound_stream_state_us.channels[1].handle == 0 &&
                           sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0 &&
                           point_in_cuboid_us(hero_position_us, s->cuboid_index5, 0)) {
                    stream_voice_request_us((s->unk_44 & 0x3FFF) + 0x7D0, 0);
                    s->unk_50 = 1;
                    if (help_slots_us.s[0x162E].unk_00 == 0) {
                        help_slots_us.s[0x162E].unk_00 = 1;
                    }
                }
            }
        } else {
            if (help_slots_us.s[0x162E].unk_00 == 0) {
                if (point_in_cuboid_us(hero_position_us, s->cuboid_index5, 0)) {
                    if (!(help_slots_us.s[0x13A].unk_08 & (1 << level_current_us))) {
                        help_show(0x162E, 0x13A);
                    }
                    if (help_slots_us.s[0x162E].unk_00 == 0) {
                        help_slots_us.s[0x162E].unk_00 = 1;
                    }
                }
            }
        }
        if (point_in_cuboid_us(hero_position_us, s->unk_68, 0)) {
            if (s->unk_5C == 0) {
            for (p = moby_group_table_marcadia_us[s->moby_group_index];
                 (s->moby_group_index & 0xFF) != 0xFF && moby_group_last_index_marcadia_us >= s->moby_group_index && p != 0 &&
                 (*(s16 *)&p[-1] >= 0 || p == moby_group_table_marcadia_us[s->moby_group_index]);
                 p++) {
                m = moby_array_base_marcadia_us + ((p[0] & 0x7FFF) << 8);
                if (m == 0) {
                    break;
                }
                if (point_in_cuboid_us(&m->unk_10, s->unk_6C, 0)) {
                    damage_queue_add_unpushed(m, a0, 0x10000, hero_position_us, 9999.0f);
                }
            }
            s->unk_5C = 1;
            }
        } else {
            s->unk_5C = 0;
        }
        if (point_in_cuboid_us(hero_position_us, s->unk_74, 0)) {
            if (!(help_slots_us.s[0xC9].unk_08 & (1 << level_current_us))) {
                help_show(0x105A, 0xC9);
            }
        }
        break;
    }
    switch (a0->class_byte) {
    case 0:
        if (marcadia_music_switch_us == 1) {
            music_request_track(s->track_64, -1);
            a0->class_byte = 1;
        }
        break;
    case 1:
        if (marcadia_music_switch_us != 1) {
            music_request_track(s->track_60, -1);
            a0->class_byte = 0;
        }
        break;
    }
}
/* localdecomp:end func_L04_00317198 */
