/* NTSC-U counterpart of func_L01_003A8288 (src/levels/shared/L01_003A4970.c). */
#include "common.h"
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    u8 p10[0x30];
    s32 x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    u8 p50[0x18];
    s32 x68;
    s32 x6C;
    u8 p70[0x64];
    s32 xD4;
} S_3A68C0;
typedef struct {
    u8 p0[0xB2];
    u16 xB2;
} O_3A68C0;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
#include "vu0.h"
#define MU8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define MU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define MS32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MF32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define MPTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct { u8 p[0x12]; s16 n; u8 p14[0xC]; s32 *list; u8 p24[0xC]; } Grp_003A4970;
typedef struct { s32 count; u8 p4[0x1C]; Grp_003A4970 recs[1]; } Hdr_003A4970;
extern u8 D_001A30B0[];
extern Hdr_003A4970 *D_L01_001DFC4C;
extern u8 *D_L01_001E009C;
#define GRP(i) (&D_L01_001DFC4C->recs[i])
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define L(p, o) (*(unsigned long *)((u8 *)(p) + (o)))
extern f32 func_L01_0040C018(void *, void *);
extern u8 *D_L01_001E009C;
extern u8 *D_L01_001E009C;
#include "vu0.h"
#include "vu0.h"
extern void func_L01_003A6B00(u8 *, u8 *);
#include "vu0.h"
extern u8 *D_L01_001E009C;

