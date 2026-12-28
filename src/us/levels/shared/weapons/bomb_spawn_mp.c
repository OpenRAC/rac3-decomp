#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `bomb_spawn_mp`. Constants changed from PAL to NTSC-U: 0.0628319 -> 0.0523599;
 * 0.125664 -> 0.10472.
 */

/* localdecomp:start func_L39_0054C618 */
extern struct Moby *func_003C24B0_0054C618(s32, s32);
extern float rand_range_mp_us(float, float);
extern s32 gravity_slot_alloc(struct Moby *, u8 *, float, float, float);
extern void func_003C7C38_0054C618(struct Moby *);

/* Spawns a class 0x108E moby at position with the given direction in its state, a small scale, two
 * random spin values and the three arguments stored; returns it (0 if the spawn failed). */
struct Moby *bomb_spawn_mp_us(s32 a0, u8 *position, u8 *direction, s32 a3, s32 a4, s32 a5) {
    struct Moby *object = func_003C24B0_0054C618(0x108E, 0x80);
    struct Bomb2Vars *state;
    float first, second;
    u8 stamp;
    if (object != 0) {
        state = object->pvar;
        stamp = 0xFF;
        object->state = 0;
        object->draw_dist = stamp;
        object->update_dist = stamp;
        *(vu0_q *)&object->position = *(vu0_q *)position;
        *(vu0_q *)&state->unk_00 = *(vu0_q *)direction;
        object->scale = 0.01f;
        state->ratchet = a5;
        first = rand_range_mp_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        state->spin_x = first;
        second = rand_range_mp_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        state->thrower_moby = a4;
        state->shot_id = a3;
        state->landed = 0;
        state->launcher = a0;
        state->spin_y = second;
        state->gravity = gravity_slot_alloc(object, 0, 1.0f, 1.0f, 1.0f);
        *(s32 *)&object->parent = a0;
        func_003C7C38_0054C618(object);
    }
    return object;
}
/* localdecomp:end func_L39_0054C618 */
