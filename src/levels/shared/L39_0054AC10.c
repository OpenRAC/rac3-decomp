#include "common.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} T_0054A250;
extern f32 *func_00382348(void *);
extern s32 func_L39_00648AE0(void *, s32);
extern u8 D_L39_004997E0[];
extern T_0054A250 D_L39_0049C890[];
extern s32 D_L39_003BDD20[][24];

/* localdecomp:start func_L39_0054AC10 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0054AC10;

typedef struct {
    s32 team;
    s32 w4;
    u8 pad8[0xC30];
    s32 wC38;
} I_0054AC10;

typedef struct {
    s32 w0;
    u8 pad4[0x9C];
    V4_0054AC10 pos;
    u8 padB0[0x3A0 - 0xB0];
    V4_0054AC10 v3A0;
    u8 pad3B0[0x1310 - 0x3B0];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 chk;
    u8 pad19E5[0x1A08 - 0x19E5];
    u8 b1A08;
    u8 pad1A09[0x1A14 - 0x1A09];
    u8 b1A14;
    u8 pad1A15[0x2524 - 0x1A15];
    u8 *w2524;
    u8 pad2528[0x2544 - 0x2528];
    s32 w2544;
    s32 w2548;
    u8 pad254C[0x2558 - 0x254C];
    I_0054AC10 *info;
} Pl_0054AC10;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    struct M_0054AC10 *w0C;
    struct M_0054AC10 *target;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    s16 h24;
    u8 b26;
    u8 b27;
    f32 f28;
    s32 slot;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
    s32 w50;
    s32 w54;
    u8 *owner;
    f32 f5C;
    f32 f60;
    s32 w64;
    s32 w68;
    u8 b6C;
    u8 b6D;
    u8 b6E;
    u8 b6F;
} P_0054AC10;

typedef struct M_0054AC10 {
    u8 pad0[0x10];
    V4_0054AC10 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x32];
    P_0054AC10 *vars;
    u8 pad6C[0x24];
    s32 w90;
    u8 pad94[0x24];
    struct M_0054AC10 *parent;
    u8 bBC;
    u8 padBD[3];
    V4_0054AC10 mat[3];
} M_0054AC10;

extern u8 *func_003C24B0(s32, s32);
extern u8 *func_L39_0061D7B0(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CE20(u128_t *, u128_t *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_L39_005FFB78(u8 *, f32 *, void *, f32, f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_L39_005B44C8(void);
extern void func_L39_005BC330(void *, void *, s32);
extern f32 func_0038CE68(void *, void *);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L39_005FFE78(void);
extern void func_L01_00399D78(u8 *a0, u8 *a1);
extern void func_003C7C38(void *);
extern void func_L01_0044BE50(void *p, short *a, short n);
extern s32 func_L39_005FF538(void *, void *, f32, f32, f32);
extern void func_0014AA48(u32 *, s32);

extern u32 D_L39_0024B078 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B078, 4");
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x58];
} T_0054AC10;
extern u8 D_L39_004997E0[];

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ T_0054AC10 *Entry_0054AC10(s32 weapon_id) {
    return &((T_0054AC10 *)D_L39_0049C890)[weapon_id];
}
extern s32 D_L39_002429BC;
__asm__(".extern D_L39_002429BC, 16");
extern Pl_0054AC10 *D_L39_0024CE20_0054AC10[2] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_0054AC10, 16");
extern V4_0054AC10 D_L39_0025F760;
extern u8 D_L39_003BE020[];
extern short D_L39_0024C040[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C040, 16");

/* Whether the hero's state is not 0x92 and the word at +4 of his player info is set; decides
   whether he takes part in rocket ids and lag compensation. */
