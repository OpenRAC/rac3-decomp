#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"

/*
 * NTSC-U version of `teleport_flash_draw` in
 * src/levels/05_daxx/gameplay/breakable_spinner_update.c. Constants changed from PAL to NTSC-U:
 * 0.0558505 -> 0.0465421.
 */
#include "vu0.h"
#include "structs/moby.h"
extern f32 angle_add_us(f32, f32);

/* localdecomp:start func_L05_0035F1F8 */
extern vu0_v4 camera_position_l05_us;
extern f32 fast_cos_us(f32);
extern void moby_sounds_stop(void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void fx_warp_disc(void *, s32, s32, s32, s32, s32, s32, f32, f32);

/* Builds a quad of points from the moby's position and direction, with fading alpha from its
 * timers, and submits it via `fx_warp_disc`. Also restores the moby's visibility fields when a
 * flag runs out. */
void teleport_flash_draw_us(struct Moby *o) {
    vu0_v4 q[4];
    vu0_v4 e;
    struct TeleportFlashVars *v;
    f32 t;
    f32 sz;
    s32 n;
    s32 al;
    s32 col;

    v = o->pvar;
    t = 1.0f - __builtin_fabsf(1.0f - (f32)(v->unk_BE - 1) * 2.0f / (f32)(v->unk_BC - 2));
    if (t < 0.0f) {
        return;
    }
    t = (1.0f - fast_cos_us(t * 3.1415927f)) * 0.5f;
    n = (f32)(v->unk_BC - 2) * 0.5f;
    sz = t * 0.6f;
    if (v->unk_CE != 0 && n >= v->unk_BE) {
        if (v->unk_CE == 2) {
            o->mode_flags &= 0xFFBE;
            o->mode_flags |= o->pclass->mode_flags & 0x1000;
            o->collision = o->pclass->collision;
        } else {
            o->collision = 0;
            o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(o, 1);
        }
        v->unk_CE = 0;
    }
    vec_sub_ab(&q[0], &camera_position_l05_us, &o->position);
    vec_set_length_us(&q[0], &q[0], o->scale * 15.5f + 2.0f);
    vec_set_length_us(&q[2], &o->matrix[2], o->scale * 12.0f + 2.0f);
    vec3_cross_us(&q[1], &q[2], &q[0]);
    vec_set_length_us(&q[1], &q[1], o->scale * 26.0f + 2.0f);
    vec_set_length_us(&e, &q[2], -1.8f);
    vec_add_ba(&q[3], &o->position, &e);
    vec_scale_us(&q[0], &q[0], 0.5f);
    vec_add_ab(&q[3], &q[3], &q[0]);
    v->warp_texture = angle_add_us(v->warp_texture, DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME);
    if (t < 0.05f) {
        al = (u8)(s32)(t * 20.0f * 127.0f);
    } else {
        al = 0x7F;
    }
    col = (al << 24) | 0x808080;
    fx_warp_disc(q, 0x40, col, col, col, 0x4D, -1, sz, v->warp_texture);
}
/* localdecomp:end func_L05_0035F1F8 */
