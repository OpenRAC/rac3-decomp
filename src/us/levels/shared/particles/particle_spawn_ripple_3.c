#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0046B898 (src/levels/shared/L01_0046A938.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
#define U8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))
extern void func_003C7CE0(Obj *);

/* localdecomp:start func_L01_004681E8 */
extern u8 ball_touched_mobys_us[];
extern void func_L01_00474030_004681E8(s32 a0, f32 *a1, f32 *a2, void *a3, f32 f12, f32 f13);
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);
extern s32 colour_from_floats(f32 a, f32 b, f32 c, f32 d);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void blast_damage_apply(s32 a0, void *a1, void *a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 stack0, f32 f12, f32 f13, f32 f14);
void particle_damage_blast_update_us(u8 *obj) {
    u8 *sub = obj + 0x20;
    u8 *pos = obj + 0x10;
    s32 r;
    f32 h;
    f32 d0[4] __attribute__((aligned(16)));
    f32 d1[4] __attribute__((aligned(16)));
    f32 loc30;
    f32 loc34;
    *(u128_t *)d0 = *(u128_t *)pos;
    *(f32 *)(sub + 4) = *(f32 *)(sub + 4) + *(f32 *)(sub + 8);
    func_L01_00474030_004681E8(*(s32 *)(obj + 0x20), &loc30, &loc34, pos, *(f32 *)(sub + 4), *(f32 *)(sub + 0xC));
    if (func_003883C8((s16 *)(obj + 0xA)) != 0) {
        func_003C7CE0((Obj *)obj);
        return;
    }
    h = (f32)*(s16 *)(obj + 0xA);
    if (h < 7.5f) {
        *(s32 *)(obj + 4) = colour_from_floats(0.7f, 0.7f, 0.7f, h * 0.08f / 7.5f);
    }
    r = func_003CF790(pos, 0x10, (void *)*(s32 *)(sub + 0x14), 0, 0.15f);
    *(u128_t *)d1 = *(u128_t *)pos;
    blast_damage_apply(*(s32 *)(sub + 0x14), d1, ball_touched_mobys_us, r, 0, 0x01010001, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_004681E8 */
