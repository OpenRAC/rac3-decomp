#include "common.h"

/* localdecomp:start func_L39_0063EE68 */
/* Does nothing. */
void func_L39_0063EE68(void) {

}
/* localdecomp:end func_L39_0063EE68 */

/* localdecomp:start func_L39_0063EE70 */
/* Does nothing. */
void func_L39_0063EE70(void) {

}
/* localdecomp:end func_L39_0063EE70 */

/* localdecomp:start func_L39_0063EE78 */
extern u8 D_L39_004997E0[];
typedef struct { u8 pad[0xA4]; u8 bA4[4]; } G_0063EE78;
extern G_0063EE78 D_001A5810;
extern void func_L39_0063FDA8(u8 *);
extern void func_L39_00643F50(u8 *, u8 *);
extern void func_L39_00643B98(u8 *);
extern void func_L39_00672C30(u8 *);
extern void func_L39_006439E0(u8 *);

/* Per-frame update of the hero's items: sets the flag at +0x1A10 for states 0x31 and 0x8F or
   state type 3, equips pending items, syncs flag 8 of +0x460 with the player's setting byte, and
   runs the item and part updates. */
void func_L39_0063EE78(u8 *hero) {
    u32 buf[2];
    if ((({
        u8 *p = hero + 0x19E4;
        s32 x;
        if (*p == 0) {
            x = 0;
        } else {
            u8 *b;
            s32 i, n, m, k;
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        x;
    }) ^ 0x31) == 0 ||
        (({
        u8 *p = hero + 0x19E4;
        s32 x;
        if (*p == 0) {
            x = 0;
        } else {
            u8 *b;
            s32 i, n, m, k;
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        x;
    }) ^ 0x8F) == 0 ||
        (({
        u8 *p = hero + 0x19E6;
        s32 x;
        if (*p == 0) {
            x = 0;
        } else {
            u8 *b;
            s32 i, n, m, k;
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        x;
    }) ^ 3) == 0)
        hero[0x1A10] = 1;
    else
        hero[0x1A10] = 0;
    func_L39_0063FDA8(hero);
    if (*(s32 *)(hero + 0x478) != 10) {
        if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 0) {
            *(s32 *)(hero + 0x460) |= 8;
        } else if (*(s32 *)(hero + 0x460) & 8) {
            *(s32 *)(hero + 0x460) &= ~8;
        }
    }
    func_L39_00643F50(hero, *(u8 **)(hero + 0x2524));
    if ((*(u8 **)(hero + 0x2524))[0x31] != 0) {
        func_L39_00643B98(hero);
    }
    func_L39_00672C30(hero + 0x1A40);
    func_L39_006439E0(hero);
}
/* localdecomp:end func_L39_0063EE78 */

/* localdecomp:start func_L39_0063F0C0 */
/* Does nothing. */
void func_L39_0063F0C0(void) {

}
/* localdecomp:end func_L39_0063F0C0 */

/* localdecomp:start func_L39_0063F0C8 */
#include "vu0.h"
extern u8 D_L39_004997E0[];
extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
extern f32 D_L39_00246130[2];
extern f32 D_L39_00246138[2];
extern f32 D_L39_00246060[];
extern f32 D_L39_002935E0[];
typedef struct { u8 pad[0x20]; f32 pos[4]; } Hit_0063F0C8;
extern Hit_0063F0C8 D_L39_0025F740;
extern f32 D_L39_0025F760[];
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_L01_0043BA48(s32, f32 *);
extern s32 func_L39_005BE900(void *, s32, f32);

#define DEC_0063F0C8(q) ({ \
        u8 *p_ = (q); \
        s32 x_; \
        if (*p_ == 0) { \
            x_ = 0; \
        } else { \
            u8 *b_; \
            s32 i_, n_, m_, k_; \
            n_ = *p_; \
            m_ = n_ + 1; \
            k_ = ((s32)p_ - n_) & 7; \
            b_ = (u8 *)t0.w; \
            for (i_ = 0; i_ < 40; i_ += 5) { \
                *b_++ = D_L39_004997E0[m_ + ((k_ + i_) & 7) * 255]; \
            } \
            t0.w[0] ^= (u32)p_; \
            t0.w[1] ^= t0.w[0]; \
            x_ = t0.w[1]; \
        } \
        x_; \
    })

/* the hero object the tracker drives */
#define HERO_0063F0C8 (*(u8 **)(g + 0x2524))
/* Updates the hero moby's ground shadow: eases its direction, casts lines towards the ground
   around him and sets the shadow's height and depth (+0x70, +0x74). In the listed states shadows
   are turned off. */
