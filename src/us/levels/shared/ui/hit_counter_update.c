#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `hit_counter_update`. Constants changed from PAL to NTSC-U: 0.0198676 ->
 * 0.0166667; 0.0733038 -> 0.0610865.
 */
#include "vu0.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L19_003543A8 */
typedef struct {
    s32 id0;
    s32 id1;
    s32 id2;
    s32 id3;
    s32 count;
    s32 flag;
    s32 pad18;
    u8 *other;
    u8 pad20[4];
    f32 timer;
} HitCounterVars;

extern u8 *D_L19_001DF71C_003543A8;
__asm__(".extern D_L19_001DD704, 4");
extern f32 hit_counter_marker_side_offset_us;
__asm__(".extern D_L19_001DD700, 4");
extern f32 hit_counter_marker_height_us;
__asm__(".extern D_L19_001DD6FC, 4");
extern f32 hit_counter_marker_size_us;
__asm__(".extern D_L19_001DD6F8, 4");
extern s32 hit_counter_marker_colour_us;
extern u8 D_L19_001E2100_003543A8[];
extern void func_L01_00441FB8_003543A8(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern u8 *particle_spawn_icon(u8 *, struct Moby *, s32, s32, u8, s16, u8, f32);
extern void func_L01_004026A0_003543A8(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void hit_counter_draw(u8 *);


/* Update of a counted-hit object. While it is in use it shows a marker above itself for the hits
   still needed and draws its ring effect; once the moby that broke it is gone it flags up to two
   mobys as triggered, fades out over time and moves to state 4. */
void hit_counter_update_us(struct Moby *self) {
    struct HitCounterVars *v = self->pvar;
    s32 id;
    u8 *m;
    u8 st;
    HitCounterUpdateCamera *cam;
    f32 pos[4] __attribute__((aligned(16)));

    switch (self->state) {
    case 0:
        if (v->start_hidden != 0) {
            self->collision = 0;
            self->mode_flags |= 0x41;
        }
        v->timer = 1.0f;
        if (v->watch_a == -1 && v->watch_b == -1) {
            func_L01_00441FB8_003543A8(self, 2, -1);
        } else {
            func_L01_00441FB8_003543A8(self, 1, -1);
        }
    case 1:
        id = v->watch_a;
        if (id == -1 || (m = (u8 *)((id << 8) + (s32)D_L19_001DF71C_003543A8), m[0x20] == 0xFE) || m[0x20] == 0xFD) {
            id = v->watch_b;
            if (id == -1 || (m = (u8 *)((id << 8) + (s32)D_L19_001DF71C_003543A8), m[0x20] == 0xFE) || m[0x20] == 0xFD) {
                func_L01_00441FB8_003543A8(self, 2, -1);
            }
        }
        break;
    case 3:
        if (&v->breaker->bsphere == 0 || ((st = v->breaker->state) != 0xFE && st != 0xFD)) {
            break;
        }
        if (v->target_a != -1) {
            moby_set_triggered(D_L19_001DF71C_003543A8 + (v->target_a << 8), 1);
        }
        if (v->target_b != -1) {
            moby_set_triggered(D_L19_001DF71C_003543A8 + (v->target_b << 8), 1);
        }
        approach_float_us(&v->timer, 0.0f, NTSC_FRAME_TIME);
        if (v->timer <= 0.0f) {
            func_L01_00441FB8_003543A8(self, 4, -1);
        }
        break;
    }
    if (self->in_view != 0 && v->timer > 0.0f) {
        if (v->hits_left != 0) {
            cam = D_L19_001E2100_003543A8;
            pos[0] = fast_cos_us(angle_add_us(1.5707964f, cam->angle)) * hit_counter_marker_side_offset_us;
            pos[1] = fast_sin_us(angle_add_us(1.5707964f, cam->angle)) * hit_counter_marker_side_offset_us;
            pos[2] = 0.0f;
            vec_add_ba(pos, pos, &self->position);
            pos[2] += hit_counter_marker_height_us;
            particle_spawn_icon((u8 *)pos, self, v->hits_left + 2, hit_counter_marker_colour_us, 0x20, 2, 0xFF, hit_counter_marker_size_us);
        }
        if (v->timer > 0.0f) {
            func_L01_004026A0_003543A8(hit_counter_draw, self);
        }
    }
    if (self->in_view != 0) {
        moby_colour_pulse(self, v->phase, 0x80909090, 0x80404040, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
    }
}
/* localdecomp:end func_L19_003543A8 */