static __inline__ s32 Check_0054AC10(Pl_0054AC10 *hero) {
    s16 result = 0;

    if (hero != 0) {
        u32 buf[2];
        u8 *b;
        u8 *p = &hero->chk;
        s32 x = 0;
        s32 i;
        long t;

        t = *p;
        if (t != 0) {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        if ((x ^ 0x92) != 0) {
            I_0054AC10 *q = hero->info;
            if (q != 0) {
                if (q->w4 != 0) {
                    result++;
                }
            }
        }
    }
    return (u8)result;
}

/* Whether the hero belongs to this console (+0x1A14). */
static __inline__ s32 Dead_0054AC10(Pl_0054AC10 *hero) {
    return hero->b1A14 != 0;
}

/* Copies a quadword. */
static __inline__ void vcopy_0054AC10(void *out, void *in) {
    *(vu0_q *)out = *(vu0_q *)in;
}

/* Line test with the collision of the mobys listed for the player index in team turned on. */
static __inline__ s32 Los_0054AC10(void *from, void *to, u8 *ignore, s32 team) {
    s32 hit;

    func_L39_005FFDF8(team);
    hit = func_003D3CB0(from, to, 0, ignore, 0);
    func_L39_005FFE78();
    return hit;
}

/* Spawns a homing rocket at pos aimed at target (or along the given direction), registers it
   under the owner's rocket id and returns it. Speed comes from the weapon table; it is reduced
   to compensate for a remote target's ping. */
M_0054AC10 *func_L39_0054AC10(M_0054AC10 *launcher, V4_0054AC10 *pos, M_0054AC10 *target, V4_0054AC10 aim_dir, Pl_0054AC10 *hero, s32 rocket_id, f32 target_height, f32 lock_strength) {
    M_0054AC10 *rocket;
    P_0054AC10 *vars;
    Pl_0054AC10 *target_hero;
    f32 speed;
    f32 turn_scale;
    T_0054AC10 *weapon_row;
    s32 trail_slot;
    u8 *r0;
    u8 *r1;
    V4_0054AC10 *p30;
    u8 *r2;

    if (hero == 0) {
        return 0;
    }
    rocket = (M_0054AC10 *)func_003C24B0(0x108C, 0x80);
    if (rocket != 0) {
    rocket->b30 = 0xFF;
    rocket->b31 = 1;
    rocket->state = 0;
    rocket->h32 = 0xFF;
    rocket->h34 |= 0x100;
    rocket->parent = launcher;
    vars = rocket->vars;
    if (D_L39_0024B078 >= 0xC1) {
        D_L39_0024B078 = 0;
    }
    trail_slot = D_L39_0024B078;
    vars->slot = trail_slot;
    D_L39_0024B078 = (s32)(trail_slot + 1) % 192;
    vars->owner = (u8 *)hero;
    rocket->w90 = hero->w0;
    if (func_L39_00648AE0((u8 *)hero, 4) != 0) {
        weapon_row = Entry_0054AC10(Entry_0054AC10(4)->b21);
    } else {
        weapon_row = Entry_0054AC10(4);
    }
    speed = weapon_row->f24 * 0.020000001f;
    vars->w68 = -1;
    vars->w64 = -1;
    if (hero->b1A14 != 0) {
        func_L39_0054AB58(rocket_id);
    }
    r0 = (u8 *)&rocket->mat[0];
    r1 = (u8 *)&rocket->mat[1];
    r2 = (u8 *)&rocket->mat[2];
    p30 = &vars->v30;
    turn_scale = lock_strength * lock_strength;
    if (target != 0) {
        u8 *r = func_L39_0061D7B0(target);

        target_hero = 0;
        if (r != 0 && (r[3] & 0xF) == 0) {
            target_hero = (Pl_0054AC10 *)r;
        }
        if (target_hero != 0) {
            if (Check_0054AC10(hero) && rocket_id != -1) {
                s32 team = hero->info->team;
                vars->w64 = rocket_id;
                vars->w68 = team;
                D_L39_003BDD20[team][rocket_id] = (s32)rocket;
            }
            if (target_hero->b1A14 == 0 && Check_0054AC10(target_hero)) {
                f32 d = func_0038CF00(&target_hero->pos, pos);

                if (d > 6.0f) {
                    u32 tmp = 0;
                    f32 r6;
                    f32 c;
                    f32 c2;
                    f32 lim;

                    func_0014AA48(&tmp, target_hero->info->team);
                    r6 = 6.0f / d;
                    tmp += (s32)((f32)(target_hero->info->wC38 * 4) * 20.0f);
                    c = r6 * 3.0f;
                    if (c > 3.0f) {
                        c = 3.0f;
                    }
                    c2 = ((f32)tmp * 50.0f / 1000.0f + c) / d;
                    if (c2 > 0.6f / speed) {
                        vars->b6F = 1;
                    }
                    lim = 0.65f / speed;
                    if (c2 > lim) {
                        c2 = lim;
                    }
                    speed = 1.0f / (1.0f / speed + c2);
                } else {
                    vars->b6F = 1;
                }
            } else if (Dead_0054AC10(target_hero)) {
                vars->b6D = 1;
            }
        }
    }
    rocket->pos = *pos;
    {
        V4_0054AC10 v10;
        V4_0054AC10 v20;
        V4_0054AC10 v30;

        if (target != 0) {
            func_0038CE20((u128_t *)&v20, (u128_t *)&target->mat[2], target_height);
            vec_add_ba(&v10, &target->pos, &v20);
        } else {
            qzero(&v10);
        }
        if (target != 0) {
            vec_sub_ab(&rocket->mat[0], &v10, &rocket->pos);
            func_0038CF68(r0, r0, 1.0f);
            func_0038CE90(r1, r0, hero->w2524 + 0xE0);
            func_0038CF68(r1, r1, 1.0f);
            func_0038CE90(r2, r1, r0);
        } else {
            rocket->mat[0] = aim_dir;
            if (hero->w1310 != 0 && hero->b1A08 == 0) {
                func_L39_005FFB78((u8 *)hero, (f32 *)(r0), pos, 1.0f, 75.0f, 0.52359879f);
            }
            func_0038CE90(r1, r0, &hero->v3A0);
            func_0038CF68(r1, r1, 1.0f);
            func_0038CE90(r2, r1, r0);
        }
    rocket->mat[0].w = rocket->mat[1].w = rocket->mat[2].w = 0.0f;
    vars->f60 = turn_scale;
    vars->w0C = launcher;
    vars->f1C = func_L39_005B4410(2.0f, 5.0f);
    if (target != 0) {
        vars->f1C = 0.0f;
    }
    vars->f20 = func_L39_005B4468(6.0f, 10.0f);
    vars->f18 = speed;
    vars->f28 = func_L39_005B44C8();
    vars->target = target;
    vars->b27 = 1;
    vars->b26 = 1;
    vars->f5C = 3.0f;
    if (hero->b1A14 != 0) {
        vars->f5C = 1.0f;
    }
    vcopy_0054AC10(&vars->v30, &rocket->mat[0]);
    qzero(&vars->v40);
    if (D_L39_002429BC != 0) {
        f32 k;

        func_L39_005BC330(&rocket->pos, &v20, 1);
        k = func_0038CE68(&v20, p30);
        func_0038CE20((u128_t *)&v30, (u128_t *)&v20, k);
        vec_sub_ab(&vars->v30, &vars->v30, &v30);
    }
    if (target != 0) {
        u8 *r = (u8 *)func_00382348(target);

        if (r != 0) {
            *(u16 *)(r + 0x1E) |= 0x80;
            if (r[0xB] != 0) {
                vars->b26 = 0;
            }
        }
    }
    vars->h24 = 95.0f / speed;
    if (target != 0) {
        func_0038CE20((u128_t *)&v20, (u128_t *)&target->mat[2], target_height);
        vec_add_ab(&v20, &target->pos, &v20);
        vars->x = v20.x;
        vars->y = v20.y;
        vars->z = v20.z;
        vars->f14 = target_height;
    }
    {
        Pl_0054AC10 *s;
        u8 *w;
        s32 k;

        v20 = launcher->pos;
        v20.z = pos->z;
        k = hero->w2544;
        s = D_L39_0024CE20_0054AC10[k];
        w = hero->w2524;
        k = -1;
        if (s != 0) {
            k = s->w2548;
        }
        if (Los_0054AC10(&v20, pos, w, k) != 0) {
            rocket->bBC = 1;
            rocket->pos = D_L39_0025F760;
        }
    }
    func_L01_00399D78((u8 *)rocket, D_L39_003BE020 + vars->slot * 64);
    func_003C7C38(rocket);
    func_L01_0044BE50(rocket, D_L39_0024C040, 0x1F);
    rocket->scale *= 2.5f;
    vars->w50 = func_L39_005FF538(rocket, 0, 1.0f, 1.0f, 1.0f);
    }
    }
    return rocket;
}
/* localdecomp:end func_L39_0054AC10 */

/* localdecomp:start func_L39_0054B4B8 */
extern u8 D_L39_004997E0[];
extern s32 D_L39_002429BC;
extern Pl_0054AC10 *D_L39_0024CE20_0054AC10[2] __attribute__((section(".sdata")));
extern V4_0054AC10 D_L39_0025F760;
extern u8 D_L39_003BE020[];
extern short D_L39_0024C040[] __attribute__((section(".sdata")));

/* ---- draft body ---- */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x30 - 0x22];
    f32 f30;
    u8 pad34[0x80 - 0x34];
} T_0054B4B8;

