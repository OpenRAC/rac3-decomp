#include "common.h"

/* localdecomp:start func_L01_00304C48 */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 b0;
    u8 b1;
    u8 p2[0x6A];
    f32 f6C;
    f32 f70;
    u8 p74[0x7C];
} Row_00304C48;

typedef struct {
    u8 p0[0x18];
    u8 *w18;
    u8 p1C[4];
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
} Hit_00304C48;

typedef struct {
    u8 p0[0x25C0];
    u8 *x25C0;
    u8 p25C4[0x28C8 - 0x25C4];
    u8 shift;
} Game_00304C48;

typedef struct {
    u8 p0[0x44];
    s32 point_count;
    s32 newest_point;
    u8 p4C[4];
    f32 strength;
    u8 p54[0x14];
    s32 sound_cooldown;
} State_00304C48;

typedef struct {
    vu0_q v0;
    s32 w10;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
    f32 f24;
    s32 w28;
} Src_00304C48;

typedef struct {
    u8 p0[0x44];
    s32 w44;
} Xp_00304C48;

typedef struct {
    vu0_q pos;
    vu0_q vel;
    vu0_q q20;
    u8 p30[4];
    s32 w34;
    s32 w38;
    u8 p3C[4];
} Ent_00304C48;
extern Ent_00304C48 *D_L01_001DC5C4;
__asm__(".extern D_L01_001DC5C4, 4");
extern Hit_00304C48 D_L01_001EAA00;
extern u8 *D_L01_001EEA80[];
extern Row_00304C48 D_L01_002C5600[];
extern u8 D_001425C0[];
extern Game_00304C48 D_001A4BE0;
extern s32 D_00142660[];
extern Xp_00304C48 D_00142DE0;
extern s32 D_001D545C;
extern u8 D_001BBE90[];
extern u8 D_L01_001D60E0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60D8[] __attribute__((section(".sdata")));
extern u8 D_0014275B[];
extern f32 D_L01_001DAA34;
extern f32 D_L01_002F1600[];

