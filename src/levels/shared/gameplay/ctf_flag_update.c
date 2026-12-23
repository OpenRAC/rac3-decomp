#include "common.h"

/* localdecomp:start func_L40_00430928 */
typedef int u128_00430928 __attribute__((mode(TI)));
typedef union Buf_00430928 {
    u8 b[8];
    u32 w[2];
} Buf_00430928;
typedef struct V_00430928 {
    f32 x, y, z, w;
} V_00430928 __attribute__((aligned(16)));

typedef struct P_00430928 {
    u8 pad0[0x2D8];
    struct G_00430928 *p2D8;
} P_00430928;

typedef struct G_00430928 {
    u8 pad0[0x19E4];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1A14 - 0x19E7];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 pad24CA[0x251C - 0x24CA];
    void *p251C;
    u8 pad2520[0x2528 - 0x2520];
    P_00430928 *p2528;
    u8 pad252C[0x2530 - 0x252C];
    u8 *p2530;
} G_00430928;

typedef struct Q_00430928 {
    u128_00430928 q0;
    s32 w10;
    s16 h14;
    s16 h16;
    s32 w18;
    u8 pad1C[0x20 - 0x1C];
    u128_00430928 q20;
} Q_00430928;

typedef struct O_00430928 {
    u8 pad0[0x10];
    u128_00430928 q10;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 pad31[0x34 - 0x31];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    Q_00430928 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
    u8 padAC[0xC0 - 0xAC];
    u8 bC0[0x30];
    u128_00430928 qF0;
} O_00430928;

typedef struct R_00430928 {
    u8 pad0[0x28];
    s32 w28;
} R_00430928;

typedef struct W_00430928 {
    u8 pad0[0x180];
    s32 w180;
    u8 pad184[0x196 - 0x184];
    s8 b196;
} W_00430928;

