#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `gadget_pickup_start` in
 * src/levels/19_thran_asteroid_belt/hero/gadget_pickup_update.c. Constants changed from PAL to
 * NTSC-U: 8 -> 10; 50 -> 60.
 */
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/stream.h"
extern struct Hero hero_us;
extern StreamState sound_stream_state_us;
extern s32 D_L19_001DF05C_003D7638;
extern void moby_set_state(void *, s32, s32);
extern void gadget_pickup_start_us(struct Moby *);
extern void hero_anim_set(s32, s32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_teleport(void *, void *, s32, s32);

/* localdecomp:start func_L19_003D7638 */
extern u8 mirror_mode_enabled_us;
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void fade_to_black_us(s32);
extern void hero_restore_character(s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void stream_voice_request_us(s32, s32);

/* Sets up a cutscene moby: places the camera and hero at positions around the moby, starts a
 * scripted camera and a hero anim, sets a global flag and a 60-frame counter, and moves the moby to
 * state 2. */
void gadget_pickup_start_us(struct Moby *a0) {
    struct GadgetPickupVars *q = a0->pvar;
    f32 v[4];
    f32 w[4];
    f32 v2[4];
    f32 w2[4];
    struct Hero *h;

    a0->in_view = 1;
    a0->mode_flags &= 0xFFFE;
    a0->scale = a0->pclass->scale;
    v[0] = fast_cos_us(q->angle) * 2.5f;
    v[1] = fast_sin_us(q->angle) * 2.5f;
    v[2] = 0.0f;
    vec_add_ab(v, v, q);
    qzero(w);
    w[2] = angle_add_us(q->angle, 3.1415927f);
    fade_to_black_us(10);
    h = &hero_us;
    if (h->body_kind == 3) {
        hero_restore_character(0);
    }
    hero_teleport(v, w, 0x74, 0);
    v2[0] = fast_cos_us(q->angle) * 1.25f;
    v2[1] = fast_sin_us(q->angle) * 1.25f;
    v2[2] = 0.0f;
    v2[0] = v2[0] + fast_cos_us(angle_add_us(q->angle, 1.5707964f)) * 4.0f;
    v2[1] = v2[1] + fast_sin_us(angle_add_us(q->angle, 1.5707964f)) * 4.0f;
    vec_add_ab(v2, v2, q);
    v2[2] = v2[2] + 1.0f;
    qzero(w2);
    w2[2] = angle_sub_us(q->angle, DEG_TO_RAD(90.0f));
    camera_scripted_set(0, v2, w2, 1, 0, 0);
    camera_scripted_set_position(0, v2);
    camera_scripted_set_angles(0, w2);
    a0->position = h->pos;
    a0->rotation = h->rot;
    if (a0->cur_seq != 1) {
        moby_anim_blend_us(a0, 1, 2, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled_us != 0) {
        a0->mode_flags |= 0x8000;
    }
    h->no_hold = 1;
    D_L19_001DF05C_003D7638 = 1;
    q->unk_14 = 0x3C;
    if (sound_stream_state_us.channels[1].handle == 0) {
        if (sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
            stream_voice_request_us(0xEB8, 0);
        }
    }
    moby_set_state(a0, 2, -1);
}
/* localdecomp:end func_L19_003D7638 */