void func_L39_0063F0C8(u8 *g) {
    union {
        u32 w[2];
        f32 f[4];
    } __attribute__((aligned(16))) t0;
    f32 probe_start[4] __attribute__((aligned(16)));
    f32 probe_end[4] __attribute__((aligned(16)));
    f32 target_pitch;
    f32 yaw;
    f32 sy;
    f32 cy;
    f32 sa;
    f32 ca;
    f32 f20;
    f32 f21;
    f32 max_z;
    f32 ground_z;
    f32 min_z;
    f32 d;
    f32 hit_z;
    f32 depth;
    f32 e;
    s32 i;
    f32 *pa, *pb;

    if ((DEC_0063F0C8(g + 0x19E6) ^ 0x12) == 0
        || (DEC_0063F0C8(g + 0x19E4) ^ 0x31) == 0
        || (DEC_0063F0C8(g + 0x19E4) ^ 0x8F) == 0
        || (DEC_0063F0C8(g + 0x19E6) ^ 0x03) == 0
        || (DEC_0063F0C8(g + 0x19E6) ^ 0x0E) == 0
        || (DEC_0063F0C8(g + 0x19E4) ^ 0x7A) == 0
        || ((DEC_0063F0C8(g + 0x19E4) ^ 0x90) == 0 && (DEC_0063F0C8(g + 0x19E7) ^ 0x7A) == 0)
        || ((DEC_0063F0C8(g + 0x19E4) ^ 0x66) == 0 && *(s32 *)(g + 0x13D4) != 0)) {
        if ((DEC_0063F0C8(g + 0x19E6) ^ 0x12) == 0) {
            *(f32 *)(g + 0xFA0) = 1.56f;
        }
        *(u16 *)(HERO_0063F0C8 + 0x34) &= 0xFBFF;
        return;
    }
    *(u16 *)(HERO_0063F0C8 + 0x34) |= 0x400;
    if (*(f32 *)(HERO_0063F0C8 + 0xE8) < 0.99f) {
        if ((DEC_0063F0C8(g + 0x19E6) ^ 0x11) != 0) {
            HERO_0063F0C8[0xBD] = 0xFF;
            func_0038CE20(t0.f, *(u8 **)(g + 0x2524), 0.0009765625f);
            func_0038CE20(probe_start, HERO_0063F0C8 + 0xE0, -16.0f);
            vec_add_ab(probe_start, t0.f, probe_start);
            if (func_003D3CB0(t0.f, probe_start, 0x22, 0, 0) != 0) {
                vec_sub_ba(probe_end, D_L39_0025F760, HERO_0063F0C8 + 0x10);
                d = func_0038CE68(probe_end, HERO_0063F0C8 + 0xE0);
                *(f32 *)(HERO_0063F0C8 + 0x70) = d;
                *(f32 *)(HERO_0063F0C8 + 0x74) = *(f32 *)(HERO_0063F0C8 + 0xC) * 0.000244140625f;
            } else {
                *(s32 *)(HERO_0063F0C8 + 0x70) = 0;
                *(s32 *)(HERO_0063F0C8 + 0x74) = 0;
            }
            *(f32 *)(g + 0xFA0) = 1.56f;
            return;
        }
    }
    HERO_0063F0C8[0xBD] = g[0x2544] + 4;
    target_pitch = 1.16f;
    if (*(s16 *)(g + 0x2DE) != 0 || (DEC_0063F0C8(g + 0x19E6) ^ 0x04) == 0) {
        target_pitch = 1.56f;
    }
    d = func_0038DB00(target_pitch, *(f32 *)(g + 0xFA0));
    if (0.052f < d) {
        d = 0.052f;
    } else if (d < -0.052f) {
        d = -0.052f;
    }
    *(f32 *)(g + 0xFA0) = func_0038DAB8(*(f32 *)(g + 0xFA0), d);

    ground_z = *(f32 *)(g + 0x2A8);
    if (ground_z < 1.0f) {
        if (1.0f <= *(f32 *)(g + 0x2C0)) {
            ground_z = *(f32 *)(g + 0x2C0);
        } else if (1.0f < *(f32 *)(g + 0x2C4)) {
            ground_z = *(f32 *)(g + 0x2C4);
        } else {
            *(s32 *)(HERO_0063F0C8 + 0x70) = 0;
            *(s32 *)(HERO_0063F0C8 + 0x74) = 0;
            return;
        }
    }
    *(f32 *)(HERO_0063F0C8 + 0x70) = ground_z - *(f32 *)(HERO_0063F0C8 + 0x18);
    *(f32 *)(HERO_0063F0C8 + 0x74) = 0.18f;
    if (fabs_asm(*(f32 *)(g + 0xFA0) - 1.56f) < 0.1f) {
        return;
    }
    if (g[0x1A14] != 0 && *(s32 *)(g + 0x1310) == 2 && *D_00241120 == 1) {
        return;
    }
    *(vu0_v4 *)t0.f = *(vu0_v4 *)(HERO_0063F0C8 + 0x10);
    t0.f[2] = *(f32 *)(g + 0x2A8);
    t0.f[3] = 1.5f;
    if (func_L39_005BE900(t0.f, 0, 28.0f) < 0) {
        return;
    }
    func_L01_0043BA48(*(s32 *)(g + 0x2524), t0.f);
    max_z = ground_z;
    min_z = max_z;
    yaw = func_0038D160(t0.f[0], t0.f[1]);
    sa = func_0038D098(yaw);
    ca = func_0038D0B0(yaw);
    sy = func_0038D098(*(f32 *)(g + 0xFA0));
    t0.f[0] = sa * sy;
    t0.f[1] = ca * sy;
    cy = func_0038D0B0(*(f32 *)(g + 0xFA0));
    t0.f[2] = -cy;
    ((vu0_v4 *)D_L39_002935E0)[*(s32 *)(g + 0x2544)] = *(vu0_v4 *)t0.f;
    pa = D_L39_00246130;
    pb = D_L39_00246138;
    for (i = 0; i < 2; pa++, pb++, i++) {
        f21 = *(f32 *)(HERO_0063F0C8 + 0xC) * 0.0009765625f;
        func_0038CE20(probe_start, HERO_0063F0C8, 0.0009765625f);
        f20 = func_0038DAB8(yaw, *pb);
        probe_start[0] = probe_start[0] + func_0038D098(f20) * 0.35f * f21;
        e = func_0038D0B0(f20) * 0.35f * f21;
        probe_start[2] = probe_start[2] + *pa * f21;
        probe_start[1] = probe_start[1] + e;
        func_0038CF68(probe_end, t0.f, ((probe_start[2] - ground_z) + 0.5f) * 2.0f / -t0.f[2]);
        vec_add_ab(probe_end, probe_start, probe_end);
        if (func_003D3CB0(probe_start, probe_end, 0x22, 0, 0) != 0) {
            hit_z = D_L39_0025F740.pos[2];
            min_z = fmin_asm(min_z, hit_z);
            max_z = fmax_asm(max_z, hit_z);
        }
    }
    *(f32 *)(HERO_0063F0C8 + 0x70) = (min_z + max_z) * 0.5f - *(f32 *)(HERO_0063F0C8 + 0x18) + D_L39_00246060[0];
    *(f32 *)(HERO_0063F0C8 + 0x74) = (max_z - min_z) * 0.5f + 0.12f;
    depth = *(f32 *)(HERO_0063F0C8 + 0x74);
    if (1.0f < depth) {
        *(f32 *)(HERO_0063F0C8 + 0x74) = 1.0f;
        *(f32 *)(HERO_0063F0C8 + 0x70) = *(f32 *)(HERO_0063F0C8 + 0x70) + (depth - 1.0f) * 0.5f;
    }
}
#undef HERO_0063F0C8
#undef DEC_0063F0C8
/* localdecomp:end func_L39_0063F0C8 */

