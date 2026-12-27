#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void sprite_jet_emit_us(void *, void *, void *);
extern s32 timer_tick_us(void *);

/* localdecomp:start func_L10_003C4900 */
__asm__(".extern D_L10_001DE90C_003C4900, 4");
__asm__(".extern D_L10_001DE910_003C4900, 4");
extern f32 D_L10_001DE90C_003C4900;
extern s32 D_L10_001DE910_003C4900;
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern u8 D_L10_001D66B0_003C4900[8];
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Steps a breakable moby: picks a random direction and timer, waits to be hit, then plays a sound,
 * spawns debris, hides itself, flies along its direction until the timer ends, and removes itself
 * with moby_remove. */
void spraying_breakable_update_us(struct Moby *m) {
    struct SprayingBreakableVars *v = m->pvar;
    f32 a;
    s32 t;
    f32 f;

    switch (m->state) {
    case 0:
        a = rand_angle_us();
        v->base_velocity.x = fast_cos_us(a);
        v->base_velocity.y = fast_sin_us(a);
        v->base_velocity.z = rand_range_us(-0.5f, 0.5f);
        v->base_velocity.w = 0.0f;
        vec_set_length_us(v, v, 1.0f);
        t = D_L10_001DE910_003C4900;
        f = D_L10_001DE90C_003C4900;
        v->lifetime = t;
        v->unk_14 = m->scale / f;
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (damage_queue_get(m, -1, 0) != 0) {
            moby_play_sound_us(0, 0, m);
            crate_debris_spawn_us(m, 0xF, D_L10_001D66B0_003C4900, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                              3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            m->in_view = 0;
            m->mode_flags |= 1;
            bolts_drop_level(m, 1, 0.0f);
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        sprite_jet_emit_us(m, &m->position, v);
        if (timer_tick_us(&v->lifetime) != 0) {
            moby_set_state(m, 3, -1);
        }
        break;
    case 3:
        moby_remove_us(m);
        return;
    }
    m->hit = 0xFF;
}
/* localdecomp:end func_L10_003C4900 */
