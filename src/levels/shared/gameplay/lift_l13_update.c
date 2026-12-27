#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L13_003B2D80 */
#include "vu0.h"

extern struct Hero hero;
extern u8 hero_position[];
extern u8 sound_slots_base[];
extern f32 lift_l13_hero_check_radius;
__asm__(".extern D_L13_001DE860, 4");
extern f32 lift_l13_hero_stop_offset;
__asm__(".extern D_L13_001DE85C, 4");
extern f32 lift_l13_acceleration;
__asm__(".extern D_L13_001DE864, 4");
extern f32 lift_l13_max_speed;
__asm__(".extern D_L13_001DE868, 4");
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick(void *);
extern f32 approach_eased(f32 *, f32, void *, f32, f32, f32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update of a lift between its starting height and the ground below. It goes to whichever end
   the hero is nearer, or leaves after a delay while he stands close; going down, it stops short
   of a hero underneath. */
void lift_l13_update(struct Moby *moby) {
    struct LiftVars *pvars;
    vu0_v4 old_pos;
    vu0_v4 movement;
    s32 slot_index;
    s32 slot_index_2;
    struct SoundSlot *slot;
    f32 distance;
    f32 t;
    f32 radius;
    f32 stop_z;
    f32 target_z;
    f32 radius_scale;
    f32 scale;
    struct HeroPositionRecord *hero_pos;

    pvars = moby->pvar;
    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    if (moby->state != 0 && pvars->unk_A0 != 0) {
        if (moby_is_triggered(moby) == 0) {
            return;
        }
    }
    old_pos = moby->position;
    switch (moby->state) {
    /* State 0: set up. 1: rising. 2: at the top. 3: going down. 4: at the bottom. */
    case 0:
        pvars->unk_7C = -1;
        pvars->unk_70 = 1;
        pvars->target = 0;
        pvars->unk_74 = pvars->unk_74 * pvars->unk_74;
        pvars->position = moby->position;
        pvars->position2 = moby->position;
        pvars->position2.z = raycast_down_height_front(&pvars->position2, 2, moby, -0.5f);
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            moby->position = pvars->position;
            slot_index = pvars->unk_7C;
            if (slot_index != -1) {
                slot = sound_slots_base + (slot_index << 7);
                if (slot->owner == moby && slot->state != 0) {
                    sound_stop(slot_index);
                }
            }
            pvars->unk_7C = -1;
        }
        if (fabs_asm(pvars->position2.z - hero.pos.z) < fabs_asm(pvars->position.z - hero.pos.z)) {
            moby_set_state(moby, 3, -1);
        } else {
            distance = dist2_xy(&moby->position, &hero.pos);
            if (distance < pvars->unk_74) {
                timer_tick(&pvars->timer);
                if (pvars->unk_70 != 0 && pvars->timer == 0) {
                    moby_set_state(moby, 3, -1);
                }
            } else {
                pvars->unk_70 = 1;
                pvars->timer = (pvars->timer2 * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            moby->position = pvars->position2;
            slot_index = pvars->unk_7C;
            if (slot_index != -1) {
                slot = sound_slots_base + (slot_index << 7);
                if (slot->owner == moby && slot->state != 0) {
                    sound_stop(slot_index);
                }
            }
            pvars->unk_7C = -1;
        }
        if (fabs_asm(pvars->position.z - hero.pos.z) < fabs_asm(pvars->position2.z - hero.pos.z)) {
            moby_set_state(moby, 1, -1);
        } else {
            distance = dist2_xy(&moby->position, &hero.pos);
            if (distance < pvars->unk_74) {
                timer_tick(&pvars->timer);
                if (pvars->unk_70 != 0 && pvars->timer == 0) {
                    moby_set_state(moby, 1, -1);
                }
            } else {
                pvars->unk_70 = 1;
                pvars->timer = (pvars->timer2 * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            slot_index_2 = pvars->unk_7C;
            if (slot_index_2 == -1 || (slot = sound_slots_base + (slot_index_2 << 7), slot->owner != moby) || slot->state == 0) {
                pvars->unk_7C = moby_play_sound(0, 4, moby);
            }
            pvars->unk_70 = 0;
        }
        target_z = pvars->position2.z;
        hero_pos = hero_position;
        distance = dist2_xy(hero_pos, &moby->position);
        scale = moby->scale;
        radius_scale = lift_l13_hero_check_radius;
        radius = radius_scale * scale / moby->pclass->scale + 1.0f;
        if (distance < radius * radius) {
            if (hero_pos->unk_00.z < moby->position.z - 0.1f) {
                stop_z = hero_pos->unk_00.z + lift_l13_hero_stop_offset;
                if (pvars->position.z < stop_z) {
                    target_z = pvars->position.z;
                } else {
                    target_z = stop_z;
                }
            }
        }
        approach_eased(&moby->position.z, target_z, &pvars->target, lift_l13_acceleration, lift_l13_acceleration, lift_l13_max_speed);
        if (fabs_asm(moby->position.z - pvars->position2.z) < 0.001f) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby)) {
            slot_index_2 = pvars->unk_7C;
            if (slot_index_2 == -1 || (slot = sound_slots_base + (slot_index_2 << 7), slot->owner != moby) || slot->state == 0) {
                pvars->unk_7C = moby_play_sound(0, 4, moby);
            }
            pvars->unk_70 = 0;
        }
        approach_eased(&moby->position.z, pvars->position.z, &pvars->target, lift_l13_acceleration, lift_l13_acceleration, lift_l13_max_speed);
        if (fabs_asm(moby->position.z - pvars->position.z) < 0.001f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    if (moby->state_time < 0xFFFF) {
        moby->state_time = moby->state_time + 1;
    }
    vec_sub_ba(&movement, &moby->position, &old_pos);
    moby_record_motion(pvars->unk_30, &movement, &moby->rotation, &moby->rotation);
}
/* localdecomp:end func_L13_003B2D80 */
