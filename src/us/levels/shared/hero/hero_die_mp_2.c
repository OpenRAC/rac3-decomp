#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00628038 (src/levels/shared/L39_00622990.c) */
/* localdecomp:start func_L39_00625860 */
typedef union Buf_00625860 {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} Buf_00625860;

typedef struct HeroDeathMessage {
    s8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 pad5[3];
    s32 w8;
} HeroDeathMessage;

typedef union Pkt_00625860 {
    HeroDeathMessage m;
    Buf_00625860 u;
} Pkt_00625860;

typedef struct VT_00625860 {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
    u8 pad20[0x14];
    s32 (*f34)(void *, s32, s32, s32, s32);
} VT_00625860;

typedef struct Obj_00625860 {
    u8 pad0[3];
    u8 b3;
    u8 pad4[0x10];
    VT_00625860 *vt;
    u8 pad18[4];
    void *w1C;
    u8 pad20[0x2524];
    u8 b2544;
} Obj_00625860;

typedef struct Net_00625860 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x168];
    s32 w170;
    u8 pad174[0x660];
    u8 b7D4;
} Net_00625860;

extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern s32 mp_app_channel_4_us;
extern Net_00625860 mp_network_state_us;
extern Obj_00625860 *guber_find(s32);
extern s32 kill_source_code_from_class(s32);
extern s32 rand_below_mp_us(s32);
extern s32 func_L39_0053D098(void *);
extern void mp_kill_record(void *);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* Builds and sends a player state packet (func_0014AD08) when the decoded state byte at +0x19E4 is
 * not 0x90, filling it with the player's selected slot, state and a random byte; also stores a1 as
 * a flag at +0x2501. */
void hero_die_mp(u8 *g, s32 a1) {
    Pkt_00625860 pk;
    Buf_00625860 buf2;
    Obj_00625860 *o;
    s32 is14;
    s32 h;

    if (((({
        u8 *q = g + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = pk.u.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = pk.u.w[0] ^ (u32)q;
            pk.u.w[0] = a;
            pk.u.w[1] ^= a;
            r = pk.u.w[1];
        }
        r;
    })) ^ 0x90) == 0) {
        return;
    }
    if (a1 != 0) {
        g[0x2501] = 1;
    } else {
        g[0x2501] = 0;
    }
    is14 = (((({
        u8 *q = g + 0x19E8;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = pk.u.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = pk.u.w[0] ^ (u32)q;
            pk.u.w[0] = a;
            pk.u.w[1] ^= a;
            r = pk.u.w[1];
        }
        r;
    })) ^ 0x14) == 0);
    if (g[0x1A14] != 0 && !is14) {
        o = guber_find(*(s32 *)(g + 0x24CC));
        if (o == 0) {
            pk.m.b0 = -1;
        } else if ((o->b3 & 0xF) == 0 && o->vt->f1C(o, *(s32 *)(g + 0x2548)) == 0) {
            pk.m.b0 = o->b2544;
        } else if (o != 0 && (o->b3 & 0xF) == 2 && o->w1C != 0) {
            pk.m.b0 = kill_source_code_from_class(*(s16 *)((u8 *)o->w1C + 0xAA));
        } else {
            pk.m.b0 = -1;
        }
        pk.m.b2 = *(u8 *)(g + 0x2544);
        pk.m.b1 = (({
        u8 *q = g + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf2.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf2.w[0] ^ (u32)q;
            buf2.w[0] = a;
            buf2.w[1] ^= a;
            r = buf2.w[1];
        }
        r;
    }));
        pk.m.b3 = g[0x24D0];
        pk.m.w8 = *(s32 *)(g + 0x24CC);
        pk.m.b4 = rand_below_mp_us(0x10);
        if (mp_network_state_us.w170 == 0) {
            func_0014AD08(mp_network_state_us.b7D4 | 0x40, mp_network_state_us.w4, -1, mp_app_channel_4_us, 0xC, &pk);
        }
        mp_kill_record(&pk);
    }
    h = (s16)func_L39_0053D098(g);
    {
        u8 *q = g + 0x31C;
        u8 *hk = q;
        u32 key;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        if (*q == 0) {
            *q = ++hero_value_decode_table_us[0];
        } else {
            s32 t = *q;
            *q = hero_value_spare_handle_us[0];
            hero_value_spare_handle_us[0] = t;
        }
        key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
        k = ((u32)q - *q) & 7;
        pk.u.h[2] = h;
        pk.u.w[0] = (u32)q ^ key;
        pk.u.w[1] = ((pk.u.w[1] & 0xFFFF) | (pk.u.w[1] << 16)) ^ key;
        m = *q + 1;
        d = pk.u.b;
        for (i = 0; i < 24; i += 3) {
            hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
        }
    }
    *(s32 *)(g + 0x610) = 0;
    g[0x1A13] = 0;
    (*(VT_00625860 **)(g + 0x14))->f34(g, 0x90, 0, 1, 1);
}
/* localdecomp:end func_L39_00625860 */
