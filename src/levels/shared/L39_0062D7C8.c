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

/* localdecomp:start func_L39_0062D7C8 */
typedef struct VT_0062D7C8 {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} VT_0062D7C8;

typedef struct Aux_0062D7C8 {
    u8 pad0[0x1A0];
    u32 w1A0;
} Aux_0062D7C8;

typedef union Buf_0062D7C8 {
    u8 b[8];
    u32 w[2];
} Buf_0062D7C8;

typedef struct Self_0062D7C8 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ VT_0062D7C8 *vt;
    /* 0x018 */ u8 pad18[0x3E4 - 0x18];
    /* 0x3E4 */ s16 h3E4;
    /* 0x3E6 */ u8 pad3E6;
    /* 0x3E7 */ u8 b3E7;
    /* 0x3E8 */ u8 pad3E8[0x1310 - 0x3E8];
    /* 0x1310 */ s32 s1310;
    /* 0x1314 */ u8 pad1314[0x19E4 - 0x1314];
    /* 0x19E4 */ u8 b19E4;
    /* 0x19E5 */ u8 pad19E5[0x2468 - 0x19E5];
    /* 0x2468 */ f32 f2468;
    /* 0x246C */ u8 pad246C[0x2534 - 0x246C];
    /* 0x2534 */ Aux_0062D7C8 *p2534;
    /* 0x2538 */ u8 pad2538[0x2544 - 0x2538];
    /* 0x2544 */ s32 s2544;
} Self_0062D7C8;

typedef struct Glob_0062D7C8 {
    u8 pad0[0xA4];
    u8 bA4[4];
} Glob_0062D7C8;

extern Glob_0062D7C8 D_001A5810;
extern u8 D_L39_004997E0[];

extern s32 func_L01_004606E8(s32, s32, void *, void *);
extern s32 func_L01_00460778(s32, s32, s32, s32, void *);
extern s32 func_L01_004FF5D8(void *);
extern s32 func_L39_005C42E8(s32, s32);
extern s32 func_L39_006212E8(void *);
extern s32 func_L39_00629DE0(void *);

/* Starts a jump if the jump button was pressed within the last window ticks: a flip jump (state
   0xB) with R1, or when strafing and pushing sideways or back, otherwise the normal jump (state
   7). Returns 1 if the state changed; with flip_only set it never does the normal jump. */
s32 func_L39_0062D7C8(Self_0062D7C8 *hero, s32 press_frames, s32 flip_only) {
    s32 pressed_at;
    s32 flip_window;

    if (func_L01_004606E8(func_L39_005C42E8(0x40, hero->s2544), press_frames, &pressed_at, hero->p2534) == 0) {
        return 0;
    }
    flip_window = func_L01_004FF5D8(hero);
    if ((hero->p2534->w1A0 & func_L39_005C42E8(8, hero->s2544)) != 0 && flip_window > 0 &&
        (D_001A5810.bA4[hero->s2544] != 2 || hero->b3E7 != 3) &&
        func_L01_00460778(func_L39_005C42E8(0x40, hero->s2544), 0x1F000, press_frames + flip_window, flip_window,
                          hero->p2534) != 0) {
        hero->vt->fn34(hero, 0xB, 1, 0, 1);
        return 1;
    }
    if (hero->h3E4 != 0 ||
        (hero->s1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->p2534) != 0 &&
         func_L39_006212E8(hero) != 10)) {
        u8 *handle = &hero->b19E4;
        u32 value;
        s32 is_state_10;
        if (*handle == 0) {
            value = 0;
        } else {
            Buf_0062D7C8 buf;
            u32 a;
            u32 b;
            s32 slot;
            s32 rotation;
            s32 column;
            s32 i;
            u8 *out_byte;

            slot = *handle;
            rotation = ((u32)handle - slot) & 7;
            column = slot + 1;
            out_byte = buf.b;
            for (i = 0; i < 40; i += 5) {
                *out_byte++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)handle;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            value = b;
        }
        is_state_10 = value == 0x10;
        if (!is_state_10 && 0.9f < hero->f2468) {
            s32 direction = func_L39_00629DE0(hero);
            if (direction != 2 && !(D_001A5810.bA4[hero->s2544] == 2 && direction == 3)) {
                hero->vt->fn34(hero, 0xB, 1, 0, 1);
                return 1;
            }
        }
    }
    if (flip_only != 0) {
        return 0;
    }
    hero->vt->fn34(hero, 7, 1, 0, 1);
    return 1;
}
/* localdecomp:end func_L39_0062D7C8 */
