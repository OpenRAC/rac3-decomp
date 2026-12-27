#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/checkpoint_moby_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_moby.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"
#include "structs/sound.h"

/* localdecomp:start func_L02_002FEF08 */
#include "vu0.h"
extern s32 level_frame_count;
extern s32 level_current_holostar_sda;
extern s32 level_current;
extern u8 progress_flags[];
extern u8 moby_kill_counts[];
extern u8 hero_body_kind[];
extern u32 hero_state_type[];
extern s32 hero_state[];
extern u8 hero_position[];
extern struct MobySpentByUid moby_spent_by_uid_florana;
extern u8 checkpoint_saved_data_florana[];
extern u8 checkpoint_current_data_florana[];
extern struct MobySpentByUid checkpoint_current_florana;
extern struct Hero hero;
extern struct SoundSlot sound_slots_base;
extern s16 sound_stream_state[];
extern s32 current_chunk[];
extern u8 fog_red,fog_green,fog_blue;
extern f32 fog_near_distance_florana,fog_far_distance_florana,fog_near_intensity_florana,fog_far_intensity_florana;
extern s32 level_change_source_level;
extern struct CheckpointMessageMoby *checkpoint_message_moby_florana;
__asm__(".extern D_L02_001DE4C0, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L02_001DE364, 16");
__asm__(".extern D_L02_001DE365, 16");
__asm__(".extern D_L02_001DE366, 16");
__asm__(".extern D_L02_001DE368, 16");
__asm__(".extern D_L02_001DE36C, 16");
__asm__(".extern D_L02_001DE370, 16");
__asm__(".extern D_L02_001DE374, 16");
__asm__(".extern D_001D4CF0, 16");
__asm__(".extern D_L02_001DC310, 4");
extern void camera_fixed_reset(s32);
extern s32 timer_tick(s32 *);
extern s32 point_in_cuboid(void *,s32,s32);
extern s32 game_mode_in_cutscene(void);
extern void progress_flag_set(s32);
extern f32 raycast_down_height_front(void *,s32,s32,f32);
extern void checkpoint_save(void *,void *);
extern void copy_memory_aligned(void *,void *,s32);
extern void autosave_request(s32,s32);
extern void message_show(s32,s32,s32);
/* Update of a checkpoint moby: once its conditions hold and the hero is in its trigger cuboid,
   saves a checkpoint just above the ground at the moby, with its rotation. It re-arms after the
   hero leaves only if set to repeat. */
