/* NTSC-U counterpart of func_L01_0038F728 (src/levels/shared/L01_0038EB80.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0038E3A0 */
typedef int u128_390A40 __attribute__((mode(TI)));
typedef struct {
    u128_390A40 rotation;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} BurstVars_390A40;
typedef struct {
    u8 pad_0[0x10];
    u128_390A40 position;
    s8 state;
    u8 pad_21[0x30 - 0x21];
    u8 unk_30;
    u8 pad_31[0x68 - 0x31];
    BurstVars_390A40 *vars;
} Moby_390A40;


typedef struct {
    vu0_q start, end, velocity;
    u8 *hit;
    s32 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    u8 pad50[8];
    s32 field58;
    u8 pad5C[4];
} Move_0038F728;
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
extern u8 *D_001A71A0[];
extern vu0_q D_L01_001EAAA0[];
extern u8 D_L01_001D66B0[8];
__asm__(".extern D_L01_001DE020, 4");
__asm__(".extern D_L01_001DE024, 4");
extern f32 D_L01_001DE020 __attribute__((section(".sdata")));
extern f32 D_L01_001DE024 __attribute__((section(".sdata")));
void func_L01_0038E3A0(u8 *obj) {
    extern void func_L01_00444070(void *, f32);
    extern s32 func_L01_004C7670(void);
    extern void func_L01_004C6EC8(void *, void *);
    extern void func_L01_0038E930(u8 *);
    extern s32 func_0037E1D8(s32);
    extern void func_L01_004C41E8(void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void func_L01_0038ED30(vu0_v4 *);
    extern void func_003BFC18(void *, void *, s32);
    extern void func_L01_004C6FD8(void *, void *);
    extern void func_L01_004C4AD8(s32, void *, s32);
    extern void func_L01_004C4190(void *, void *, f32);
    extern s32 func_L01_004C42C0(Move_0038F728 *, s32);
    extern u8 *func_0037E0B8(void *);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern f32 func_0037E2A8(void);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 *func_L01_00467BD8(void *, u32, u32, f32, f32, s32);
    extern Moby_390A40 *func_L01_0038F678(u128_390A40 *, u128_390A40 *);
    extern void func_L01_004C4AB8(s32);
    extern void func_003BD360(u8 *);
    extern f32 func_00389380(f32, f32);
    vu0_v4 old;
    s32 options[2];
    vu0_v4 direction;
    Move_0038F728 move;
    vu0_v4 point, normal, offset;
    u8 *vars = *(u8 **)(obj + 0x68);
    func_L01_00444070(obj, 1.0f);
    if (func_L01_004C7670()) func_L01_004C6EC8(obj + 0x10, obj + 0x10);
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
    case 1:
        func_L01_0038E930(obj);
        if (!D_L01_001D673C && !func_L01_004C7670() && func_0037E1D8(2)) {
            func_L01_004C41E8(obj + 0x10, &direction);
            func_00388830(&direction, &direction, -5.0f);
            vec_add_ba(&direction, (obj + 0x10), &direction);
            if (func_003CE740(obj + 0x10, &direction, 0, D_001A71A0[0], 0)) func_L01_0038ED30((vu0_v4 *)D_L01_001EAAA0);
        }
        old = *(vu0_v4 *)(obj + 0x10);
        func_003BFC18(&old, &direction, 1);
        vec_add_ab((obj + 0x10), (obj + 0x10), vars);
        func_L01_004C6EC8(obj + 0x10, obj + 0x10);
        func_L01_004C6FD8(vars, vars);
        func_L01_004C4AD8(*(s32 *)(vars + 0x34), vars, 0);
        func_L01_004C4190(obj + 0x10, vars, 0.00333333341f);
        options[0] = 0;
        options[1] = 0xCE3;
        move.start = *(vu0_q *)&old;
        move.end = *(vu0_q *)(obj + 0x10);
        move.velocity = *(vu0_q *)vars;
        move.hit = obj;
        move.options = options;
        move.mode = 2;
        move.radius = 0.25f;
        move.factor0 = D_L01_001DE020;
        move.factor1 = D_L01_001DE024;
        move.flags = 0;
        move.unknown = 0;
        move.field58 = 0;
        if (func_L01_004C42C0(&move, -1) == 2) obj[0x20] = 2;
        *(vu0_q *)(obj + 0x10) = move.end;
        *(vu0_q *)vars = move.velocity;
        *(vu0_q *)(vars + 0x20) = move.start;
        if (move.hit && ((*(u8 **)(move.hit + 0x24))[0x46] == 5 ||
            (*(u8 **)(move.hit + 0x24))[0x46] == 9 || (*(u16 *)(move.hit + 0x34) & 0x4000))) {
            u8 *info = func_0037E0B8(move.hit);
            func_L01_004C41E8(move.hit + 0x10, &normal);
            *(vu0_q *)&point = *(vu0_q *)(obj + 0x10);
            if (info) {
                func_003886E8((f32 *)&offset, (f32 *)&normal, *(f32 *)(info + 0x10));
                vec_add_ab(&point, &point, &offset);
            }
            func_003886E8((f32 *)&normal, (f32 *)&normal, -3.0f);
            obj[0x20] = 2;
            vec_add_ab(&normal, &normal, &point);
            *(vu0_q *)(obj + 0x10) = D_L01_001EAAA0[0];
            *(vu0_q *)(vars + 0x20) = D_L01_001EAAA0[2];
            func_00388830(vars + 0x20, vars + 0x20, 1.0f);
            if (func_003CE740(&point, &normal, 6, move.hit, 0)) {
                *(vu0_q *)(obj + 0x10) = D_L01_001EAAA0[0];
                *(vu0_q *)(vars + 0x20) = D_L01_001EAAA0[2];
                func_00388830(vars + 0x20, vars + 0x20, 1.0f);
            }
        }
        break;
    case 2:
        func_0039FE80(0, 0, obj);
        if (!D_L01_001D673C && !func_L01_004C7670()) {
            s32 i;
            for (i = 0; i < 1; i++) {
                f32 angle = func_0037E2A8();
                f32 radius = func_0037E250(0, 0.6f);
                f32 size = func_0037E250(0, 1.5f);
                f32 lifetime = func_0037E250(1.5f, 5.5f);
                s32 alpha = func_0037E208(100, 160);
                direction.x = func_00388960(angle) * radius;
                direction.y = func_00388978(angle) * radius;
                direction.z = 0;
                vec_add_ba(&direction, &direction, (obj + 0x10));
                func_L01_00467BD8(&direction, 0x30305020, 0x182810, size, lifetime, alpha);
                }
        }
        {
            Moby_390A40 *burst = func_L01_0038F678((u128_390A40 *)(obj + 0x10), (u128_390A40 *)D_L01_001D66B0);
            *(s32 *)((u8 *)burst + 0xB8) = *(s32 *)(vars + 0x30);
        }
        func_L01_004C4AB8(*(s32 *)(vars + 0x34));
        func_003BD360(obj);
        return;
    }
    *(f32 *)(obj + 0xF0) = func_00389380(*(f32 *)(obj + 0xF0), *(f32 *)(vars + 0x10));
    *(f32 *)(obj + 0xF4) = func_00389380(*(f32 *)(obj + 0xF4), *(f32 *)(vars + 0x14));
    func_L01_00444070(obj, 0.2f);
    if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f ||
        *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f ||
        *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
        func_L01_004C4AB8(*(s32 *)(vars + 0x34));
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L01_0038E3A0 */
