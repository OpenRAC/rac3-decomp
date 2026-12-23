#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_remote_force_state_mp.h"

typedef struct GuberEvent { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct GuberEvent *next; } GuberEvent;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} GuberEventHeader;

/* localdecomp:start func_L39_00665C18 */
/* Sets the held flag of hand slot a1 according to whether the pad is holding that slot's button. */
void hero_hand_slot_update_held_mp(u8 *ratchet, s32 slot) {
    s32 slot_offset = slot * 0x50;
    if (*(u32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & *(u32 *)(ratchet + slot_offset + 0x460)) {
        ratchet[slot_offset + 0x458] = 1;
    } else {
        ratchet[slot_offset + 0x458] = 0;
    }
}
/* localdecomp:end func_L39_00665C18 */

/* localdecomp:start func_L39_00665C50 */
#include "vu0.h"

extern void hero_stop_motion_mp(void *);

/* Runs a reset method on a remote hero, then drops any position correction still in progress. */
void hero_remote_stop_motion_mp(u8 *ratchet)
{
    hero_stop_motion_mp(ratchet);
    ratchet[0x4D21] = 0;
    qzero(ratchet + 0x4D50);
    ratchet[0x4D23] = 0;
}
/* localdecomp:end func_L39_00665C50 */

/* localdecomp:start func_L39_00665C80 */
/* Returns 1 if a remote hero has state 23 queued, or the last state received for him is 23, 24
   or 25. */
s32 hero_remote_in_state_23_to_25_mp(u8 *ratchet) {
    if ((ratchet[9567] != 255 && ratchet[9565] == 23) || (u32)(*(s32 *)(ratchet + 19852) - 23) < 3) return 1;
    return 0;
}
/* localdecomp:end func_L39_00665C80 */

/* localdecomp:start func_L39_00665CC0 */
/* Returns 1 if a remote hero has state 57 queued, or the last state received for him is k. */
s32 hero_remote_state_incoming_mp(u8 *ratchet, s32 state) {
    if ((ratchet[9567] != 255 && ratchet[9565] == 57) || state == *(s32 *)(ratchet + 19852)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00665CC0 */

/* localdecomp:start func_L39_00665CF8 */
extern u8 hero_value_decode_table[];
extern void hero_reset_collision_mp(u8 *);
extern void hero_find_aim_target_mp(u8 *, s32);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);

/* Forces a remote hero into the received state cmd. It only does so while he is still in the
   state recorded with the packet and that state may be interrupted (0x90, 0x7E, 0x7A or 0x76,
   the first three only after a set time). */
void hero_remote_force_state_mp(u8 *ratchet, s32 new_state) {
    u32 buf[2];
    s32 x1, x2, x3, x4, x5, x6, x7;
    u8 recorded_state = ratchet[0x4D24];

    {
        u8 *p = ratchet + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x1 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x1 = buf[1];
        }
    }
    if (recorded_state != x1) {
        return;
    }
    {
        u8 *p = ratchet + 0x19E6;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x2 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x2 = buf[1];
        }
    }
    if ((x2 ^ 0x14) == 0 && new_state == 0x76) {
        return;
    }
    {
        u8 *p = ratchet + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x3 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x3 = buf[1];
        }
    }
    if ((x3 ^ 0x90) == 0 && *(s32 *)(ratchet + 0x2F0) >= 0x7E) {
        goto act;
    }
    {
        u8 *p = ratchet + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x4 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x4 = buf[1];
        }
    }
    if ((x4 ^ 0x7E) == 0 && *(s32 *)(ratchet + 0x2F0) >= 0xB) {
        goto act;
    }
    {
        u8 *p = ratchet + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x5 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x5 = buf[1];
        }
    }
    if ((x5 ^ 0x7A) == 0 && *(s32 *)(ratchet + 0x2F0) >= 0xB) {
        goto act;
    }
    {
        u8 *p = ratchet + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x6 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x6 = buf[1];
        }
    }
    if ((x6 ^ 0x76) != 0) {
        return;
    }
act:
    {
        u8 *p = ratchet + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x7 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x7 = buf[1];
        }
    }
    if ((x7 ^ 0x7E) == 0) {
        hero_reset_collision_mp(ratchet);
    }
    if (new_state == 0x2B) {
        hero_find_aim_target_mp(ratchet, 1);
    }
    hero_place_mp(ratchet, ratchet + 0x4D30, ratchet + 0x4D60, new_state, 0, 0, 0);
}
/* localdecomp:end func_L39_00665CF8 */


/* localdecomp:start func_L39_00666160 */
typedef int u128_666160 __attribute__((mode(TI)));
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_speeds[][8];
extern s32 net_time_l39[];
extern s32 mp_score_table[];
extern void hero_respawn_mp(u8 *);
extern void vehicle_remove_driver(void *, u8 *, s32);
extern void vehicle_remove_gunner(void *, u8 *, s32);
extern void hero_play_sound_mp(u8 *, s32, s32);

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline s32 dec_666160(u8 *scrambled) {
    u32 work[2];
    s32 i;
    u8 *out_byte;
    s32 m, k, index;
    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    m = index + 1;
    k = ((s32)scrambled - index) & 7;
    out_byte = (u8 *)work;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    work[0] ^= (u32)scrambled;
    work[1] ^= work[0];
    return work[1];
}

