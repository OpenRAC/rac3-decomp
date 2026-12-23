#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef union Buf_003D5840 {
    u8 b[8];
    u32 w[2];
} Buf_003D5840;

/* localdecomp:start func_L40_003D5818 */
extern void moby_guber_event_new(s32, s32, s32, s32);

/* pickup_event_send_take: sends the pickup moby a network event (moby_guber_event_new, kind 1, delay 0, 250 ticks) that tells every console it was taken.
 * @param moby the pickup moby */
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

/* pickup_player_can_take: decides whether a player may take the pickup: the pickup must not be blocked (`moby_has_guber_event0` is 0), and a protected (scrambled)
 * player state value at +0x19E6 must not be 0x14 (the dead state; the turrets and the flag test it too), unless the player is in a vehicle (+0x2530) that has +0x27B set, where +0x19E4 xor 0x31 is tested first.
 * Dec_003D5840 is the game's value decoder: the bytes sit scattered in the table `scramble_table` and are mixed with the value's own address.
 * @param player the player record (guber_find_player)
 * @param pickup the pickup moby
 * @return 1 when the player can take it */
s32 pickup_player_can_take(u8 *player, u8 *pickup) {
    s32 r = 0;
    u8 *vehicle;
    u16 hit;

    if (moby_has_guber_event0(pickup) == 0) {
        vehicle = *(u8 **)(player + 0x2530);
        if (vehicle != 0 && vehicle[0x27B] != 0) {
            hit = 0;
            if ((Dec_003D5840(player + 0x19E4) ^ 0x31) == 0) {
                hit++;
            }
        } else {
            hit = 0;
        }
        if ((u8)hit == 0) {
            r = (Dec_003D5840(player + 0x19E6) != 0x14);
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

typedef struct MpWeaponRow {
    u8 pad0[0x14];
    s16 h14;
    u8 pad16[0x1E - 0x16];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} MpWeaponRow;

typedef struct Rec_003D59B0 {
    u8 pad0[0x1A52];
    u8 a1A52[1];
} Rec_003D59B0;

typedef struct AmmoPickupEventVars {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x10 - 8];
    s32 w10;
    u8 pad14[0x18 - 0x14];
    s32 w18;
    s32 w1C;
} AmmoPickupEventVars;

typedef struct MpNetworkState {
    u8 pad0[8];
    u32 w8;
    u8 padC[0x128 - 0xC];
    s32 w128;
} MpNetworkState;

extern MpNetworkState mp_network_state_l40;
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
__asm__(".extern D_L40_00247EC8, 16");
extern u32 scramble_key_multiplier;
extern MpWeaponRow weapon_info_table[];

extern void guber_event_read(void *, void *, s32);
extern u8 *guber_find_player(u32);
extern void class_sound_play_mp(s32, s32, void *, s32);
extern s32 func_L01_0051D4A8(void *);
extern void mp_weapon_give(void *, s32, s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void func_L01_00423000(s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* ammo_pickup_net_event: handles a pickup's network event: event kind 0 reads the taker's UID (guber_event_read), finds the player (guber_find_player) and adds the
 * amount in pVar +0x1C (0 = fill to the maximum) to the weapon ammo counter number pVar +0x10. The counter is a scrambled s16 at player +0x1A52 + weapon,
 * read and rewritten through the same decode and encode as hero_weapon_upgraded_mp's; the weapon table `weapon_info_table` (0x80 bytes a row, +0x1E the
 * maximum, +0x14 the icon) gives the limit, and the upgraded row (byte +0x21) when the weapon is upgraded. A local taker gets the HUD popup
 * (func_L01_00423000). Then the pickup goes to state 3. Event kind 1 sends it to state 1 (available again).
 * @param pickup the pickup moby
 * @param event the event being read */
void ammo_pickup_net_event(u8 *pickup, s32 *event) {
    AmmoPickupEventVars *vars = *(AmmoPickupEventVars **)(pickup + 0x68);
    u32 player_uid;
    u8 *player;
    s32 popup_amount;
    s16 icon;

    switch (*event & 0xF) {
    case 0:
        guber_event_read(event, &player_uid, 4);
        player = guber_find_player(player_uid);
        if (player != 0) {
            if ((*(u32 *)player >> 28) == mp_network_state_l40.w8) {
                class_sound_play_mp(0, 0, pickup, 0x189C);
            }
            if (func_L01_0051D4A8(pickup) == 0) {
                mp_weapon_give(player + 0x1A40, vars->w10, 0);
            }
            if (vars->w1C == 0) {
                MpWeaponRow *e;
                MpWeaponRow *e2;
                u16 cur;
                s32 i;
                s32 i2;

                /* item lookup */
                i = vars->w10;
                if (hero_weapon_upgraded_mp(player, i)) {
                    e = weapon_info_table + weapon_info_table[i].b21;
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

                    p = (u8 *)(vars->w10 + (u32)player);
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
                popup_amount = e->h1E - (s16)cur;
                i2 = vars->w10;
                if (hero_weapon_upgraded_mp(player, i2)) {
                    e2 = weapon_info_table + weapon_info_table[i2].b21;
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

                    q = (u8 *)(vars->w10 + (u32)player); q += 0x1A52;
                    vv = e2->h1E;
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
                s16 amount = vars->w1C;
                s32 new_ammo;
                s16 t;
                s32 cur;
                s32 diff;
                u16 ret;
                u16 ret2;
                s32 i;
                MpWeaponRow *e;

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

                    q = (u8 *)(vars->w10 + (u32)player); q += 0x1A52;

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
                i = vars->w10;
                if (hero_weapon_upgraded_mp(player, i)) {
                    e = weapon_info_table + weapon_info_table[i].b21;
                } else {
                    e = &weapon_info_table[i];
                }
                if (e->h1E < new_ammo) {
                    s32 i3 = vars->w10;
                    MpWeaponRow *e3;
                    if (hero_weapon_upgraded_mp(player, i3)) {
                        e3 = weapon_info_table + weapon_info_table[i3].b21;
                    } else {
                        e3 = &weapon_info_table[i3];
                    }
                    new_ammo = e3->h1E;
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

                    q = (u8 *)(vars->w10 + (u32)player); q += 0x1A52;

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

                    q = (u8 *)(vars->w10 + (u32)player); q += 0x1A52;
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
            if (player[0x1A14] != 0) {
                MpWeaponRow *e;
                s32 i = vars->w10;
                if (hero_weapon_upgraded_mp(player, i)) {
                    e = weapon_info_table + weapon_info_table[i].b21;
                } else {
                    e = &weapon_info_table[i];
                }
                icon = e->h14;
                if (mp_profile_flag_test(player, 0x16) == 0) {
                    help_show_mp(player, 0x16);
                } else {
                    func_L01_00423000(icon, popup_amount, -1, player[0x24C9]);
                }
            }
        }
        vars->w18 = mp_network_state_l40.w128;
        vars->w4 = player_uid;
        moby_set_state(pickup, 3, -1);
        break;
    case 1:
        moby_set_state(pickup, 1, -1);
        break;
    }
}
/* localdecomp:end func_L40_003D59B0 */

/* localdecomp:start func_L40_003D6070 */
/* section(".sdata") on `mp_player_table`: gcc then emits the address as one `la` macro (lui+addiu into $s2), as retail has; the plain extern splits it and the lui lands in a delay slot. */
typedef struct {
    s32 a;
    u32 b;
    s32 pad[3];
    s32 t0;
    s32 t1;
} PickupCollectVars;
extern f32 vec_distance_squared(void *, void *);
extern s32 pickup_player_can_take(u8 *, u8 *);
extern void pickup_send_take_event(s32, s32);
extern s32 moby_has_guber_event1(s32);
extern s32 *mp_player_table[] __attribute__((section(".sdata")));
extern f32 pickup_collect_range_sq_l40;
extern s32 net_time[];
/* pickup_check_collect: the pickup's per-frame collect check; with reset set it only sets the
   pvars' two ids to -1. By state (+0x20): 1 and 2 test the eight local players (`mp_player_table`)
   for one in range (squared distance under `pickup_collect_range_sq_l40`) that pickup_player_can_take accepts,
   and send the take event; 3 counts the respawn timers (+0x14, +0x18) down and re-sends it when
   due. Always returns 0. */
s32 pickup_check_collect(u8 *moby, s32 reset) {
    PickupCollectVars *vars = *(PickupCollectVars **)(moby + 0x68);
    s32 *player;
    s32 i;

    if (reset != 0) {
        vars->a = -1;
        vars->b = 0xFFFFFFFF;
        return 0;
    }
    switch (moby[0x20]) {
    case 0:
        break;
    case 1:
    case 2:
        for (i = 0; i < 8; i++) {
            player = mp_player_table[i];
            if (player != 0 && vec_distance_squared((u8 *)player + 0xA0, moby + 0x10) < pickup_collect_range_sq_l40 && pickup_player_can_take((u8 *)player, moby) != 0) {
                break;
            }
        }
        if (i < 8) {
            pickup_send_take_event((s32)moby, *player);
        }
        break;
    case 3:
        if (vars->t0 > 0 && vars->t1 > 0) {
            if (vars->t0 < net_time[0] - vars->t1) {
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
/* pickup_net_vars: a net-sync callback: returns the moby's pVar (+0x68) in *out_vars and its size 12 in *out_size.
 * @return 0 */
s32 pickup_net_vars(u8 *moby, s32 *out_vars, s32 *out_size) {
    s32 v = *(s32 *)(moby + 104);
    *out_size = 12;
    *out_vars = v;
    return 0;
}
/* localdecomp:end func_L40_003D61B8 */
