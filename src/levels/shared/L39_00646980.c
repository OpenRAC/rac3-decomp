#include "common.h"

/* localdecomp:start func_L39_00646980 */
extern u8 D_L39_004997E0[];

/* Sets the hero's eye height (+0x132C) at once from the camera mode and hero state: 2.0 in
   lock-strafe, 0.6 when low (state 4 or 0x15 in first person, or +0x24FD), 1.75 in state type 3,
   else 1.15. */
void func_L39_00646980(u8 *hero) {
    u32 buf[2];
    s32 state;
    s32 state_2;
    s32 state_type;
    f32 height;

    if (*(s32 *)(hero + 0x1310) == 1) {
        *(f32 *)(hero + 0x132C) = 2.0f;
        return;
    }
    {
        u8 *p = hero + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;
        long t;

        t = *p;
        if (t == 0) {
            state = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            state = buf[1];
        }
    }
    if ((state ^ 4) != 0) {
        u8 *p = hero + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;
        long t;

        state_2 = 0;
        t = *p;
        if (t != 0) {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            state_2 = buf[1];
        }
        if ((state_2 ^ 0x15) != 0) {
            goto L_chk;
        }
    }
    if (*(s32 *)(hero + 0x1310) == 2) {
        goto L_six;
    }
L_chk:
    if (hero[0x24FD] != 0) {
L_six:
        height = 0.6f;
    } else {
        height = 1.15f;
    }
    *(f32 *)(hero + 0x132C) = height;
    {
        u8 *p = hero + 0x19E6;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;
        long t;

        t = *p;
        if (t == 0) {
            state_type = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            state_type = buf[1];
        }
    }
    if ((state_type ^ 3) == 0) {
        *(f32 *)(hero + 0x132C) = 1.75f;
    }
}
/* localdecomp:end func_L39_00646980 */

/* localdecomp:start func_L39_00646B98 */
#include "vu0.h"

extern void func_L39_00632558(void *, void *, void *, f32);
extern f32 func_L39_00632678(u8 *, f32 *);
extern f32 func_0038CF00(void *, void *);
extern void func_003C41A0(void *, f32, f32, f32, f32, void *);
extern void func_0038CF68(void *, s32, f32);

