#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_moby.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"
#include "structs/sound.h"

/* NTSC-U version of `checkpoint_moby_update`: timer 900 (30 s at 30 fps) for 750. */
/* localdecomp:start func_L02_002FED60 */
#include "vu0.h"
extern s32 level_frame_count_florana_us;
extern s32 D_001D545C_sda;
extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 moby_kill_counts_us[];
extern u8 hero_body_kind_us[];
extern u32 hero_state_type_us[];
extern s32 hero_state_us[];
extern u8 hero_position_us[];
extern struct MobySpentByUid moby_spent_by_uid_florana_us;
extern u8 checkpoint_saved_data_florana_us[];
extern u8 checkpoint_current_data_florana_us[];
extern struct MobySpentByUid checkpoint_current_florana_us;
extern struct Hero hero_us;
extern struct SoundSlot sound_slots_base_us;
extern s16 sound_stream_state_us[];
extern s32 current_chunk_florana_us[];
extern u8 fog_red_florana_us,fog_green_florana_us,fog_blue_florana_us;
extern f32 fog_near_distance_florana_us,fog_far_distance_florana_us,fog_near_intensity_florana_us,fog_far_intensity_florana_us;
extern s32 level_change_source_level_us;
extern struct CheckpointMessageMoby *checkpoint_message_moby_florana_us;
__asm__(".extern D_L02_001DE540, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L02_001DE3E4, 16");
__asm__(".extern D_L02_001DE3E5, 16");
__asm__(".extern D_L02_001DE3E6, 16");
__asm__(".extern D_L02_001DE3E8, 16");
__asm__(".extern D_L02_001DE3EC, 16");
__asm__(".extern D_L02_001DE3F0, 16");
__asm__(".extern D_L02_001DE3F4, 16");
__asm__(".extern D_001D4CF0, 16");
__asm__(".extern D_L02_001DC350, 4");
extern void camera_fixed_reset(s32);
extern s32 timer_tick_us(s32 *);
extern s32 point_in_cuboid_us(void *,s32,s32);
extern s32 game_mode_in_cutscene(void);
extern void progress_flag_set(s32);
extern f32 raycast_down_height_us(void *,s32,s32,f32);
extern void checkpoint_save(void *,void *);
extern void copy_memory_aligned_us(void *,void *,s32);
extern void autosave_request_us(s32,s32);
extern void message_show(s32,s32,s32);
/* Update of a checkpoint moby: once its conditions hold and the hero is in its trigger cuboid,
   saves a checkpoint just above the ground at the moby, with its rotation. It re-arms after the
   hero leaves only if set to repeat. */
