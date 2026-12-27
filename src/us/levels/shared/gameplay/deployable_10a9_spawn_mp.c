#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/mp_hero.h"

/*
 * NTSC-U version of `deployable_10a9_spawn_mp`. Constants changed from PAL to NTSC-U: 25 -> 30;
 * 0.0048 -> 0.00333333.
 */
/* localdecomp:start func_L39_00551E00 */
extern struct Moby *func_003C24B0_00551E00(s32, s32);
extern f32 func_L39_005B25C8_00551E00(void);
extern void func_0038CF68_00551E00(void *, void *, f32);
extern void gravity_up_mp(u8 *, u8 *, u8 *);

/* Spawns a moby of class 0x10A9 at a2 with a start vector a3, a random angle and fixed speeds,
 * linked to a1, in state 1 or 0 depending on a4, at 3.25 times its class scale. */
struct Moby *deployable_10a9_spawn_mp_us(s32 a0, struct MpHero *a1, u8 *a2, u8 *a3, s32 a4, f32 a5) {
    struct Moby *object = func_003C24B0_00551E00(0x10A9, 0x80);
    struct Deployable10a93Vars *state;
    u8 stamp;
    u8 *pos;
    u8 *vec;
    if (object != 0) {
        state = object->pvar;
        stamp = 0xFF;
        object->draw_dist = stamp;
        object->update_dist = stamp;
        if (a4 != 0) {
            object->state = 1;
        } else {
            object->state = 0;
        }
        vec = &object->matrix[2];
        pos = &object->position;
        *(vu0_q *)pos = *(vu0_q *)a2;
        *(vu0_q *)&state->unk_00 = *(vu0_q *)a3;
        state->angle = func_L39_005B25C8_00551E00();
        state->unk_18 = 0.005f;
        state->unk_1C = 0.01f;
        state->unk_24 = -1;
        state->unk_28 = a5;
        state->unk_30 = 0x1E;
        state->unk_14 = 0;
        state->ratchet = a1;
        object->scale = object->pclass->scale * 3.25f;
        object->opacity = 0x14;
        object->mode_flags |= 0x100;
        *(s32 *)&object->parent = a0;
        object->matrix[0] = a1->body_moby->matrix[0];
        object->matrix[1] = a1->body_moby->matrix[1];
        object->matrix[2] = a1->body_moby->matrix[2];
        func_0038CF68_00551E00(&object->matrix[1], &object->matrix[1], state->unk_18);
        func_0038CF68_00551E00(vec, vec, state->unk_1C);
        object->mode_flags |= 4;
        object->collision = 0;
        state->unk_70 = a1 != 0 && a1->magnet_mode != 0;
        gravity_up_mp(a1, pos, &state->unk_60);
        func_0038CF68_00551E00(&state->unk_60, &state->unk_60, 0.00333333341f);
    }
    return object;
}
/* localdecomp:end func_L39_00551E00 */
