#include "common.h"

/* localdecomp:start func_L39_0054A250 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    s32 a[5];
} V20_0054A250;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x42 - 0x21];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    void *p68;
} O_0054A250;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
} P_0054A250;
typedef struct {
    u8 pad0[0x10];
    void *(*fn10)(void *);
} Vt_0054A250;
typedef struct {
    u8 pad0[0x14];
    Vt_0054A250 *vt;
} R_0054A250;
typedef struct {
    u8 pad0[0x1A4];
    s32 w1A4;
} Q_0054A250;
typedef struct {
    u8 pad0[0x2D8];
    s16 h2D8;
    u8 pad2DA[0x30C - 0x2DA];
    s32 w30C;
    u8 pad310[0x3B0 - 0x310];
    f32 v3B0[4];
    u8 pad3C0[0x3E0 - 0x3C0];
    P_0054A250 *p3E0;
    u8 pad3E4[0x460 - 0x3E4];
    s32 w460;
    u8 pad464[0x1310 - 0x464];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 b1A07;
    u8 pad1A08[0x1A14 - 0x1A08];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 b1A40[1];
    u8 pad1A41[0x24FE - 0x1A41];
    u8 b24FE;
    u8 pad24FF;
    u8 b2500;
    u8 pad2501[0x2524 - 0x2501];
    s32 w2524;
    u8 pad2528[0x2534 - 0x2528];
    Q_0054A250 *p2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 w2544;
} E_0054A250;
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s32 w34;
    u8 pad38[0x3C - 0x38];
    s32 w3C;
    E_0054A250 *p40;
    void *p44;
} M_0054A250;
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} T_0054A250;
typedef struct {
    u8 pad0[0x26];
    u8 b86;
    u8 pad27[0x2C - 0x27];
    u32 w8C;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    u8 padA8[0x50 - 0x48];
} W_0054A250;
typedef struct {
    u8 pad0[0x10];
    u128_t q10;
} Z_0054A250;
typedef struct {
    u8 pad0[0x10];
    u128_t q10;
    u8 pad20[0x100 - 0x20];
    u8 big[16];
} S_0054A250;
typedef struct {
    f32 pos[3];
    s32 w;
    s32 x;
} L_0054A250;

extern void func_003C2F58(void *, s32, void *);
extern void func_L01_00444F38(void *, s32, s32, s32, s32);
extern f32 *func_00382348(void *);
extern s32 func_L39_00647430(void *);
extern void *func_L39_005BAFA8(f32 *, f32 *, f32, f32, f32, s32 *, void **, s32, f32, f32, void **, s32, s32 *, s16, s16, s16);
extern void func_L39_005FE6A0(f32, f32, f32, f32, void *, void *, void *, void *, s32);
extern s32 func_L39_005FED60(void *, void *, void *, void *, void *, void *, s32, s32, s32, s32, f32);
extern void func_L39_0061C4D0(void *, void *);
extern void func_L39_00622288(void *);
extern s32 func_L39_006732D0(void *, s32, s32, void *);
extern R_0054A250 *func_L39_0061D1D8(s32);
extern void func_L39_00621D60(void *, s32);
extern s32 func_L01_003F2058(void *, void *);
extern void func_L39_0054CF30(void *, void *, void *, s32, s32, void *);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern s32 func_L39_00648AE0(void *, s32);
extern void func_L01_003F2278(s32, void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L39_0054A8E0(u8 *);

extern f32 D_L39_0024B010;
__asm__(".extern D_L39_0024B010, 4");
extern f32 D_L39_0024B014;
__asm__(".extern D_L39_0024B014, 4");
extern f32 D_L39_0024B018;
__asm__(".extern D_L39_0024B018, 4");
extern f32 D_L39_0024B01C;
__asm__(".extern D_L39_0024B01C, 4");
typedef union {
    u8 b[16];
    u32 w[4];
    f32 f[4];
} Buf_0054A250;

extern u8 D_L39_004997E0[];

/* Decodes the scrambled byte at field through the key table D_L39_004997E0, using scratch as
   scratch. */
static inline u32 Dec_0054A250(u8 *field, Buf_0054A250 *scratch) {
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*field == 0) {
        return 0;
    }
    n = *field;
    k = ((u32)field - n) & 7;
    m = n + 1;
    d = scratch->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = scratch->w[0] ^ (u32)field;
    b = scratch->w[1] ^ a;
    scratch->w[0] = a;
    scratch->w[1] = b;
    return b;
}

