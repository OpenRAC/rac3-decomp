#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hit_counter_update.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L19_003553A0 */
typedef struct {
    s32 target_a;
    s32 target_b;
    s32 watch_a;
    s32 watch_b;
    s32 hits_left;
    s32 start_hidden;
    s32 pad18;
    u8 *breaker;
    u8 pad20[4];
    f32 fade;
} HitCounterVars;

extern u8 *moby_array;
__asm__(".extern D_L19_001DD6C4, 4");
extern f32 hit_counter_marker_side_offset;
__asm__(".extern D_L19_001DD6C0, 4");
extern f32 hit_counter_marker_height;
__asm__(".extern D_L19_001DD6BC, 4");
extern f32 hit_counter_marker_size;
__asm__(".extern D_L19_001DD6B8, 4");
extern s32 hit_counter_marker_colour;
extern u8 game_cameras[];
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *particle_spawn_icon(u8 *, struct Moby *, s32, s32, u8, s16, u8, f32);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void hit_counter_draw(u8 *);


/* Update of a counted-hit object. While it is in use it shows a marker above itself for the hits
   still needed and draws its ring effect; once the moby that broke it is gone it flags up to two
   mobys as triggered, fades out over time and moves to state 4. */
void hit_counter_update(struct Moby *moby) {
    struct HitCounterVars *pvars = moby->pvar;
    s32 id;
    u8 *watched;
    u8 breaker_state;
    HitCounterUpdateCamera *camera;
    f32 marker_pos[4] __attribute__((aligned(16)));

    switch (moby->state) {
    case 0:
        if (pvars->start_hidden != 0) {
            moby->collision = 0;
            moby->mode_flags |= 0x41;
        }
        /* With nothing to watch it skips straight to state 2; case 0 also falls through to the
           check below. */
        pvars->timer = 1.0f;
        if (pvars->watch_a == -1 && pvars->watch_b == -1) {
            moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
    /* States 0xFE and 0xFD mean a moby slot is dead; wait in state 1 until both watched mobys
       are. */
    case 1:
        id = pvars->watch_a;
        if (id == -1 || (watched = (u8 *)((id << 8) + (s32)moby_array), watched[0x20] == 0xFE) || watched[0x20] == 0xFD) {
            id = pvars->watch_b;
            if (id == -1 || (watched = (u8 *)((id << 8) + (s32)moby_array), watched[0x20] == 0xFE) || watched[0x20] == 0xFD) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 3:
        if (&pvars->breaker->bsphere == 0 || ((breaker_state = pvars->breaker->state) != 0xFE && breaker_state != 0xFD)) {
            break;
        }
        if (pvars->target_a != -1) {
            moby_set_triggered(moby_array + (pvars->target_a << 8), 1);
        }
        if (pvars->target_b != -1) {
            moby_set_triggered(moby_array + (pvars->target_b << 8), 1);
        }
        approach_float(&pvars->timer, 0.0f, 0.019867551f);
        if (pvars->timer <= 0.0f) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    if (moby->in_view != 0 && pvars->timer > 0.0f) {
        if (pvars->hits_left != 0) {
            camera = game_cameras;
            marker_pos[0] = fast_cos(angle_add(1.5707964f, camera->angle)) * hit_counter_marker_side_offset;
            marker_pos[1] = fast_sin(angle_add(1.5707964f, camera->angle)) * hit_counter_marker_side_offset;
            marker_pos[2] = 0.0f;
            vec_add_ba(marker_pos, marker_pos, &moby->position);
            marker_pos[2] += hit_counter_marker_height;
            particle_spawn_icon((u8 *)marker_pos, moby, pvars->hits_left + 2, hit_counter_marker_colour, 0x20, 2, 0xFF, hit_counter_marker_size);
        }
        if (pvars->timer > 0.0f) {
            draw_callback_add(hit_counter_draw, moby);
        }
    }
    if (moby->in_view != 0) {
        moby_colour_pulse(moby, pvars->phase, 0x80909090, 0x80404040, 0.073303834f);
    }
}
/* localdecomp:end func_L19_003553A0 */
