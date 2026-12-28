#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/multiplayer_menu.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L39_0054CB98 */
extern struct Moby *moby_spawn_us(s32, s32);
extern float rand_range_mp_us(float, float);
extern s32 gravity_slot_alloc(struct Moby *, u8 *, float, float, float);
extern void moby_update_bounds_us(struct Moby *);

/* Spawns a moby of class 0x1090 at the given position with the given direction and parameters, sets
 * random turn rates and a scale, and returns it (or 0 if the spawn fails). */
struct Moby *moby_1090_piece_spawn_us(s32 a0, u8 *position, u8 *direction, s32 a3, s32 a4, s32 a5) {
    struct Moby *object = moby_spawn_us(0x1090, 0x80);
    struct ClassL39_0054cb98Vars *state;
    float first, second;
    u8 stamp;
    if (object != 0) {
        state = object->pvar;
        stamp = 0xFF;
        object->state = 0;
        object->draw_dist = stamp;
        object->update_dist = stamp;
        *(s32 *)&object->parent = a0;
        *(vu0_q *)&object->position = *(vu0_q *)position;
        *(vu0_q *)&state->unk_00 = *(vu0_q *)direction;
        object->scale = 0.01f;
        state->unk_40 = a5;
        first = rand_range_mp_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        state->unk_10 = first;
        second = rand_range_mp_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        state->unk_30 = a0;
        state->unk_3C = a4;
        state->unk_38 = a3;
        state->unk_18 = 0;
        state->second = second;
        state->gravity = gravity_slot_alloc(object, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds_us(object);
    }
    return object;
}
/* localdecomp:end func_L39_0054CB98 */
