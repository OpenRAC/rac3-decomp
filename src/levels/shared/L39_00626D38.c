#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 b1;
    u8 b2;
} S_00627EF8;

/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 D_L39_004997E0[];
extern void func_L39_00623FB8(void *);
extern void func_L39_006244E0(u8 *);

/* declared by functions of L39_00623FB8.c, which this file was cut from */
extern u8 D_L39_004997E0[];
extern void func_L39_00632328(void *, void *, void *, f32);

/* localdecomp:start func_L39_00626D38 */
#include "vu0.h"
typedef union Buf_00626D38 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00626D38;

typedef struct V4_00626D38 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00626D38;

typedef struct Sub_00626D38 {
    u8 pad0[0x39];
    u8 b39;
} Sub_00626D38;

typedef struct Moby_00626D38 {
    u8 pad0[0x10];
    V4_00626D38 pos;
    u8 pad20[0x14];
    u16 h34;
    u8 pad36[0x32];
    Sub_00626D38 *p68;
    u8 pad6C[0x28];
    s8 b94;
    u8 pad95[0x13];
    u8 bA8;
    u8 padA9;
    s16 hAA;
} Moby_00626D38;

typedef struct Rec_00626D38 {
    u8 pad0[0x10];
    V4_00626D38 pos;
    Moby_00626D38 *f20;
    s32 f24;
    u8 b28;
    u8 pad29[7];
    s32 f30;
    u8 pad34[4];
    Moby_00626D38 *f38;
    u8 pad3C[4];
} Rec_00626D38;

typedef struct Dmg_00626D38 {
    u8 pad0[0xE];
    u8 bE;
} Dmg_00626D38;

typedef struct Hit_00626D38 {
    u8 pad0[0x2C];
    f32 f2C;
} Hit_00626D38;

typedef struct Vt_00626D38 {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
    void (*f38)(void *, void *, s32, s32, s32);
} Vt_00626D38;

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;
extern s32 D_001D5A18_sda;
extern s32 D_001DA8E0_sda;
extern Rec_00626D38 D_L39_002639C0[];
extern void func_L39_00626D18(u8 *);
extern Hit_00626D38 *func_L01_00447490(void *, s32, s32);
extern s32 func_L39_00662678(void *, s32, s32);
extern void *func_L39_006625A8(void *, s32, s32, s32);
extern void func_L39_00662AA0(void *, void *, s32);
extern s32 func_L39_00626998(void *, void *, s32);
extern u8 *func_L39_0061D1D8(s32);
extern void func_L39_0063B5E0(void *, s32);
extern void func_L39_0063A0F0(void *);
extern void func_L39_00632180(void *, void *, s32, f32, f32, f32);
extern s32 func_L01_003F1F20(s32, s32);
extern void func_L39_0063A030(void *, s32, s32);
extern void func_L39_00626910(void *, void *, s32, f32, f32);
extern void func_L39_00632328(void *, void *, void *, f32);
extern void func_003C4A40(s32, void *);
struct Ret_00628428;
extern struct Ret_00628428 *func_00382348(void *);

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static __inline__ u32 DecU_00626D38(u8 *handle) {
    Buf_00626D38 buf;
    u32 key;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    buf.w[0] = key;
    buf.w[1] ^= key;
    return buf.w[1];
}