/* Whether the scrambled byte at field decodes to value. */
static inline s32 DecEq_0054A250(u8 *field, s32 value, Buf_0054A250 *scratch) {
    return Dec_0054A250(field, scratch) == value;
}

/* Whether the hero is in state 1 or 0x1D or has +0x24FE or +0x2500 set. */
static inline s32 Busy_0054A250(E_0054A250 *hero, Buf_0054A250 *scratch) {
    return DecEq_0054A250(&hero->b19E4, 1, scratch) || DecEq_0054A250(&hero->b19E4, 0x1D, scratch) ||
           hero->b24FE != 0 || hero->b2500 != 0;
}
extern V20_0054A250 D_L39_0024B020;
extern s32 D_L39_0024D528[8] __attribute__((section(".sdata")));
extern u8 D_L39_00470580[];
extern T_0054A250 D_L39_0049C890[];

/* Per-frame update of the held bomb launcher: finds a target, shows the throwing arc to the
   local player, throws a bomb when the shot event arrives and handles rumble and the reload
   timer. */
void func_L39_0054A250(O_0054A250 *launcher) {
    M_0054A250 *pvars = launcher->p68;
    E_0054A250 *hero = pvars->p40;
    f32 muzzle_pos[4];
    Buf_0054A250 throw_velocity;
    L_0054A250 target_point;
    W_0054A250 shot_data;
    S_0054A250 scratch;
    u8 hero_busy;
    s32 result;

    if (hero != 0) {
        if (hero->b1A14 != 0) {
            func_003C2F58(launcher, 0, muzzle_pos);
        }
    }
    if (launcher->b42 == launcher->b43 && (launcher->b60 & 2)) {
        func_L01_00444F38(launcher, 1, 0, 2, 0);
    }
    pvars->p44 = 0;
    if (hero != 0) {
        P_0054A250 *p = hero->p3E0;
        if (p != 0 && p->b20 != 254 && p->b20 != 253) {
            f32 *q = func_00382348(p);
            if (q != 0 && 0.0f < *q) {
                pvars->p44 = hero->p3E0;
            }
        }
        if (hero->b1A14 != 0) {
            hero_busy = Busy_0054A250(hero, &throw_velocity);
            if (hero_busy == 0 && hero->w1310 == 0 && pvars->p44 == 0) {
                *(V20_0054A250 *)&target_point = D_L39_0024B020;

                result = func_L39_00647430(hero);
                pvars->p44 = func_L39_005BAFA8((f32 *)muzzle_pos, (f32 *)&hero->v3B0, 0.3926991f, 0.7853982f, 11.1f, (s32 *)scratch.big, 0, 0, 0.0f, 0.0f, (void **)result, 0, (s32 *)&target_point, 1, hero->h2D8, 0);
            }
        }
    }
    if (hero != 0) {
        if (hero->b1A14 != 0) {
            func_L39_005FE6A0(D_L39_0024B014, D_L39_0024B010, D_L39_0024B01C * 0.020000001f, D_L39_0024B018 * 0.00040000002f, hero, (u8 *)pvars + 0x20, muzzle_pos, pvars->p44, 0);
            pvars->w34 = func_L39_005FED60(hero, muzzle_pos, (u8 *)pvars + 0x20, pvars, (u8 *)pvars + 0x10, launcher, 1, 0, 0, 0,
                                       D_L39_0024B018 * 0.00040000002f);
        }
    }
    switch (launcher->b20) {
    case 0:
        func_L39_0061C4D0(launcher, &pvars->p40);
        hero = pvars->p40;
        launcher->b20 = 1;
        pvars->w3C = -1;
    case 1:
        if (hero == 0) {
            return;
        }
        if (hero->w30C >= 18) {
            func_L39_00622288(hero);
        }
        result = func_L39_006732D0(hero->b1A40, 0, 1, &shot_data);
        if (result == 8) {
            if (hero->b1A14 == 0) {
                func_003C2F58(launcher, 0, muzzle_pos);
            }
            if (shot_data.b86 & 0x80) {
                throw_velocity.f[0] = shot_data.f9C;
                throw_velocity.f[1] = shot_data.fA0;
                throw_velocity.f[2] = shot_data.fA4;
                throw_velocity.f[3] = 0;
            } else {
                target_point.pos[0] = shot_data.f90;
                target_point.pos[1] = shot_data.f94;
                target_point.pos[2] = shot_data.f98;
                target_point.w = 0;
                if (shot_data.w8C != 0xFFFFFFFF) {
                    R_0054A250 *rr = func_L39_0061D1D8(shot_data.w8C);
                    Z_0054A250 *zz = rr ? rr->vt->fn10(rr) : 0;
                    if (zz != 0) {
                        *(u128_t *)&target_point = zz->q10;
                    }
                }
                scratch.q10 = *(u128_t *)&target_point;
                func_L39_005FE6A0(D_L39_0024B014, D_L39_0024B010, D_L39_0024B01C * 0.020000001f, D_L39_0024B018 * 0.00040000002f, hero, &throw_velocity, muzzle_pos, &scratch, 0);
            }
            D_L39_0024D528[hero->w2544] = 1;
            func_L39_00621D60(hero, -1);
            pvars->w3C = func_L01_003F2058(D_L39_00470580, hero->p2534);
            func_L01_00444F38(launcher, 2, 0, 2, 0);
            func_L39_0054CF30(launcher, muzzle_pos, &throw_velocity, 0, hero->w2524, hero);
            func_L39_005F33E0(0, 0, launcher);
            {
                T_0054A250 *t;
                if (func_L39_00648AE0(hero, 5)) {
                    u8 *d = (u8 *)D_L39_0049C890;
                    t = (T_0054A250 *)(d + (((s8 *)d)[0x2A1] << 7));
                } else {
                    u8 *d = (u8 *)D_L39_0049C890;
                    t = (T_0054A250 *)(d + 0x280);
                }
                pvars->f30 = 1.0f / t->f28;
            }
        } else if (result == 4) {
            if ((hero->p2534->w1A4 & hero->w460) != 0 || D_L39_0024D528[hero->w2544] == 1) {
                func_L39_005F33E0(1, 0, launcher);
                D_L39_0024D528[hero->w2544] = 0;
            }
        }
        if (result != 8 || hero->b1A07 == 0) {
            if (pvars->w3C >= 0) {
                func_L01_003F2278(pvars->w3C, hero->p2534);
                pvars->w3C = -1;
            }
        }
        launcher->b20 = 1;
        break;
    }
    if (hero->b1A14 != 0) {
        func_L01_00404A10(func_L39_0054A8E0, launcher);
    }
}
/* localdecomp:end func_L39_0054A250 */

