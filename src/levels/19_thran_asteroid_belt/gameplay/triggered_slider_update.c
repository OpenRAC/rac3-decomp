#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"

typedef struct {
    u8 pad0[0x70];
    vu0_v4 home;
    vu0_v4 away;
    s32 start_on;
    s32 move_ticks;
    s32 wanted;
    s32 sound_slot;
    s32 progress;
    s32 away_cuboid;
} TriggeredSliderVars;

/* localdecomp:start func_L19_0033ECB8 */
__asm__(".extern D_L19_001DD204, 4");
extern f32 triggered_slider_ground_offset;
extern Cuboid *cuboids;
extern u8 sound_slots_base[];
extern s32 moby_is_triggered(struct Moby *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern void sound_stop(s32);
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick(void *);
extern void moby_record_motion(u8 *, void *, void *, void *);

/* Update of a moby that slides between its placed position and a second one (a cuboid's, or a
   point below derived from the ground height) as it is triggered, over a set number of seconds,
   with a looping sound while moving and a motion record for whatever rides it. */
void triggered_slider_update(struct Moby *moby) {
    struct TriggeredSliderVars *pvars = moby->pvar;
    u8 *position = &moby->position;
    vu0_v4 old_position;
    vu0_v4 delta;
    f32 fraction;

    old_position = moby->position;
    if (moby->group != 0xFF)
        pvars->wanted = moby_is_triggered(moby);
    switch (moby->state) {
    case 0:
        pvars->sound_slot = -1;
        pvars->home = moby->position;
        pvars->away = moby->position;
        if (pvars->away_cuboid != -1)
            pvars->away = cuboids[pvars->away_cuboid].position;
        else
            pvars->away.z = raycast_down_height_front(position, 0, 0, 0.5f)
                + triggered_slider_ground_offset * moby->scale / moby->pclass->scale;
        pvars->move_ticks = (f32)pvars->move_ticks * 50.0f;
        pvars->wanted = pvars->start_on;
        if (pvars->wanted != 0) {
            moby->position = pvars->home;
            pvars->progress = pvars->move_ticks;
        } else {
            moby->position = pvars->away;
            pvars->progress = 0;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->wanted != 0 && pvars->progress < pvars->move_ticks)
            moby_set_state(moby, 2, -1);
        else if (pvars->wanted == 0 && pvars->progress > 0)
            moby_set_state(moby, 3, -1);
        break;
    case 2: {
        s32 slot_index;
        s32 n;
        struct SoundSlot *slot;

        if (pvars->sound_slot == -1 || (slot = (struct SoundSlot *)(sound_slots_base + (pvars->sound_slot << 7)), slot->owner != moby) || slot->state == 0)
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        n = pvars->progress + 1;
        pvars->progress = n;
        fraction = (f32)n / (f32)pvars->move_ticks;
        vec_sub_ab(&delta, &pvars->home, &pvars->away);
        vec_scale(&delta, &delta, fraction);
        vec_add_ba(&moby->position, &delta, &pvars->away);
        if (pvars->wanted == 0) {
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = (struct SoundSlot *)(sound_slots_base + (slot_index << 7)), slot->owner == moby) && slot->state != 0)
                sound_stop(slot_index);
            pvars->sound_slot = -1;
            moby_set_state(moby, 3, -1);
        } else if (pvars->progress > pvars->move_ticks) {
            pvars->progress = pvars->move_ticks;
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = (struct SoundSlot *)(sound_slots_base + (slot_index << 7)), slot->owner == moby) && slot->state != 0)
                sound_stop(slot_index);
            pvars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 3: {
        s32 slot_index;
        struct SoundSlot *slot;

        if (moby->state_time >= 0x33) {
            if (pvars->sound_slot == -1 || (slot = (struct SoundSlot *)(sound_slots_base + (pvars->sound_slot << 7)), slot->owner != moby) || slot->state == 0)
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            timer_tick(&pvars->progress);
            fraction = (f32)pvars->progress / (f32)pvars->move_ticks;
            vec_sub_ab(&delta, &pvars->home, &pvars->away);
            vec_scale(&delta, &delta, fraction);
            vec_add_ba(&moby->position, &delta, &pvars->away);
        }
        if (pvars->wanted != 0) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->progress <= 0) {
            pvars->progress = 0;
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = (struct SoundSlot *)(sound_slots_base + (slot_index << 7)), slot->owner == moby) && slot->state != 0)
                sound_stop(slot_index);
            pvars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    }
    if (moby->state_time < 0xFFFF)
        moby->state_time = moby->state_time + 1;
    vec_sub_ba(&delta, &moby->position, &old_position);
    moby_record_motion(pvars->unk_30, &delta, &moby->rotation, &moby->rotation);
}
/* localdecomp:end func_L19_0033ECB8 */
