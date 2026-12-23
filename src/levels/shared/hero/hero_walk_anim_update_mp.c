#include "common.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} S_0062F240;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} Obj62FA50;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} S_62FD10;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 D_L39_004997E0[];
extern s32 func_L01_004606E8(s32, s32, void *, void *);
extern s32 func_L39_006212E8(void *);

/* localdecomp:start func_L39_0062DA30 */
typedef union {
    u8 b[8];
    u32 w[2];
} Buf_0062DA30;

typedef struct {
    u8 pad0[0x10];
    u8 b10;
} Ent_0062DA30;

typedef struct {
    u8 pad0[0x48];
    Ent_0062DA30 *e[1];
} Arr_0062DA30;

typedef struct {
    u8 pad0[0x24];
    Arr_0062DA30 *p24;
    u8 pad28[0x41 - 0x28];
    u8 b41;
    u8 pad42;
    u8 b43;
} Obj_0062DA30;

typedef struct {
    u8 pad0[0x2F8];
    s32 w2F8;
    u8 pad2FC[0x3E4 - 0x2FC];
    s16 h3E4;
    u8 b3E6;
    u8 pad3E7;
    u8 pad3E8[0x610 - 0x3E8];
    f32 f610;
    u8 pad614[0xFB4 - 0x614];
    f32 fFB4;
    u8 padFB8[0x1310 - 0xFB8];
    s32 w1310;
    u8 pad1314[0x142E - 0x1314];
    u8 b142E;
    u8 pad142F[0x19E4 - 0x142F];
    u8 b19E4;
    u8 b19E5;
    u8 pad19E6[0x2524 - 0x19E6];
    Obj_0062DA30 *p2524;
    u8 pad2528[0x2534 - 0x2528];
    void *p2534;
} S_0062DA30;

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;
__asm__(".extern D_001DA8E8_sda, 8");
extern f32 D_001DA8E8_sda[][4] __attribute__((section(".sdata")));
extern f32 D_L39_00245FFC[][4] __attribute__((section(".sdata")));
extern s32 D_L39_002460D8[][2] __attribute__((section(".sdata")));

extern s32 func_L01_004606E8(s32, s32, void *, void *);
extern s32 func_L39_006212E8(void *);
extern void func_L39_0062B4A8(void *, s32, s32, s32, f32);

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static __inline__ s32 Dec_0062DA30(u8 *handle) {
    Buf_0062DA30 buf;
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
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = word;
    return word;
}

/* Tests whether a protected 32-bit value equals v. */
static __inline__ s32 DecEq_0062DA30(u8 *handle, s32 value) {
    return Dec_0062DA30(handle) == value;
}

/* Tests whether a protected 32-bit value is above v. */
static __inline__ s32 DecGt_0062DA30(u8 *handle, s32 limit) {
    return Dec_0062DA30(handle) > limit;
}

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static __inline__ void Prep_0062DA30(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_slot;
    }
}

/* Writes a protected 32-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static __inline__ void Set_0062DA30(u8 *handle, s32 value) {
    u8 *hash_handle = handle;
    Buf_0062DA30 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_0062DA30(handle);
    key = ((u32 *)D_L39_004997E0)[((u32)hash_handle * D_L39_0024B9C8) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = value ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

/* Updates the hero's walking animation: the backpedal sequence while strafing backwards,
   otherwise one of two gaits chosen by speed (keeping the stride's phase when switching), and
   sets the animation speed from his speed. */
void func_L39_0062DA30(S_0062DA30 *hero) {
    s32 too_slow;
    s32 old_gait;
    s32 phase_offset;
    s32 keyframe;
    u8 *gait_handle;

    if (hero->h3E4 != 0 ||
        (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->p2534) != 0 &&
         func_L39_006212E8(hero) != 10)) {
        if (!DecEq_0062DA30(&hero->b19E4, 16) && hero->b3E6 != 0) {
            if (hero->p2524->b43 != 0x14) {
                func_L39_0062B4A8(hero, 0x14, 0, 0, 9.0f);
            }
            hero->f610 = hero->fFB4 * 5.0f / 6.0f * 25.0f;
            if (hero->f610 < 0.7f) {
                hero->f610 = 0.7f;
            }
            if (hero->f610 > 2.2f) {
                hero->f610 = 2.2f;
            }
            return;
        }
    }
    if (hero->p2524->b43 == 0x14) {
        func_L39_0062B4A8(hero, Dec_0062DA30(gait_handle = &hero->b19E5) + 3, 0, 0, 6.0f);
    } else if (hero->w2F8 >= 4 && hero->b142E == 0) {
        too_slow = hero->fFB4 < D_001DA8E8_sda[Dec_0062DA30(&hero->b19E5)][0] * 0.020000001f;
        gait_handle = &hero->b19E5;
        if (too_slow || D_L39_00245FFC[Dec_0062DA30(&hero->b19E5)][0] * 0.020000001f < hero->fFB4) {
            if (hero->w2F8 >= 4 && hero->b142E == 0) {
                old_gait = Dec_0062DA30(&hero->b19E5);
                if (too_slow) {
                    while (hero->fFB4 < D_001DA8E8_sda[Dec_0062DA30(&hero->b19E5)][0] * 0.020000001f) {
                        Set_0062DA30(gait_handle, Dec_0062DA30(&hero->b19E5) - 1);
                    }
                } else {
                    while (D_L39_00245FFC[Dec_0062DA30(&hero->b19E5)][0] * 0.020000001f < hero->fFB4) {
                        Set_0062DA30(gait_handle, Dec_0062DA30(&hero->b19E5) + 1);
                    }
                }
                if (Dec_0062DA30(&hero->b19E5) < 0) {
                    Set_0062DA30(&hero->b19E5, 0);
                }
                if (DecGt_0062DA30(&hero->b19E5, 1)) {
                    Set_0062DA30(&hero->b19E5, 1);
                }
                if (old_gait != Dec_0062DA30(&hero->b19E5)) {
                    phase_offset = *(D_L39_002460D8[old_gait] + Dec_0062DA30(&hero->b19E5));
                    keyframe = hero->p2524->b41 * hero->p2524->p24->e[Dec_0062DA30(&hero->b19E5) + 3]->b10 /
                        hero->p2524->p24->e[old_gait + 3]->b10;
                    func_L39_0062B4A8(hero, Dec_0062DA30(&hero->b19E5) + 3,
                                      (keyframe + phase_offset) % hero->p2524->p24->e[Dec_0062DA30(&hero->b19E5) + 3]->b10, 0, 7.0f);
                }
            }
        }
    }
    switch (Dec_0062DA30(&hero->b19E5)) {
    case 0:
        hero->f610 = hero->fFB4 * 130.83333f;
        if (hero->f610 < 0.6f) {
            hero->f610 = 0.6f;
        }
        if (hero->f610 > 4.0f) {
            hero->f610 = 4.0f;
        }
        break;
    case 1:
        hero->f610 = hero->fFB4 * 10.833333f;
        if (hero->f610 < 0.6f) {
            hero->f610 = 0.6f;
        }
        if (hero->f610 > 2.2f) {
            hero->f610 = 2.2f;
        }
        break;
    }
}
/* localdecomp:end func_L39_0062DA30 */