/* localdecomp:start func_L39_0054A8E0 */
extern s32 D_L39_00241118;
extern void func_L39_005FE358(u8 *, u8 *, s32, s32, f32);

/* Draw callback of the bomb launcher: draws its throwing arc, only for the view of the hero that
   holds it. */
void func_L39_0054A8E0(u8 *launcher) {
    u8 *pvars;
    u8 *hero;

    if (launcher == 0) {
        return;
    }
    if (launcher[32] == 254) {
        return;
    }
    if (launcher[32] == 253) {
        return;
    }
    pvars = *(u8 **)(launcher + 104);
    if (pvars == 0) {
        return;
    }
    hero = *(u8 **)(pvars + 64);
    if (hero == 0) {
        return;
    }
    if (hero[9417] != D_L39_00241118) {
        return;
    }
    if (*(s32 *)(pvars + 52) == 0) {
        return;
    }
    func_L39_005FE358(pvars, pvars + 16, 0, 1, 1.0f);
}
/* localdecomp:end func_L39_0054A8E0 */

/* localdecomp:start func_L39_0054A960 */
typedef struct {
    float pos[3];
    char pad0C[52];
    struct { char pad[728]; short h; } *p64;
    int p68;
} Src0054A040;

typedef struct {
    char pad0[104];
    Src0054A040 *src;
} Obj0054A040;

typedef struct {
    char pad0[2];
    unsigned char flags;
    unsigned char type;
    char pad4[4];
    unsigned int w8;
    float a[3];
    float b[3];
} Msg0054A040;

extern int func_L39_0061D780(int);

/* Moby message handler: for message 8, fills in the bomb shot data: the throw velocity, the
   target's UID (or -1, with flag 0x80 set when the hero's u16 at +0x2D8 is non-zero) and the
   target point. */
