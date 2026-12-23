#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L02_0039AB30 */
typedef int u128_0039C730 __attribute__((mode(TI)));
typedef struct { vu0_v4 a; vu0_v4 b; vu0_v4 c; } Hit_0039C730;
extern u8 zero_vector_florana_us[] __attribute__((section(".sdata")));
extern u8 *D_L02_0021E2FC[];
extern u8 *collision_hit_moby_us[];
void swamp_monster_spit_update(u8 *self) {
    extern void moby_set_state(void *, s32, s32);
    extern void damage_info_fill(void *, s32, s32, f32, void *);
    extern s32 ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 func_003CE740(void *, void *, s32, void *, void *);
    extern s32 func_003CF790(void *, s32, void *, void *, f32);
    extern void func_003886E8(void *, void *, f32);
    extern void func_003BD360(void *);
    extern void func_003BF6A8(void *, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_003894A0(s32, s32, f32);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern u8 *particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
    u8 *st = *(u8 **)(self + 0x68);
    vu0_v4 pos;
    Hit_0039C730 hit;
    vu0_v4 dir;
    Hit_0039C730 info;
    u8 *r;
    u8 *g;
    s32 i, j;
    f32 a, b, c;
    s32 m1, m2;

    *(s32 *)(st + 0x24) += 1;
    if (*(s32 *)(st + 0x24) > 0xF0) {
        ball_damage_pushed(self, 0.6f, self + 0x10, 0x10001, *(f32 *)(st + 0x14), 0.0f, 0, 1, 0);
        moby_set_state(self, 1, -1);
    }
    switch (self[0x20]) {
    case 0:
        r = particle_spawn_ember_us(self + 0x10, zero_vector_florana_us, 6, 0x4F, 0xFF90, (s32)func_0037E2A8(), 472500.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (r != 0) {
            r[2] = *D_L02_0021E2FC[0];
        }
        r = particle_spawn_ember_us(self + 0x10, zero_vector_florana_us, 6, 0x4F, 0x10A182, (s32)func_0037E2A8(), 168000.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (r != 0) {
            r[2] = *D_L02_0021E2FC[0];
        }
        vec_add_ba(&pos, self + 0x10, st);
        damage_info_fill(&hit, (s32)self, 1, *(f32 *)(st + 0x14), st);
        *(u16 *)((u8 *)&hit + 0x1A) = *(u16 *)(self + 0xAA);
        moby_list_coll_on();
        i = func_003CE740(self + 0x10, &pos, 0, self, &hit);
        if (i != 0) {
            g = collision_hit_moby_us[0];
            if (g != 0 && *(s16 *)(g + 0xAA) == 0x186D && g[0x20] != 2 && g[0x20] != 5) {
                g[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (i != 0) {
            if (collision_hit_moby_us[0] != 0) {
                if (collision_hit_moby_us[0] == *(u8 **)(st + 0x10)) {
                    goto fail;
                }
                *(u128_0039C730 *)&dir = *(u128_0039C730 *)st;
                func_003886E8(&dir, &dir, 1.5f);
                dir.z = 1.0f;
                dir.w = 5627.925f;
                damage_info_fill(&info, (s32)self, 0x10001, *(f32 *)(st + 0x14), &dir);
                *((u8 *)&info + 0x19) = 1;
                *(u16 *)((u8 *)&info + 0x1A) = *(u16 *)(self + 0xAA);
                *((u8 *)&info + 0x18) = 0;
                func_003CF790(self + 0x10, 0, *(u8 **)(st + 0x10), &info, 0.6f);
                moby_set_state(self, 1, -1);
                return;
            } else {
                *(u128_0039C730 *)&dir = *(u128_0039C730 *)st;
                func_003886E8(&dir, &dir, 3.0f);
                dir.z = 1.0f;
                dir.w = 5627.925f;
                damage_info_fill(&info, (s32)self, 0x10001, *(f32 *)(st + 0x14), &dir);
                *((u8 *)&info + 0x19) = 1;
                *(u16 *)((u8 *)&info + 0x1A) = *(u16 *)(self + 0xAA);
                *((u8 *)&info + 0x18) = 0;
                func_003CF790(self + 0x10, 0, *(u8 **)(st + 0x10), &info, 0.6f);
                moby_set_state(self, 1, -1);
                return;
            }
        }
    fail:
        *(u128_0039C730 *)(self + 0x10) = *(u128_0039C730 *)&pos;
        func_003886E8(&dir, st, -0.5f);
        break;
    case 1:
        for (i = 0; i < 45; i++) {
            vu0_v4 *pp = &pos;
            pos = *(vu0_v4 *)(self + 0x10);
            func_003BF6A8(pp, 0.25f);
            pos.z += 0.25f;
            a = func_0037E2A8();
            b = func_0037E250(1.0f, 8.0f);
            c = func_0037E250(2.0f, 6.0f);
            func_003886E8(&hit.a, st, func_0037E250(0.0f, 0.0f) * 0.0166666675f);
            hit.a.x += func_00388960(a) * (b * 0.0166666675f);
            hit.a.y += func_00388978(a) * (b * 0.0166666675f);
            hit.a.z += c * 0.0166666675f;
            *(u128_0039C730 *)&hit.b = *(u128_0039C730 *)&hit.a;
            hit.b.z -= 0.1666666716f;
            for (j = 14; j >= 0; j--) {
                f32 s = func_0037E250(0.5f, 1.5f);
                hit.a.w = s * 0.125f;
                hit.b.w = s * 0.065f;
                func_003BF6A8(&pos, 0.125f);
                func_003BF6A8(&hit.b, 0.008333333768f);
                m1 = func_003894A0(0x8000EEEE, 0x8000FF90, func_0037E250(0.0f, 1.0f));
                m2 = func_003894A0(0xFFEE, 0xFFEE, func_0037E250(0.0f, 1.0f));
                particle_spawn_three_phase(&pos, &hit.a, &hit.b, m1, m2, 10, 0x1E, (s32)(func_0037E250(5.0f, 25.0f)), -1);
            }
        }
        func_003BD360(self);
        break;
    }
}
/* localdecomp:end func_L02_0039AB30 */
