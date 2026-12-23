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

/* localdecomp:start func_L39_00631100 */
#include "vu0.h"

typedef union Buf_00631100 {
    u8 b[8];
    u32 w[2];
} Buf_00631100;

extern u8 D_L39_004997E0[];
extern f32 func_L39_00632678(u8 *, f32 *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00448340(void *, void *, s32 *, f32, f32, f32);
extern void func_L01_004482A0(f32 *, s32 *, f32, f32, f32, f32);

/* Settles the multiplayer hero onto the ground: close to it, his height (or in other gravity
   modes his position) is snapped or sprung onto the ground point. While he is at rest it also
   damps small up-and-down jitter in his height. */
void func_L39_00631100(u8 *hero) {
    Buf_00631100 buf;

    if (hero[0x1A06] != 0) {
        if (*(s16 *)(hero + 0x2DE) == 0 && *(f32 *)(hero + 0x2AC) < 0.0f) {
            f32 gap = fabs_asm(*(f32 *)(hero + 0x2AC));
            f32 reach = fabs_asm(func_L39_00632678(hero, (f32 *)(hero + 0x120))) + 0.01f;
            if (gap < reach) {
                u8 *position = hero + 0xA0;
                if (hero[0x216] == 0 || func_0038CF38(hero + 0x1D0, position) > *(f32 *)(hero + 0x1F4) * 0.5f) {
                    *(u128_t *)position = *(u128_t *)(hero + 0x260);
                    return;
                }
                func_L01_00448340(position, hero + 0x260, (s32 *)(hero + 0x2D4), 0.072000004f, 0.3024f, 0.10000001f);
            } else {
                func_L01_00448340(hero + 0xA0, hero + 0x260, (s32 *)(hero + 0x2D4), 0.072000004f, 0.3024f, 0.10000001f);
            }
        } else {
            *(s32 *)(hero + 0x2D4) = 0;
        }
        return;
    }
    if (*(s16 *)(hero + 0x2DE) == 0 && *(f32 *)(hero + 0xA8) < *(f32 *)(hero + 0x2A8)) {
        f32 z = *(f32 *)(hero + 0xA8);
        f32 ground_z = *(f32 *)(hero + 0x2A8);
        if (fabs_asm(z - ground_z) < fabs_asm(*(f32 *)(hero + 0x128)) + 0.01f) {
            if (hero[0x216] == 0 || func_0038CF38(hero + 0x1D0, hero + 0xA0) > *(f32 *)(hero + 0x1F4) * 0.5f) {
                *(f32 *)(hero + 0xA8) = *(f32 *)(hero + 0x2A8);
            } else {
                func_L01_004482A0((f32 *)(hero + 0xA8), (s32 *)(hero + 0x2D4), *(f32 *)(hero + 0x2A8), 0.072000004f, 0.24480002f, 0.10000001f);
            }
        } else {
            if (*(f32 *)(hero + 0x158) < 0.0f) {
                *(f32 *)(hero + 0xA8) = z - *(f32 *)(hero + 0x158);
                if (ground_z < *(f32 *)(hero + 0xA8)) {
                    *(f32 *)(hero + 0xA8) = ground_z;
                }
            }
            func_L01_004482A0((f32 *)(hero + 0xA8), (s32 *)(hero + 0x2D4), *(f32 *)(hero + 0x2A8), 0.072000004f, 0.24480002f, 0.10000001f);
        }
    } else {
        *(s32 *)(hero + 0x2D4) = 0;
    }
    {
    u8 *type_handle = hero + 0x19E6;
    u32 type_value;
    if (*type_handle == 0) {
        type_value = 0;
    } else {
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *type_handle;
        k = ((u32)type_handle - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)type_handle;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        type_value = b;
    }
    if (type_value != 0) {
        u8 *state_handle = hero + 0x19E4;
        u32 state_value;
        s32 eq;
        if (*state_handle == 0) {
            state_value = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            n = *state_handle;
            k = ((u32)state_handle - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)state_handle;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            state_value = b;
        }
        eq = state_value == 2;
        if (!eq) {
            goto zero;
        }
    }
    if (*(f32 *)(hero + 0x1A4) == 0.0f) {
        f32 high_z = *(f32 *)(hero + 0x2E4);
        f32 current_z = *(f32 *)(hero + 0xA8);
        if (high_z < current_z) {
            *(f32 *)(hero + 0x2E4) = current_z;
        } else {
            f32 low_z = *(f32 *)(hero + 0x2E8);
            if (current_z < low_z) {
                *(f32 *)(hero + 0x2E8) = current_z;
            } else if (low_z == 0.0f) {
                *(f32 *)(hero + 0x2E8) = current_z;
            } else if (high_z - low_z < 0.03f) {
                *(f32 *)(hero + 0xA8) = high_z;
                *(s32 *)(hero + 0x2E0) = 1;
            } else {
                *(s32 *)(hero + 0x2E0) = 0;
                *(f32 *)(hero + 0x2E4) = 0.0f;
                *(f32 *)(hero + 0x2E8) = 0.0f;
            }
        }
    } else {
    zero:
        *(s32 *)(hero + 0x2E0) = 0;
        *(f32 *)(hero + 0x2E4) = 0.0f;
        *(f32 *)(hero + 0x2E8) = 0.0f;
    }
    }
}
/* localdecomp:end func_L39_00631100 */
