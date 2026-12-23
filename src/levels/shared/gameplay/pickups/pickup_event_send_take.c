#include "common.h"

typedef union Buf_003D5840 {
    u8 b[8];
    u32 w[2];
} Buf_003D5840;

/* localdecomp:start func_L40_003D5818 */
extern void func_L39_0066DCC8(s32, s32, s32, s32);

/* pickup_event_send_take: sends the pickup moby a network event (moby_guber_event_new, kind 1, delay 0, 250 ticks) that tells every console it was taken.
 * @param moby the pickup moby */
void func_L40_003D5818(s32 moby) {
    func_L39_0066DCC8(moby, 1, 0, 250);
}
/* localdecomp:end func_L40_003D5818 */

/* localdecomp:start func_L40_003D5840 */
extern u8 D_L40_003BFE20[];
extern s32 func_L39_0055DC90(u8 *);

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
            *dp++ = D_L40_003BFE20[m + ((k + j) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
    }
    return b;
}

/* pickup_player_can_take: decides whether a player may take the pickup: the pickup must not be blocked (func_L39_0055DC90 is 0), and a protected (scrambled)
 * player state value at +0x19E6 must not be 0x14 (the dead state; the turrets and the flag test it too), unless the player is in a vehicle (+0x2530) that has +0x27B set, where +0x19E4 xor 0x31 is tested first.
 * Dec_003D5840 is the game's value decoder: the bytes sit scattered in the table D_L40_003BFE20 and are mixed with the value's own address.
 * @param player the player record (guber_find_player)
 * @param pickup the pickup moby
 * @return 1 when the player can take it */
s32 func_L40_003D5840(u8 *player, u8 *pickup) {
    s32 r = 0;
    u8 *vehicle;
    u16 hit;

    if (func_L39_0055DC90(pickup) == 0) {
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
typedef union Buf_003D59B0 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_003D59B0;

typedef struct Ent_003D59B0 {
    u8 pad0[0x14];
    s16 h14;
    u8 pad16[0x1E - 0x16];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} Ent_003D59B0;

typedef struct Rec_003D59B0 {
    u8 pad0[0x1A52];
    u8 a1A52[1];
} Rec_003D59B0;

typedef struct St_003D59B0 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x10 - 8];
    s32 w10;
    u8 pad14[0x18 - 0x14];
    s32 w18;
    s32 w1C;
} St_003D59B0;

typedef struct G_003D59B0 {
    u8 pad0[8];
    u32 w8;
    u8 padC[0x128 - 0xC];
    s32 w128;
} G_003D59B0;

extern G_003D59B0 D_L40_001A5CD0;
extern u8 D_L40_003AA040[];
extern u8 D_L40_003AA041[];
__asm__(".extern D_L40_00247EC8, 16");
extern u32 D_L40_00247EC8;
extern Ent_003D59B0 D_L40_003C2ED0[];

