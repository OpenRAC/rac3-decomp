#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_core_records.h"
#include "structs/shared_hero_records.h"

/*
 * NTSC-U version of `hero_remote_sync_mp` in src/levels/shared/hero/hero_remote_camera_mp.c: 60 Hz
 * timer limits and turn rates, core callee at 0x19B5B8.
 */
/* localdecomp:start func_L39_00661E88 */
#include "vu0.h"

typedef union HeroRemoteSyncDecodeBuf {
    u8 b[8];
    u32 w[2];
} HeroRemoteSyncDecodeBuf;

extern s32 D_001D5A1C_sda;
extern u8 hero_value_decode_table_us[];
extern void copy_memory_aligned_us(void *, void *, s32);
extern void unpack_angles_mp(void *, void *);
extern s32 hero_recent_state_mp(struct FlagRecord *, s32, s32);
extern f32 angle_between_us(f32, f32);
extern void mat3_from_euler_vu0_us(f32 *, f32 *);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern s32 points_within_radius(f32, void *, void *);
extern void hero_place_mp_us(void *, void *, void *, s32, s32, s32, s32);
extern void net_advance_player_state_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ u8 *unk_98;
} HeroRemoteSyncMpData;

typedef struct {
    /* 0x000 */ u8 pad_00[0xC44];
    /* 0xC44 */ u8 *unk_C44;
} FlagRecordUnk2558;



