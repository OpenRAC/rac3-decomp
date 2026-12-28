#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `phoenix_collectible_b7_pickup_start` in
 * src/levels/03_starship_phoenix/gameplay/phoenix_collectible_b7_glow_draw.c. Constants changed
 * from PAL to NTSC-U: 8 -> 10; 50 -> 60.
 */
#include "vu0.h"

/* localdecomp:start func_L03_003C4508 */
#include "structs/phoenix_class.h"
extern struct Hero hero_us;
extern u8 mirror_mode_enabled_us;
extern s32 phoenix_collectible_pickup_active_us;
extern void moby_update_bounds_us(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void fade_to_black_us(s32);
extern void hero_restore_character(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_request_us(s32, s32);
extern void stream_voice_play_preloaded_us(void);

/* Starts a scripted scene at the moby: places the hero and camera around the moby's angle, plays a
 * sound, sets the hero animation, sets hero state 0x74, and sets the moby to state 2 with a 60
 * frame timer; may call `stream_voice_request_us` or `stream_voice_play_preloaded_us` on save-data conditions. */
void phoenix_collectible_b7_pickup_start_us(struct Moby *a0) {
    struct PhoenixCollectibleVars *q = a0->pvar;
    f32 v[4];
    f32 w[4];
    f32 v2[4];
    f32 w2[4];
    struct Hero *h;
    a0->collision = 0;
    moby_update_bounds_us(a0);
    v[0] = fast_cos_us(q->position.w) * 2.5f;
    v[1] = fast_sin_us(q->position.w) * 2.5f;
    v[2] = 0.0f;
    vec_add_ab(v, v, &q->position);
    qzero(w);
    w[2] = angle_add_us(q->position.w, DEG_TO_RAD(180.0f));
    fade_to_black_us(10);
    h = &hero_us;
    if (h->body_kind == 3) {
        hero_restore_character(0);
    }
    hero_teleport(v, w, 0x74, 0);
    moby_play_sound_us(0, 0, a0);
    v2[0] = fast_cos_us(q->position.w) * 1.25f;
    v2[1] = fast_sin_us(q->position.w) * 1.25f;
    v2[2] = 0.0f;
    v2[0] = v2[0] + fast_cos_us(angle_add_us(q->position.w, DEG_TO_RAD(90.0f))) * 4.0f;
    v2[1] = v2[1] + fast_sin_us(angle_add_us(q->position.w, DEG_TO_RAD(90.0f))) * 4.0f;
    vec_add_ab(v2, v2, &q->position);
    v2[2] = v2[2] + 1.0f;
    qzero(w2);
    w2[2] = angle_sub_us(q->position.w, DEG_TO_RAD(90.0f));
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
    phoenix_collectible_pickup_active_us = 1;
    a0->state = 2;
    q->timer = 0x3C;
    if (sound_stream_state_us.unk_6C == 0) {
        if (sound_stream_state_us.unk_24 == -1 && sound_stream_state_us.unk_94 == 0) {
            stream_voice_request_us(0xEB8, 0);
        }
    }
    if (sound_stream_state_us.unk_76 == 0 && sound_stream_state_us.unk_9E == 3 && sound_stream_state_us.unk_98 < 0x1B58) {
        stream_voice_play_preloaded_us();
    }
}
/* localdecomp:end func_L03_003C4508 */