/* localdecomp:start func_L01_003A6B00 */
extern u8 *D_L01_001E009C;
extern u8 D_001A30B0[];
static __inline__ void stop_003A8288(s32 id, u8 *moby) {
    extern void func_0039FB08(int);
    if (id != -1) {
        u8 *entry = D_001A30B0 + (id << 7);
        if (*(u8 **)(entry + 0xDC) == moby && entry[0xD0]) func_0039FB08(id);
    }
}
void func_L01_003A6B00(u8 *object, u8 *state) {
    extern s32 func_L01_003A68C0(O_3A68C0 *o, S_3A68C0 *p);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00388770(void *);
    extern void func_003BEE20(f32 *, f32, f32, f32, f32);
    extern void func_00388830(u8 *, Vec4 *, f32);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_00389380(f32, f32);
    extern void func_00388BD0(void *, void *);
    extern f32 func_L01_0040C018(void *, void *);
    extern void func_003C26C8(void *);
    extern s32 func_L01_004A6D20(void *, s32);
    Vec4 vectors[5];
    u8 *moby;
    Vec4 *origin, *position;
    s32 rotate, changed;
    f32 distance;
    vectors[0].q = *(u128_t *)(object + 0x10);
    vectors[1].q = *(u128_t *)(object + 0xF0);
    func_L01_003A68C0((O_3A68C0 *)object, (S_3A68C0 *)state);
    moby = D_L01_001E009C + (*(s32 *)(state + 8) << 8);
    if (*(f32 *)(state + 0x10) != 0.0f || *(f32 *)(state + 0x14) != 0.0f || *(f32 *)(state + 0x18) != 0.0f) {
        rotate = 1;
        if (*(f32 *)(state + 0x28) == 0.0f && *(f32 *)(state + 0x2C) == 0.0f) {
            rotate = 0;
            if (*(f32 *)(state + 0x30) != 0.0f) rotate = 1;
        }
        origin = (Vec4 *)(state + 0x70);
        vectors[2].q = origin->q;
        if (*(s32 *)(state + 0x68)) {
            func_003886E8(&vectors[4], state + 0x90, *(f32 *)(state + 0x10));
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            func_003886E8(&vectors[4], state + 0xA0, *(f32 *)(state + 0x14));
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            func_003886E8(&vectors[4], state + 0xB0, *(f32 *)(state + 0x18));
            vec_add_ab(&vectors[2], &vectors[2], &vectors[4]);
        }
        position = (Vec4 *)(object + 0x10);
        vec_sub_ba(&vectors[4], &vectors[2], position);
        distance = func_00388770(&vectors[4]);
        func_003BEE20((f32 *)(state + 0x60), distance, *(f32 *)(state + 0x20) * 0.000277777785f, *(f32 *)(state + 0x24) * 0.000277777785f, *(f32 *)(state + 0x1C) * 0.0166666675f);
        func_00388830((u8 *)&vectors[4], &vectors[4], *(f32 *)(state + 0x60));
        vec_add_ab(position, position, &vectors[4]);
        if (rotate) {
            f32 length, fraction;
            vectors[4].f[0] = *(f32 *)(state + 0x10);
            vectors[4].f[1] = *(f32 *)(state + 0x14);
            vectors[4].f[2] = *(f32 *)(state + 0x18);
            length = func_00388770(&vectors[4]);
            fraction = func_003887C8(position, origin) / length;
            *(f32 *)(object + 0xF0) = func_00389380(*(f32 *)(state + 0x80), *(f32 *)(state + 0x28) * fraction * 0.01745329238474369f);
            *(f32 *)(object + 0xF4) = func_00389380(*(f32 *)(state + 0x84), *(f32 *)(state + 0x2C) * fraction * 0.01745329238474369f);
            *(f32 *)(object + 0xF8) = func_00389380(*(f32 *)(state + 0x88), *(f32 *)(state + 0x30) * fraction * 0.01745329238474369f);
            func_00388BD0(object + 0xC0, object + 0xF0);
        }
    } else {
        rotate = 1;
        vectors[3].q = *(u128_t *)(state + 0x80);
        if (*(s32 *)(state + 0x68)) {
            vectors[3].f[0] += *(f32 *)(state + 0x28);
            vectors[3].f[1] += *(f32 *)(state + 0x2C);
            vectors[3].f[2] += *(f32 *)(state + 0x30);
        }
    }
    changed = 0;
    if (rotate && func_L01_0040C018(&vectors[1], object + 0xF0) > 3.0461741573617473e-08f) changed = 1;
    else if (func_L01_0040C018(&vectors[0], object + 0x10) > 1.0000001111620804e-06f) changed = 1;
    if (changed) {
        if (*(s16 *)(moby + 0xAA) == 0x1C28 && !*(s32 *)(state + 0x58)) {
            s32 id = *(s32 *)(state + 0xD0);
            u8 *entry;
            if (id == -1 || (entry = D_001A30B0 + (id << 7), *(u8 **)(entry + 0xDC) != moby) || !entry[0xD0]) {
                *(s32 *)(state + 0xD0) = func_0039FE80(0, 4, moby);
            }
        }
        *(u128_t *)(moby + 0x10) = *(u128_t *)(object + 0x10);
        if (rotate) {
            *(u128_t *)(moby + 0xF0) = *(u128_t *)(object + 0xF0);
            func_00388BD0(moby + 0xC0, moby + 0xF0);
        }
        func_003C26C8(moby);
        if (*(unsigned long *)(state + 0x48) == 0) return;
        if (*(s32 *)(state + 0x68)) {
            if (*(s32 *)(state + 0x40) >= 0 && *(s32 *)(state + 0x48) && !func_L01_004A6D20(moby, *(s32 *)(state + 0x50))) {
                *(s32 *)(state + 0x50) = func_0039FE80(*(s32 *)(state + 0x40), 4, moby);
            }
            stop_003A8288(*(s32 *)(state + 0x54), moby);
            *(s32 *)(state + 0x54) = -1;
        } else {
            if (*(s32 *)(state + 0x44) >= 0 && *(s32 *)(state + 0x4C) && !func_L01_004A6D20(moby, *(s32 *)(state + 0x54))) {
                *(s32 *)(state + 0x54) = func_0039FE80(*(s32 *)(state + 0x44), 4, moby);
            }
            stop_003A8288(*(s32 *)(state + 0x50), moby);
            *(s32 *)(state + 0x50) = -1;
        }
    } else {
        stop_003A8288(*(s32 *)(state + 0x54), moby);
        *(s32 *)(state + 0x54) = -1;
        stop_003A8288(*(s32 *)(state + 0x50), moby);
        *(s32 *)(state + 0x50) = -1;
        stop_003A8288(*(s32 *)(state + 0xD0), moby);
        *(s32 *)(state + 0xD0) = -1;
    }
}
/* localdecomp:end func_L01_003A6B00 */
