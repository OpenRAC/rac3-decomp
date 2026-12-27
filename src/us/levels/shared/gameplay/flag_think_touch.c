#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/*
 * NTSC-U version of `flag_think_touch` in src/levels/shared/gameplay/flag_event_pending_pickup.c:
 * the hero +0x350 threshold is 0xB5 instead of 0x97, frame counter `net_time_us`.
 */
/* localdecomp:start func_L40_0042FB80 */
extern f32 vec_distance_squared(void *, void *);
extern s32 flag_event_pending_pickup(s32 a0);
extern void flag_event_send_pickup(s32 a0, s32 a1);
extern s32 flag_event_pending_return(s32 a0);
extern void flag_event_send_return(s32 a0, s32 a1, u8 a2);
extern s32 flag_is_at_home(void *arg0);
extern u8 scramble_table_us[];
extern u8 *mp_player_table_us[8] __attribute__((section(".sdata")));
extern s32 net_time_us[];
extern f32 ctf_flag_touch_radius_us;

static __inline__ s32 decode_0042FB80(u8 *key)
{
    union {
        u8 bytes[8];
        u32 words[2];
    } value;
    u8 *out;
    s32 step;
    s32 index;
    s32 base;

    if (*key == 0) {
        return 0;
    }
    out = value.bytes;
    step = 0;
    index = *key + 1;
    base = ((s32)key - *key) & 7;
    do {
        *out++ = scramble_table_us[index + ((base + step) & 7) * 255];
        step += 5;
    } while (step < 40);
    value.words[0] ^= (u32)key;
    value.words[1] ^= value.words[0];
    return value.words[1];
}

static __inline__ s32 ignored_0042FB80(struct MpPlayerTableRecord *o, u32 st)
{
    u8 r;

    if (o->unk_2530 != 0) {
        r = 0;
        if (((u8 *)o->unk_2530)[0x27B] != 0 && (decode_0042FB80(o->unk_19E4) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

/* The flag's touch check, run in state 1 (on the ground or at home) when skip is 0: once 1500 ms
   have passed since its last event (and 40000 ms away from home returns it by
   flag_event_send_return) it scans the eight players: a living player (+0x19E6 is not 0x14,
   +0x350 at least 0xb5) who is on foot, not in vehicle state 0x31 and not riding a class 0x10C3
   moby, within range `ctf_flag_touch_radius`, takes the flag when on the other team
   (flag_event_send_pickup), or returns it when on its team and the flag is away from home
   (flag_event_send_return). @param flag the flag moby @param skip non-zero to do nothing @return
   0 */
s32 flag_think_touch_us(struct Moby *o, s32 mode)
{
    struct FlagVars *p = o->pvar;
    struct MpPlayerTableRecord *hero;
    struct Moby *rider;
    s32 x;
    s32 ok;
    u8 ignore;
    f32 range;

    if (mode == 0) {
        if (o->state != 1) {
            return 0;
        }
        if (!flag_event_pending_return((s32)o) && !flag_event_pending_pickup((s32)o) && net_time_us[0] > p->unk_1C + 1500) {
            ok = 1;
            if (p->unk_1C + 40000 < net_time_us[0] && !flag_is_at_home(o)) {
                flag_event_send_return((s32)o, 0, 255);
                ok = 0;
            }
            if (ok) {
                for (x = 0; x < 8; x++) {
                    hero = mp_player_table_us[x];
                    if (!hero) {
                        continue;
                    }
                    if ((decode_0042FB80(hero->unk_19E6) ^ 20) == 0) {
                        continue;
                    }
                    if (hero->unk_350 < 0xB5) {
                        continue;
                    }
                    if (hero->unk_2528) {
                        continue;
                    }
                    ignore = ignored_0042FB80(hero, 0x31);
                    if (ignore) {
                        continue;
                    }
                    rider = hero->ridden_moby;
                    if (rider && rider->oclass == 0x10C3) {
                        continue;
                    }
                    range = ctf_flag_touch_radius_us;
                    range *= range;
                    if (vec_distance_squared(&o->position, &hero->unk_A0) < range) {
                        if (hero->unk_2548 != p->unk_14) {
                            flag_event_send_pickup((s32)o, x);
                            return 0;
                        }
                        if (0.1f < vec_distance_squared(p, &o->position)) {
                            flag_event_send_return((s32)o, 0, hero->player_index);
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_0042FB80 */
