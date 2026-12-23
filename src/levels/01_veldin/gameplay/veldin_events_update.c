#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/01_veldin/gameplay/veldin_events_update.h"

/* localdecomp:start func_L01_003138C8 */
#include "vu0.h"

typedef struct {
    u8 p00[4];
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
    s16 h38;
    s16 h3A;
    f32 f3C;
    s32 w40;
    s32 w44;
    s32 w48;
} S17;

typedef struct {
    u8 p0[0x60];
    u16 h60;
    u8 p62[0x1C0 - 0x62];
    s32 w1C0;
} S7C10;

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
extern void moby_set_state(u8 *, s32, s32);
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
extern void moby_remove(u8 *);
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void *strip_shot_spawn(u8 *, void *, void *, f32, s32, s32);
extern s32 veldin_events_check_target_state(u8 *);
extern void moby_set_triggered(u8 *, s32);

/* Update for Veldin's scripted-events moby: queues help messages when the hero enters given
   cuboids, gives two items once their flags are set, wakes a moby group when a moby's interface
   flag is set, and repeatedly launches something (`strip_shot_spawn`) from `veldin_launch_origin` toward a
   point swept between two positions. */
void veldin_events_update(u8 *moby) {
    S17 *pvars;
    f32 launch_vector[4] __attribute__((aligned(16)));
    f32 blend;
    u8 *help_data;
    u8 *member_moby;
    u32 tt;
    unsigned long bits;
    unsigned long bits2; /* own variable: sharing `bits` moves the second lui to $v0 */
    u32 n;
    u8 *q1;
    u8 *q2;
    u16 *member;
    u32 m;
    s32 x;

    pvars = *(S17 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        pvars->h3A = 100;
        pvars->h38 = 8;
        pvars->f3C = 0.01f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (!(progress_flags[pvars->w2C + level_current * 16] & 0x80)) {
            if (game_mode_current == 0 && game_mode_in_cutscene() == 0 && camera_flythrough_finished(pvars->w34) != 0) {
                if (*(u16 *)(moby + 0x96) >= 0x2B) {
                    autosave_request(0, -1);
                    progress_flag_set(pvars->w2C);
                }
                *(u16 *)(moby + 0x96) += 1;
            }
        } else {
            *(u16 *)(moby + 0x96) += 1;
        }
        if (*(u16 *)(moby + 0x96) >= 0x65 && !(help_record_150_flags[0] & (1 << level_current))) {
            help_show(0xCEF, 0x96);
        }
        if (((S7C10 *)usage_records)->h60 == 0) {
            if (pvars->w4 != -1 && point_in_cuboid(hero_position, pvars->w4, 0) && !(help_record_32_flags[0] & (1 << level_current))) {
                help_show(0xB7D, 0x20);
            }
        }
        if (pvars->w8 != -1 && point_in_cuboid(hero_position, pvars->w8, 0) && !(help_record_30_flags[0] & (1 << level_current))) {
            help_show(0xB7B, 0x1E);
        }
        if (pvars->wC != -1 && point_in_cuboid(hero_position, pvars->wC, 0)) {
            if (hero_camera_allowed() == 0) {
                if (!(help_record_34_flags[0] & (1 << level_current))) {
                    help_show(0xB7F, 0x22);
                }
            } else {
                x = *(s32 *)(hero_position + 0x1630);
                if (x == 1 && !(help_record_319_flags[0] & (x << level_current))) {
                    help_show(0x1708, 0x13F);
                }
            }
        }
        if (pvars->w14 != -1 && point_in_cuboid(hero_position, pvars->w14, 0)) {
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
            if (*(u16 *)(help_data + 0x9D0) == 0 && *(u16 *)(help_data + 0x19E4) == 0) {
                if (hero_camera_allowed() == 0) {
                    help_queue_add(0xB7C, 0x1F);
                    if (*(u16 *)(help_data + 0x9D0) == 0) {
                        *(u16 *)(help_data + 0x9D0) = 1;
                    }
                } else {
                    help_queue_add(0xCD3, 0x7D);
                    if (*(u16 *)(help_data + 0x19E4) == 0) {
                        *(u16 *)(help_data + 0x19E4) = 1;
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
            if (pvars->w20 != -1) {
                s32 *iface = class_vtable_get(0xF6E, 0, 4);
                if (iface != 0) {
                    u32 flag_bit = ((u32 (*)(u8 *))*iface)(moby_array + (pvars->w20 << 8));
                    if (*(u32 *)(popup_seen_bits + ((flag_bit >> 2) << 2)) & (1 << (flag_bit & 0x1F))) {
                        for (member = moby_groups[pvars->w24];
                             (pvars->w24 & 0xFF) != 0xFF && moby_group_total >= pvars->w24 && member != 0 &&
                             (*(s16 *)(member - 1) >= 0 || member == moby_groups[pvars->w24]);
                             member++) {
                            member_moby = moby_array_003138C8 + ((member[0] & 0x7FFF) << 8);
                            if (member_moby == 0) {
                                break;
                            }
                            tt = member_moby[0x20];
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
        if (pvars->w28 != -1 && hero_camera_allowed() == 0) {
            if ((u32)((play_time_ticks * 5 + 2) / 6 - ((S7C10 *)usage_records)->w1C0) >= 0x5DD) {
                if (point_in_cuboid(hero_position, pvars->w28, 0)) {
                    if ((u32)((play_time_ticks * 5 + 2) / 6 - help_record_25_time[0]) >= 0xBB9 || help_record_25_time[0] == 0) {
                        help_show(0xB76, 0x19);
                    }
                }
            }
        }
        if (challenge_mode_active()) {
            m = 1 << level_current;
            q1 = help_slots;
            if (!(*(u32 *)(q1 + 0x61DC) & m)) {
                if (pvars->w30 != -1) {
                    u8 *watched_moby = moby_array + (pvars->w30 << 8);
                    if (watched_moby == 0 || watched_moby[0x20] == 0xFE || watched_moby[0x20] == 0xFD) {
                        q2 = help_slots;
                        if (!(*(u32 *)(q2 + 0x20) & (1 << level_current))) {
                            help_show(0x827, 2);
                        }
                    }
                }
            }
        }
        if (pvars->w48 == 0 && point_in_cuboid(hero_position, pvars->w40, 0)) {
            pvars->w48 = 1;
        } else if (pvars->w48 == 1 && point_in_cuboid(hero_position, pvars->w44, 0)) {
            pvars->w48 = 2;
        }
        if ((pvars->h3A >= 0x3C && pvars->w48 == 1 && !timer_tick_short(&pvars->h3A)) || (pvars->w48 == 2 && !timer_tick_short(&pvars->h3A))) {
            if (timer_tick_short(&pvars->h38)) {
                blend = (f32)pvars->h3A * pvars->f3C;
                launch_vector[0] = cosine_ease(radar_marker_color_tyhrranosis, radar_marker_position_tyhrranosis, blend);
                launch_vector[1] = cosine_ease(veldin_launch_target_from_y, veldin_launch_target_to_y, blend);
                launch_vector[2] = cosine_ease(veldin_launch_target_from_z, veldin_launch_target_to_z, blend);
                launch_vector[3] = 0.0f;
                vec_sub_ba(launch_vector, launch_vector, veldin_launch_origin);
                vec_set_length(launch_vector, launch_vector, 0.64000005f);
                strip_shot_spawn(moby, veldin_launch_origin, launch_vector, 1.0f, 0xF01038FF, 0xF0002080);
                pvars->h38 = 8;
            }
        }
        if (veldin_events_check_target_state(moby_array_003138C8 + (pvars->w1C << 8))) {
            moby_set_triggered(moby, 1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003138C8 */
