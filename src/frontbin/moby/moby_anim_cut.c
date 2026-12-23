#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_anim_cut.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 cosine_ease(f32, f32, f32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003C3920);

/* localdecomp:start func_003C3938 */
extern void vec_scale(f32 *, void *, f32);
typedef struct { u8 p10[0x10]; u8 n; u8 f11; } MobyAnimSeq;
typedef struct { u8 p0[0x48]; MobyAnimSeq *e[1]; } MobyAnimClass;
typedef struct {
    u8 p0[0x24]; MobyAnimClass *moby_class; u8 p28[0x18];
    u8 prev_frame; u8 next_frame; u8 prev_sequence; u8 next_sequence; s32 anim_time; f32 anim_speed; f32 f4C; u8 p50[8]; f32 *f58; u8 p5c[4]; u8 f60; u8 p61[0xB]; u8 f6C;
} MobyAnimState;
extern void moby_anim_keys();
/* Switches a moby to a keyframe of an animation sequence at once, without blending. The keyframe
   is clamped to the last one and the following keyframe wraps to 0. */
void moby_anim_cut(MobyAnimState *moby, s32 sequence, s32 keyframe) {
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
    moby->f4C = *moby->f58;
    moby->f60 &= 0xFD;
    moby->f6C = moby->moby_class->e[sequence]->f11;
}
/* localdecomp:end func_003C3938 */

/* localdecomp:start func_003C3A10 */
/* `moby_anim_blend`: written from the assembly. lim clamped in place (a separate v gave 7 register
   diffs). Only the 2 nops before div.s differ: DIVS, count 2. */
typedef struct {
    u8 p0[0x24]; MobyAnimClass *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} AnimBlendMobyFront;
extern u128_t anim_pose_slot_data[];
extern void moby_play_triggers_until_003C3A10(void *, s32, u16);
extern s32 anim_pose_slot_claim();
extern void capture_moby_blend_pose();
/* Blends a moby from its current pose to a keyframe of a sequence over the given number of ticks
   and resets its animation speed to 1. With no ticks it switches at once. If a blend is already
   under way, the current pose is captured first and blended from. */
void moby_anim_blend(AnimBlendMobyFront *moby, s32 sequence, s32 keyframe, s32 ticks) {
    s32 pose_slot;
    if (keyframe >= moby->f24->e[sequence]->n) keyframe = moby->f24->e[sequence]->n - 1;
    if (ticks <= 0) {
        moby_anim_cut((MobyAnimState *)moby, sequence, keyframe);
        return;
    }
    if (moby->f42 == moby->f43) {
        if (moby->f60 & 2) moby->f44 = 0.0f;
    }
    /* Starting a little way in: play the trigger sounds that lie before this keyframe. */
    if (keyframe >= 1 && keyframe <= 11) moby_play_triggers_until_003C3A10(moby, sequence, keyframe);
    if (moby->f44 > 0.025f || moby->f50 != 0 || moby->f54 != 0) {
        pose_slot = anim_pose_slot_claim(moby);
        if (pose_slot >= 0) {
            capture_moby_blend_pose(moby, pose_slot | 0x300);
            anim_pose_slot_data[pose_slot] = moby->f80;
            if (moby->f42 != 0xFF) moby->fA9 = moby->f42;
            moby->f42 = 0xFF;
            moby->f40 = pose_slot;
        }
    }
    moby->f41 = keyframe;
    moby->f43 = sequence;
    moby_anim_keys(moby);
    moby->f48 = 1.0f;
    moby->f44 = 0.0f;
    moby->f4C = 1.0f / (f32)ticks;
    moby->f60 &= 0xFD;
    moby->f6C = moby->f24->e[sequence]->f11;
}
/* localdecomp:end func_003C3A10 */
TEXT_PADDING(4);

typedef struct {
    u8 p0[0x24]; MobyAnimClass *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} S_3BE4F0;
extern u128_t anim_pose_slot_data[];
extern void moby_play_triggers_until_003BE4F0();
extern s32 anim_pose_slot_claim();
extern void capture_moby_blend_pose();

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

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BE7F0;
extern V_3BE7F0 front_line_hit_point;
s32 coll_line(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
/* localdecomp:start func_003C3D30 */
/* Casts a collision line straight down from height_above over pos to z = 0.01 and returns the z
   of the hit, or 0 if nothing is hit. Same code as boot_elf's func_003C40E8. */
f32 raycast_down_height_front(V_3BE7F0 *pos, s32 flags, s32 skip_moby, f32 height_above) {
    V_3BE7F0 bottom = *pos;
    V_3BE7F0 top = *pos;
    bottom.z = 0.01f;
    top.z += height_above;
    if (coll_line(&top, &bottom, flags | 2, skip_moby, 0)) return front_line_hit_point.z;
    return 0.0f;
}
/* localdecomp:end func_003C3D30 */

/* localdecomp:start func_003C3DA0 */
typedef int Q_3BE860 __attribute__((mode(TI)));
extern V_3BE7F0 hero_gravity_center;
extern void gravity_direction();
/* Casts a line from pos offset by scale along the local up vector to `hero_gravity_center`. Writes the hit
   point to out and returns 1 on a hit, otherwise writes the endpoint and returns 0. */
s32 raycast_to_gravity_center_front(V_3BE7F0 *out, void *pos, s32 flags, s32 skip_moby, f32 scale) {
    V_3BE7F0 target, start, up;
    Q_3BE860 x, y;
    gravity_direction(pos, &up, 1);
    target = hero_gravity_center;
    vec_scale((f32 *)&start, &up, scale);

    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V_3BE7F0 *)pos));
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