typedef union Buf_00646B98 {
    u8 b[8];
    u32 w[2];
} Buf_00646B98;

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static __inline__ u32 Dec_00646B98(u8 *handle) {
    Buf_00646B98 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns whether the protected value at handle equals value. */
static __inline__ s32 DecEq_00646B98(u8 *handle, s32 value) {
    return Dec_00646B98(handle) == value;
}

/* eases the speed at 0x132C (rate at 0x1330) towards t, then the point at 0x1180 = direction * speed + 0xA0 */
static __inline__ void Move_00646B98(u8 *o, f32 t) {
    func_003C41A0(o + 0x132C, t, 0.0128000006f, 0.0128000006f, 1.28000009f, o + 0x1330);
    func_0038CF68(o + 0x1180, *(s32 *)(o + 0x1288) + 0x20, *(f32 *)(o + 0x132C));
    __asm__ __volatile__(
        "lqc2 $vf1, 0x1180(%0)\n"
        "lqc2 $vf2, 0xA0(%0)\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, 0x1180(%0)\n"
        : : "r"(o) : "memory");
}

/* Eases the hero's eye height towards the value for the camera mode and state and puts the eye
   point (+0x1180) that far up from the hero. In lock-strafe jumps it can also take away vertical
   speed, and it keeps the eye above the water in some states. */
void func_L39_00646B98(u8 *hero) {
    f32 target_height;
    f32 drop;

    if (*(f32 *)(hero + 0x132C) == 0.0f) {
        *(f32 *)(hero + 0x132C) = 1.15f;
    }
    if (*(s32 *)(hero + 0x1310) == 1) {
        target_height = 2.0f;
    } else {
        if (((DecEq_00646B98(hero + 0x19E4, 4) || DecEq_00646B98(hero + 0x19E4, 0x15)) && *(s32 *)(hero + 0x1310) == 2) ||
            hero[0x24FD] != 0) {
            target_height = 0.6f;
        } else {
            target_height = 1.15f;
        }
        if (DecEq_00646B98(hero + 0x19E6, 3)) {
            target_height = 1.75f;
        }
    }
    *(vu0_q *)(hero + 0x1170) = *(vu0_q *)(hero + 0x140);
    if (*(s32 *)(hero + 0x1310) == 1) {
        if (!DecEq_00646B98(hero + 0x19E6, 4)) {
            *(s32 *)(hero + 0x1334) = 0;
        } else if (!DecEq_00646B98(hero + 0x19E4, 0x83)) {
            if (*(f32 *)(hero + 0x2AC) < 3.0f && *(s32 *)(hero + 0x1334) == 0) {
                func_L39_00632558(hero, hero + 0x1170, hero + 0x140, 0.0f);
                *(f32 *)(hero + 0x132C) -= func_L39_00632678(hero, (f32 *)(hero + 0x140));
                drop = func_0038CF00(hero + 0x260, hero + 0xA0);
                if (drop > 1.0f) {
                    drop = *(f32 *)(hero + 0x2AC);
                }
                target_height = 2.0f - drop;
            } else {
                *(s32 *)(hero + 0x1334) = 1;
            }
        } else {
            *(s32 *)(hero + 0x1334) = 0;
        }
    }
    Move_00646B98(hero, target_height);
    if (DecEq_00646B98(hero + 0x19E6, 0x19) || DecEq_00646B98(hero + 0x19E4, 0x68)) {
        f32 f = *(f32 *)(hero + 0x2C4) + 0.75f;
        if (*(f32 *)(hero + 0x1188) < f) {
            *(f32 *)(hero + 0x1188) = f;
        }
    }
}
/* localdecomp:end func_L39_00646B98 */

/* localdecomp:start func_L39_00647150 */
#include "vu0.h"

typedef struct { u8 pad[0xA4]; u8 flags[0x100]; } Tab_00647150;
extern Tab_00647150 D_001A5810;
extern void func_0038CF68(void *, s32, f32);

/* Sets the multiplayer hero's camera mode (0 follow, 1 lock-strafe, 2 first person): stores it
   and resets the camera's offset, eye height and pitch limits for it. */
void func_L39_00647150(u8 *hero, s32 mode) {
    if (mode == 0) {
        D_001A5810.flags[*(s32 *)(hero + 0x2544)] = 0;
        qzero(hero + 0x1260);
        qzero(hero + 0x1270);
        *(f32 *)(hero + 0x132C) = 1.15f;
        *(u16 *)(hero + 0x1280) |= 1;
        *(f32 *)(hero + 0x1254) = 1.5533431f;
        *(f32 *)(hero + 0x1258) = -1.5533431f;
        *(s32 *)(hero + 0x1310) = 0;
        *(u16 *)(hero + 0x3E4) = 0;
    } else {
        func_0038CF68(hero + 0x1190, *(s32 *)(hero + 0x2530) + 0x380, 1.0f);
        qzero(hero + 0x1260);
        qzero(hero + 0x1270);
        *(u16 *)(hero + 0x1280) &= 0xFFFE;
        switch (mode) {
        case 2: {
            f32 p = 1.5533431f;
            f32 n = -1.5533431f;
            f32 c = 1.15f;
            D_001A5810.flags[*(s32 *)(hero + 0x2544)] = mode;
            *(s32 *)(hero + 0x1310) = mode;
            *(f32 *)(hero + 0x1254) = p;
            *(f32 *)(hero + 0x1258) = n;
            *(f32 *)(hero + 0x132C) = c;
            break;
        }
        case 1: {
            f32 a = -6.0f;
            f32 b = 6.0f;
            f32 c = 1.2217305f;
            f32 e = -1.2217305f;
            f32 g = 2.0f;
            D_001A5810.flags[*(s32 *)(hero + 0x2544)] = mode;
            *(f32 *)(hero + 0x132C) = g;
            *(s32 *)(hero + 0x1310) = mode;
            *(f32 *)(hero + 0x1260) = a;
            *(f32 *)(hero + 0x12C4) = b;
            *(f32 *)(hero + 0x1254) = c;
            *(f32 *)(hero + 0x1258) = e;
            *(s32 *)(hero + 0x1268) = 0;
            break;
        }
        }
    }
}
/* localdecomp:end func_L39_00647150 */

/* localdecomp:start func_L39_006472D0 */
typedef struct { u8 p0[0x20]; u8 b20; } M_00644AA0;
typedef struct {
    u8 p0[0x3E0]; M_00644AA0 *m3E0;
    u8 p3E4[0x24E8 - 0x3E4]; void *r24E8;
    u8 p24EC[0x2544 - 0x24EC]; s32 w2544; s32 w2548;
} O_00644AA0;

extern s32 D_L39_0024112C;
extern f32 *func_00382348(M_00644AA0 *);
extern void *func_L39_005BB950(s32, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32);

/* Returns the hero's aim target. The search runs only on frames matching the player's parity;
   otherwise the last result is returned, and a live target at +0x3E0 with health left is kept. */
void *func_L39_006472D0(O_00644AA0 *hero, s32 origin, s32 direction, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, s32 flag) {
    u8 buf[16];
    M_00644AA0 *current;
    f32 *health;

    if (hero->w2544 % 2 != D_L39_0024112C % 2) {
        return hero->r24E8;
    }
    current = hero->m3E0;
    if (current != 0 && current->b20 != 254 && current->b20 != 253) {
        health = func_00382348(current);
        if (health != 0 && *health > 0.0f) {
            return hero->m3E0;
        }
    }
    hero->r24E8 = func_L39_005BB950(origin, direction, hero->w2548, buf, 0, 0, 0, f0, f1, f2, f3, f4, flag, 0, 1);
    return hero->r24E8;
}
/* localdecomp:end func_L39_006472D0 */

/* localdecomp:start func_L39_00647430 */
typedef struct S_00647430 S_00647430;
struct S_00647430 { u8 p0[0x68]; S_00647430 *m68; u8 p6C[0xAA - 0x6C]; s16 hAA; u8 pAC[0x270 - 0xAC]; S_00647430 *m270; };
typedef struct { u8 p0[0x2D0]; S_00647430 *m2D0; } K_00647430;
typedef struct {
    u8 p0[0x2524]; void *m2524; K_00647430 *m2528; u8 p252C[0x2548 - 0x252C]; s32 key;
} O_00647430;
typedef struct { u8 p0[0x18]; s32 w18; S_00647430 *m1C; u8 p20[0x31 - 0x20]; u8 b31; u8 p32[0x44 - 0x32]; } E_00647430;

extern O_00647430 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
extern E_00647430 D_L39_0033ABA0[50];
extern void *D_L39_002FAF00[];

/* Builds and returns a zero-terminated list of the mobys belonging to the hero's team: team
   players' mobys (or their vehicles'), team entries in the 50-entry table, and the hero's own.
   Weapons probably use it as a list to ignore. */
void **func_L39_00647430(O_00647430 *hero) {
    s32 team = hero->key;
    s32 count = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        O_00647430 *p = D_L39_0024CE20[i];
        if (p != 0 && p->key == team) {
            if (p->m2528 != 0) {
                D_L39_002FAF00[count++] = p->m2528->m2D0;
            } else {
                D_L39_002FAF00[count++] = p->m2524;
            }
        }
    }
    for (j = 0; j < 50; j++) {
        if (D_L39_0033ABA0[j].b31 == 1 && D_L39_0033ABA0[j].w18 == team) {
            S_00647430 *q = D_L39_0033ABA0[j].m1C;
            if (q != 0) {
                D_L39_002FAF00[count++] = q;
                if (q->hAA == 0x109F && q->m68 != 0 && q->m68->m270 != 0 && q->m68->m270->hAA == 0x109E) {
                    D_L39_002FAF00[count++] = q->m68->m270;
                }
            }
        }
    }
    D_L39_002FAF00[count++] = hero->m2524;
    if (hero->m2528 != 0) {
        D_L39_002FAF00[count++] = hero->m2528->m2D0;
        D_L39_002FAF00[count++] = 0;
    } else {
        D_L39_002FAF00[count++] = 0;
    }
    return D_L39_002FAF00;
}
/* localdecomp:end func_L39_00647430 */

