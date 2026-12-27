#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/moby.h"
#include "structs/sound.h"

/* localdecomp:start func_L31_003AA030 */


extern u8 sound_slots_base_us[];

extern f32 angle_add_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern s32 timer_tick_us(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 angle_lerp(f32, f32, f32);

/*
 * Updates a swinging or rotating moby through states 0-4: converts its start angle, plays and
 * stops a looping sound, and eases the angle between two values over a timer, switching states
 * with moby_set_state.
 */
void triggered_swing_update_us(struct Moby *obj) {
    struct TriggeredSwingVars *s = obj->pvar;
    s32 h;
    s32 h2;
    s32 h4;
    struct SoundSlot *e;

    switch (obj->state) {
    case 0:
        s->angle = s->angle * 3.1415927f / 180.0f;
        s->rest_angle = obj->rotation.y;
        s->angle = angle_add_us(s->angle, s->rest_angle);
        s->sound_slot = -1;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_state_entered(obj) != 0) {
            h = s->sound_slot;
            if (h != -1 && (e = (struct SoundSlot *)(sound_slots_base_us + (h << 7)))->owner == obj && e->state != 0) {
                sound_stop_us(h);
            }
            s->sound_slot = -1;
            obj->rotation.y = s->rest_angle;
            obj->collision = obj->pclass->collision;
        }
        if (moby_is_triggered(obj) != 0) {
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            s->timer = s->total;
            if (s->unk_14 == 0) {
                obj->collision = 0;
            }
        }
        h2 = s->sound_slot;
        if (h2 == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (h2 << 7)))->owner != obj || e->state == 0) {
            s->sound_slot = moby_play_sound_us(0, 4, obj);
        }
        obj->rotation.y = angle_lerp(s->rest_angle, s->angle, progress_ease_in(s->timer, s->total, 0.0f));
        if (timer_tick_us(&s->timer) != 0) {
            moby_set_state(obj, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(obj) != 0) {
            h = s->sound_slot;
            if (h != -1 && (e = (struct SoundSlot *)(sound_slots_base_us + (h << 7)))->owner == obj && e->state != 0) {
                sound_stop_us(h);
            }
            s->sound_slot = -1;
            obj->rotation.y = s->angle;
            obj->collision = obj->pclass->collision;
        }
        if (moby_is_triggered(obj) == 0) {
            moby_set_state(obj, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(obj) != 0) {
            s->timer = s->total;
            if (s->unk_14 == 0) {
                obj->collision = 0;
            }
        }
        h4 = s->sound_slot;
        if (h4 == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (h4 << 7)))->owner != obj || e->state == 0) {
            s->sound_slot = moby_play_sound_us(0, 4, obj);
        }
        obj->rotation.y = angle_wrap_us(s->angle * (1.0f - progress_ease_in(s->timer, s->total, 0.0f)));
        if (timer_tick_us(&s->timer) != 0) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L31_003AA030 */
