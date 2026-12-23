#include "common.h"

/* declared by functions of L39_0063A030.c, which this file was cut from */
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_0063AC60 */
typedef union Buf_0063AC60 {
    u8 b[8];
    u32 w[2];
} Buf_0063AC60;

typedef struct VT_0063AC60 {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
} VT_0063AC60;

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;
extern void func_L39_0062B718(void *);
extern void func_L39_0063B0A8(void *);
extern void func_003C6FB0(s32, void *, void *, void *);

/* Before a protected value is rewritten, gives its handle a pool entry: a new one if empty,
   otherwise it swaps with the spare entry. */
static inline void Prep_0063AC60(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old;
    }
}

/* Stores 0 in the protected word of the handle (pool D_L39_004997E0). */
static inline void ClrSet_0063AC60(u8 *handle) {
    Buf_0063AC60 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    Prep_0063AC60(handle);
    key = ((u32 *)D_L39_004997E0)[((u32)handle * D_L39_0024B9C8) % 510];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[m + ((k + i) & 7) * 255] = *src++;
    }
}

/* Resets the multiplayer hero's body and state: sets his collision heights and radius, clears
   the protected state byte, enters state 0, publishes him to the camera and records his moby's
   color. */
void func_L39_0063AC60(u8 *hero) {
    *(f32 *)(hero + 0x1E0) = 0.8f;
    *(f32 *)(hero + 0x1E4) = 0.7f;
    *(f32 *)(hero + 0x1F4) = 0.45f;
    *(f32 *)(hero + 0x1E8) = *(f32 *)(hero + 0x1E0);
    *(f32 *)(hero + 0x1EC) = *(f32 *)(hero + 0x1E4);
    *(s32 *)(hero + 0x18D8) = 0;
    ClrSet_0063AC60(hero + 0x19E4);
    *(f32 *)(hero + 0x614) = 1.0f;
    func_L39_0062B718(hero);
    (*(VT_0063AC60 **)(hero + 0x14))->f34(hero, 0, 1, 0, 1);
    *(f32 *)(hero + 0xF0) = 1.0f;
    *(f32 *)(hero + 0xF4) = 1.0f;
    *(f32 *)(hero + 0xF8) = 1.0f;
    hero[0x1A13] = 0;
    func_L39_0063B0A8(hero);
    func_003C6FB0(*(s32 *)(hero + 0x2524), hero + 0x24DC, hero + 0x24E0, hero + 0x24E4);
}
/* localdecomp:end func_L39_0063AC60 */

/* localdecomp:start func_L39_0063AE10 */
typedef int Q_0063AE10 __attribute__((mode(TI)));
typedef struct V_0063AE10 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0063AE10;

typedef union Buf_0063AE10 {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} Buf_0063AE10;

extern u8 D_L39_004997E0[];
extern void func_L39_00631AD8(u8 *);
extern void func_L39_00631CB0(u8 *);
extern void func_0038CC88(void *, void *, s32);
extern void func_003C7C38(void *);
extern void func_L01_00511158(void *, void *, void *, f32);
extern void func_L01_00439790(void *, s32, void *, f32, f32);

