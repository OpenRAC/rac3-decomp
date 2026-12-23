#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */


typedef struct { u8 p0[0x20]; s16 f20; } S_16C580_3A0D58;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0D58;
extern S_16C580_3A0D58 D_16C580_003A6178;
extern f32 func_00382538(void);
extern void func_003C4C18(f32 *v, f32 r);
/* localdecomp:start func_003A6178 */
/* log func_003A6178: from boot_elf twin func_003A6578 (3A6578.c); callees renamed via frontend_pairs
 * (382918->382538, 3C4FD0->3C4C18, 3D98C0->3D9508); the twin's in-body externs moved to file scope;
 * func_003D9508 declared as src/frontbin/3D9378.c and 3A8308.c declare it (cast at the call);
 * the file's own func_00382538/func_003C4C18 declarations used.
 * prototype as the waiting func_003A62D0 declares it: (void *, void *, s32, f32, f32, f32, s32). */
#include "vu0.h"
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028_003A8450;
extern void func_003D9508(E_3A3028_003A8450 *, s32, s32, s32, f32, f32, f32);
/* Draws a row of count sprites starting at start and advancing by step, each jittered by up to
   scale on every axis and turned by a random angle. Sprite size goes linearly from a toward b;
   the texture is 5 when the word at D_16C580 + 0x20 is 2, else 0x2E. */
void func_003A6178(void *start, void *step, s32 count, f32 size_start, f32 size_end, f32 jitter, s32 color) {
    V4_3A0D58 pos;
    V4_3A0D58 jittered;
    f32 inv_count;
    s32 i;
    *(vu0_q *)&pos = *(vu0_q *)start;
    inv_count = 1.0f / count;
    for (i = 0; i < count; i++) {
        f32 size = size_start + (size_end - size_start) * ((f32)i * inv_count);
        f32 angle = func_00382538();
        *(vu0_q *)&jittered = *(vu0_q *)&pos;
        func_003C4C18((f32 *)&jittered, jitter);
        func_003D9508((E_3A3028_003A8450 *)&jittered, D_16C580_003A6178.f20 == 2 ? 5 : 0x2E, color, 1, size, 0.0f, angle);
        vec_add_ab(&pos, &pos, step);
    }
}
/* localdecomp:end func_003A6178 */

/* localdecomp:start func_003A62D0 */
typedef int u128_t_003A62D0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } V_003A62D0;
typedef struct {
    V_003A62D0 v;
    u128_t_003A62D0 q10;
    f32 f20; f32 f24; f32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C;
} T_003A62D0;
extern s32 D_001D6FA0[2];
__asm__(".extern D_001D6FA0, 8");
extern s32 D_001DA010[2];
extern s32 D_00225734[];
extern void func_003C2EC0();
extern void func_0038D028();
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003A6178(void *, void *, s32, f32, f32, f32, s32);
extern void func_003A8308_003A62D0(void *, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_003A8268(s32, u8 *);
/* Draws the flame at one of a moby's emitter points (row emitter_point of the offset table
   D_001D6FA0, in the moby's joint 0 space) and spawns one particle there. The byte at moby+0x95
   scales the flame's size and, unless special is set, its alpha; point 0 adds a second, shorter
   row of sprites. Probably an engine exhaust. From the NTSC decomp's func_003A0EB0 (the US
   build's copy of this function). */
void func_003A62D0(void *moby, s32 emitter_point, s32 special) {
    u8 *moby_bytes = (u8 *)moby;
    f32 m0[4];
    f32 step[4];
    f32 m1[16];
    T_003A62D0 particle;
    V_003A62D0 *e;
    f32 flame_scale;
    f32 f24, f28, f27, f25, f22, f23, f26, f21;
    s32 i20, i21, c1, c2, x;
    func_003C2EC0(moby_bytes, 0, m1);
    e = &((V_003A62D0 *)D_001D6FA0)[emitter_point];
    func_0038D028(m0, e, m1);
    flame_scale = (f32)moby_bytes[0x95] * 0.0078125f * e->w;
    f24 = flame_scale * 0.0599999987f + 0.0599999987f;
    i20 = flame_scale * 5.0f + 25.0f;
    f25 = flame_scale * 0.0399999991f + 0.0399999991f;
    f22 = flame_scale * 0.375f + 0.375f;
    f27 = flame_scale * 0.0249999911f + 0.174999997f;
    i21 = flame_scale * 5.0f + 15.0f;
    f28 = flame_scale * 0.0f + 0.0749999955f;
    f23 = flame_scale * 0.099999994f + 0.099999994f;
    f26 = flame_scale * 0.0249999985f + 0.0249999985f;
    f21 = flame_scale * 0.0749999955f + 0.0749999955f;
    c1 = func_0038DBD8(0x40204080, 0x40205080, flame_scale);
    c2 = func_0038DBD8(-1, -1, flame_scale);
    if (special == 0 && (s8)moby_bytes[0x95] >= 0) {
        c1 = (c1 & 0xFFFFFF) | ((((c1 >> 24) * moby_bytes[0x95]) >> 7) << 24);
        c2 = (c2 & 0xFFFFFF) | ((((c2 >> 24) * moby_bytes[0x95]) >> 7) << 24);
    }
    func_0038CE20(step, m1, -f24);
    func_003A6178(m0, step, i20, f22, f23, f21, c1);
    if (emitter_point == 0) {
        func_0038CE20(step, m1, -f25);
        func_003A6178(m0, step, i21, f27, f26, f28, c2);
    }
    func_003A8308_003A62D0(moby_bytes, 0x3F3F3F);
    x = func_0038DBD8(0x2F7F, 0x7F7F, func_003824E0(0.0f, 1.0f));
    *(u128_t_003A62D0 *)&particle.v = *(u128_t_003A62D0 *)m0;
    particle.f2C = x;
    particle.f30 = x;
    particle.v.x += func_003824E0(-0.0250000004f, 0.0250000004f);
    particle.v.y += func_003824E0(-0.0250000004f, 0.0250000004f);
    particle.v.z += func_003824E0(-0.0250000004f, 0.0250000004f);
    particle.q10 = *(u128_t_003A62D0 *)D_001DA010;
    particle.f24 = func_00382538();
    particle.f20 = func_003824E0(90.0f, 180.0f) * 0.0174532924f * 0.0200000014f;
    particle.f4C = 5;
    particle.f3C = 1;
    if (special != 0) {
        particle.f38 = particle.f34 = func_00382498(0x28, 0x38);
        particle.f40 = particle.f44 = (func_00382498(0x32, 0x3C) * 5 + 2) / 6;
        particle.f28 = func_003824E0(0.800000012f, 1.5f);
        if (moby_bytes[0x95] >= 0x41) func_003A8268((s32)moby_bytes, (u8 *)&particle);
    } else {
        particle.f38 = particle.f34 = func_00382498(0x1F, 0x3F);
        particle.f40 = particle.f44 = (func_00382498(0x46, 0x5A) * 5 + 2) / 6;
        particle.f28 = func_003824E0(1.0f, 2.0f);
        particle.f3C |= ((D_00225734[0] & 1) + 1) << 1;
        func_003A8268((s32)moby_bytes, (u8 *)&particle);
    }
}
/* localdecomp:end func_003A62D0 */