extern s32 func_0013D3E0(void);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_00382348(void *);
extern s32 func_003C4B50(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004C8668(s32);
extern void func_L01_004C8688(s32, void *, void *);
extern void func_L01_004C7D40(void *, void *, f32);
extern void func_L01_004739D8(void *, void *, s32, f32, s32, s16, s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern void func_L01_00446760(void *, void *, s32, void *, f32);
extern void func_L01_00446978(void *, void *);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L01_00315900(void *, s32, void *);
extern void func_L01_003E31A8(void *);
extern void func_L01_003DE198(void);
extern s32 func_L01_004006C8(u8 *, s32, s32);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_00305970(void *, void *, void *);
extern void func_L01_00306628(s32, f32 *, void *, void *);

/* Returns n scaled by the current level's factor (D_L01_002F1600, or D_L01_001DAA34 in one case
   on level 7). */
static __inline__ s32 scale_00304C48(s32 amount) {
    return (f32)amount * ((D_001D545C == 7 && D_0014275B[0]) ? D_L01_001DAA34 : D_L01_002F1600[D_001D545C]);
}

/* Returns the current weapon-table row number of item w. */
static __inline__ s32 slot_00304C48(s32 item) {
    return D_001425C0[item];
}

/* Returns the weapon-table row for item w at its current level. */
static __inline__ Row_00304C48 *row_00304C48(s32 item) {
    return D_L01_002C5600 + slot_00304C48(item);
}

/* FAKEMATCH: the -pi/4 lower bound of v30.y read through an inline helper (permuter-found); it moves the
   constant's load in sched1 so that sw $a0,0xe8($sp) issues after the +pi/4 constant, as retail. */
static __inline__ f32 negq_00304C48(void) {
    return -0.7853982f;
}

/* Zeroes the x, y and z of a vector. */
static __inline__ void xyzero_00304C48(vu0_v4 *vector) {
    vector->x = 0;
    vector->y = 0;
    vector->z = 0;
}

/* Fills the damage record h for a Lava Gun hit with push d and damage dmg; from level 4 (V5) the
   hit carries different flags. */
static __inline__ void hitdesc_00304C48(void *info, void *self, void *push, f32 damage) {
    if (row_00304C48(0x11)->b1 >= 4) {
        func_L01_00446760(info, self, 0x11010000, push, damage);
    } else {
        func_L01_00446760(info, self, 0x1110000, push, damage);
    }
}

/* Moves the Lava Gun's stream points and stops those that meet the world, with a splash. A moby
   that is hit takes damage, as do those near it; from level 4 (V5) a killing hit on a suitable
   enemy freezes it instead, and credits the gun with experience for it. */
void func_L01_00304C48(u8 *self) {
    State_00304C48 *pvars;
    s32 idx;
    s32 i;
    Ent_00304C48 *point;
    vu0_v4 next_position;
    vu0_v4 surface_push;
    vu0_v4 splash_velocity;
    vu0_v4 angles;
    vu0_v4 rotation[4];
    u8 *hit_moby;
    u8 *damage_record;
    u8 *enemy;
    s32 hit_count;
    s32 k;
    s32 next_index;

    if (D_L01_001DC5C4 == 0) {
        return;
    }
    pvars = *(State_00304C48 **)(self + 0x68);
    idx = pvars->newest_point;
    for (i = 0; i < pvars->point_count; i++) {
        point = &D_L01_001DC5C4[idx];
        if (i != 0) {
            func_L01_004CAB30(point, point);
        }
        if (point->w38 >= 0) {
            func_L01_004C8688(point->w38, &point->vel, point);
        }
        vec_add_ab(&next_position, point, &point->vel);
        if (point->w34 == 0) {
            if (func_003D3CB0(point, &next_position, 0x10, self, 0) != 0) {
                point->pos = *(vu0_q *)&D_L01_001EAA00.v20;
                qzero(&point->vel);
                func_0038CF68(&surface_push, &D_L01_001EAA00.v40, 0.1f);
                vec_add_ba(point, point, &surface_push);
                point->w34 = 1;
                func_L01_004C8668(point->w38);
                point->w38 = -1;
                point->q20 = *(vu0_q *)&surface_push;
                func_0038CF68(&splash_velocity, &surface_push, 0.01f);
                angles.x = func_003824E0(-0.7853982f, 0.7853982f);
                angles.y = func_003824E0(negq_00304C48(), 0.7853982f); /* FAKEMATCH: see negq_00304C48 */
                angles.z = func_003824E0(-0.7853982f, 0.7853982f);
                func_0038D328(rotation, &angles);
                xyzero_00304C48(&rotation[3]);
                func_0038D028(&splash_velocity, &splash_velocity, rotation);
                if (row_00304C48(0x11)->b1 >= 4) {
                    if ((func_0013D3E0() & 1) != 0) {
                        func_L01_004739D8(point, &splash_velocity, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (func_00382498(0x14, 0x50) * 5 + 2) / 6, 0);
                    }
                } else {
                    func_L01_00466F50(point, &splash_velocity, 0, -1.0f, 0.0f);
                }
                qzero(&angles);
                hit_moby = D_L01_001EAA00.w18;
                if (hit_moby != 0 && hit_moby != D_001A4BE0.x25C0 && ((*(u16 *)(hit_moby + 0x34) & 0x1000) != 0 || (*(u8 **)(hit_moby + 0x24))[0x46] == 5)) {
                    damage_record = func_00382348(hit_moby);
                    if (damage_record != 0 && *(f32 *)damage_record <= row_00304C48(0x11)->f6C && row_00304C48(0x11)->b1 >= 4 && func_003C4B50(D_L01_001EAA00.w18) == 0) {
                        if (damage_record[0xE] == 3) {
                            Src_00304C48 hit;
                            func_L01_00446748(&hit, D_L01_001EAA00.w18, 0x10010000, row_00304C48(0x11)->f6C);
                            hit.b18 = 9;
                            func_L01_00446978(D_L01_001EAA00.w18, &hit);
                            next_index = idx - 1;
                        } else {
                            s32 bonus;
                            s32 bits;
                            s32 id;
                            s32 xp;
                            enemy = D_L01_001EAA00.w18;
                            func_L01_004AAC98(1, 0, self, 0xC59);
                            func_L01_00315900(enemy, 5, func_L01_003DE198);
                            func_L01_003E31A8(enemy);
                            bonus = (D_00142660[14] + 49) / 50;
                            id = *(u16 *)(enemy + 0xB2);
                            bits = D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)];
                            if (((id & 1) ? bits >> 4 : bits) & 8) {
                                xp = func_L01_004006C8(D_L01_001D60E0, *(u16 *)(enemy + 0xB6), *(s16 *)(enemy + 0xB2));
                            } else {
                                xp = func_L01_004006C8(D_L01_001D60D8, *(u16 *)(enemy + 0xB6), *(s16 *)(enemy + 0xB2));
                            }
                            xp <<= D_001A4BE0.shift;
                            if (func_L01_0041A4F0()) {
                                xp = scale_00304C48(xp);
                            }
                            D_00142DE0.w44 += xp + bonus;
                            next_index = idx - 1;
                        }
                    } else {
                        vu0_v4 dir;
                        Src_00304C48 hit;
                        vec_sub_ba(&dir, D_L01_001EAA00.w18 + 0x10, self + 0x10);
                        func_0038CF68(&dir, &dir, 1.0f);
                        func_0038CF68(&hit, &hit, 1.0f);
                        hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->f6C);
                        hit.v0 = *(vu0_q *)&dir;
                        ((f32 *)&hit.v0)[3] = 5627.925f;
                        hit.w20 = 1;
                        hit.b18 = 9;
                        hit.b19 = 1;
                        hit.h1A = *(u16 *)(D_L01_001EAA00.w18 + 0xAA);
                        func_L01_00446978(D_L01_001EAA00.w18, &hit);
                        if (pvars->sound_cooldown == 0) {
                            if (row_00304C48(0x11)->b1 >= 4) {
                                pvars->sound_cooldown = 7;
                                func_L01_004AAC98(1, 0, self, 0xC59);
                            } else {
                                pvars->sound_cooldown = 7;
                                func_L01_004AAC98(1, 0, self, 0x5C9);
                            }
                        }
                        hit_count = func_003D4D00(D_L01_001EAA00.w18 + 0x10, 0x10, self, 0, 1.5f);
                        if (pvars->sound_cooldown == 0) {
                            if (row_00304C48(0x11)->b1 >= 4) {
                                pvars->sound_cooldown = 7;
                                func_L01_004AAC98(1, 0, self, 0xC59);
                            } else {
                                pvars->sound_cooldown = 7;
                                func_L01_004AAC98(1, 0, self, 0x5C9);
                            }
                        }
                        next_index = idx - 1;
                        for (k = 0; k < hit_count; k++) {
                            if (D_L01_001EEA80[k] != D_001A4BE0.x25C0) {
                                vec_sub_ab(&dir, D_L01_001EEA80[k] + 0x10, self + 0x10);
                                func_0038CF68(&dir, &dir, 1.0f);
                                func_0038CF68(&hit, &hit, 1.0f);
                                hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->f70);
                                hit.v0 = *(vu0_q *)&dir;
                                ((f32 *)&hit.v0)[3] = 5627.925f;
                                hit.w20 = 1;
                                hit.b18 = 9;
                                hit.b19 = 1;
                                hit.h1A = *(u16 *)(D_L01_001EEA80[k] + 0xAA);
                                func_L01_00446978(D_L01_001EEA80[k], &hit);
                                if (pvars->sound_cooldown == 0) {
                                    if (row_00304C48(0x11)->b1 >= 4) {
                                        pvars->sound_cooldown = 7;
                                        func_L01_004AAC98(1, 0, self, 0xC59);
                                    } else {
                                        pvars->sound_cooldown = 7;
                                        func_L01_004AAC98(1, 0, self, 0x5C9);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    next_index = idx - 1;
                    if (func_0013D3E0() % 11 == 0) {
                        func_L01_00306628((s32)self, &D_L01_001EAA00.v20.x, &surface_push, &angles);
                    }
                }
            } else {
                func_L01_004C7D40(point, &point->vel, 0.006f);
                next_index = idx - 1;
            }
        } else {
            next_index = idx - 1;
        }
        vec_add_ab(point, point, &point->vel);
        idx = next_index;
        if (next_index < 0) idx = 0x22;
        if (func_0013D3E0() % 7 == 0) {
            func_0038CF68(&surface_push, &point->vel, 0.05f);
            func_L01_00305970(self, point, &point->vel);
        }
        if (func_0013D3E0() % 22 == 0) {
            func_0038CF68(&surface_push, &point->vel, 0.05f);
            if (row_00304C48(0x11)->b1 >= 4) {
                if ((func_0013D3E0() & 1) != 0) {
                    func_L01_004739D8(point, &surface_push, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (func_00382498(0x14, 0x50) * 5 + 2) / 6, 0);
                }
            } else {
                func_L01_00466F50(point, &surface_push, 0, -1.0f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_00304C48 */