typedef struct {
    u8 pad0[0x18];
    struct M_0054AC10 *hit;
    s32 w1C;
    V4_0054AC10 v20;
    V4_0054AC10 v30;
    V4_0054AC10 v40;
} H_0054B4B8;

typedef struct {
    V4_0054AC10 dir;
    struct M_0054AC10 *m;
    s32 w14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
} D_0054B4B8;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x170 - 0xC];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} N_0054B4B8;

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ T_0054B4B8 *Entry_0054B4B8(s32 weapon_id) {
    return &((T_0054B4B8 *)D_L39_0049C890)[weapon_id];
}

extern Pl_0054AC10 *D_L39_0024CE20[] __attribute__((section(".sdata")));
/* The rocket's line test, with collision turned on for the mobys listed under the index at
   +0x2548 of player a's record. */
static __inline__ s32 Los_0054B4B8(void *from, void *to, s32 mask, void *ignore, s32 info, s32 player_index) {
    Pl_0054AC10 *b = D_L39_0024CE20[player_index];
    s32 hit;

    player_index = -1;
    if (b != 0) {
        player_index = b->w2548;
    }
    func_L39_005FFDF8(player_index);
    hit = func_003D3CB0(from, to, mask, ignore, info);
    func_L39_005FFE78();
    return hit;
}

