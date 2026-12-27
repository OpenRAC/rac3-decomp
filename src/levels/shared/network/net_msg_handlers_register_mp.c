#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/net_msg_handlers_register_mp.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/mp_core_records.h"
#include "structs/mp_hero.h"
#include "structs/boot_elf_records.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_006774F0 */
extern void *net_msg_handlers_mp;
__asm__(".extern D_L39_002405E8, 16");
extern void *net_msg_slot_shot_event;
__asm__(".extern D_L39_002405EC, 16");
extern void *net_msg_slot_vehicle_state;
__asm__(".extern D_L39_002405F4, 16");
extern void *net_msg_slot_kill;
__asm__(".extern D_L39_002405F8, 16");
extern void *net_msg_slot_match_state;
__asm__(".extern D_L39_002405FC, 16");
extern void *D_L39_00240604;
__asm__(".extern D_L39_00240604, 16");
extern void *net_msg_slot_player_state;
__asm__(".extern D_L39_0024060C, 16");
extern void *net_msg_slot_hero_force_state;
__asm__(".extern D_L39_00240610, 16");
extern void *net_msg_slot_moby_pvar_set;
__asm__(".extern D_L39_00240614, 16");
extern struct { void *f0; void *f4; } D_L39_00240620;
__asm__(".extern D_L39_00240620, 16");
extern void *D_L39_00240618;
__asm__(".extern D_L39_00240618, 16");
extern s32 net_msg_remote_hero_state_mp(s32, s32, s32, u8 *);
extern s32 net_msg_shot_event_mp(s32, s32, s32, void *);
extern s32 net_msg_vehicle_state_mp(s32, s32, s32, s32);
extern s32 net_msg_kill_mp(s32, s32, s32, void *);
extern s32 net_msg_match_state_mp(s32, s32, s32, void *);
extern s32 net_msg_receive(s32, s32, s32, s32 *);
extern s32 net_msg_player_state_mp(s32, s32, void *, struct SoundGroupVolumesRecord *);
extern s32 net_msg_hero_force_state_mp(s32, s32, s32, void *);
extern s32 net_msg_moby_pvar_set_mp(s32, s32, s32, void *);
extern s32 net_msg_weapon_event_mp(s32, s32, s32, void *);
extern void quick_select_screen_post_draw(void);
extern s32 net_msg_hero_push_mp(s32, s32, s32, void *);
/* Fills the table of network message handlers at `net_msg_handlers_mp` with this level's handlers. Each
   handler returns the number of message bytes it used. */
void net_msg_handlers_register_mp(void) {
    net_msg_handlers_mp = net_msg_remote_hero_state_mp;
    net_msg_slot_shot_event = net_msg_shot_event_mp;
    net_msg_slot_vehicle_state = net_msg_vehicle_state_mp;
    net_msg_slot_kill = net_msg_kill_mp;
    net_msg_slot_match_state = net_msg_match_state_mp;
    D_L39_00240604 = net_msg_receive;
    net_msg_slot_player_state = net_msg_player_state_mp;
    net_msg_slot_hero_force_state = net_msg_hero_force_state_mp;
    net_msg_slot_moby_pvar_set = net_msg_moby_pvar_set_mp;
    D_L39_00240620.f0 = net_msg_weapon_event_mp;
    D_L39_00240618 = quick_select_screen_post_draw;
    D_L39_00240620.f4 = net_msg_hero_push_mp;
}
/* localdecomp:end func_L39_006774F0 */

/* localdecomp:start func_L39_006775B8 */
__asm__(".extern D_L39_002405E8, 16");

/* Clears all 16 entries of the network message handler table. */
void net_msg_handlers_clear_mp(void) {
    s32 i;
    for (i = 15; i >= 0; i--) {
        (&net_msg_handlers_mp)[i] = 0;
    }
}
/* localdecomp:end func_L39_006775B8 */

/* localdecomp:start func_L39_006775E8 */
/* shaped after `wrench_sync_anim_mp` in L39_005598D8.c (same 0x19E4 check-byte scramble) */
extern u8 hero_value_decode_table[];
extern struct MpHero *mp_player_get(s32);
extern void copy_memory_aligned(void *, void *, s32);

/*
 * Network message handler (28 bytes, byte 0 is the player index): if that player is a live remote
 * player, copies the message to the hero.
 */
