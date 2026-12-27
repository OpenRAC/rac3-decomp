#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_anim_set.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_moby.h"
#include "structs/moby_types.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 cosine_ease(f32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations of 3C3280.c's earlier functions (tools/port_from_us.py) */
extern void vec_scale(f32 *, void *, f32);
s32 moby_draw_submit(s32, s32, s32, s32);

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3CD8);

/* localdecomp:start func_003C3CF0 */
extern void moby_anim_keys();
/* Cuts the moby straight to keyframe key of sequence seq, without blending. The key is clamped
   to the sequence's last one, and the following key wraps to 0. */
void moby_anim_cut(struct Moby *moby, s32 seq, s32 key) {
    s32 clamped_key;
    s32 last_key;
    clamped_key = key;
    if (!(key < moby->pclass->sequences[seq]->frame_count)) clamped_key = moby->pclass->sequences[seq]->frame_count - 1;
    moby->prev_seq = seq;
    moby->prev_key = clamped_key;
    moby->cur_key = clamped_key + 1;
    last_key = moby->pclass->sequences[seq]->frame_count - 1;
    if (last_key < moby->cur_key) moby->cur_key = last_key;
    moby->cur_seq = seq;
    *(s32 *)&*(s32 *)&moby->anim_time = 0;
    if (!(moby->cur_key < moby->pclass->sequences[seq]->frame_count)) moby->cur_key = 0;
    moby_anim_keys(moby);
    moby->anim_step = *(f32 *)moby->prev_keyframe;
    moby->anim_flags &= 0xFD;
    moby->loop_sound = moby->pclass->sequences[seq]->sound;
}
/* localdecomp:end func_003C3CF0 */

/* localdecomp:start func_003C3DC8 */
extern vu0_q anim_pose_slot_data[];
extern void moby_play_triggers_until(void *, s32, u16);
extern s32 anim_pose_slot_claim();
extern void capture_moby_blend_pose();
/* Blends the moby from its current pose to keyframe key of sequence seq over the given ticks,
   saving the current pose in a slot if a blend or joint layer is in progress. With no ticks it
   cuts straight there. */
void moby_anim_blend(struct Moby *moby, s32 seq, s32 key, s32 ticks) {
    s32 pose_slot;
    if (key >= moby->pclass->sequences[seq]->frame_count) key = moby->pclass->sequences[seq]->frame_count - 1;
    if (ticks <= 0) {
        moby_anim_cut(moby, seq, key);
        return;
    }
    if (moby->prev_seq == moby->cur_seq) {
        if (moby->anim_flags & 2) moby->anim_time = 0.0f;
    }
    if (key >= 1 && key <= 11) moby_play_triggers_until(moby, seq, key);
    if (moby->anim_time > 0.025f || moby->anim_layer != 0 || moby->first_joint_layer != 0) {
        pose_slot = anim_pose_slot_claim(moby);
        if (pose_slot >= 0) {
            capture_moby_blend_pose(moby, pose_slot | 0x300);
            anim_pose_slot_data[pose_slot] = *(vu0_q *)&moby->bsphere_class;
            if (moby->prev_seq != 0xFF) moby->prev_seq2 = moby->prev_seq;
            moby->prev_seq = 0xFF;
            moby->prev_key = pose_slot;
        }
    }
    moby->cur_key = key;
    moby->cur_seq = seq;
    moby_anim_keys(moby);
    moby->anim_speed = 1.0f;
    moby->anim_time = 0.0f;
    moby->anim_step = 1.0f / (f32)ticks;
    moby->anim_flags &= 0xFD;
    moby->loop_sound = moby->pclass->sequences[seq]->sound;
}
/* localdecomp:end func_003C3DC8 */
TEXT_PADDING(4);


LINKER_REMNANT("asm/boot_elf/remnants", func_003C3F80);

extern f32 fast_cos(f32);
/* localdecomp:start func_003C3FA0 */
extern f32 fast_cos (f32);

/* Interpolates from a to b by t along a half cosine wave, easing in and out. Returns the exact
   end values when t is 0 or 1. */
f32 cosine_ease (f32 a, f32 b, f32 t)
{
  f32 weight;
  if (t == 0.0f)
    return a;
  if (t == 1.0f)
    return b;
  weight = (1.0f - fast_cos (t * 3.1415927f)) * 0.5f;
  return a + (b - a) * weight;
}
/* localdecomp:end func_003C3FA0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4038);

extern vu0_v4 collision_hit_position;
s32 coll_line(vu0_v4 *, vu0_v4 *, s32, s32, s32);
/* localdecomp:start func_003C40E8 */
s32 coll_line(vu0_v4 *, vu0_v4 *, s32, s32, s32);
/* Casts a ray straight down from dz above pos to height 0.01 and returns the height of the hit,
   or 0 when nothing is hit. */
f32 raycast_down_height_front(vu0_v4 *pos, s32 flags, s32 ignore, f32 dz) {
    vu0_v4 bottom = *pos;
    vu0_v4 top = *pos;
    bottom.z = 0.01f;
    top.z += dz;
    if (coll_line(&top, &bottom, flags | 2, ignore, 0)) return collision_hit_position.z;
    return 0.0f;
}
/* localdecomp:end func_003C40E8 */

/* localdecomp:start func_003C4158 */
extern vu0_v4 hero_gravity_center;
extern void gravity_direction();
/* Casts a ray from scale units above pos, along the local up direction, towards the point in
   `hero_gravity_center`. Writes the hit point to out and returns 1, or writes that point and returns 0. */
s32 raycast_to_gravity_center_front(vu0_v4 *out, void *pos, s32 flags, s32 ignore, f32 scale) {
    vu0_v4 center, start, up;
    vu0_q x, y;
    gravity_direction(pos, &up, 1);
    center = hero_gravity_center;
    vec_scale((f32 *)&start, &up, scale);

    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)pos));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(start));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(start) : "j"(x));
    if (coll_line(&start, &center, flags | 2, ignore, 0)) {
        *out = collision_hit_position;
        return 1;
    }
    *out = center;
    return 0;
}
/* localdecomp:end func_003C4158 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4240);