extern void func_L39_00662B18(void *, void *, s32);
extern u8 *func_L39_0061BFB0(u32);
extern void func_L39_005F3488(s32, s32, void *, s32);
extern s32 func_L01_0051D4A8(void *);
extern void func_L39_00673540(void *, s32, s32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648960(void *, s32);
extern void func_L01_00423000(s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* ammo_pickup_net_event: handles a pickup's network event: event kind 0 reads the taker's UID (guber_event_read), finds the player (guber_find_player) and adds the
 * amount in pVar +0x1C (0 = fill to the maximum) to the weapon ammo counter number pVar +0x10. The counter is a scrambled s16 at player +0x1A52 + weapon,
 * read and rewritten through the same decode and encode as hero_weapon_upgraded_mp's; the weapon table D_L40_003C2ED0 (0x80 bytes a row, +0x1E the
 * maximum, +0x14 the icon) gives the limit, and the upgraded row (byte +0x21) when the weapon is upgraded. A local taker gets the HUD popup
 * (func_L01_00423000). Then the pickup goes to state 3. Event kind 1 sends it to state 1 (available again).
 * @param pickup the pickup moby
 * @param event the event being read */
void func_L40_003D59B0(u8 *pickup, s32 *event) {
    St_003D59B0 *vars = *(St_003D59B0 **)(pickup + 0x68);
    u32 player_uid;
    u8 *player;
    s32 popup_amount;
    s16 icon;

    switch (*event & 0xF) {
    case 0:
        func_L39_00662B18(event, &player_uid, 4);
        player = func_L39_0061BFB0(player_uid);
        if (player != 0) {
            if ((*(u32 *)player >> 28) == D_L40_001A5CD0.w8) {
                func_L39_005F3488(0, 0, pickup, 0x189C);
            }
            if (func_L01_0051D4A8(pickup) == 0) {
                func_L39_00673540(player + 0x1A40, vars->w10, 0);
            }
            if (vars->w1C == 0) {
                Ent_003D59B0 *e;
                Ent_003D59B0 *e2;
                u16 cur;
                s32 i;
                s32 i2;

                /* item lookup */
                i = vars->w10;
                if (func_L39_00648AE0(player, i)) {
                    e = D_L40_003C2ED0 + D_L40_003C2ED0[i].b21;
                } else {
                    e = &D_L40_003C2ED0[i];
                }
                /* decode the protected value */
                {
                    u8 *p;
                    u8 *q;
                    Buf_003D59B0 buf;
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
                            *dp++ = D_L40_003AA040[((k + j) & 7) * 209 + m];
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
                if (func_L39_00648AE0(player, i2)) {
                    e2 = D_L40_003C2ED0 + D_L40_003C2ED0[i2].b21;
                } else {
                    e2 = &D_L40_003C2ED0[i2];
                }
                /* encode the new value */
                {
                    u8 *q;
                    s16 vv;
                    u8 *hk;
                    Buf_003D59B0 buf;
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
                        *q = ++D_L40_003AA040[0];
                    } else {
                        tt = *q;
                        *q = D_L40_003AA041[0];
                        D_L40_003AA041[0] = tt;
                    }
                    key = ((u32 *)D_L40_003AA040)[((u32)hk * D_L40_00247EC8) % 418];
                    k = ((u32)q - *q) & 7;
                    buf.h[2] = vv;
                    buf.w[0] = (u32)q ^ key;
                    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                    m = *q + 1;
                    dp = buf.b;
                    for (j = 0; j < 24; j += 3) {
                        D_L40_003AA040[((k + j) & 7) * 209 + m] = *dp++;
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
                Ent_003D59B0 *e;

                {
                    u8 *q;
                    Buf_003D59B0 buf;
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
                            *dp++ = D_L40_003AA040[((k + j) & 7) * 209 + m];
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
                if (func_L39_00648AE0(player, i)) {
                    e = D_L40_003C2ED0 + D_L40_003C2ED0[i].b21;
                } else {
                    e = &D_L40_003C2ED0[i];
                }
                if (e->h1E < new_ammo) {
                    s32 i3 = vars->w10;
                    Ent_003D59B0 *e3;
                    if (func_L39_00648AE0(player, i3)) {
                        e3 = D_L40_003C2ED0 + D_L40_003C2ED0[i3].b21;
                    } else {
                        e3 = &D_L40_003C2ED0[i3];
                    }
                    new_ammo = e3->h1E;
                }
                t = new_ammo;
                {
                    u8 *q;
                    Buf_003D59B0 buf;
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
                            *dp++ = D_L40_003AA040[((k + j) & 7) * 209 + m];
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
                    Buf_003D59B0 buf;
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
                        *q = ++D_L40_003AA040[0];
                    } else {
                        tt = *q;
                        *q = D_L40_003AA041[0];
                        D_L40_003AA041[0] = tt;
                    }
                    key = ((u32 *)D_L40_003AA040)[((u32)hk * D_L40_00247EC8) % 418];
                    k = ((u32)q - *q) & 7;
                    buf.h[2] = vv;
                    buf.w[0] = (u32)q ^ key;
                    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                    m = *q + 1;
                    dp = buf.b;
                    for (j = 0; j < 24; j += 3) {
                        D_L40_003AA040[((k + j) & 7) * 209 + m] = *dp++;
                    }
                }
            }
            if (player[0x1A14] != 0) {
                Ent_003D59B0 *e;
                s32 i = vars->w10;
                if (func_L39_00648AE0(player, i)) {
                    e = D_L40_003C2ED0 + D_L40_003C2ED0[i].b21;
                } else {
                    e = &D_L40_003C2ED0[i];
                }
                icon = e->h14;
                if (func_L39_00648840(player, 0x16) == 0) {
                    func_L39_00648960(player, 0x16);
                } else {
                    func_L01_00423000(icon, popup_amount, -1, player[0x24C9]);
                }
            }
        }
        vars->w18 = D_L40_001A5CD0.w128;
        vars->w4 = player_uid;
        func_L01_004450F0(pickup, 3, -1);
        break;
    case 1:
        func_L01_004450F0(pickup, 1, -1);
        break;
    }
}
/* localdecomp:end func_L40_003D59B0 */

/* localdecomp:start func_L40_003D6070 */
/* section(".sdata") on D_L40_00249330: gcc then emits the address as one `la` macro (lui+addiu into $s2), as retail has; the plain extern splits it and the lui lands in a delay slot. */
typedef struct {
    s32 a;
    u32 b;
    s32 pad[3];
    s32 t0;
    s32 t1;
} S_003D6070;
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L40_003D5840(u8 *, u8 *);
extern void func_L39_00560248(s32, s32);
extern s32 func_L39_0055DCB8(s32);
extern s32 *D_L40_00249330[] __attribute__((section(".sdata")));
extern f32 D_L40_00246984;
extern s32 D_001A5DF8[];
/* pickup_check_collect: the pickup's per-frame collect check; with reset set it only sets the
   pvars' two ids to -1. By state (+0x20): 1 and 2 test the eight local players (D_L40_00249330)
   for one in range (squared distance under D_L40_00246984) that pickup_player_can_take accepts,
   and send the take event; 3 counts the respawn timers (+0x14, +0x18) down and re-sends it when
   due. Always returns 0. */
s32 func_L40_003D6070(u8 *moby, s32 reset) {
    S_003D6070 *vars = *(S_003D6070 **)(moby + 0x68);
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
            player = D_L40_00249330[i];
            if (player != 0 && func_L01_0040E548((u8 *)player + 0xA0, moby + 0x10) < D_L40_00246984 && func_L40_003D5840((u8 *)player, moby) != 0) {
                break;
            }
        }
        if (i < 8) {
            func_L39_00560248((s32)moby, *player);
        }
        break;
    case 3:
        if (vars->t0 > 0 && vars->t1 > 0) {
            if (vars->t0 < D_001A5DF8[0] - vars->t1) {
                if (func_L39_0055DCB8((s32)moby) == 0) {
                    func_L40_003D5818((s32)moby);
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
s32 func_L40_003D61B8(u8 *moby, s32 *out_vars, s32 *out_size) {
    s32 v = *(s32 *)(moby + 104);
    *out_size = 12;
    *out_vars = v;
    return 0;
}
/* localdecomp:end func_L40_003D61B8 */
