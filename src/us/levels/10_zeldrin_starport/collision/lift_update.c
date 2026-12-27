#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"

/*
 * NTSC-U version of `lift_update` in
 * src/levels/10_zeldrin_starport/collision/animated_cuboid_platform_update.c. Constants changed
 * from PAL to NTSC-U: 0.036 -> 0.03.
 */
/* localdecomp:start func_L10_00357C70 */
extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];
extern void lift_init(void *);
extern int lift_group_cleared(char *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);

/* Steps a rising and lowering platform moby: when a cuboid trigger around the hero fires it raises
 * the moby by 0.03 per frame to its target height, plays a looping sound while it moves, and lowers
 * it 5 units when a second trigger fires. */
void lift_update_us(struct Moby *m) {
    struct LiftL10Vars *v = m->pvar;
    struct SoundSlot *e;
    s32 h;
    f32 f;

    lift_init(m);
    switch (m->state) {
    case 1:
        if (v->raise_cuboid != -1 && point_in_cuboid_us(hero_position_us, v->raise_cuboid, 0) != 0) {
            m->state = 2;
            v->sound_slot = moby_play_sound_us(0, 4, m);
        }
        break;
    case 2:
        m->position.z += 0.0299999993f;
        if (v->top_height <= m->position.z) {
            h = v->sound_slot;
            if (h != -1) {
                e = sound_slots_base_us + (h << 7);
                if (e->owner == m && e->state != 0) {
                    sound_stop_us(h);
                }
            }
            v->sound_slot = -1;
            m->position.z = v->top_height;
            if (v->mode == 1 && lift_group_cleared((char *)m) == 0) {
                m->state = 3;
            } else {
                m->state = 6;
            }
        }
        break;
    case 3:
        if (v->lower_cuboid != -1 && point_in_cuboid_us(hero_position_us, v->lower_cuboid, 0) != 0) {
            m->state = 4;
            v->sound_slot = moby_play_sound_us(0, 4, m);
        }
        break;
    case 4:
        if (point_in_cuboid_us(hero_position_us, v->raise_cuboid, 0) != 0) {
            m->state = 2;
            break;
        }
        m->position.z -= 0.0299999993f;
        if (m->position.z <= v->top_height - 5.0f) {
            h = v->sound_slot;
            if (h != -1) {
                e = sound_slots_base_us + (h << 7);
                if (e->owner == m && e->state != 0) {
                    sound_stop_us(h);
                }
            }
            f = v->top_height - 5.0f;
            v->sound_slot = -1;
            m->state = 5;
            m->position.z = f;
        }
        break;
    case 5:
        if (lift_group_cleared((char *)m) != 0 || point_in_cuboid_us(hero_position_us, v->raise_cuboid, 0) != 0) {
            m->state = 2;
            v->sound_slot = moby_play_sound_us(0, 4, m);
        }
        break;
    case 6:
        m->mode_flags |= 2;
        break;
    }
}
/* localdecomp:end func_L10_00357C70 */
