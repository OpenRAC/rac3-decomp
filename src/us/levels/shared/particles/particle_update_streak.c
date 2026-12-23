#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004747C0 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_003C7CE0(u8 *);
extern void func_L01_004C6EC8_00471040(void *, void *);
#include "vu0.h"
#include "vu0.h"
extern void func_003C7CE0(u8 *a0);
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00471040 */
#include "vu0.h"
extern f32 streak_tail_speed_scale;
__asm__(".extern D_L01_001D7F88, 4");
void particle_update_streak_us(u8 *p) {
    extern s32 func_003883C8(void *);
    extern void func_003C7CE0(u8 *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_004C6EC8_00471040(void *, void *);
    vu0_v4 delta;
    u8 *s = p + 0x30;
    u8 *pos;
    u8 *tail;
    f32 t, blend;
    s32 alpha;
    if (func_003883C8(p + 0xA)) { func_003C7CE0(p); return; }
    t = (f32)*(s16 *)(p + 0xA) / (f32)*(s16 *)(s + 0xC);
    blend = *(f32 *)(s + 8) + (1.0f - *(f32 *)(s + 8)) * t;
    pos = p + 0x10;
    *(f32 *)(p + 0x1C) = *(f32 *)(s + 4) * blend;
    *(f32 *)s -= 0.00972222257f;
    tail = p + 0x20;
    vec_sub_ba(&delta, pos, tail);
    delta.w = 0;
    func_00388830(&delta, &delta, *(f32 *)s);
    vec_add_ba(pos, pos, &delta);
    func_00388830(&delta, &delta, *(f32 *)s * streak_tail_speed_scale);
    vec_add_ba(tail, tail, &delta);
    func_L01_004C6EC8_00471040(pos, pos);
    func_L01_004C6EC8_00471040(tail, tail);
    if (*(s16 *)(p + 0xA) < p[8]) {
        alpha = (s32)((f32)*(s16 *)(p + 0xA) / (f32)p[8] * 127.0f);
        *(u32 *)(p + 4) = (alpha << 24) | (*(u32 *)(p + 4) & 0xFFFFFF);
        *(u32 *)(p + 0xC) = (alpha << 24) | (*(u32 *)(p + 0xC) & 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_00471040 */
