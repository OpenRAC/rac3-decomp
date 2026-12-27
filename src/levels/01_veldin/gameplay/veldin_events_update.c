#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/01_veldin/gameplay/veldin_events_update.h"
#include "pvars/veldin.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/veldin_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_003138C8 */
#include "vu0.h"


extern u8 progress_flags[];
extern s32 game_mode_current;
extern u8 hero_position[];
extern u8 usage_records[];
extern u8 help_slots[];
extern u32 help_record_32_flags[];
extern u32 help_record_30_flags[];
extern u32 help_record_34_flags[];
extern u32 help_record_25_time[];
extern u32 help_record_150_flags[];
extern u32 help_record_319_flags[];
extern u32 help_record_64_flags[];
extern u16 help_record_150_count[];
extern u8 story_flags[];
extern u32 D_00142C04[];
extern u8 D_00142C04_b[];
extern u8 popup_seen_bits[];
extern u16 *moby_groups[];
extern u8 *moby_array_003138C8;
extern u8 *moby_array;
extern s32 level_current;
extern s32 play_time_ticks;
extern s32 moby_group_total;
extern u8 D_001DC740_sda;
extern f32 radar_marker_color_tyhrranosis;
extern f32 radar_marker_position_tyhrranosis;
extern u8 veldin_launch_origin[8];
extern f32 veldin_launch_target_from_y;
extern f32 veldin_launch_target_from_z;
extern f32 veldin_launch_target_to_y;
extern f32 veldin_launch_target_to_z;
__asm__(".extern D_L01_001E001C_003138C8, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L01_001D6694_003138C8, 16");
__asm__(".extern D_001E001C_sda, 4");
__asm__(".extern D_001D4C38_sda, 4");
__asm__(".extern D_001E0058_sda, 4");
__asm__(".extern D_001DC740_sda, 1");
__asm__(".extern D_001DC720_sda, 4");
__asm__(".extern D_001DC730_sda, 4");
__asm__(".extern D_001DC710, 8");
__asm__(".extern D_L01_001DC724, 16");
__asm__(".extern D_L01_001DC728, 16");
__asm__(".extern D_L01_001DC734, 16");
__asm__(".extern D_L01_001DC738, 16");
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 camera_flythrough_finished(s32);
extern void autosave_request(s32, s32);
extern void progress_flag_set(s32);
extern void help_show(s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern void objectives_refresh_all(void);
extern s32 challenge_mode_active(void);
extern void item_give(s32);
extern void hero_item_request(s32);
extern void help_queue_add(s32, s32);
extern s32 *class_vtable_get(s32, s32, s32);
extern void moby_remove(struct Moby *);
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void *strip_shot_spawn(struct Moby *, void *, void *, f32, s32, s32);
extern s32 veldin_events_check_target_state(u8 *);
extern void moby_set_triggered(struct Moby *, s32);

/* Update for Veldin's scripted-events moby: queues help messages when the hero enters given
   cuboids, gives two items once their flags are set, wakes a moby group when a moby's interface
   flag is set, and repeatedly launches something (`strip_shot_spawn`) from `veldin_launch_origin` toward a
   point swept between two positions. */
void veldin_events_update(struct Moby *moby) {
    struct VeldinEventsVars *pvars;
    f32 launch_vector[4] __attribute__((aligned(16)));
    f32 blend;
    struct VeldinEventsHelpData *help_data;
    struct Moby *member_moby;
    u32 tt;
    unsigned long bits;
    unsigned long bits2; /* own variable: sharing `bits` moves the second lui to $v0 */
    u32 n;
    struct HelpSlot *q1;
    struct HelpSlot *q2;
    u16 *member;
    u32 m;
    s32 x;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        pvars->timer_3A = 100;
        pvars->timer_38 = 8;
        pvars->unk_3C = 0.01f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (!(progress_flags[pvars->flag + level_current * 16] & 0x80)) {
            if (game_mode_current == 0 && game_mode_in_cutscene() == 0 && camera_flythrough_finished(pvars->record_index) != 0) {
                if (moby->state_time >= 0x2B) {
                    autosave_request(0, -1);
                    progress_flag_set(pvars->flag);
                }
                moby->state_time += 1;
            }
        } else {
            moby->state_time += 1;
        }
        if (moby->state_time >= 0x65 && !(help_record_150_flags[0] & (1 << level_current))) {
            help_show(0xCEF, 0x96);
        }
        if (((S7C10 *)usage_records)->unk_60 == 0) {
            if (pvars->cuboid_index != -1 && point_in_cuboid(hero_position, pvars->cuboid_index, 0) && !(help_record_32_flags[0] & (1 << level_current))) {
                help_show(0xB7D, 0x20);
            }
        }
        if (pvars->cuboid_index2 != -1 && point_in_cuboid(hero_position, pvars->cuboid_index2, 0) && !(help_record_30_flags[0] & (1 << level_current))) {
            help_show(0xB7B, 0x1E);
        }
        if (pvars->cuboid_index3 != -1 && point_in_cuboid(hero_position, pvars->cuboid_index3, 0)) {
            if (hero_camera_allowed() == 0) {
                if (!(help_record_34_flags[0] & (1 << level_current))) {
                    help_show(0xB7F, 0x22);
                }
            } else {
                x = ((struct HeroPosition *)hero_position)->unk_1630;
                if (x == 1 && !(help_record_319_flags[0] & (x << level_current))) {
                    help_show(0x1708, 0x13F);
                }
            }
        }
        if (pvars->cuboid_index4 != -1 && point_in_cuboid(hero_position, pvars->cuboid_index4, 0)) {
            story_flags[3] = 1;
            objectives_refresh_all();
        }
        if (story_flags[0] == 0) {
            if (game_mode_in_cutscene()) {
                help_record_150_count[0] = 0xFFFF;
            }
            bits = D_00142C04[0];
            bits = (bits >> 6) & 1;
            if (bits && game_mode_in_cutscene() == 0) {
                if (challenge_mode_active() == 0) {
                    item_give(0x27);
                    hero_item_request(0x27);
                }
                story_flags[0] = 1;
                objectives_refresh_all();
            }
        } else {
            n = 0x8000;
            help_data = help_slots + n;
            if (help_data->unk_9D0 == 0 && help_data->unk_19E4 == 0) {
                if (hero_camera_allowed() == 0) {
                    help_queue_add(0xB7C, 0x1F);
                    if (help_data->unk_9D0 == 0) {
                        help_data->unk_9D0 = 1;
                    }
                } else {
                    help_queue_add(0xCD3, 0x7D);
                    if (help_data->unk_19E4 == 0) {
                        help_data->unk_19E4 = 1;
                    }
                }
            }
        }
        if (story_flags[1] == 0) {
            bits2 = D_00142C04_b[0];
            bits2 = (bits2 >> 7) & 1;
            if (bits2 && game_mode_in_cutscene() == 0) {
                if (challenge_mode_active() == 0) {
                    item_give(0x77);
                    hero_item_request(0x77);
                }
                story_flags[1] = 1;
                objectives_refresh_all();
            }
        } else if (!(help_record_64_flags[0] & (1 << level_current))) {
            help_show(0xB9D, 0x40);
        }
        if (D_001DC740_sda == 0) {
            if (pvars->moby_index2 != -1) {
                s32 *iface = class_vtable_get(0xF6E, 0, 4);
                if (iface != 0) {
                    u32 flag_bit = ((u32 (*)(u8 *))*iface)(moby_array + (pvars->moby_index2 << 8));
                    if (((u32 *)popup_seen_bits)[flag_bit >> 2] & (1 << (flag_bit & 0x1F))) {
                        for (member = moby_groups[pvars->moby_group_index];
                             (pvars->moby_group_index & 0xFF) != 0xFF && moby_group_total >= pvars->moby_group_index && member != 0 &&
                             (*(s16 *)&member[-1] >= 0 || member == moby_groups[pvars->moby_group_index]);
                             member++) {
                            member_moby = moby_array_003138C8 + ((member[0] & 0x7FFF) << 8);
                            if (member_moby == 0) {
                                break;
                            }
                            tt = member_moby->state;
                            if (tt != 0xFE) {
                                if (tt != 0xFD) {
                                    moby_remove(member_moby);
                                }
                            }
                        }
                        D_001DC740_sda = 1;
                    }
                }
            }
        }
        if (pvars->cuboid_index5 != -1 && hero_camera_allowed() == 0) {
            if ((u32)((play_time_ticks * 5 + 2) / 6 - ((S7C10 *)usage_records)->unk_1C0) >= 0x5DD) {
                if (point_in_cuboid(hero_position, pvars->cuboid_index5, 0)) {
                    if ((u32)((play_time_ticks * 5 + 2) / 6 - help_record_25_time[0]) >= 0xBB9 || help_record_25_time[0] == 0) {
                        help_show(0xB76, 0x19);
                    }
                }
            }
        }
        if (challenge_mode_active()) {
            m = 1 << level_current;
            q1 = help_slots;
            if (!(q1->unk_61DC & m)) {
                if (pvars->moby_index3 != -1) {
                    struct Moby *watched_moby = moby_array + (pvars->moby_index3 << 8);
                    if (watched_moby == 0 || watched_moby->state == 0xFE || watched_moby->state == 0xFD) {
                        q2 = help_slots;
                        if (!(q2->unk_20 & (1 << level_current))) {
                            help_show(0x827, 2);
                        }
                    }
                }
            }
        }
        if (pvars->unk_48 == 0 && point_in_cuboid(hero_position, pvars->unk_40, 0)) {
            pvars->unk_48 = 1;
        } else if (pvars->unk_48 == 1 && point_in_cuboid(hero_position, pvars->unk_44, 0)) {
            pvars->unk_48 = 2;
        }
        if ((pvars->timer_3A >= 0x3C && pvars->unk_48 == 1 && !timer_tick_short(&pvars->timer_3A)) || (pvars->unk_48 == 2 && !timer_tick_short(&pvars->timer_3A))) {
            if (timer_tick_short(&pvars->timer_38)) {
                blend = (f32)pvars->timer_3A * pvars->unk_3C;
                launch_vector[0] = cosine_ease(radar_marker_color_tyhrranosis, radar_marker_position_tyhrranosis, blend);
                launch_vector[1] = cosine_ease(veldin_launch_target_from_y, veldin_launch_target_to_y, blend);
                launch_vector[2] = cosine_ease(veldin_launch_target_from_z, veldin_launch_target_to_z, blend);
                launch_vector[3] = 0.0f;
                vec_sub_ba(launch_vector, launch_vector, veldin_launch_origin);
                vec_set_length(launch_vector, launch_vector, 0.64000005f);
                strip_shot_spawn(moby, veldin_launch_origin, launch_vector, 1.0f, 0xF01038FF, 0xF0002080);
                pvars->timer_38 = 8;
            }
        }
        if (veldin_events_check_target_state(moby_array_003138C8 + (pvars->moby_index << 8))) {
            moby_set_triggered(moby, 1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003138C8 */
