#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_00625860 */
typedef union Buf_00625860 {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} Buf_00625860;


typedef union Pkt_00625860 {
    HeroDeathMessage m;
    Buf_00625860 u;
} Pkt_00625860;

typedef struct VT_00625860 {
    u8 pad0[0x1C];
    s32 (*unk_1C)(void *, s32);
    u8 pad20[0x14];
    s32 (*unk_34)(void *, s32, s32, s32, s32);
} VT_00625860;

typedef struct Obj_00625860 {
    u8 pad0[3];
    u8 unk_03;
    u8 pad4[0x10];
    VT_00625860 *vt;
    u8 pad18[4];
    void *unk_1C;
    u8 pad20[0x2524];
    u8 unk_2544;
} Obj_00625860;


extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern s32 mp_app_channel_4_us;
extern struct MpNetworkState mp_network_state_us;
extern Obj_00625860 *guber_find(s32);
extern s32 kill_source_code_from_class(s32);
extern s32 rand_below_mp_us(s32);
extern s32 mp_node_team_value_us(void *);
extern void mp_kill_record(void *);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/*
 * Builds and sends a player state packet (`dme_send_app_us`) when the decoded state byte is not
 * 0x90, filling it with the player's selected slot, state and a random byte; also stores a1 as a
 * flag.
 */
void hero_die_mp_us(struct HeroDieRecord *g, s32 a1) {
    Pkt_00625860 pk;
    Buf_00625860 buf2;
    Obj_00625860 *o;
    s32 is14;
    s32 h;

    if (((({
        u8 *q = &g->unk_614[5072];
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
        g->unk_2501 = 1;
    } else {
        g->unk_2501 = 0;
    }
    is14 = (((({
        u8 *q = &g->unk_614[5076];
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
    if (g->unk_1A14 != 0 && !is14) {
        o = guber_find(g->unk_24CC);
        if (o == 0) {
            pk.m.unk_00 = -1;
        } else if ((o->unk_03 & 0xF) == 0 && o->vt->unk_1C(o, g->unk_2548) == 0) {
            pk.m.unk_00 = o->unk_2544;
        } else if (o != 0 && (o->unk_03 & 0xF) == 2 && o->unk_1C != 0) {
            pk.m.unk_00 = kill_source_code_from_class(((struct Moby *)o->unk_1C)->oclass);
        } else {
            pk.m.unk_00 = -1;
        }
        pk.m.player_index = g->unk_2544;
        pk.m.unk_01 = (({
        u8 *q = &g->unk_614[5072];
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
        pk.m.unk_03 = g->unk_24D0;
        pk.m.killer_uid = g->unk_24CC;
        pk.m.unk_04 = rand_below_mp_us(0x10);
        if (mp_network_state_us.offline == 0) {
            dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, -1, mp_app_channel_4_us, 0xC, &pk);
        }
        mp_kill_record(&pk);
    }
    h = (s16)mp_node_team_value_us(g);
    {
        u8 *q = &g->unk_00[796];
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
    g->unk_610 = 0;
    g->unk_1A13 = 0;
    (*(VT_00625860 **)&g->unk_00[20])->unk_34(g, 0x90, 0, 1, 1);
}
/* localdecomp:end func_L39_00625860 */