/* localdecomp:start func_L39_00647588 */
extern f32 func_0038CEA8();

/* Returns the length of the stick vector capped at 1; The first argument is not used. */
f32 func_L39_00647588(s32 hero, s32 stick) {
    f32 length = func_0038CEA8(stick);
    if (1.0f < length) {
        length = 1.0f;
    }
    return length;
}
/* localdecomp:end func_L39_00647588 */

/* localdecomp:start func_L39_006475C0 */
typedef struct { u8 p0[0x180]; s32 w180; u8 p184[0x18F - 0x184]; s8 b18F; } G_006475C0;

extern s32 D_L39_002412DC;
__asm__(".extern D_L39_00241640, 16");
extern G_006475C0 *D_L39_00241640;
extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648960(void *, s32);
extern void func_L39_00648A20(void *, s32, s32);

/* Shows the next multiplayer help message the player has not seen, one per call, in a fixed
   order; two of them depend on match settings and on the time. */
void func_L39_006475C0(void *hero) {
    if (func_L39_00648840(hero, 0) == 0) {
        func_L39_00648960(hero, 0);
        return;
    }
    if (func_L39_00648840(hero, 2) == 0 && func_L39_00648840(hero, 3) == 0) {
        func_L39_00648A20(hero, 2, 3);
        return;
    }
    if (func_L39_00648840(hero, 1) == 0) {
        func_L39_00648960(hero, 1);
        return;
    }
    if (func_L39_00648840(hero, 4) == 0 && D_L39_00241640->b18F != 0) {
        func_L39_00648960(hero, 4);
        return;
    }
    if (D_L39_002412DC % 10 < 6) {
        if (func_L39_00648840(hero, 5) == 0 && D_L39_00241640->w180 != 2) {
            func_L39_00648960(hero, 5);
            return;
        }
    }
    if (D_L39_002412DC % 10 < 6) {
        if (func_L39_00648840(hero, 20) == 0 && D_L39_00241640->w180 != 2) {
            func_L39_00648960(hero, 20);
        }
    }
}
/* localdecomp:end func_L39_006475C0 */
