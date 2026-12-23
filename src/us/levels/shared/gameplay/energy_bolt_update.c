#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L04_00355058 (src/levels/shared/L04_00355058.c): the lifetime limit is 120 frames (60 Hz) */
/* localdecomp:start func_L04_00354138 */
typedef struct {
    vu0_v4 vel;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    u32 x30;
    s32 x34;
    f32 x38;
    f32 x3C;
} EnergyBoltVars;

extern u8 *coll_hit_moby_marcadia_us[];
extern u8 *coll_hit_result_marcadia_us[];
extern void energy_bolt_draw(u8 *);
extern void energy_bolt_burst(f32, void *, u32, u32, u32, u32, u32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern s32 func_003CF790(s32, s32, f32, s32, s32);
extern void func_003886E8(void *, void *, f32);
extern void func_003BD360(void *);
extern void func_00389158(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);

void energy_bolt_update(u8 *p) {
    EnergyBoltVars *st;
    u8 *t;
    u8 *h;
    u8 *g;
    vu0_v4 np;
    u8 info[0x30];
    vu0_v4 dir;
    u8 info2[0x30];
    s32 hit;

    st = *(EnergyBoltVars **)(p + 0x68);
    t = p;
    if (st->x30 != 0xFFFFFFFF) {
        t = (u8 *)st->x10;
    }
    st->x24++;
    if (st->x24 >= 0x79) {
        ball_damage_pushed((s32)p, 0.6f, (s32)(p + 0x10), st->x2C, *(f32 *)&st->x14, 0.0f, 0, 1, 0);
        moby_set_state(p, 1, -1);
    }
    switch (p[0x20]) {
    case 0:
        st->x38 = st->x38 + st->x3C;
        vec_add_ba(&np, p + 0x10, st);
        damage_info_fill(info, p, st->x2C, *(f32 *)&st->x14, st);
        *(u16 *)(info + 0x1A) = *(u16 *)(p + 0xAA);
        *(s32 *)(info + 0x10) = st->x10;
        *(s32 *)(info + 0x28) = st->x30;
        info[0x19] = 1;
        info[0x18] = 0;
        moby_list_coll_on();
        hit = func_003CE740(p + 0x10, &np, 0, t, info);
        if (hit != 0) {
            h = coll_hit_moby_marcadia_us[0];
            if (h != 0 && *(s16 *)(h + 0xAA) == 0x186D && h[0x20] != 2 && h[0x20] != 5) {
                h[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            g = (u8 *)coll_hit_result_marcadia_us;
            if (*(s32 *)(g + 0x18) != 0) {
                if (*(s32 *)(g + 0x18) != st->x10) {
                    dir = *(vu0_v4 *)st;
                    func_003886E8(&dir, &dir, 2.0f);
                    dir.w = 5627.925f;
                    damage_info_fill(info2, p, st->x2C, *(f32 *)&st->x14, &dir);
                    info2[0x19] = 1;
                    *(u16 *)(info2 + 0x1A) = *(u16 *)(p + 0xAA);
                    *(s32 *)(info2 + 0x14) = 0x10000;
                    info2[0x18] = 0;
                    *(s32 *)(info2 + 0x10) = st->x10;
                    *(s32 *)(info2 + 0x28) = st->x30;
                    func_003CF790((s32)(g + 0x20), 0, 0.3f, (s32)p, (s32)info2);
                    moby_set_state(p, 1, -1);
                    return;
                }
            } else {
                dir = *(vu0_v4 *)st;
                func_003886E8(&dir, &dir, 3.0f);
                dir.w = 5627.925f;
                damage_info_fill(info2, p, st->x2C, *(f32 *)&st->x14, &dir);
                info2[0x19] = 1;
                *(u16 *)(info2 + 0x1A) = *(u16 *)(p + 0xAA);
                info2[0x18] = 0;
                *(s32 *)(info2 + 0x10) = st->x10;
                *(s32 *)(info2 + 0x28) = st->x30;
                func_003CF790((s32)(g + 0x20), 0, 0.6f, (s32)t, (s32)info2);
                moby_set_state(p, 1, -1);
                return;
            }
        }
        *(vu0_v4 *)(p + 0x10) = np;
        func_003886E8(&dir, st, -0.5f);
        qzero(info2);
        break;
    case 1:
        energy_bolt_burst(5.85f, p + 0x10, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 0x507030FF, 0x320000FF);
        func_003BD360(p);
        return;
    }
    func_00389158(p + 0xE0, p + 0xE0, p + 0xD0, 0.0f);
    func_00389158(p + 0xC0, p + 0xC0, p + 0xD0, 0.0f);
    draw_callback_add(energy_bolt_draw, p);
}
/* localdecomp:end func_L04_00354138 */
