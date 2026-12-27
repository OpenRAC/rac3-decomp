#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/cuboid.h"
typedef struct {
    u8 pad0[0x70];
    vu0_v4 unk_70;
    vu0_v4 unk_80;
    s32 unk_90;
    s32 unk_94;
    s32 unk_98;
    s32 unk_9C;
    s32 unk_A0;
    s32 unk_A4;
} TriggeredSliderVars;
/* localdecomp:start func_L19_0033E0D0 */
__asm__(".extern D_L19_001DD244, 4");
extern f32 triggered_slider_ground_offset_thran_us;
extern Cuboid *cuboid_array_thran_us;
extern u8 sound_slots_base_us[];
extern s32 moby_is_triggered(struct Moby *);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern void sound_stop_us(s32);
extern void vec_scale_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern void moby_record_motion_us(u8 *, void *, void *, void *);

/* Update of a moby that slides between its placed position and a second one (a cuboid's, or a
   point below derived from the ground height) as it is triggered, over a set number of seconds,
   with a looping sound while moving and a motion record for whatever rides it. */
void triggered_slider_update_us(struct Moby *obj) {
    struct TriggeredSliderVars *v = obj->pvar;
    u8 *p = &obj->position;
    vu0_v4 save;
    vu0_v4 d;
    f32 r;

    save = obj->position;
    if (obj->group != 0xFF)
        v->wanted = moby_is_triggered(obj);
    switch (obj->state) {
    case 0:
        v->sound_slot = -1;
        v->home = obj->position;
        v->away = obj->position;
        if (v->away_cuboid != -1)
            v->away = cuboid_array_thran_us[v->away_cuboid].position;
        else
            v->away.z = raycast_down_height_us(p, 0, 0, 0.5f)
                + triggered_slider_ground_offset_thran_us * obj->scale / obj->pclass->scale;
        v->move_ticks = (f32)v->move_ticks * 60.0f;
        v->wanted = v->start_on;
        if (v->wanted != 0) {
            obj->position = v->home;
            v->progress = v->move_ticks;
        } else {
            obj->position = v->away;
            v->progress = 0;
        }
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (v->wanted != 0 && v->progress < v->move_ticks)
            moby_set_state(obj, 2, -1);
        else if (v->wanted == 0 && v->progress > 0)
            moby_set_state(obj, 3, -1);
        break;
    case 2: {
        s32 id;
        s32 n;
        struct SoundSlot *s;

        if (v->sound_slot == -1 || (s = (struct SoundSlot *)(sound_slots_base_us + (v->sound_slot << 7)), s->owner != obj) || s->state == 0)
            v->sound_slot = moby_play_sound_us(0, 4, obj);
        n = v->progress + 1;
        v->progress = n;
        r = (f32)n / (f32)v->move_ticks;
        vec_sub_ab(&d, &v->home, &v->away);
        vec_scale_us(&d, &d, r);
        vec_add_ba(&obj->position, &d, &v->away);
        if (v->wanted == 0) {
            id = v->sound_slot;
            if (id != -1 && (s = (struct SoundSlot *)(sound_slots_base_us + (id << 7)), s->owner == obj) && s->state != 0)
                sound_stop_us(id);
            v->sound_slot = -1;
            moby_set_state(obj, 3, -1);
        } else if (v->progress > v->move_ticks) {
            v->progress = v->move_ticks;
            id = v->sound_slot;
            if (id != -1 && (s = (struct SoundSlot *)(sound_slots_base_us + (id << 7)), s->owner == obj) && s->state != 0)
                sound_stop_us(id);
            v->sound_slot = -1;
            moby_set_state(obj, 1, -1);
        }
        break;
    }
    case 3: {
        s32 id;
        struct SoundSlot *s;

        if (obj->state_time >= 0x3d) {
            if (v->sound_slot == -1 || (s = (struct SoundSlot *)(sound_slots_base_us + (v->sound_slot << 7)), s->owner != obj) || s->state == 0)
                v->sound_slot = moby_play_sound_us(0, 4, obj);
            timer_tick_us(&v->progress);
            r = (f32)v->progress / (f32)v->move_ticks;
            vec_sub_ab(&d, &v->home, &v->away);
            vec_scale_us(&d, &d, r);
            vec_add_ba(&obj->position, &d, &v->away);
        }
        if (v->wanted != 0) {
            moby_set_state(obj, 2, -1);
        } else if (v->progress <= 0) {
            v->progress = 0;
            id = v->sound_slot;
            if (id != -1 && (s = (struct SoundSlot *)(sound_slots_base_us + (id << 7)), s->owner == obj) && s->state != 0)
                sound_stop_us(id);
            v->sound_slot = -1;
            moby_set_state(obj, 1, -1);
        }
        break;
    }
    }
    if (obj->state_time < 0xFFFF)
        obj->state_time = obj->state_time + 1;
    vec_sub_ba(&d, &obj->position, &save);
    moby_record_motion_us(v->unk_30, &d, &obj->rotation, &obj->rotation);
}
/* localdecomp:end func_L19_0033E0D0 */