/* Reads the protected 16-bit value whose one-byte handle is given (0 for an empty handle). */
static __inline__ s16 get_half_0063AE10(u8 *handle) {
    Buf_0063AE10 buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    u32 a;
    u32 c;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    c = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (c >> 16) / (((c ^ (c >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063AE10(u8 *handle) {
    Buf_0063AE10 buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Copies the hero's position, angles and matrix to his moby, updates its bounds and, while the
   protected value at +0x313 is 0, adds two collision spheres one above the other (the upper one
   a bit larger when state type is 4). */
void func_L39_0063AE10(u8 *hero) {
    V_0063AE10 center;
    u8 *moby;
    f32 upper_z;
    f32 height;

    (*(u8 **)(hero + 0x2524))[0xA8] = 0xFF;
    *(Q_0063AE10 *)(*(u8 **)(hero + 0x2524) + 0x10) = *(Q_0063AE10 *)(hero + 0xA0);
    func_L39_00631AD8(hero);
    *(Q_0063AE10 *)(*(u8 **)(hero + 0x2524) + 0xF0) = *(Q_0063AE10 *)(hero + 0xB0);
    func_L39_00631CB0(hero);
    func_0038CC88(*(u8 **)(hero + 0x2524) + 0xC0, hero + 0x20, 0x30);
    func_003C7C38(*(u8 **)(hero + 0x2524));
    moby = *(u8 **)(hero + 0x2524);
    if (*(u8 **)(moby + 0x24) != 0 && (*(u8 **)(moby + 0x24))[6] != 0) {
        moby[0x63] = 0x10;
    } else {
        (*(u8 **)(hero + 0x2524))[0x63] = 0x10;
    }
    if (get_half_0063AE10(hero + 0x313) != 0) {
        return;
    }
    if (*(s32 *)(*(u8 **)(hero + 0x2524) + 0x98) == 0) {
        return;
    }
    center = *(V_0063AE10 *)(hero + 0xA0);
    func_L01_00511158(hero, &center, &center, *(f32 *)(hero + 0x1E4));
    height = *(f32 *)(hero + 0x1E0) - *(f32 *)(hero + 0x1E4);
    if (height < 0.05f) {
        height = 0.05f;
    }
    func_L01_00439790(*(u8 **)(hero + 0x2524), 0, &center, *(f32 *)(hero + 0x1F4), height);
    upper_z = *(f32 *)(hero + 0x1F4) + 0.05f;
    if ((get_state_0063AE10(hero + 0x19E6) ^ 4) == 0) {
        upper_z += 0.15f;
    }
    center = *(V_0063AE10 *)(hero + 0xA0);
    func_L01_00511158(hero, &center, &center, upper_z);
    height = *(f32 *)(hero + 0x1E0) - upper_z;
    if (height < 0.05f) {
        height = 0.05f;
    }
    func_L01_00439790(*(u8 **)(hero + 0x2524), 1, &center, *(f32 *)(hero + 0x1F4), height);
}
/* localdecomp:end func_L39_0063AE10 */

/* localdecomp:start func_L39_0063B0A8 */
typedef int Q_0063B0A8 __attribute__((mode(TI)));

typedef union Buf_0063B0A8 {
    u8 b[8];
    u32 w[2];
} Buf_0063B0A8;

typedef struct VT_0063B0A8 {
    u8 pad0[0x40];
    s32 (*f40)(void *);
} VT_0063B0A8;

extern u8 D_L39_004997E0[];
extern void func_0038CC88(void *, void *, s32);
extern s32 func_L39_00639D90(void *);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063B0A8(u8 *handle) {
    Buf_0063B0A8 buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Copies the hero's matrix, position, angles, state and input-related fields into the snapshot
   block at +0x150 of the camera (+0x2530). */
void func_L39_0063B0A8(void *hero_ptr) {
    u8 *hero = hero_ptr;
    u8 *camera = *(u8 **)(hero + 0x2530);
    u8 *snapshot = camera + 0x150;

    *(Q_0063B0A8 *)(camera + 0x150) = *(Q_0063B0A8 *)(hero + 0x20);
    *(Q_0063B0A8 *)(camera + 0x160) = *(Q_0063B0A8 *)(hero + 0x30);
    *(Q_0063B0A8 *)(camera + 0x170) = *(Q_0063B0A8 *)(hero + 0x40);
    *(Q_0063B0A8 *)(camera + 0x180) = *(Q_0063B0A8 *)(hero + 0x50);
    *(Q_0063B0A8 *)(camera + 0x190) = *(Q_0063B0A8 *)(hero + 0xA0);
    *(Q_0063B0A8 *)(camera + 0x1A0) = *(Q_0063B0A8 *)(hero + 0xB0);
    *(Q_0063B0A8 *)(camera + 0x1B0) = *(Q_0063B0A8 *)(hero + 0xE0);
    *(Q_0063B0A8 *)(camera + 0x1C0) = *(Q_0063B0A8 *)(hero + 0x180);
    *(Q_0063B0A8 *)(camera + 0x1D0) = *(Q_0063B0A8 *)(hero + 0x250);
    *(Q_0063B0A8 *)(camera + 0x1E0) = *(Q_0063B0A8 *)(hero + 0x1530);
    *(Q_0063B0A8 *)(camera + 0x1F0) = *(Q_0063B0A8 *)(hero + 0xD0);
    *(Q_0063B0A8 *)(camera + 0x230) = *(Q_0063B0A8 *)(hero + 0x11D0);
    func_0038CC88(camera + 0x200, hero + 0x11A0, 0x30);
    *(s32 *)(snapshot + 0xF0) = *(s32 *)(hero + 0x2524);
    *(s32 *)(snapshot + 0xF4) = (*(VT_0063B0A8 **)(hero + 0x14))->f40(hero);
    *(s32 *)(snapshot + 0xF8) = *(s32 *)(hero + 0x2CC);
    *(s32 *)(snapshot + 0xFC) = *(s32 *)(hero + 0x2450);
    if ((get_state_0063B0A8(hero + 0x19E4) ^ 0x90) == 0 && (get_state_0063B0A8(hero + 0x19E7) ^ 0x76) == 0) {
        *(s32 *)(snapshot + 0x100) = 0x76;
    } else {
        *(s32 *)(snapshot + 0x100) = get_state_0063B0A8(hero + 0x19E4);
    }
    *(s32 *)(snapshot + 0x104) = get_state_0063B0A8(hero + 0x19E6);
    *(s32 *)(snapshot + 0x108) = get_state_0063B0A8(hero + 0x19E7);
    *(f32 *)(snapshot + 0x10C) = *(f32 *)(hero + 0x1A0);
    *(f32 *)(snapshot + 0x110) = *(f32 *)(hero + 0x1A4);
    *(f32 *)(snapshot + 0x114) = *(f32 *)(hero + 0x2AC);
    *(f32 *)(snapshot + 0x118) = *(f32 *)(hero + 0x2C0);
    *(s32 *)(snapshot + 0x11C) = *(s32 *)(hero + 0x2D0);
    *(s16 *)(snapshot + 0x120) = *(s16 *)(hero + 0x2DC);
    *(s16 *)(snapshot + 0x122) = *(s16 *)(hero + 0x2DE);
    *(s16 *)(snapshot + 0x124) = *(s16 *)(hero + 0x2D8);
    *(s16 *)(snapshot + 0x126) = *(s16 *)(hero + 0x3E4);
    *(s16 *)(snapshot + 0x128) = *(s16 *)(hero + 0x14BE);
    snapshot[0x12A] = hero[0x14AE];
    if ((get_state_0063B0A8(hero + 0x19E4) ^ 0x31) != 0) {
        snapshot[0x12B] = 0;
    }
    snapshot[0x12C] = 1;
    snapshot[0x133] = hero[0x1A11];
    snapshot[0x12D] = func_L39_00639D90(hero);
    snapshot[0x12E] = hero[0x375];
    snapshot[0x12F] = hero[0x379];
    snapshot[0x130] = hero[0x376];
    snapshot[0x131] = hero[0x37A];
    snapshot[0x132] = hero[0x374];
    *(s32 *)(snapshot + 0x134) = *(s32 *)(hero + 0x2534);
    *(s32 *)(snapshot + 0x144) = *(s16 *)(hero + 0x340);
    *(f32 *)(snapshot + 0x148) = *(f32 *)(hero + 0x1564);
    if ((get_state_0063B0A8(hero + 0x19E6) ^ 0xE) == 0) {
        *(s32 *)(snapshot + 0x138) = *(s32 *)(hero + 0x15E4);
        *(f32 *)(snapshot + 0x13C) = *(f32 *)(hero + 0x15FC);
        *(f32 *)(snapshot + 0x140) = *(f32 *)(hero + 0x15F0);
    }
}
/* localdecomp:end func_L39_0063B0A8 */

/* localdecomp:start func_L39_0063B5E0 */
typedef union Buf_0063B5E0 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_0063B5E0;

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;

/* Before a protected value is rewritten, gives its handle a pool entry: a new one if empty,
   otherwise it swaps with the spare entry. */
static __inline__ void Prep_0063B5E0(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old;
    }
}

/* Reads the protected float of the handle (0.0 for an empty handle). */
static __inline__ f32 DecF_0063B5E0(u8 *handle) {
    Buf_0063B5E0 buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0.0f;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.f[1];
}

/* Stores value in the protected float of the handle. */
static __inline__ void SetF_0063B5E0(u8 *handle, f32 value) {
    u8 *hk = handle;
    Buf_0063B5E0 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    Prep_0063B5E0(handle);
    key = ((u32 *)D_L39_004997E0)[((u32)hk * D_L39_0024B9C8) % 510];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.f[1] = value;
    buf.w[1] ^= key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[m + ((k + i) & 7) * 255] = *src++;
    }
}

/* Returns whether the protected float of the handle is less than limit. */
static __inline__ s32 LtF_0063B5E0(u8 *handle, f32 limit) {
    return DecF_0063B5E0(handle) < limit;
}

typedef struct Cam_0063B5E0 {
    u8 pad0[0x44];
    f32 f44;
} Cam_0063B5E0;

typedef struct Lnk_0063B5E0 {
    u8 pad0[4];
    Cam_0063B5E0 *p4;
} Lnk_0063B5E0;

/* Damages a local multiplayer hero: subtracts damage from the protected health (+0x2476), not
   below 0, restarts the delay at +0x2514 (300) and copies the health to the linked record. */
void func_L39_0063B5E0(u8 *hero, s32 damage) {
    if (hero[0x1A14] != 0 && damage != 0) {
        u8 *q = hero + 0x2476;
        f32 amount = damage;
        *(s32 *)(hero + 0x24D4) = damage;
        SetF_0063B5E0(q, DecF_0063B5E0(q) - amount);
        if ((u8)LtF_0063B5E0(hero + 0x2476, 0.0f)) {
            SetF_0063B5E0(hero + 0x2476, 0.0f);
        }
        *(s32 *)(hero + 0x2514) = 300;
        if (*(Lnk_0063B5E0 **)(hero + 0x2558) != 0 && (*(Lnk_0063B5E0 **)(hero + 0x2558))->p4 != 0) {
            (*(Lnk_0063B5E0 **)(hero + 0x2558))->p4->f44 = DecF_0063B5E0(hero + 0x2476);
        }
    }
}
/* localdecomp:end func_L39_0063B5E0 */