extern H_0054B4B8 D_L39_0025F740;
extern Pl_0054AC10 *D_L39_0024CE20[];
extern N_0054B4B8 D_001A5CD0_0054B4B8;
extern s32 D_L39_002405B0;
__asm__(".extern D_L39_0024112C, 4");
extern s32 D_L39_0024112C;

extern f32 func_0038CEA8(void *);
extern void func_0038D850(void *, void *, void *);
extern f32 func_0038D0C8(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_0038CB00(void *);
extern void func_L19_003B1A70(s32, void *, s32);
extern void func_L01_00446978(void *, void *);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_00349998(void *, void *, void *, s32, f32);
extern void func_L39_0054C2B0(void *, void *, void *, s32);
extern void func_L39_0054C400(void *, void *, s32);
extern void func_L39_0054C7E8(void *, void *, void *, f32);
extern void func_L01_00399DE8(void *);
extern s32 func_L39_005BE900(void *, void *, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_004C8668(s32);
extern void func_L01_0044BEC8(void *, void *);
extern void func_L39_0054ABC0(void *);
extern void func_003C2880(void *);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* Loads a quadword vector into a VU0 register. */
static __inline__ vu0_q vq_load(void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)s));
    return q;
}
/* Stores qa plus the vector at b into out (x, y and z). */
static __inline__ void vq_add_qb(void *out, vu0_q qa, void *b) {
    vu0_q qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(qr));
}
/* Stores the vector at a minus qb into out (x, y and z). */
static __inline__ void vq_sub_aq(void *out, void *a, vu0_q qb) {
    vu0_q qa, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(qr));
}
/* Per-frame update of a homing rocket: steers towards the target with a limited turn rate,
   moves, leaves its trail, tests for hits and explodes. When the target is a local hero, this
   console reports the outcome to the others. */
