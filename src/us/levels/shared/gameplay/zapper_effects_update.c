#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `zapper_effects_update` in src/levels/shared/gameplay/zapper_common_update.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"

/* localdecomp:start func_L05_003C0C98 */
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void draw_callback2_add(void *, void *);
extern void zapper_glow_draw_us(void);
extern void joint_layer_target_scale_by_flag_us(struct Moby *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 camera_position_l05_us;
__asm__(".extern D_L05_001DEB48, 4");
extern s32 zapper_exhaust_particle_count_us;
__asm__(".extern D_L05_001DEB4C, 4");
extern f32 zapper_exhaust_position_jitter_us;
__asm__(".extern D_L05_001DEB58, 4");
extern f32 zapper_exhaust_speed_min_us;
__asm__(".extern D_L05_001DEB5C, 4");
extern f32 zapper_exhaust_speed_max_us;
__asm__(".extern D_L05_001DEB90, 8");
extern u8 zapper_exhaust_particle_spec_us[8];

/* Steps an enemy moby: ticks its timers, counts frames, adds a draw callback, applies hit
 * reactions, triggers `moby_ground_probe` when the hero is close, and spawns a few jittered particles
 * along its facing. */
void zapper_effects_update_us(struct Moby *a0) {
    struct ZapperVars *v;
    s32 i;
    vu0_v4 p;
    vu0_v4 r;
    vu0_v4 d;
    vu0_v4 m[4];

    v = a0->pvar;
    timer_tick_us(&v->timer_2D0);
    timer_tick_short_us(&v->timer_2D4);
    if (a0->state_time < 0xFFFF) {
        a0->state_time += 1;
    }
    draw_callback2_add(zapper_glow_draw_us, a0);
    joint_layer_target_scale_by_flag_us(a0, v->layer, 2, 1, 2.5f);
    if (a0->in_view != 0 && vec_distance_squared(&camera_position_l05_us, &a0->position) < 1024.0f) {
        moby_ground_probe(a0);
        a0->shadow_range = 0x1E;
    }
    p = a0->position;
    vec_set_length_us(&d, &a0->matrix[2], 0.6f);
    vec_add_ab(&p, &p, &d);
    for (i = 0; i < zapper_exhaust_particle_count_us; i++) {
        vec_jitter_us(&p, zapper_exhaust_position_jitter_us);
        vec_set_length_us(&r, &a0->matrix[2], rand_range_us(zapper_exhaust_speed_min_us, zapper_exhaust_speed_max_us) * 0.0166666675f);
        particle_spawn_type_56(&p, &r, zapper_exhaust_particle_spec_us, rand_below_us(2), rand_below_us(3) - 1);
    }
}
/* localdecomp:end func_L05_003C0C98 */