void func_L39_0054A960(Obj0054A040 *launcher, Msg0054A040 *msg)
{
    Src0054A040 *pvars;
    float *out_velocity;
    float *velocity;

    if (msg->type != 8)
        return;
    pvars = launcher->src;
    out_velocity = msg->b;
    velocity = (float *)((char *)pvars + 32);
    out_velocity[0] = velocity[0];
    out_velocity[1] = velocity[1];
    out_velocity[2] = velocity[2];
    if (pvars->p68) {
        msg->w8 = func_L39_0061D780(pvars->p68);
    } else {
        if (pvars->p64 && pvars->p64->h) {
            msg->flags |= 0x80;
        }
        msg->w8 = 0xFFFFFFFF;
    }
    {
        float *out_point = msg->a;
        float *point = pvars->pos;
        out_point[0] = point[0];
        out_point[1] = point[1];
        out_point[2] = point[2];
    }
}
/* localdecomp:end func_L39_0054A960 */

/* localdecomp:start func_L39_0054AA20 */
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x128 - 0xC];
    s32 w128;
} S_1A5CD0_0054AA20;

extern S_1A5CD0_0054AA20 D_001A5CD0_0054AA20;
extern s32 D_L39_0024B038_0054AA20;
__asm__(".extern D_L39_0024B038_0054AA20, 4");
extern s32 D_L39_003BDD20[][24];

/* Returns a free rocket id (0 to 23) for the local player and reserves it for 2000 time units so
   it is not handed out twice before the rocket exists; -1 when none is free. */
s32 func_L39_0054AA20(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 24; i++) {
        if (D_L39_003BDD20[D_001A5CD0_0054AA20.w8][i] == 0) {
            for (j = 0; j < 8; j++) {
                if ((&D_L39_0024B038_0054AA20)[j * 2] == i && D_001A5CD0_0054AA20.w128 - 2000 < (&D_L39_0024B038_0054AA20)[j * 2 + 1]) {
                    break;
                }
                if ((&D_L39_0024B038_0054AA20)[j * 2] == i) {
                    (&D_L39_0024B038_0054AA20)[j * 2] = -1;
                }
            }
            if (j < 8) {
                continue;
            }
            for (j = 0; j < 8; j++) {
                if ((&D_L39_0024B038_0054AA20)[j * 2] == -1) {
                    (&D_L39_0024B038_0054AA20)[j * 2] = i;
                    (&D_L39_0024B038_0054AA20)[j * 2 + 1] = D_001A5CD0_0054AA20.w128;
                    break;
                }
            }
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0054AA20 */

/* localdecomp:start func_L39_0054AB58 */
typedef struct {
    u8 pad0[0x128];
    s32 w128;
} S_1A5CD0_0054AB58;
typedef struct {
    s32 id;
    s32 t;
} E_0054AB58;

extern S_1A5CD0_0054AB58 D_001A5CD0;
extern E_0054AB58 D_L39_0024B038;
__asm__(".extern D_L39_0024B038, 8");
extern s32 D_L39_0024B03C[] __attribute__((section(".sdata")));

/* Drops the reservation of rocket_id if it was made within the last 2000 time units. */
void func_L39_0054AB58(s32 rocket_id) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((&D_L39_0024B038)[i].id == rocket_id) {
            if (D_001A5CD0.w128 - 2000 < D_L39_0024B03C[i * 2]) {
                (&D_L39_0024B038)[i].id = -1;
                return;
            }
        }
    }
}
/* localdecomp:end func_L39_0054AB58 */

/* localdecomp:start func_L39_0054ABC0 */
typedef struct {
    u8 pad0[0x64];
    s32 w64;
    s32 w68;
} S_0054ABC0;
typedef struct {
    u8 pad0[0x68];
    S_0054ABC0 *p68;
    u8 pad6C[0x94 - 0x6C];
    u8 b94;
} O_0054ABC0;

extern s32 D_L39_003BDD20[][24];

/* Frees the rocket's slot in the per-player rocket table and stores its id in the moby's byte at
   +0x94. */
void func_L39_0054ABC0(O_0054ABC0 *rocket) {
    S_0054ABC0 *pvars = rocket->p68;

    if (pvars->w64 != -1) {
        rocket->b94 = pvars->w64;
        D_L39_003BDD20[pvars->w68][pvars->w64] = 0;
    }
}
/* localdecomp:end func_L39_0054ABC0 */