/* localdecomp:start func_L39_0063FC90 */
/* from the Dec2 pattern of func_L39_0065D0A0 (same decode, table D_L39_004997E0, stride 255) */
typedef union Buf_0063FC90 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_0063FC90;

extern u8 D_L39_004997E0[];
extern void func_L39_00563370(void);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L01_0043B9E8(s32, s32, s32, s32);

/* Reads the protected 16-bit value of the handle (0 for an empty handle). */
static __inline__ s16 Dec2_0063FC90(u8 *handle) {
    Buf_0063FC90 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* While the protected value at +0x316 is nonzero, gives the hero's moby a random color each
   frame (flicker); otherwise restores its saved color. Also runs func_L39_00563370 once when
   +0x1A16 is set. */
void func_L39_0063FC90(u8 *hero) {
    s32 shade;

    if (hero[0x1A16] != 0) {
        func_L39_00563370();
        hero[0x1A16] = 0;
    }
    if (Dec2_0063FC90(hero + 0x316) != 0) {
        shade = func_L39_005B43C8(0x7F, 0xFF);
        func_L01_0043B9E8(*(s32 *)(hero + 0x2524), shade, *(s32 *)(hero + 0x24E0), shade);
    } else {
        func_L01_0043B9E8(*(s32 *)(hero + 0x2524), *(s32 *)(hero + 0x24DC), *(s32 *)(hero + 0x24E0), *(s32 *)(hero + 0x24E4));
    }
}
/* localdecomp:end func_L39_0063FC90 */

/* localdecomp:start func_L39_0063FDA8 */
typedef union { u8 b[8]; u16 h[4]; u32 w[2]; } Buf_0063FDA8;
typedef struct {
    u8 p0[4];
    s16 primary;
    s16 secondary;
    u8 p8[3];
    u8 tag;
    u8 pc[0x12];
    s16 enabled;
    u8 p20;
    s8 alternate;
    u8 p22[6];
    f32 rate;
    u8 p2c[0x54];
} Item_0063FDA8;
extern u32 D_L39_0024B9C8;
extern s32 D_L39_0024112C;
extern u8 D_L39_00480760[];
extern u8 D_L39_00483A00[];
extern u8 D_L39_0049AAC0[];
extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern Item_0063FDA8 D_L39_0049C890_0063FDA8[];
extern s32 func_L39_00648AE0(void *, s32);

/* Returns the item table row for the item, using the upgraded row when the hero's weapon is
   upgraded. */
static __inline__ Item_0063FDA8 *Item_0063FDA8f(u8 *hero, s32 item) {
    if (func_L39_00648AE0(hero, item)) {
        Item_0063FDA8 *row = &D_L39_0049C890_0063FDA8[item];
        return &D_L39_0049C890_0063FDA8[row->alternate];
    }
    return &D_L39_0049C890_0063FDA8[item];
}

/* Reads the protected 16-bit value of the handle from the D_L39_00480760 pool (0 for an empty
   handle). */
static __inline__ u32 GetA_0063FDA8(u8 *handle) {
    Buf_0063FDA8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;
    u32 value;

    if (*handle == 0) {
        value = 0;
    } else {
        n = *handle;
        k = ((u32)handle - n) & 7;
        m = n + 1;
        dst = buf.b;
        for (i = 0; i < 24; i += 3) {
            *dst++ = D_L39_00480760[((k + i) & 7) * 0xC1 + m];
        }
        a = buf.w[0] ^ (u32)handle;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        value = buf.w[1];
    }
    return value;
}

/* Returns whether the protected value of the handle equals value. */
static __inline__ s32 EqA_0063FDA8(u8 *handle, u32 value) {
    return GetA_0063FDA8(handle) == value;
}

/* Reads a protected word from the D_L39_0049AAC0 pool (0 for an empty handle). */
static __inline__ u32 GetT_0063FDA8(u8 *handle) {
    u8 *h = handle;
    Buf_0063FDA8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*h == 0) {
        return 0;
    }
    n = *h;
    k = ((u32)h - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_0049AAC0[((k + i) & 7) * 0xC1 + m];
    }
    a = buf.w[0] ^ (u32)h;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Reads the protected 16-bit value of the handle from the D_L39_00483A00 pool. */
static __inline__ s16 GetC_0063FDA8(u8 *handle) {
    Buf_0063FDA8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_00483A00[((k + i) & 7) * 0xD1 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Stores a byte in the protected value of the handle (pool D_L39_004997E0). */
static __inline__ void SetB_0063FDA8(u8 *handle, u8 value) {
    u8 *hk = handle;
    Buf_0063FDA8 buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        u8 t = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = t;
    }
    k = ((u32 *)D_L39_004997E0)[((u32)hk * D_L39_0024B9C8) % 0x1FE];
    o = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ k;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ k;
    id = *handle + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004997E0[id + ((o + i) & 7) * 0xFF] = *p++;
    }
}

/* Spawns the hero's item mobys when a slot is empty: the hand item (the requested one, else the
   last weapon or the wrench) with its remaining fire delay and empty flag, and the second-slot
   item's two mobys. */
void func_L39_0063FDA8(u8 *hero) {
    extern u8 *func_003C24B0(s32, s32);
    extern void func_003C2880(void *);
    extern void func_003C3A10(void *, s32, s32, s32);
    u8 *item_moby;
    s32 since_fired;
    u8 *gn;

    if (*(void **)(hero + 0x450) == 0 && (s32)D_L39_0024B9C8 > *(s32 *)(hero + 0x464) &&
        (GetA_0063FDA8(hero + 0x1A19) == 0 || EqA_0063FDA8(hero + 0x1A19, GetA_0063FDA8(hero + 0x1A1F)))) {
        s32 item = GetA_0063FDA8(hero + 0x1A1F);
        if (item == 0) {
            item = 10;
            if (*(s32 *)(hero + 0x18D0) != 0) {
                item = *(s32 *)(hero + 0x18D0);
            }
        }
        *(s32 *)(hero + 0x478) = item;
        item_moby = func_003C24B0(Item_0063FDA8f(hero, item)->primary, 128);
        if (item_moby != 0) {
            *(s16 *)(item_moby + 0x32) = 255;
            item_moby[0x31] = 1;
            *(long *)(item_moby + 0x38) = *(long *)(*(u8 **)(hero + 0x2524) + 0x38);
            *(void **)(item_moby + 0xB8) = *(void **)(hero + 0x2524);
            if (hero[0x1A14] == 0) {
                item_moby[0x62] = 0;
            }
            if (*(u8 **)(item_moby + 0x24) != 0 && (*(u8 **)(item_moby + 0x24))[6] != 0) {
                item_moby[0x63] = 16;
            }
            *(void **)(hero + 0x450) = item_moby;
            *(s32 *)(hero + 0x474) = 2;
            hero[0x468] = 0;
            since_fired = D_L39_0024112C - GetT_0063FDA8(&hero[item + 0x1A42]);
            gn = hero + item;
            if (since_fired >= 0) {
                if ((s32)(1.0f / Item_0063FDA8f(hero, item)->rate * 50.0f) < since_fired) {
                    *(f32 *)(hero + 0x328) = 0.0f;
                } else {
                    *(f32 *)(hero + 0x328) = ((s32)(1.0f / Item_0063FDA8f(hero, item)->rate * 50.0f) - since_fired) * 0.02f;
                }
            }
            hero[0x1A0D] = 0;
            hero[0x458] = 0;
            if (hero[0x1A14] != 0) {
                *(s16 *)(hero + 0x1DAC) = 0;
            }
            if (Item_0063FDA8f(hero, item)->enabled != 0 && GetC_0063FDA8(gn + 0x1A52) == 0) {
                hero[0x468] = 0xFF;
            }
            if (item == 10) {
                *(void **)(item_moby + 0x90) = *(void **)hero;
                *(s32 *)(hero + 0x460) = 128;
                *(s32 *)(hero + 0x474) = 2;
                func_003C3A10(item_moby, 1, 0, 1);
            } else {
                *(s32 *)(hero + 0x460) = 32;
            }
            item = *(s32 *)(hero + 0x478);
            SetB_0063FDA8(hero + 0x1A17, Item_0063FDA8f(hero, item)->tag);
        }
    }
    if (*(void **)(hero + 0x4F0) != 0) {
        func_003C2880(*(void **)(hero + 0x4F0));
        *(void **)(hero + 0x4F0) = 0;
    }
    if (*(void **)(hero + 0x4A0) == 0) {
        s32 item = *(s32 *)(hero + 0x18D4);
        u8 *item_moby;
        *(s32 *)(hero + 0x4C8) = item;
        if (item != 0) {
            item_moby = func_003C24B0(Item_0063FDA8f(hero, item)->primary, 128);
            if (item_moby != 0) {
                *(s16 *)(item_moby + 0x32) = 128;
                item_moby[0x31] = 1;
                *(long *)(item_moby + 0x38) = *(long *)(*(u8 **)(hero + 0x2524) + 0x38);
                *(s32 *)(item_moby + 0x64) = 0;
                if (*(u8 **)(item_moby + 0x24) != 0 && (*(u8 **)(item_moby + 0x24))[6] != 0) {
                    item_moby[0x63] = 16;
                }
                *(void **)(hero + 0x4A0) = item_moby;
                *(s32 *)(hero + 0x4C4) = 2;
            }
            item = *(s32 *)(hero + 0x4C8);
            item_moby = func_003C24B0(Item_0063FDA8f(hero, item)->secondary, 128);
            if (item_moby != 0) {
                *(s16 *)(item_moby + 0x32) = 128;
                item_moby[0x31] = 1;
                *(long *)(item_moby + 0x38) = *(long *)(*(u8 **)(hero + 0x2524) + 0x38);
                *(s32 *)(item_moby + 0x64) = 0;
                if (*(u8 **)(item_moby + 0x24) != 0 && (*(u8 **)(item_moby + 0x24))[6] != 0) {
                    item_moby[0x63] = 16;
                }
                *(void **)(hero + 0x4A4) = item_moby;
                *(s32 *)(hero + 0x4C4) = 2;
            }
        }
    }
}
/* localdecomp:end func_L39_0063FDA8 */

/* localdecomp:start func_L39_00640698 */
extern s32 func_L39_0063BDE0(void *, void *);
extern void func_L01_0044E740(void *);
extern void func_003C2880(void *);

/* Removes all the hero's item mobys (six slots, two each), ending the throw trail if a thrown
   item is among them. */
void func_L39_00640698(u8 *hero)
{
    s32 i;
    for (i = 5; i >= 0; i--) {
        u8 *slot = hero + (5 - i) * 0x50;
        if (*(void **)(slot + 0x450) != 0) {
            if (func_L39_0063BDE0(hero, *(void **)(slot + 0x450)) != 0) {
                slot[0x46A] = 0;
                func_L01_0044E740(hero + 0x1780);
            }
            func_003C2880(*(void **)(slot + 0x450));
            *(void **)(slot + 0x450) = 0;
        }
        if (*(void **)(slot + 0x454) != 0) {
            func_003C2880(*(void **)(slot + 0x454));
            *(void **)(slot + 0x454) = 0;
        }
    }
}
/* localdecomp:end func_L39_00640698 */

LINKER_REMNANT("asm/levels", func_L39_00640728);

/* localdecomp:start func_L39_00640738 */
typedef union {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} Buf_00640738;

typedef struct { u8 pad0[0xC]; u8 b0C; } N_00640738;
typedef struct { u8 pad0[0x24]; N_00640738 *p24; } M_00640738;
typedef struct { u8 pad0[0x1A4]; u32 w1A4; } P_00640738;
typedef struct { u8 pad0[0x34]; s32 w34; } Q_00640738;

typedef struct {
    M_00640738 *p00;
    M_00640738 *p04;
    u8 pad08[0x11];
    u8 b19;
    u8 b1A;
    u8 pad1B;
    u8 b1C;
    u8 b1D;
    u8 pad1E[2];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[0x24];
} __attribute__((aligned(16))) Pl_00640738;

typedef struct {
    u8 pad000[0x2D8];
    s16 h2D8;
    u8 pad2DA[0x16];
    s32 w2F0;
    u8 pad2F4[0x83];
    u8 b377;
    u8 pad378[0xD8];
    Pl_00640738 pl[2];
    u8 pad4F0[0x250];
    Q_00640738 *p740;
    Q_00640738 *p744;
    s32 w748;
    u8 pad74C[8];
    s32 w754;
    u8 pad758[0x948];
    s32 w10A0;
    u8 pad10A4[0x1DC];
    u16 h1280;
    u8 pad1282[0x3E];
    f32 f12C0;
    u8 pad12C4[0x60C];
    s32 w18D0[2];
    u8 pad18D8[0x10C];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1E];
    u8 b1A05;
    u8 pad1A06;
    u8 b1A07;
    u8 pad1A08[4];
    u8 b1A0C;
    u8 pad1A0D;
    u8 b1A0E;
    u8 pad1A0F[3];
    u8 b1A12;
    u8 b1A13;
    u8 pad1A14[3];
    u8 b1A17;
    u8 pad1A18;
    u8 h19[2];
    u8 pad1A1B[4];
    u8 h1F[2];
    u8 pad1A21[4];
    u8 h25[2];
    u8 pad1A27[4];
    u8 h2B[2];
    u8 pad1A2D[4];
    u8 b1A31;
    u8 pad1A32[0xE];
    u8 b1A40;
    u8 pad1A41[0xABE];
    u8 b24FF;
    u8 pad2500[0x1C];
    s32 w251C;
    u8 pad2520[0x14];
    P_00640738 *p2534;
} S_00640738;

