#include "common.h"

/* localdecomp:start func_L39_00635DE8 */
typedef union Buf_00635DE8 {
    u8 b[8];
    u32 w[2];
} Buf_00635DE8;

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u8 D_L39_004814A8[];
extern u8 D_L39_004814A9[];
__asm__(".extern D_L39_0024B9C8, 16");
extern u32 D_L39_0024B9C8;

/* Takes a new slot for a handle in the D_L39_004997E0 pool before a write: a zero handle gets
   the next unused one, otherwise it is swapped with the spare byte. */
static __inline__ void PrepD_00635DE8(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old;
    }
}

/* Takes a new slot for a handle in the D_L39_004814A8 pool before a write: a zero handle gets
   the next unused one, otherwise it is swapped with the spare byte. */
static __inline__ void PrepC_00635DE8(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++D_L39_004814A8[0];
    } else {
        old = *handle;
        *handle = D_L39_004814A9[0];
        D_L39_004814A9[0] = old;
    }
}

/* Reads the scrambled value behind a handle from the D_L39_004997E0 pool; a zero handle reads as
   0. */
static __inline__ s32 DecD_00635DE8(u8 *handle) {
    Buf_00635DE8 buf;
    u32 a;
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
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Reads the scrambled value behind a handle from the D_L39_004814A8 pool; a zero handle reads as
   0. */
static __inline__ s32 DecC_00635DE8(u8 *handle) {
    u32 buf[2];
    s32 x;
    u8 *p;
    u8 *b;
    s32 m;
    s32 k;
    s32 n;
    s32 j;

    p = handle;
    if (*p == 0) {
        return 0;
    }
    n = *p;
    m = n + 1;
    k = ((s32)p - n) & 7;
    b = (u8 *)buf;
    for (j = 0; j < 40; j += 5) {
        x = m + ((k + j) & 7) * 193;
        *b++ = D_L39_004814A8[x];
    }
    buf[0] ^= (u32)p;
    buf[1] ^= buf[0];
    return buf[1];
}

/* Stores value scrambled in the D_L39_004997E0 pool and updates the handle at handle. */
static __inline__ void SetD_00635DE8(u8 *handle, s32 value) {
    u8 *hk = handle;
    Buf_00635DE8 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    PrepD_00635DE8(handle);
    key = ((u32 *)D_L39_004997E0)[((u32)hk * D_L39_0024B9C8) % 510];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = value ^ key;
    m = *handle + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Stores value scrambled in the D_L39_004814A8 pool and updates the handle at handle. */
static __inline__ void SetC_00635DE8(u8 *handle, s32 value) {
    u8 *hk = handle;
    Buf_00635DE8 buf;
    u32 key;
    s32 x;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    PrepC_00635DE8(handle);
    key = ((u32 *)D_L39_004814A8)[((u32)hk * D_L39_0024B9C8) % 386];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = value ^ key;
    m = *handle + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        x = m + ((k + i) & 7) * 193;
        D_L39_004814A8[x] = *d++;
    }
}

/* Copies the value behind handle src to handle dst, both in the D_L39_004814A8 pool. */
static __inline__ void CopyC_00635DE8(u8 *dst, u8 *src) {
    SetC_00635DE8(dst, DecC_00635DE8(src));
}

/* Copies the value behind handle src to handle dst, both in the D_L39_004997E0 pool. */
static __inline__ void CopyD_00635DE8(u8 *dst, u8 *src) {
    SetD_00635DE8(dst, DecD_00635DE8(src));
}

/* Adds 1 to the value behind a handle in the D_L39_004997E0 pool. */
static __inline__ void IncD_00635DE8(u8 *handle) {
    SetD_00635DE8(handle, DecD_00635DE8(handle) + 1);
}

/* Records the hero's current state in his history: shifts the 8 saved states, state types and
   state timers down, stores the current ones in front, and updates the previous and
   second-previous state fields. */
void func_L39_00635DE8(u8 *hero) {
    s32 count;
    s32 shift_count;
    s32 i;
    s32 max_entries = 8;

    count = DecD_00635DE8(hero + 0x1A04);
    shift_count = (count < max_entries) ? count : max_entries - 1;
    for (i = shift_count - 1; i >= 0; i--) {
        CopyC_00635DE8(hero + 0x19ED + i, hero + 0x19EC + i);
        CopyC_00635DE8(hero + 0x19F5 + i, hero + 0x19F4 + i);
        CopyC_00635DE8(hero + 0x19FD + i, hero + 0x19FC + i);
    }
    SetC_00635DE8(hero + 0x19EC, DecD_00635DE8(hero + 0x19E4));
    SetC_00635DE8(hero + 0x19F4, DecD_00635DE8(hero + 0x19E6));
    SetC_00635DE8(hero + 0x19FC, *(s32 *)(hero + 0x2F0));
    IncD_00635DE8(hero + 0x1A04);
    if (DecD_00635DE8(hero + 0x1A04) > max_entries) {
        SetD_00635DE8(hero + 0x1A04, max_entries);
    }
    CopyD_00635DE8(hero + 0x19EA, hero + 0x19E7);
    CopyD_00635DE8(hero + 0x19EB, hero + 0x19E8);
    SetD_00635DE8(hero + 0x19E9, *(s32 *)(hero + 0x2F0));
    CopyD_00635DE8(hero + 0x19E7, hero + 0x19E4);
    CopyD_00635DE8(hero + 0x19E8, hero + 0x19E6);
}
/* localdecomp:end func_L39_00635DE8 */

/* localdecomp:start func_L39_00636F30 */
extern u8 D_L39_004997E0[];
extern u8 D_L39_004814A8[];

/* Returns 1 if the hero was in the given state within the last max_frames frames, by walking the
   history newest first and adding up the frames each entry lasted; else 0. */
s32 func_L39_00636F30(u8 *hero, s32 state, s32 max_frames) {
    u32 buf[2];
    s32 i;
    s32 age;
    s32 count;
    s32 value;

    i = 0;
    age = *(s32 *)(hero + 0x2F0);
    for (;;) {
        {
            u8 *p = hero + 0x1A04;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 j;
            long t;

            t = *p;
            if (t == 0) {
                count = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (j = 0; j < 40; j += 5) {
                    *b++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                count = buf[1];
            }
        }
        if (i >= count) {
            break;
        }
        if (max_frames < age) {
            return 0;
        }
        {
            u8 *q = (u8 *)(i + (s32)hero);
            s32 x;
            u8 *p;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 j;

            q += 0x19EC;
            p = q;
            if (*p == 0) {
                value = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (j = 0; j < 40; j += 5) {
                    x = m + ((k + j) & 7) * 193;
                    *b++ = D_L39_004814A8[x];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                value = buf[1];
            }
        }
        if (value != state) {
            {
                u8 *p = hero + i + 0x19FC;
                s32 x;
                u8 *b;
                s32 m;
                s32 k;
                s32 n;
                s32 j;

                if (*p == 0) {
                    value = 0;
                } else {
                    n = *p;
                    m = n + 1;
                    k = ((s32)p - n) & 7;
                    b = (u8 *)buf;
                    for (j = 0; j < 40; j += 5) {
                        x = m + ((k + j) & 7) * 193;
                        *b++ = D_L39_004814A8[x];
                    }
                    buf[0] ^= (u32)p;
                    buf[1] ^= buf[0];
                    value = buf[1];
                }
            }
            age += value;
            i++;
        } else {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00636F30 */

/* localdecomp:start func_L39_00637120 */
extern u8 D_L39_004997E0[];
extern u8 D_L39_004814A8[];

/* Returns 1 if the hero was in the given state type within the last max_frames frames, by
   walking the history newest first and adding up the frames each entry lasted; else 0. */
s32 func_L39_00637120(u8 *hero, s32 state_type, s32 max_frames) {
    u32 buf[2];
    s32 i;
    s32 age;
    s32 count;
    s32 value;

    i = 0;
    age = *(s32 *)(hero + 0x2F0);
    for (;;) {
        {
            u8 *p = hero + 0x1A04;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 j;
            long t;

            t = *p;
            if (t == 0) {
                count = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (j = 0; j < 40; j += 5) {
                    *b++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                count = buf[1];
            }
        }
        if (i >= count) {
            break;
        }
        if (max_frames < age) {
            return 0;
        }
        {
            u8 *q = (u8 *)(i + (s32)hero);
            s32 x;
            u8 *p;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 j;

            q += 0x19F4;
            p = q;
            if (*p == 0) {
                value = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (j = 0; j < 40; j += 5) {
                    x = m + ((k + j) & 7) * 193;
                    *b++ = D_L39_004814A8[x];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                value = buf[1];
            }
        }
        if (value != state_type) {
            {
                u8 *p = hero + i + 0x19FC;
                s32 x;
                u8 *b;
                s32 m;
                s32 k;
                s32 n;
                s32 j;

                if (*p == 0) {
                    value = 0;
                } else {
                    n = *p;
                    m = n + 1;
                    k = ((s32)p - n) & 7;
                    b = (u8 *)buf;
                    for (j = 0; j < 40; j += 5) {
                        x = m + ((k + j) & 7) * 193;
                        *b++ = D_L39_004814A8[x];
                    }
                    buf[0] ^= (u32)p;
                    buf[1] ^= buf[0];
                    value = buf[1];
                }
            }
            age += value;
            i++;
        } else {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00637120 */
