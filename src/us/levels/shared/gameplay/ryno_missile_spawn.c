#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapon.h"
extern void *func_003BCFB0(s32, s32);

/* NTSC-U counterpart of func_L01_00383FB8. */
/* localdecomp:start func_L01_00382E18 */
typedef struct {
    u8 pad0[0x6E0];
    vu0_v4 v6E0;
    vu0_v4 v6F0;
    u8 pad700[0x16B0 - 0x700];
    s32 w16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *body;
    s32 state;
    u8 pad25C8[0x2874 - 0x25C8];
    s16 h2874;
} Hero_00383FB8;
typedef struct {
    vu0_v4 pos;
    vu0_v4 v10;
    vu0_v4 right;
    vu0_v4 up;
    vu0_v4 fwd;
} RynoCameraAxes;
extern Hero_00383FB8 D_001A4BE0_00382E18;
extern RynoCameraAxes D_L01_001E2A40_00382E18;
extern vu0_v4 coll_hit_point_us_l01;
extern s16 D_L01_001E01C0_00382E18[] __attribute__((section(".sdata")));
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];

u8 *func_L01_00382E18(u8 *owner, vu0_q *position, u8 *target, vu0_q *data) {
    extern void target_mark_draw(void *, void *, s32);
    extern void func_003886E8(vu0_q *, vu0_q *, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_003CE740(void *, void *, s32, void *, void *);
    extern void func_00388758(void *, void *, void *);
    extern f32 func_0037E250(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_003C26C8(void *);
    extern void func_L01_00448BD8(void *, short *, short);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    vu0_v4 tpos, start, off1, off2, end, delta;
    u8 *obj;
    u8 *d;
    f32 *p;
    u8 *r0, *r1, *r2;

    obj = (u8 *)func_003BCFB0(0x1873, 0x80);
    if (obj) {
        *(vu0_q *)(obj + 0x10) = *position;
        d = *(u8 **)(obj + 0x68);
        obj[0x30] = 0xFF;
        *(u16 *)(obj + 0x32) = 0xFF;
        obj[0x31] = 1;
        *(u16 *)(obj + 0x34) |= 0x100;
        obj[0x20] = 0;
        *(s32 *)(d + 0x50) = -1;
        if (target) {
            target_mark_draw(&tpos, target, 0);
            *(u8 **)(d + 0x10) = target;
        } else {
            qzero(&tpos);
        }
        if (D_001A4BE0_00382E18.state == 0x1D) {
            r0 = obj + 0xC0;
            r1 = obj + 0xD0;
            r2 = obj + 0xE0;
            *(vu0_q *)r0 = *(vu0_q *)&D_L01_001E2A40_00382E18.right;
            *(vu0_q *)r1 = *(vu0_q *)&D_L01_001E2A40_00382E18.up;
            *(vu0_q *)r2 = *(vu0_q *)&D_L01_001E2A40_00382E18.fwd;
            *(vu0_q *)(obj + 0x10) = *(vu0_q *)&D_L01_001E2A40_00382E18.pos;
            func_003886E8((vu0_q *)&start, (vu0_q *)&D_L01_001E2A40_00382E18.fwd, -0.2f);
            vec_add_ba(obj + 0x10, obj + 0x10, &start);
            func_003886E8((vu0_q *)&off1, (vu0_q *)&D_L01_001E2A40_00382E18.up, -0.25f);
            vec_add_ba(obj + 0x10, obj + 0x10, &off1);
            func_003886E8((vu0_q *)&off2, (vu0_q *)&D_L01_001E2A40_00382E18.right, 0.0f);
            vec_add_ab(obj + 0x10, obj + 0x10, &off2);
            if (target) {
                vec_sub_ab(r0, &tpos, obj + 0x10);
                func_00388830(r0, r0, 1.0f);
                func_00388758(r1, r0, D_001A4BE0_00382E18.body + 0xE0);
                func_00388830(r1, r1, 1.0f);
                func_00388758(r2, r1, r0);
            } else {
                func_003886E8((vu0_q *)&end, (vu0_q *)&D_L01_001E2A40_00382E18.right, 30.0f);
                vec_add_ab(&end, &D_L01_001E2A40_00382E18.pos, &end);
                if (func_003CE740(&D_L01_001E2A40_00382E18.pos, &end, 0, D_001A4BE0_00382E18.body, 0)) {
                    end = coll_hit_point_us_l01;
                }
                vec_sub_ab(&delta, &end, obj + 0x10);
                func_00388830(r0, &delta, 1.0f);
                func_00388758(r1, r0, D_001A4BE0_00382E18.body + 0xE0);
                func_00388830(r1, r1, 1.0f);
                func_00388758(r2, r1, r0);
            }
        } else if (D_001A4BE0_00382E18.h2874 == 1) {
            func_00388830(obj + 0xC0, owner + 0xD0, -1.0f);
            func_003886E8((vu0_q *)(obj + 0xD0), (vu0_q *)(owner + 0xC0), -1.0f);
            *(vu0_q *)(obj + 0xE0) = *(vu0_q *)(owner + 0xE0);
        } else if (D_001A4BE0_00382E18.w16B0 == 1 && !target) {
            *(vu0_q *)(obj + 0xC0) = *(vu0_q *)&D_L01_001E2A40_00382E18.right;
            *(vu0_q *)(obj + 0xD0) = *(vu0_q *)&D_L01_001E2A40_00382E18.up;
            *(vu0_q *)(obj + 0xE0) = *(vu0_q *)&D_L01_001E2A40_00382E18.fwd;
        } else if (target) {
            vec_sub_ab(obj + 0xC0, &tpos, obj + 0x10);
            func_00388830(obj + 0xC0, obj + 0xC0, 1.0f);
            func_00388758(obj + 0xD0, obj + 0xC0, D_001A4BE0_00382E18.body + 0xE0);
            func_00388830(obj + 0xD0, obj + 0xD0, 1.0f);
            func_00388758(obj + 0xE0, obj + 0xD0, obj + 0xC0);
        } else {
            *(vu0_q *)(obj + 0xC0) = *(vu0_q *)&D_001A4BE0_00382E18.v6F0;
            func_00388758(obj + 0xD0, obj + 0xC0, &D_001A4BE0_00382E18.v6E0);
            func_00388830(obj + 0xD0, obj + 0xD0, 1.0f);
            func_00388758(obj + 0xE0, obj + 0xD0, obj + 0xC0);
        }
        *(f32 *)(obj + 0xCC) = *(f32 *)(obj + 0xDC) = *(f32 *)(obj + 0xEC) = 0.0f;
        *(u8 **)(d + 0xC) = owner;
        *(f32 *)(d + 0x1C) = func_0037E250(4.0f, 10.0f);
        *(f32 *)(d + 0x20) = rand_range_signed(6.0f, 10.0f);
        *(f32 *)(d + 0x18) = (weapon_table_l01_us + item_weapon_rows_us[0x97])->shot_speed * 0.016666668f;
        *(f32 *)(d + 0x28) = func_0037E2A8();
        d[0x27] = 1;
        d[0x26] = 1;
        *(vu0_q *)(d + 0x30) = *(vu0_q *)(obj + 0xC0);
        *(vu0_q *)(d + 0x40) = *data;
        *(s16 *)(d + 0x24) = 300;
        if (target) {
            p = (f32 *)(target + 0x10);
            *(f32 *)d = p[0];
            *(f32 *)(d + 4) = p[1];
            *(f32 *)(d + 8) = p[2];
        }
        *(vu0_q *)&start = *(vu0_q *)(owner + 0x10);
        start.z = ((f32 *)position)[2];
        if (func_003CE740(&start, position, 0, D_001A4BE0_00382E18.body, 0)) {
            obj[0xBC] = 1;
            *(vu0_v4 *)(obj + 0x10) = coll_hit_point_us_l01;
        }
        func_003C26C8(obj);
        func_L01_00448BD8(obj, D_L01_001E01C0_00382E18, 31);
        *(s32 *)(d + 0x54) = projectile_curve_acquire(obj, 0, 0.6f, 1.0f, 1.0f);
        *(f32 *)(obj + 0x2C) *= 2.5f;
    }
    return obj;
}
/* localdecomp:end func_L01_00382E18 */
