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

/* localdecomp:start func_L39_00624658 */
#include "vu0.h"

typedef union Buf_00624658 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    s16 s[4];
    f32 f[2];
} Buf_00624658;

typedef int Q_00624658 __attribute__((mode(TI)));

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;

extern void func_L39_0062FE58(u8 *);
extern s32 func_0038CB00(void *);
extern s32 func_L01_0040E050(void *);
extern s32 func_0038CAD0(void *);
extern void func_L39_00634F38(u8 *);
extern u8 *func_L39_0061D7B0(void *);
extern void func_003C5060(void *, void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648960(void *, s32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L39_006212E8(void *);
extern f32 func_L39_00632678(u8 *, f32 *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_L39_00629958(u8 *);
extern void func_L39_00632180(u8 *, f32 *, s32, f32, f32, f32);
extern void func_L39_00628038(void *, s32);

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static inline void Prep_00624658(u8 *handle) {
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        s32 old_slot = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_slot;
    }
}

/* Writes a protected 16-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static inline void Set16_00624658(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00624658 buf;
    u32 key = 0;
    s32 rotation = 0;
    s32 column = 0;
    s32 i;
    u8 *in = 0;

    Prep_00624658(handle);
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    key = ((u32 *)D_L39_004997E0)[((u32)hash_handle * D_L39_0024B9C8) % 510];
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004997E0[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static inline u16 Dec16_00624658(u8 *handle) {
    Buf_00624658 buf;
    u32 key = 0;
    u32 word = 0;
    s32 slot = 0;
    s32 rotation = 0;
    s32 column = 0;
    s32 i;
    u8 *out = 0;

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

/* Reads a protected byte from the pool. An unused handle reads as 0. */
static inline u8 DecB_00624658(u8 *handle) {
    Buf_00624658 buf;
    u32 key = 0;
    u32 word = 0;
    s32 slot = 0;
    s32 rotation = 0;
    s32 column = 0;
    s32 i;
    u8 *out = 0;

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
    return buf.b[4];
}

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static inline u32 Dec32_00624658(u8 *handle) {
    Buf_00624658 buf;
    u32 key = 0;
    s32 slot = 0;
    s32 rotation = 0;
    s32 column = 0;
    s32 i;
    u8 *out = 0;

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

/* Reads a protected 16-bit value as signed. */
static inline s32 Get16_00624658(u8 *handle) {
    return (s16)Dec16_00624658(handle);
}

/* Subtracts amount from a protected 16-bit value. */
static inline void Sub16_00624658(u8 *handle, s32 amount) {
    s32 value = Get16_00624658(handle) - amount;
    Set16_00624658(handle, value);
}


/* Per-tick upkeep of a multiplayer hero: advances his counters and timers, hurts him when a fast
   class 0x107C moby (probably a vehicle) runs into him, counts how long a falling hero has
   barely moved, and kills him below height 1. */
void func_L39_00624658(void *hero_arg) {
    u8 *hero = hero_arg;

    /* Runs the reset routine while the protected flag at +0x1A18 is clear. */
    if (DecB_00624658(hero + 0x1A18) == 0) {
        func_L39_0062FE58(hero);
    }
    (*(s32 *)(hero + 0x2F0))++;
    (*(s32 *)(hero + 0x2F4))++;
    (*(s32 *)(hero + 0x2F8))++;
    (*(s32 *)(hero + 0x2FC))++;
    (*(u16 *)(hero + 0x31E))++;
    func_0038CB00(hero + 0x320);
    if (Get16_00624658(hero + 0x311) > 0) {
        Sub16_00624658(hero + 0x311, 1);
    } else {
        Set16_00624658(hero + 0x311, 0);
    }
    func_0038CB00(hero + 0x30A);
    if (Get16_00624658(hero + 0x31B) > 0) {
        Sub16_00624658(hero + 0x31B, 1);
    } else {
        Set16_00624658(hero + 0x31B, 0);
    }
    func_0038CB00(hero + 0x308);
    func_0038CB00(hero + 0x332);
    if (Get16_00624658(hero + 0x313) > 0) {
        Sub16_00624658(hero + 0x313, 1);
    } else {
        Set16_00624658(hero + 0x313, 0);
    }
    func_L01_0040E050(hero + 0x328);
    func_0038CB00(hero + 0x32C);
    func_0038CB00(hero + 0x334);
    if (Get16_00624658(hero + 0x316) > 0) {
        Sub16_00624658(hero + 0x316, 1);
    } else {
        Set16_00624658(hero + 0x316, 0);
    }
    func_0038CB00(hero + 0x336);
    if (Get16_00624658(hero + 0x318) > 0) {
        Sub16_00624658(hero + 0x318, 1);
    } else {
        Set16_00624658(hero + 0x318, 0);
    }
    if (Get16_00624658(hero + 0x314) > 0) {
        Sub16_00624658(hero + 0x314, 1);
    } else {
        Set16_00624658(hero + 0x314, 0);
    }
    func_0038CB00(hero + 0x32E);
    func_0038CB00(hero + 0x33E);
    func_0038CB00(hero + 0x340);
    func_0038CB00(hero + 0x342);
    if (Get16_00624658(hero + 0x31A) > 0) {
        Sub16_00624658(hero + 0x31A, 1);
    } else {
        Set16_00624658(hero + 0x31A, 0);
    }
    if (Get16_00624658(hero + 0x312) > 0) {
        Sub16_00624658(hero + 0x312, 1);
    } else {
        Set16_00624658(hero + 0x312, 0);
    }
    func_0038CB00(hero + 0x348);
    func_0038CB00(hero + 0x34A);
    func_0038CAD0(hero + 0x35C);
    func_0038CAD0(hero + 0x360);
    if ((Dec32_00624658(hero + 0x19E6) ^ 0x14) != 0 && (Dec32_00624658(hero + 0x19E4) ^ 0x7A) != 0) {
        (*(s32 *)(hero + 0x350))++;
    } else {
        *(s32 *)(hero + 0x350) = 0;
    }
    func_L39_00634F38(hero);
    if (hero[0x1A07] != 0) {
        (*(s32 *)(hero + 0x30C))++;
    } else {
        *(s32 *)(hero + 0x30C) = 0;
    }
    {
        u8 *ground_moby = *(u8 **)(hero + 0x1FC);
        if (ground_moby != 0 && *(s16 *)(ground_moby + 0xAA) == 0x107C &&
            (*(s32 *)(hero + 0x360) == 0 || *(u8 **)(hero + 0x2578) != ground_moby)) {
            u8 *ground_guber = func_L39_0061D7B0(ground_moby);
            f32 ground_speed = fabs_asm(*(f32 *)(ground_guber + 0x310));
            if (0.100000009f < ground_speed) {
                f32 v[4] __attribute__((aligned(16)));
                void *attacker;
                f32 strength;
                vec_sub_ba(v, hero + 0xA0, ground_moby + 0x10);
                func_003C5060(ground_moby, v, v, 0);
                *(s32 *)&v[0] = 0;
                strength = (v[1] < v[0]) ? -1.0f : 1.0f;
                v[1] = strength;
                v[2] = v[0];
                func_0038D000(v, v, ground_moby + 0xC0);
                func_0038CF68(v, v, 0.200000018f);
                v[2] = 0.0800000057f;
                attacker = 0;
                if (*(u8 **)(ground_guber + 0x2D8) != 0) {
                    attacker = *(void **)(*(u8 **)(ground_guber + 0x2D8) + 0x2524);
                }
                if (*(s32 *)(hero + 0x2D0) >= 9 &&
                    (*(u8 **)(hero + 0x2CC) == 0 || *(s16 *)(*(u8 **)(hero + 0x2CC) + 0xAA) != 0x107C) &&
                    0.340000033f < *(f32 *)(ground_guber + 0x310)) {
                    Set16_00624658(hero + 0x313, 1000);
                    func_L01_00446A70(*(void **)(hero + 0x2524), attacker, 8, hero + 0x1D0, v, 20.0f);
                } else {
                    strength = ground_speed / 0.340000033f;
                    if (1.0f < strength) {
                        strength = 1.0f;
                    }
                    func_L01_00446A70(*(void **)(hero + 0x2524), attacker, 1, hero + 0x1D0, v, strength * 4.0f + 2.0f);
                }
            }
        }
    }
    if (hero[0x1A06] == 1 && func_L39_00648840(hero, 0xB) == 0) {
        func_L39_00648960(hero, 0xB);
    }
    if (hero[0x1A06] != 0 && Dec32_00624658(hero + 0x19E6) == 0 && *(s32 *)(hero + 0x2D0) != 0 &&
        *(f32 *)(hero + 0x1A0) < 0.002f && *(f32 *)(hero + 0x1B4) < 0.002f) {
        *(Q_00624658 *)(hero + 0xA0) = *(Q_00624658 *)(hero + 0x100);
    }
    if ((*(s16 *)(hero + 0x3E4) != 0 ||
         (*(s32 *)(hero + 0x1310) == 1 && func_L01_004606E8(0x28, 2, 0, *(s32 *)(hero + 0x2534)) != 0 &&
          func_L39_006212E8(hero) != 10)) &&
        (Dec32_00624658(hero + 0x19E4) ^ 0x10) != 0) {
        *(s32 *)(hero + 0x324) = 0;
    } else {
        (*(s32 *)(hero + 0x324))++;
    }
    if (*(s16 *)(hero + 0x2DE) != 0 && func_L39_00632678(hero, (f32 *)(hero + 0x120)) < 0.0f) {
        if (*(s32 *)(hero + 0x234C) == 0x20) {
            f32 total_move[4] __attribute__((aligned(16)));
            s32 i;
            s32 n = 8;
            qzero(total_move);

            for (i = 0; i < n; i++) {
                f32 d[4] __attribute__((aligned(16)));
                s32 newer = (*(s32 *)(hero + 0x2348) - i + 31) % 32;
                s32 older = (*(s32 *)(hero + 0x2348) - i + 30) % 32;
                vec_sub_ab(d, hero + 0x1DC0 + newer * 16, hero + 0x1DC0 + older * 16);
                vec_add_ab(total_move, total_move, d);
            }
            func_0038CE20(total_move, total_move, 1.0f / n);
            if (func_0038CEA8(total_move) < 0.0200000014f) {
                (*(u16 *)(hero + 0x330))++;
            } else {
                *(u16 *)(hero + 0x330) = 0;
            }
        }
    } else {
        *(u16 *)(hero + 0x330) = 0;
    }
    func_L39_00629958(hero);
    func_L39_00632180(hero, (f32 *)(hero + 0xE0), 1, 0.0f, 0.0f, 0.7f);
    if (*(f32 *)(hero + 0xA8) < 1.0f) {
        (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(hero + 0x14) + 0x34))(hero, 0x76, 1, 0, 1);
        func_L39_00628038(hero, 0);
    }
}
/* localdecomp:end func_L39_00624658 */