void func_L39_0054B4B8(M_0054AC10 *rocket) {
    V4_0054AC10 old_pos;
    V4_0054AC10 up;
    V4_0054AC10 target_pos;
    V4_0054AC10 aim_point;
    V4_0054AC10 to_target;
    V4_0054AC10 v50;
    V4_0054AC10 v60;
    V4_0054AC10 v70;
    union {
        V4_0054AC10 v;
        u8 b[16];
    } u80;
    D_0054B4B8 damage_desc;
    union {
        V4_0054AC10 v;
        u8 b[16];
    } uC0;
    f32 dist;
    s32 can_hit;
    s32 proximity_hit;
    s32 remote_forced;
    P_0054AC10 *vars;
    M_0054AC10 *target;
    M_0054AC10 *ignore_moby;
    T_0054B4B8 *weapon_row;
    V4_0054AC10 *dirv;
    f32 turn_threshold;
    f32 max_climb;
    f32 max_turn_degrees;
    f32 lead_length;
    f32 dot;
    f32 steer_length;
    f32 range;
    s32 detail;
    s32 hit_target;
    s32 coll_mask;
    s32 i;
    /* hitpos: the 1 that m->bBC gets when the shot ends at a point (2: it hit an object). A local, not
     * the literal, for reload: it lives across calls (39) and is only ever set to 1, so local-alloc.c's
     * update_equiv_regs makes it REG_EQUIV to 1 and global.c leaves it without a register; reload1.c
     * then loads the 1 at each store. At the store in the b6E block v0 (&D_L39_0025F740.v20) and v1
     * (the v20 copy) are live, so find_reload_regs takes a0 (order_regs_for_reload, REG_ALLOC_ORDER):
     * a0 joins the spill registers, finish_spills offers it at every insn where it is free, and the
     * round robin of allocate_reload_reg over {v0, v1, a0, vf1, vf2} gives the other reloads retail's
     * registers (with the literal a0 is never a spill register: 13 rows). Precedent for a local
     * holding a stored constant: func_L01_004E9FB0
     * (src/levels/shared/L01_004E8EE0.c, `u8 v = 1; p->active = v; ... v = 0;`, for loop.c). */
    s32 hitpos = 1; /* FAKEMATCH: extra temporary holding the stored 1, so reload picks retail's spill registers */

    vars = rocket->vars;
    target = vars->target;
    old_pos = rocket->pos;
    func_L39_005BC330(&rocket->pos, &up, 1);
    can_hit = 1;
    if (target != 0) {
        f32 *hp = func_00382348(target);

        if (target->state == 0xFE || (target->state == 0xFD || (hp != 0 && hp[0] <= 0.0f))) {
            vars->target = 0;
            target = 0;
        } else {
            target_pos = target->pos;
            if (hp != 0) {
                func_0038CE20((u128_t *)&aim_point, (u128_t *)&target->mat[2], hp[4]);
                vec_add_ab(&target_pos, &target_pos, &aim_point);
            }
        }
    }
    proximity_hit = 0;
    remote_forced = 0;
    if (vars->w64 != -1 && vars->b6D == 0 && vars->b6F == 0 && vars->b6C != 2) {
        if (vars->b6C != 4) can_hit = 0;
    }
    if (target != 0 && ((D_L39_0024112C & 3) != 0 || (vars->b6C == 2 && vars->b6D == 0)) && vars->h24 < 0x128
        && (s8)target->state >= 0 && vars->b26 != 0) {
        vu0_q vE0;
        vu0_q vF0;

        aim_point.x = vars->x;
        aim_point.y = vars->y;
        aim_point.z = vars->z;
        aim_point.w = 0.0f;
        turn_threshold = 2.0f;
        max_climb = 0.0187199991f;
        max_turn_degrees = 15.0f;
        vec_sub_ba(&to_target, &target_pos, &aim_point);
        vec_add_ab(&v50, &target_pos, &to_target);
        lead_length = func_0038CEA8(&to_target);
        vF0 = vq_load(&v50);
        vE0 = vq_load(&rocket->pos);
        vq_add_qb(&v60, vF0, &vars->v40);
        vq_sub_aq(&v70, &v60, vE0);
        if (vars->w64 != -1 && vars->b6D == 0) {
            switch (vars->b6C) {
            case 2:
                turn_threshold = -7.0f;
                max_climb = 6.28318548f;
                max_turn_degrees = 360.0f;
                can_hit = 1;
                break;
            case 3:
                turn_threshold = 7.0f;
                break;
            case 4:
                can_hit = 1;
                turn_threshold = 7.0f;
                break;
            }
        }
        dot = func_0038CE68(&vars->v30, &v70);
        steer_length = func_0038CEA8(&v70);
        range = func_0038CF00(&target_pos, &rocket->pos);
        if (turn_threshold < dot && steer_length != 0.0f && lead_length != 0.0f) {
            f32 z = rocket->mat[0].z;
            f32 d;

            func_0038CE90(&u80.v, &v70, &vars->v30);
            func_0038CF68(&u80.v, &u80.v, 1.0f);
            d = func_0038CEA8(&vars->v30) * func_0038CEA8(&v70);
            if (d == 0.0f) {
                rocket->mat[0] = vars->v30;
            } else {
                f32 a = 1.57079637f - func_0038D0C8(dot / d);
                f32 lim = max_turn_degrees * 0.0174532924f;
                f32 h;

                if (lim < a) {
                    a = lim;
                } else if (a < -lim) {
                    a = -lim;
                }
                h = a * 0.5f * vars->f60;
                func_0038CE20((u128_t *)&u80.v, (u128_t *)&u80.v, func_0038D0B0(h));
                u80.v.w = func_0038D098(h);
                func_0038D850(&rocket->mat[0], &vars->v30, &u80.v);
            }
            {
                f32 dz = rocket->mat[0].z - z;

                if (max_climb < fabs_asm(dz)) {
                    rocket->mat[0].z = (0.0f < dz) ? z + max_climb : z - max_climb;
                }
            }
            func_0038CE90(&rocket->mat[1], &rocket->mat[0], &up);
            func_0038CF68(&rocket->mat[1], &rocket->mat[1], 1.0f);
            func_0038CE90(&rocket->mat[2], &rocket->mat[1], &rocket->mat[0]);
            vars->v30 = rocket->mat[0];
            if (range <= vars->f18 && can_hit != 0) {
                if (func_003D3CB0(&rocket->pos, &target_pos, 0x12, ((Pl_0054AC10 *)vars->owner)->w2524, 0) == 0) {
                    *(u128_t *)&D_L39_0025F740.v20 = *(u128_t *)&target_pos;
                    D_L39_0025F740.w1C = -1;
                    proximity_hit = 1;
                    D_L39_0025F740.hit = target;
                }
            }
        } else if (dot < 0.0f) {
            vars->b6E = 1;
            if (vars->w64 != 0 && vars->b6D != 0 && vars->b6C == 0) {
                u80.b[2] = vars->w68;
                u80.b[0] = vars->w64;
                u80.b[1] = 3;
                if (D_001A5CD0_0054B4B8.w170 == 0) {
                    func_0014AD08(D_001A5CD0_0054B4B8.b7D4 | 0x80, D_001A5CD0_0054B4B8.w4, -1, D_L39_002405B0, 3, u80.b);
                }
                vars->b6C = 3;
            }
        }
        func_L39_0054C7E8(rocket, &target_pos, &to_target, range);
    } else {
        func_L19_003B1A70(vars->w50, &vars->v30, 0);
        rocket->mat[0] = vars->v30;
        func_0038CE90(&rocket->mat[1], &rocket->mat[0], &up);
        func_0038CF68(&rocket->mat[1], &rocket->mat[1], 1.0f);
        func_0038CE90(&rocket->mat[2], &rocket->mat[1], &rocket->mat[0]);
    }
    if (target != 0) {
        vars->x = target_pos.x;
        vars->y = target_pos.y;
        vars->z = target_pos.z;
    }
    rocket->mat[0].w = rocket->mat[1].w = rocket->mat[2].w = 0.0f;
    func_0038CE20((u128_t *)&aim_point, (u128_t *)&rocket->mat[0], vars->f18);
    vec_add_ab(&rocket->pos, &rocket->pos, &aim_point);
    if (rocket->pos.x < 2.0f || 1021.0f < rocket->pos.x || rocket->pos.y < 2.0f || 1021.0f < rocket->pos.y
        || rocket->pos.z < 2.0f || 1021.0f < rocket->pos.z) {
        func_L01_0044BEC8(rocket, D_L39_0024C040);
        func_L01_004C8668(vars->w50);
        func_L39_0054ABC0(rocket);
        func_003C2880(rocket);
        return;
    }
    func_L01_00399D78((u8 *)rocket, (u8 *)&to_target);
    {
        V4_0054AC10 *trail = (V4_0054AC10 *)(D_L39_003BE020 + (vars->slot << 6));

        for (i = 3; i > 0; i--) {
            trail[i] = trail[i - 1];
        }
        trail[0] = to_target;
    }
    detail = 4;
    v50 = rocket->pos;
    v50.w = 1.0f;
    if (func_L39_005BE900(&v50, &dist, 96.0f) != -1) {
        if (dist < 1024.0f) {
            detail = 1;
        } else if (dist < 4096.0f) {
            detail = 2;
        } else {
            detail = 3;
        }
    }
    vars->b27++;
    if (detail < 4) {
        if (vars->b27 >= 4) {
            func_L01_00404A10(func_L01_00399DE8, rocket);
        }
        func_L39_0054C400(rocket, &old_pos, detail);
    }
    v60 = rocket->pos;
    func_0038CE20((u128_t *)&v70, (u128_t *)&up, -0.25f);
    vec_add_ba(&v70, &rocket->pos, &v70);
    if (func_003D3CB0(&v60, &v70, 2, 0, 0) != 0) {
        func_0038CE20((u128_t *)&v60, (u128_t *)&up, 0.25f);
        vec_add_ba(&rocket->pos, &D_L39_0025F740.v20, &v60);
    }
    damage_desc.m = rocket;
    hit_target = 0;
    damage_desc.w14 = 0x1030001;
    if (func_L39_00648AE0(vars->owner, 4) != 0) {
        weapon_row = Entry_0054B4B8(Entry_0054B4B8(4)->b21);
    } else {
        weapon_row = Entry_0054B4B8(4);
    }
    damage_desc.f1C = weapon_row->f30;
    damage_desc.w20 = 1;
    coll_mask = 0;
    damage_desc.dir = aim_point;
    func_0038CF68(&damage_desc.dir, &damage_desc.dir, 1.5f);
    damage_desc.dir.w = 5627.9248f;
    damage_desc.b18 = 3;
    damage_desc.b19 = 3;
    damage_desc.h1A = *(u16 *)((u8 *)rocket + 0xAA);
    damage_desc.w28 = vars->w54;
    ignore_moby = (M_0054AC10 *)((Pl_0054AC10 *)vars->owner)->w2524;
    if (can_hit == 0) {
        coll_mask = 2;
    } else if (vars->b6C == 3) {
        ignore_moby = target;
    }
    if (proximity_hit == 0) {
        s32 r;

        r = Los_0054B4B8(&old_pos, &rocket->pos, coll_mask, ignore_moby, (s32)&damage_desc, ((Pl_0054AC10 *)vars->owner)->w2544);
        if (r == 0) {
            goto checked;
        }
    }
    ignore_moby = 0;
    if (proximity_hit != 0 && target != 0) {
        hit_target = 1;
        func_L01_00446978(target, &damage_desc);
    }
    if (D_L39_0025F740.hit != 0) {
        if ((u8 *)D_L39_0025F740.hit != ((Pl_0054AC10 *)vars->owner)->w2524 && D_L39_0025F740.hit != vars->w0C) {
            rocket->bBC = 2;
            ignore_moby = rocket;
            rocket->pos = D_L39_0025F740.v20;
            if (D_L39_0025F740.hit == target) {
                hit_target = 1;
            }
        }
    } else if (D_L39_0025F740.w1C > 0) {
        rocket->bBC = hitpos;
        rocket->pos = D_L39_0025F740.v20;
    }
checked:
    if (rocket->bBC == 0 && vars->b6C == 1) {
        remote_forced = 1;
        rocket->bBC = 1;
        *(u128_t *)&D_L39_0025F740.v20 = *(u128_t *)&rocket->pos;
        D_L39_0025F740.hit = rocket;
        D_L39_0025F740.w1C = -1;
    }
    if (vars->b6E != 0 && vars->b6C == 2) {
        /* Dead store (hitpos is 1 already), for sched1: with a set of hitpos in this block sched1 keeps
         * retail's order here (the v20 copy loaded after the lo_sum of &D_L39_0025F740.v20), so
         * local-alloc gives v0/v1/a1/a0 as retail; reload deletes the set (reload1.c deletes the insns
         * that made the equivalence of a pseudo without a register). Without it: 23 rows (21 for the
         * best order of the four statements). Precedents: func_L01_0036B670, func_L05_0032A4D8. */
        rocket->bBC = hitpos = 1; /* FAKEMATCH: dead store to hitpos (already 1), keeps sched1's order in this block */
        *(u128_t *)&D_L39_0025F740.v20 = *(u128_t *)&target_pos;
        D_L39_0025F740.hit = target;
        D_L39_0025F740.w1C = -1;
    }
    if (rocket->bBC != 0) {
        s32 aim;

        if (vars->w64 != -1) {
            if (vars->b6D != 0) {
                u80.b[0] = vars->w64;
                u80.b[2] = vars->w68;
                u80.b[1] = hit_target ? 2 : 4;
                if (D_001A5CD0_0054B4B8.w170 == 0) {
                    func_0014AD08(D_001A5CD0_0054B4B8.b7D4 | 0xC0, D_001A5CD0_0054B4B8.w4, -1, D_L39_002405B0, 3, u80.b);
                }
            } else if (vars->w68 == D_001A5CD0_0054B4B8.w8) {
                u80.b[0] = vars->w64;
                u80.b[2] = vars->w68;
                u80.b[1] = 1;
                if (D_001A5CD0_0054B4B8.w170 == 0) {
                    func_0014AD08(D_001A5CD0_0054B4B8.b7D4 | 0x80, D_001A5CD0_0054B4B8.w4, -1, D_L39_002405B0, 3, u80.b);
                }
            }
        }
        func_L39_005F33E0(0, 0, rocket);
        func_L39_005BC330(&rocket->pos, &u80.v, 1);
        aim = 1;
        if (D_L39_0025F740.hit != 0 && D_L39_0025F740.w1C <= 0) {
            vec_sub_ba(&uC0.v, (u8 *)vars->owner + 0x23A0, &rocket->pos);
            func_0038CF68(&uC0.v, &uC0.v, 1.0f);
        } else {
            func_0038CF68(&uC0.v, &D_L39_0025F740.v40, 1.0f);
            if (0.1f <= fabs_asm(func_0038CE68(&uC0.v, &u80.v))) {
                aim = 0;
            }
        }
        {
            f32 h = 0.0f;

            if (aim != 0) {
                h = func_003C3D30(&rocket->pos, 0, 0, 0.5f);
            }
            func_L01_00349998(rocket, &rocket->pos, &uC0.v, detail, h);
        }
        func_L39_0054C2B0(rocket, &u80.v, ignore_moby, remote_forced);
        func_L01_0044BEC8(rocket, D_L39_0024C040);
        func_L01_004C8668(vars->w50);
        func_L39_0054ABC0(rocket);
        func_003C2880(rocket);
        return;
    }
    if (func_0038CB00(&vars->h24) == 0 && !(90.0f < func_0038CF38(&rocket->pos, &((Pl_0054AC10 *)vars->owner)->pos))) {
        return;
    }
    if (vars->w64 != -1 && vars->b6D != 0) {
        uC0.b[0] = vars->w64;
        uC0.b[2] = vars->w68;
        uC0.b[1] = 4;
        if (D_001A5CD0_0054B4B8.w170 == 0) {
            func_0014AD08(D_001A5CD0_0054B4B8.b7D4 | 0x80, D_001A5CD0_0054B4B8.w4, -1, D_L39_002405B0, 3, uC0.b);
        }
    }
    func_L01_0044BEC8(rocket, D_L39_0024C040);
    func_L01_004C8668(vars->w50);
    func_L39_0054ABC0(rocket);
    func_003C2880(rocket);
}
/* localdecomp:end func_L39_0054B4B8 */