/* Returns 1 when the hero has a camera whose byte at +0x27B is set and his state is st. */
static inline s32 chk_666160(u8 *ratchet, u32 state) {
    u8 matches;

    if (*(u8 **)(ratchet + 0x2530) != 0) {
        matches = 0;
        if ((*(u8 **)(ratchet + 0x2530))[0x27B] != 0 && (dec_666160(ratchet + 0x19E4) ^ state) == 0) {
            matches |= 1;
        }
    } else {
        matches = 0;
    }
    return matches;
}

/* Applies the event and settings data received for a remote player: his camera settings, then a
   queued placement (probably a respawn) with its position, rotation, state and vehicle exit,
   then a due history entry. Holds him flagged and does nothing else when his data is long out of
   date late in a match. */
void hero_remote_apply_events_mp(u8 *ratchet) {
    s32 event_frame;
    u8 *info = *(u8 **)(*(u8 **)(ratchet + 0x2558) + 4);
    u8 *net_data;
    u8 *event;
    f32 placement[8];
    s32 i;
    s32 vehicle_mode;
    s32 packet_frame;
    s32 *invert_y, *invert_x, *speeds;
    f32 *pa, *pb;

    if (info == 0) {
        return;
    }
    i = 0;
    speeds = (s32 *)(info + 0x70);
    invert_x = (s32 *)(info + 0x64);
    invert_y = (s32 *)(info + 0x58);
    do {
        net_camera_invert_y[i][*(s32 *)(ratchet + 0x2544)] = *invert_y++;
        net_camera_invert_x[i][*(s32 *)(ratchet + 0x2544)] = *invert_x++;
        net_camera_speeds[i][*(s32 *)(ratchet + 0x2544)] = *speeds++;
        i++;
    } while (i < 3);
    if (mp_score_table[1] > 0 && mp_score_table[1] + 30000 < net_time_l39[0]
        && *(s32 *)(*(u8 **)(*(u8 **)(ratchet + 0x2558) + 4) + 0x4C) < net_time_l39[0] - 7200) {
        if (!(*(s32 *)(ratchet + 0x4D84) & 1)) {
            *(s32 *)(ratchet + 0x4D84) |= 1;
        }
        return;
    }
    *(s32 *)(ratchet + 0x4D84) &= ~1;
    net_data = *(u8 **)(ratchet + 0x2558);
    event = net_data + 0x1D0;
    if (*(s32 *)(net_data + 0x1AC) & 2) {
        packet_frame = *(s32 *)(net_data + 0xC34);
        event_frame = event[3];
        if (packet_frame >= event_frame || packet_frame + 100 < event_frame) {
        *(u32 *)(net_data + 0x1AC) &= ~2;
        ratchet[0x1A15] = event[1];
        pa = (f32 *)(net_data + 0x1D4);
        pb = (f32 *)(net_data + 0x1E0);
        placement[0] = pa[0];
        placement[1] = pa[1];
        placement[2] = pa[2];
        placement[3] = 1.0f;
        placement[4] = pb[0];
        placement[5] = pb[1];
        placement[6] = pb[2];
        *(s32 *)&placement[7] = 0;
        if (event[0x1E]) {
            hero_respawn_mp(ratchet);
        }
        vehicle_mode = *(s32 *)(ratchet + 0x254C);
        if (vehicle_mode == 5 || vehicle_mode == 3) {
            vehicle_remove_driver(*(void **)(ratchet + 0x2528), ratchet, 1);
        } else if (vehicle_mode == 6 || vehicle_mode == 4) {
            vehicle_remove_gunner(*(void **)(ratchet + 0x2528), ratchet, 1);
        }
        if (*(s16 *)(event + 0x1C) == 0x31 && (u8)chk_666160(ratchet, 0x31)) {
            hero_place_mp(ratchet, placement, placement + 4, *(s16 *)(event + 0x1C), 0, event[2], 0);
            ratchet[0x1A0A] = 1;
        } else {
            hero_place_mp(ratchet, placement, placement + 4, *(s16 *)(event + 0x1C), 0, event[2], 0);
        }
        if (event[0x1E]) {
            hero_play_sound_mp(ratchet, 0x1A, 0);
        }
        }
    }
    if (*(s32 *)(*(u8 **)(ratchet + 0x2558) + 0x16C) >= 0
        && *(s32 *)(*(u8 **)(ratchet + 0x2558) + 0x16C) <= net_time_l39[0]) {
        *(u128_666160 *)(*(u8 **)(ratchet + 0x2558) + 0x190) = *(u128_666160 *)(*(u8 **)(ratchet + 0x2558) + 0x180);
        *(s32 *)(*(u8 **)(ratchet + 0x2558) + 0x160) = *(s32 *)(*(u8 **)(ratchet + 0x2558) + 0x164);
        *(u128_666160 *)(*(u8 **)(ratchet + 0x2558) + 0x190) = *(u128_666160 *)(*(u8 **)(ratchet + 0x2558) + 0x180);
        *(u128_666160 *)(*(u8 **)(ratchet + 0x2558) + 0x180) = *(u128_666160 *)(*(u8 **)(ratchet + 0x2558) + 0x170);
        *(s32 *)(*(u8 **)(ratchet + 0x2558) + 0x164) = *(s32 *)(*(u8 **)(ratchet + 0x2558) + 0x16C) - 0xF5;
        *(s32 *)(*(u8 **)(ratchet + 0x2558) + 0x16C) = -1;
    }
    (*(void (**)(u8 *))(*(u8 **)(ratchet + 0x14) + 0xC))(ratchet);
}
/* localdecomp:end func_L39_00666160 */
