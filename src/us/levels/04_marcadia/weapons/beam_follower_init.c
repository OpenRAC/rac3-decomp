#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00366AC8 (src/levels/04_marcadia/L04_00366800.c): 0.02 -> 0.0166667; 0.0032 -> 0.00222222; 0.00188496 -> 0.001309; 0.0418879 -> 0.0349066 */
/* localdecomp:start func_L04_00365950 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_366AC8;
typedef int u128_t_366AC8 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x30];
    f32 f30, f34, f38, f3C, f40;
    u8 pad44[0x18];
    s32 f5C;
    f32 f60, f64;
    s32 f68;
} BeamFollowerWalkParams;

extern u16 *moby_group_table_marcadia_us[];
extern u8 *moby_array_base_marcadia_us;
__asm__(".extern D_L04_001DFE1C, 16");
extern u8 *cuboid_table_us;
__asm__(".extern D_L04_001DFF00, 16");
extern u8 progress_flags_us[];
extern s32 D_001DFE58_sda;
__asm__(".extern D_001DFE58_sda, 4");
extern s32 D_001D545C_sda_00365950;
__asm__(".extern D_001D545C_sda_00365950, 4");
extern f32 D_001DD834_sda;
__asm__(".extern D_001DD834_sda, 4");

extern void func_003C2F58(void *, s32, void *);
extern void func_0038D308(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_attachments_place(void *, void *);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void refractor_spinner_init(void *, void *, void *, void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Initialises a moby that owns a list of child mobys: sets their flags, links two of them by class
 * (0x1860, 0x11C1) to this moby and places them at its joints, then calls `moby_build_attachment_transforms` and
 * sets walker tuning. */
void beam_follower_init_us(u8 *a0, u8 *a1) {
    u16 *p;
    u8 *e;
    V4_366AC8 t;
    u128_t_366AC8 v;
    u8 *q;
    u8 *pos;
    s32 f;
    f32 turn;
    BeamFollowerWalkParams *state = (BeamFollowerWalkParams *)a1;

    a0[0x30] = 0x20;
    *(u16 *)(a0 + 0x32) = 0x20;
    *(V4_366AC8 *)(a1 + 0x2C0) = *(V4_366AC8 *)(a0 + 0x10);
    p = moby_group_table_marcadia_us[*(s32 *)(a1 + 0x120)];

    for (;;) {
        f = *(s32 *)(a1 + 0x120);
        if ((u8)f == 0xFF) break;
        if (D_001DFE58_sda < f) break;
        if (p == 0) break;
        if ((s16)p[-1] < 0 && p != moby_group_table_marcadia_us[f]) break;
        e = moby_array_base_marcadia_us + ((*p & 0x7FFF) << 8);
        if (e == 0) break;
        *(u16 *)(e + 0x34) |= 0x41;
        if (*(s16 *)(e + 0xAA) == 0x1860) {
            *(u8 **)(a1 + 0x12C) = e;
            *(u8 **)(e + 0xB8) = a0;
            func_003C2F58(a0, 0, &t);
            *(V4_366AC8 *)(e + 0x10) = t;
        } else if (*(s16 *)(e + 0xAA) == 0x11C1) {
            *(u8 **)(e + 0xB8) = a0;
            func_003C2F58(a0, 1, &t);
            *(V4_366AC8 *)(e + 0x10) = t;
        }
        p++;
    }

    pos = a0 + 0xF0;
    moby_build_attachment_transforms(a0, a1 + 0x180, 4, *(s32 *)(a1 + 0x120), -1, -1, 7, 0);

    state->f34 = 0.1f;
    state->f38 = 0.1f;
    state->f30 = 0.2f;
    state->f3C = 0.1f;
    state->f40 = 0.61086524f;
    state->f60 = 0.08726646f;
    state->f64 = 0.75f;
    state->f68 |= 4;
    state->f5C = 0;
    turn = D_001DD834_sda;
    turn *= 0.0166666675f;
    *(u16 *)(a0 + 0x34) |= 0x100;
    walker_set_params(a0, 0.00222222228f, turn, 0.00130899693f, 0.0349065885f);
    *(s32 *)(a1 + 0x300) = 0;
    *(V4_366AC8 *)(a1 + 0x2E0) = *(V4_366AC8 *)(a0 + 0x10);
    *(V4_366AC8 *)(a1 + 0x2F0) = *(V4_366AC8 *)(a0 + 0xF0);
    refractor_spinner_init(a0, a1 + 0x134, a1 + 0x138, a1 + 0x140, 0);
    *(s32 *)(a1 + 0x130) = 0x5A;
    if (a0[0xB0] != 0xFF) {
        if ((progress_flags_us[a0[0xB0] + (D_001D545C_sda_00365950 << 4)] & 0x80) != 0) {
            q = cuboid_table_us + (*(s32 *)(a1 + 0x13C) << 7);
            v = *(u128_t_366AC8 *)(q + 0x30);
            *(u128_t_366AC8 *)(a0 + 0x10) = v;
            *(u128_t_366AC8 *)(a1 + 0x2C0) = v;
            *(V4_366AC8 *)(a0 + 0xF0) = *(V4_366AC8 *)(q + 0x70);
            func_0038D308(a0 + 0xC0, pos);
            moby_attachments_place(a0, a1 + 0x180);
            *(V4_366AC8 *)(a1 + 0x2E0) = *(V4_366AC8 *)(a0 + 0x10);
            *(V4_366AC8 *)(a1 + 0x2F0) = *(V4_366AC8 *)(a0 + 0xF0);
            *(s32 *)(a1 + 0x300) = 1;
        }
    }
    moby_set_state(a0, 1, -1);
    func_003C3A10(a0, 0, 0, 0);
}
/* localdecomp:end func_L04_00365950 */
