#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A55B0 (src/levels/39_multiplayer_menu/L39_006A4510.c) */
/* localdecomp:start func_L39_006A2DA0 */
typedef struct S_006A55B0_item {
    char pad0[0x18];
    s32 f18;
    u8 f1C[4];
} S_006A55B0_item;

typedef struct S_006A55B0_list {
    s32 f0;
    s32 f4;
    S_006A55B0_item **f8;
} S_006A55B0_list;

typedef struct S_006A55B0_net {
    u8 f0;
    char pad1[0xC];
    u8 fD;
    char padE[6];
    S_006A55B0_list f14;
} S_006A55B0_net;

typedef struct S_006A55B0_g {
    char pad0[0x4C];
    void *f4C;
    char pad50[0x28];
    S_006A55B0_net *f78;
} S_006A55B0_g;

extern S_006A55B0_g *mp_lobby_context_us;
extern u8 mp_city_code_detail_format_us[];
extern u8 mp_city_code_format_us[];
extern u8 *mp_channel_get_info_us(void *);
extern s32 sceTtyHandler(void *, void *, ...);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void mp_cities_request_us(S_006A55B0_net *);
extern void func_00195500(void);
extern void mp_lobby_update_us(S_006A55B0_g *);

/* Looks up a name record, parses two numbers from its text, then waits (up to about 15000 ticks)
 * for the list to load and returns the entry whose id matches the first number plus 0x28, or 0. */
u8 *mp_game_info_city_name_us(void)
{
    s32 x;
    s32 y;
    S_006A55B0_net *net;
    S_006A55B0_list *list;
    u8 *r;
    u8 *name;
    s32 id;
    s32 start;
    s32 i;
    u8 c;
    s32 *px;
    s32 *py;

    net = mp_lobby_context_us->f78;
    list = net->fD ? &net->f14 : 0;
    r = mp_channel_get_info_us(mp_lobby_context_us->f4C);
    if (r == 0) {
        return 0;
    }
    name = r + 0x1C;
    px = &x;
    py = &y;
    if (name[0] == 'C') {
        c = name[1];
        if (c == 'Y' || c == 'R') {
            sceTtyHandler(r + 0x1E, mp_city_code_detail_format_us, px, py);
        } else if (c == 'C') {
            sceTtyHandler(r + 0x1E, mp_city_code_format_us, px);
        }
    } else if (name[0] == 'H') {
        sceTtyHandler(r + 0x1E, mp_city_code_detail_format_us, px, py);
    }
    id = x + 0x28;
    start = func_00130760(func_0012DCB0(), 0x24000);
    while (list == 0) {
        mp_cities_request_us(net);
        c = net->f0;
        if (c) {
            do {
                func_00195500();
                if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start > 15000) {
                    return 0;
                }
                if (mp_lobby_context_us != 0) {
                    mp_lobby_update_us(mp_lobby_context_us);
                }
            } while (net->f0);
        }
        list = net->fD ? &net->f14 : 0;
    }
    for (i = 0; i < list->f4; i++) {
        if (list->f8[i]->f18 == id) {
            return list->f8[i]->f1C;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006A2DA0 */