typedef struct {
    u8 pad00[4];
    s16 h04;
    u8 pad06[5];
    s8 b0B;
    u8 pad0C[0x10];
    s16 h1C;
    u8 pad1E[3];
    s8 b21;
    u8 pad22[0x5E];
} E_00640738;

__asm__(".extern D_L39_0024B9C8, 16");
extern u32 D_L39_0024B9C8;
extern u8 D_L39_00480760[];
extern u8 D_L39_00480761[];
extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u8 D_L39_00483A00[];
extern E_00640738 D_L39_0049C890[];

extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L39_00639D90(void *);
extern s32 func_L39_00648AE0(void *, s32);
extern s32 func_L01_0040E020(void *);
extern void func_L39_00621D30(void *);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_00622288(void *);
extern s32 func_L01_004944E8_00640738(s32);
extern void func_L01_003EE640_00640738(s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Returns the item table row for the item, using the upgraded row when the hero's weapon is
   upgraded. */
static __inline__ E_00640738 *FindE_00640738(S_00640738 *hero, s32 item) {
    if (func_L39_00648AE0(hero, item)) {
        return &D_L39_0049C890[D_L39_0049C890[item].b21];
    }
    return &D_L39_0049C890[item];
}

/* Store v into the protected variable whose handle byte is *h. The key multiply reads hk, a second
   copy of the handle pointer: retail keeps that copy in its own register (`move $t0, $t2` ahead of the
   *h == 0 test) and uses it for nothing else; see docs/game/protected-values.md. */
static __inline__ void SetA_00640738(u8 *handle, u32 value) {
    u8 *hk = handle;
    Buf_00640738 buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++D_L39_00480760[0];
    } else {
        u8 t = *handle;
        *handle = D_L39_00480761[0];
        D_L39_00480761[0] = t;
    }
    k = ((u32 *)D_L39_00480760)[((u32)hk * D_L39_0024B9C8) % 0x182];
    o = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ k;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ k;
    id = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_00480760[((o + i) & 7) * 0xC1 + id] = *src++;
    }
}

