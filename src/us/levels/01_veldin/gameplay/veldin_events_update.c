#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/veldin.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/veldin_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_003135C0 */
struct HelpSlotsAsia { /* 0x10000 into help_slots */ u8 pad_0[0x7F34]; u16 unk_7F34; };
#include "vu0.h"


extern u8 progress_flags_us[];
extern s32 D_L01_001D6694_003135C0;
extern u8 hero_position_us[];
extern u8 usage_records_us[];
extern u8 help_slots_us[];
extern u32 help_record_32_flags_us[];
extern u32 help_record_30_flags_us[];
extern u32 help_record_34_flags_us[];
extern u32 help_record_25_time_us[];
extern u32 help_record_150_flags_us[];
extern u32 help_record_319_flags_us[];
extern u32 help_record_64_flags_us[];
extern u16 help_record_150_count_us[];
extern u8 D_001426E0_003135C0[];
extern u32 D_00142C04[];
extern u8 D_00142C04_b[];
extern u8 popup_seen_bits_us[];
extern u16 *D_L01_0021DEA0_003135C0[];
extern u8 *D_L01_001E009C_003135C0;
extern u8 *D_001E009C_sda_003135C0;
extern s32 level_current_us;
extern s32 D_001D4C38_sda_003135C0;
extern s32 D_001E00D8_sda;
extern u8 D_001DC780_sda;
extern f32 D_001DC760_sda;
extern f32 D_001DC770_sda;
extern u8 D_L01_001DC750_003135C0[8];
extern f32 veldin_launch_target_from_y_us;
extern f32 D_L01_001DC768_003135C0;
extern f32 veldin_launch_target_to_y_us;
extern f32 D_L01_001DC778_003135C0;
__asm__(".extern D_L01_001E009C_003135C0, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L01_001D6694_003135C0, 16");
__asm__(".extern D_001E009C_sda_003135C0, 4");
__asm__(".extern D_001E00D8_sda, 4");
__asm__(".extern D_001DC780_sda, 1");
__asm__(".extern D_001DC760_sda, 4");
__asm__(".extern D_001DC770_sda, 4");
__asm__(".extern D_L01_001DC750_003135C0, 8");
__asm__(".extern D_L01_001DC764, 16");
__asm__(".extern D_L01_001DC768_003135C0, 16");
__asm__(".extern D_L01_001DC774, 16");
__asm__(".extern D_L01_001DC778_003135C0, 16");
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 camera_flythrough_finished(s32);
extern void autosave_request_us(s32, s32);
extern void progress_flag_set(s32);
extern void help_show(s32, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern void objectives_refresh_all_us(void);
extern s32 challenge_mode_active(void);
extern void item_give(s32);
extern void hero_item_request(s32);
extern void help_queue_add(s32, s32);
extern s32 *class_vtable_get(s32, s32, s32);
extern void moby_remove_us(u8 *);
extern s32 timer_tick_short_us(void *);
extern f32 cosine_ease_us(f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void *strip_shot_spawn_us(struct Moby *, void *, void *, f32, s32, s32);
extern s32 veldin_events_check_target_state(u8 *);
extern void moby_set_triggered(struct Moby *, s32);

/* Update for Veldin's scripted-events moby: queues help messages when the hero enters given
   cuboids, gives two items once their flags are set, wakes a moby group when a moby's interface
   flag is set, and repeatedly launches something (`strip_shot_spawn`) from `veldin_launch_origin`
   toward a point swept between two positions. */
void veldin_events_update_us(struct Moby *a0) {
    struct VeldinEventsVars *s;
    f32 v[4] __attribute__((aligned(16)));
    f32 t;
    struct VeldinEventsHelpData *e;
    u8 *ent;
    unsigned long bits;
    unsigned long bits2; /* own variable: sharing `bits` moves the second lui to $v0 */
    u32 n;
    struct HelpSlot *q1;
    struct HelpSlot *q2;
    u16 *p;

    s = a0->pvar;
    switch (a0->state) {
    case 0:
        a0->update_dist = 0xFF;
        s->timer_3A = 120;
        s->timer_38 = 10;
        s->unk_3C = 0.008333334f;
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (!(progress_flags_us[s->flag + level_current_us * 16] & 0x80)) {
            if (D_L01_001D6694_003135C0 == 0 && game_mode_in_cutscene() == 0 && camera_flythrough_finished(s->record_index) != 0) {
                if (a0->state_time >= 0x33) {
                    autosave_request_us(0, -1);
                    progress_flag_set(s->flag);
                }
                a0->state_time += 1;
            }
        } else {
            a0->state_time += 1;
        }
        if (a0->state_time >= 0x79 && !(help_record_150_flags_us[0] & (1 << level_current_us))) {
            help_show(0xCEF, 0x96);
        }
        if (((S7C10 *)usage_records_us)->unk_60 == 0) {
            if (s->cuboid_index != -1 && point_in_cuboid_us(hero_position_us, s->cuboid_index, 0) && !(help_record_32_flags_us[0] & (1 << level_current_us))) {
                help_show(0xB7D, 0x20);
            }
        }
        if (s->cuboid_index2 != -1 && point_in_cuboid_us(hero_position_us, s->cuboid_index2, 0) && !(help_record_30_flags_us[0] & (1 << level_current_us))) {
            help_show(0xB7B, 0x1E);
        }
        if (s->cuboid_index3 != -1 && point_in_cuboid_us(hero_position_us, s->cuboid_index3, 0)) {
            if (hero_camera_allowed() == 0) {
                if (!(help_record_34_flags_us[0] & (1 << level_current_us))) {
                    help_show(0xB7F, 0x22);
                }
            } else {
                if ((((struct HeroPosition *)hero_position_us)->unk_1630) == 1 && !(help_record_319_flags_us[0] & ((((struct HeroPosition *)hero_position_us)->unk_1630) << level_current_us))) {
                    help_show(0x1708, 0x13F);
                }
            }
        }
        if (s->cuboid_index4 != -1 && point_in_cuboid_us(hero_position_us, s->cuboid_index4, 0)) {
            D_001426E0_003135C0[3] = 1;
            objectives_refresh_all_us();
        }
        if (D_001426E0_003135C0[0] == 0) {
            if (game_mode_in_cutscene()) {
                help_record_150_count_us[0] = 0xFFFF;
            }
            bits = D_00142C04[0];
            bits = (bits >> 6) & 1;
            if (bits && game_mode_in_cutscene() == 0) {
                if (challenge_mode_active() == 0) {
                    item_give(0x27);
                    hero_item_request(0x27);
                }
                D_001426E0_003135C0[0] = 1;
                objectives_refresh_all_us();
            }
        } else {
            n = 0x8000;
            e = help_slots_us + n;
            if (e->unk_9D0 == 0 && e->unk_19E4 == 0) {
                if (hero_camera_allowed() == 0) {
                    help_queue_add(0xB7C, 0x1F);
                    if (e->unk_9D0 == 0) {
                        e->unk_9D0 = 1;
                    }
                } else {
                    help_queue_add(0xCD3, 0x7D);
                    if (e->unk_19E4 == 0) {
                        e->unk_19E4 = 1;
                    }
                }
            }
#ifdef VERSION_ASIA
            else {
                struct HelpSlotsAsia *late = (struct HelpSlotsAsia *)(help_slots_us + 0x10000);

                if (late->unk_7F34 == 0) {
                    help_queue_add(0x1FEF, 0x164);
                    if (late->unk_7F34 == 0) {
                        late->unk_7F34 = 1;
                    }
                }
            }
#endif
        }
        if (D_001426E0_003135C0[1] == 0) {
            bits2 = D_00142C04_b[0];
            bits2 = (bits2 >> 7) & 1;
            if (bits2 && game_mode_in_cutscene() == 0) {
                if (challenge_mode_active() == 0) {
                    item_give(0x77);
                    hero_item_request(0x77);
                }
                D_001426E0_003135C0[1] = 1;
                objectives_refresh_all_us();
            }
        } else if (!(help_record_64_flags_us[0] & (1 << level_current_us))) {
            help_show(0xB9D, 0x40);
        }
        if (D_001DC780_sda == 0) {
            if (s->moby_index2 != -1) {
                s32 *r = class_vtable_get(0xF6E, 0, 4);
                if (r != 0) {
                    u32 id = ((u32 (*)(u8 *))*r)(D_001E009C_sda_003135C0 + (s->moby_index2 << 8));
                    if (((u32 *)popup_seen_bits_us)[id >> 2] & (1 << (id & 0x1F))) {
                        for (p = D_L01_0021DEA0_003135C0[s->moby_group_index];
                             (s->moby_group_index & 0xFF) != 0xFF && D_001E00D8_sda >= s->moby_group_index && p != 0 &&
                             (*(s16 *)&p[-1] >= 0 || p == D_L01_0021DEA0_003135C0[s->moby_group_index]);
                             p++) {
                            ent = D_L01_001E009C_003135C0 + ((p[0] & 0x7FFF) << 8);
                            if (ent == 0) {
                                break;
                            }
                            if ((ent[0x20]) != 0xFE) {
                                if ((ent[0x20]) != 0xFD) {
                                    moby_remove_us(ent);
                                }
                            }
                        }
                        D_001DC780_sda = 1;
                    }
                }
            }
        }
        if (s->cuboid_index5 != -1 && hero_camera_allowed() == 0) {
            if ((u32)(D_001D4C38_sda_003135C0 - ((S7C10 *)usage_records_us)->unk_1C0) >= 0x709) {
                if (point_in_cuboid_us(hero_position_us, s->cuboid_index5, 0)) {
                    if ((u32)(D_001D4C38_sda_003135C0 - help_record_25_time_us[0]) >= 0xE11 || help_record_25_time_us[0] == 0) {
                        help_show(0xB76, 0x19);
                    }
                }
            }
        }
        if (challenge_mode_active()) {
            q1 = help_slots_us;
            if (!(q1->unk_61DC & (1 << level_current_us))) {
                if (s->moby_index3 != -1) {
                    u8 *o = D_001E009C_sda_003135C0 + (s->moby_index3 << 8);
                    if (o == 0 || o[0x20] == 0xFE || o[0x20] == 0xFD) {
                        q2 = help_slots_us;
                        if (!(q2->unk_20 & (1 << level_current_us))) {
                            help_show(0x827, 2);
                        }
                    }
                }
            }
        }
        if (s->unk_48 == 0 && point_in_cuboid_us(hero_position_us, s->unk_40, 0)) {
            s->unk_48 = 1;
        } else if (s->unk_48 == 1 && point_in_cuboid_us(hero_position_us, s->unk_44, 0)) {
            s->unk_48 = 2;
        }
        if ((s->timer_3A >= 0x3C && s->unk_48 == 1 && !timer_tick_short_us(&s->timer_3A)) || (s->unk_48 == 2 && !timer_tick_short_us(&s->timer_3A))) {
            if (timer_tick_short_us(&s->timer_38)) {
                t = (f32)s->timer_3A * s->unk_3C;
                v[0] = cosine_ease_us(D_001DC760_sda, D_001DC770_sda, t);
                v[1] = cosine_ease_us(veldin_launch_target_from_y_us, veldin_launch_target_to_y_us, t);
                v[2] = cosine_ease_us(D_L01_001DC768_003135C0, D_L01_001DC778_003135C0, t);
                v[3] = 0.0f;
                vec_sub_ba(v, v, D_L01_001DC750_003135C0);
                vec_set_length_us(v, v, 0.53333336f);
                strip_shot_spawn_us(a0, D_L01_001DC750_003135C0, v, 1.0f, 0xF01038FF, 0xF0002080);
                s->timer_38 = 10;
            }
        }
        if (veldin_events_check_target_state(D_L01_001E009C_003135C0 + (s->moby_index << 8))) {
            moby_set_triggered(a0, 1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003135C0 */
