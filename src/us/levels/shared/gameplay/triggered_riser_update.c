#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L23_00332138 */
#include "vu0.h"

__asm__(".extern D_L23_001DCCB4, 4");
__asm__(".extern D_L23_001DCCB8, 4");
extern f32 triggered_riser_ground_offset_us;
extern f32 triggered_riser_extra_ground_offset_us;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 sound_slots_base_us[];
extern s32 moby_is_triggered(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void vec_scale_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern void moby_record_motion_us(void *, void *, void *, void *);

/* Update function of a triggered riser: it moves between its placed position and a lowered one
   near the ground, rising while its trigger is set and sinking otherwise, with a looping sound
   while it travels. Riders are carried by the movement. */
void triggered_riser_update_us(struct Moby *a) {
    TriggeredRiserUpdateView *s;
    vu0_q old[1];
    vu0_q delta[1];
    vu0_q *pos;
    f32 r;
    f32 k;

    pos = &a->position;
    s = a->pvar;
    old[0] = *pos;
    if (a->group != 0xFF) {
        s->unk_98 = moby_is_triggered(a);
    }
    switch (a->state) {
    case 0:
        s->sound = -1;
        s->position = *(vu0_q *)&a->position;
        s->unk_80.q = *(vu0_q *)&a->position;
        r = raycast_down_height_us(pos, 0, 0, 0.5f);
        s->unk_80.f[2] = r + triggered_riser_ground_offset_us * a->scale / a->pclass->scale;
        if (level_current_us == 0x17) {
            s->unk_80.f[2] = s->unk_80.f[2] + triggered_riser_extra_ground_offset_us;
        }
        s->unk_98 = s->unk_90;
        s->unk_94 = (s32)((f32)s->unk_94 * 60.0f);
        if (s->unk_98 != 0) {
            *(vu0_q *)&a->position = s->position;
            s->unk_A0 = s->unk_94;
        } else {
            *(vu0_q *)&a->position = s->unk_80.q;
            s->unk_A0 = 0;
        }
        moby_set_state(a, 1, -1);
        break;
    case 1:
        if (s->unk_98 != 0 && s->unk_A0 < s->unk_94) {
            moby_set_state(a, 2, -1);
        } else if (s->unk_98 == 0 && s->unk_A0 > 0) {
            moby_set_state(a, 3, -1);
        }
        break;
    case 2: {
        s32 id = s->sound;
        struct SoundSlot *e;
        if (id == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (id << 7)), e->owner != a) || e->state == 0) {
            s->sound = moby_play_sound_us(0, 4, a);
        }
        s->unk_A0 = s->unk_A0 + 1;
        k = (f32)s->unk_A0 / (f32)s->unk_94;
        vec_sub_ab(delta, &s->position, &s->unk_80);
        vec_scale_us(delta, delta, k);
        vec_add_ba(&a->position, delta, &s->unk_80);
        if (s->unk_98 == 0) {
            moby_set_state(a, 3, -1);
        } else if (s->unk_A0 >= s->unk_94) {
            s32 id2;
            struct SoundSlot *e2;
            s->unk_A0 = s->unk_94;
            id2 = s->sound;
            if (id2 != -1) {
                e2 = (struct SoundSlot *)(sound_slots_base_us + (id2 << 7));
                if (e2->owner == a && e2->state != 0) {
                    sound_stop_us(id2);
                }
            }
            s->sound = -1;
            moby_play_sound_us(1, 0, a);
            moby_set_state(a, 1, -1);
        }
        break;
    }
    case 3: {
        s32 id = s->sound;
        struct SoundSlot *e;
        if (id == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (id << 7)), e->owner != a) || e->state == 0) {
            s->sound = moby_play_sound_us(0, 4, a);
        }
        timer_tick_us(&s->unk_A0);
        k = (f32)s->unk_A0 / (f32)s->unk_94;
        vec_sub_ab(delta, &s->position, &s->unk_80);
        vec_scale_us(delta, delta, k);
        vec_add_ba(&a->position, delta, &s->unk_80);
        if (s->unk_98 != 0) {
            moby_set_state(a, 2, -1);
        } else if (s->unk_A0 <= 0) {
            s32 id2;
            struct SoundSlot *e2;
            s->unk_A0 = 0;
            id2 = s->sound;
            if (id2 != -1) {
                e2 = (struct SoundSlot *)(sound_slots_base_us + (id2 << 7));
                if (e2->owner == a && e2->state != 0) {
                    sound_stop_us(id2);
                }
            }
            s->sound = -1;
            moby_play_sound_us(1, 0, a);
            moby_set_state(a, 1, -1);
        }
        break;
    }
    }
    vec_sub_ba(delta, &a->position, old);
    moby_record_motion_us(s->unk_30, delta, &a->rotation, &a->rotation);
}
/* localdecomp:end func_L23_00332138 */
