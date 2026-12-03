/* NTSC-U counterpart of func_L01_00390358 (src/levels/shared/L01_0038EB80.c). */
#include "common.h"

/* localdecomp:start func_L01_0038EF90 */
typedef int s128 __attribute__((mode(TI)));
#include "vu0.h"
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Vec_00390358;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 D_L01_001D7BE0;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
extern s32 D_001D545C_0038EF90;
__asm__(".extern D_001D545C_0038EF90, 16");
__asm__(".extern D_L01_001DAA74, 4");
extern f32 D_L01_001DAA74;
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern u8 D_L01_002C5640[];
typedef struct { u8 pad[0x6C]; f32 gun; u8 rest[240 - 0x70]; } Row_00390358;

extern u8 *D_L01_001EEB00[];
extern u8 D_00142DE0[0x100];
extern u8 D_00142660[0x80];
extern u8 D_001426E0[];
extern u8 D_001BBE90[];
extern u8 D_L01_001D60E0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60D8[] __attribute__((section(".sdata")));
extern f32 D_L01_002F1640[];
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
extern s32 func_L01_004C7670(void);
void func_L01_0038EF90(u8 *obj) {
    extern void func_L01_004C41E8(void *, void *);
    extern void func_L01_0040C260(void *, void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_0038F6F0(u8 *obj, f32 *dir1, f32 *dir2);
    extern s32 func_003CF790(void *, s32, f32, void *, void *);
    extern u8 *func_0037E0B8(void *);
    extern s32 func_003BF5E0(void *);
    extern s32 func_L01_00441238(void);
    extern s32 func_L01_003FE758(u8 *, s32, s32);
    extern s32 func_L01_00417EA0(void);
    extern void func_L01_00443648(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void func_L01_00441FB8(void *, s32, s32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern u8 *func_L01_00301508(void *, s32, f32, f32);
    extern void func_L01_00438908(void *, s32, s32, s32);
    extern u8 *func_L01_00465020(void *, void *, f32, f32, s32);
    extern u8 *func_L01_00467BD8(void *, u32, u32, f32, f32, s32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_00388398(void *);
    extern void func_003BD360(u8 *);
    Vec_00390358 a, c, b;
    u8 *vars = *(u8 **)(obj + 0x68);
    s32 i;
    u8 *p;
    switch (obj[0x20]) {
    case 0: {
        s32 n;
        func_L01_004C41E8(obj + 0x10, &a);
        func_L01_0040C260(&c, vars, &a);
        func_00388830(&c, &c, 0.033333335f);
        func_L01_0038F6F0(obj, (f32 *)&c, (f32 *)&a);
        n = func_003CF790(obj + 0x10, 0, 5.0f, obj, 0);
        {
            s32 j;
            for (j = 0; j < n; j++) {
                u8 *t;
                u8 *info = func_0037E0B8(D_L01_001EEB00[j]);
                u8 *hero = D_001A4BE0;
                u8 *w = D_001425C0;
                u8 *stats = D_00142DE0;
                f32 k600 = 600.0f;
                s32 h;
                if (info == 0) continue;
                if (D_L01_001EEB00[j] == 0) continue;
                if (*(u8 **)(D_L01_001EEB00[j] + 0x24) == 0) continue;
                if ((*(u8 **)(D_L01_001EEB00[j] + 0x24))[0x46] != 5) continue;
                if (D_L01_001EEB00[j] == *(u8 **)(hero + 0x25C0)) continue;
                h = *(s16 *)(D_L01_001EEB00[j] + 0xAA);
                if (h == 0x188A) continue;
                if (h == 0x1886) continue;
                if (func_003BF5E0(D_L01_001EEB00[j]) != 0) continue;
                t = D_L01_001EEB00[j];
                info[0x2F] = 1;
                {
                    f32 gun = ((Row_00390358 *)(w[0x37] * 0xF0 + (s32)D_L01_002C5640))->gun;
                    *(s32 *)(info + 0x38) = (s32)(gun / *(f32 *)info * k600);
                }
                if (info[0x35] != 0) continue;
                h = *(s16 *)(t + 0xAA);
                if (h == 0x19DF || h == 0x19F1 || h == 0x1BC5 || h == 0x1A18 || h == 0x1A1C ||
                    h == 0x1A1F || h == 0x1A13 || h == 0x1666 || h == 0x1AFD || h == 0x1A0A ||
                    h == 0x16CB || h == 0x1BD9) continue;
                if ((u32)D_L01_001D7BE0 < 0x29) {
                    if (D_L01_001D7BE0 == 9) continue;
                    *(s32 *)(stats + 0xDC) += func_L01_00441238();
                } else {
                    s32 q, idx2, r, bt;
                    u8 *t2;
                    if (D_L01_001D7BE0 == 9) continue;
                    { u8 *g = D_00142660; q = (*(s32 *)(g + 0x38) + 0x31) / 0x32; }
                    t2 = D_L01_001EEB00[j];
                    idx2 = (((s32)(*(u16 *)(t2 + 0xB2) << 16)) >> 17) + (D_001D545C_0038EF90 << 10);
                    bt = D_001BBE90[idx2];
                    if ((*(u16 *)(t2 + 0xB2) & 1) ? ((bt >> 4) & 8) : (bt & 8)) {
                        s32 y = *(s16 *)(t2 + 0xB2);
                        r = func_L01_003FE758(D_L01_001D60E0, *(u16 *)(t2 + 0xB6), y);
                    } else {
                        s32 y = *(s16 *)(t2 + 0xB2);
                        r = func_L01_003FE758(D_L01_001D60D8, *(u16 *)(t2 + 0xB6), y);
                    }
                    r <<= hero[0x28C8];
                    if (func_L01_00417EA0() != 0) {
                        s32 mm = D_001D545C;
                        s32 t = (s32)((f32)r * ((mm == 7 && D_001426E0[0x7B] != 0) ? D_L01_001DAA74 : D_L01_002F1640[mm]));
                        r = t;
                    }
                    *(s32 *)(stats + 0xDC) += r + q;
                }
            }
        }
        func_L01_00443648(obj, obj + 0x10, 0x8000000, 0, 1, 0, 2.5f, 1.0f, 1.0f);
        func_L01_00441FB8(obj, 1, -1);
        break;
    }
    case 1: {
        s32 k;
        s32 type = *(s32 *)(vars + 0x18);
        if (type == 69 || type == 65 || type == 60) {
            f32 r = func_0037E250(3.5f, 4.5f);
            u8 *q = func_L01_00301508(obj + 0x10, 5, r, 1.05f);
            if (q != 0) func_L01_00438908(q, 0x52, 0xD1, 5);
        }
        for (k = 0; k < 2; k++) {
            f32 sp;
            u8 *hero = D_001A4BE0;
            func_L01_004C41E8(obj + 0x10, &a);
            func_00388830(&a, &a, -1.0f);
            vec_add_ba(&a, obj + 0x10, &a);
            *(s128 *)&b = 0;
            b.f[0] = func_0037E250(-1.1f, 1.1f);
            b.f[1] = func_0037E250(-1.1f, 1.1f);
            b.f[2] = func_0037E250(0.5f, 1.0f);
            c = b;
            func_00388830(&c, &c, func_0037E250(0.00333333365f, 0.010000001f));
            sp = func_0037E250(0.05f, 0.15f);
            p = func_L01_00465020(&a, &c, sp * 210000.0f, *(f32 *)(hero + 0x88) + 1.0f, (s32)0x8810D162);
            if (p != 0) p[3] = func_0037E1D8(3) ? 0x48 : 0x44;
        }
        if (D_L01_001D673C == 0 && func_L01_004C7670() == 0) {
            /* The original branches back on i >= 0 after decrementing from zero.
               RAC2 uses the same one-pass particle loop in src/pal/levels/shared/L00_00390F48.c. */
            i = 0;
            do {
                f32 angle = func_0037E2A8();
                f32 radius = func_0037E250(0.0f, 2.5f);
                f32 size = func_0037E250(0.0f, 1.5f);
                f32 life = func_0037E250(3.0f, 5.0f);
                s32 alpha = func_0037E208(100, 160);
                a.f[0] = func_00388960(angle) * radius;
                a.f[1] = func_00388978(angle) * radius;
                a.f[2] = 0.0f;
                vec_add_ba(&a, &a, obj + 0x10);
                p = func_L01_00467BD8(&a, 0x5005D152, 0x5D152, size, life, alpha);
                if (p != 0) p[3] = func_0037E1D8(3) ? 0x48 : 0x44;
                i--;
            } while (i >= 0);
        }
        if (func_00388398(vars + 0x18) != 0) func_003BD360(obj);
        break;
    }
    }
}
/* localdecomp:end func_L01_0038EF90 */