/* Stores a 16-bit value in the protected word of the handle (pool D_L39_00480760); like SetA
   without the second handle copy. */
static __inline__ void SetAVN_00640738(u8 *handle, u32 value) {
    Buf_00640738 buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++D_L39_00480760[0];
    } else {
        u8 t = *handle;
        *handle = D_L39_00480761[0];
        D_L39_00480761[0] = t;
    }
    k = ((u32 *)D_L39_00480760)[((u32)handle * D_L39_0024B9C8) % 0x182];
    o = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ k;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ k;
    id = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_00480760[((o + i) & 7) * 0xC1 + id] = *src++;
    }
}

/* Store 0: retail's zero stores keep no second copy of h. */
static __inline__ void ClrA_00640738(u8 *handle) {
    u8 *h = handle;
    Buf_00640738 buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*h == 0) {
        *h = ++D_L39_00480760[0];
    } else {
        u8 t = *h;
        *h = D_L39_00480761[0];
        D_L39_00480761[0] = t;
    }
    k = ((u32 *)D_L39_00480760)[((u32)h * D_L39_0024B9C8) % 0x182];
    o = ((u32)h - *h) & 7;
    buf.w[1] = k;
    buf.w[0] = (u32)h ^ k;
    id = *h + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_00480760[((o + i) & 7) * 0xC1 + id] = *src++;
    }
}