void checkpoint_moby_update_us(struct CheckpointMessageMoby *m) {
    struct CheckpointMessageMobyUnk68 *p = m->pvars;
    vu0_v4 pos;
    s32 i;
    s32 b;
    s32 level;
    s32 off;
    u8 *src;
    u8 *q;
    s32 entry;

    if (m->distance < 32) {
        m->distance = 32;
    }
    if (!level_frame_count_florana_us && p->event != -1) {
        camera_fixed_reset(p->event);
    }
    if (p->flags & 8) {
        return;
    }
    if (!m->initialized) {
        m->initialized = 1;
        p->count = 0;
        p->timer = 0;
        return;
    }
    if (p->unk_18 != -1 && !(progress_flags_us[p->unk_18 + (D_001D545C_sda << 4)] & 0x80)) {
        return;
    }
    if ((p->flags & 2) && hero_body_kind_us[0] != 1) {
        return;
    }
    if ((p->flags & 4) && hero_body_kind_us[0] != 3 && hero_body_kind_us[0] != 0) {
        return;
    }
    if ((p->flags & 16) && hero_state_type_us[0] >= 2 && hero_state_type_us[0] != 9) {
        return;
    }
    if ((p->flags & 32) && hero_state_us[0] == 49) {
        return;
    }
    if (p->state == 2 && timer_tick_us(&p->timer)) {
        p->state = 0;
    }
    if (!point_in_cuboid_us(hero_position_us, p->cuboid_index, 0) && !moby_spent_by_uid_florana_us.bits[m->index]) {
        b = moby_kill_counts_us[(m->index >> 1) + (D_001D545C_sda << 10)];
        if (m->index & 1) {
            if ((b >> 4) & 7) {
                goto check;
            }
            goto inactive;
        } else if (!(b & 7)) {
            goto inactive;
        }
    }
check:
    if (!game_mode_in_cutscene()) {
        if (!p->state || (p->repeat && !p->timer)) {
            p->state = 1;
            progress_flag_set(m->flag);
            pos = m->pos;
            pos.z = raycast_down_height_us(&pos, 0, 0, 0.5f);
            if (fabs_asm(m->pos.z - pos.z) > 2.0f) {
                pos.z = m->pos.z;
            }
            if (level_current_us != 24) {
                checkpoint_save(&pos, &m->rot);
            } else {
                if (hero_us.body_kind == 4) {
                    return;
                }
                copy_memory_aligned_us(checkpoint_saved_data_florana_us, checkpoint_current_data_florana_us, 0x404);
                level = level_current_us;
                off = (level << 4) - 2;
                src = &checkpoint_current_data_florana_us[0x404];
                for (i = 0; i < 0x7ff; i++, src++) {
                    entry = *src;
                    if ((u8)entry != 0 && ((u8)entry == 1 || (progress_flags_us[(u8)entry + off] & 0x80))) {
                        (checkpoint_saved_data_florana_us + 0x404)[i] = entry;
                        if (i & 1) {
                            u8 *n = &moby_kill_counts_us[(i >> 1) + (level << 10)];
                            u8 v = *n;

                            if (((v >> 4) & 7) != 7) {
                                *n = v + 16;
                            }
                        } else {
                            u8 *n = &moby_kill_counts_us[(i >> 1) + (level << 10)];
                            u8 v = *n;

                            if ((v & 7) != 7) {
                                *n = v + 1;
                            }
                        }
                    }
                }
                moby_spent_by_uid_florana_us.active = 1;
                moby_spent_by_uid_florana_us.pos = pos;
                *(vu0_q *)&moby_spent_by_uid_florana_us.rot = *(vu0_q *)&m->rot;
                moby_spent_by_uid_florana_us.unk_30 = ((CheckpointHeroRecord *)hero_us.body_moby)->a;
                moby_spent_by_uid_florana_us.unk_34 = ((CheckpointHeroRecord *)hero_us.body_moby)->b;
                moby_spent_by_uid_florana_us.body_kind = hero_us.body_kind;
                *(CheckpointHeroRecord **)&moby_spent_by_uid_florana_us.ptr = (CheckpointHeroRecord *)hero_us.body_moby;
                moby_spent_by_uid_florana_us.unk_5C = hero_us.unk_287A;
                moby_spent_by_uid_florana_us.unk_38 = sound_slots_base_us.reverb_depth;
                moby_spent_by_uid_florana_us.unk_3C = sound_slots_base_us.table_head[64];
                moby_spent_by_uid_florana_us.unk_3D = sound_slots_base_us.table_head[65];
                moby_spent_by_uid_florana_us.unk_3E = sound_slots_base_us.table_head[66];
                moby_spent_by_uid_florana_us.unk_C64 = sound_stream_state_us[0x24];
                moby_spent_by_uid_florana_us.unk_C68 = current_chunk_florana_us[0];
                moby_spent_by_uid_florana_us.fog_red_florana = fog_red_florana_us;
                moby_spent_by_uid_florana_us.fog_green_florana = fog_green_florana_us;
                moby_spent_by_uid_florana_us.fog_blue_florana = fog_blue_florana_us;
                moby_spent_by_uid_florana_us.unk_44 = fog_near_distance_florana_us;
                moby_spent_by_uid_florana_us.unk_48 = fog_far_distance_florana_us;
                moby_spent_by_uid_florana_us.unk_4C = fog_near_intensity_florana_us;
                moby_spent_by_uid_florana_us.unk_50 = fog_far_intensity_florana_us;
                autosave_request_us(0, level_change_source_level_us);
            }
            checkpoint_current_florana_us.bits[m->index] = 0;
            moby_spent_by_uid_florana_us.bits[m->index] = 0;
            q = &moby_kill_counts_us[(m->index >> 1) + (level_current_us << 10)];
            {
                s32 c = *q;
                s32 v = c & 0xf8;

                if (m->index & 1) {
                    v = c & 0x8f;
                }
                *q = v;
            }
            if (p->message && checkpoint_message_moby_florana_us != m) {
                message_show(0x25a, 90, 0);
                checkpoint_message_moby_florana_us = m;
            }
            p->timer = 900;
        }
    } else {
inactive:
        if (p->state) {
            p->state = 2;
        }
    }
    if (!m->state && (progress_flags_us[m->flag + (level_current_us << 4)] & 0x80)) {
        m->state = 1;
    }
}
/* localdecomp:end func_L02_002FED60 */
