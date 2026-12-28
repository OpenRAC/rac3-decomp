#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"


/* localdecomp:start func_L02_00325328 */
#include "vu0.h"

extern struct Hero hero_us;
extern u8 mirror_mode_enabled_us;
extern s32 titanium_bolt_sequence_active_us;
extern StreamState sound_stream_state_us;
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void fade_to_black_us(s32);
extern void hero_body_restore(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_request_us(s32, s32);
extern void stream_voice_play_preloaded_us(void);
/* Starts the collection sequence of what is probably a Titanium Bolt: fades to black, moves the
   hero to a spot 2.5 units from the bolt facing it, sets up the scripted camera, puts the bolt on
   the hero and enters state 2. */
void titanium_bolt_collect_start_us(struct Moby *a0) {
    struct TitaniumBoltVars *q = a0->pvar;
    f32 v[4];
    f32 w[4];
    f32 v2[4];
    f32 w2[4];
    struct Hero *h;
    v[0] = fast_cos_us(q->pos.w) * 2.5f;
    v[1] = fast_sin_us(q->pos.w) * 2.5f;
    v[2] = 0.0f;
    vec_add_ab(v, v, &q->pos);
    qzero(w);
    w[2] = angle_add_us(q->pos.w, DEG_TO_RAD(180.0f));
    fade_to_black_us(10);
    h = &hero_us;
    if (h->body_kind == 3) {
        hero_body_restore(0);
    }
    hero_teleport(v, w, 0x74, 0);
    moby_play_sound_us(0, 0, a0);
    v2[0] = fast_cos_us(q->pos.w) * 1.25f;
    v2[1] = fast_sin_us(q->pos.w) * 1.25f;
    v2[2] = 0.0f;
    v2[0] = v2[0] + fast_cos_us(angle_add_us(q->pos.w, DEG_TO_RAD(90.0f))) * 4.0f;
    v2[1] = v2[1] + fast_sin_us(angle_add_us(q->pos.w, DEG_TO_RAD(90.0f))) * 4.0f;
    vec_add_ab(v2, v2, &q->pos);
    v2[2] = v2[2] + 1.0f;
    qzero(w2);
    w2[2] = angle_sub_us(q->pos.w, DEG_TO_RAD(90.0f));
    camera_scripted_set(0, v2, w2, 1, 0, 0);
    camera_scripted_set_position(0, v2);
    camera_scripted_set_angles(0, w2);
    a0->position = h->pos;
    a0->rotation = h->rot;
    if (a0->cur_seq != 1) {
        moby_anim_blend_us(a0, 1, 0, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled_us != 0) {
        a0->mode_flags |= 0x8000;
    }
    h->no_hold = 1;
    titanium_bolt_sequence_active_us = 1;
    a0->state = 2;
    q->timer = 0x3C;
    if (sound_stream_state_us.channels[1].handle == 0) {
        if (sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
            stream_voice_request_us(0xEB8, 0);
        }
    }
    if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded_us();
    }
}
/* localdecomp:end func_L02_00325328 */