__asm__(".extern D_L40_00241640, 16");
extern W_00430928 *D_L40_00241640;
extern G_00430928 *D_L40_00249330[] __attribute__((section(".sdata")));
extern u8 D_L40_003BFE20[];
__asm__(".extern D_L40_00248500, 16");
extern u8 *D_L40_00248500;
__asm__(".extern D_L40_0024845C, 16");
extern u8 *D_L40_0024845C;
extern s32 *D_L40_00357470 __attribute__((section(".data")));
__asm__(".extern D_L40_002479D0, 4");
extern f32 D_L40_002479D0;
extern void func_003C2880(void *);
extern s32 func_L39_0066C828(void *, s32, s32);
extern void func_0038D308(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L40_00430170(s32);
extern void func_L40_00430198(u8 *);
extern s32 func_L40_004300D8(s32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L40_004305B0(void *);
extern void func_L40_00430100(s32, s32, u8);
extern s32 func_00381FF0(s32);
extern void func_L01_00436660(s32, s32, s32);

/* the 5-step byte decode of an obfuscated u32, as in matched func_L39_00524E00 */
static __inline__ u32 dec_00430928(u8 *scrambled) {
    Buf_00430928 buf;
    u32 low_word;
    u32 high_word;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
    }
    low_word = buf.w[0] ^ (u32)scrambled;
    high_word = buf.w[1] ^ low_word;
    buf.w[0] = low_word;
    buf.w[1] = high_word;
    return high_word;
}

/* ctf_flag_update: Moby update of a Capture the Flag flag (class 0x1C2F is team 1's, else team 0's; only when the game mode word D_L40_00241640 +0x180 is 1, otherwise it removes itself). State 0 makes it a guber, stores its home position and facing and sets its team (+0x14);
 * state 1 is dropped on the ground (clears the carrier pointers); state 2 is carried: it follows the carrier (w10 = player slot), returns the flag when the carrier died, left or lost it, and when the carrier reaches its own base (D_L40_002479D0 radius) with its own flag home it scores
 * (func_L40_00430100), otherwise shows the hint text 0x1709.
 * The static decoders read values the game keeps scrambled in the player struct (+0x19E4, +0x19E6, +0x2476, +0x2554).
 * @param o the flag moby.
 */
void func_L40_00430928(O_00430928 *flag) {
    s32 game_mode = D_L40_00241640->w180;
    Q_00430928 *vars = flag->p68;
    G_00430928 *carrier;
    u8 in_vehicle;
    f32 radius_squared;

    if (game_mode != 1) {
        func_003C2880(flag);
        return;
    }
    switch (flag->b20) {
    case 0: {
        R_00430928 *guber = (R_00430928 *)func_L39_0066C828(flag, -1, 1);
        s32 team = 0;
        V_00430928 home_rotation;
        if (flag->hAA == 0x1C2F) {
            team = 1;
        }
        vars->h16 = 0;
        vars->h14 = team;
        guber->w28 = team;
        flag->b30 = 0xFF;
        vars->q0 = flag->q10;
        vars->q20 = flag->qF0;
        vars->w10 = -1;
        flag->h34 |= 0x100;
        {
            *(u128_00430928 *)&home_rotation = vars->q20;
            home_rotation.y = home_rotation.y + -1.5707964f;
            func_0038D308(flag->bC0, &home_rotation);
            func_L01_004450F0(flag, 1, -1);
        }
        break;
    }
    case 1: {
        s32 j;
        for (j = 0; j < 8; j++) {
            if (D_L40_00249330[j] != 0 && D_L40_00249330[j]->p251C == flag) {
                D_L40_00249330[j]->p251C = 0;
            }
        }
        break;
    }
    case 2:
        carrier = D_L40_00249330[vars->w10];
        if (carrier == 0) {
            if (func_L40_00430170((s32)flag) == 0) {
                func_L40_00430198((u8 *)flag);
            }
            break;
        }
        if (carrier->b1A14 == 0) {
            break;
        }
        if (func_L40_00430170((s32)flag) == 0) {
            if ((dec_00430928(&carrier->b19E6) ^ 0x14) == 0 || (dec_00430928(&carrier->b19E4) ^ 0x7A) == 0
                || (in_vehicle = carrier->p2530 != 0 ? (carrier->p2530[0x27B] != 0 && (dec_00430928(&carrier->b19E4) ^ 0x31) == 0) : 0)
                || carrier->p251C == 0 || (carrier->p2528 != 0 && carrier->p2528->p2D8 == carrier)) {
                func_L40_00430198((u8 *)flag);
            }
        }
        if (func_L40_004300D8((s32)flag) != 0) {
            break;
        }
        radius_squared = D_L40_002479D0;
        radius_squared = radius_squared * radius_squared;
        if (func_L01_0040E548(&flag->q10, D_L40_00248500 + (vars->w18 << 7) + 0x30) < radius_squared) {
            u8 *own_flag = D_L40_0024845C + ((vars->h14 == 0 ? D_L40_00357470[1] : D_L40_00357470[0]) << 8);
            if (D_L40_00241640->b196 == 1 || func_L40_004305B0(own_flag) != 0) {
                func_L40_00430100((s32)flag, 1, vars->w10);
            } else {
                carrier = D_L40_00249330[vars->w10];
                if (carrier != 0 && carrier->b1A14 != 0) {
                    func_L01_00436660(func_00381FF0(0x1709), -1, carrier->b24C9);
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_00430928 */

/* localdecomp:start func_L40_00430DD0 */
#include "vu0.h"
/* from func_L05_003AFC08 (src/levels/05_daxx/L05_003AFC08.c), with its constants read from tuning globals */
extern void func_00382580(void *, f32, f32);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_003D8E60(void *, void *, f32, s32, f32, s32, f32, s32, s32, s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_003303B8(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_L40_0029AF58[];
__asm__(".extern D_L40_0029AF58, 16");
extern f32 D_L40_002479D4;
extern s32 D_L40_002479D8;
extern s32 D_L40_002479DC;
extern f32 D_L40_002479E0;
extern f32 D_L40_002479E4;
extern f32 D_L40_002479E8;
extern f32 D_L40_002479EC;
extern s32 D_L40_002479F0;
extern s32 D_L40_002479F4;
extern f32 D_L40_002479F8;
extern f32 D_L40_002479FC;
extern s32 D_L40_00247A00;
__asm__(".extern D_L40_002479D4, 4");
__asm__(".extern D_L40_002479D8, 4");
__asm__(".extern D_L40_002479DC, 4");
__asm__(".extern D_L40_002479E0, 4");
__asm__(".extern D_L40_002479E4, 4");
__asm__(".extern D_L40_002479E8, 4");
__asm__(".extern D_L40_002479EC, 4");
__asm__(".extern D_L40_002479F0, 4");
__asm__(".extern D_L40_002479F4, 4");
__asm__(".extern D_L40_002479F8, 4");
__asm__(".extern D_L40_002479FC, 4");
__asm__(".extern D_L40_00247A00, 4");

/* explosion_burst_effect: spawns an explosion at a point: a flash (func_L01_003D8E60), now and
   then a full explosion (chance 1 in explosion_chance, 0 for never) and n pairs of spinning
   sprites with random direction and size. Tuning values come from the globals D_L40_002479D4 to
   D_L40_00247A00. scale sizes the whole effect, pos is where it goes off, n is the number of
   sprite pairs and flash_arg is passed on to the flash. */
void func_L40_00430DD0(f32 scale, u8 *pos, s32 n, s32 flash_arg, s32 explosion_chance) {
    u8 velocity[0x10];
    u8 *sprite;

    func_00382580(velocity, D_L40_002479D4 * 0.5f * 0.020000001f, D_L40_002479D4 * 0.020000001f);
    func_L01_003D8E60(pos, velocity, -1e+05f, D_L40_002479DC, scale * D_L40_002479E0, 7, -5.0f, 5, D_L40_002479D8, flash_arg, 0);
    if (explosion_chance > 0) {
        if (func_L39_005B4398(explosion_chance) == 0) {
            func_L01_003303B8(pos, scale * 0.6f, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (n > 0) {
        u8 *tb = D_L40_0029AF58;
        do {
            func_00382580(velocity, D_L40_002479E4 * 0.5f * 0.020000001f, D_L40_002479E4 * 0.020000001f);
            {
                s32 k = (D_L40_002479F0 * 5 + 2) / 6;
                s32 m = func_L39_005B43C8(-2, 2);
                f32 f20 = D_L40_002479EC * scale * 2.1e+05f;
                f32 t = func_L39_005B4410(D_L40_002479F8 * 0.6f, D_L40_002479F8);
                sprite = func_L01_00475C60(pos, velocity, k, m, 0x7F407FFF, 0x407FFF, f20, f20, t, 0);
                if (sprite != 0) {
                    sprite[9] = 0xF2;
                    sprite[3] = func_L39_005B4398(D_L40_00247A00) ? 0x44 : 0x48;
                    sprite[2] = ((u8 *)*(u8 **)(tb + 0x184))[3];
                }
            }
            if (func_L39_005B4398(4)) {
                s32 k;
                s32 m;
                f32 s, f20, f21, t;
                func_0038CE20(velocity, velocity, D_L40_002479E8);
                *(f32 *)(velocity + 8) = fabs_asm(*(f32 *)(velocity + 8));
                k = (D_L40_002479F4 * 5 + 2) / 6;
                m = func_L39_005B43C8(-2, 2);
                s = D_L40_002479EC * scale;
                f20 = s * 0.3f * 2.1e+05f;
                f21 = s * 0.04f * 2.1e+05f;
                t = func_L39_005B4410(D_L40_002479FC * 0.6f, D_L40_002479FC);
                sprite = func_L01_00475C60(pos, velocity, k, m, 0x7F0048FF, 0x48FF, f20, f21, t, 0);
                if (sprite != 0) {
                    sprite[9] = 0xF2;
                    sprite[3] = func_L39_005B4398(D_L40_00247A00) ? 0x44 : 0x48;
                    sprite[2] = ((u8 *)*(u8 **)(tb + 0x184))[3];
                }
            }
            n--;
        } while (n != 0);
    }
}
/* localdecomp:end func_L40_00430DD0 */