static __inline__ u32 decode_00661E88(u8 *p) {
    HeroRemoteSyncDecodeBuf buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

static __inline__ void set_00661E88(vu0_v4 *d, f32 *s) {
    d->x = s[0];
    d->y = s[1];
    d->z = s[2];
    ((s32 *)d)[3] = 0;
}

static __inline__ s32 flag_00661E88(struct FlagRecord *o, u32 st) {
    u8 r;

    if (o->unk_2530 != 0) {
        r = 0;
        if (((u8 *)o->unk_2530)[0x27B] != 0 && (decode_00661E88(o->unk_19E4) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

/* Keeps a remote player in step with his network packets: notes where he was, reads the next
   packet's position and state, changes his state or facing to match, sets up the position
   correction, fires any queued placement event and advances the packet frame. */
void hero_remote_sync_mp_us(struct FlagRecord *o) {
    struct NetRecord *a = o->unk_2558;
    u8 *q = a->unk_C44;
    u8 *t;
    struct HeroRemoteSyncNextPacket *r;
    s32 idx;

    if (q != 0 && (a->unk_C42 == 0 || D_001D5A1C_sda - a->unk_C3C >= a->unk_C41)) {
        t = q;
    } else {
        t = 0;
    }
    if (t == 0) {
        return;
    }
    idx = ((u8 *)o->unk_2558)[0xC31];
    if (idx == 2) {
        o->unk_4D40 = o->unk_A0;
        o->unk_4D70 = o->unk_B0;
        o->unk_4D24 = decode_00661E88(o->unk_19E4);
        o->unk_4D88 = t[0x16];
        {
            HeroRemoteSyncMpData *c = ((FlagRecordUnk2558 *)o->unk_2558)->unk_C44;

            r = 0;
            if (c != 0) {
                r = c->unk_98;
            }
        }
        if (r == 0) {
            goto end;
        }
        if (((u8 *)r)[0x16] != (t[0x16] + 1) % 256) {
            goto end;
        }
        {
            vu0_v4 v __attribute__((aligned(16)));
            f32 f;

            ((s32 *)&v)[3] = 0;
            if (r->unk_14 & 0x1000000) {
                u8 id = r->next_state;

                copy_memory_aligned_us(&v, (u8 *)r + 0x6D, 12);
                if (decode_00661E88(o->unk_19E4) == id) {
                    goto copy;
                }
                if (id != 0) {
                    if ((decode_00661E88(o->unk_19E6) ^ 0x14) != 0) {
                        goto copy;
                    }
                    if (id == 0x76) {
                        goto copy;
                    }
                }
                if ((decode_00661E88(o->unk_19E4) ^ 0x37) == 0) {
                    goto copy;
                }
                if (id == 0x37) {
                    goto copy;
                }
                if ((decode_00661E88(o->unk_19E4) ^ 0x66) == 0) {
                    goto copy;
                }
                if (id == 0x16) {
                    goto copy;
                }
                if (id == 0x2B) {
                    goto copy;
                }
                if ((decode_00661E88(o->unk_19E4) ^ 0x8F) == 0) {
                    goto copy;
                }
                if ((decode_00661E88(o->unk_19E4) ^ 0x8E) == 0) {
                    goto copy;
                }
                if ((decode_00661E88(o->unk_19E4) ^ 0x22) == 0) {
                    goto copy;
                }
                if ((decode_00661E88(o->unk_19E4) ^ 0x31) == 0 && o->unk_2F0 < 501) {
                    goto copy;
                }
                {
                    u8 found = flag_00661E88(o, 0x31);
                    if (found) {
                        goto copy;
                    }
                }
                if (hero_recent_state_mp(o, 0x8F, 10)) {
                    goto copy;
                }
                if ((decode_00661E88(o->unk_19E4) ^ 0x16) == 0 && o->unk_2F0 < 38) {
                    goto copy;
                }
                if ((decode_00661E88(o->unk_19E6) ^ 0x14) == 0 && o->unk_2F0 < 211) {
                    goto copy;
                }
                (*(void (**)(void *, s32, s32, s32, s32))(o->unk_14 + 0x34))(o, id, 1, 1, 1);
copy:
                {
                vu0_v4 w __attribute__((aligned(16)));
                s32 b4;

                copy_memory_aligned_us(&b4, r->unk_68, 4);
                unpack_angles_mp(&w, &b4);
                ((s32 *)&w)[3] = 0;
                if ((decode_00661E88(o->unk_19E6) ^ 0xE) != 0 &&
                    angle_between_us(o->unk_B0.z, ((f32 *)&w)[2]) > 229.18311f) {
                    vu0_v4 n[3];

                    o->unk_FD0 = ((f32 *)&w)[2];
                    mat3_from_euler_vu0_us((f32 *)n, (f32 *)&w);
                    o->unk_FC0 = n[0];
                    hero_turn_towards_mp_us(o, 0, 0.2f, 0.45f, 0.40724349f);
                }
                }
            } else {
                ((f32 *)&v)[0] = r->unk_10 * 0.015625f;
                ((f32 *)&v)[1] = r->unk_12 * 0.015625f;
                ((f32 *)&v)[2] = (u16)r->unk_14 * 0.015625f;
            }
            f = 0.3f;
            if (r->unk_14 & 0x1000000) {
                f = 0.2f;
            }
            vec_sub_ab(&o->unk_4D50, &o->unk_4D30, &v);
            if ((decode_00661E88(o->unk_19E6) ^ 0xE) != 0) {
                if (points_within_radius(f, &o->unk_A0, &v) == 0) {
                    o->unk_4D23 = 4;
                    vec_sub_ab(&o->unk_4D50, &o->unk_4D30, &o->unk_4D40);
                    goto end;
                }
            }
            if ((decode_00661E88(o->unk_19E6) ^ 0xE) != 0) {
                o->unk_4D23 = 0;
            }
        }
    }
end:
    if (idx >= o->unk_255F && o->unk_255E == t[0x16]) {
        if (decode_00661E88(o->unk_19E4) != o->unk_255D) {
            vu0_v4 v0 __attribute__((aligned(16)));
            vu0_v4 v1 __attribute__((aligned(16)));

            set_00661E88(&v0, (f32 *)o->unk_2560);
            set_00661E88(&v1, (f32 *)o->unk_256C);
            if (o->unk_255D != 0x76) {
                if (o->unk_255D != 0x39 ||
                    ((decode_00661E88(o->unk_19E4) ^ 0x8F) != 0 && (decode_00661E88(o->unk_19E4) ^ 0x39) != 0 &&
                     (decode_00661E88(o->unk_19E7) ^ 0x8F) != 0)) {
                    hero_place_mp_us(o, &v0, &v1, o->unk_255D, 0, 0, 0);
                }
            }
        }
        o->unk_255D = 0;
        o->unk_255F = 0xFF;
    }
    ((u8 *)o->unk_2558)[0xC31]++;
    if (((u8 *)o->unk_2558)[0xC31] == 4) {
        net_advance_player_state_us(o->unk_2558);
        if (++o->unk_4D22 >= 11) {
            o->unk_4D20 = 1;
        }
    }
}
/* localdecomp:end func_L39_00661E88 */
