#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L02_00352418 (src/levels/02_florana/L02_00352208.c). */
#include "common.h"
#include "vu0.h"

extern void func_00388830(void *, void *, f32);
extern void func_L01_00408C98(void *, s32, void *, void *, s32, s32, s32, s32, f32, s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_352320;
typedef struct { char pad0[0x2E4]; s32 f2E4; s32 f2E8; s32 f2EC; V4_352320 hist[16]; } FloranaProjectileTrailVars;
typedef struct { char pad0[0x10]; V4_352320 v10; char pad20[0x98]; struct { char pad[0x68]; FloranaProjectileTrailVars *p68; } *fB8; } O_352320;
extern void fe_func_003C3FC0(void *a, V4_352320 *b);
typedef int u128_t __attribute__((mode(TI)));
extern s32 zero_vector_florana_us[2];


/* localdecomp:start func_L02_00351308 */
extern void florana_enemy_projectile_trail_draw(u8 *);
typedef struct { vu0_v4 v0, v1, v2; f32 pad[2]; u8 b38, b39; u16 h3a; } FloranaProjectileTraceScratch;
extern u8 sound_slots_base_us[];
extern u8 sound_slots_base_us[];
typedef struct { u8 pad0[0xD0]; vu0_v4 vD0; u8 pad1[0x25C0 - 0xE0]; s32 f25C0; } FloranaProjectileHeroView;
extern FloranaProjectileHeroView hero_us;
extern u8 *D_L02_001DFAD0;
__asm__(".extern D_L02_001DFAD0, 16");
extern s32 level_frame_count_florana_us;
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388770(void *);
extern f32 func_00388800(void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern u8 *func_0037E0B8(void *);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern u8 *func_003BCFB0(s32, s32);
extern void func_003BD360(void *);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_003BEB58(void *, void *, void *, f32);
extern void func_003C26C8(void *);
extern void func_003CF790(void *, f32, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void draw_callback2_add(void (*)(void *), void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void moby_list_coll_off(void);
extern void moby_follow_parent(u8 *, u8 *);

void florana_enemy_projectile_update_us(u8 *self) {
    u8 *m;
    FloranaProjectileTraceScratch st;
    vu0_v4 t40, v50, v60, v70;
    s32 i;
    u8 **tbl;
    f32 len;
    s32 ub;
    u8 **p;
    u8 *tgt, *pos;

    *(u16 *)(self + 0x34) |= 0x100;
    m = *(u8 **)(self + 0x68);
    if (self[0x20] == 1 && func_00388800(self + 0x10, m + 0x30) < 1.5f && *(u16 *)(self + 0x96) >= 3) {
        func_003BD9A0(*(u8 **)(self + 0xB8), 0, &st);
        t40 = *(vu0_v4 *)(self + 0xE0);
        v50 = st.v2;
        func_003BEB58(self + 0xE0, &t40, &v50, 0.25f);
        func_00388830(self + 0xE0, self + 0xE0, 1.0f);
        func_00389158(self + 0xC0, self + 0xC0, self + 0xE0, -0.63995409f);
        func_00389158(self + 0xD0, self + 0xD0, self + 0xE0, -0.63995409f);
    } else {
        st.v0 = *(vu0_v4 *)zero_vector_florana_us;
        st.v0.z = 1.0f;
        st.v1 = *(vu0_v4 *)(self + 0xE0);
        func_003BEB58(self + 0xE0, &st.v1, &st.v0, 0.041f);
        func_00388830(self + 0xE0, self + 0xE0, 1.0f);
        func_00389158(self + 0xC0, self + 0xC0, self + 0xE0, -0.63995409f);
        func_00389158(self + 0xD0, self + 0xD0, self + 0xE0, -0.63995409f);
    }
    {
        s32 id = *(s32 *)(m + 0x24);
        u8 *e;
        if (id == -1 || (e = sound_slots_base_us + (id << 7), *(u8 **)(e + 0xDC) != self) || e[0xD0] == 0) {
            *(s32 *)(m + 0x24) = func_0039FE80(0, 4, self);
        }
    }
    func_003BDA38(self, 0, &st);
    func_00388830(&st.v1, m, 0.5f);
    func_003886E8(&st.v1, &st.v1, 2.0f);
    st.v1.w = 5627.9248f;
    ub = func_0037E0B8(*(u8 **)(self + 0xB8))[0x15];
    damage_info_fill(&st.v2, self, 0x10001, (f32)ub, &st.v1);
    st.b39 = 1;
    st.h3a = *(u16 *)(self + 0xAA);
    st.b38 = 0;
    func_003CF790(&st, 0.35f, 0, *(u8 **)(self + 0xB8), &st.v2);
    if (self[0x20] == 0) {
        *(u16 *)(self + 0x96) += 1;
        func_003BEBF8((f32 *)(m + 0x14), 0.1f, 0.0075f);
        len = func_00388770(m);
        *(f32 *)(m + 8) = ballistic_launch_vz(self + 0x10, m + 0x30, 0, len, 0.0f);
        tbl = &D_L02_001DFAD0;
        func_00388830(m, m, func_00388770(m));
        vec_add_ba(self + 0x10, self + 0x10, m);
        vec_sub_ba(&v50, m + 0x30, self + 0x10);
        v50.z = 0.0f;
        func_00388830(&v60, m, 1.0f);
        dir_turn_towards(m, m, &v50, 0, *(f32 *)(m + 0x14));
        p = tbl;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                *(s32 *)(*p + 0x98) = *(s32 *)(*(u8 **)(*p + 0x24) + 0x10);
                func_003C26C8(*p);
            }
            p++;
        }
        if (func_00388800(self + 0x10, m + 0x30) < 1.5f || coll_sphere_push(&st, 2, self, 0.25f) != 0) {
            *(u16 *)(self + 0x96) = 0;
            self[0x20] = 1;
            *(vu0_v4 *)(m + 0x30) = *(vu0_v4 *)(*(u8 **)(self + 0xB8) + 0x10);
            *(f32 *)(m + 0x14) = 0.0025f;
        }
        p = tbl;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                *(s32 *)(*p + 0x98) = *(s32 *)(*(u8 **)(*p + 0x24) + 0x10);
                func_003C26C8(*p);
            }
            p++;
        }
        if (coll_sphere_push(&st, 2, self, 0.25f) != 0) {
            *(u16 *)(self + 0x96) = 0;
            self[0x20] = 1;
            *(vu0_v4 *)(m + 0x30) = *(vu0_v4 *)(*(u8 **)(self + 0xB8) + 0x10);
            *(f32 *)(m + 0x14) = 1.0f;
        }
        moby_list_coll_off();
        if (func_00388800(self + 0x10, m + 0x30) > 4.0f) {
            if (*(s32 *)(m + 0x20) == hero_us.f25C0) {
                *(vu0_v4 *)(m + 0x30) = hero_us.vD0;
            } else {
                u8 *o = func_0037E0B8(*(u8 **)(m + 0x20));
                *(vu0_v4 *)(m + 0x30) = *(vu0_v4 *)(*(u8 **)(m + 0x20) + 0x10);
                if (o != 0) *(f32 *)(m + 0x38) += *(f32 *)(o + 0x10);
            }
        }
    } else if (self[0x20] == 1) {
        *(u16 *)(self + 0x96) += 1;
        tgt = m + 0x30;
        pos = self + 0x10;
        func_003BEBF8((f32 *)(m + 0x14), 0.35f, 0.0075f);
        func_003BDA38(*(u8 **)(self + 0xB8), 0, &v50);
        *(vu0_v4 *)(m + 0x30) = v50;
        func_00388830(m, m, func_00388770(m));
        vec_add_ba(self + 0x10, self + 0x10, m);
        vec_sub_ba(&v60, m + 0x30, self + 0x10);
        v60.z = 0.0f;
        func_00388830(&v70, m, 1.0f);
        dir_turn_towards(m, m, &v60, 0, *(f32 *)(m + 0x14));
        *(f32 *)(m + 8) = ballistic_launch_vz(pos, tgt, 0, func_00388770(m), 0.0f);
        if (func_00388800(pos, tgt) < 3.0f || *(u16 *)(self + 0x96) >= 0x12D) {
            s32 id;
            u8 *e;
            self[0x20] = 0;
            *(u16 *)(self + 0x96) = 0;
            if (*(u8 **)(m + 0x18) != 0) {
                func_003BD360(*(u8 **)(m + 0x18));
                *(s32 *)(m + 0x18) = 0;
            }
            if (*(u8 **)(m + 0x1C) != 0) {
                func_003BD360(*(u8 **)(m + 0x1C));
                *(s32 *)(m + 0x1C) = 0;
            }
            (*(u8 **)(self + 0xB8))[0xBC] = 0;
            id = *(s32 *)(m + 0x24);
            if (id != -1) {
                e = sound_slots_base_us + (id << 7);
                if (*(u8 **)(e + 0xDC) == self && e[0xD0] != 0) {
                    func_0039FB08(id);
                }
            }
            *(s32 *)(m + 0x24) = -1;
            *(u16 *)(self + 0x34) |= 2;
            return;
        }
    }
    if (*(u8 **)(m + 0x18) == 0) {
        *(u8 **)(m + 0x18) = func_003BCFB0(0x175C, 0x80);
        moby_follow_parent(*(u8 **)(m + 0x18), self);
        *(u16 *)(*(u8 **)(m + 0x18) + 0x34) |= 2;
        *(u16 *)(*(u8 **)(m + 0x18) + 0x34) |= 4;
        *(u16 *)(*(u8 **)(m + 0x18) + 0x34) |= 0x100;
        (*(u8 **)(m + 0x18))[0x23] = 0x20;
        *(u8 **)(m + 0x1C) = func_003BCFB0(0x175C, 0x80);
        moby_follow_parent(*(u8 **)(m + 0x1C), self);
        *(u16 *)(*(u8 **)(m + 0x1C) + 0x34) |= 2;
        *(u16 *)(*(u8 **)(m + 0x1C) + 0x34) |= 4;
        *(u16 *)(*(u8 **)(m + 0x1C) + 0x34) |= 0x100;
        (*(u8 **)(m + 0x1C))[0x23] = 0x10;
    } else {
        *(vu0_v4 *)(*(u8 **)(m + 0x18) + 0xC0) = *(vu0_v4 *)(self + 0xC0);
        *(vu0_v4 *)(*(u8 **)(m + 0x18) + 0xD0) = *(vu0_v4 *)(self + 0xD0);
        *(vu0_v4 *)(*(u8 **)(m + 0x18) + 0xE0) = *(vu0_v4 *)(self + 0xE0);
        *(vu0_v4 *)(*(u8 **)(m + 0x18) + 0x10) = *(vu0_v4 *)(self + 0x10);
        func_00388830(&v50, m, -0.5f);
        vec_add_ba(*(u8 **)(m + 0x18) + 0x10, *(u8 **)(m + 0x18) + 0x10, &v50);
        func_003C26C8(*(u8 **)(m + 0x18));
        *(vu0_v4 *)(*(u8 **)(m + 0x1C) + 0xC0) = *(vu0_v4 *)(self + 0xC0);
        *(vu0_v4 *)(*(u8 **)(m + 0x1C) + 0xD0) = *(vu0_v4 *)(self + 0xD0);
        *(vu0_v4 *)(*(u8 **)(m + 0x1C) + 0xE0) = *(vu0_v4 *)(self + 0xE0);
        vec_add_ba(*(u8 **)(m + 0x1C) + 0x10, *(u8 **)(m + 0x18) + 0x10, &v50);
        func_003C26C8(*(u8 **)(m + 0x1C));
    }
    if ((level_frame_count_florana_us & 1) == 0) florana_enemy_projectile_trail_record((void *)self);
    draw_callback2_add((void (*)(void *))florana_enemy_projectile_trail_draw, self);
}
/* localdecomp:end func_L02_00351308 */
