#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"

/* NTSC-U version of `rising_block_update`: frame count 0x79 (120 frames at 30 fps) for 0x65. */
/* localdecomp:start func_L13_003B1A80 */
#include "vu0.h"

extern u8 progress_flags_us[];
extern u8 sound_slots_base_us[];
extern u8 hero_position_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
extern u8 *moby_array_base_holostar_us;
__asm__(".extern D_L13_001DF61C, 4");
extern f32 rising_block_rise_height_holostar_us;
__asm__(".extern D_L13_001DE8E8, 4");
extern f32 rising_block_accel_holostar_us;
__asm__(".extern D_L13_001DE8EC, 4");
extern f32 rising_block_max_speed_holostar_us;
__asm__(".extern D_L13_001DE8F0, 4");
extern s32 moby_is_triggered(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void sound_stop_us(s32);
extern void moby_set_triggered(struct Moby *, s32);
extern s32 moby_group_count(s32, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);

/* Update of something that rises out of the ground, set off by the hero coming close, a moby
   group being cleared or a signal, and that may sink again once the hero is far. */
void rising_block_update_us(struct Moby *obj) {
    struct RisingBlockVars *p;
    struct SoundSlot *ent;
    s32 id;
    s32 id2;
    s32 id3;
    s32 id4;
    f32 f;

    p = obj->pvar;
    if (obj->state != 0 && p->unk_14 != 0) {
        if (moby_is_triggered(obj) == 0) {
            return;
        }
    }
    if (p->unk_18 != 0) {
        if (level_current_us == 0x16) {
            if ((progress_flags_us[obj->mission + 0x160] & 0x80) != 0) {
                p->moby_index = -1;
                p->moby_index2 = -1;
            }
        }
    }
    if (p->moby_index != -1) {
        if (moby_is_triggered(moby_array_base_holostar_us + (p->moby_index << 8)) == 0) {
            return;
        }
    }
    if (p->moby_index2 != -1) {
        if (moby_is_triggered(moby_array_base_holostar_us + (p->moby_index2 << 8)) == 0) {
            return;
        }
    }
    switch (obj->state) {
    case 0:
        p->unk_04 = p->unk_04 * p->unk_04;
        p->vel = 0;
        p->sound = -1;
        obj->position.z = raycast_down_height_us(&obj->position, 0, 0, 0.5f);
        p->position = obj->position;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_state_entered(obj) != 0) {
            id = p->sound;
            if (id != -1) {
                ent = (struct SoundSlot *)(sound_slots_base_us + (id << 7));
                if (ent->owner == obj && ent->state != 0) {
                    sound_stop_us(id);
                }
            }
            p->sound = -1;
            if (p->unk_14 == 0) {
                moby_set_triggered(obj, 0);
            }
        }
        if (p->group >= 0) {
            if (moby_group_count(p->group, -1, 0) == 0) {
                p->group = -1;
                moby_set_state(obj, 4, -1);
            }
        } else if (p->unk_14 != 0) {
            if (moby_is_triggered(obj) != 0) {
                moby_set_state(obj, 4, -1);
            }
        } else if (dist2_xy(&obj->position, hero_position_us) < p->unk_04) {
            moby_set_state(obj, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(obj) != 0) {
            id3 = p->sound;
            if (id3 != -1) {
                ent = (struct SoundSlot *)(sound_slots_base_us + (id3 << 7));
                if (ent->owner == obj && ent->state != 0) {
                    sound_stop_us(id3);
                }
            }
            p->sound = -1;
            if (p->unk_14 == 0) {
                moby_set_triggered(obj, 1);
            }
        }
        if (p->unk_08 == 0) {
            obj->mode_flags |= 2;
        } else if (obj->state_time >= 0x79) {
            if (p->unk_04 < dist2_xy(&obj->position, hero_position_us)) {
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            id2 = p->sound;
            if (id2 == -1 || (ent = (struct SoundSlot *)(sound_slots_base_us + (id2 << 7)))->owner != obj || ent->state == 0) {
                p->sound = moby_play_sound_us(0, 4, obj);
            }
        }
        {
            f32 r = rising_block_accel_holostar_us;
            approach_eased_us(&obj->position.z, &p->vel, p->position.z, r, rising_block_accel_holostar_us, rising_block_max_speed_holostar_us);
        }
        if (fabs_asm(obj->position.z - p->position.z) < 0.001f) {
            moby_set_state(obj, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(obj) != 0) {
            id4 = p->sound;
            if (id4 == -1 || (ent = (struct SoundSlot *)(sound_slots_base_us + (id4 << 7)))->owner != obj || ent->state == 0) {
                p->sound = moby_play_sound_us(0, 4, obj);
            }
        }
        approach_eased_us(&obj->position.z, &p->vel, p->position.z + rising_block_rise_height_holostar_us, rising_block_accel_holostar_us, rising_block_accel_holostar_us, rising_block_max_speed_holostar_us);
        f = obj->position.z - p->position.z;
        if (rising_block_rise_height_holostar_us - 0.001f < fabs_asm(f)) {
            moby_set_state(obj, 3, -1);
        }
        break;
    }
    if (obj->state_time < 0xFFFF) {
        obj->state_time += 1;
    }
}
/* localdecomp:end func_L13_003B1A80 */
