#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L40_003EE7A0 */
extern f32 D_001DB6EC_sda, D_001DB628_sda;
__asm__(".extern D_001DB6EC_sda, 4");
__asm__(".extern D_001DB628_sda, 4");
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 moby_move_and_collide(void *, void *, s32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* Moves a follower moby toward its target point with a spring-like velocity, damps and adds it,
 * pushes away when closer than 1.1 to the owner, and snaps to the target after 20 blocked frames;
 * mode 0x539 just copies the position. */
void squad_bot_steer_to_us(struct Moby *m, vu0_v4 *pos) {
    vu0_v4 delta;
    struct SquadBotSteerVars *d = m->pvar;
    f32 distance, length, amount, angle;
    if (d->unk_264 == 0x539) {
        m->position = *pos;
        return;
    }
    distance = vec_distance_xy_us(&m->position, &d->unk_340);
    vec_sub_ab(&delta, &d->position, &m->position);
    length = vec_length_us(&delta);
    if (length < D_001DB6EC_sda * 0.01666666753590107f) return;
    vec_scale_us(&delta, &delta, 0.04f);
    vec_sub_ab(&delta, &delta, &d->movement);
    if (distance > D_001DB628_sda) vec_scale_us(&delta, &delta, 0.13f);
    else vec_scale_us(&delta, &delta, 0.25f);
    delta.z *= 0.9f;
    vec_add_ab(&d->movement, &d->movement, &delta);
    if (moby_move_and_collide(m, &d->movement, 0, 0.7f, 0.4f, 0.0f)) {
        if (length > 10.0f) {
            if (++d->counter > 20) {
                m->position = d->position;
                d->counter = 0;
            }
        }
    } else d->counter = 0;
    if (distance < 1.1f) {
        amount = 1.1f - distance;
        angle = fast_atan2_us(d->unk_340.x - m->position.x, d->unk_340.y - m->position.y);
        d->movement.x -= amount * fast_cos_us(angle) * 0.1f;
        d->movement.y -= amount * fast_sin_us(angle) * 0.1f;
    }
}
/* localdecomp:end func_L40_003EE7A0 */
