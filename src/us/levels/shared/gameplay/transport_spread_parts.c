#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
extern u8 story_flag_08_us[], sound_slots_base_us[], hero_position_us[];
extern s32 D_001A74A4[];
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void moby_set_state(void *, s32, s32);
extern void transport_spread_parts_us(struct Moby *, s32, s32);
extern void hero_change_state_us(s32, s32);
extern f32 transport_part_goal_angle(s32, s32);
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern u8 sound_slots_base_us[];


/* localdecomp:start func_L03_00397998 */
typedef struct {
    u8 pad[0x4D0];
    f32 target;
    f32 speed;
    u8 pad4D8[0x10];
    s32 effect;
    s16 state;
} Vars;
__asm__(".extern D_001A74A4, 16");

typedef struct {
    /* 0x000 */ u8 pad_00[0x3C0];
    /* 0x3C0 */ f32 angle;
} TransportSpreadPartsData;

typedef struct {
    /* 0x000 */ u8 pad_00[0x3C0];
    /* 0x3C0 */ f32 angle;
} TransportSpreadPartsDataView;


/* Spreads the parts of one end a frame at a time, starting with part 0; when part 3 arrives,
   returns the hero to state 0, plays a sound and sets the given state. */
void transport_spread_parts_us(struct Moby *m, s32 index, s32 state) {
    Vars *v = m->pvar;
    f32 *angle;
    f32 step, target;
    s32 i;
    s32 effect;
    struct SoundSlot *e;
    if (v->state == -1) {
        v->state = 0;
        v->speed = 0.0f;
        v->target = transport_part_goal_angle(0, -1);
    }
    angle = (f32 *)((u8 *)v + 0x3C0 + (index << 7) + v->state * 0x20);
    target = transport_part_goal_angle(3, -1);
    step = angle_approach(angle, &v->speed, target, (DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME_SQUARED), 45.0f, 0);
    for (i = 3; i > v->state; i--) {
        f32 *p = (f32 *)((index << 7) + (u32)v + (i << 5));
        ((TransportSpreadPartsData *)p)->angle = angle_add_us(((TransportSpreadPartsData *)p)->angle, step);
    }
    if (angle_sub_us(((TransportSpreadPartsDataView *)((u8 *)v + ((v->state << 5) + (index << 7))))->angle, v->target) <= 0.0f) {
        if (v->state < 3) {
            v->state++;
            v->target = transport_part_goal_angle(v->state, -1);
        } else {
            v->speed = 0.0f;
            v->state = -1;
            D_001A74A4[0] = 0;
            hero_change_state_us(0, 1);
            effect = v->effect;
            if (effect != -1) {
                e = sound_slots_base_us + (effect << 7);
                if (e->owner == m && e->state) {
                    sound_stop_us(effect);
                }
            }
            v->effect = -1;
            v->effect = moby_play_sound_us(0, 4, m);
            moby_set_state(m, state, -1);
        }
    }
}
/* localdecomp:end func_L03_00397998 */
