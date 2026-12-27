#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L13_003B0F10 */
#include "vu0.h"

extern struct Hero hero_us;
extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];
extern f32 lift_l13_hero_check_radius_us;
__asm__(".extern D_L13_001DE890, 4");
extern f32 lift_l13_hero_stop_offset_us;
__asm__(".extern D_L13_001DE88C, 4");
extern f32 lift_l13_acceleration_us;
__asm__(".extern D_L13_001DE894, 4");
extern f32 lift_l13_max_speed_us;
__asm__(".extern D_L13_001DE898, 4");
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick_us(void *);
extern f32 approach_eased_us(f32 *, f32, void *, f32, f32, f32);
extern void moby_record_motion_us(void *, void *, void *, void *);

/* Update of a lift between its starting height and the ground below. It goes to whichever end the
   hero is nearer, or leaves after a delay while he stands close; going down, it stops short of a
   hero underneath. */
void lift_l13_update_us(struct Moby *o) {
    struct LiftVars *s;
    vu0_v4 pos0;
    vu0_v4 delta;
    s32 idx;
    s32 idy;
    struct SoundSlot *e;
    f32 d;
    f32 t;
    f32 lim;
    f32 zt;
    f32 f20;
    f32 ma;
    f32 mb;
    struct HeroPositionRecord *hp;

    s = o->pvar;
    if (level_chunk_is_current_at(&o->position) == 0) {
        return;
    }
    if (o->state != 0 && s->unk_A0 != 0) {
        if (moby_is_triggered(o) == 0) {
            return;
        }
    }
    pos0 = o->position;
    switch (o->state) {
    case 0:
        s->unk_7C = -1;
        s->unk_70 = 1;
        s->target = 0;
        s->unk_74 = s->unk_74 * s->unk_74;
        s->position = o->position;
        s->position2 = o->position;
        s->position2.z = raycast_down_height_us(&s->position2, 2, o, -0.5f);
        moby_set_state(o, 2, -1);
        break;
    case 2:
        if (moby_state_entered(o)) {
            o->position = s->position;
            idx = s->unk_7C;
            if (idx != -1) {
                e = sound_slots_base_us + (idx << 7);
                if (e->owner == o && e->state != 0) {
                    sound_stop_us(idx);
                }
            }
            s->unk_7C = -1;
        }
        if (fabs_asm(s->position2.z - hero_us.pos.z) < fabs_asm(s->position.z - hero_us.pos.z)) {
            moby_set_state(o, 3, -1);
        } else {
            d = dist2_xy(&o->position, &hero_us.pos);
            if (d < s->unk_74) {
                timer_tick_us(&s->timer);
                if (s->unk_70 != 0 && s->timer == 0) {
                    moby_set_state(o, 3, -1);
                }
            } else {
                s->unk_70 = 1;
                s->timer = s->timer2;
            }
        }
        break;
    case 4:
        if (moby_state_entered(o)) {
            o->position = s->position2;
            idx = s->unk_7C;
            if (idx != -1) {
                e = sound_slots_base_us + (idx << 7);
                if (e->owner == o && e->state != 0) {
                    sound_stop_us(idx);
                }
            }
            s->unk_7C = -1;
        }
        if (fabs_asm(s->position.z - hero_us.pos.z) < fabs_asm(s->position2.z - hero_us.pos.z)) {
            moby_set_state(o, 1, -1);
        } else {
            d = dist2_xy(&o->position, &hero_us.pos);
            if (d < s->unk_74) {
                timer_tick_us(&s->timer);
                if (s->unk_70 != 0 && s->timer == 0) {
                    moby_set_state(o, 1, -1);
                }
            } else {
                s->unk_70 = 1;
                s->timer = s->timer2;
            }
        }
        break;
    case 3:
        if (moby_state_entered(o)) {
            idy = s->unk_7C;
            if (idy == -1 || (e = sound_slots_base_us + (idy << 7), e->owner != o) || e->state == 0) {
                s->unk_7C = moby_play_sound_us(0, 4, o);
            }
            s->unk_70 = 0;
        }
        f20 = s->position2.z;
        hp = hero_position_us;
        d = dist2_xy(hp, &o->position);
        mb = o->scale;
        ma = lift_l13_hero_check_radius_us;
        lim = ma * mb / o->pclass->scale + 1.0f;
        if (d < lim * lim) {
            if (hp->unk_00.z < o->position.z - 0.1f) {
                zt = hp->unk_00.z + lift_l13_hero_stop_offset_us;
                if (s->position.z < zt) {
                    f20 = s->position.z;
                } else {
                    f20 = zt;
                }
            }
        }
        approach_eased_us(&o->position.z, f20, &s->target, lift_l13_acceleration_us, lift_l13_acceleration_us, lift_l13_max_speed_us);
        if (fabs_asm(o->position.z - s->position2.z) < 0.001f) {
            moby_set_state(o, 4, -1);
        }
        break;
    case 1:
        if (moby_state_entered(o)) {
            idy = s->unk_7C;
            if (idy == -1 || (e = sound_slots_base_us + (idy << 7), e->owner != o) || e->state == 0) {
                s->unk_7C = moby_play_sound_us(0, 4, o);
            }
            s->unk_70 = 0;
        }
        approach_eased_us(&o->position.z, s->position.z, &s->target, lift_l13_acceleration_us, lift_l13_acceleration_us, lift_l13_max_speed_us);
        if (fabs_asm(o->position.z - s->position.z) < 0.001f) {
            moby_set_state(o, 2, -1);
        }
        break;
    }
    if (o->state_time < 0xFFFF) {
        o->state_time = o->state_time + 1;
    }
    vec_sub_ba(&delta, &o->position, &pos0);
    moby_record_motion_us(s->unk_30, &delta, &o->rotation, &o->rotation);
}
/* localdecomp:end func_L13_003B0F10 */
