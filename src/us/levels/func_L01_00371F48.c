/* NTSC-U counterpart of func_L01_00372F78 (src/levels/shared/L01_0036B670.c). */
#include "common.h"
#include "vu0.h"
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 pos; } Hit_0036C828;
extern Hit_0036C828 D_L01_001EAA80;
#include "vu0.h"
extern u8 *func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 *func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 D_L01_001D66B0[8];
#include "vu0.h"

/* localdecomp:start func_L01_00371F48 */
#include "vu0.h"
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
struct Moby_373368;
void func_L01_003723E0(struct Moby_373368 *);
void func_L01_00371F48(u8 *obj) {
    extern f32 func_0037E2A8(void);
    extern u8 *func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern f32 func_00388800(void *, void *);
    extern void func_L01_00443628(void *, void *, s32, f32, void *);
    extern s32 func_003CE740(void *, void *, s32, void *, void *);
    extern void func_L01_004026A0(void (*)(struct Moby_373368 *), u8 *);
    extern s32 func_L01_00452F60(void *);
    extern void func_L01_003728B0(void *, s32);
    extern void func_L01_00452F40(void *, s32);
    extern void func_003BD360(u8 *);
    extern void func_L01_00372988(void *);
    vu0_v4 old, velocity;
    u8 info[0x30];
    vu0_v4 back, acceleration;
    u8 *state = *(u8 **)(obj + 0x68);
    f32 power = *(f32 *)(state + 0x3C);
    vu0_v4 *point;
    s32 hit;
    s32 rotation;
    *(f32 *)(state + 0x38) += 1.0f;
    if (*(f32 *)(state + 0x38) > 32.0f) power *= 1.0f - (*(f32 *)(state + 0x38) - 32.0f) / 6.0f;
    if (*(f32 *)(state + 0x38) > 2.0f) old = *(vu0_v4 *)(state + 0x10);
    else old = *(vu0_v4 *)state;
    rotation = (s32)func_0037E2A8();
    func_L01_00466F98(state + 0x10, D_L01_001D66B0, 4, 96, 0xFF1010, rotation, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (*(f32 *)(state + 0x38) < 15.0f) {
        *(f32 *)(state + 0x34) += 0.416666687f;
        func_00388830((f32 *)(state + 0x10), (f32 *)(state + 0x20), *(f32 *)(state + 0x34));
        func_00388830((f32 *)&velocity, (f32 *)(state + 0x20), 0.0666666701f);
        func_L01_00443628(info, obj, 0x10000, power, &velocity);
        *(u8 **)(info + 0x10) = obj;
        *(u16 *)(info + 0x1A) = *(u16 *)(obj + 0xAA);
        vec_add_ba(state + 0x10, state, state + 0x10);
        func_00388830((f32 *)&back, (f32 *)(state + 0x20), -0.416666687f);
        vec_add_ab(&back, &back, state + 0x10);
        hit = func_003CE740(state + 0x10, &old, 16, *(void **)(obj + 0xB8), info);
        if (hit) {
            Hit_0036C828 *collision = &D_L01_001EAA80;
            if (collision->hit == *(void **)(obj + 0xB8)) goto first_continue;
            {
                point = &collision->pos;
                *(vu0_q *)(state + 0x10) = *(vu0_q *)point;
                if (!func_L01_00452F60(obj)) {
                    func_L01_003728B0(point, 20);
                    func_L01_00452F40(obj, 1);
                }
                func_003BD360(obj);
                return;
            }
        }
    first_continue:
        func_L01_004026A0(func_L01_003723E0, obj);
    } else if (*(f32 *)(state + 0x38) < 38.0f) {
        if (0.416666687f < func_00388800(state, state + 0x10)) {
            *(f32 *)(state + 0x34) += 0.416666687f;
            func_00388830((f32 *)(state + 0x10), (f32 *)(state + 0x20), *(f32 *)(state + 0x34));
            func_00388830((f32 *)&velocity, (f32 *)(state + 0x20), 0.0666666701f);
            func_L01_00443628(info, obj, 0x10000, power, &velocity);
            *(u16 *)(info + 0x1A) = *(u16 *)(obj + 0xAA);
            vec_add_ba(state + 0x10, state, state + 0x10);
            func_00388830((f32 *)&back, (f32 *)(state + 0x20), -0.416666687f);
            vec_add_ab(&back, &back, state + 0x10);
            hit = func_003CE740(state + 0x10, &old, 16, obj, info);
            {
                u8 *other;
                if (hit) {
                    Hit_0036C828 *collision = &D_L01_001EAA80;
                    other = collision->hit;
                    if (other != *(u8 **)(obj + 0xB8) && (other == 0 || *(s16 *)(other + 0xAA) != 0x1625)) {
                        point = &collision->pos;
                        *(vu0_q *)(state + 0x10) = *(vu0_q *)point;
                        if (!func_L01_00452F60(obj)) {
                            func_L01_003728B0(point, 20);
                            func_L01_00452F40(obj, 1);
                        }
                        func_003BD360(obj);
                        return;
                    }
                }
            }
            func_00388830((f32 *)&acceleration, (f32 *)(state + 0x20), 0.833333373f);
            vec_add_ab(state, state, &acceleration);
            func_L01_004026A0(func_L01_003723E0, obj);
        }
    } else {
        func_L01_00372988(state + 0x10);
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L01_00371F48 */
