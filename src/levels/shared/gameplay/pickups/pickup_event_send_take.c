#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"

typedef union Buf_003D5840 {
    u8 b[8];
    u32 w[2];
} Buf_003D5840;

/* localdecomp:start func_L40_003D5818 */
extern void moby_guber_event_new(s32, s32, s32, s32);

/*
 * Sends the pickup moby a network event (moby_guber_event_new, kind 1, delay 0, 250 ticks) that
 * tells every console it was taken.
 * @param moby the pickup moby.
 */
void pickup_event_send_take(s32 moby) {
    moby_guber_event_new(moby, 1, 0, 250);
}
/* localdecomp:end func_L40_003D5818 */

/* localdecomp:start func_L40_003D5840 */
extern u8 scramble_table[];
extern s32 moby_has_guber_event0(u8 *);

static __inline__ u32 Dec_003D5840(u8 *q) {
    u32 b;
    u32 n;

    if (*q == 0) {
        b = 0;
    } else {
        Buf_003D5840 buf;
        u8 *dp;
        u32 a;
        s32 k;
        s32 m;
        s32 j;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        dp = buf.b;
        for (j = 0; j < 40; j += 5) {
            *dp++ = scramble_table[m + ((k + j) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
    }
    return b;
}

/*
 * Decides whether a player may take the pickup: the pickup must not be blocked
 * (`moby_has_guber_event0` is 0), and a protected (scrambled) player state value must not be 0x14
 * (the dead state; the turrets and the flag test it too), unless the player is in a vehicle that
 * has +0x27B set, where +0x19E4 xor 0x31 is tested first. Dec_003D5840 is the game's value
 * decoder: the bytes sit scattered in the table `scramble_table` and are mixed with the value's
 * own address.
 * @param player the player record (guber_find_player)
 * @param pickup the pickup moby
 * @return 1 when the player can take it.
 */
s32 pickup_player_can_take(struct MpHero *player, u8 *pickup) {
    s32 r = 0;
    struct PickupRecord *vehicle;
    u16 hit;

    if (moby_has_guber_event0(pickup) == 0) {
        vehicle = player->own_camera;
        if (vehicle != 0 && vehicle->unk_27B != 0) {
            hit = 0;
            if ((Dec_003D5840(&player->state) ^ 0x31) == 0) {
                hit++;
            }
        } else {
            hit = 0;
        }
        if ((u8)hit == 0) {
            r = (Dec_003D5840(player->state_type) != 0x14);
        }
    }
    return r;
}
/* localdecomp:end func_L40_003D5840 */

/* localdecomp:start func_L40_003D59B0 */
typedef union ScrambledValue {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} ScrambledValue;



typedef struct MpNetworkStateView {
    u8 pad0[8];
    u32 unk_08;
    u8 padC[0x128 - 0xC];
    s32 unk_128;
} MpNetworkStateView;

extern MpNetworkStateView mp_network_state_l40;
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
__asm__(".extern D_L40_00247EC8, 16");
extern u32 scramble_key_multiplier;
extern struct WeaponInfoTable weapon_info_table[];

extern void guber_event_read(void *, void *, s32);
extern struct MpHero *guber_find_player(u32);
extern void class_sound_play_mp(s32, s32, void *, s32);
extern s32 func_L01_0051D4A8(void *);
extern void mp_weapon_give(void *, s32, s32);
extern s32 hero_weapon_upgraded_mp(struct MpHero *, s32);
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void text_screen_leave_callback(s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/*
 * Handles a pickup's network event: event kind 0 reads the taker's UID (guber_event_read), finds
 * the player (guber_find_player) and adds the amount in pVar +0x1C (0 = fill to the maximum) to
 * the weapon ammo counter number pVar +0x10. The counter is a scrambled s16 at player +0x1A52 +
 * weapon, read and rewritten through the same decode and encode as hero_weapon_upgraded_mp's; the
 * weapon table `weapon_info_table` (0x80 bytes a row, +0x1E the maximum, +0x14 the icon) gives the
 * limit, and the upgraded row (byte +0x21) when the weapon is upgraded. A local taker gets the HUD
 * popup (`text_screen_leave_callback`). Then the pickup goes to state 3. Event kind 1 sends it to
 * state 1 (available again).
 * @param pickup the pickup moby
 * @param event the event being read.
 */
void ammo_pickup_net_event(struct Moby *pickup, s32 *event) {
    struct AmmoPickup2Vars *vars = pickup->pvar;
    u32 player_uid;
    struct MpHero *player;
    s32 popup_amount;
    s16 icon;

    switch (*event & 0xF) {
    case 0:
        guber_event_read(event, &player_uid, 4);
        player = guber_find_player(player_uid);
        if (player != 0) {
            if (((u32)player->collector_uid >> 28) == mp_network_state_l40.unk_08) {
                class_sound_play_mp(0, 0, pickup, 0x189C);
            }
            if (func_L01_0051D4A8(pickup) == 0) {
                mp_weapon_give(player->owned_items, vars->weapon_id, 0);
            }
            if (vars->unk_1C == 0) {
                struct WeaponInfoTable *e;
                struct WeaponInfoTable *e2;
                u16 cur;
                s32 i;
                s32 i2;

                /* item lookup */
                i = vars->weapon_id;
                if (hero_weapon_upgraded_mp(player, i)) {
                    e = weapon_info_table + weapon_info_table[i].weapon_info_index;
                } else {
                    e = &weapon_info_table[i];
                }
                /* decode the protected value */
                {
                    u8 *p;
                    u8 *q;
                    ScrambledValue buf;
                    u32 a;
                    u32 b;
                    s32 n;
                    s32 k;
                    s32 m;
                    s32 j;
                    u8 *dp;

                    p = (u8 *)(vars->weapon_id + (u32)player);
                    p += 0x1A52;
                    q = p;

                    if (*q == 0) {
                        cur = 0;
                    } else {
                        n = *q;
                        k = ((u32)q - n) & 7;
                        m = n + 1;
                        dp = buf.b;
                        for (j = 0; j < 24; j += 3) {
                            *dp++ = hero_weapon_bits_decode_table[((k + j) & 7) * 209 + m];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                        cur = buf.h[2];
                    }
                }
                popup_amount = e->full_ammo - (s16)cur;
                i2 = vars->weapon_id;
                if (hero_weapon_upgraded_mp(player, i2)) {
                    e2 = weapon_info_table + weapon_info_table[i2].weapon_info_index;
                } else {
                    e2 = &weapon_info_table[i2];
                }
                /* encode the new value */
                {
                    u8 *q;
                    s16 vv;
                    u8 *hk;
                    ScrambledValue buf;
                    u32 key;
                    s32 k;
                    s32 m;
                    s32 j;
                    s32 tt;
                    u8 *dp;

                    q = (u8 *)(vars->weapon_id + (u32)player); q += 0x1A52;
                    vv = e2->full_ammo;
                    hk = q;

                    if (*q == 0) {
                        *q = ++hero_weapon_bits_decode_table[0];
                    } else {
                        tt = *q;
                        *q = hero_weapon_bits_spare_handle[0];
                        hero_weapon_bits_spare_handle[0] = tt;
                    }
                    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hk * scramble_key_multiplier) % 418];
                    k = ((u32)q - *q) & 7;
                    buf.h[2] = vv;
                    buf.w[0] = (u32)q ^ key;
                    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                    m = *q + 1;
                    dp = buf.b;
                    for (j = 0; j < 24; j += 3) {
                        hero_weapon_bits_decode_table[((k + j) & 7) * 209 + m] = *dp++;
                    }
                }
            } else {
                s16 amount = vars->unk_1C;
                s32 new_ammo;
                s16 t;
                s32 cur;
                s32 diff;
                u16 ret;
                u16 ret2;
                s32 i;
                struct WeaponInfoTable *e;

                {
                    u8 *q;
                    ScrambledValue buf;
                    u32 a;
                    u32 b;
                    s32 n;
                    s32 k;
                    s32 m;
                    s32 j;
                    u8 *dp;

                    q = (u8 *)(vars->weapon_id + (u32)player); q += 0x1A52;

                    if (*q == 0) {
                        ret = 0;
                    } else {
                        n = *q;
                        k = ((u32)q - n) & 7;
                        m = n + 1;
                        dp = buf.b;
                        for (j = 0; j < 24; j += 3) {
                            *dp++ = hero_weapon_bits_decode_table[((k + j) & 7) * 209 + m];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                        ret = buf.h[2];
                    }
                }
                cur = (s16)ret;
                new_ammo = (s16)(amount + cur);
                i = vars->weapon_id;
                if (hero_weapon_upgraded_mp(player, i)) {
                    e = weapon_info_table + weapon_info_table[i].weapon_info_index;
                } else {
                    e = &weapon_info_table[i];
                }
                if (e->full_ammo < new_ammo) {
                    s32 i3 = vars->weapon_id;
                    struct WeaponInfoTable *e3;
                    if (hero_weapon_upgraded_mp(player, i3)) {
                        e3 = weapon_info_table + weapon_info_table[i3].weapon_info_index;
                    } else {
                        e3 = &weapon_info_table[i3];
                    }
                    new_ammo = e3->full_ammo;
                }
                t = new_ammo;
                {
                    u8 *q;
                    ScrambledValue buf;
                    u32 a;
                    u32 b;
                    s32 n;
                    s32 k;
                    s32 m;
                    s32 j;
                    u8 *dp;

                    q = (u8 *)(vars->weapon_id + (u32)player); q += 0x1A52;

                    if (*q == 0) {
                        ret2 = 0;
                    } else {
                        n = *q;
                        k = ((u32)q - n) & 7;
                        m = n + 1;
                        dp = buf.b;
                        for (j = 0; j < 24; j += 3) {
                            *dp++ = hero_weapon_bits_decode_table[((k + j) & 7) * 209 + m];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                        { s16 hv = buf.h[2]; ret2 = hv; }
                    }
                }
                diff = (s16)ret2 - t;
                popup_amount = (s16)diff;
                {
                    u8 *q;
                    s16 vv;
                    u8 *hk;
                    ScrambledValue buf;
                    u32 key;
                    s32 k;
                    s32 m;
                    s32 j;
                    s32 tt;
                    u8 *dp;

                    q = (u8 *)(vars->weapon_id + (u32)player); q += 0x1A52;
                    vv = new_ammo;
                    hk = q;

                    if (*q == 0) {
                        *q = ++hero_weapon_bits_decode_table[0];
                    } else {
                        tt = *q;
                        *q = hero_weapon_bits_spare_handle[0];
                        hero_weapon_bits_spare_handle[0] = tt;
                    }
                    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hk * scramble_key_multiplier) % 418];
                    k = ((u32)q - *q) & 7;
                    buf.h[2] = vv;
                    buf.w[0] = (u32)q ^ key;
                    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                    m = *q + 1;
                    dp = buf.b;
                    for (j = 0; j < 24; j += 3) {
                        hero_weapon_bits_decode_table[((k + j) & 7) * 209 + m] = *dp++;
                    }
                }
            }
            if (player->is_local != 0) {
                struct WeaponInfoTable *e;
                s32 i = vars->weapon_id;
                if (hero_weapon_upgraded_mp(player, i)) {
                    e = weapon_info_table + weapon_info_table[i].weapon_info_index;
                } else {
                    e = &weapon_info_table[i];
                }
                icon = e->icon;
                if (mp_profile_flag_test(player, 0x16) == 0) {
                    help_show_mp(player, 0x16);
                } else {
                    text_screen_leave_callback(icon, popup_amount, -1, player->local_player);
                }
            }
        }
        vars->unk_18 = mp_network_state_l40.unk_128;
        vars->player_uid = player_uid;
        moby_set_state(pickup, 3, -1);
        break;
    case 1:
        moby_set_state(pickup, 1, -1);
        break;
    }
}
/* localdecomp:end func_L40_003D59B0 */

/* localdecomp:start func_L40_003D6070 */
extern f32 vec_distance_squared(void *, void *);
extern s32 pickup_player_can_take(struct MpHero *, u8 *);
extern void pickup_send_take_event(s32, s32);
extern s32 moby_has_guber_event1(s32);
extern s32 *mp_player_table[] __attribute__((section(".sdata")));
extern f32 pickup_collect_range_sq_l40;
extern s32 net_time[];
/*
 * The pickup's per-frame collect check; with reset set it only sets the pvars' two ids to -1. By
 * state: 1 and 2 test the eight local players (`mp_player_table`) for one in range (squared
 * distance under `pickup_collect_range_sq_l40`) that pickup_player_can_take accepts, and send the
 * take event; 3 counts the respawn timers down and re-sends it when due. Always returns 0.
 */
s32 pickup_check_collect(struct Moby *moby, s32 reset) {
    struct PickupCheckCollectVars *vars = moby->pvar;
    struct MpPlayerTableRecord *player;
    s32 i;

    if (reset != 0) {
        vars->unk_00 = -1;
        vars->unk_04 = 0xFFFFFFFF;
        return 0;
    }
    switch (moby->state) {
    case 0:
        break;
    case 1:
    case 2:
        for (i = 0; i < 8; i++) {
            player = mp_player_table[i];
            if (player != 0 && vec_distance_squared(&player->unk_A0, &moby->position) < pickup_collect_range_sq_l40 && pickup_player_can_take(player, moby) != 0) {
                break;
            }
        }
        if (i < 8) {
            pickup_send_take_event((s32)moby, player->unk_00);
        }
        break;
    case 3:
        if (vars->unk_14 > 0 && vars->unk_18 > 0) {
            if (vars->unk_14 < net_time[0] - vars->unk_18) {
                if (moby_has_guber_event1((s32)moby) == 0) {
                    pickup_event_send_take((s32)moby);
                }
            }
        }
        break;
    }
    return 0;
}
/* localdecomp:end func_L40_003D6070 */

/* localdecomp:start func_L40_003D61B8 */
/*
 * A net-sync callback: returns the moby's pVar in *out_vars and its size 12 in *out_size.
 * @return 0.
 */
s32 pickup_net_vars(struct Moby *moby, s32 *out_vars, s32 *out_size) {
    s32 v = (s32)moby->pvar;
    *out_size = 12;
    *out_vars = v;
    return 0;
}
/* localdecomp:end func_L40_003D61B8 */
