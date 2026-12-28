#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/*
 * NTSC-U version of `mp_channel_join_game_chat` in
 * src/levels/39_multiplayer_menu/gameplay/mp_channel_join_challenge.c: PAL C without its two
 * stores arg0[0x168] = 0 and p->f10 = 0.
 */
typedef struct {
    char text[0x40];
    char name[0x20];
    s32 type;
    s32 size;
    s32 min;
    s32 max;
    s32 a;
    s32 c;
    char pad[0x80 - 0x78];
} S_006DC228;
s32 mp_channel_create_us(s32, S_006DC228 *, s32 *);
/* localdecomp:start func_L39_006D9878 */
s32 mp_snprintf_us(char *, s32, const char *, ...);
s32 mp_channel_join_us(s32, s32, s32);
typedef struct {
    char _p0[0x10];
    u8 unk_10;
    char _p11[0x1C - 0x11];
    u8 games_pending;
} JoinGameChatState;
typedef struct {
    char _p0[0x1];
    u8 pending;
    char _p2[0x8 - 0x2];
    s32 started_at;
    char _pC[0x70 - 0xC];
    JoinGameChatState *game_list;
} JoinGameChatRecord;
typedef struct {
    char _p0[0x1C];
    s32 world_id;
    u16 player_count;
    char _p22[0x3C - 0x22];
    u8 name[2];
    char event[1];
} JoinGameChatRecord5;
typedef struct {
    s32 unk_00;
    s32 count;
    JoinGameChatRecord5 **items;
} JoinGameChatPage;

__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern char mp_chat_room_number_format_us[];
extern char mp_chat_room_number_pair_format_us[];
extern char mp_game_chat_channel_format_us[];
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void mp_net_pump_us(void);
s32 sceTtyHandler(void *, void *, ...);
void mp_channel_filter_game_chat(s32);
s32 mp_channel_request_list_us(void *);
void func_L39_006D96B0(void);

/* Filter for game chat channels and join one with fewer than 174 occupants or create the next
   numbered chat channel. Return the search result. The creation branch does not propagate join
   failure. */
s32 mp_channel_join_game_chat_us(s32 *a0, s32 *err) {
    struct MpChannelJoinChannels *arg0 = (struct MpChannelJoinChannels *)a0;
    JoinGameChatRecord *g;
    JoinGameChatState *p;
    JoinGameChatPage *e;
    JoinGameChatRecord5 *o;
    u8 *c;
    S_006DC228 m;
    s32 v1;
    s32 v0;
    s32 v2;
    s32 *out;
    s32 r;
    s32 t;
    s32 j;
    s32 n;
    s32 best;

    g = mp_lobby_context_us;
    r = 1;
    g->pending = 1;
    p = g->game_list;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
#ifdef VERSION_ASIA
    arg0->unk_168 = 0;
    p->unk_10 = 0;
#endif
    t = divide_u64_us(timer_ticks_us(), 0x24000);
    if (arg0->unk_199 != 0 && p->games_pending != 0 && arg0->unk_15D != 0) {
        do {
            mp_net_pump_us();
            if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - t > 15000) {
                r = 0;
                break;
            }
        } while (arg0->unk_199 != 0 && p->games_pending != 0 && arg0->unk_15D != 0);
    }
    /* FAKEMATCH: empty asm use of p: stands in for the refs PAL's two dropped stores gave p, so p keeps $s1 and arg0 $s2 */
    __asm__ volatile("" : : "r"(p));
    if (r != 0) {
        r = ((s32 (*)(void *))mp_channel_filter_game_chat)(arg0);
        if (r != 0) {
            r = mp_channel_request_list_us(arg0);
            if (r != 0) {
                t = divide_u64_us(timer_ticks_us(), 0x24000);
                while (arg0->unk_199 != 0) {
                    mp_net_pump_us();
                    if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - t > 15000) {
                        r = 0;
                        break;
                    }
                }
            }
        }
    }
    if (r != 0) {
        n = 0;
        best = 1;
        e = 0;
        if (arg0->unk_1AC >= 0) {
            e = (JoinGameChatPage *)((u8 *)arg0 + 0x1B4 + arg0->unk_1AC * 12);
        }
        if (e != 0) {
            if (e->count > 0) {
                r = 0;
                for (j = 0; j < e->count; j++) {
                    s32 *pb;

                    p = (JoinGameChatState *)&v0;
                    pb = &v1;
                    o = e->items[j];
                    c = o->name;
                    if (c[0] == 'C') {
                        if (c[1] == 'Y' || c[1] == 'R') {
                            sceTtyHandler(o->event, mp_chat_room_number_format_us, (s32 *)p);
                        } else if (c[1] == 'C') {
                            sceTtyHandler(o->event, mp_chat_room_number_pair_format_us, (s32 *)p, pb);
                        }
                    } else if (c[0] == 'H') {
                        sceTtyHandler(o->event, mp_chat_room_number_format_us, (s32 *)p);
                    }
                    best = v0 >= best ? v0 + 1 : best;
                    if (o->player_count < 0xAE) {
                        r = mp_channel_join_us((s32)arg0, o->world_id, 0);
                        break;
                    }
                }
                if (r == 0) {
                    n = best;
                    r = 1;
                }
            } else {
                n = 1;
            }
        } else {
            n = 1;
        }
        if (n != 0) {
            m.type = 0xE0;
            m.name[0] = 0;
            m.size = 6;
            m.min = 0;
            m.max = 0;
            m.a = 0;
            mp_snprintf_us(m.text, 0x40, mp_game_chat_channel_format_us, n);
            out = &v2;
            if (err != 0) {
                out = err;
            }
            m.c = 0x20;
            if (mp_channel_create_us((s32)arg0, &m, out) != 0 || arg0->unk_DC == -0x3CE) {
                mp_channel_join_us((s32)arg0, *out, 0);
            }
        }
    }
    ((void (*)(void *))func_L39_006D96B0)(arg0);
    g->pending = 0;
    return r;
}
/* localdecomp:end func_L39_006D9878 */
