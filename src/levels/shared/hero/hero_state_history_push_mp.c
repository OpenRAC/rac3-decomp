#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00635DE8 */
typedef union HeroHistoryDecodeBuf {
    u8 b[8];
    u32 w[2];
} HeroHistoryDecodeBuf;

extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u8 hero_history_decode_table[];
extern u8 hero_history_spare_handle[];
__asm__(".extern D_L39_0024B9C8, 16");
extern u32 mp_menu_frame_count;

/* Takes a new slot for a handle in the `hero_value_decode_table` pool before a write: a zero handle gets
   the next unused one, otherwise it is swapped with the spare byte. */
static __inline__ void PrepD_00635DE8(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old;
    }
}

/* Takes a new slot for a handle in the `hero_history_decode_table` pool before a write: a zero handle gets
   the next unused one, otherwise it is swapped with the spare byte. */
static __inline__ void PrepC_00635DE8(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++hero_history_decode_table[0];
    } else {
        old = *handle;
        *handle = hero_history_spare_handle[0];
        hero_history_spare_handle[0] = old;
    }
}

/* Reads the scrambled value behind a handle from the `hero_value_decode_table` pool; a zero handle reads as
   0. */
static __inline__ s32 DecD_00635DE8(u8 *handle) {
    HeroHistoryDecodeBuf buf;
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
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Reads the scrambled value behind a handle from the `hero_history_decode_table` pool; a zero handle reads as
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
        *b++ = hero_history_decode_table[x];
    }
    buf[0] ^= (u32)p;
    buf[1] ^= buf[0];
    return buf[1];
}

/* Stores value scrambled in the `hero_value_decode_table` pool and updates the handle at handle. */
static __inline__ void SetD_00635DE8(u8 *handle, s32 value) {
    u8 *hk = handle;
    HeroHistoryDecodeBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    PrepD_00635DE8(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = value ^ key;
    m = *handle + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Stores value scrambled in the `hero_history_decode_table` pool and updates the handle at handle. */
static __inline__ void SetC_00635DE8(u8 *handle, s32 value) {
    u8 *hk = handle;
    HeroHistoryDecodeBuf buf;
    u32 key;
    s32 x;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    PrepC_00635DE8(handle);
    key = ((u32 *)hero_history_decode_table)[((u32)hk * mp_menu_frame_count) % 386];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = value ^ key;
    m = *handle + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        x = m + ((k + i) & 7) * 193;
        hero_history_decode_table[x] = *d++;
    }
}

/* Copies the value behind handle src to handle dst, both in the `hero_history_decode_table` pool. */
static __inline__ void CopyC_00635DE8(u8 *dst, u8 *src) {
    SetC_00635DE8(dst, DecC_00635DE8(src));
}

/* Copies the value behind handle src to handle dst, both in the `hero_value_decode_table` pool. */
static __inline__ void CopyD_00635DE8(u8 *dst, u8 *src) {
    SetD_00635DE8(dst, DecD_00635DE8(src));
}

/* Adds 1 to the value behind a handle in the `hero_value_decode_table` pool. */
static __inline__ void IncD_00635DE8(u8 *handle) {
    SetD_00635DE8(handle, DecD_00635DE8(handle) + 1);
}

/* Records the hero's current state in his history: shifts the 8 saved states, state types and
   state timers down, stores the current ones in front, and updates the previous and
   second-previous state fields. */
void hero_state_history_push_mp(struct MpHero *ratchet) {
    s32 count;
    s32 shift_count;
    s32 i;
    s32 max_entries = 8;

    count = DecD_00635DE8(ratchet->unk_1A04);
    shift_count = (count < max_entries) ? count : max_entries - 1;
    for (i = shift_count - 1; i >= 0; i--) {
        CopyC_00635DE8((u8 *)&ratchet->unk_19EC[1] + i, (u8 *)ratchet->unk_19EC + i);
        CopyC_00635DE8((u8 *)&ratchet->unk_19F4[1] + i, (u8 *)ratchet->unk_19F4 + i);
        CopyC_00635DE8((u8 *)&ratchet->unk_19FC[1] + i, (u8 *)ratchet->unk_19FC + i);
    }
    SetC_00635DE8(ratchet->unk_19EC, DecD_00635DE8(&ratchet->state));
    SetC_00635DE8(ratchet->unk_19F4, DecD_00635DE8(ratchet->state_type));
    SetC_00635DE8(ratchet->unk_19FC, ratchet->state_timer);
    IncD_00635DE8(ratchet->unk_1A04);
    if (DecD_00635DE8(ratchet->unk_1A04) > max_entries) {
        SetD_00635DE8(ratchet->unk_1A04, max_entries);
    }
    CopyD_00635DE8(ratchet->prev_state2, ratchet->prev_state);
    CopyD_00635DE8(ratchet->prev_state_type2, ratchet->prev_state_type);
    SetD_00635DE8(ratchet->prev_state_timer, ratchet->state_timer);
    CopyD_00635DE8(ratchet->prev_state, &ratchet->state);
    CopyD_00635DE8(ratchet->prev_state_type, ratchet->state_type);
}
/* localdecomp:end func_L39_00635DE8 */

/* localdecomp:start func_L39_00636F30 */

/* Returns 1 if the hero was in the given state within the last max_frames frames, by walking the
   history newest first and adding up the frames each entry lasted; else 0. */
s32 hero_recent_state_mp(struct MpHero *ratchet, s32 state, s32 max_frames) {
    u32 buf[2];
    s32 i;
    s32 age;
    s32 count;
    s32 value;

    i = 0;
    age = ratchet->state_timer;
    for (;;) {
        {
            u8 *p = ratchet->unk_1A04;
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
                    *b++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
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
            u8 *q = (u8 *)(i + (s32)ratchet);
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
                    *b++ = hero_history_decode_table[x];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                value = buf[1];
            }
        }
        if (value != state) {
            {
                u8 *p = (u8 *)ratchet + i + 0x19FC;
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
                        *b++ = hero_history_decode_table[x];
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

/* Returns 1 if the hero was in the given state type within the last max_frames frames, by
   walking the history newest first and adding up the frames each entry lasted; else 0. */
s32 hero_recent_state_type_mp(struct MpHero *ratchet, s32 state_type, s32 max_frames) {
    u32 buf[2];
    s32 i;
    s32 age;
    s32 count;
    s32 value;

    i = 0;
    age = ratchet->state_timer;
    for (;;) {
        {
            u8 *p = ratchet->unk_1A04;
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
                    *b++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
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
            u8 *q = (u8 *)(i + (s32)ratchet);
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
                    *b++ = hero_history_decode_table[x];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                value = buf[1];
            }
        }
        if (value != state_type) {
            {
                u8 *p = (u8 *)ratchet + i + 0x19FC;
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
                        *b++ = hero_history_decode_table[x];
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
