#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L02_003A0EE8 (src/levels/02_florana/L02_003A0EE8.c). */
#include "common.h"

/* localdecomp:start func_L02_0039F148 */
#include "vu0.h"
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0EE8;
typedef struct {
    s32 f0;
    u8 f4;
    u8 f5;
    s16 f6;
    f32 f8;
    s32 fC;
    V4_3A0EE8 v;
    s32 t20;
    f32 f24;
    f32 f28;
    s16 f2C;
    s16 f2E;
} FloranaFlameVars;
typedef struct FloranaFlame {
    u8 pad0[0x10];
    V4_3A0EE8 pos;
    u8 state;
    u8 pad21[3];
    struct { u8 pad[0x10]; s32 f10; } *f24;
    u8 pad28[0x40];
    FloranaFlameVars *vars;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0xE];
    u16 fAA;
    u8 padAC[0x44];
    f32 fF0;
    u8 padF4[4];
    f32 fF8;
} FloranaFlame;
typedef struct { u8 pad0[0x18]; u8 f18; u8 f19; u16 f1A; u8 pad1C[4]; } DamageInfo;
typedef struct {
    u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x15E]; f32 f33C; u8 pad340[0x2E]; s16 f36E;
    u8 pad370[0x2250]; s32 f25C0; s32 f25C4; u8 pad25C8[0x288]; s32 f2850;
} HeroFlameFields;
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } CameraShake;
typedef struct { u8 pad[0xAA]; s16 fAA; } HitMoby;
typedef union { V4_3A0EE8 v[2]; DamageInfo i; } A_3A0EE8;

