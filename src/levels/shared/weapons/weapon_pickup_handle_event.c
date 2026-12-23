#include "common.h"

/* localdecomp:start func_L39_005607A0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 f[4];
} __attribute__((aligned(16))) V_005607A0;
extern void func_0038CE20(void *out, void *in, f32 s);
extern f32 func_0038CE68(void *a, void *b);
extern void func_0038CE90(void *out, void *a, void *b);
/* Builds an orthonormal basis of three vectors in out from the direction in dir: the third is
   the negated input, and the other two are cross products with the x axis (or the y axis when
   the input is nearly parallel to x). */
void func_L39_005607A0(void *out, void *dir) {
    V_005607A0 x;
    V_005607A0 y;
    V_005607A0 forward;
    f32 alignment;

    *(u128_t *)&x = 0;
    *(u128_t *)&y = 0;
    x.f[0] = 1.0f;
    y.f[1] = 1.0f;
    func_0038CE20(&forward, dir, -1.0f);
    alignment = func_0038CE68(&x, &forward);
    if (fabs_asm(alignment) > 0.98f) {
        func_0038CE90(out, &forward, &y);
    } else {
        func_0038CE90(out, &forward, &x);
    }
    func_0038CE90((u8 *)out + 16, out, &forward);
    *(u128_t *)((u8 *)out + 32) = *(u128_t *)&forward;
}
/* localdecomp:end func_L39_005607A0 */

/* localdecomp:start func_L39_00560868 */
typedef union Buf_00560868 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00560868;

typedef struct Rec_00560868 {
    u8 pad0[0x1A14];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 b1A40;
    u8 b1A41;
    u8 pad1A42[0x10];
    u8 a1A52[0x10];
    u8 pad1A62[0x24C9 - 0x1A62];
    u8 b24C9;
} Rec_00560868;

typedef struct Ent_00560868 {
    u8 pad0[0x1E];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} Ent_00560868;

typedef struct Sub_00560868 {
    u8 pad0[4];
    s32 w4;
    u16 h8;
    u16 hA;
} Sub_00560868;

typedef struct V3_00560868 {
    f32 x;
    f32 y;
    f32 z;
} V3_00560868;

typedef struct V4_00560868 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V4_00560868;

typedef struct Self_00560868 {
    u8 pad0[0x10];
    V4_00560868 v10;
    u8 pad20[0x68 - 0x20];
    Sub_00560868 *x68;
    u8 pad6C[0xC0 - 0x6C];
    u8 xC0[0x30];
    u8 xF0[0x10];
} Self_00560868;

typedef struct Strm_00560868 {
    u32 w0;
    u32 w4;
    u32 w8;
} Strm_00560868;

extern u8 D_L39_00483A00[];
extern u8 D_L39_00483A01[];
extern u32 D_L39_0024B9C8;
__asm__(".extern D_L39_0024B9C8, 16");
extern u32 D_L39_0024D5D8[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D5D8, 64");
extern u32 *D_L39_00246330;
__asm__(".extern D_L39_00246330, 16");
extern Ent_00560868 D_L39_0049C890[];
extern s32 D_L39_0024B440;
__asm__(".extern D_L39_0024B440, 4");
extern void func_L39_00662B18(void *, void *, s32);
extern void func_L39_005607A0(void *, void *);
extern void func_003C48A8(void *, void *);
extern Rec_00560868 *func_L39_0061BFB0(u32);
extern s32 func_L39_005F3488(s32, s32, void *, s32);
extern void func_L39_00673540(void *, s32, s32);
extern void func_L39_00673B68(void *, s32);
extern s32 func_L39_00648AE0(void *, s32);
extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648960(void *, s32);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_L39_005DB1A8(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Decodes the obfuscated 16-bit value whose key byte is at q. A zero key decodes to 0. */
static inline u16 Dec16_00560868(u8 *key) {
    Buf_00560868 buf;
    u32 a;
    u32 b;
    s32 seed;
    s32 phase;
    s32 m;
    s32 i;
    u8 *dst;

    if (*key == 0) {
        return 0;
    }
    seed = *key;
    phase = ((u32)key - seed) & 7;
    m = seed + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((phase + i) & 7) * 209 + m;
        *dst++ = D_L39_00483A00[x];
    }
    a = buf.w[0] ^ (u32)key;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Gives the key byte at q a new value before encoding: a fresh counter value if it was 0,
   otherwise it swaps with a spare value. */
static inline void Prep_00560868(u8 *key) {
    s32 old_key;
    if (*key == 0) {
        *key = ++D_L39_00483A00[0];
    } else {
        old_key = *key;
        *key = D_L39_00483A01[0];
        D_L39_00483A01[0] = old_key;
    }
}

/* Stores the 16-bit value v in obfuscated form under the key byte at q, picking a new key and
   writing the encoded bytes into the lookup table. */
static inline void Set16_00560868(u8 *key_byte, s16 value) {
    u8 *hk = key_byte;
    Buf_00560868 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    Prep_00560868(key_byte);
    key = ((u32 *)D_L39_00483A00)[((u32)hk * D_L39_0024B9C8) % 418];
    k = ((u32)key_byte - *key_byte) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)key_byte ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *key_byte + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 209 + m;
        D_L39_00483A00[x] = *src++;
    }
}

/* Copies the three components of v into d and sets w to 0. */
static __inline__ void set_00560868(V4_00560868 *dst, V3_00560868 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0;
}

/* Handles a network event for a weapon pickup. The sender's own event only sets its position,
   orientation and weapon masks. Other events give the named player the weapons and upgrades in
   the masks and refill ammo for weapons already held (kind 0), replace the masks (kind 1), or
   remove it (kind 2). */
