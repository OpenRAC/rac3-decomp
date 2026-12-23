#include "common.h"

/* localdecomp:start func_L40_00434DA8 */
typedef struct V4_00434DA8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00434DA8;

typedef union Buf {
    u8 b[8];
    u32 w[2];
    f32 f[4];
} Buf;

typedef struct S_00434DA8 {
    f32 f0;
    f32 f4;
    s32 w8;
    u8 *p0C;
    u8 pad10[1];
    u8 b11;
    u8 pad12[0x30 - 0x12];
    f32 f30;
} S_00434DA8;

typedef struct G_00434DA8 {
    u8 pad[0x190];
    s8 b190;
} G_00434DA8;

__asm__(".extern D_L40_00241640, 16");
extern G_00434DA8 *D_L40_00241640;
extern s32 *D_L40_00241120;
extern u8 D_L40_003BFE20[];
extern u8 D_L40_003BFE21[];
__asm__(".extern D_L40_00247EC8, 16");
extern u32 D_L40_00247EC8;

extern s32 func_L39_005BE900(void *, s32, f32);
extern s32 func_L40_00434D68(void *);
extern void func_003C2880(void *);
extern void func_L01_0043A430(void *, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 *func_L39_0061BF38(s32);
extern void func_L39_005F33E0(s32, s32, void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_00404808(void *, void *);
extern f32 func_003C4138(void *, f32, f32);
extern void func_0038D750(void *, s32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L40_00435388(u8 *);

/* Returns 1 when a is greater than b. */
static inline u8 Gt(f32 a, f32 b) {
    return (u8)(a > b);
}

/* Returns 1 when a and b differ. */
static inline u8 Ne(f32 a, f32 b) {
    return (u8)(a != b);
}

/* Reads a float kept scrambled behind a byte: the byte selects eight entries of D_L40_003BFE20,
   XORed with the byte's address; the second word is the value. A zero byte means 0. */
static inline f32 SfGet(u8 *scrambled) {
    Buf buf;
    s32 n, k, m, i;
    u8 *d;
    if (*scrambled == 0) {
        return 0.0f;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)scrambled;
    buf.w[1] ^= buf.w[0];
    return buf.f[1];
}

/* Stores a float scrambled behind a byte: gives the byte a new table position, XORs the value
   and the byte's address with a key from the table and scatters the bytes back into it. */
static inline void SfSet(u8 *scrambled, f32 value) {
    u8 *hk = scrambled;
    Buf buf;
    u32 key;
    s32 k, m, j, tt;
    u8 *d;
    if (*scrambled == 0) {
        *scrambled = ++D_L40_003BFE20[0];
    } else {
        tt = *scrambled;
        *scrambled = D_L40_003BFE21[0];
        D_L40_003BFE21[0] = tt;
    }
    key = ((u32 *)D_L40_003BFE20)[((u32)hk * D_L40_00247EC8) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    buf.w[0] = (u32)scrambled ^ key;
    buf.f[1] = value;
    buf.w[1] ^= key;
    m = *scrambled + 1;
    d = buf.b;
    for (j = 0; j < 40; j += 5) {
        D_L40_003BFE20[m + ((k + j) & 7) * 255] = *d++;
    }
}

/* recharge_station_update: update of a recharge pad: removed when the match setting +0x190 is off; state 1 watches the local players standing on it (player +0x2CC is the pad), and for one whose current value (a scrambled float at +0x2476)
 * is under the maximum (+0x2554) it sets the current to the maximum, starts its refill delay (+0x2514 = 300), plays a sound and goes to state 2 (a flash drawn by recharge_station_draw until +0.85). Spins its ring.
 * @param moby the pad */
void func_L40_00434DA8(u8 *moby) {
    S_00434DA8 *vars;
    V4_00434DA8 view_sphere;
    s32 enabled;
    s32 i;

    vars = *(S_00434DA8 **)(moby + 0x68);
    if (*(u16 *)(moby + 0x96) < 0x7FFD) {
        *(u16 *)(moby + 0x96) += 1;
    }
    view_sphere = *(V4_00434DA8 *)(moby + 0x10);
    view_sphere.w = 2.0f;
    if (func_L39_005BE900(&view_sphere, 0, (f32)moby[0x30]) == -1) {
        vars->w8 = 0;
        return;
    }
    enabled = func_L40_00434D68(moby);
    switch (moby[0x20]) {
    case 0:
        if (D_L40_00241640->b190 == 0) {
            func_003C2880(moby);
            return;
        }
        vars->p0C = 0;
        if (vars->b11 == 0) {
            func_L01_0043A430(moby, 0, (u8 *)vars + 0x10);
        }
        func_L01_004450F0(moby, 1, -1);
    case 1:
        if (vars->p0C != 0) {
            if (*(u8 **)(vars->p0C + 0x2CC) != moby) {
                vars->p0C = 0;
            }
        } else {
            for (i = 0; i < *D_L40_00241120; i++) {
                u8 *player = func_L39_0061BF38(i);
                s32 ok;
                s32 refill_value;
                f32 zero;
                if (player != 0 && *(u8 **)(player + 0x2CC) == moby && *(s16 *)(player + 0x2DE) == 0) {
                    f32 maximum = SfGet(player + 0x2554);
                    f32 current = SfGet(player + 0x2476);
                    ok = current < maximum;
                    if ((u8)ok && enabled != 0) {
                        if (vars->w8 == 0) {
                            s32 sound_index = 0;
                            vars->w8 = 1;
                            refill_value = (s32)SfGet(player + 0x2554);
                            zero = 0.0f;
                            ok = SfGet(player + 0x2476) != zero;
                            if ((u8)ok) {
                                SfSet(player + 0x2476, (f32)refill_value);
                                *(s32 *)(player + 0x2514) = 300;
                            }
                            vars->p0C = player;
                            func_L39_005F33E0(sound_index, 0, moby);
                            func_L01_004450F0(moby, 2, -1);
                            break;
                        }
                    } else {
                        vars->w8 = 0;
                    }
                } else {
                    vars->w8 = 0;
                }
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            vars->f0 = 0.0f;
        }
        if (vars->f0 < 0.85f) {
            func_L01_00404808(func_L40_00435388, moby);
            func_003C4138(vars, 0.85f, 0.040000003f);
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    if (enabled != 0) {
        vars->f30 = 1.0f;
    } else {
        vars->f30 = 0.0f;
    }
    func_0038D750((u8 *)vars + 0x20, 2, vars->f4);
    vars->f4 = func_0038DB00(vars->f4, 0.069813177f);
}
/* localdecomp:end func_L40_00434DA8 */

/* localdecomp:start func_L40_00435388 */
typedef struct {
    f32 x, y, z, w;
} V4_00435388 __attribute__((aligned(16)));

typedef struct {
    f32 u, v;
} UV_00435388;

typedef struct {
    V4_00435388 pos[4];
    u32 col[4];
    UV_00435388 uv[4];
    unsigned long a70;
    unsigned long a78;
    unsigned long a80;
    unsigned long a88;
} Q_00435388;

typedef int U128_00435388 __attribute__((mode(TI)));
extern void func_0038D570(void *, void *);
extern void func_0038D308(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern unsigned long func_L39_00589890(s32);
extern void func_L04_0041AE18(void *, s32, void *, s32, void *);

__asm__(".extern D_L40_00247B60, 4");
__asm__(".extern D_L40_00247B64, 4");
__asm__(".extern D_L40_00247B68, 4");
__asm__(".extern D_L40_00247B6C, 4");
__asm__(".extern D_L40_00247B70, 4");
__asm__(".extern D_L40_00247BA0, 4");
__asm__(".extern D_L40_00247BA8, 4");
extern s32 D_L40_00247B60;
extern s32 D_L40_00247B64;
extern s32 D_L40_00247B68;
extern s32 D_L40_00247B6C;
extern s32 D_L40_00247B70;
__asm__(".extern D_L40_00247B78, 8");
__asm__(".extern D_L40_00247B80, 8");
extern u32 D_L40_00247B78[] __attribute__((section(".sdata")));
extern UV_00435388 D_L40_00247B80[] __attribute__((section(".sdata")));
extern f32 D_L40_00247BA0;
extern f32 D_L40_00247BA8;
extern f32 D_L40_00247ED8;

/* Returns the larger of x and lo. */
static __inline__ f32 max_00435388(f32 value, f32 minimum) {
    if (value < minimum) {
        value = minimum;
    }
    return value;
}

/* recharge_station_draw: draw callback of the recharge pad's flash: four rings of textured quads at height D_L40_00247BA0 whose distance grows with the pad's progress (pVar +0x00), faded with it, drawn in one batch (func_L04_0041AE18).
 * @param moby the pad */
void func_L40_00435388(u8 *moby) {
    Q_00435388 quads[4];
    V4_00435388 matrix[4];
    V4_00435388 basis[3];
    V4_00435388 rotation;
    f32 *progress = *(f32 **)(moby + 0x68);
    f32 fade, spread, c, d;
    s32 k;

    func_0038D570(matrix, moby + 0xC0);
    matrix[3] = *(V4_00435388 *)(moby + 0x10);
    for (k = 0; k < 4; k++) {
        quads[k].a78 = func_L39_00589890(D_L40_00247B70);
        quads[k].a80 = 0xFF9000000260UL;
        quads[k].a70 = 0;
        quads[k].a88 = (long)D_L40_00247B60 | ((long)D_L40_00247B64 << 2) | ((long)D_L40_00247B68 << 4) |
                    ((long)D_L40_00247B6C << 6) | 0x8000000000UL;
    }

    fade = (0.85f - *progress) * 2.0f;
    spread = 0.15f;
    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }
    if (*progress < 1.15f) {
        c = max_00435388(1.15f - *progress, 0.0f);
        d = max_00435388((0.2f - *progress) / 0.2f, 0.0f);
        D_L40_00247ED8 = d;
        spread = c + 0.15f;
    }

    {
        s32 i, j;
        f32 x;

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                quads[i].uv[j].u = D_L40_00247B80[j].u;
                quads[i].uv[j].v = D_L40_00247B80[j].v;
                quads[i].col[j] = D_L40_00247B78[i != 0];
                quads[i].col[j] = func_0038DBD8(quads[i].col[j] & 0xFFFFFF, quads[i].col[j], fade);
                __asm__("sqc2 $vf0, %0" : "=m"(*(U128_00435388 *)&quads[i].pos[j]));
                quads[i].pos[j].x = x = *progress + (i != 0 ? 0.01f : 0.0f);
                if (j & 1) {
                    switch (i) {
                    case 0:
                        quads[i].pos[j].z += D_L40_00247BA0 + spread;
                        break;
                    case 1:
                        quads[i].pos[j].z += D_L40_00247BA0 + D_L40_00247BA8;
                        break;
                    case 2:
                        quads[i].pos[j].z += D_L40_00247BA0 - spread * 0.8f + D_L40_00247BA8;
                        break;
                    case 3:
                        quads[i].pos[j].z += D_L40_00247BA0 + spread * 0.8f + D_L40_00247BA8;
                        break;
                    }
                } else {
                    switch (i) {
                    case 0:
                        quads[i].pos[j].z += D_L40_00247BA0 - spread;
                        break;
                    case 1:
                        quads[i].pos[j].z += D_L40_00247BA0 - D_L40_00247BA8;
                        break;
                    case 2:
                        quads[i].pos[j].z += D_L40_00247BA0 - spread * 0.8f - D_L40_00247BA8;
                        break;
                    case 3:
                        quads[i].pos[j].z += D_L40_00247BA0 + spread * 0.8f - D_L40_00247BA8;
                        break;
                    }
                }
            }
        }
    }

    *(U128_00435388 *)&rotation = 0;
    rotation.z = 0.19634954f;
    func_0038D308(basis, &rotation);
    func_L04_0041AE18(quads, 4, basis, 0x20, matrix);
}
/* localdecomp:end func_L40_00435388 */