/* Store v into the protected variable whose handle byte is *h. The key multiply reads hk, a second
   copy of the handle pointer: retail keeps that copy in its own register (`move $t0, $t2` ahead of the
   *h == 0 test) and uses it for nothing else; see docs/game/protected-values.md. */
static __inline__ void SetB3_00640738(u8 *handle, u32 value) {
    u8 *hk = handle;
    Buf_00640738 buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        u8 t = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = t;
    }
    k = ((u32 *)D_L39_004997E0)[((u32)hk * D_L39_0024B9C8) % 0x1FE];
    o = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ k;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ k;
    id = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004997E0[id + ((o + i) & 7) * 0xFF] = *src++;
    }
}

/* Store 0: retail's zero stores keep no second copy of h. */
static __inline__ void ClrB3_00640738(u8 *handle) {
    Buf_00640738 buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        u8 t = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = t;
    }
    k = ((u32 *)D_L39_004997E0)[((u32)handle * D_L39_0024B9C8) % 0x1FE];
    o = ((u32)handle - *handle) & 7;
    buf.w[1] = k;
    buf.w[0] = (u32)handle ^ k;
    id = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004997E0[id + ((o + i) & 7) * 0xFF] = *src++;
    }
}

/* Reads the protected 16-bit value of the handle from the D_L39_00480760 pool (0 for an empty
   handle). */
static __inline__ u32 GetA_00640738(u8 *handle) {
    Buf_00640738 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_00480760[((k + i) & 7) * 0xC1 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}


/* Reads the protected 16-bit value of the handle from the D_L39_004997E0 pool. */
static __inline__ u32 GetB3_00640738(u8 *handle) {
    Buf_00640738 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 0xFF];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}

/* Reads the protected byte of the handle from the D_L39_004997E0 pool. */
static __inline__ u32 GetB3b_00640738(u8 *handle) {
    Buf_00640738 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 0xFF];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

