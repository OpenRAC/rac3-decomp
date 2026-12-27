#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_anim_cut.h"
#include "vu0.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 cosine_ease(f32, f32, f32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003C3920);

/* localdecomp:start func_003C3938 */
extern void vec_scale(f32 *, void *, f32);
typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ MobyAnimClass *moby_class;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 prev_frame;
    /* 0x41 */ u8 next_frame;
    /* 0x42 */ u8 prev_sequence;
    /* 0x43 */ u8 next_sequence;
    /* 0x44 */ s32 anim_time;
    /* 0x48 */ f32 anim_speed;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ f32 *unk_58;
    /* 0x5C */ u8 p5c[4];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0xB];
    /* 0x6C */ u8 unk_6C;
} MobyAnimCutMobyAnimState;
extern void moby_anim_keys();
/* Switches a moby to a keyframe of an animation sequence at once, without blending. The keyframe
   is clamped to the last one and the following keyframe wraps to 0. */
void moby_anim_cut(MobyAnimCutMobyAnimState *moby, s32 sequence, s32 keyframe) {
    s32 frame;
    s32 last_frame;
    frame = keyframe;
    if (!(keyframe < moby->moby_class->e[sequence]->n)) frame = moby->moby_class->e[sequence]->n - 1;
    moby->prev_sequence = sequence;
    moby->prev_frame = frame;
    moby->next_frame = frame + 1;
    last_frame = moby->moby_class->e[sequence]->n - 1;
    if (last_frame < moby->next_frame) moby->next_frame = last_frame;
    moby->next_sequence = sequence;
    moby->anim_time = 0;
    if (!(moby->next_frame < moby->moby_class->e[sequence]->n)) moby->next_frame = 0;
    moby_anim_keys(moby);
    moby->unk_4C = *moby->unk_58;
    moby->unk_60 &= 0xFD;
    moby->unk_6C = moby->moby_class->e[sequence]->unk_11;
}
/* localdecomp:end func_003C3938 */

/* localdecomp:start func_003C3A10 */
extern vu0_q anim_pose_slot_data[];
extern void moby_play_triggers_until(void *, s32, u16);
extern s32 anim_pose_slot_claim();
extern void capture_moby_blend_pose();
/* Blends a moby from its current pose to a keyframe of a sequence over the given number of ticks
   and resets its animation speed to 1. With no ticks it switches at once. If a blend is already
   under way, the current pose is captured first and blended from. */
void moby_anim_blend(MobyBlendState *moby, s32 sequence, s32 keyframe, s32 ticks) {
    s32 pose_slot;
    if (keyframe >= moby->unk_24->e[sequence]->n) keyframe = moby->unk_24->e[sequence]->n - 1;
    if (ticks <= 0) {
        moby_anim_cut((MobyAnimCutMobyAnimState *)moby, sequence, keyframe);
        return;
    }
    if (moby->unk_42 == moby->sequence) {
        if (moby->unk_60 & 2) moby->unk_44 = 0.0f;
    }
    /* Starting a little way in: play the trigger sounds that lie before this keyframe. */
    if (keyframe >= 1 && keyframe <= 11) moby_play_triggers_until(moby, sequence, keyframe);
    if (moby->unk_44 > 0.025f || moby->unk_50 != 0 || moby->unk_54 != 0) {
        pose_slot = anim_pose_slot_claim(moby);
        if (pose_slot >= 0) {
            capture_moby_blend_pose(moby, pose_slot | 0x300);
            anim_pose_slot_data[pose_slot] = moby->unk_80;
            if (moby->unk_42 != 0xFF) moby->unk_A9 = moby->unk_42;
            moby->unk_42 = 0xFF;
            moby->pose_slot = pose_slot;
        }
    }
    moby->keyframe = keyframe;
    moby->sequence = sequence;
    moby_anim_keys(moby);
    moby->unk_48 = 1.0f;
    moby->unk_44 = 0.0f;
    moby->unk_4C = 1.0f / (f32)ticks;
    moby->unk_60 &= 0xFD;
    moby->unk_6C = moby->unk_24->e[sequence]->unk_11;
}
/* localdecomp:end func_003C3A10 */
TEXT_PADDING(4);


LINKER_REMNANT("asm/remnants", func_003C3BC8);

extern f32 fast_cos(f32);
/* localdecomp:start func_003C3BE8 */
extern f32 fast_cos (f32);

/* Cosine ease from a to b: returns a at t = 0, b at t = 1 and a + (b - a)(1 - cos(pi t))/2 in
   between. From rac2-decomp's func_002A7C00. */
f32 cosine_ease (f32 from, f32 to, f32 t)
{
  f32 weight;
  if (t == 0.0f)
    return from;
  if (t == 1.0f)
    return to;
  weight = (1.0f - fast_cos (t * 3.1415927f)) * 0.5f;
  return from + (to - from) * weight;
}
/* localdecomp:end func_003C3BE8 */

LINKER_REMNANT("asm/remnants", func_003C3C80);

extern vu0_v4 front_line_hit_point;
s32 coll_line(vu0_v4 *, vu0_v4 *, s32, s32, s32);
/* localdecomp:start func_003C3D30 */
/* Casts a collision line straight down from height_above over pos to z = 0.01 and returns the z
   of the hit, or 0 if nothing is hit. Same code as boot_elf's `raycast_down_height_front`. */
f32 raycast_down_height_front(vu0_v4 *pos, s32 flags, s32 skip_moby, f32 height_above) {
    vu0_v4 bottom = *pos;
    vu0_v4 top = *pos;
    bottom.z = 0.01f;
    top.z += height_above;
    if (coll_line(&top, &bottom, flags | 2, skip_moby, 0)) return front_line_hit_point.z;
    return 0.0f;
}
/* localdecomp:end func_003C3D30 */

/* localdecomp:start func_003C3DA0 */
extern vu0_v4 hero_gravity_center;
extern void gravity_direction();
/* Casts a line from pos offset by scale along the local up vector to `hero_gravity_center`. Writes the hit
   point to out and returns 1 on a hit, otherwise writes the endpoint and returns 0. */
s32 raycast_to_gravity_center_front(vu0_v4 *out, void *pos, s32 flags, s32 skip_moby, f32 scale) {
    vu0_v4 target, start, up;
    vu0_q x, y;
    gravity_direction(pos, &up, 1);
    target = hero_gravity_center;
    vec_scale((f32 *)&start, &up, scale);

    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)pos));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(start));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(start) : "j"(x));
    if (coll_line(&start, &target, flags | 2, skip_moby, 0)) {
        *out = front_line_hit_point;
        return 1;
    }
    *out = target;
    return 0;
}
/* localdecomp:end func_003C3DA0 */

LINKER_REMNANT("asm/remnants", func_003C3E88);