void checkpoint_moby_update(struct CheckpointMessageMoby *moby) {
    struct CheckpointMessageMobyUnk68 *pvars = moby->pvars;
    vu0_v4 spot;
    s32 i;
    s32 collected_bits;
    s32 level_index;
    s32 area_offset;
    u8 *src;
    u8 *count_byte;
    s32 entry;

    if (moby->distance < 32) {
        moby->distance = 32;
    }
    if (!level_frame_count && pvars->event != -1) {
        camera_fixed_reset(pvars->event);
    }
    if (pvars->flags & 8) {
        return;
    }
    if (!moby->initialized) {
        moby->initialized = 1;
        pvars->count = 0;
        pvars->timer = 0;
        return;
    }
    if (pvars->unk_18 != -1 && !(progress_flags[pvars->unk_18 + (level_current_holostar_sda << 4)] & 0x80)) {
        return;
    }
    if ((pvars->flags & 2) && hero_body_kind[0] != 1) {
        return;
    }
    if ((pvars->flags & 4) && hero_body_kind[0] != 3 && hero_body_kind[0] != 0) {
        return;
    }
    if ((pvars->flags & 16) && hero_state_type[0] >= 2 && hero_state_type[0] != 9) {
        return;
    }
    if ((pvars->flags & 32) && hero_state[0] == 49) {
        return;
    }
    if (pvars->state == 2 && timer_tick(&pvars->timer)) {
        pvars->state = 0;
    }
    if (!point_in_cuboid(hero_position, pvars->cuboid_index, 0) && !moby_spent_by_uid_florana.bits[moby->index]) {
        collected_bits = moby_kill_counts[(moby->index >> 1) + (level_current_holostar_sda << 10)];
        if (moby->index & 1) {
            if ((collected_bits >> 4) & 7) {
                goto check;
            }
            goto inactive;
        } else if (!(collected_bits & 7)) {
            goto inactive;
        }
    }
check:
    if (!game_mode_in_cutscene()) {
        if (!pvars->state || (pvars->repeat && !pvars->timer)) {
            pvars->state = 1;
            progress_flag_set(moby->flag);
            spot = moby->pos;
            spot.z = raycast_down_height_front(&spot, 0, 0, 0.5f);
            if (fabs_asm(moby->pos.z - spot.z) > 2.0f) {
                spot.z = moby->pos.z;
            }
            if (level_current != 24) {
                checkpoint_save(&spot, &moby->rot);
            } else {
                if (hero.body_kind == 4) {
                    return;
                }
                copy_memory_aligned(checkpoint_saved_data_florana, checkpoint_current_data_florana, 0x404);
                level_index = level_current;
                area_offset = (level_index << 4) - 2;
                src = &checkpoint_current_data_florana[0x404];
                for (i = 0; i < 0x7ff; i++, src++) {
                    entry = *src;
                    if ((u8)entry != 0 && ((u8)entry == 1 || (progress_flags[(u8)entry + area_offset] & 0x80))) {
                        (checkpoint_saved_data_florana + 0x404)[i] = entry;
                        if (i & 1) {
                            u8 *n = &moby_kill_counts[(i >> 1) + (level_index << 10)];
                            u8 v = *n;

                            if (((v >> 4) & 7) != 7) {
                                *n = v + 16;
                            }
                        } else {
                            u8 *n = &moby_kill_counts[(i >> 1) + (level_index << 10)];
                            u8 v = *n;

                            if ((v & 7) != 7) {
                                *n = v + 1;
                            }
                        }
                    }
                }
                moby_spent_by_uid_florana.active = 1;
                moby_spent_by_uid_florana.pos = spot;
                *(vu0_q *)&moby_spent_by_uid_florana.rot = *(vu0_q *)&moby->rot;
                moby_spent_by_uid_florana.unk_30 = ((CheckpointHeroRecord *)hero.body_moby)->a;
                moby_spent_by_uid_florana.unk_34 = ((CheckpointHeroRecord *)hero.body_moby)->b;
                moby_spent_by_uid_florana.body_kind = hero.body_kind;
                *(CheckpointHeroRecord **)&moby_spent_by_uid_florana.ptr = (CheckpointHeroRecord *)hero.body_moby;
                moby_spent_by_uid_florana.unk_5C = hero.unk_287A;
                moby_spent_by_uid_florana.unk_38 = sound_slots_base.reverb_depth;
                moby_spent_by_uid_florana.unk_3C = sound_slots_base.table_head[64];
                moby_spent_by_uid_florana.unk_3D = sound_slots_base.table_head[65];
                moby_spent_by_uid_florana.unk_3E = sound_slots_base.table_head[66];
                moby_spent_by_uid_florana.unk_C64 = sound_stream_state[0x24];
                moby_spent_by_uid_florana.unk_C68 = current_chunk[0];
                moby_spent_by_uid_florana.fog_red_florana = fog_red;
                moby_spent_by_uid_florana.fog_green_florana = fog_green;
                moby_spent_by_uid_florana.fog_blue_florana = fog_blue;
                moby_spent_by_uid_florana.unk_44 = fog_near_distance_florana;
                moby_spent_by_uid_florana.unk_48 = fog_far_distance_florana;
                moby_spent_by_uid_florana.unk_4C = fog_near_intensity_florana;
                moby_spent_by_uid_florana.unk_50 = fog_far_intensity_florana;
                autosave_request(0, level_change_source_level);
            }
            checkpoint_current_florana.bits[moby->index] = 0;
            moby_spent_by_uid_florana.bits[moby->index] = 0;
            count_byte = &moby_kill_counts[(moby->index >> 1) + (level_current << 10)];
            {
                s32 c = *count_byte;
                s32 v = c & 0xf8;

                if (moby->index & 1) {
                    v = c & 0x8f;
                }
                *count_byte = v;
            }
            if (pvars->message && checkpoint_message_moby_florana != moby) {
                message_show(0x25a, 90, 0);
                checkpoint_message_moby_florana = moby;
            }
            pvars->timer = 750;
        }
    } else {
inactive:
        if (pvars->state) {
            pvars->state = 2;
        }
    }
    if (!moby->state && (progress_flags[moby->flag + (level_current << 4)] & 0x80)) {
        moby->state = 1;
    }
}
/* localdecomp:end func_L02_002FEF08 */
