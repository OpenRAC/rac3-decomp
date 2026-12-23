#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

/* NTSC-U counterpart of func_L01_0030F6C0 (src/levels/shared/L01_0030E630.c): the per-frame floats
 * are 5/6 of PAL's and the one per frame squared 25/36 (a 60 Hz frame against a 50 Hz one); the counts
 * 12, 25..42 and 4 are 15, 30..50 and 5 */
/* localdecomp:start func_L01_0030F3D0 */
extern s32 hero_moby[];
__asm__(".extern D_L01_001DC6D4_0030F3D0, 4");
extern f32 D_L01_001DC6D4_0030F3D0;
extern u8 D_L01_001EAA80_0030F3D0[];
extern u8 coll_hit_point_us_l01[];
extern u8 coll_hit_normal_us[];
extern u8 zero_vector_us_l01;
extern u8 lava_gun_weapon_row_us[];
typedef struct { u8 pad[0x6C]; f32 f6C; u8 rest[0x80]; } LobbedShotWeaponRow;
extern LobbedShotWeaponRow D_L01_002C5640_0030F3D0[];
extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_00382538(void);
extern s32 func_0013D3E0(void);
extern void vec_copy_unless_flag(void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern void projectile_curve_release(s32);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern void fe_func_0038D308(void *, void *);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D098(f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern void fe_func_0038D890(void *, void *, void *, f32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 fe_func_0038CAD0(void *);
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void func_L01_0031AC38(void *, s32, void *);
extern void projectile_impact_burst(void *, s32, void *, void *, f32);
extern void fx_sprite_draw_on_surface(void *, f32, s32, s32, f32, s32, s32, void *);
extern void func_L01_003101C8(void *);
extern s32 entity_slot_is_held(s32, s32);
extern void draw_callback_add(void *, void *);
extern void fe_func_003C2880(void *);
extern void lobbed_item11_shot_draw(void);
extern u8 *particle_spawn_packed_frames_us(void *, void *, void *, s32, s32, u8, u8, u8, f32, s32, s32);


void lobbed_item11_shot_update_us(u8 *self)
{
    u8 *pos;
    u8 *pt;
    u8 *q0;
    s32 *kp;
    u8 *pp;
    u8 *q2;
    u8 *c0;
    u8 *d;
    u8 *la;
    u8 *lb;
    u8 *t;
    vu0_v4 *w;
    u8 *p;
    u8 *q;
    u8 *m;
    u8 *r;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    s32 sgn;
    f32 a;
    f32 s1;
    f32 s2;
    f32 s3;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60[3];
    vu0_v4 v90;

    p = *(u8 **)(self + 0x68);
    if (self[0x20] != 0) {
        vec_copy_unless_flag(self + 0x10, self + 0x10);
        q = p + 0x10;
        for (i = 0; i < 4; i++) {
            vec_copy_unless_flag(q, q);
            q += 0x10;
        }
    }
    switch (self[0x20]) {
    case 0:
        q0 = p + 0x10;
        for (i = 0; i < 4; i++) {
            *(s128 *)q0 = *(s128 *)(self + 0x10);
            q0 += 0x10;
        }
        self[0x20] = 1;
    case 1:
        v10 = *(vu0_v4 *)(self + 0x10);
        t = self + 0x10;
        i = 3;
        c0 = self + 0xC0;
        projectile_curve_update(*(s32 *)(p + 0x78), p, 0);
        pt = p + 0x60;
        la = p + 0x30;
        lb = p + 0x40;
        vec_add_ab(t, t, p);
        projectile_gravity(t, p, D_L01_001DC6D4_0030F3D0 * 0.000277777785f);
        pos = t;
        for (; i > 0; i--) {
            fe_func_0038CDF8(lb, lb, la, 0.2f);
            la -= 0x10;
            lb -= 0x10;
        }
        *(s128 *)(p + 0x10) = *(s128 *)(self + 0x10);
        *(f32 *)(p + 0x64) = fe_func_0038DAB8(*(f32 *)(p + 0x64), *(f32 *)(p + 0x68));
        qzero(&v20);
        v20.y = *(f32 *)(p + 0x64) * 0.5f;
        v20.x = *(f32 *)(p + 0x64) * 0.25f;
        v20.z = *(f32 *)(p + 0x64) * 0.375f;
        t = (u8 *)&v20;
        fe_func_0038D308(c0, t);
        *(f32 *)(self + 0xC0) *= (fe_func_0038D0B0(*(f32 *)(p + 0x64)) + 2.0f) * 0.4f;
        *(f32 *)(self + 0xD4) *= (fe_func_0038D098(*(f32 *)(p + 0x64)) + 2.0f) * 0.5f;
        *(f32 *)(self + 0xE8) *= (fe_func_0038D0B0(*(f32 *)(p + 0x64)) + 2.0f) * 0.75f;
        {
            s32 c = fe_func_00382498(0x7F, 0xFF);
            *(s32 *)(self + 0x78) = (c << 16) + (c << 8) + c | 0x7F000000;
        }
        fe_func_0038CE20(&v30, p, -0.125f);
        if (func_0013D3E0() % 10 == 0) {
            qzero(&v50);
            v40.x = *(f32 *)(self + 0x10) + fe_func_003824E0(-0.15f, 0.15f);
            v40.y = *(f32 *)(self + 0x14) + fe_func_003824E0(-0.15f, 0.15f);
            v40.z = *(f32 *)(self + 0x18) + fe_func_003824E0(-0.15f, 0.15f);
            v50.x = fe_func_003824E0(-0.025f, 0.025f);
            v50.y = fe_func_003824E0(-0.025f, 0.025f);
            v50.z = fe_func_003824E0(0.0f, 0.025f);
            t = (u8 *)&v50;
            fe_func_0038CF68(t, t, 0.05f);
            particle_spawn_spark_us(&v40, t, 0, -1.0f, 0.0f);
        }
        if (fe_func_0038CAD0(pt) != 0) {
            goto kill;
        }
        if (fe_func_003D3CB0(&v10, pos, 0, self, 0) != 0) {
            k = 1;
        } else {
            k = coll_sphere_push(pos, 0, self, 0.05f) != 0;
        }
        if (k != 0) {
            d = D_L01_001EAA80_0030F3D0;
            m = *(u8 **)(d + 0x18);
            if (m != 0) {
                if ((*(unsigned long *)(m + 0x30) & ((unsigned long)0xA000 << 31)) != 0 && m != (u8 *)hero_moby[0] && *(s16 *)(m + 0xAA) != 0x5C9) {
                    vec_sub_ab(&v40, m + 0x10, (u8 *)hero_moby[0] + 0x10);
                    fe_func_0038CF68(&v40, &v40, 1.0f);
                    fe_func_0038CF68(v60, v60, 0.116666675f);
                    damage_info_fill(v60, self, 0x1110000,
                                      (D_L01_002C5640_0030F3D0 + lava_gun_weapon_row_us[0])->f6C, &v40);
                    *(s128 *)v60 = *(s128 *)&v40;
                    *(f32 *)((u8 *)v60 + 0xC) = 5627.925f;
                    ((u8 *)v60)[0x18] = 5;
                    *(s32 *)((u8 *)v60 + 0x20) = 1;
                    ((u8 *)v60)[0x19] = 1;
                    *(s16 *)((u8 *)v60 + 0x1A) = *(u16 *)(*(u8 **)(d + 0x18) + 0xAA);
                    damage_queue(*(u8 **)(d + 0x18), v60);
                    func_L01_0031AC38(*(u8 **)(d + 0x18), 0xA1, *(void **)(self + 0xB8));
                    m = *(u8 **)(d + 0x18);
                    *(s128 *)&v50 = *(s128 *)(m + 0x10);
                    v50.z += 5.0f;
                    *(s128 *)(self + 0x10) = *(s128 *)(d + 0x20);
                    self[0x20] = 2;
                    *(u16 *)(self + 0x34) |= 0x41;
                    *(s128 *)&v40 = *(s128 *)&v50;
                    v40.z -= 10.0f;
                    *(s128 *)(p + 0x50) = *(s128 *)(d + 0x40);
                    *(s32 *)(p + 0x7C) = 1;
                    for (i = 0; i < 3; i++) {
                        fe_func_0038CF68(&v90, coll_hit_normal_us, fe_func_003824E0(0.166666672f, 0.333333343f));
                        v90.x += fe_func_003824E0(-0.15f, 0.15f);
                        v90.y += fe_func_003824E0(-0.15f, 0.15f);
                        v90.z += fe_func_003824E0(-0.15f, 0.15f);
                        fe_func_0038CF68(&v90, &v90, fe_func_003824E0(0.0333333351f, 0.100000009f));
                        particle_spawn_spark_us(pos, &v90, 0, -1.0f, 0.0f);
                    }
                } else {
                    *(s128 *)(self + 0x10) = *(s128 *)coll_hit_point_us_l01;
                    self[0x20] = 2;
                    *(u16 *)(self + 0x34) |= 0x41;
                    *(s128 *)(p + 0x50) = *(s128 *)(coll_hit_point_us_l01 + 0x20);
                    for (i = 0; i < 6; i++) {
                        fe_func_0038CF68(&v40, coll_hit_normal_us, fe_func_003824E0(0.166666672f, 0.333333343f));
                        v40.x += fe_func_003824E0(-0.15f, 0.15f);
                        v40.y += fe_func_003824E0(-0.15f, 0.15f);
                        v40.z += fe_func_003824E0(-0.15f, 0.15f);
                        fe_func_0038CF68(&v40, &v40, fe_func_003824E0(0.0333333351f, 0.100000009f));
                        particle_spawn_spark_us(pos, &v40, 0, -1.0f, 0.0f);
                    }
                }
            } else {
                *(s128 *)(self + 0x10) = *(s128 *)(d + 0x20);
                *(u16 *)(self + 0x34) |= 0x41;
                self[0x20] = 2;
                *(s128 *)(p + 0x50) = *(s128 *)(d + 0x40);
                for (i = 0; i < 6; i++) {
                    fe_func_0038CF68(&v40, coll_hit_normal_us, fe_func_003824E0(0.166666672f, 0.333333343f));
                    v40.x += fe_func_003824E0(-0.15f, 0.15f);
                    v40.y += fe_func_003824E0(-0.15f, 0.15f);
                    v40.z += fe_func_003824E0(-0.15f, 0.15f);
                    fe_func_0038CF68(&v40, &v40, fe_func_003824E0(0.0333333351f, 0.100000009f));
                    particle_spawn_spark_us(pos, &v40, 0, -1.0f, 0.0f);
                }
            }
            *(s32 *)(p + 0x60) = 0xF;
            projectile_impact_burst(self, 0xF, pos, coll_hit_normal_us, 0.0833333358f);
        }
        break;
    case 2:
        w = &v50;
        ((s32 *)&v40)[0] = 0x44;
        ((s32 *)&v40)[1] = 0x48;
        fe_func_0038CF68(w, p, 2.0f);
        la = self + 0x10;
        vec_add_ab(&v50, &v50, la);
        fe_func_0038CE90(v60, la, &v50);
        fe_func_0038CF68(v60, v60, 1.0f);
        fe_func_0038D890(v60, v60, p, fe_func_00382538());
        a = fe_func_003824E0(0.00833333377f, 0.0500000045f);
        kp = (s32 *)&v40 + func_0013D3E0() % 2;
        n = fe_func_00382498(0x1E, 0x32);
        particle_spawn_packed_frames_us(la, p, v60, *kp, n, 0, 0, 0, a, 0, 0);
        s1 = fe_func_003824E0(0.75f, 1.2f);
        n = fe_func_00382498(0x3F, 0x5F);
        fx_sprite_draw_on_surface(la, s1, 0x103080, n, fe_func_00382538(), 0xB, 2, p);
        s2 = fe_func_003824E0(0.75f, 1.2f) * 0.75f;
        n = fe_func_00382498(0x4F, 0x6F);
        fx_sprite_draw_on_surface(la, s2, 0x103080, n, fe_func_00382538(), 0xB, 2, p);
        s3 = fe_func_003824E0(0.75f, 1.2f) * 0.5f;
        n = fe_func_00382498(0x5F, 0x7F);
        fx_sprite_draw_on_surface(la, s3, 0x103080, n, fe_func_00382538(), 0xB, 2, p);
        if (fe_func_0038CAD0(p + 0x60) != 0) {
            goto kill;
        }
        if (*(s32 *)(p + 0x7C) == 0) {
            for (i = 3, lb = p + 0x30, t = p + 0x40; i > 0; i--) {
                fe_func_0038CDF8(t, t, lb, 0.2f);
                lb -= 0x10;
                t -= 0x10;
            }
        } else {
            for (i = 3, lb = p + 0x30, t = p + 0x40; i > 0; i--) {
                fe_func_0038CDF8(t, t, lb, 0.5f);
                lb -= 0x10;
                t -= 0x10;
            }
        }
        *(s128 *)(p + 0x10) = *(s128 *)(self + 0x10);
        *(f32 *)(self + 0x2C) += 0.0005f;
        break;
    }
    if (self[0x20] == 1) {
        /* do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes make flow count the
         * D_L01_001EAA80_0030F3D0 base's refs at a deeper loop level, so global allocates it before the pos copy (retail $s6/$s7). */
        do {
        pos = self + 0x10;
        for (j = 0; j < 4; j++) {
            n = fe_func_00382468(5);
            sgn = fe_func_00382468(2);
            r = particle_spawn_smoke_us(pos, 0.2f, 1.0f, 0.9f, 210000.0f, sgn ? -n : n, &zero_vector_us_l01, 0x7F204080, 1);
            if (r != 0) {
                *(s16 *)(r + 0xA) = 5;
                r[9] = 0x44;
                q2 = r + 0x20;
                *(s32 *)(q2 + 4) = 2;
                q2[0xA] = 0x30;
                q2[0xB] = r[0xA];
            }
        }
        for (j = 0; j < 3; j++) {
            n = fe_func_00382468(3);
            sgn = fe_func_00382468(2);
            r = particle_spawn_smoke_us(pos, 0.05f, 1.0f, 0.9f, 157500.0f, sgn ? -n : n, &zero_vector_us_l01, 0x7F4080FF, 1);
            if (r != 0) {
                *(s16 *)(r + 0xA) = 2;
                r[9] = 0x44;
                q2 = r + 0x20;
                *(s32 *)(q2 + 4) = 2;
                q2[0xA] = 0x40;
                q2[0xB] = r[0xA];
            }
        }
        } while (0);
        for (j = 0; j < 2; j++) {
            n = fe_func_00382468(3);
            sgn = fe_func_00382468(2);
            r = particle_spawn_smoke_us(pos, 0.05f, 1.0f, 0.9f, 105000.0f, sgn ? -n : n, &zero_vector_us_l01, 0x7FFFFFFF, 1);
            if (r != 0) {
                *(s16 *)(r + 0xA) = 2;
                r[9] = 0x44;
                q2 = r + 0x20;
                *(s32 *)(q2 + 4) = 2;
                q2[0xA] = 0x60;
                q2[0xB] = r[0xA];
            }
        }
    }
    func_L01_003101C8(self);
    if (entity_slot_is_held(*(s32 *)(p + 0x74), *(s32 *)(p + 0x70)) == 0) {
    kill:
        projectile_curve_release(*(s32 *)(p + 0x78));
        fe_func_003C2880(self);
    } else {
        draw_callback_add(lobbed_item11_shot_draw, self);
    }
}
/* localdecomp:end func_L01_0030F3D0 */