struct O_3A2320;
extern void florana_flame_hazard_init(struct O_3A2320 *);
extern s32 point_in_shape_group(void *, s32);
extern f32 func_00389380(f32, f32);
extern s32 func_003883C8(void *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern f32 func_00388770(void *);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_003887C8(void *, void *);
extern void blob_shadow_add(void *, f32);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 challenge_mode_active(void);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_0039FB08(s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void func_003BF6A8(void *, f32);
extern void *fx_ring_spawn_level(void *, s32, f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 func_0037E2A8(void);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern u8 *particle_spawn_falling_us(void *, void *, s32, s32);
extern s32 func_00388398(void *);
extern void func_003BD360(void *);

extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];
extern HeroFlameFields hero_us;
extern V4_3A0EE8 collision_output_us[];
extern CameraShake camera_transform_florana_us;
extern HitMoby *collision_hit_moby_us[];
extern HitMoby *collision_sphere_hits_us[];
extern f32 challenge_mode_damage_by_level_us[];
extern u8 *particle_type_textures_florana_us[];
extern s32 D_001D545C_sda;

void florana_flame_hazard_update(FloranaFlame *self) {
    FloranaFlameVars *v;
    V4_3A0EE8 prev;
    A_3A0EE8 a;
    V4_3A0EE8 pos2;
    V4_3A0EE8 tmp;
    u8 *rr;
    f32 f;
    f32 d;
    s32 i;
    s32 n;
    s32 hit;
    s32 mode;
    s32 cnt;
    s32 k;

    florana_flame_hazard_init((struct O_3A2320 *)self);
    v = self->vars;
    switch (self->state) {
    case 1:
        if (v->f0 != -1 && point_in_shape_group(hero_position_us, v->f0) != 0) {
            self->state = 2;
        }
        break;
    case 2:
        prev = self->pos;
        v->v.z -= v->f8;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->fF0 = func_00389380(self->fF0, v->f28);
        if (v->f6 == 1) self->fF8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (func_003883C8(&v->f2C) != 0
            && (func_003CE740(&prev, &self->pos, 2, self, 0) != 0
                || coll_sphere_push(&self->pos, 2, self, v->f24) != 0)) {
            V4_3A0EE8 *contact;
            if (v->f4 != 0) {
                vec_reflect(&v->v, &v->v, &collision_output_us[4]);
                v->f28 = func_00388770(&v->v);
            } else {
                vec_reflect(&v->v, &v->v, &collision_output_us[4]);
                v->v.z *= 0.7f;
                v->v.y *= 1.15f;
                v->v.x = 0.0f;
                v->f28 = func_00388770(&v->v) * 0.6f;
                if (v->v.y < -0.100000001f) v->v.y = -0.150000006f;
                if (v->f28 > 1.10000002f) v->f28 = 1.10000002f;
            }
            contact = &collision_output_us[2];
            a.v[0] = *contact;
            a.v[0].z += 0.15f;
            cnt = v->f2E * 6;
            for (i = 0; i < cnt; i++) {
                f32 f = func_0037E250(0.3f, 0.6f) * 210000.0f;
                u8 *rr;
                a.v[1].x = rand_range_signed(0.0f, 0.0166666675f);
                a.v[1].y = rand_range_signed(0.0f, 0.0166666675f);
                a.v[1].z = func_0037E250(0.25f, 0.8f) * 0.0166666675f;
                pos2 = a.v[0];
                pos2.x += rand_range_signed(0.0f, 0.6f);
                pos2.y += rand_range_signed(0.0f, 0.6f);
                pos2.z += rand_range_signed(0.0f, 0.2f);
                rr = particle_spawn_flame(&pos2, &a.v[1], (func_0037E208(35, 60)), 0x128090A0,
                                       func_0037E1D8(2) != 0 ? 1 : -1, 0x32, 0, f, f, 0.0f, 0);
                if (rr != 0) {
                    rr[2] = particle_type_textures_florana_us[23][0];
                    rr[3] = 0x44;
                }
                if (v->f4 != 0) {
                    self->state = 3;
                    v->v.z = 0.0f;
                    self->pos.z = collision_output_us[2].z + 0.98f;
                    v->f8 = 0.00555555569f;
                }
            }
            func_0039FE80(0, 0, self);
            {
            f32 dd = func_003887C8(&self->pos, hero_position_us);
            f32 e = ((f32)v->f2E * dd == 0.0f) ? 1.0f : 0.5f / dd;
            camera_transform_florana_us.f20 = e;
            }
            camera_transform_florana_us.f28 = 0x19;
            camera_transform_florana_us.f2C = 0;
            if (--v->f2E == 0) self->state = 3;
        }
        blob_shadow_add(self, v->f6 == 0 ? 0.7f : 1.1f);
        hit = 0;
        n = func_003CF790(&self->pos, 0, self, 0, v->f6 == 0 ? 0.8f : 1.1f);
        if (n != 0) {
            s32 j;
            for (j = 0; j < n; j++) {
                if (collision_sphere_hits_us[j]->fAA != 0x18C2) {
                    if (collision_sphere_hits_us[j]->fAA == 0) {
                        if (hero_us.f36E != 0 && hero_us.f33C > 0.5f) {
                            tmp = v->v;
                            func_003886E8(&tmp, &tmp, 3.0f);
                            tmp.w = 5627.9248f;
                            self->f98 = self->f24->f10;
                            damage_info_fill(&a, self, 1, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[level_current_us] : 1.0f, &tmp);
                        } else if (hero_us.f25C4 != 0x91 && hero_us.f2850 != 0) {
                            if (hero_us.f1DC == 0) {
                                self->f98 = 0;
                                damage_info_fill_unpushed(&a, self, 8,
                                                  challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[D_001D545C_sda] : 1.0f);
                                hit = 1;
                            } else {
                                hero_us.f1DC = 0;
                                self->f98 = 0;
                                damage_info_fill_unpushed(&a, self, 8, 0.0f);
                                hit = 1;
                            }
                        }
                    } else {
                        tmp = v->v;
                        func_003886E8(&tmp, &tmp, 3.0f);
                        tmp.w = 5627.9248f;
                        self->f98 = self->f24->f10;
                        damage_info_fill(&a, self, 0x10000, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[level_current_us] : 1.0f, &tmp);
                        hit = 1;
                    }
                    a.i.f19 = 1;
                    a.i.f1A = self->fAA;
                    a.i.f18 = 0;
                    damage_queue(collision_sphere_hits_us[j], &a);
                }
            }
        }
        if (hit != 0) {
            if ((s32)collision_hit_moby_us[0] != hero_us.f25C0 || hero_us.f1DC == 0) {
                func_0039FE80(2, 0, self);
            }
        }
        if ((v->f6 == 0 && self->pos.y < 248.0f) || self->pos.z <= 22.0f) {
            self->state = 4;
            if (v->fC != -1) {
                u8 *e = sound_slots_base_us + (v->fC << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) func_0039FB08(v->fC);
            }
            v->fC = -1;
            self->f98 = self->f24->f10;
        }
        break;
    case 3:
        prev = self->pos;
        v->v.z -= v->f8;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->fF0 = func_00389380(self->fF0, v->f28);
        if (v->f6 == 1) self->fF8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (sound_slot_active_for_moby(self, v->fC) == 0) v->fC = func_0039FE80(1, 4, self);
        if (func_003883C8(&v->f2C) != 0
            && (func_003CE740(&prev, &self->pos, 2, self, 0) != 0
                || coll_sphere_push(&self->pos, 2, self, v->f24) != 0)) {
            V4_3A0EE8 *contact;
            f32 f;
            u8 *rr;
            if (v->f4 != 0) {
                if (collision_hit_moby_us[0] != 0 && collision_hit_moby_us[0]->fAA == 0x18C2) {
                    self->pos.z += 0.2f;
                } else {
                    vec_reflect(&v->v, &v->v, &collision_output_us[4]);
                    v->f28 = func_00388770(&v->v);
                    if (v->v.z > 0.0f) v->v.z = 0.0f;
                }
            } else {
                vec_reflect(&v->v, &v->v, &collision_output_us[4]);
                v->v.z *= 0.300000012f;
                v->v.y *= 1.14999998f;
                v->v.x = 0.0f;
                v->f28 = func_00388770(&v->v) * 0.600000024f;
                if (v->v.y < -0.100000001f) v->v.y = -0.150000006f;
                if (v->f28 > 1.10000002f) v->f28 = 1.10000002f;
            }
            contact = &collision_output_us[2];
            a.v[0] = *contact;
            func_003BF6A8(&a.v[0], 0.2f);
            *(u128_t *)&pos2 = 0;
            pos2.z = func_0037E250(0.05f, 0.5f) * 0.0166666675f;
            a.v[1] = pos2;
            f = func_0037E250(0.7f, 1.0f) * 210000.0f;
            rr = particle_spawn_flame(&a.v[0], &a.v[1], (func_0037E208(35, 60)), 0x128090A0,
                                   func_0037E1D8(2) != 0 ? 1 : -1, 0x32, 0, f, f, 0.0f, 0);
            if (rr != 0) {
                rr[2] = particle_type_textures_florana_us[23][0];
                rr[3] = 0x44;
            }
            if (v->f4 != 0) self->pos.z = contact->z + 0.98f;
        }
        blob_shadow_add(self, v->f6 == 0 ? 0.7f : 1.1f);
        hit = 0;
        n = func_003CF790(&self->pos, 0, self, 0, v->f6 == 0 ? 0.8f : 1.1f);
        if (n != 0) {
            s32 j;
            for (j = 0; j < n; j++) {
                if (collision_sphere_hits_us[j]->fAA != 0x18C2) {
                    if (collision_sphere_hits_us[j]->fAA == 0) {
                        if (hero_us.f36E != 0 && hero_us.f33C > 0.5f) {
                            tmp = v->v;
                            func_003886E8(&tmp, &tmp, 3.0f);
                            tmp.w = 5627.9248f;
                            self->f98 = self->f24->f10;
                            damage_info_fill(&a, self, 1, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[level_current_us] : 1.0f, &tmp);
                        } else if (hero_us.f25C4 != 0x91 && hero_us.f2850 != 0) {
                            if (hero_us.f1DC == 0) {
                                self->f98 = 0;
                                damage_info_fill_unpushed(&a, self, 8,
                                                  challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[D_001D545C_sda] : 1.0f);
                                hit = 1;
                            } else {
                                hero_us.f1DC = 0;
                                self->f98 = 0;
                                damage_info_fill_unpushed(&a, self, 8, 0.0f);
                                hit = 1;
                            }
                        }
                    } else {
                        tmp = v->v;
                        func_003886E8(&tmp, &tmp, 3.0f);
                        tmp.w = 5627.9248f;
                        self->f98 = self->f24->f10;
                        damage_info_fill(&a, self, 0x10000, challenge_mode_active() != 0 ? challenge_mode_damage_by_level_us[level_current_us] : 1.0f, &tmp);
                        hit = 1;
                    }
                    a.i.f19 = 1;
                    a.i.f1A = self->fAA;
                    a.i.f18 = 0;
                    damage_queue(collision_sphere_hits_us[j], &a);
                }
            }
        }
        if (hit != 0) {
            if ((s32)collision_hit_moby_us[0] != hero_us.f25C0 || hero_us.f1DC == 0) {
                func_0039FE80(2, 0, self);
            }
        }
        if ((v->f6 == 0 && self->pos.y < 248.0f) || (d = func_003BE7F0(&self->pos, 0, 0, 0.5f), self->pos.z + 20.0f < d)
            || self->pos.z <= 22.0f) {
            self->state = 4;
            if (v->fC != -1) {
                u8 *e = sound_slots_base_us + (v->fC << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) func_0039FB08(v->fC);
            }
            v->fC = -1;
            self->f98 = self->f24->f10;
        }
        break;
    case 4:
        prev = self->pos;
        v->v.z -= v->f8;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->fF0 = func_00389380(self->fF0, v->f28);
        if (v->f6 == 1) self->fF8 = 2.3561945f;
        mode = self->pos.z <= 22.0f ? 0xB20 : 0;
        if (func_003883C8(&v->f2C) != 0
            && (func_003CE740(&prev, &self->pos, mode, self, 0) != 0
                || coll_sphere_push(&self->pos, mode, self, v->f24) != 0)) {
            f32 f;
            u8 *rr;
            vec_reflect(&v->v, &v->v, &collision_output_us[4]);
            v->v.x *= 0.899999976f;
            v->v.y *= 0.899999976f;
            a.v[0] = collision_output_us[2];
            func_003BF6A8(&a.v[0], 0.2f);
            *(u128_t *)&pos2 = 0;
            pos2.z = func_0037E250(0.05f, 0.5f) * 0.0166666675f;
            a.v[1] = pos2;
            f = func_0037E250(0.3f, 1.0f) * 210000.0f;
            rr = particle_spawn_flame(&a.v[0], &a.v[1], (func_0037E208(35, 60)), 0x128090A0,
                                   func_0037E1D8(2) == 0 ? -1 : 1, 0x10, 0, f, f, 0.0f, 0);
            if (rr != 0) {
                rr[2] = particle_type_textures_florana_us[23][0];
                rr[3] = 0x44;
            }
            func_0039FE80(0, 0, self);
        }
        if (v->f5 == 0) {
            if (self->pos.z < 21.0f) {
                rr = fx_ring_spawn_level(&self->pos, 9, v->f6 == 1 ? 2.5f : 2.0f, 1.1f);
                if (rr != 0) moby_set_colour(rr, 0x7F, 0x30, 0x1F);
                for (k = 0; k < 20; k++) {
                    f32 ang = func_0037E2A8();
                    f32 dd = func_0037E250(0.0f, 0.0500000045f);
                    u8 *r;
                    a.v[0].x = func_00388960(ang) * dd;
                    a.v[0].y = func_00388978(ang) * dd;
                    a.v[0].z = func_0037E250(0.0500000045f, 0.13333334f);
                    r = particle_spawn_falling_us(&self->pos, &a.v[0], func_0037E1D8(2), func_0037E208(90, 120));
                    if (r != 0) r[2] = particle_type_textures_florana_us[91][0];
                }
                v->f5 = 1;
            }
        }
        if (func_00388398(&v->t20) != 0 || self->pos.z < 17.0f || self->pos.x < 2.0f || self->pos.x > 1021.0f
            || self->pos.y < 2.0f || self->pos.y > 1021.0f || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        break;
    case 5:
        func_003BD360(self);
        break;
    }
}
/* localdecomp:end func_L02_0039F148 */
