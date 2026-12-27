#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L23_00332920 */
#include "vu0.h"

__asm__(".extern D_L23_001DCC74, 4");
__asm__(".extern D_L23_001DCC78, 4");
extern f32 triggered_riser_ground_offset;
extern f32 triggered_riser_extra_ground_offset;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 sound_slots_base[];
extern s32 moby_is_triggered(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick(void *);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update function of a triggered riser: it moves between its placed position and a lowered one
   near the ground, rising while its trigger is set and sinking otherwise, with a looping sound
   while it travels. Riders are carried by the movement. */
void triggered_riser_update(struct Moby *moby) {
    TriggeredRiserUpdateView *pvars;
    vu0_q previous_pos[1];
    vu0_q delta[1];
    vu0_q *position;
    f32 ground_z;
    f32 fraction;

    position = &moby->position;
    pvars = moby->pvar;
    previous_pos[0] = *position;
    if (moby->group != 0xFF) {
        pvars->unk_98 = moby_is_triggered(moby);
    }
    switch (moby->state) {
    case 0:
        pvars->sound = -1;
        pvars->position = *(vu0_q *)&moby->position;
        pvars->unk_80.q = *(vu0_q *)&moby->position;
        ground_z = raycast_down_height_front(position, 0, 0, 0.5f);
        pvars->unk_80.f[2] = ground_z + triggered_riser_ground_offset * moby->scale / moby->pclass->scale;
        if (level_current == 0x17) {
            pvars->unk_80.f[2] = pvars->unk_80.f[2] + triggered_riser_extra_ground_offset;
        }
        pvars->unk_98 = pvars->unk_90;
        pvars->unk_94 = (s32)((f32)pvars->unk_94 * 50.0f);
        if (pvars->unk_98 != 0) {
            *(vu0_q *)&moby->position = pvars->position;
            pvars->unk_A0 = pvars->unk_94;
        } else {
            *(vu0_q *)&moby->position = pvars->unk_80.q;
            pvars->unk_A0 = 0;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->unk_98 != 0 && pvars->unk_A0 < pvars->unk_94) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->unk_98 == 0 && pvars->unk_A0 > 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2: {
        s32 id = pvars->sound;
        struct SoundSlot *e;
        if (id == -1 || (e = (struct SoundSlot *)(sound_slots_base + (id << 7)), e->owner != moby) || e->state == 0) {
            pvars->sound = moby_play_sound(0, 4, moby);
        }
        pvars->unk_A0 = pvars->unk_A0 + 1;
        fraction = (f32)pvars->unk_A0 / (f32)pvars->unk_94;
        vec_sub_ab(delta, &pvars->position, &pvars->unk_80);
        vec_scale(delta, delta, fraction);
        vec_add_ba(&moby->position, delta, &pvars->unk_80);
        if (pvars->unk_98 == 0) {
            moby_set_state(moby, 3, -1);
        } else if (pvars->unk_A0 >= pvars->unk_94) {
            s32 id2;
            struct SoundSlot *e2;
            pvars->unk_A0 = pvars->unk_94;
            id2 = pvars->sound;
            if (id2 != -1) {
                e2 = (struct SoundSlot *)(sound_slots_base + (id2 << 7));
                if (e2->owner == moby && e2->state != 0) {
                    sound_stop(id2);
                }
            }
            pvars->sound = -1;
            moby_play_sound(1, 0, moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 3: {
        s32 id = pvars->sound;
        struct SoundSlot *e;
        if (id == -1 || (e = (struct SoundSlot *)(sound_slots_base + (id << 7)), e->owner != moby) || e->state == 0) {
            pvars->sound = moby_play_sound(0, 4, moby);
        }
        timer_tick(&pvars->unk_A0);
        fraction = (f32)pvars->unk_A0 / (f32)pvars->unk_94;
        vec_sub_ab(delta, &pvars->position, &pvars->unk_80);
        vec_scale(delta, delta, fraction);
        vec_add_ba(&moby->position, delta, &pvars->unk_80);
        if (pvars->unk_98 != 0) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->unk_A0 <= 0) {
            s32 id2;
            struct SoundSlot *e2;
            pvars->unk_A0 = 0;
            id2 = pvars->sound;
            if (id2 != -1) {
                e2 = (struct SoundSlot *)(sound_slots_base + (id2 << 7));
                if (e2->owner == moby && e2->state != 0) {
                    sound_stop(id2);
                }
            }
            pvars->sound = -1;
            moby_play_sound(1, 0, moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    }
    vec_sub_ba(delta, &moby->position, previous_pos);
    moby_record_motion(pvars->unk_30, delta, &moby->rotation, &moby->rotation);
}
/* localdecomp:end func_L23_00332920 */
