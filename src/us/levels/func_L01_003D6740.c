/* NTSC-U counterpart of func_L01_003D8298 (src/levels/shared/L01_003D7168.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003D6740 */
extern f32 D_L01_001DF4EC, D_L01_001DF4F0;
__asm__(".extern D_L01_001DF4EC, 4");
__asm__(".extern D_L01_001DF4F0, 4");
extern u8 *D_L01_00221118[];
extern u8 D_001425C0[];
extern u8 D_001A30B0[];

typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0x80];
} Weapon_003D8298;
extern Weapon_003D8298 D_L01_002C5640[];

typedef struct {
    u8 pad0[0xD0];
    u8 active;
    u8 padD1[11];
    u8 *owner;
} SoundRecord_003D8298;

typedef struct {
    vu0_v4 velocity;
    s32 pad10;
    s32 time;
    s32 pad18;
    s32 attachment;
    u8 pad20[12];
    s32 sound;
} State_003D8298;

void func_L01_003D6740(u8 *obj) {
    extern void func_L01_004C4AD8(s32, void *, void *);
    extern s32 func_L01_004C7670(void);
    extern void func_L01_004C6EC8(void *, void *);
    extern void func_003BDA38(u8 *, s32, f32 *);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_L01_00440918(f32, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern void func_003886E8(void *, void *, f32);
    extern void func_003BF6A8(void *, f32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_00443628(void *, u8 *, s32, f32, void *);
    extern s32 func_003CE740(void *, void *, s32, u8 *, void *);
    extern s32 func_0039FE80(s32, s32, u8 *);
    extern void func_0039FB08(s32);
    extern s32 func_00388398(void *);
    extern void func_L01_004C4AB8(s32);
    extern void func_003BD360(u8 *);
    extern void func_L01_004026A0(void *, s32);
    extern void func_L01_003D6C00();
    f32 previous[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 hit[0x30];
    State_003D8298 *state = *(State_003D8298 **)(obj + 0x68);
    u8 *particle;
    s32 joint, count, next;
    SoundRecord_003D8298 *record;

    *(u128_t *)previous = *(u128_t *)(obj + 0x10);
    func_L01_004C4AD8(state->attachment, state, 0);
    vec_add_ab(obj + 0x10, state, obj + 0x10);
    if (func_L01_004C7670()) {
        func_L01_004C6EC8(obj + 0x10, obj + 0x10);
    }

    if (state->time < 30) {
        for (joint = 0; joint < 6; joint++) {
            func_003BDA38(obj, joint, start);
            next = joint + 1;
            func_003BDA38(obj, next, end);
            count = 0;
            do {
                func_003886C0(point, start, end, func_0037E250(0.0f, 1.0f));
                func_003886E8(velocity, state, -0.0333333351f);
                func_003BF6A8(velocity, D_L01_001DF4F0 * 0.0166666675f);
                velocity[2] += D_L01_001DF4EC * 0.0166666675f;

                particle = func_L01_0046DCB8(point, velocity, (func_0037E208(3, 6)), 0,
                                            (s32)func_L01_00440918(2.0f, 3.0f), 127, 127,
                                            func_0037E250(0.8f, 0.4f) * 210000.0f, 21000.0f, 0.0f, 6);
                if (particle) {
                    particle[3] = 0x44;
                    particle[2] = D_L01_00221118[0x35][0];
                }
                particle = func_L01_0046DCB8(point, velocity, (func_0037E208(3, 6)), 0x7C0030,
                                            (s32)func_L01_00440918(2.0f, 3.0f), 48, 48,
                                            func_0037E250(0.8f, 0.4f) * 210000.0f * 1.35f, 21000.0f, 0.0f, 0);
                if (particle) {
                    particle[3] = 0x44;
                    particle[2] = D_L01_00221118[0x35][0];
                }
                count--;
            } while (count >= 0);
        }
    }

    *(u128_t *)start = *(u128_t *)state;
    func_003886E8(start, start, 1.75f);
    start[3] = 5627.9248046875f;
    func_L01_00443628(hit, obj, 0x210000, (D_001425C0[0x7F] + D_L01_002C5640)->damage, start);
    hit[0x19] = 1;
    *(u16 *)(hit + 0x1A) = *(u16 *)(obj + 0xAA);
    hit[0x18] = 0;
    func_003BDA38(obj, 0, end);
    func_003BDA38(obj, 6, point);
    func_003CE740(end, point, 0, obj, hit);

    if (state->sound == -1 ||
        (record = (SoundRecord_003D8298 *)(D_001A30B0 + (state->sound << 7)),
         record->owner != obj || !record->active)) {
        state->sound = func_0039FE80(0, 4, obj);
    }
    if (func_00388398(&state->time)) {
        if (state->sound != -1) {
            record = (SoundRecord_003D8298 *)(D_001A30B0 + (state->sound << 7));
            if (record->owner == obj && record->active) {
                func_0039FB08(state->sound);
            }
        }
        state->sound = -1;
        func_L01_004C4AB8(state->attachment);
        func_003BD360(obj);
    } else if (obj && obj[0x20] != 254 && obj[0x20] != 253) {
        if (!(*(u16 *)(obj + 0x34) & 2)) {
            func_L01_004026A0(func_L01_003D6C00, (s32)obj);
        }
    }
}
/* localdecomp:end func_L01_003D6740 */
