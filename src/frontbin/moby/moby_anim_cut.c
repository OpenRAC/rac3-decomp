#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 func_003C3BE8(f32, f32, f32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003C3920);

/* localdecomp:start func_003C3938 */
extern void func_0038CE20(f32 *, void *, f32);
typedef struct { u8 p10[0x10]; u8 n; u8 f11; } T_3BE418;
typedef struct { u8 p0[0x48]; T_3BE418 *e[1]; } Q_3BE418;
typedef struct {
    u8 p0[0x24]; Q_3BE418 *moby_class; u8 p28[0x18];
    u8 prev_frame; u8 next_frame; u8 prev_sequence; u8 next_sequence; s32 anim_time; f32 anim_speed; f32 f4C; u8 p50[8]; f32 *f58; u8 p5c[4]; u8 f60; u8 p61[0xB]; u8 f6C;
} S_3BE418;
extern void func_003C29B0();
/* Switches a moby to a keyframe of an animation sequence at once, without blending. The keyframe
   is clamped to the last one and the following keyframe wraps to 0. */
void func_003C3938(S_3BE418 *moby, s32 sequence, s32 keyframe) {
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
    func_003C29B0(moby);
    moby->f4C = *moby->f58;
    moby->f60 &= 0xFD;
    moby->f6C = moby->moby_class->e[sequence]->f11;
}
/* localdecomp:end func_003C3938 */

/* localdecomp:start func_003C3A10 */
/* func_003C3A10: written from the assembly. lim clamped in place (a separate v gave 7 register
   diffs). Only the 2 nops before div.s differ: DIVS, count 2. */
typedef struct {
    u8 p0[0x24]; Q_3BE418 *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} S_003C3A10;
extern u128_t D_002DA100[];
extern void func_003C6EA0_003C3A10(void *, s32, u16);
extern s32 func_003C2D30();
extern void func_003C8B18();
/* Blends a moby from its current pose to a keyframe of a sequence over the given number of ticks
   and resets its animation speed to 1. With no ticks it switches at once. If a blend is already
   under way, the current pose is captured first and blended from. */
void func_003C3A10(S_003C3A10 *moby, s32 sequence, s32 keyframe, s32 ticks) {
    s32 pose_slot;
    if (keyframe >= moby->f24->e[sequence]->n) keyframe = moby->f24->e[sequence]->n - 1;
    if (ticks <= 0) {
        func_003C3938((S_3BE418 *)moby, sequence, keyframe);
        return;
    }
    if (moby->f42 == moby->f43) {
        if (moby->f60 & 2) moby->f44 = 0.0f;
    }
    /* Starting a little way in: play the trigger sounds that lie before this keyframe. */
    if (keyframe >= 1 && keyframe <= 11) func_003C6EA0_003C3A10(moby, sequence, keyframe);
    if (moby->f44 > 0.025f || moby->f50 != 0 || moby->f54 != 0) {
        pose_slot = func_003C2D30(moby);
        if (pose_slot >= 0) {
            func_003C8B18(moby, pose_slot | 0x300);
            D_002DA100[pose_slot] = moby->f80;
            if (moby->f42 != 0xFF) moby->fA9 = moby->f42;
            moby->f42 = 0xFF;
            moby->f40 = pose_slot;
        }
    }
    moby->f41 = keyframe;
    moby->f43 = sequence;
    func_003C29B0(moby);
    moby->f48 = 1.0f;
    moby->f44 = 0.0f;
    moby->f4C = 1.0f / (f32)ticks;
    moby->f60 &= 0xFD;
    moby->f6C = moby->f24->e[sequence]->f11;
}
/* localdecomp:end func_003C3A10 */
TEXT_PADDING(4);

typedef struct {
    u8 p0[0x24]; Q_3BE418 *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} S_3BE4F0;
extern u128_t D_002DA100[];
extern void func_003C6EA0_003BE4F0();
extern s32 func_003C2D30();
extern void func_003C8B18();

LINKER_REMNANT("asm/remnants", func_003C3BC8);

extern f32 func_0038D098(f32);
/* localdecomp:start func_003C3BE8 */
extern f32 func_0038D098 (f32);

/* Cosine ease from a to b: returns a at t = 0, b at t = 1 and a + (b - a)(1 - cos(pi t))/2 in
   between. From rac2-decomp's func_002A7C00. */
f32 func_003C3BE8 (f32 from, f32 to, f32 t)
{
  f32 weight;
  if (t == 0.0f)
    return from;
  if (t == 1.0f)
    return to;
  weight = (1.0f - func_0038D098 (t * 3.1415927f)) * 0.5f;
  return from + (to - from) * weight;
}
/* localdecomp:end func_003C3BE8 */

LINKER_REMNANT("asm/remnants", func_003C3C80);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BE7F0;
extern V_3BE7F0 D_00227660;
s32 func_003D3CB0(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
/* localdecomp:start func_003C3D30 */
/* Casts a collision line straight down from height_above over pos to z = 0.01 and returns the z
   of the hit, or 0 if nothing is hit. Same code as boot_elf's func_003C40E8. */
f32 func_003C3D30(V_3BE7F0 *pos, s32 flags, s32 skip_moby, f32 height_above) {
    V_3BE7F0 bottom = *pos;
    V_3BE7F0 top = *pos;
    bottom.z = 0.01f;
    top.z += height_above;
    if (func_003D3CB0(&top, &bottom, flags | 2, skip_moby, 0)) return D_00227660.z;
    return 0.0f;
}
/* localdecomp:end func_003C3D30 */

/* localdecomp:start func_003C3DA0 */
typedef int Q_3BE860 __attribute__((mode(TI)));
extern V_3BE7F0 D_001A4C90;
extern void func_003C5180_003C3DA0();
/* Casts a line from pos offset by scale along the local up vector to D_001A4C90. Writes the hit
   point to out and returns 1 on a hit, otherwise writes the endpoint and returns 0. */
s32 func_003C3DA0(V_3BE7F0 *out, void *pos, s32 flags, s32 skip_moby, f32 scale) {
    V_3BE7F0 target, start, up;
    Q_3BE860 x, y;
    func_003C5180_003C3DA0(pos, &up, 1);
    target = D_001A4C90;
    func_0038CE20((f32 *)&start, &up, scale);

    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V_3BE7F0 *)pos));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(start));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(start) : "j"(x));
    if (func_003D3CB0(&start, &target, flags | 2, skip_moby, 0)) {
        *out = D_00227660;
        return 1;
    }
    *out = target;
    return 0;
}
/* localdecomp:end func_003C3DA0 */

LINKER_REMNANT("asm/remnants", func_003C3E88);
