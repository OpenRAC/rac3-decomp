#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/sound.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003977B8 */
typedef struct {
    /* 0x00 */ f32 angle;
    /* 0x04 */ u8 pad[0x1C];
} Row;
typedef struct {
    /* 0x000 */ u8 pad[0x3C0];
    /* 0x3C0 */ f32 angle;
} Angle;
typedef struct {
    u8 pad0[0x3C0];
    Row row[2][4];
    u8 pad4C0[0x10];
    f32 target;
    f32 velocity;
    u8 pad4D8[0x10];
    s32 handle;
    s16 phase;
} State;
extern f32 transport_part_goal_angle(s32, s32);
extern f32 angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void sound_stop_us(s32);
extern void moby_set_state(void *, s32, s32);
extern u8 sound_slots_base_us[];

/* Swings a four-part angled arm (row per axis) toward targets one phase at a time with
 * angle_approach; when the last phase is reached it stops the sound and switches the moby to the
 * next state. */
void transport_fold_parts_us(struct Moby *self, s32 axis, s32 next) {
    State *p = self->pvar;
    f32 angle;
    s32 i;
    if (p->phase == -1) {
        p->velocity = 0.0f;
        p->phase = 3;
        p->target = transport_part_goal_angle(3, 1);
    }
    angle = angle_approach(&p->row[axis][p->phase],
        transport_part_goal_angle(0, 1), (DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME_SQUARED), 45.0f, &p->velocity, 0);
    for (i = 3; i > p->phase; i--) {
        ((Angle *)((u8 *)p + axis * 0x80 + i * 0x20))->angle = angle_add_us(((Angle *)((u8 *)p + axis * 0x80 + i * 0x20))->angle, angle);
    }
    if (angle_sub_us(((Angle *)((u8 *)p + (axis * 0x80 + p->phase * 0x20)))->angle, p->target) >= 0.0f) {
        if (p->phase > 0) {
            p->target = transport_part_goal_angle(--p->phase, 1);
        } else {
            p->velocity = 0.0f;
            p->phase = -1;
            if (p->handle != -1 && ((struct SoundSlot *)(sound_slots_base_us + p->handle * 0x80))->owner == self && ((struct SoundSlot *)(sound_slots_base_us + p->handle * 0x80))->state) {
                sound_stop_us(p->handle);
            }
            p->handle = -1;
            moby_set_state(self, next, -1);
        }
    }
}
/* localdecomp:end func_L03_003977B8 */
