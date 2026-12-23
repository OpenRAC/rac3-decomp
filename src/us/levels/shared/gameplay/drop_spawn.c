#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003F79D8 (src/levels/shared/L01_003F79D8.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L01_003F5830 */
extern void moby_class_bangles(u8 *, s32 *, s32 *);
extern s32 moby_has_bangle_points(u8 *, s32);
extern u8 *func_003BCFB0(s32, s32);
extern u8 *moby_reaction_vars(u8 *);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_set_colour_packed(u8 *, s32);
extern void func_00388BD0(u8 *, u8 *);
extern void func_003C2868(u8 *);
extern f32 func_00388978(f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void func_003BD490(u8 *);
extern void func_003C1A90(u8 *);
extern u8 bangle_debris_update_us[];
extern void debris_init(u8 *m, s32 mode, s32 index, vu0_q *a, vu0_q *b, f32 f, s32 byte, s32 half);

u8 *func_L01_003F5830(u8 *parent, s32 kind, s32 id, s32 count, vu0_q *pos, vu0_q *rot, vu0_q *vel, u8 fl, f32 sa, f32 sb, s32 life, s32 z, s32 x80) {
    vu0_v4 q;
    s32 res[2];
    u8 *obj;
    u8 *a;
    s32 flagsw;

    if (id != 0xCDB && (u32)(kind - 1) < 2) {
        moby_class_bangles(parent, &res[0], &res[1]);
        if (((res[0] >> count) ^ 1) & 1) {
            return 0;
        }
        if (kind == 2 && moby_has_bangle_points(parent, count) == 0) {
            return 0;
        }
    }
    obj = func_003BCFB0(id, x80);
    flagsw = 0;
    a = moby_reaction_vars(parent);
    if (a != 0) {
        {
            s32 hi = 0x80000000;
            s32 t = (a[5] << 8) | hi;
            flagsw = ((a[6] << 16) | t) | a[4];
        }
    }
    if (obj != 0) {
        moby_follow_parent(obj, parent);
        if (flagsw != 0) {
            moby_set_colour_packed(obj, flagsw);
        }
        *(vu0_q *)(obj + 0x10) = *pos;
        *(vu0_q *)(obj + 0xF0) = *rot;
        func_00388BD0(obj + 0xC0, obj + 0xF0);
        if (parent != 0) {
            *(f32 *)(obj + 0x2C) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * (*(f32 *)(parent + 0x2C) / *(f32 *)(*(u8 **)(parent + 0x24) + 0x24));
        }
        func_003C2868(obj);
        {
            u32 h = *(u16 *)(obj + 0x34) & 0xABDB;
            *(u16 *)(obj + 0x34) = h | 0x140;
            if (parent != 0) {
                if (*(u16 *)(parent + 0x34) & 0x800) {
                    *(u16 *)(obj + 0x34) = h | 0x940;
                }
                if (parent[0x7E] & 0x80) {
                    u8 b = (obj[0x7E] | 0x80) & 0x8F;
                    obj[0x7E] = b;
                    obj[0x7E] = b | (parent[0x7E] & 0x70);
                }
            }
        }
        *(s32 *)(obj + 0x98) = 0;
        *(u8 **)(*(u8 **)(obj + 0x68) + 0x54) = parent;
        sa = func_00388978(sa * 0.017453292f * 0.0166666675f * 0.5f);
        vec_random_direction_length(&q.x, sa, sa);
        sa = sa * sa;
        q.w = sqrt_asm(1.0f - sa);
        if (kind == 1) {
            if (parent != 0) {
                obj[0x42] = parent[0x43];
                obj[0x43] = parent[0x43];
            }
            func_003BD490(obj);
            *(s32 *)(obj + 0x48) = 0;
            *(s32 *)(obj + 0x44) = 0;
            func_003C1A90(obj);
        }
        debris_init(obj, kind, count, vel, (vu0_q *)&q, sb, fl, life);
        if (*(u16 *)(obj + 0x7C) & 0x8000) {
            if (*(u16 *)(obj + 0x34) & 0x10) {
                *(u16 *)(obj + 0x34) &= 0xFFEF;
            }
        }
        *(u8 **)(obj + 0x64) = bangle_debris_update_us;
        *(u16 *)(obj + 0x34) &= 0xFFFD;
    }
    return obj;
}
/* localdecomp:end func_L01_003F5830 */