void func_L39_00560868(Self_00560868 *moby, Strm_00560868 *event) {
    Sub_00560868 *pvars = moby->x68;
    u8 ok;
    if ((ok = event != 0 && event->w8 == *D_L39_00246330)) {
        if ((event->w0 & 0xF) == 0) {
            V3_00560868 v;
            V3_00560868 w;
            V4_00560868 t;
            u8 *e = moby->xC0;
            func_L39_00662B18(event, &v, 12);
            func_L39_00662B18(event, &w, 12);
            set_00560868(&moby->v10, &v);
            set_00560868(&t, &w);
            func_L39_005607A0(e, &t);
            func_003C48A8(e, moby->xF0);
            func_L39_00662B18(event, &pvars->h8, 2);
            func_L39_00662B18(event, &pvars->hA, 2);
        }
    } else {
        switch (event->w0 & 0xF) {
        case 0: {
            s32 id;
            s32 i;
            Rec_00560868 *p;
            u32 *flags;
            func_L39_00662B18(event, &id, 4);
            p = func_L39_0061BFB0(id);
            if (p != 0 && p->b1A14 != 0) {
                func_L39_005F3488(0, 0, moby, 0x1AFC);
            }
            pvars->w4 = id;
            D_L39_0024B440 = 0;
            flags = D_L39_0024D5D8;
            for (i = 0; i < 16; i++) {
                flags[i] = 0;
                if ((pvars->hA >> i) & 1) {
                    if (!((s16)Dec16_00560868(&p->b1A40) >> i & 1)) {
                        func_L39_00673540(&p->b1A40, i, 0);
                        pvars->h8 &= ~(1 << i);
                    }
                    pvars->hA &= ~(1 << i);
                    if (!((s16)Dec16_00560868(&p->b1A41) >> i & 1)) {
                        flags[i] = 2;
                        D_L39_0024B440++;
                        func_L39_00673B68(&p->b1A40, i);
                    }
                } else if ((pvars->h8 >> i) & 1) {
                    if (!((s16)Dec16_00560868(&p->b1A40) >> i & 1)) {
                        flags[i] = 1;
                        D_L39_0024B440++;
                        func_L39_00673540(&p->b1A40, i, 0);
                        pvars->h8 &= ~(1 << i);
                    } else if (((pvars->h8 >> i) & 1) && ((s16)Dec16_00560868(&p->b1A40) >> i & 1)) {
                        s16 h;
                        Ent_00560868 *q;
                        if (func_L39_00648AE0(p, i)) {
                            q = D_L39_0049C890 + D_L39_0049C890[i].b21;
                        } else {
                            q = &D_L39_0049C890[i];
                        }
                        h = q->h1E;
                        if (h != 0) {
                            Set16_00560868(&p->a1A52[i], h);
                        }
                    }
                }
            }
            if (p->b1A14 != 0) {
                func_L01_00451F60(0xD2C, -1, p->b24C9);
                if (func_L39_00648840(p, 0x23) == 0) {
                    func_L39_00648960(p, 0x23);
                }
                func_L39_005DB1A8(flags, p->b24C9);
            }
            func_L01_004450F0(moby, 3, -1);
            break;
        }
        case 1:
            func_L39_00662B18(event, &pvars->h8, 2);
            func_L39_00662B18(event, &pvars->hA, 2);
            func_L01_004450F0(moby, 5, -1);
            break;
        case 2:
            func_L01_004450F0(moby, 5, -1);
            break;
        }
    }
}
/* localdecomp:end func_L39_00560868 */

/* localdecomp:start func_L39_00560FC0 */
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L39_00560618(u8 *, u8 *, s32);
extern s32 func_L39_00560330(u8 *, u8 *);
extern s32 func_L39_00560220_00560FC0(s32);
extern void func_L39_00560308_00560FC0(s32);
extern s32 func_L39_005601F8_00560FC0(s32);
extern void func_L39_00560248_00560FC0(s32, s32);
extern void func_L39_00560290(u8 *);
extern s32 D_001A5DF8[];
extern u8 *D_L39_0024CE20[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B43C, 4");
__asm__(".extern D_L39_0024B40C, 4");
extern s32 D_L39_0024B43C;
extern f32 D_L39_0024B40C;

/* Update function of the weapon pickup. With init set it resets the pvars and records the spawn
   time. Otherwise it expires after a time limit, sends a take event for a nearby eligible
   player, and in state 3 broadcasts its contents. */
s32 func_L39_00560FC0(u8 *moby, s32 init) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    u8 *player;
    if (init != 0) {
        *(s32 *)pvars = -1;
        *(u32 *)(pvars + 4) = 0xFFFFFFFF;
        *(s32 *)(pvars + 0xC) = D_001A5DF8[0];
        return 0;
    }
    switch (moby[0x20]) {
    case 0:
        return 0;
    case 1:
    case 2:
        if (*(s32 *)(pvars + 0xC) + D_L39_0024B43C < D_001A5DF8[0]) {
            func_L01_004450F0(moby, 4, -1);
            if (func_L39_00560220_00560FC0((s32)moby) == 0) {
                func_L39_00560308_00560FC0((s32)moby);
            }
            return 0;
        }
        for (i = 0; i < 8; i++) {
            player = D_L39_0024CE20[i];
            if (player != 0 && func_L01_0040E548(player + 0xA0, moby + 0x10) < D_L39_0024B40C
                && (func_L39_00560618(player, moby, 1) != 0 || func_L39_00560330(player, moby) != 0)) {
                func_L39_00560248_00560FC0((s32)moby, *(s32 *)player);
                break;
            }
        }
        return 0;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            if (func_L39_005601F8_00560FC0((s32)moby) == 0) {
                func_L39_00560290(moby);
            }
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_00560FC0 */
