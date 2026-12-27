#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/cuboid.h"
extern Cuboid *D_L19_001DF800_003C81D0;

/* localdecomp:start func_L19_003C81D0 */
extern s32 hero_health_us[];
extern u8 sound_slots_base_us[];
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern void sound_stop_us(s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_seconds(void *);
extern void moby_record_motion_us(u8 *, void *, void *, void *);

/* Steps a moby that moves back and forth between two points: it plays a looping sound, moves toward
 * the target at its speed, and swaps the two points and changes state when it arrives. */
void shuttle_platform_update_us(struct Moby *obj) {
    struct ShuttlePlatformVars *v = obj->pvar;
    vu0_v4 pos;
    vu0_v4 f0;
    vu0_v4 t;

    if (v == 0 || hero_health_us[0] <= 0)
        return;
    pos = *(vu0_v4 *)&obj->position;
    f0 = *(vu0_v4 *)&obj->rotation;
    switch (obj->state) {
    case 0: {
        s32 id;
        *(vu0_v4 *)&v->old_pos = pos;
        v->sound = -1;
        id = v->unk_130;
        if (id != -1) {
            *(vu0_v4 *)&v->unk_160 = D_L19_001DF800_003C81D0[id].position;
            moby_set_state(obj, 1, -1);
        } else {
            moby_set_state(obj, 3, -1);
        }
        break;
    }
    case 1:
        if (moby_state_entered(obj) != 0) {
            s32 id;
            struct SoundSlot *e;
            id = v->sound;
            if (id == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (id << 7)), e->owner != obj) || e->state == 0)
                v->sound = moby_play_sound_us(0, 4, obj);
        }
        if (vec_distance_xy_us(&obj->position, &v->unk_160) <= 0.88f) {
            t = *(vu0_v4 *)&v->old_pos;
            *(vu0_v4 *)&v->old_pos = *(vu0_v4 *)&v->unk_160;
            *(vu0_v4 *)&v->unk_160 = t;
            v->timer = v->timer2;
            moby_set_state(obj, 2, -1);
        } else {
            vec_sub_ba(&t, &v->unk_160, &obj->position);
            vec_set_length_us(&t, &t, v->unk_134 * 0.016666668f);
            vec_add_ba(&obj->position, &t, &obj->position);
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            s32 id;
            struct SoundSlot *e;
            id = v->sound;
            if (id != -1 && (e = (struct SoundSlot *)(sound_slots_base_us + (id << 7)), e->owner == obj) && e->state != 0)
                sound_stop_us(id);
            v->sound = -1;
        }
        if (timer_tick_seconds(&v->timer) != 0)
            moby_set_state(obj, 1, -1);
        break;
    }
    vec_sub_ba(&t, &obj->position, &pos);
    moby_record_motion_us(v->unk_30, &t, &f0, &obj->rotation);
}
/* localdecomp:end func_L19_003C81D0 */