/* Reads a protected float from the pool. An unused handle reads as 0. */
static __inline__ f32 DecF_00626D38(u8 *handle) {
    Buf_00626D38 buf;
    u32 key;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0.0f;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    buf.w[0] = key;
    buf.w[1] ^= key;
    return buf.f[1];
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 Dec16_00626D38(u8 *handle) {
    Buf_00626D38 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static __inline__ void Prep_00626D38(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_slot;
    }
}

/* Writes a protected 16-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static __inline__ void Set16_00626D38(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00626D38 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_00626D38(handle);
    buf.h[2] = value;
    key = ((u32 *)D_L39_004997E0)[((u32)hash_handle * D_L39_0024B9C8) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    buf.w[0] = (u32)handle ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004997E0[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

/* Appends one byte to a network event's data. */
static __inline__ void PutByte_00626D38(void *event, u8 value) {
    func_L39_00662AA0(event, &value, 1);
}

/* Tests whether a protected float is above v. */
static __inline__ s32 GtF_00626D38(u8 *handle, f32 limit) {
    return DecF_00626D38(handle) > limit;
}

/* Tests whether a protected 16-bit value is above v. */
static __inline__ s32 Gt16_00626D38(u8 *handle, s16 limit) {
    return Dec16_00626D38(handle) > limit;
}

/* Tests whether a protected float equals v. */
static __inline__ s32 EqF_00626D38(u8 *handle, f32 value) {
    return DecF_00626D38(handle) == value;
}

/* Tests whether the hero belongs to this console (+0x1A14). */
static __inline__ s32 IsLocal_00626D38(u8 *hero) {
    return hero[0x1A14] != 0;
}

/* Handles the hit pending on the hero's moby: ignores it when he is dead or protected, otherwise
   damages him, changes his state and adds the knockback to his velocity. Returns 1 when the hit
   counts; with apply 0 it stops there without applying it. */
s32 func_L39_00626D38(u8 *hero, s32 apply) {
    Rec_00626D38 *hit;
    Moby_00626D38 *source_moby;
    s32 hit_flag_8;
    s32 extra_damage;
    Dmg_00626D38 *damage_record;
    s32 not_ours;
    s32 open;
    Moby_00626D38 *attacker;
    s32 team;

    /* State type 0x14 is the dead hero. */
    if ((DecU_00626D38(hero + 0x19E6) ^ 0x14) == 0) {
        return 0;
    }
    if ((DecU_00626D38(hero + 0x19E4) ^ 0x7A) == 0) {
        return 0;
    }
    if ((DecU_00626D38(hero + 0x19E4) ^ 0x31) == 0) {
        return 0;
    }
    if (D_001D5A18_sda != 0) {
        return 0;
    }
    if (Dec16_00626D38(hero + 0x311) == 0 && (u8)GtF_00626D38(hero + 0x2476, 0.0f) &&
        (DecU_00626D38(hero + 0x19E4) ^ 6) != 0 && (DecU_00626D38(hero + 0x19E4) ^ 0x16) != 0 &&
        (DecU_00626D38(hero + 0x19E4) ^ 0x8F) != 0 && (DecU_00626D38(hero + 0x19E4) ^ 0x8E) != 0) {
        func_L39_00626D18(hero);
    }

    hit = 0;
    source_moby = 0;
    if ((*(Moby_00626D38 **)(hero + 0x2524))->bA8 != 0xFF) {
        hit = &D_L39_002639C0[(*(Moby_00626D38 **)(hero + 0x2524))->bA8];
        source_moby = hit->f20;
    }
    if (hit != 0) {
        hit_flag_8 = hit->f24 >> 3;
        hit_flag_8 &= 1;
    } else {
        hit_flag_8 = 0;
    }
    extra_damage = 0;
    if (hit_flag_8 == 0) {
        if (source_moby == 0 || (source_moby->hAA != 0x1099 && (source_moby->hAA != 0x18AB || *(s32 *)(hero + 0x24D0) != 10))) {
            if ((DecU_00626D38(hero + 0x19E6) ^ 7) == 0 || Dec16_00626D38(hero + 0x311) != 0) {
                Hit_00626D38 *h = func_L01_00447490(*(void **)(hero + 0x2524), 1, 1);
                if (h != 0 && *(s32 *)(hero + 0x24D4) < (s32)h->f2C) {
                    extra_damage = *(s32 *)(hero + 0x24D4);
                }
                if (extra_damage == 0) {
                    return 0;
                }
            }
        }
    }
    if (hit_flag_8 == 0 && source_moby != 0 && source_moby->hAA == 0x18AB && *(s32 *)(hero + 0x24D0) == 10 &&
        Gt16_00626D38(hero + 0x311, 0x20)) {
        return 0;
    }

    damage_record = (Dmg_00626D38 *)func_00382348(*(void **)(hero + 0x2524));
    if (damage_record != 0 && (damage_record->bE == 2 || damage_record->bE == 4)) {
        if (IsLocal_00626D38(hero) &&
            (*(s32 *)(hero + 0x254C) == 0 ||
             (*(s32 *)(hero + 0x254C) == 5 && *(u8 **)(hero + 0x2528) != 0 &&
              *(s16 *)(*(u8 **)(hero + 0x2528) + 0x2FC) == 2))) {
            if (damage_record->bE == 2) {
                if (func_L39_00662678(hero, 5, 0) == 0) {
                    void *x = func_L39_006625A8(hero, 5, 0, 0);
                    if (*(u8 **)(hero + 0x2460) != 0) {
                        PutByte_00626D38(x, (*(u8 **)(hero + 0x2460))[0x2544]);
                    } else {
                        PutByte_00626D38(x, 0xFF);
                    }
                    if (hero[0x2464] != 0) {
                        PutByte_00626D38(x, 0x2D);
                    } else {
                        PutByte_00626D38(x, 0xF);
                    }
                    *(s32 *)(hero + 0x2460) = 0;
                }
            } else {
                if (func_L39_00662678(hero, 7, 0) == 0) {
                    void *x = func_L39_006625A8(hero, 7, 0, 0);
                    if (*(u8 **)(hero + 0x2460) != 0) {
                        PutByte_00626D38(x, (*(u8 **)(hero + 0x2460))[0x2544]);
                    } else {
                        PutByte_00626D38(x, 0xFF);
                    }
                    if (hero[0x2464] != 0) {
                        PutByte_00626D38(x, 0x2D);
                    } else {
                        PutByte_00626D38(x, 0xF);
                    }
                    *(s32 *)(hero + 0x2460) = 0;
                }
            }
        }
        damage_record->bE = 1;
        return 0;
    }

    if ((*(Moby_00626D38 **)(hero + 0x2524))->bA8 == 0xFF) {
        return 0;
    }
    if (hit->f38 != *(Moby_00626D38 **)(hero + 0x2524)) {
        return 0;
    }
    if ((hit->f24 & 9) == 0) {
        return 0;
    }
    if (D_001DA8E0_sda != 0 && func_L39_00626998(hero, source_moby, hit_flag_8) == 0 && hit_flag_8 == 0) {
        return 0;
    }
    attacker = hit->f20;
    not_ours = 1;
    *(Moby_00626D38 **)(hero + 0x245C) = attacker;
    if (IsLocal_00626D38(hero)) {
        not_ours = 0;
    } else if (*(s32 *)(hero + 0x24D0) == 3 && (hit->f24 & 0x1000000) == 0) {
        s32 isx = attacker != 0 && attacker->hAA == 0x1097 && attacker->p68 != 0 && attacker->p68->b39 != 0;
        if (!IsLocal_00626D38(hero) && isx) {
            not_ours = 0;
        }
    }
    *(s8 *)(hero + 0x2502) = -1;
    team = -1;
    if (*(s32 *)(hero + 0x24D0) == 4) {
        Moby_00626D38 *t = *(Moby_00626D38 **)(hero + 0x245C);
        if (t != 0 && t->hAA == 0x108C) {
            u8 *p;
            team = t->b94;
            p = func_L39_0061D1D8(*(s32 *)(hero + 0x24CC));
            if (p != 0 && (p[3] & 0xF) == 0 && p[0x1A14] != 0) {
                *(s8 *)(hero + 0x2502) = team;
            }
        }
    }
    if (hit_flag_8 == 0) {
        if (not_ours != 0) {
            return 0;
        }
        if (extra_damage != 0) {
            func_L39_0063B5E0(hero, extra_damage);
            return 0;
        }
    }
    open = *(s32 *)(hero + 0x24D0) == 3 && (hit->f24 & 0x1000000) == 0;
    if (apply == 0) {
        return 1;
    }
    {
        s32 no_knockback;
        s32 big;
        s32 stop;
        V4_00626D38 push;

        func_L39_0063A0F0(hero);
        no_knockback = 0;
        big = 0;
        stop = 0;
        if (hit->f30 & 1) {
            push = hit->pos;
            /* A magic w value marks a push that is to be scaled, not resized. */
            if (hit->pos.w == 5627.9248f) {
                big = 1;
            }
        } else if (hit->f20 != 0) {
            vec_sub_ba(&push, hero + 0xA0, &hit->f20->pos);
        } else {
            func_L39_00632180(hero, &push, 0, -1.0f, 0.0f, 0.0f);
        }
        if ((DecU_00626D38(hero + 0x19E4) ^ 0x37) == 0) {
            (*(Moby_00626D38 **)(hero + 0x2524))->h34 &= 0x7FFF;
        }
        if ((DecU_00626D38(hero + 0x19E4) ^ 0x8F) == 0 && !(hit->f24 & 8)) {
            Hit_00626D38 *h = func_L01_00447490(*(void **)(hero + 0x2524), 1, 0);
            if (h != 0) {
                func_L39_0063B5E0(hero, (s32)h->f2C);
                func_L01_003F1F20(0x12, *(s32 *)(hero + 0x2534));
            }
            if ((u8)EqF_00626D38(hero + 0x2476, 0.0f)) {
                (*(Vt_00626D38 **)(hero + 0x14))->f34(hero, 0x16, 1, 0, 1);
            }
            Set16_00626D38(hero + 0x311, 0x27);
            if (*(s16 *)(hero + 0x342) == 0) {
                *(s16 *)(hero + 0x342) = 15;
            }
            func_L39_0063A030(hero, 0x14, 0);
            return 0;
        }
        if (hit->f24 & 8) {
            (*(Vt_00626D38 **)(hero + 0x14))->f34(hero, 0x8E, 1, 0, 1);
            *(s16 *)(hero + 0x320) = 0xA7;
        } else {
            Hit_00626D38 *h = func_L01_00447490(*(void **)(hero + 0x2524), 1, 1);
            if (!((*(s32 *)(hero + 0x24D0) == 2 && (h == 0 || (s32)h->f2C < 2)) ||
                  (!IsLocal_00626D38(hero) && open != 0 && (DecU_00626D38(hero + 0x19E4) ^ 0x7D) == 0))) {
                (*(Vt_00626D38 **)(hero + 0x14))->f34(hero, 0x16, 1, 0, 1);
            } else {
                func_L39_0063B5E0(hero, (s32)h->f2C);
                no_knockback = 1;
                func_L01_003F1F20(0x12, *(s32 *)(hero + 0x2534));
                (*(Moby_00626D38 **)(hero + 0x2524))->bA8 = 0xFF;
            }
        }
        if ((DecU_00626D38(hero + 0x19E4) ^ 0x8E) == 0) {
            qzero(&push);
            stop = 1;
        } else {
            func_L39_00626910(hero, &push, big, hero[0x377] != 0 ? 0.0f : 0.066000007f, 0.034f);
            if (big != 0 && hit->b28 == 4) {
                func_L39_00632328(hero, &push, &push, 2.0f);
            }
        }
        if (no_knockback != 0) {
            qzero(&push);
        }
        {
            vu0_q push_reg;
            vu0_q velocity_reg;
            vu0_q velocity_reg_2;

            __asm__("lqc2 %0, %1" : "=j"(push_reg) : "m"(push));
            __asm__("lqc2 %0, %1" : "=j"(velocity_reg) : "m"(*(vu0_v4 *)(hero + 0x120)));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(velocity_reg) : "j"(velocity_reg), "j"(push_reg));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(hero + 0x120)) : "j"(velocity_reg));
            __asm__("lqc2 %0, %1" : "=j"(velocity_reg_2) : "m"(*(vu0_v4 *)(hero + 0x140)));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(velocity_reg_2) : "j"(velocity_reg_2), "j"(push_reg));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(hero + 0x140)) : "j"(velocity_reg_2));
        }
        if (hero[0x1A14] != 0 && open == 0) {
            (*(Vt_00626D38 **)(hero + 0x14))->f38(hero, &push, stop, team, no_knockback);
        }
        if (!IsLocal_00626D38(hero) && open != 0) {
            func_003C4A40(*(s32 *)(hero + 0x2524), hero + 0x2504);
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00626D38 */