/* Reads the protected word of the handle from the D_L39_004997E0 pool. */
static __inline__ u32 GetB5_00640738(u8 *handle) {
    Buf_00640738 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Reads the protected 16-bit value of the handle from the D_L39_00483A00 pool. */
static __inline__ u32 GetC_00640738(u8 *handle) {
    Buf_00640738 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_00483A00[((k + i) & 7) * 0xD1 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns whether the D_L39_00480760 value of the handle equals value. */
static __inline__ s32 EqA_00640738(u8 *handle, u32 value) { return GetA_00640738(handle) == value; }
/* Returns whether the 16-bit D_L39_004997E0 value of the handle equals value. */
static __inline__ s32 EqB3_00640738(u8 *handle, u32 value) { return GetB3_00640738(handle) == value; }
/* Returns whether the D_L39_004997E0 word of the handle equals value. */
static __inline__ s32 EqB5_00640738(u8 *handle, u32 value) { return GetB5_00640738(handle) == value; }
/* Returns whether the D_L39_00483A00 value of the handle equals value. */
static __inline__ s32 EqC_00640738(u8 *handle, u32 value) { return GetC_00640738(handle) == value; }

/* Copies one protected 16-bit value to another handle. */
static __inline__ void CopyA_00640738(u8 *dst_handle, u8 *src_handle) {
    u8 *q = src_handle;

    SetA_00640738(dst_handle, GetA_00640738(q));
}

/* Turns the placeholder item number 0x19 into 0 (nothing); other values pass through. */
static __inline__ u32 Map_00640738(u32 item) {
    if (item == 0x19) {
        return 0;
    }
    return item;
}

/* Returns the item in the hero's hand slot when it is in use (+0x24 is 2), else -1. */
static __inline__ s32 Mode_00640738(S_00640738 *hero) {
    if (hero->pl[0].w24 == 2) {
        return hero->pl[0].w28;
    }
    return -1;
}

/* Returns 1 for item 6 or 12. */
static __inline__ s32 IsMode_00640738(s32 item) {
    if (item == 6 || item == 12) {
        return 1;
    }
    return 0;
}

/* Item switching for one of the hero's two slots (0 hand, 1 the other, which probably holds
   boots): takes requests from the pad, the game and the pending handles (+0x1A19, +0x1A1F,
   +0x1A25), and when the item changes resets aim, animations and the slot state. */
void func_L39_00640738(S_00640738 *hero, s32 slot) {
    s32 changed, taken;
    u32 t, v, x1, x2, y, z;
    u32 w1, w2, w3, w4, w5, w6;
    s32 owned_bits;
    E_00640738 *e;

    if (slot == 0 && hero->b1A0E != 0 && hero->pl[0].w28 != 10) {
        hero->b1A12 = 1;
    }
    if (hero->b1A0C != 0 && slot == 0 && (hero->b1A12 == 0 || hero->pl[0].w28 == 10)) {
        hero->b1A12 = 0;
        return;
    }
    changed = 0;
    if (func_L01_004606E8(0x80, 3, 0, (s32)hero->p2534) == 0 && hero->b1A12 == 0) {
        goto L9D0;
    }
    if (slot != 0) {
        goto F30;
    }
    w1 = hero->pl[0].w28;
    if (w1 == 10) {
        goto L9D0;
    }
    if (hero->b1A13 != 0) {
        goto L9D0;
    }
    if (hero->b1A12 != 0 && w1 != 0) {
        SetA_00640738(&hero->h25[slot], w1);
    }
    { u32 st = 10; SetA_00640738(&hero->h1F[slot], st); }
    changed = 1;
L9D0:
    if (slot != 0) {
        goto F34;
    }
    if (hero->b1A13 == 0) {
        goto LCDC;
    }
    if (hero->pl[0].w28 == 0xB) {
        goto LCD0;
    }
    if (EqA_00640738(&hero->h1F[0], 0xB)) {
        goto LCD0;
    }
    if (EqB5_00640738(&hero->b19E6, 0x14)) {
        goto LCD0;
    }
    w2 = hero->pl[0].w28;
    if (w2 != 0) {
        SetA_00640738(&hero->h25[0], w2);
    }
    { u32 st = 0xB; SetA_00640738(&hero->h1F[0], st); }
    changed = 1;
LCD0:
    if (hero->b1A13 != 0) {
        goto F34;
    }
LCDC:
    t = hero->p2534->w1A4;
    if (!(t & 0x20)) {
        if (!(t & 8)) {
            goto F34;
        }
        if (func_L39_00639D90(hero) == 0) {
            goto F34;
        }
    }
    if (hero->b1A0E != 0) {
        goto F34;
    }
    if (EqB5_00640738(&hero->b19E4, 0x13) && hero->w2F0 < 8) {
        goto F34;
    }
    if (EqB5_00640738(&hero->b19E4, 0x14)) {
        goto F30;
    }
    w3 = hero->w18D0[slot];
    if (hero->pl[0].w28 == w3) {
        goto F34;
    }
    if (w3 == 0) {
        goto F34;
    }
    SetA_00640738(&hero->h1F[slot], w3);
    changed = 1;
F30:
F34:
    if (slot != 1) {
        goto L17B0;
    }
    if (hero->b377 == 0) {
        goto L12C0;
    }
    owned_bits = GetC_00640738(&hero->b1A40);
    if ((((u32)owned_bits >> 14) & 1) == 0) {
        goto L12B4;
    }
    if (hero->w18D0[1] == 0xE && hero->pl[slot].w28 != 0) {
        goto L12B8;
    }
    { u32 st = 0xE; SetA_00640738(&hero->h19[1], st); }
    w4 = hero->pl[slot].w28;
    if (w4 != 0) {
        SetA_00640738(&hero->h25[slot], w4);
    } else {
        u32 st = 0x19;
        SetA_00640738(&hero->h25[slot], st);
    }
    goto L17B0;
L12B4:
L12B8:
    if (hero->b377 != 0) {
        goto L162C;
    }
L12C0:
    owned_bits = GetC_00640738(&hero->b1A40);
    if ((s16)owned_bits >= 0) {
        goto L162C;
    }
    if (hero->w18D0[1] == 0xF && hero->pl[slot].w28 != 0) {
        goto L162C;
    }
    { u32 st = 0xF; SetA_00640738(&hero->h19[1], st); }
    w5 = hero->pl[slot].w28;
    if (w5 != 0) {
        SetA_00640738(&hero->h25[slot], w5);
    } else {
        u32 st = 0x19;
        SetA_00640738(&hero->h25[slot], st);
    }
    goto L17B0;
L162C:
    if (hero->h2D8 != 0) {
        goto L17B0;
    }
    if (hero->pl[1].w28 != 0xE) {
        goto L17B0;
    }
    if (GetA_00640738(&hero->h25[1]) != 0) {
        { u32 st = 1; SetA_00640738(&hero->h2B[1], st); }
    }
L17B0:
    if (GetA_00640738(&hero->h2B[slot]) == 0) {
        goto L20B8;
    }
    ClrA_00640738(&hero->h2B[slot]);
    if (GetA_00640738(&hero->h25[slot]) == 0) {
        goto L20B8;
    }
    w6 = hero->pl[slot].w28;
    if (GetA_00640738(&hero->h25[slot]) == w6) {
        goto L20B8;
    }
    if (EqA_00640738(&hero->h25[slot], 0x19)) {
        goto L1CEC;
    }
    if (EqA_00640738(&hero->h25[slot], 0xA)) {
        goto L1CEC;
    }
    y = GetA_00640738(&hero->h25[slot]);
    owned_bits = GetC_00640738(&hero->b1A40);
    if (!((((s16)owned_bits) >> y) & 1)) {
        goto L20B8;
    }
L1CEC:
    v = Map_00640738(GetA_00640738(&hero->h25[slot]));
    if (!EqA_00640738(&hero->h25[slot], 0xA)) {
        hero->w18D0[slot] = v;
    }
    SetAVN_00640738(&hero->h1F[slot], v);
    ClrA_00640738(&hero->h25[slot]);
    if (slot == 0) {
        z = GetA_00640738(&hero->h1F[0]);
        e = FindE_00640738(hero, z);
        e->h1C = 0x20;
    }
    changed = 1;
L20B8:
    if (slot != 0) {
        goto L2630;
    }
    if (hero->w251C == 0) {
        goto L2630;
    }
    if (changed == 0) {
        if (GetA_00640738(&hero->h19[0]) == 0) {
            goto L2630;
        }
        x1 = GetA_00640738(&hero->h1F[slot]);
        if (GetA_00640738(&hero->h19[slot]) == x1) {
            goto L2630;
        }
    }
    if (EqA_00640738(&hero->h1F[slot], 0xB)) {
        goto L2630;
    }
    if (EqA_00640738(&hero->h1F[slot], 0xA)) {
        goto L2630;
    }
    changed = 0;
    ClrA_00640738(&hero->h1F[slot]);
    ClrB3_00640738(&hero->b1A31);
    ClrA_00640738(&hero->h19[slot]);
L2630:
    taken = 0;
    if (GetA_00640738(&hero->h19[slot]) == 0) {
        goto L2E78;
    }
    x2 = GetA_00640738(&hero->h1F[slot]);
    if (GetA_00640738(&hero->h19[slot]) == x2) {
        goto L2DB0;
    }
    if (slot == 1) {
        y = GetA_00640738(&hero->h25[1]);
    }
    if (EqA_00640738(&hero->h19[slot], 0x19)) {
        ClrA_00640738(&hero->h1F[slot]);
        hero->w18D0[slot] = 0;
        goto L2DA4;
    }
    if (slot == 0 && hero->w18D0[0] != 0) {
        y = GetA_00640738(&hero->h19[0]);
    }
    CopyA_00640738(&hero->h1F[slot], &hero->h19[slot]);
    hero->w18D0[slot] = GetA_00640738(&hero->h1F[slot]);
    if (slot != 0) {
        goto L2DA4;
    }
    z = GetA_00640738(&hero->h1F[0]);
    e = FindE_00640738(hero, z);
    e->h1C = 0x20;
L2DA4:
    changed = 1;
    taken = 1;
    goto L2E74;
L2DB0:
    ClrA_00640738(&hero->h19[slot]);
L2E74:
L2E78:
    if (hero->pl[slot].b1C == 2) {
        changed = 0;
    }
    if (hero->pl[slot].b1C == 1) {
        if (hero->pl[slot].b19 == 0) {
            hero->pl[slot].b19 = hero->pl[slot].b1D;
        }
    }
    if (func_L01_0040E020(&hero->pl[slot].b19) == 0) {
        if (hero->b1A13 != 0 && hero->b1A07 != 0 && IsMode_00640738(Mode_00640738(hero))) {
            if (hero->w748 != 0) {
                hero->w754 = 1;
            }
            hero->b24FF = 1;
            hero->b1A07 = 0;
            hero->b1A05 = 0;
            hero->pl[slot].b19 = 0;
        } else {
            changed = 0;
        }
    }
L2F44:
    if (slot != 0) {
        goto L3474;
    }
    if (changed == 0) {
        goto L30BC;
    }
    SetB3_00640738(&hero->b1A31, GetA_00640738(&hero->h1F[0]));
    changed = 0;
L30BC:
    if (GetB3_00640738(&hero->b1A31) == 0) {
        goto L3474;
    }
    z = GetB3_00640738(&hero->b1A31);
    z = FindE_00640738(hero, z)->h04;
    if (func_L01_004944E8_00640738(z) == 0) {
        func_L01_003EE640_00640738(z);
        goto L3474;
    }
    SetA_00640738(&hero->h1F[slot], GetB3_00640738(&hero->b1A31));
    ClrB3_00640738(&hero->b1A31);
    changed = 1;
L3474:
    if (changed != 0) {
        hero->pl[slot].w20 = 3;
        func_L39_00621D30(hero);
        hero->w10A0 = func_L39_005B43C8(0x2A, 0x4B);
        if (hero->b1A07 != 0) {
            func_L39_00622288(hero);
        }
        if (slot == 0) {
            switch (GetA_00640738(&hero->h1F[0])) {
            case 3:
                hero->f12C0 = 200.0f;
                break;
            case 4:
                hero->f12C0 = 120.0f;
                break;
            case 1:
                hero->f12C0 = 35.0f;
                break;
            case 2:
                hero->f12C0 = 30.0f;
                break;
            case 10:
            case 11:
                hero->f12C0 = 0.0f;
                break;
            default:
                hero->f12C0 = 20.0f;
                break;
            }
            hero->h1280 &= 0xFFDF;
        }
        hero->pl[slot].b1A = 0;
        ClrA_00640738(&hero->h19[slot]);
        hero->b1A12 = 0;
        z = GetA_00640738(&hero->h1F[slot]);
        if (slot == 0) {
            e = FindE_00640738(hero, z);
            if (e->b0B != GetB3b_00640738(&hero->b1A17)) {
                if (hero->p740 != 0) {
                    hero->p740->w34 = 1;
                }
                if (hero->p744 != 0) {
                    hero->p744->w34 = 1;
                }
            }
        }
        if (hero->pl[slot].p00 != 0 && hero->pl[slot].p00->p24->b0C >= 3) {
            func_003C3A10(hero->pl[slot].p00, 2, 0, 2);
        }
        if (hero->pl[slot].p04 != 0 && slot != 3 && hero->pl[slot].p04->p24->b0C >= 3) {
            func_003C3A10(hero->pl[slot].p04, 2, 0, 2);
        }
        hero->pl[slot].w24 = 3;
    } else if (taken != 0) {
        ClrA_00640738(&hero->h1F[slot]);
    }
}
/* localdecomp:end func_L39_00640738 */
