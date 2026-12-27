#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* NTSC-U timing counterpart of `breakable_l07_update`. */
/* localdecomp:start func_L07_003D6ED0 */
extern f32 breakable_l07_debris_up_speed_us;
extern f32 D_L07_001DE938;
extern s32 breakable_l07_burst_duration_us;
extern s32 breakable_l07_burst_interval_us;
extern s32 annihilation_frame_counter_us;
extern struct AnnihilationCamera annihilation_camera_us;
__asm__(".extern D_L07_001DE934, 4");
__asm__(".extern D_L07_001DE938, 4");
__asm__(".extern D_L07_001DE93C, 4");
__asm__(".extern D_L07_001DE940, 4");
/* Update for a destructible object. Damage accumulates and breaks pieces off each time it passes
   a threshold; when hit points run out it throws debris, drops bolts, hides, keeps bursting for a
   while and is then removed. */
void breakable_l07_update_us(struct Moby *obj) {
    extern struct MobyHit *damage_queue_get(void *, s32, s32);
    extern void moby_explosions_l07_spawn(void *, s32, s32, f32, f32, f32, f32, s32);
    extern void moby_play_sound_us(s32, s32, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32,
                                 f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
    extern void bolts_drop_level(void *, s32, f32);
    extern void moby_set_state(s32, s32, s32);
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(void *);
    struct BreakableVars *state = obj->pvar;
    struct MobyHit *actor;
    f32 ratio, zero, size;
    s32 life;
    switch (obj->state) {
    case 0:
        actor = damage_queue_get(obj, -1, 1);
        if (actor == 0) break;
        state->unk_08 += actor->damage;
        if (state->unk_08 > state->unk_0C) {
            f32 radius = 4.0f;
            f32 speed = 1.5f;
            state->unk_04 -= state->unk_0C;
            *(s32 *)&state->unk_08 = 0;
            zero = state->unk_08;
            ratio = obj->scale / obj->pclass->scale;
            moby_explosions_l07_spawn(obj, 5, 255, zero, radius, speed, ratio, 1);
            moby_explosions_l07_spawn(obj, 5, 255, zero, radius, speed, ratio, 1);
        }
        if (state->unk_04 <= 0.0f) {
            moby_play_sound_us(0, 0, obj);
            {
                vu0_v4 v = {0};
                v.z = 1.0f;
                vec_scale_us(&v, &v, breakable_l07_debris_up_speed_us * 0.016666668f);
                size = rand_range_us(20.0f, 40.0f);
                life = rand_int_us(70, 100);
                crate_debris_spawn_us(obj, 127, &v, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                                  D_L07_001DE938, size, life, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            }
            bolts_drop_level(obj, 1, 0.0f);
            {
                struct AnnihilationCamera *g = &annihilation_camera_us;
                g->state = 0;
                g->timer = 30;
                g->scale = 1.0f;
            }
            obj->in_view = 0;
            {
                s32 count = breakable_l07_burst_duration_us;
                obj->mode_flags |= 1;
                state->timer = count;
            }
            moby_set_state((s32)obj, 1, -1);
        }
        break;
    case 1:
        if (annihilation_frame_counter_us % breakable_l07_burst_interval_us == 0) {
            ratio = obj->scale / obj->pclass->scale;
            moby_explosions_l07_spawn(obj, 5, 255, 0.0f, 4.0f, 1.5f, ratio, 2);
        }
        if (timer_tick_us(state)) moby_set_state((s32)obj, 2, -1);
        break;
    case 2:
        moby_remove_us(obj);
        return;
    }
    obj->hit = 255;
}
/* localdecomp:end func_L07_003D6ED0 */