s32 net_msg_remote_hero_state_mp(s32 a0, s32 a1, s32 a2, u8 *msg) {
    struct MpHero *ratchet;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;

    ratchet = mp_player_get(*msg);
    is_remote = 0;
    if (ratchet != 0) {
        u32 buf[2];
        u8 *b;
        p = &ratchet->state;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            life_state = buf[1];
        }
        if ((life_state ^ 0x92) != 0) {
            struct NetRecord *q = (struct NetRecord *)ratchet->net_data;
            if (q != 0) {
                if (q->unk_04 != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        copy_memory_aligned(ratchet->unk_255C, msg, 28);
    }
    return 28;
}
/* localdecomp:end func_L39_006775E8 */

/* localdecomp:start func_L39_006776D8 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 remote_time;
    s32 shooter_id;
    s32 target_id;
    s32 remote_id;
    u8 kind;
    u8 pad[3];
} NetShotEventMsg;
extern void mine_event_apply(void *);
extern void shot_event_add(s32, s32, s32, s32, s32, s32, s32, void *);
/* Network message handler (32 bytes) for something fired or spawned: type 13 is passed on as a
   shot event, any other type goes to `shot_event_add` with fields of the message. */
s32 net_msg_shot_event_mp(s32 a0, s32 a1, s32 a2, void *msg) {
    NetShotEventMsg event;
    copy_memory_aligned(&event, msg, 32);
    if (event.kind == 13) {
        mine_event_apply(&event);
    } else {
        shot_event_add(event.shooter_id, event.target_id, event.kind, 0, event.remote_id, event.remote_time, 0, &event);
    }
    return 32;
}
/* localdecomp:end func_L39_006776D8 */

/* localdecomp:start func_L39_00677740 */
/* same check-byte scramble as `net_msg_remote_hero_state_mp` */
extern struct MpHero *mp_player_find_by_client(void *, s32);
extern s32 pad_history_unpack(s32, void *);
extern void net_queue_player_state(void *, void *);

/* Network message handler for a remote player's state update. Copies the message first if it is
   unaligned, finds the player, decodes the variable part and queues it on the player's network
   record. Returns the message length, which depends on the payload and one flag bit. */
s32 net_msg_player_state_mp(s32 a0, s32 a1, void *a2, struct SoundGroupVolumesRecord *msg) {
    u8 buf[0x98];
    struct MpHero *ratchet;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;
    s32 length = 0x18;

    if ((u32)msg & 3) {
        copy_memory_aligned(buf, msg, 0x98);
        msg = (struct SoundGroupVolumesRecord *)buf;
    }
    ratchet = mp_player_find_by_client(a2, ((u32)(msg)->unk_14 >> 25) & 1);
    is_remote = 0;
    if (ratchet != 0) {
        u32 sb[2];
        u8 *b;
        p = &ratchet->state;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            life_state = sb[1];
        }
        if ((life_state ^ 0x92) != 0) {
            s32 *q = (s32 *)ratchet->net_data;
            if (q != 0) {
                if (q[1] != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        void *q = (void *)ratchet->net_data;
        s32 r = pad_history_unpack((u32)(msg)->unk_14 >> 28, (u8 *)msg + 0x18);
        length = r + 0x18;
        if (msg->unk_14 & 0x1000000) {
            length = r + 0x29;
        }
        net_queue_player_state(q, msg);
    }
    return length;
}
/* localdecomp:end func_L39_00677740 */

/* localdecomp:start func_L39_006778A0 */
/* same check-byte scramble as `net_msg_remote_hero_state_mp` */
extern u8 *mp_player_objects[];


/*
 * Network message handler (32 bytes, byte 0 is the player index): for a live remote player, stores
 * the message in the network record and sets flag 2.
 */
s32 net_msg_hero_force_state_mp(s32 a0, s32 a1, s32 a2, void *msg) {
    struct MpHero *ratchet;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;

    ratchet = mp_player_objects[*(u8 *)msg];
    is_remote = 0;
    if (ratchet != 0) {
        u32 sb[2];
        u8 *b;
        p = &ratchet->state;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            life_state = sb[1];
        }
        if ((life_state ^ 0x92) != 0) {
            struct NetRecord *q = (struct NetRecord *)ratchet->net_data;
            if (q != 0) {
                if (q->unk_04 != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        ((MpHeroNetData *)ratchet->net_data)->unk_1AC |= 2;
        copy_memory_aligned(ratchet->net_data + 0x1D0, msg, 0x20);
    }
    return 32;
}
/* localdecomp:end func_L39_006778A0 */

/* localdecomp:start func_L39_006779A8 */
extern u8 *mp_moby_instances;
extern void copy_memory_aligned(void *dst, void *src, s32 n);
/* Network message handler (8 bytes: moby index, value): stores the value in the first word of
   that moby's pvars if it still holds -1 and the moby is not deleted. */
s32 net_msg_moby_pvar_set_mp(s32 a0, s32 a1, s32 a2, void *msg) {
    s32 buf[2];
    struct Moby *moby;
    struct NetMsgMobyPvarVars *pvars;
    copy_memory_aligned(buf, msg, 8);
    if (buf[0] >= 0) {
        moby = mp_moby_instances + (buf[0] << 8);
        if (moby != 0 && moby->state != 254 && moby->state != 253) {
            pvars = moby->pvar;
            if (pvars != 0 && pvars->unk_00 == -1) {
                pvars->unk_00 = buf[1];
            }
        }
    }
    return 8;
}
/* localdecomp:end func_L39_006779A8 */

/* localdecomp:start func_L39_00677A20 */
/* same check-byte scramble as `net_msg_remote_hero_state_mp` */
typedef struct {
    s16 gadget_id;
    u8 unk_02;
    u8 type;
    s32 time;
    u8 pad[28];
} NetWeaponEventMsg;
extern u8 *mp_player_objects_00677A20[16] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_00677A20, 64");
extern void gadget_event_add(u8 *, s32, s32, s32, s32, void *);

/* Network message handler (36 bytes) for a remote player's weapon action: queues it on that
   player's weapon state. */
s32 net_msg_weapon_event_mp(s32 a0, s32 a1, s32 a2, void *msg) {
    NetWeaponEventMsg event;
    struct MpHero *ratchet;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;
    s32 player_index;

    ((void *(*)(void *, void *, s32))copy_memory_aligned)(&event, msg, 36);
    player_index = event.unk_02 & 0xF;
    ratchet = mp_player_objects_00677A20[player_index];
    is_remote = 0;
    if (ratchet != 0) {
        u32 sb[2];
        u8 *b;
        p = &ratchet->state;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            life_state = sb[1];
        }
        if ((life_state ^ 0x92) != 0) {
            struct NetRecord *q = (struct NetRecord *)ratchet->net_data;
            if (q != 0) {
                if (q->unk_04 != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        gadget_event_add(mp_player_objects_00677A20[player_index] + 0x1A40, event.type, event.time, event.gadget_id, 0, &event);
    }
    return 36;
}
/* localdecomp:end func_L39_00677A20 */

/* localdecomp:start func_L39_00677B40 */
extern void vehicle_receive_state(void *a0);
/* Network message handler (36 bytes): when the low nibble of byte 31 is 3, passes the message to
   `vehicle_receive_state`. */
s32 net_msg_vehicle_state_mp(s32 a0, s32 a1, s32 a2, s32 msg) {
    u8 event[36];
    ((void (*)(void *a0, s32 a1, s32 a2))copy_memory_aligned)(event, msg, 36);
    if ((event[31] & 0xF) == 3) {
        vehicle_receive_state(event);
    }
    return 36;
}
/* localdecomp:end func_L39_00677B40 */

/* localdecomp:start func_L39_00677B88 */
extern void mp_kill_record(void *);
/* Network message handler (12 bytes): passes the message to `mp_kill_record`, which updates the
   per-player match counters. */
s32 net_msg_kill_mp(s32 a0, s32 a1, s32 a2, void *msg) {
    u8 event[12];
    copy_memory_aligned(event, msg, 12);
    mp_kill_record(event);
    return 12;
}
/* localdecomp:end func_L39_00677B88 */

/* localdecomp:start func_L39_00677BB8 */
/* same check-byte scramble as `net_msg_remote_hero_state_mp` */
extern void hero_push_receive_mp(void *, void *);

/* Network message handler (16 bytes, byte 13 holds the player index): for a live remote player,
   adds the message's vector to the player's pending push (`hero_push_receive_mp`). */
s32 net_msg_hero_push_mp(s32 a0, s32 a1, s32 a2, void *msg) {
    u8 event[16];
    struct MpHero *ratchet;
    u8 *p;
    s32 life_state;
    s16 is_remote;
    s32 i;
    long t;

    copy_memory_aligned(event, msg, 16);
    ratchet = mp_player_objects[event[13] & 0xF];
    is_remote = 0;
    if (ratchet != 0) {
        u32 sb[2];
        u8 *b;
        p = &ratchet->state;
        life_state = 0;
        t = *p;
        if (t != 0) {
            s32 m;
            s32 k;
            s32 n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)sb;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            sb[0] ^= (u32)p;
            sb[1] ^= sb[0];
            life_state = sb[1];
        }
        if ((life_state ^ 0x92) != 0) {
            struct NetRecord *q = (struct NetRecord *)ratchet->net_data;
            if (q != 0) {
                if (q->unk_04 != 0) {
                    is_remote++;
                }
            }
        }
    }
    if ((u8)is_remote) {
        hero_push_receive_mp(ratchet, event);
    }
    return 16;
}
/* localdecomp:end func_L39_00677BB8 */

/* localdecomp:start func_L39_00677CB8 */
extern void mp_match_state_receive(void *);
/* Network message handler (104 bytes): passes the match state packet to `mp_match_state_receive`. */
s32 net_msg_match_state_mp(s32 a0, s32 a1, s32 a2, void *msg) {
    u8 packet[104];
    copy_memory_aligned(packet, msg, 104);
    mp_match_state_receive(packet);
    return 104;
}
/* localdecomp:end func_L39_00677CB8 */
